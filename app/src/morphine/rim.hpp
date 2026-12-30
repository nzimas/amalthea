#pragma once
// Rim shot: two oscillators on one wave, ringing against each other.
#include "ring.hpp"
namespace amalthea::mor { namespace ring {
struct RimShot:Voice{ LineSweep sw; WaveOsc lo,hi; Tick tk; CountedNoise ns; RimShot(){ hi.ri=1; } u32*seed()override{ return &ns.gen.seed; }
  static float interval(i32 n){ return 3.36358571f*(64>n?0.5f+R126*(float)n:1.f+K64*(float)(n-63)); }
  void on(const Par&p,int note,int velo,bool)override{ base(note,velo); sw.on(); ns.on(p,144); tk.on(p,128); float inc=tunedInc(p,260,incBase),mix=R126*(float)p.i(20);
    lo.on(p,64,inc,true); lo.amp=PCM*(0.5f-mix); hi.on(p,64,interval(p.i(92))*inc,true); hi.amp=PCM*(mix+0.5f); }
  void render(const Par&p,float*out)override{ float x[N]={}; float inc=(sw.factor(p.i(180))*tuned(p,260))*(float)incBase; sw.step(LineSweep::fast(p.i(176))); i32 w=p.i(64); const int16_t*tab=tb().table(w);
    if(tab&&!p.i(100)){ float mix=R126*(float)p.i(20); lo.run(p,64,tab,inc,waveLevel(w,0.5f-mix)*PCM,[&](int n,float v){ x[n]=v; });
      hi.run(p,64,tab,inc*interval(p.i(92)),PCM*waveLevel(w,0.5f+mix),[&](int n,float v){ x[n]=(v*x[n]+v)+x[n]; }); }
    tk.run(p,128,x); ns.run(p,144,NOISE,x); drive(p,124,x); eg.run(p,188,x,out,0.796214342f); } };
} }
