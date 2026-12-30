#pragma once
#include "core.hpp"
namespace amalthea::mor {
struct BdStandard:Voice{ Sweep sw; WaveOsc os; Tick tk; Noise ns; u32*seed()override{ return &ns.seed; }
  static float level(i32 w){ return w>56&&60>w?6.10351562e-05f:3.05175781e-05f; }
  void on(const Par&p,int note,int velo,bool legato)override{ base(note,velo); sw.on(); ns.on(p,144); tk.on(p,128); auto&t=tb(); os.on(p,64,t.ct(12*p.i(260))*(t.st(p.i(60))*((float)incBase*t.ct(p.i(4)))),p.i(88)!=0||!legato); }
  void render(const Par&p,float*out)override{ float x[N]={}; float pitch=pitchOf(p)*sw.run(p.i(180),p.i(176),p.i(184)); const int16_t*w=tb().table(p.i(64)); if(w&&!p.i(100))os.run(p,64,w,pitch*(float)incBase,level(p.i(64)),[&](int n,float v){ x[n]=v; }); tk.run(p,128,x); ns.run(p,144,x); drive(p,124,x); eg.run(p,188,x,out); } };
}
