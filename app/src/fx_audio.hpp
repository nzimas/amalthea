#pragma once
#include "audio.hpp"
#include "fx_rack.hpp"
#include "lifeblood.hpp"
#include "fx_source.hpp"
namespace amalthea {
class StudioRecorder;
// The network's limiter looks 64 frames (1.5 ms) ahead, so its mix comes out that much later than its lanes. They wait as long:
// a compressor reading the mix then acts on each lane where it should. They are turned down as the limiter turned the mix down
// (gain, a frame each): loud tracks would drive their channels' own limiters instead.
struct LaneDelay {
 static constexpr int Ahead=64;
 float held[16][Ahead*2]{};int at[16]{};
 void run(int k,float*lane,int frames,const float*gain){auto*h=held[k];int&p=at[k];for(int i=0;i<frames;i++){for(int c=0;c<2;c++){const float x=lane[i*2+c];lane[i*2+c]=h[p*2+c]*gain[i];h[p*2+c]=x;}p=(p+1)%Ahead;}}
};
class FxAudio {
 struct Impl;std::unique_ptr<Impl> impl;
public:
 explicit FxAudio(AudioStats&);~FxAudio();
 void activate(bool);bool active()const;
  void rest();   // off, and every processor let go: main thread, with the audio thread kept out (audio_door.hpp)
 void allowUsb(bool);   // USB AUDIO: off, the port never turns host for USB gear
 bool submit(const FxRack&,const DeviceSettings&);
 // LIFEBLOOD: the summed stereo input through a network. A new generation
 // crossfades from the previous network's processors to fresh ones; within a
 // generation, edges fade in and out and redrawn nodes dip briefly.
 // fadeIn, fadeOut: seconds its effects take to come in over the input when there were none, or when BYPASS ends, and to
 // leave it when they are cleared or bypassed (0: at once). One network after another crossfades as ever.
 // master: the session's EQ and compressor, on the whole output (kept under bypass).
 bool submit(const LifebloodNetwork&,int tempo,int mix,bool bypass,const DeviceSettings&,const LifebloodMaster&master=LifebloodMaster{},int fadeIn=0,int fadeOut=0);
 void render(float*,int);
 // LIFEBLOOD over a local source (every appliance's tracks), for SPEAKERS: also each of `many` output lanes
 // (stereo, before the mastering and the limiter; they sum to the network's mix). At most 256
 // frames. False when no network rendered them.
 // late: they wait for the mix and follow its limiter (LaneDelay); false: as they are, for a caller that has more to do to them first.
 bool render(float*,int frames,float (*lanes)[512],int many=6,bool late=true);
 // .. how far in the network was in that block, each frame (0 bypassed: a lane is its track as it came; 1 all network).
 const float*wetness()const;
 // .. and what its limiter took off the mix, each frame, for a caller running its own LaneDelay (1: nothing).
 const float*limiting()const;
 // PLEXUS, on the audio thread in place of render(): what comes in over USB, each track a stereo lane (at most 256
 // frames; the tracks there are, 0: nothing connected), and the bar of its clock (frames; 0: none runs).
 int capture(float (*lanes)[512],int frames);
 void hostBar(double&bar,double&at);
 // Synthetic transport entry point, also used by USB capture: packed stereo lanes.
 void feed(const float*,int frames,int channels,int rate);
 // Drop stale ingress and re-prime after a recovered capture discontinuity.
 void inputDiscontinuity();
 void midi(uint8_t,double seconds);
 // LIFEBLOOD: BIGORNA's effects (its state received in the last 3 s) run after the network.
 bool mirroring()const;
 // STUDIO: every rendered block goes to the recorder (FX RACK: mix and each live channel;
 // LIFEBLOOD: mix, the dry IN and the OUT).
 void setRecorder(StudioRecorder*);
 // LIFEBLOOD fed by a local source (nullptr: the FM1 over USB). While a source is set, the USB
 // capture is ignored and the bottom port is never turned into a host.
 void setSource(FxTrackSource*);
};
}
