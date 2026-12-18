#include "usb_role.hpp"
#include "usb_audio_out.hpp"
#include <algorithm>
#include <atomic>
#include <fstream>
#include <cstdio>
#include <cstdlib>
#include <vector>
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
// What is on the port, as UsbRolePolicy::phone asks.
bool phoneEnumerated(std::string&what){
 DIR*d=opendir("/sys/bus/usb/devices");if(!d)return false;std::vector<int> classes;bool elektron=false;what.clear();
 while(auto*e=readdir(d)){
  const std::string n=e->d_name,at="/sys/bus/usb/devices/"+n;if(n[0]<'0'||n[0]>'9')continue;
  if(n.find(':')==std::string::npos){elektron|=readLine((at+"/idVendor").c_str())=="1935";continue;}
  if(n.find("-0:")!=std::string::npos)continue;   // (the port's own hub)
  const auto c=readLine((at+"/bInterfaceClass").c_str());if(c.empty())continue;
  classes.push_back(int(strtol(c.c_str(),nullptr,16)));what+=" "+c;
 }
 closedir(d);return UsbRolePolicy::phone(classes,elektron);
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
 if(active||!claims)applyTypeC(UsbRolePolicy::typeC(active,policy.owned,sourceOnly,hold&&dualTry,yielded));
 if(!hold)dualTry=false;
 auto role=readLine(Role);if(role.empty()){state=0;return;}
 auto link=readLine(Link);auto action=policy.update(active,role,link,now);
 if(policy.owned&&role=="usb_device"&&!active){
  if(writeValue(Power,previousPower)){policy.owned=false;remove(Owner);error.clear();state=0;}
  else {error="Cannot restore USB port power";state=4;}
  return;
 }
 if(sourceOnly){   // (the OUTBOX's part looks after it: one of the two is enough, and it always runs)
  if(!UsbRolePolicy::stray(role,policy.owned,access(Owner,F_OK)==0,role=="usb_host"&&deviceEnumerated()))straySince=-1;
  else if(straySince<0)straySince=now;
  else if(now-straySince>=1){
   straySince=-1;fprintf(stderr,"USB-C: the system turned the port host; device mode again\n");
   writeValue(Power,0);trigger(Device);policy.detachedSince=-1;state=0;next=now+1;return;
  }
 }
 if(action==UsbRoleAction::Device){restore();state=error.empty()?0:4;return;}
 // A computer or a phone plugged in while we host becomes our sink (it charges) but never
 // enumerates (it won't be a USB device). Hand the port back, as a sink, so it can host us.
 // A computer behind a powered hub is a SOURCE too: as SOURCE only we never see it, and would host for ever
 // (the Brick gone from the computer until a reboot). Nothing enumerated for a while: the port back for a moment.
 if(policy.owned&&role=="usb_host"){
  std::string what;
  if(deviceEnumerated()){
   sinkSince=emptySince=-1;cycling=false;holdFor=8;
   if(!phoneEnumerated(what))phoneSince=-1;
   else if(phoneSince<0)phoneSince=now;
   else if(now-phoneSince>=1.5){   // (SETTINGS > USB too: there is nothing more to look for)
    fprintf(stderr,"USB-C: a phone is on the port (interfaces%s); device mode, so that it hosts us\n",what.c_str());
    phoneSince=-1;previousPower=0;restore();yielded=toPhone=true;apartSince=-1;holdUntil=now+30;
    policy.detachedSince=-1;state=error.empty()?0:4;return;
   }
  }
  else{
   if(emptySince<0)emptySince=now;
   if(ccState()==6){if(sinkSince<0)sinkSince=now;}else sinkSince=-1;
   const bool sink=sinkSince>=0&&now-sinkSince>=UsbRolePolicy::yieldAfter(sourceOnly);
   if(hold){if(now-emptySince>=6){dualTry=!dualTry;emptySince=now;}sinkSince=-1;}
   else if(sink||(sourceOnly&&now-emptySince>=6)){
    if(sink)fprintf(stderr,"USB-C: a sink attached but nothing enumerated; returning to device mode for a computer or a phone\n");
    else if(!cycling)fprintf(stderr,"USB-C: nothing enumerated while hosting; device mode now and then, for a computer\n");
    // each empty attempt waits longer for the next (8, 16, 32, then 60 s): the 5 V the Brick gives as host goes into a
    // powered hub's port too, and a hub may shut itself down for it
    cycling=!sink;sinkSince=emptySince=-1;if(sink)previousPower=0;
    restore();yielded=true;holdUntil=now+(sink?30:holdFor);if(!sink)holdFor=std::min(holdFor*2,60.);
    policy.detachedSince=-1;state=error.empty()?0:4;return;
   }
  }
 }else emptySince=phoneSince=-1;
 const bool linked=link!="not attached"&&!link.empty(),looks=hold&&!toPhone;
 if(looks||linked){holdUntil=0;cycling=false;holdFor=8;}
 // (the link drops for a moment as the gadget is bound again: that is no unplugging)
 if(linked)apartSince=-1;else if(apartSince<0)apartSince=now;
 // (the pause is over and nobody took the port: ours again)
 if(yielded&&(looks||(now>=holdUntil&&!linked&&now-apartSince>=3)))yielded=toPhone=false;
 if(action==UsbRoleAction::Host&&(now<holdUntil||yielded))action=UsbRoleAction::None;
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
