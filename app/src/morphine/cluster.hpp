#pragma once
// Closed hat and cymbal of six oscillators, shared part: a cluster of wavetable oscillators on inharmonic ratios,
// three envelopes with fixed times (body, strike, shimmer), filters, and the amplifier with a level of its own.
#include "core.hpp"
namespace amalthea::mor { namespace cluster {
inline float between(float lo,float hi,float c){ return lo+c*(hi-lo); }
template<bool Band> inline void filter(Svf1&s,float g,float damp,const float*in,float*out){ float k=g+damp,d=rcp(1.f+g*k),a=s.a,b=s.b;
  for(int i=0;i<N;i++){ float h=d*(in[i]-(b+k*a)),v=g*h,m=a+v,w=g*m,l=b+w; out[i]=Band?damp*m:h; b=l+w; a=m+v; } s.a=a; s.b=b; }
inline void highPass(Svf1&s,float g,float damp,const float*in,float*out){ filter<false>(s,g,damp,in,out); }
inline void bandPass(Svf1&s,float g,float damp,const float*in,float*out){ filter<true>(s,g,damp,in,out); }


// Splits a block where an envelope stage ends: seg(stage, from, to) for the samples of each stage.
template<class F> inline void stages(int&stage,int left,F&&seg){ if(left>N){ seg(stage,0,N); return; } int n=std::max(left,0); seg(stage,0,n); seg(++stage,n,N); }

// 11 samples of silence, 105 ms parabolic rise, 11.4 s linear fall
struct BodyEg{ float v=0.f; int stage=0; void on(){ v=0.f; stage=0; }
  void run(float g,float*x){ const float UP=fromBits(0x399c09c1u),DOWN=fromBits(0xb637f5f1u); float e=v;
    auto seg=[&](int s,int a,int b){ if(s<=1)for(int i=a;i<b;i++){ e=UP+e; float q=1.f-e; x[i]=x[i]*(g*(1.f-q*q)); } else if(s==2)for(int i=a;i<b;i++){ e=DOWN+e; x[i]=x[i]*(g*e); } else for(int i=a;i<b;i++)x[i]=0.f; };
    if(stage==0){ for(int i=0;i<11;i++)x[i]=0.f; seg(1,11,N); stage=1; }
    else if(stage==1)stages(stage,(int)(3360.f*(1.f-e)),seg); else if(stage==2)stages(stage,(int)(364800.f*e),seg); else seg(3,0,N);
    v=e; } };

inline float pow32(float e){ e=e*e; e=e*e; e=e*e; e=e*e; return e*e; }
// 16 samples of rise, held for 50 ms, then a fall with the 32nd power. Hiss: a share of noise that grows during the hold.
template<bool Hiss> struct StrikeEg{ float v=0.f; int stage=0,held=0; void on(){ v=0.f; stage=0; held=0; }
  void run(const float*x,float*out){ const float RISE=fromBits(0x3d7d7721u),DOWN=fromBits(0xb6082dbfu); const float*r=noise96; float e=v;
    auto seg=[&](int s,int a,int b){ if(s<=1){ if(Hiss){ float t=(float)held; for(int i=a;i<b;i++){ t=1.f+t; float q=0.000624999986f*t; q=q*q; out[i]=(0.109999999f*(r[i]*(q*q))+1.f)*x[i]; } } else for(int i=a;i<b;i++)out[i]=x[i]; held+=b-a; }
      else if(s==2)for(int i=a;i<b;i++){ e=DOWN+e; float q=pow32(e); out[i]=Hiss?q*((1.f+0.109999999f*r[i])*x[i]):q*x[i]; }
      else for(int i=a;i<b;i++)out[i]=0.f; };
    if(stage==0){ for(int i=0;i<16;i++){ e=RISE+e; float q=1.f-e; q=q*q; out[i]=x[i]*(1.f-q*q); } seg(1,16,N); if(Hiss)held+=N-16; stage=1; } // the original counts these samples twice with hiss
    else if(stage==1)stages(stage,1600-held,seg); else if(stage==2)stages(stage,(int)(492800.f*e),seg); else seg(3,0,N);
    v=e; } };

// 16 samples of rise, then three falls in a row: 75 ms cubic, 1.5 s with the fourth power, 2.9 s linear
struct ShimmerEg{ float v=0.f,n[3]={}; int stage=0; void on(){ v=0.f; stage=0; n[0]=n[1]=n[2]=0.f; }
  void run(float g,float*x){ const float RISE=fromBits(0x3d7d7721u);
    auto seg=[&](int s,int a,int b){ if(s>3){ for(int i=a;i<b;i++)x[i]=0.f; return; } float t=n[s-1];
      if(s==1)for(int i=a;i<b;i++){ t=1.f+t; float q=1.f+(-0.000416666677f*t); x[i]=(g*(0.230158731f+0.769841254f*(q*(q*q))))*x[i]; }
      else if(s==2)for(int i=a;i<b;i++){ t=1.f+t; float q=1.f+(-1.86781617e-05f*t); q=q*q; x[i]=(g*(0.0238095243f+0.206349209f*(q*q)))*x[i]; }
      else for(int i=a;i<b;i++){ t=1.f+t; x[i]=(g*(0.0238095243f*(1.f+(-1.06837606e-05f*t))))*x[i]; }
      n[s-1]=t; };
    static const float LEN[3]={2400.f,48000.f,93600.f};
    if(stage==0){ for(int i=0;i<16;i++){ v=RISE+v; float q=1.f-v; q=q*q; x[i]=(g*(1.f-q*q))*x[i]; } seg(1,16,N); stage=1; }
    else if(stage<=3)stages(stage,rint32(LEN[stage-1]-n[stage-1]),seg); else seg(4,0,N); } };

// The six oscillators; even ones play wave 1 (parameters at 64), odd ones wave 2 (at 104).
struct Cluster{ WaveOsc os[6];
  void on(const Par&p,const float*ratio,float inc){ for(int i=0;i<6;i++){ os[i].ri=i; os[i].on(p,i&1?104:64,inc*ratio[i],true); os[i].amp=fromBits(0x36aaaaabu); } }
  static float level(i32 w){ float a=0.166666672f; if(w>56&&60>w)a=a+a; return 3.05175781e-05f*a; }
  void render(const Par&p,const float*ratio,float inc,float*x){ for(int i=0;i<6;i++){ int o=i&1?104:64; const int16_t*w=tb().table(p.i(o)); if(w&&!p.i(o+36))os[i].run(p,o,w,inc*ratio[i],level(p.i(o)),[&](int n,float v){ x[n]=v+x[n]; }); } } };
} }
