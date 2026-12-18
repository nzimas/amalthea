#pragma once
#include "audio.hpp"
#include "fx_rack.hpp"
#include "lifeblood.hpp"
#include "fx_source.hpp"
namespace amalthea {
class StudioRecorder;
class FxAudio {
 struct Impl;std::unique_ptr<Impl> impl;
public:
 explicit FxAudio(AudioStats&);~FxAudio();
 void activate(bool);bool active()const;
 void allowUsb(bool);   // USB AUDIO: off, the port never turns host for USB gear
 bool submit(const FxRack&,const DeviceSettings&);
 // LIFEBLOOD: the summed stereo input through a network. A new generation
 // crossfades from the previous network's processors to fresh ones; within a
 // generation, edges fade in and out and redrawn nodes dip briefly.
 // master: the session's EQ and compressor, on the whole output (kept under bypass).
 bool submit(const LifebloodNetwork&,int tempo,int mix,bool bypass,const DeviceSettings&,const LifebloodMaster&master=LifebloodMaster{});
 void render(float*,int);
 // LIFEBLOOD over a local source (GRANOLA), for OUTBOX 8: also each of the six output lanes
 // (stereo, before the mastering and the limiter; they sum to the network's mix). At most 256
 // frames. False when no network rendered them.
 bool render(float*,int frames,float (*lanes)[512]);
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
