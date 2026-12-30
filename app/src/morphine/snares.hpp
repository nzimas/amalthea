#pragma once
#include "snare.hpp"
namespace amalthea::mor { namespace snare {
// Two detuned oscillators under one fade, high pass, tick and noise.
struct SdStandard:Voice{ enum{ OSC1=64,OSC2=104,TICK=168,NOISE=184,AMP=228,OCTAVE=300 }; LineSweep sw; WaveOsc o1,o2; Fade fade; float depth=0.f; Svf hp; Tick tk; DecayNoise ns; u32*seed()override{ return &ns.seed; }
  SdStandard(){ o2.ri=1; }
  void on(const Par&p,int note,int velo,bool)override{ base(note,velo); sw.on(); fade.on(); ns.on(p,NOISE); tk.on(p,TICK); float inc=startInc(p,OCTAVE,incBase),b=R126*(float)p.i(20);
    o1.on(p,OSC1,inc,true); o1.amp=(0.5f-b)*LSB; o2.on(p,OSC2,goldenRatio(p.i(92))*inc,true); o2.amp=LSB*(0.5f+b); depth=R127*(float)p.i(96); }
  void render(const Par&p,float*out)override{ float x[N]={}; float inc=(pitchAt(p,OCTAVE)*sw.run(p.i(220),p.i(216),0.0119047621f,0.0476190485f))*(float)incBase;
    if(fade.live){ float b=R126*(float)p.i(20); const int16_t*w=tb().table(p.i(OSC1));
      if(w&&!p.i(100))o1.run(p,OSC1,w,inc,LSB*bankLevel(p.i(OSC1),0.5f-b),[&](int n,float v){ x[n]=v; });
      w=tb().table(p.i(OSC2)); if(w&&!p.i(140))o2.run(p,OSC2,w,goldenRatio(p.i(92))*inc,LSB*bankLevel(p.i(OSC2),0.5f+b),[&](int n,float v){ x[n]=v+x[n]; });
      float v=R127*(float)p.i(32),rate=32000.f*(0.00999999978f+v*(0.99000001f*v)); fadeBoth(x,rate,R127*(float)p.i(96)); }
    hp.run<true>(x,cutoff(p.i(28),0.00981747732f,0.0985582694f),BUTTER);
    tk.run(p,TICK,x); if(!p.i(NOISE+28))ns.run(p,NOISE,[&](int i,float v){ x[i]=x[i]+v; }); drive(p,164,x); eg.run(p,AMP,x,out,0.796214342f); }
  // fade times depth, both moving; the depth keeps the lanes of the fade
  void fadeBoth(float*x,float rate,float to){ float d=K64*(to-depth),l[N]; if(Fade::left(rate,fade.e)>N){ float d4=4.f*d,a=depth,b=d+depth,c=(d+d)+depth,e=3.f*d+depth; for(int i=0;i<N;i+=4){ l[i]=a; l[i+1]=b; l[i+2]=c; l[i+3]=e; a=d4+a; b=d4+b; c=d4+c; e=d4+e; } } else { float a=depth; for(int i=0;i<N;i++){ a=d+a; l[i]=a; } }
    int k=fade.run(rate,-1.f/rate,[&](int i,float e){ x[i]=x[i]*(l[i]*e); }); for(int i=k;i<N;i++)x[i]=0.f; depth=to; } };

// Noise through high pass and resonant low pass, a quiet steady tone with a scattered phase, and a loud one with a cubic fade.
struct SdTone:Voice{ enum{ OSC1=64,OSC2=104,NOISE=168,AMP=212,OCTAVE=284 }; LineSweep sw; WaveOsc o1; ScatterOsc o2; Fade fade; Svf hp,lp; DecayNoise ns; u32*seed()override{ return &ns.seed; }
  SdTone(){ o2.ri=1; ns.unit=0.00629921257f; }
  static float damping(i32 v){ float q=R127*(float)v; q=q<0.5f?0.707000017f-0.606999993f*(1.f-(q+q)):0.707000017f+9.29300022f*((q-0.5f)+(q-0.5f)); return rcp(q); }
  void on(const Par&p,int note,int velo,bool legato)override{ base(note,velo); sw.on(); fade.on(); ns.on(p,NOISE); float inc=startInc(p,OCTAVE,incBase),b=R126*(float)p.i(20),v=0.5f-b; bool restart=p.i(88)!=0||!legato;
    o1.on(p,OSC1,inc,restart); o1.amp=LSB*(v+v); o2.on(p,OSC2,inc,restart); o2.amp=LSB*(0.125f*(0.5f+b)); }
  void render(const Par&p,float*out)override{ float x[N]={},y[N]={}; if(!p.i(196))ns.run(p,NOISE,[&](int i,float v){ x[i]=v; });
    hp.run<true>(x,cutoff(p.i(180),0.00981747732f,0.414174825f),BUTTER); lp.run<false>(x,cutoff(p.i(184),0.472849578f,2.41141772f),damping(p.i(188)));
    float inc=(pitchAt(p,OCTAVE)*sw.run(p.i(204),p.i(200),R126,R63))*(float)incBase,b=R126*(float)p.i(20);
    const int16_t*w=tb().table(p.i(OSC2)); if(w&&!p.i(140))o2.run(p,OSC2,w,inc,LSB*bankLevel(p.i(OSC2),0.125f*(0.5f+b)),x);
    if(fade.live){ w=tb().table(p.i(OSC1)); float a=0.5f-b; if(w&&!p.i(100))o1.run(p,OSC1,w,inc,LSB*bankLevel(p.i(OSC1),a+a),[&](int n,float v){ y[n]=v; });
      float v=R127*(float)p.i(56),rate=32000.f*(0.0399999991f+v*(0.959999979f*v)); fade.run(rate,-rcp(rate),[&](int i,float e){ x[i]=e*(e*(e*y[i]))+x[i]; }); }
    drive(p,164,x); eg.run(p,AMP,x,out,0.796214342f); } };

// The kick with a smaller sweep and parabolic noise.
struct TomStandard:Voice{ enum{ OSC=64,NOISE=128,TICK=160,AMP=188,OCTAVE=260 }; TomSweep sw; WaveOsc os; Tick tk; DecayNoise ns; u32*seed()override{ return &ns.seed; }
  void on(const Par&p,int note,int velo,bool legato)override{ base(note,velo); sw.on(); ns.on(p,NOISE); tk.on(p,TICK); os.on(p,OSC,startInc(p,OCTAVE,incBase),p.i(88)!=0||!legato); }
  void render(const Par&p,float*out)override{ float x[N]={}; float inc=(pitchAt(p,OCTAVE)*sw.run(p.i(180),p.i(176),p.i(184)))*(float)incBase; const int16_t*w=tb().table(p.i(OSC));
    if(w&&!p.i(100))os.run(p,OSC,w,inc,LSB*bankLevel(p.i(OSC),1.f),[&](int n,float v){ x[n]=v; });
    tk.run(p,TICK,x); if(!p.i(NOISE+28))ns.run(p,NOISE,[&](int i,float v){ x[i]=x[i]+v; }); drive(p,124,x); eg.run(p,AMP,x,out); } };

// Two detuned oscillators, the second under a fade, and a high pass.
struct Accent:Voice{ enum{ OSC1=64,OSC2=104,AMP=168,OCTAVE=240 }; WaveOsc o1,o2; Fade fade; Svf hp;
  Accent(){ o2.ri=1; o1.mult=o2.mult=8; }
  void on(const Par&p,int note,int velo,bool)override{ base(note,velo); fade.on(); float inc=startInc(p,OCTAVE,incBase),b=R126*(float)p.i(20); o1.on(p,OSC1,inc,true); o1.amp=LSB*(0.5f-b); o2.on(p,OSC2,goldenRatio(p.i(92))*inc,true); o2.amp=LSB*(b+0.5f); }
  void render(const Par&p,float*out)override{ float x[N]={}; float inc=goldenRatio(p.i(92))*(pitchAt(p,OCTAVE)*(float)incBase),b=R126*(float)p.i(20); const int16_t*w=tb().table(p.i(OSC2));
    if(fade.live){ float v=R127*(float)p.i(56),rate=32000.f*(0.479999989f+v*(9.52000046f*v)),step=-rcp(rate);
      if(w&&!p.i(140)){ o2.run(p,OSC2,w,inc,LSB*bankLevel(p.i(OSC2),b+0.5f),[&](int n,float s){ x[n]=s; }); int k=fade.run(rate,step,[&](int i,float e){ x[i]=x[i]*e; }); for(int i=k;i<N;i++)x[i]=0.f; }
      else { fade.e=step*(float)N+fade.e; if(fade.e<=0.f){ fade.e=0.f; fade.live=false; } } }
    w=tb().table(p.i(OSC1)); if(w&&!p.i(100))o1.run(p,OSC1,w,inc,LSB*bankLevel(p.i(OSC1),0.5f-b),[&](int n,float s){ x[n]=s+x[n]; });
    hp.run<true>(x,cutoff(p.i(36),0.00196349551f,0.0294524319f),BUTTER); drive(p,164,x); eg.run(p,AMP,x,out,1.f); } };
} }
