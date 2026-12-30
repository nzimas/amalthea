#pragma once
// Bass and synth: two oscillators in four connections. The bass goes through a high-pass and a four-pole low-pass filter,
// the synth has a sweep of the pitch instead.
#include "fm.hpp"
namespace amalthea::mor { namespace fm {
// Two-pole high-pass; v = corner from nothing to one.
struct LowCut{ float a=0.f,b=0.f; void run(float v,float*x){ const float lo=fromBits(0x3b00adfdu),hi=fromBits(0x3cc90fdbu); float g=v*(hi-lo)+lo,k=g+fromBits(0x3fb58000u),d=rcp(1.f+g*k);
    for(int i=0;i<N;i++){ float h=d*(x[i]-(b+k*a)),s=g*h,m=a+s,w=g*m,l=b+w; b=l+w; a=m+s; x[i]=h; } } };
// Four one-pole filters in a row with feedback of the last value; v = corner from nothing to one, reso 0..127.
struct Ladder{ float a=0.f,b=0.f,c=0.f,d=0.f; void run(float v,i32 reso,float gain,float*x){ const float g0=fromBits(0x3cd32aabu),g1=fromBits(0x3f0db4a0u),r0=fromBits(0x3f7fff91u),r1=fromBits(0x3f7f3732u);
    float g=g0+v*(g1-g0); g=g/(g+1.f); float r=(0.0314960629f*(float)reso)*(r0+v*(r1-r0)); for(int i=0;i<N;i++){ a=g*((x[i]-r*d)-a)+a; b=g*(a-b)+b; c=g*(b-c)+c; d=g*(c-d)+d; x[i]=gain*d; } } };

struct DuoPar{ static constexpr int BALANCE=20,FORM=52,DECAY=56,ONE=64,RATIO=92,ONEOFF=100,TWO=104,TWOOFF=140,DRIVE=164; };
// The oscillators. FORM 0: added. 1: the second bends the phase of the first. 2: 1+first, times the second. 3: the same, halved.
// Only the second fades with the decay.
struct Duo:Voice{ ModOsc one,two; ModDecay decay; Duo(){ eg.hold=true; } // both voices rest on the sustain level
  static float tune(const Par&p,int oct){ auto&t=tb(); return t.ct(12*p.i(oct))*(t.st(p.i(60))*t.ct(p.i(4))); }
  static float balance(const Par&p){ return 0.00793650839f*(float)p.i(DuoPar::BALANCE); }
  void begin(const Par&p,int note,int velo,int oct){ using D=DuoPar; auto&t=tb(); base(note,velo); decay.on(); float inc=t.ct(12*p.i(oct))*(t.st(p.i(60))*((float)incBase*t.ct(p.i(4)))),m=balance(p);
    two.ri=1; two.start(p,D::TWO,fmRatio(p.i(D::RATIO))*inc,(0.5f-m)*3.05175781e-05f); one.start(p,D::ONE,inc,3.05175781e-05f*(m+0.5f)); } // levels start exchanged, as in the original
  void mix(const Par&p,float inc,float*x){ using D=DuoPar; auto&t=tb(); float y[N]; const int16_t*w1=p.i(D::ONEOFF)?nullptr:t.table(p.i(D::ONE)),*w2=p.i(D::TWOOFF)?nullptr:t.table(p.i(D::TWO)); i32 form=p.i(D::FORM); float m=balance(p); std::fill(x,x+N,0.f);
    if(decay.live){ float v=R127*(float)p.i(D::DECAY),len=32000.f*(v*(4.9749999f*v)+0.0250000004f);
      if(w2){ float l=(m+0.5f)*waveGain(p.i(D::TWO))*3.05175781e-05f,i2=fmRatio(p.i(D::RATIO))*inc; if(form==1)two.feedback(p,D::TWO,w2,i2,l,0.f,x); else two.run(p,D::TWO,w2,i2,l,[&](int n,float s){ x[n]=s; }); decay.run(len,x); }
      else decay.skip(len); }
    float l=(0.5f-m)*waveGain(p.i(D::ONE));
    if(form==1){ if(w1)one.phaseMod(p,D::ONE,w1,inc,3.05175781e-05f*(l*3.f),x); else std::fill(x,x+N,0.f); return; }
    if(w1)one.run(p,D::ONE,w1,inc,(form>=2?9.f*l:l)*3.05175781e-05f,[&](int n,float s){ y[n]=s; }); else std::fill(y,y+N,0.f);
    if(form==2)for(int i=0;i<N;i++)x[i]=x[i]*y[i]+x[i]; else if(form==3)for(int i=0;i<N;i++)x[i]=(0.5f*(1.f+y[i]))*x[i]; else for(int i=0;i<N;i++)x[i]=y[i]+x[i]; } };

struct Bass:Duo{ LowCut low; Ladder ladder; static constexpr int LOWCUT=36,RESO=40,CUTOFF=44,ENV=168,OCT=240;
  void on(const Par&p,int note,int velo,bool)override{ begin(p,note,velo,OCT); }
  void render(const Par&p,float*out)override{ float x[N]; mix(p,tune(p,OCT)*(float)incBase,x); low.run(R127*(float)p.i(LOWCUT),x); ladder.run(R127*(float)p.i(CUTOFF),p.i(RESO),4.f,x); drive(p,DuoPar::DRIVE,x); eg.run(p,ENV,x,out,0.188662544f); } };

struct Synth:Duo{ Sweep sweep; static constexpr int SWEEP=216,ENV=228,OCT=300;
  void on(const Par&p,int note,int velo,bool)override{ begin(p,note,velo,OCT); sweep.on(); }
  void render(const Par&p,float*out)override{ float x[N]; float f=sweep.run(p.i(SWEEP+4),p.i(SWEEP),p.i(SWEEP+8)); mix(p,(tune(p,OCT)*f)*(float)incBase,x); drive(p,DuoPar::DRIVE,x); eg.run(p,ENV,x,out,0.398107171f); } };
} }
