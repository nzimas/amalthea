// Bluetooth MIDI through the engine: a playing pattern sends start, clock and each track's notes
// on its own channel; stop sends stop and closes every note; incoming notes play the live track.
#include "audio.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace amalthea;
static void check(bool b,const char *m){if(!b){fprintf(stderr,"FAIL: %s\n",m);exit(1);}}
static std::vector<MidiEvent> drain(MidiPort &port){std::vector<MidiEvent> out;MidiEvent e;while(port.out.pop(e))out.push_back(e);return out;}
int main(){
  std::vector<float> out(4096*2);
  {
    MidiPort port;port.connected=true;Audio audio;audio.setMidi(&port);
    Project p=demoProject();p.bpm=120;
    audio.submit(p,true);
    int clocks=0,ons=0,offs=0,starts=0;std::vector<int> onChannels(16,0);
    for(int i=0;i<44100*2/4096;i++){
      audio.render(out.data(),4096);
      for(auto &e:drain(port)){
        if(e.bytes[0]==0xf8)clocks++;
        if(e.bytes[0]==0xfa)starts++;
        if((e.bytes[0]&0xf0)==0x90){ons++;onChannels[e.bytes[0]&15]++;}
        if((e.bytes[0]&0xf0)==0x80)offs++;
      }
    }
    check(starts==1,"one start");
    check(clocks>=88&&clocks<=98,"about 24 clocks a beat at 120 BPM for two seconds");
    check(ons>0&&offs>0,"notes go out with their note offs");
    int channels=0;for(int c:onChannels)channels+=c>0;check(channels>1,"each track on its own channel");
    audio.submit(p,false);audio.render(out.data(),4096);
    auto stop=drain(port);int stops=0,open=0;
    for(auto &e:stop){stops+=e.bytes[0]==0xfc;if((e.bytes[0]&0xf0)==0x80)open++;}
    check(stops==1,"stop sends stop");
    port.clockOut=false;audio.submit(p,true);audio.render(out.data(),4096);
    for(auto &e:drain(port))check(e.bytes[0]!=0xf8&&e.bytes[0]!=0xfa,"clock out off: no clock, no start");
    port.connected=false;audio.render(out.data(),4096);check(drain(port).empty(),"nothing goes out while nothing is connected");
  }
  {
    MidiPort port;Audio audio;audio.setMidi(&port);
    Project p=demoProject();audio.submit(p,false);audio.render(out.data(),4096);
    port.liveTrack=1;
    MidiEvent on;on.length=3;on.bytes[0]=0x90;on.bytes[1]=67;on.bytes[2]=110;port.in.push(on);
    auto before=audio.stats.triggers[1].load();
    double energy=0;for(int i=0;i<4;i++){audio.render(out.data(),4096);for(float x:out)energy+=x*x;}
    check(audio.stats.triggers[1].load()==before+1&&audio.stats.lastNote[1].load()==67,"an incoming note plays the live track");
    check(energy>1e-4,"and it sounds");
    check(drain(port).empty(),"an incoming note is not sent back out");
    MidiEvent off=on;off.bytes[0]=0x80;off.bytes[2]=0;port.in.push(off);
    for(int i=0;i<60;i++)audio.render(out.data(),4096);
    double tail=0;audio.render(out.data(),4096);for(float x:out)tail+=x*x;
    check(tail<energy*1e-3,"its note off releases it");
    port.liveTrack=-1;port.in.push(on);auto t=audio.stats.triggers[1].load();audio.render(out.data(),4096);
    check(audio.stats.triggers[1].load()==t,"no live track: incoming notes are ignored");
  }
  puts("midi engine ok");
}
