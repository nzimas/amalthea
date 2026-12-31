// The BLUETOOTH page (DEVICE SETTINGS > BLUETOOTH): its switches, connecting and forgetting a
// controller, the settings file, and the screens.
#include "core.hpp"
#include "bluetooth.hpp"
#include <algorithm>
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
  e.action(Action::Down);check(e.deviceItem==1,"down reaches SCREEN OFF");
  check(e.device.screenMinutes==5&&e.device.powerMinutes==30,"screen off after 5 minutes, power off after 30, by default");
  e.action(Action::Left);check(e.device.screenMinutes==5,"5 minutes is the shortest SCREEN OFF");
  for(int i=0;i<20;i++)e.action(Action::Right);check(e.device.screenMinutes==60,"60 the longest");
  check(e.device.powerMinutes==60,"POWER OFF follows SCREEN OFF up: never before the screen goes dark");
  e.action(Action::Down);check(e.deviceItem==2,"down reaches POWER OFF");
  e.action(Action::Left);check(e.device.powerMinutes==60,"POWER OFF cannot go below SCREEN OFF");
  e.action(Action::Up);for(int i=0;i<9;i++)e.action(Action::Left);check(e.device.screenMinutes==15&&e.device.powerMinutes==60,"lowering SCREEN OFF leaves POWER OFF");
  e.action(Action::Down);for(int i=0;i<9;i++)e.action(Action::Left);check(e.device.powerMinutes==30,"30 minutes is the shortest POWER OFF");
  e.action(Action::Down);check(e.deviceItem==0,"the SCREEN tab wraps: three rows");
  {IdleWatch w;DeviceSettings d;d.screenMinutes=5;d.powerMinutes=30;w.touch(1000);
   check(!w.screenDue(1000+5*60000-1,d)&&w.screenDue(1000+5*60000,d),"the screen goes dark 5 minutes after the last button");
   w.dark=true;check(!w.screenDue(1000+6*60000,d)&&!w.powerDue(1000+29*60000,d)&&w.powerDue(1000+30*60000,d),"and the Brick powers off at 30");
   check(w.touch(2000)&&!w.dark,"a button wakes the dark screen (and only wakes it)");check(!w.touch(2100),"the next one acts");
   check(!w.powerDue(2000+29*60000,d),"every button starts the count again");
   check(!w.plugged(3000,false),"staying on the battery changes nothing");
   w.dark=true;check(w.plugged(4000,true)&&!w.dark,"plugging in lights a dark screen");
   check(!w.screenDue(4000+90*60000,d)&&!w.powerDue(4000+90*60000,d),"on outside power neither count comes");
   check(!w.plugged(5000,false)&&!w.screenDue(5000+5*60000-1,d)&&w.screenDue(5000+5*60000,d),"unplugged, the count starts again from then");}
  e.action(Action::NextTrack);check(e.page==Page::Bluetooth&&e.deviceTab==SettingsBluetooth&&e.bluetoothItem==0,"F2: the BLUETOOTH tab");
  check(!e.bluetooth.enabled,"Bluetooth starts off");
  e.action(Action::Enter);check(e.bluetooth.enabled,"enter switches it on");
  e.action(Action::Down);check(e.bluetoothItem==BluetoothSideItem&&e.bluetoothSide==BluetoothMidi,"MIDI | AUDIO, at MIDI");
  e.action(Action::Right);check(e.bluetoothSide==BluetoothSound&&e.bluetoothCount()==BluetoothRows,"right: AUDIO, without MIDI's switches");
  e.action(Action::Left);check(e.bluetoothSide==BluetoothMidi&&e.bluetoothCount()==BluetoothRows+BluetoothToggles,"left: MIDI");
  for(int k=0;k<4;k++)e.action(Action::Down);e.action(Action::Left);
  check(!e.bluetooth.followClock&&e.bluetooth.clockOut&&e.bluetooth.notesOut,"left switches FOLLOW CLOCK off");
  e.action(Action::Right);check(e.bluetooth.followClock,"right switches it on");
  {Editor f=e;f.bluetoothFound({{"OXI ONE BLE","D1:00:00:00:00:01",2},{"BOOMBOX","00:1A:7D:DA:71:13",0,false,false,false,true}});
   check(f.bluetoothItem==e.bluetoothItem+1,"a device found: the cursor stays on FOLLOW CLOCK");
   f.bluetoothItem=BluetoothRows;f.bluetoothFound({{"KEYS","C0:00:00:00:00:01",2},{"OXI ONE BLE","D1:00:00:00:00:01",2}});check(f.bluetoothItem==BluetoothRows+1,"and on a device whose place moved");
   f.bluetoothFound({{"KEYS","C0:00:00:00:00:01",2}});check(f.bluetoothItem==BluetoothSearchItem,"a device gone: SEARCH, not its neighbour");}
  {Editor f=e;f.bluetooth.remembered="D1:00:00:00:00:01";f.bluetoothFound({{"OXI ONE BLE","D1:00:00:00:00:01",2,true}});check(f.notice.empty(),"linked: nothing to say");
   f.bluetoothFound({{"OXI ONE BLE","D1:00:00:00:00:01",2,false,false,false,false,false,true}});check(f.notice=="OXI ONE BLE LOST","a controller that drops is said");
   f.notice.clear();f.bluetoothFound({{"OXI ONE BLE","D1:00:00:00:00:01",2,true}});f.bluetooth.remembered.clear();f.bluetoothFound({{"OXI ONE BLE","D1:00:00:00:00:01",2}});check(f.notice.empty(),"let go by hand: not said");}
  e.bluetoothView.power=BluetoothView::On;
  e.bluetoothView.devices={{"MICROKEY AIR","C0:11:22:33:44:55",2,false,false,false},{"","4A:00:00:00:00:01",1,true,false,true}};
  {std::vector<BluetoothView::Device> t{{"SOUNDMATE","41:42:DA:4C:90:EA"},{"EDIFIER","00:11:00:00:00:01"},{"SOUNDMATE","41:42:80:20:B1:F2"}};numberTwins(t);
   check(t[2].name=="SOUNDMATE 1"&&t[0].name=="SOUNDMATE 2"&&t[1].name=="EDIFIER","two pairs of one name: numbered by their addresses, the others as they are");}
  e.bluetoothItem=BluetoothSideItem;e.action(Action::Down);check(e.bluetoothItem==BluetoothSearchItem,"SEARCH follows MIDI | AUDIO");
  e.action(Action::Enter);check(e.bluetoothSearch==1&&e.bluetoothCommand.serial==0,"enter on SEARCH looks (and connects nothing)");
  e.action(Action::Down);check(e.bluetoothItem==BluetoothRows,"the devices follow SEARCH");
  e.action(Action::Enter);
  check(e.bluetoothCommand.serial==1&&e.bluetoothCommand.connect&&e.bluetoothCommand.address=="C0:11:22:33:44:55"&&e.bluetoothCommand.type==2,"enter connects to a controller");
  check(e.bluetooth.remembered=="C0:11:22:33:44:55"&&e.bluetooth.rememberedType==2,"and remembers it");
  e.bluetoothView.devices[0].connected=true;e.action(Action::Enter);
  check(e.bluetoothCommand.serial==2&&!e.bluetoothCommand.connect&&e.bluetooth.remembered.empty(),"enter on a linked controller disconnects and forgets it");
  e.action(Action::Down);e.action(Action::Enter);
  check(e.bluetoothCommand.serial==3&&!e.bluetoothCommand.connect&&e.bluetoothCommand.address=="4A:00:00:00:00:01","a computer linked to the Brick can be dropped");
  e.action(Action::Right);check(e.bluetoothSide==BluetoothSound&&e.bluetoothItem==BluetoothSearchItem&&e.bluetoothListed().empty(),"AUDIO lists no MIDI device");
  // a speaker: ENTER plays the stereo output there (type 0) and remembers it as THE speaker; again: not any more
  e.bluetoothView.devices.push_back({"BOOMBOX","00:1A:7D:DA:71:13",0,false,false,false,true,false});
  e.action(Action::Down);e.action(Action::Enter);
  check(e.bluetoothCommand.serial==4&&e.bluetoothCommand.connect&&e.bluetoothCommand.type==0&&e.bluetooth.speakers==std::vector<std::string>{"00:1A:7D:DA:71:13"}&&e.bluetooth.remembered.empty(),"enter on a speaker plays to it and remembers it");
  // (build 158) a second speaker plays too; a third waits
  e.bluetoothView.devices.push_back({"JAMBOX","00:1A:7D:DA:71:14",0,false,false,false,true,false});
  e.bluetoothView.devices.push_back({"PILL","00:1A:7D:DA:71:15",0,false,false,false,true,false});
  e.action(Action::Down);e.action(Action::Enter);
  check(e.bluetoothCommand.serial==5&&e.bluetoothCommand.connect&&e.bluetooth.speakers.size()==2&&e.bluetooth.speakers[1]=="00:1A:7D:DA:71:14","enter on a second speaker: both play");
  e.bluetoothView.devices[2].connected=e.bluetoothView.devices[2].streaming=true;e.bluetoothView.devices[3].connecting=true;
  e.action(Action::Down);e.action(Action::Enter);
  check(e.bluetoothCommand.serial==5&&e.bluetooth.speakers.size()==2&&e.notice=="TWO SPEAKERS PLAY ALREADY","a third speaker waits: two at most");
  {Editor f=e;f.bluetoothView.devices[3].connecting=false;f.notice.clear();f.action(Action::Enter);   // the second one off, out of reach
   check(f.bluetoothCommand.serial==6&&f.bluetoothCommand.connect&&f.bluetooth.speakers==std::vector<std::string>{"00:1A:7D:DA:71:13","00:1A:7D:DA:71:15"}&&f.notice.empty(),
         "a chosen speaker that is not there gives its place to the new one");}
  e.action(Action::Up);e.action(Action::Up);
  e.action(Action::Enter);
  check(e.bluetoothCommand.serial==6&&!e.bluetoothCommand.connect&&e.bluetoothCommand.type==0&&e.bluetooth.speakers==std::vector<std::string>{"00:1A:7D:DA:71:14"},"enter on a playing speaker lets it go; the other plays on");
  {Editor f=e;f.notice.clear();for(auto &d:f.bluetoothView.devices)if(d.audio)d.connected=true;f.bluetoothItem=BluetoothSearchItem;const auto n=f.bluetoothSearch;f.action(Action::Enter);
   check(f.bluetoothSearch==n&&f.notice=="TWO SPEAKERS PLAY ALREADY","no search for a third speaker");}
  e.bluetoothView.devices.resize(3);e.bluetoothItem=BluetoothRows;
  e.action(Action::Down);check(e.bluetoothItem==0,"the list wraps");
  e.bluetooth.enabled=false;e.action(Action::Up);check(e.bluetoothItem==0&&e.bluetoothCount()==1,"switched off, only the switch is there");
  e.action(Action::NextTrack);check(e.page==Page::Device&&e.deviceTab==SettingsUsb,"F2: the USB tab");
  check(!e.device.usbAudio,"USB AUDIO starts off");e.action(Action::Enter);check(e.device.usbAudio,"ENTER switches it on");
  e.action(Action::Left);check(!e.device.usbAudio,"LEFT off");e.action(Action::Up);check(!e.device.usbAudio&&e.deviceTab==SettingsUsb&&e.usbItem==1,"UP: USB DRIVE");e.action(Action::Left);check(!e.driveRequest,"off already");e.action(Action::Right);check(e.driveRequest==1&&!e.device.usbAudio,"RIGHT: the card to the computer");e.driveRequest=0;
  e.action(Action::NextTrack);check(e.page==Page::Wifi&&e.deviceTab==SettingsWifi,"F2: the WI-FI tab");
  e.action(Action::NextTrack);check(e.page==Page::Device&&e.deviceTab==SettingsScreen,"F2 wraps to SCREEN");
  e.action(Action::PrevTrack);check(e.page==Page::Wifi,"F1 goes back round");
  e.action(Action::Cancel);check(e.page==Page::Dashboard,"CANCEL leaves the settings (from the tracker: its dashboard)");
  // Leaving an appliance keeps the radio's settings and the commands already counted.
  e.bluetooth.enabled=true;e.externalBpm=128;auto kept=e.bluetooth;e.leaveAppliance();
  check(e.bluetooth==kept&&e.bluetoothCommand.serial==6&&e.externalBpm==128,"settings survive leaving an appliance");
  // An incoming clock's tempo leads the tracker without touching the session.
  Editor t;t.project.bpm=100;t.externalBpm=126;check(t.previewProject().bpm==126&&t.project.bpm==100,"the played tempo follows the clock; the session keeps its own");
  // (build 158) The output for two speakers: each its own reader, both the same sound, in step; the room left is the
  // slower one's; one let go, the other plays on.
  {
    BluetoothAudio a;float block[512];
    for(int i=0;i<256;i++){block[2*i]=float(i)/256;block[2*i+1]=-float(i)/256;}
    a.push(block,256);check(a.available(0)==0&&!a.taking(),"no speaker playing: nothing kept");
    a.take(true,0);a.push(block,256);check(a.available(0)==256,"speaker 1 takes the output");
    a.take(true,1);check(a.available(1)==256,"speaker 2 starts where speaker 1 is: the two in step");
    a.push(block,256);
    float one[1024],two[1024];
    check(a.pop(one,512,0)==512&&a.pop(two,512,1)==512&&std::equal(one,one+1024,two),"both get the same sound");
    for(int k=0;k<BluetoothAudio::Size/256+2;k++){a.push(block,256);float x[512];a.pop(x,256,0);}
    check(a.overruns.load()>0,"the slower speaker decides the room left (it overruns, the faster does not run ahead of it)");
    a.take(false,1);const auto before=a.overruns.load();
    for(int k=0;k<8;k++){a.push(block,256);float x[512];a.pop(x,256,0);}
    check(a.overruns.load()==before&&a.taking()&&a.taking(0)&&!a.taking(1),"speaker 2 let go: speaker 1 plays on");
  }
  // The settings file.
  auto dir=std::filesystem::temp_directory_path()/"amalthea-bluetooth-test";std::filesystem::remove_all(dir);
  auto path=(dir/"bluetooth.amalthea").string();std::string error;
  BluetoothSettings s;s.enabled=true;s.clockOut=false;s.followClock=false;s.remembered="C0:11:22:33:44:55";s.rememberedType=2;s.speakers={"00:1A:7D:DA:71:13","00:1A:7D:DA:71:14"};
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
  for(int width:{640,1024})for(int view=0;view<6;view++){
    Editor v;v.bluetooth.enabled=view!=0;v.bluetoothView.power=view==1?BluetoothView::Starting:view==4?BluetoothView::Failed:BluetoothView::On;
    v.bluetoothView.failure="BLUETOOTH DID NOT START";
    if(view>=2)v.bluetoothView.devices={{"BLE KEYS","C0:11:22:33:44:55",2,true,false,false},{"BOOMBOX","00:1A:7D:DA:71:13",0,true,false,false,true,true},{"BLE PADS","D1:22:33:44:55:66",2,false,true,false},{"STUDIO MAC","4A:00:00:00:00:01",1,true,false,true},{"HEADPHONES","00:1B:66:00:00:01",0,false,false,false,true,false}};
    v.page=view==3?Page::Device:Page::Bluetooth;v.deviceTab=view==3?SettingsUsb:SettingsBluetooth;v.device.usbAudio=true;v.bluetoothItem=view==2?3:view==5?1:0;v.bluetoothSide=view==5?BluetoothSound:BluetoothMidi;v.externalBpm=view==2?124:0;
    if(view==3){v.usbName="LILLIPUT";v.usbDetail="6 CHANNELS";}
    Canvas c(width,width*3/4);drawUI(c,v,stats);
    for(auto pixel:c.pixels)check((pixel>>24)==255,"the BLUETOOTH screens render opaque");
    if(shots&&width==1024)writePPM(c,std::string(shots)+"/bluetooth-"+std::to_string(view)+".ppm");
  }
  // The general settings from the home screen: a short Bank press; Back, Home and Cancel return home.
  {
    Editor h;h.page=Page::Appliances;h.splash=false;
    h.action(Action::Patterns);check(h.page==Page::Device&&h.homeSettings&&h.deviceItem==0,"Bank on the home screen opens the settings");
    h.action(Action::Back);check(h.page==Page::Appliances&&!h.homeSettings,"Back returns home");
    h.action(Action::Patterns);h.action(Action::Patterns);check(h.page==Page::Appliances&&!h.homeSettings,"Bank again returns home (not to the PATTERNS page)");
    h.action(Action::Patterns);h.action(Action::NextTrack);check(h.page==Page::Bluetooth,"BLUETOOTH from there");
    h.action(Action::NextTrack);h.action(Action::NextTrack);check(h.page==Page::Wifi,"on to WI-FI");
    h.action(Action::Back);check(h.page==Page::Appliances&&!h.homeSettings,"Back from any tab: home");
    h.action(Action::Patterns);h.action(Action::NextTrack);h.action(Action::Patterns);check(h.page==Page::Appliances,"Bank from any tab: home");
    h.action(Action::Patterns);h.action(Action::Home);check(h.page==Page::Appliances&&!h.homeSettings,"Home returns home");
    h.action(Action::Patterns);h.action(Action::Cancel);check(h.page==Page::Appliances,"Cancel returns home");
    h.action(Action::Enter);check(h.page==Page::Pattern&&!h.homeSettings,"the tracker still opens with Enter");
    // Nothing of the TRACKER is behind these settings, nor behind the home screen.
    Editor g;g.page=Page::Appliances;g.splash=false;check(g.atHome()&&!g.inTracker()&&g.recordSource()<0,"home: no appliance is open");
    g.action(Action::Patterns);check(g.atHome()&&!g.inTracker()&&g.recordSource()<0,"its SETTINGS: neither");
    for(auto a:{Action::Play,Action::Master,Action::Mixer,Action::Session,Action::TrackSettings,Action::RandomizeColumn,Action::Undo,Action::Redo,Action::Rows})
      {g.action(a);check(g.page==Page::Device&&g.homeSettings&&!g.playing&&g.exitStage==Editor::ExitStage::None&&!g.inLifeblood(),"no button of the TRACKER's works in SETTINGS from home");}
    g.action(Action::Shift2Down);g.action(Action::ShiftDown);check(g.exitStage==Editor::ExitStage::None,"FUNC + SHIFT: nothing to leave");
    g.action(Action::ShiftUp);g.action(Action::Shift2Up);g.action(Action::ShiftDown);g.action(Action::ColumnSettings);check(g.recordRequests==0,"SHIFT + A arms no recorder");g.action(Action::ShiftUp);
    if(g.page!=Page::Appliances)g.action(Action::Back);
    g.action(Action::PowerPrompt);g.action(Action::Home);check(g.page==Page::Appliances&&!g.powerPrompt,"HOME closes the power menu where it opened");
    g.action(Action::Enter);check(g.inTracker()&&!g.atHome(),"opened, it is the TRACKER");
    Editor d;d.page=Page::Device;d.action(Action::Cancel);check(d.page==Page::Dashboard,"from the tracker's dashboard, Cancel still returns there");
    Editor v;v.page=Page::Appliances;v.splash=false;v.action(Action::Patterns);Canvas c(1024,768);drawUI(c,v,stats);
    if(shots)writePPM(c,std::string(shots)+"/home-settings.ppm");
  }
  // FIND UPDATE: the WI-FI tab's second row; ENTER asks for a check (once at a time), a found build opens the dialog here.
  {
    Editor f;f.page=Page::Appliances;f.splash=false;f.action(Action::Patterns);
    f.action(Action::PrevTrack);check(f.page==Page::Wifi,"F1 from SCREEN: WI-FI");f.action(Action::Down);
    check(f.wifiItem==WifiFindItem,"down reaches FIND UPDATE");
    f.action(Action::Enter);check(f.update.find==Editor::UpdateOffer::Looking&&f.update.finds==1,"ENTER looks for an update");
    f.action(Action::Enter);check(f.update.finds==1,"not twice at once");
    f.action(Action::Down);check(f.wifiItem==0,"and down wraps to WI-FI (off: no networks)");
    f.update.find=Editor::UpdateOffer::UpToDate;f.wifiItem=WifiFindItem;Canvas c(1024,768);drawUI(c,f,stats);
    if(shots)writePPM(c,std::string(shots)+"/find-update.ppm");
    f.update.state=Editor::UpdateOffer::Offered;f.update.available=AMALTHEA_BUILD+1;f.update.yes=true;
    check(f.updateDialog(),"a found build is offered on the WI-FI tab");
    f.action(Action::Right);check(!f.update.yes,"the dialog takes the cursor");
    f.action(Action::Enter);check(f.update.state==Editor::UpdateOffer::None&&f.page==Page::Wifi,"NO closes it, back on the settings");
  }
  puts("bluetooth page ok");
}
