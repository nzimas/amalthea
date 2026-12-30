#pragma once
// Blocks shared by the hats, the cymbal and the rim shot: straight pitch sweep, state variable filter, bank of oscillators, counted noise, scaled amplifier.
#include "core.hpp"
namespace amalthea::mor { namespace ring {
constexpr float R126=0.00793650839f, PCM=3.05175781e-05f;

// Pitch sweep without a curve: gives the pitch factor of the block, then moves on by one step
struct LineSweep{ float pos=0.f; void on(){ pos=0.f; }
  float factor(i32 amt)const{ return amt<0?1.f+R126*((float)amt*pos):1.f+R63*(pos*(float)amt); }
  void step(float d){ if(pos<1.f){ pos=pos+d; if(1.f<pos)pos=1.f; } }
  static float slow(i32 time){ i32 k=time+1; return rcp((float)(k+k)); }
  static float fast(i32 time){ return 16.f*rcp((float)(time+1)); } };

// Two integrators; the coefficients are worked out once per block
struct Svf{ float a=0.f,b=0.f;
  template<bool HIGH> void run(float g,float k,float*x){ float r=g+k,d=rcp(1.f+g*r),p=a,q=b; for(int i=0;i<N;i++){ float h=d*(x[i]-(q+r*p)),v=g*h,m=p+v,w=g*m,l=q+w; x[i]=HIGH?h:l; p=m+v; q=l+w; } a=p; b=q; }
  void high(float g,float k,float*x){ run<true>(g,k,x); }
  void low(float g,float k,float*x){ run<false>(g,k,x); } };
struct Range{ u32 lo,hi; float at(float c)const{ float l=fromBits(lo); return c*(fromBits(hi)-l)+l; } }; // filter coefficient over the way of a control
constexpr float FLAT=1.41796875f; // damping without a resonance

// Waves 57 to 59 are recorded at half the level
inline float waveLevel(i32 w,float v){ return w>56&&60>w?v+v:v; }
// Pitch from cents, note and octave; the octave sits at another place in every class
inline float tuned(const Par&p,int octave){ auto&t=tb(); return t.ct(12*p.i(octave))*(t.st(p.i(60))*t.ct(p.i(4))); }
inline float tunedInc(const Par&p,int octave,u32 inc){ auto&t=tb(); return t.ct(12*p.i(octave))*(t.st(p.i(60))*((float)inc*t.ct(p.i(4)))); }

// M oscillators, each at its own ratio, taking the two sets of wave parameters in turn
template<int M> struct Bank{ WaveOsc os[M];
  Bank(){ for(int k=0;k<M;k++)os[k].ri=k; }
  static int set(int k){ return k&1?104:64; }
  void on(const Par&p,const float*ratio,float inc,bool restart){ for(int k=0;k<M;k++){ os[k].on(p,set(k),inc*ratio[k],restart); os[k].amp=fromBits(0x36aaaaabu); } }
  template<class F> void one(const Par&p,int k,float inc,F&&out){ int o=set(k); const int16_t*w=tb().table(p.i(o)); if(w&&!p.i(o+36))os[k].run(p,o,w,inc,PCM*waveLevel(p.i(o),0.166666672f),out); } };

// Noise whose level falls along a parabola while its length is counted down from one. scale = level of one step of the control
struct CountedNoise{ Noise gen; float left=1.f; i32 stage=1; // stage: 1 sounding, 0 its last block, -1 over
  void on(const Par&p,int o){ gen.on(p,o); left=1.f; stage=1; }
  void run(const Par&p,int o,float scale,float*mix){ if(p.i(o+28))return; float x[N]; gen.fill(p,o,x); if(stage<0)return;
    i32 t=p.i(o); float g=t==1?6.f:t==2?10.f:t==4?1.f+R127*(float)p.i(o+24):1.f,v=1.f-(scale*(float)p.i(o+4))*left,to=g*(1.f-v*v),l=gen.level,d=K64*(to-l),g0=l,g1=d+l,g2=(d+d)+l,g3=3.f*d+l,d4=4.f*d;
    for(int i=0;i<N;i+=4){ mix[i]=mix[i]+g0*x[i]; mix[i+1]=mix[i+1]+g1*x[i+1]; mix[i+2]=mix[i+2]+g2*x[i+2]; mix[i+3]=mix[i+3]+g3*x[i+3]; g0=d4+g0; g1=d4+g1; g2=d4+g2; g3=d4+g3; }
    gen.level=to; float n=(float)(p.i(o+8)+1)*0.0078125f; left=left-rcp((n*n)*5000.f); if(left<=0.f){ left=0.f; stage=stage==1?0:-1; } } };
constexpr float NOISE=0.00314960629f; // 0.4 / 127

} }
