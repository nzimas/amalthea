#include "usb_role.hpp"
#include "usb_audio_out.hpp"
#include <algorithm>
#include <atomic>
#include <fstream>
#include <cstdio>
#include <cerrno>
#include <cstring>
#include <unistd.h>
#include <signal.h>
#ifdef AMALTHEA_USB_HOST
#include <fcntl.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>
#include <dirent.h>
#endif
namespace amalthea {
namespace {
constexpr auto Role="/sys/devices/platform/soc/usbc0/otg_role";
constexpr auto Link="/sys/class/udc/5100000.udc-controller/state";
constexpr auto Power="/sys/devices/platform/soc/usbc0/axp_5v";
constexpr auto Host="/sys/devices/platform/soc/usbc0/usb_host";
constexpr auto Device="/sys/devices/platform/soc/usbc0/usb_device";
constexpr auto Owner="/tmp/amalthea-usb-role-owner";
std::atomic<int> claims{0};   // the parts that want the port as a host now
std::string readLine(const char*path){std::ifstream f(path);std::string s;std::getline(f,s);return s;}
bool writeValue(const char*path,int value){FILE*f=fopen(path,"w");if(!f)return false;bool ok=fprintf(f,"%d\n",value)>0;if(fclose(f))ok=false;return ok;}
// Vendor ABI: reading these two files executes the mode change. Never probe them.
bool trigger(const char*path){FILE*f=fopen(path,"r");if(!f)return false;char result[128];while(fread(result,1,sizeof result,f)>0){}bool ok=!ferror(f);if(fclose(f))ok=false;return ok;}
#ifdef AMALTHEA_USB_HOST
// Shared by every BrickUsbRole: the CC mode last applied (-1 none yet, -2 no such PMIC on this board).
std::atomic<int> appliedTypeC{-1};
// AXP2202 on i2c-6 at 0x34 owns the USB-C CC pins (AXP717 layout: 0xE3 mode).
// Returns 1 applied, 0 failed, -1 no such PMIC on this board.
int setTypeC(TypeCMode mode){
 if(readLine("/sys/bus/i2c/devices/6-0034/name")!="axp2202")return -1;
 int fd=open("/dev/i2c-6",O_RDWR|O_CLOEXEC);if(fd<0)return 0;
 auto transfer=[&](char direction,uint8_t reg,i2c_smbus_data*d){i2c_smbus_ioctl_data a{direction,reg,I2C_SMBUS_BYTE_DATA,d};return ioctl(fd,I2C_SMBUS,&a)==0;};
 i2c_smbus_data d{};int result=0;
 if(ioctl(fd,I2C_SLAVE_FORCE,0x34)==0&&transfer(I2C_SMBUS_READ,0xe3,&d)){
  uint8_t want=typeCModeValue(d.byte,mode);
  if(d.byte==want)result=1;
  else{i2c_smbus_data w{};w.byte=want;if(transfer(I2C_SMBUS_WRITE,0xe3,&w)&&transfer(I2C_SMBUS_READ,0xe3,&d)&&d.byte==want){result=1;fprintf(stderr,"USB-C port mode: %s\n",mode==TypeCMode::Sink?"sink":mode==TypeCMode::Source?"source":"dual-role");}}
 }
 close(fd);return result;
}
// CC status (0xE7) bits 3:0; 6 = ATTACH_SRC: something is drawing power from us as a sink.
int ccState(){
 if(readLine("/sys/bus/i2c/devices/6-0034/name")!="axp2202")return -1;
 int fd=open("/dev/i2c-6",O_RDWR|O_CLOEXEC);if(fd<0)return -1;
 i2c_smbus_data d{};i2c_smbus_ioctl_data a{I2C_SMBUS_READ,0xe7,I2C_SMBUS_BYTE_DATA,&d};
 int r=ioctl(fd,I2C_SLAVE_FORCE,0x34)==0&&ioctl(fd,I2C_SMBUS,&a)==0?d.byte&15:-1;
 close(fd);return r;
}
// A USB device enumerated on any bus ("1-1" style entries; root hubs are "usbN").
bool deviceEnumerated(){
 DIR*d=opendir("/sys/bus/usb/devices");if(!d)return false;bool found=false;
 while(auto*e=readdir(d)){const char*n=e->d_name;if(n[0]>='0'&&n[0]<='9'&&strchr(n,'-')&&!strchr(n,':')){found=true;break;}}
 closedir(d);return found;
}
#endif
}
BrickUsbRole::BrickUsbRole(){
#ifdef AMALTHEA_USB_HOST
 std::ifstream f(Owner);int pid=0,power=0;if(f>>pid>>power){
  // Recover only a dead previous process's role, never another live appliance.
  if(pid>0&&kill(pid,0)<0&&errno==ESRCH){policy.owned=true;previousPower=power==1;}
 }
#endif
}
void BrickUsbRole::claim(bool active){if(active!=claimed){claimed=active;claims+=active?1:-1;}}
BrickUsbRole::~BrickUsbRole(){
 claim(false);
 if(policy.owned)restore();
 // The USB-C mode is deliberately left as is: the next app instance wants the
 // same mode, restoring here would force two USB renegotiations per restart,
 // and the board resets the AXP2202 CC mode to dual-role at every boot.
}
void BrickUsbRole::applyTypeC(TypeCMode want){
#ifdef AMALTHEA_USB_HOST
 if(appliedTypeC==-2||appliedTypeC==int(want))return;
 int r=setTypeC(want);if(r)appliedTypeC=r==1?int(want):-2;
#else
 (void)want;
#endif
}
bool BrickUsbRole::restore(){
 bool power=writeValue(Power,previousPower),mode=trigger(Device);
 if(power&&mode){policy.owned=false;remove(Owner);error.clear();return true;}
 error="Cannot restore USB device mode";state=4;return false;
}
void BrickUsbRole::poll(bool active,double now){
#ifdef AMALTHEA_USB_HOST
 claim(active);
 if(now<next)return;next=now+.25;
 // A phone only hosts a pure sink; FX hosting the FM1 needs dual-role; a powered
 // Outbox needs the Brick to be SOURCE only once it hosts, or both ends stay hosts.
 // One that no longer wants the port leaves the mode to one that does.
 if(active||!claims)applyTypeC(policy.owned&&sourceOnly&&active&&!(hold&&dualTry)?TypeCMode::Source:active||policy.owned?TypeCMode::Drp:TypeCMode::Sink);
 if(!hold)dualTry=false;
 auto role=readLine(Role);if(role.empty()){state=0;return;}
 auto link=readLine(Link);auto action=policy.update(active,role,link,now);
 if(policy.owned&&role=="usb_device"&&!active){
  if(writeValue(Power,previousPower)){policy.owned=false;remove(Owner);error.clear();state=0;}
  else {error="Cannot restore USB port power";state=4;}
  return;
 }
 if(action==UsbRoleAction::Device){restore();state=error.empty()?0:4;return;}
 // SOURCE-only hosting: a computer plugged in now becomes our sink but never
 // enumerates (it won't be a USB device). Hand the port back so it can host us.
 // A computer behind a powered hub is a SOURCE too: as SOURCE only we never see it, and would host for ever
 // (the Brick gone from the computer until a reboot). Nothing enumerated for a while: the port back for a moment.
 if(sourceOnly&&policy.owned&&role=="usb_host"){
  if(deviceEnumerated()){sinkSince=emptySince=-1;cycling=false;holdFor=8;}
  else{
   if(emptySince<0)emptySince=now;
   if(ccState()==6){if(sinkSince<0)sinkSince=now;}else sinkSince=-1;
   const bool sink=sinkSince>=0&&now-sinkSince>=4;
   if(hold){if(now-emptySince>=6){dualTry=!dualTry;emptySince=now;}sinkSince=-1;}
   else if(sink||now-emptySince>=6){
    if(sink)fprintf(stderr,"USB-C: a sink attached but nothing enumerated; returning to device mode for a computer\n");
    else if(!cycling)fprintf(stderr,"USB-C: nothing enumerated while hosting; device mode now and then, for a computer\n");
    // each empty attempt waits longer for the next (8, 16, 32, then 60 s): the 5 V the Brick gives as host goes into a
    // powered hub's port too, and a hub may shut itself down for it
    cycling=!sink;sinkSince=emptySince=-1;restore();holdUntil=now+(sink?30:holdFor);if(!sink)holdFor=std::min(holdFor*2,60.);
    policy.detachedSince=-1;state=error.empty()?0:4;return;
   }
  }
 }else emptySince=-1;
 if(hold||(link!="not attached"&&!link.empty())){holdUntil=0;cycling=false;holdFor=8;}
 if(action==UsbRoleAction::Host&&now<holdUntil)action=UsbRoleAction::None;
 if(action==UsbRoleAction::Host){
  auto power=readLine(Power);previousPower=power=="1";
  // Save ownership before a mode change, so supervisor restart can recover it.
  FILE*f=fopen(Owner,"w");if(!f){error="Cannot record USB role ownership";state=4;next=now+2;return;}
  bool recorded=fprintf(f,"%d %d\n",int(getpid()),previousPower)>0;if(fclose(f))recorded=false;
  if(!recorded){remove(Owner);error="Cannot record USB role ownership";state=4;next=now+2;return;}
  policy.owned=true;
  if(!trigger(Host)||!writeValue(Power,1)||readLine(Role)!="usb_host"){restore();error="Cannot enable USB host mode";state=4;next=now+2;return;}
  error.clear();state=3;policy.detachedSince=-1;return;
 }
 state=!error.empty()?4:UsbRolePolicy::status(active,role,link);
#else
 (void)active;(void)now;
#endif
}
}
