#pragma once
#include "audio.hpp"
#include "fx_rack.hpp"
#include "lifeblood.hpp"
namespace amalthea {
class StudioRecorder;
// A local source of six stereo track lanes for LIFEBLOOD (GRANOLA's tracks), in place of the FM1's
// USB audio. Called on the audio thread for at most 512 frames.
struct FxTrackSource { virtual ~FxTrackSource() = default; virtual void tracks(float (*lanes)[512], int frames) = 0; };
class FxAudio {
 struct Impl;std::unique_ptr<Impl> impl;
public:
 explicit FxAudio(AudioStats&);~FxAudio();
 void activate(bool);bool active()const;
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
