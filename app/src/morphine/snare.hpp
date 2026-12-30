#pragma once
// Snare, tone snare, tom and accent voices, with the blocks they share: decaying noise, linear fades, a state variable filter.
#include "core.hpp"
namespace amalthea::mor { namespace snare {
constexpr float R126=0.00793650839f, LSB=3.05175781e-05f;

// Detuning of the second oscillator: from the golden ratio down (0) to unison (127).
inline float goldenRatio(i32 v){ float d=R127*(float)v; return 0.618034005f+0.381965995f*(1.f-d*d); }
// Short waves of the last bank are read at double level.
inline float bankLevel(i32 wave,float x){ return wave>56&&60>wave?x+x:x; }

// Sweep with a straight line in time; four blocks per step of time. down and up are the factors per unit of amount.
struct LineSweep{ float pos=0.f; void on(){ pos=0.f; }
  float run(i32 amt,i32 time,float down,float up){ float s=pos; if(s<1.f){ pos=4.f*rcp((float)(time+1))+s; if(pos>1.f)pos=1.f; } return 1.f+(s*(float)amt)*(amt<0?down:up); } };
// The kick's sweep over a smaller range.
struct TomSweep{ float pos=0.f; void on(){ pos=0.f; }
  float run(i32 amt,i32 time,i32 curve){ float s=pos; if(s<1.f){ i32 k=time+1; pos=rcp((float)(k+k))+s; if(1.f<pos)pos=1.f; } float x=((float)amt*R63)*bend(s,bow(curve)); return amt<0?0.75f*x+1.f:1.f+3.f*x; } };

// The core's oscillator with every phase step scattered by the random values, up to five octaves either way; adds to mix.
struct ScatterOsc:WaveOsc{ void run(const Par&p,int o,const int16_t*tab,float incT,float ampT,float*mix){
    const float*r=noise96; float dinc=K64*(incT-inc),damp=K64*(ampT-amp),fT=target(p,o),dfr=K64*(fT-frame),i=inc,a=amp,f=frame; u32 h=ph;
    for(int n=0;n<N;n++){ float m=r[n]; i=dinc+i; a=damp+a; f=dfr+f; u32 k=h>>21; const int16_t*w=tab+((size_t)(rint32(f)&255)<<11); float fr=4.76837386e-07f*(float)(h&0x1fffffu);
      mix[n]=a*(fr*(float)w[(k+1)&2047]+(float)w[k]*(1.f-fr))+mix[n]; h+=toU32(i*(m*(m<-2.32830644e-10f?0.96875f:31.f)+1.f)); }
    ph=h; amp=ampT; frame=fT; inc=incT; } };

struct Svf{ float a=0.f,b=0.f;
  // g = frequency, r = damping (1/Q); the output replaces x
  template<bool High> void run(float*x,float g,float r){ float k=g+r,d=rcp(1.f+g*k),s1=a,s2=b;
    for(int i=0;i<N;i++){ float h=d*(x[i]-(s2+k*s1)),v=g*h,m=s1+v,w=g*m,l=s2+w; s2=l+w; s1=m+v; x[i]=High?h:l; } a=s1; b=s2; } };
constexpr float BUTTER=1.41796875f; // damping of the fixed filters
inline float cutoff(i32 v,float lo,float hi){ return (R127*(float)v)*(hi-lo)+lo; }

// Straight fade from 1 to 0. A whole block runs as four interleaved lanes, the last one sample by sample.
struct Fade{ float e=0.f; bool live=false; void on(){ e=1.f; live=true; }
  // samples left, capped to one block; a whole block only while more than one is left
  static int left(float rate,float e){ i32 k=(i32)(rate*e); return k>N?N+1:k; }
  // f(i, level) for the samples it covers; returns how many
  template<class F> int run(float rate,float step,F&&f){ int k=left(rate,e);
    if(k>N){ float d2=step+step,d4=4.f*step,e0=e,e1=step+e,e2=d2+e,e3=3.f*step+e; for(int i=0;i<N;i+=4){ f(i,e0); f(i+1,e1); f(i+2,e2); f(i+3,e3); e0=d4+e0; e1=d4+e1; e2=d4+e2; e3=d4+e3; } e=e0; return N; }
    float x=e; for(int i=0;i<k;i++){ x=step+x; f(i,x); } e=0.f; live=false; return k<0?0:k; } };

// Noise of the core with a parabolic decay per block.
struct DecayNoise:Noise{ float unit=0.00314960629f; float env=0.f; i32 state=-1;
  void on(const Par&p,int o){ Noise::on(p,o); env=1.f; state=1; }
  static float gain(const Par&p,int o){ switch(p.i(o)){ case 1: return 6.f; case 2: return 10.f; case 4: return 1.f+R127*(float)p.i(o+24); default: return 1.f; } }
  // f(i, sample) for a whole block; false when the noise is over
  template<class F> bool run(const Par&p,int o,F&&f){ float x[N]; fill(p,o,x); if(state<0)return false; // the source keeps running
    float t=(float)(p.i(o+8)+1)*0.0078125f,s=1.f-env*(unit*(float)p.i(o+4)),to=(1.f-s*s)*gain(p,o),d=K64*(to-level),l0=level,l1=d+level,l2=(d+d)+level,l3=3.f*d+level,d4=4.f*d;
    for(int i=0;i<N;i+=4){ f(i,l0*x[i]); f(i+1,l1*x[i+1]); f(i+2,l2*x[i+2]); f(i+3,l3*x[i+3]); l0=d4+l0; l1=d4+l1; l2=d4+l2; l3=d4+l3; }
    level=to; env-=rcp((t*t)*5000.f); if(env<=0.f){ env=0.f; state=state==1?0:-1; } return true; } };

// The core's amplifier envelope with the output level of the voice in place of the kick's.

// Pitch factor with the octave word at its own place.
inline float pitchAt(const Par&p,int octave){ auto&t=tb(); i32 o=octave+4<=(int)sizeof(p.w)?p.w[octave>>2]:0; return t.ct(12*o)*(t.st(p.i(60))*t.ct(p.i(4))); }
inline float startInc(const Par&p,int octave,u32 base){ auto&t=tb(); i32 o=octave+4<=(int)sizeof(p.w)?p.w[octave>>2]:0; return t.ct(12*o)*(t.st(p.i(60))*((float)base*t.ct(p.i(4)))); }
} }
