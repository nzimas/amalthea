// The BLUETOOTH page (DEVICE SETTINGS > BLUETOOTH): its switches, connecting and forgetting a
// controller, the settings file, and the screens.
#include "core.hpp"
#include "ui.hpp"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
using namespace amalthea;
static void check(bool b,const char *m){if(!b){fprintf(stderr,"FAIL: %s\n",m);exit(1);}}
int main(){
  Editor e;e.page=Page::Device;
  e.action(Action::Left);check(e.device.brightness==95,"brightness still answers left and right");
  e.action(Action::Down);check(e.deviceItem==1,"down reaches BLUETOOTH");
  e.action(Action::Left);check(e.device.brightness==95,"and leaves the brightness alone");
  e.action(Action::Enter);check(e.page==Page::Bluetooth&&e.bluetoothItem==0,"enter opens the BLUETOOTH page");
  check(!e.bluetooth.enabled,"Bluetooth starts off");
  e.action(Action::Enter);check(e.bluetooth.enabled,"enter switches it on");
  e.action(Action::Down);e.action(Action::Down);e.action(Action::Down);e.action(Action::Left);
  check(!e.bluetooth.followClock&&e.bluetooth.clockOut&&e.bluetooth.notesOut,"left switches FOLLOW CLOCK off");
  e.action(Action::Right);check(e.bluetooth.followClock,"right switches it on");
  e.bluetoothView.power=BluetoothView::On;
  e.bluetoothView.devices={{"MICROKEY AIR","C0:11:22:33:44:55",2,false,false,false},{"","4A:00:00:00:00:01",1,true,false,true}};
  e.action(Action::Down);check(e.bluetoothItem==4,"the devices follow the switches");
  e.action(Action::Enter);
  check(e.bluetoothCommand.serial==1&&e.bluetoothCommand.connect&&e.bluetoothCommand.address=="C0:11:22:33:44:55"&&e.bluetoothCommand.type==2,"enter connects to a controller");
  check(e.bluetooth.remembered=="C0:11:22:33:44:55"&&e.bluetooth.rememberedType==2,"and remembers it");
  e.bluetoothView.devices[0].connected=true;e.action(Action::Enter);
  check(e.bluetoothCommand.serial==2&&!e.bluetoothCommand.connect&&e.bluetooth.remembered.empty(),"enter on a linked controller disconnects and forgets it");
  e.action(Action::Down);e.action(Action::Enter);
  check(e.bluetoothCommand.serial==3&&!e.bluetoothCommand.connect&&e.bluetoothCommand.address=="4A:00:00:00:00:01","a computer linked to the Brick can be dropped");
  e.action(Action::Down);check(e.bluetoothItem==0,"the list wraps");
  e.bluetooth.enabled=false;e.action(Action::Up);check(e.bluetoothItem==BluetoothToggles-1,"switched off, only the switches are listed");
  e.action(Action::Cancel);check(e.page==Page::Device&&e.deviceItem==1,"back returns to DEVICE SETTINGS");
  // Leaving an appliance keeps the radio's settings and the commands already counted.
  e.bluetooth.enabled=true;e.externalBpm=128;auto kept=e.bluetooth;e.leaveAppliance();
  check(e.bluetooth==kept&&e.bluetoothCommand.serial==3&&e.externalBpm==128,"settings survive leaving an appliance");
  // An incoming clock's tempo leads the tracker without touching the session.
  Editor t;t.project.bpm=100;t.externalBpm=126;check(t.previewProject().bpm==126&&t.project.bpm==100,"the played tempo follows the clock; the session keeps its own");
  // The settings file.
  auto dir=std::filesystem::temp_directory_path()/"amalthea-bluetooth-test";std::filesystem::remove_all(dir);
  auto path=(dir/"bluetooth.amalthea").string();std::string error;
  BluetoothSettings s;s.enabled=true;s.clockOut=false;s.followClock=false;s.remembered="C0:11:22:33:44:55";s.rememberedType=2;
  check(saveBluetoothSettings(s,path,error),"settings save");
  BluetoothSettings back;check(loadBluetoothSettings(back,path,error)&&back==s,"and read back");
  {std::ofstream f(path,std::ios::app);f<<"future=7\nremember=bad\n";}
  check(loadBluetoothSettings(back,path,error)&&back.enabled&&back.remembered=="C0:11:22:33:44:55","unknown keys and a bad address are ignored");
  {std::ofstream f(path);f<<"AMDV3";}check(!loadBluetoothSettings(back,path,error),"another file is refused");
  s.remembered="nonsense";check(!saveBluetoothSettings(s,path,error),"a bad address is not written");
  std::filesystem::remove_all(dir);
  // Screens, opaque at both resolutions; PPMs for a look when asked.
  const char *shots=getenv("BLUETOOTH_SCREENSHOTS");
  AudioStats stats;
  for(int width:{640,1024})for(int view=0;view<5;view++){
    Editor v;v.bluetooth.enabled=view!=0;v.bluetoothView.power=view==1?BluetoothView::Starting:view==4?BluetoothView::Failed:BluetoothView::On;
    v.bluetoothView.failure="BLUETOOTH DID NOT START";
    if(view>=2)v.bluetoothView.devices={{"BLE KEYS","C0:11:22:33:44:55",2,true,false,false},{"BLE PADS","D1:22:33:44:55:66",2,false,true,false},{"STUDIO MAC","4A:00:00:00:00:01",1,true,false,true},{"BLE KNOBS","E2:33:44:55:66:77",2,false,false,false}};
    v.page=view==3?Page::Device:Page::Bluetooth;v.deviceItem=1;v.bluetoothItem=view==2?6:0;v.externalBpm=view==2?124:0;
    Canvas c(width,width*3/4);drawUI(c,v,stats);
    for(auto pixel:c.pixels)check((pixel>>24)==255,"the BLUETOOTH screens render opaque");
    if(shots&&width==1024)writePPM(c,std::string(shots)+"/bluetooth-"+std::to_string(view)+".ppm");
  }
  // The general settings from the home screen: a short Bank press; Back, Home and Cancel return home.
  {
    Editor h;h.page=Page::Appliances;h.splash=false;
    h.action(Action::Patterns);check(h.page==Page::Device&&h.homeSettings&&h.deviceItem==0,"Bank on the home screen opens the settings");
    h.action(Action::Back);check(h.page==Page::Appliances&&!h.homeSettings,"Back returns home");
    h.action(Action::Patterns);h.action(Action::Down);h.action(Action::Enter);check(h.page==Page::Bluetooth,"BLUETOOTH from there");
    h.action(Action::Back);check(h.page==Page::Device,"Back steps to DEVICE SETTINGS");
    h.action(Action::Back);check(h.page==Page::Appliances,"and then home");
    h.action(Action::Patterns);h.action(Action::Home);check(h.page==Page::Appliances&&!h.homeSettings,"Home returns home");
    h.action(Action::Patterns);h.action(Action::Cancel);check(h.page==Page::Appliances,"Cancel returns home");
    h.action(Action::Enter);check(h.page==Page::Pattern&&!h.homeSettings,"the tracker still opens with Enter");
    Editor d;d.page=Page::Device;d.action(Action::Cancel);check(d.page==Page::Dashboard,"from the tracker's dashboard, Cancel still returns there");
    Editor v;v.page=Page::Appliances;v.splash=false;v.action(Action::Patterns);Canvas c(1024,768);drawUI(c,v,stats);
    if(shots)writePPM(c,std::string(shots)+"/home-settings.ppm");
  }
  // FIND UPDATE: the fourth row; ENTER asks for a check (once at a time), a found build opens the dialog here.
  {
    Editor f;f.page=Page::Appliances;f.splash=false;f.action(Action::Patterns);
    for(int i=0;i<3;i++)f.action(Action::Down);
    check(f.deviceItem==3,"down three times reaches FIND UPDATE");
    f.action(Action::Enter);check(f.update.find==Editor::UpdateOffer::Looking&&f.update.finds==1,"ENTER looks for an update");
    f.action(Action::Enter);check(f.update.finds==1,"not twice at once");
    f.action(Action::Down);check(f.deviceItem==0,"and down wraps to BRIGHTNESS");
    f.update.find=Editor::UpdateOffer::UpToDate;f.deviceItem=3;Canvas c(1024,768);drawUI(c,f,stats);
    if(shots)writePPM(c,std::string(shots)+"/find-update.ppm");
    f.update.state=Editor::UpdateOffer::Offered;f.update.available=AMALTHEA_BUILD+1;f.update.yes=true;
    check(f.updateDialog(),"a found build is offered on DEVICE SETTINGS");
    f.action(Action::Right);check(!f.update.yes,"the dialog takes the cursor");
    f.action(Action::Enter);check(f.update.state==Editor::UpdateOffer::None&&f.page==Page::Device,"NO closes it, back on the settings");
  }
  puts("bluetooth page ok");
}
