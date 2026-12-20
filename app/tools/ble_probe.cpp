// Bluetooth LE MIDI on the Brick without the appliance: brings the radio up, advertises, prints
// what connects and every MIDI message, and sends a note (C3..) every two seconds to whatever
// takes MIDI. --scan lists BLE-MIDI devices and speakers; --connect AA:BB:CC:DD:EE:FF [type] connects to one;
// --speaker AA:BB:CC:DD:EE:FF plays a test tone (A 440, left, then E 660, right, alternating) to a speaker;
// --keys FILE keeps its pairing.
#include "bluetooth.hpp"
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <thread>
using namespace amalthea;
int main(int argc,char **argv){
  std::string assets="/mnt/UDISK/amalthea-linux/app/bluetooth",target,speaker,keys="/tmp/amalthea-probe-keys";int seconds=60;bool scan=false;uint8_t type=1;
  for(int i=1;i<argc;i++){
    if(!std::strcmp(argv[i],"--assets")&&i+1<argc)assets=argv[++i];
    else if(!std::strcmp(argv[i],"--seconds")&&i+1<argc)seconds=std::atoi(argv[++i]);
    else if(!std::strcmp(argv[i],"--scan"))scan=true;
    else if(!std::strcmp(argv[i],"--speaker")&&i+1<argc)speaker=argv[++i];
    else if(!std::strcmp(argv[i],"--keys")&&i+1<argc)keys=argv[++i];
    else if(!std::strcmp(argv[i],"--connect")&&i+1<argc){target=argv[++i];if(i+1<argc&&argv[i+1][0]!='-')type=uint8_t(std::atoi(argv[++i]));}
  }
  MidiPort port;Bluetooth bt(port,assets,"AMALTHEA");
  bt.keys(keys);if(!speaker.empty()){std::vector<std::string> list;size_t at=0;while(at<=speaker.size()){size_t comma=speaker.find(',',at);list.push_back(speaker.substr(at,comma-at));if(comma==std::string::npos)break;at=comma+1;}bt.rememberSpeakers(list);}   // (--speaker A or A,B)
  bt.enable(true);bt.scan(scan?Bluetooth::LookAll:Bluetooth::LookNowhere);
  // the test tone, fed as the audio thread would (256 frames every 5.8 ms)
  std::atomic<bool> toneRun{true};
  std::thread tone([&]{
    float b[512];double ph=0;long n=0;auto next=std::chrono::steady_clock::now();
    while(toneRun){
      for(int i=0;i<256;i++,n++){const bool left=(n/44100)%2==0;ph+=2*M_PI*(left?440:660)/44100;const float v=float(.3*std::sin(ph));b[i*2]=left?v:0;b[i*2+1]=left?0:v;}
      bluetoothAudio().push(b,256);next+=std::chrono::microseconds(5805);std::this_thread::sleep_until(next);
    }
  });
  auto start=std::chrono::steady_clock::now();uint64_t shown=~0ull;bool asked=false;int note=0;
  auto ms=[]{return uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());};
  auto nextNote=start+std::chrono::seconds(2);uint32_t starts=0,stops=0;float bpm=0;
  while(std::chrono::steady_clock::now()-start<std::chrono::seconds(seconds)){
    auto s=bt.status();
    if(s.serial!=shown){
      shown=s.serial;
      const char *power[]={"OFF","STARTING","ON","FAILED"};
      std::printf("[%5.1f] power %s %s scanning %d\n",std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count(),power[int(s.power)],s.failure.c_str(),s.scanning);
      if(!s.audioFailure.empty())std::printf("   speaker: %s\n",s.audioFailure.c_str());
      for(auto &d:s.found)std::printf("   found %s %-20s type %u rssi %d%s%s%s%s\n",d.address.c_str(),d.name.c_str(),d.addressType,d.rssi,d.audio?" SPEAKER":"",d.connected?" CONNECTED":"",d.connecting?" connecting":"",d.streaming?" PLAYING":"");
      for(auto &l:s.links)std::printf("   link %s %s %s%s\n",l.address.c_str(),l.name.c_str(),l.central?"(Brick is central)":"(Brick is peripheral)",l.ready?" MIDI":"");
      std::fflush(stdout);
    }
    if(!target.empty()&&!asked&&s.power==BluetoothStatus::Power::On){bt.connect(target,type);asked=true;}
    MidiEvent e;
    while(port.in.pop(e)){std::printf("   MIDI in:");for(int i=0;i<e.length;i++)std::printf(" %02X",e.bytes[i]);std::printf("\n");std::fflush(stdout);}
    if(port.starts!=starts||port.stops!=stops){starts=port.starts;stops=port.stops;std::printf("   transport: %u starts, %u stops\n",starts,stops);std::fflush(stdout);}
    if(std::abs(port.clockBpm-bpm)>.5f){bpm=port.clockBpm;std::printf("   clock %.2f BPM\n",double(bpm));std::fflush(stdout);}
    if(std::chrono::steady_clock::now()>=nextNote){
      nextNote+=std::chrono::seconds(2);
      if(port.connected){
        uint8_t n=uint8_t(48+note++%12);
        MidiEvent on;on.length=3;on.bytes[0]=0x90;on.bytes[1]=n;on.bytes[2]=100;on.milliseconds=ms();port.out.push(on);
        MidiEvent off=on;off.bytes[0]=0x80;off.bytes[2]=0;off.milliseconds=ms()+200;port.out.push(off);
        std::printf("   MIDI out: note %u\n",n);std::fflush(stdout);
      }
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(5));
  }
  toneRun=false;tone.join();
  if(bluetoothAudio().overruns)std::printf("   %u blocks dropped before the radio\n",bluetoothAudio().overruns.load());
  bt.enable(false);std::this_thread::sleep_for(std::chrono::milliseconds(1500));
  std::puts("done");
}
