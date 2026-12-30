#pragma once
// Oscillators that modulate or are modulated, and the decay of the modulators. Shared by the FM kick, the FM snare and others.
#include "core.hpp"
namespace amalthea::mor { namespace fm {
// Phase step of a frequency that may be negative: whole part, two's complement.
inline u32 phaseStep(float x){ if(!(x<0.f))return toU32(x); return x>-1.f||x<=-2147483648.f?0x80000000u:0u-(u32)(-x); }
inline float cut16(float x){ return (float)(int16_t)(u32)(i64)std::trunc(x); } // whole part, wrapped to 16 bits
constexpr float PHASE=4.76837386e-07f;

struct ModOsc:WaveOsc{ float last=0.f,fb=0.f; // o = offset of the parameters, as in WaveOsc
  void start(const Par&p,int o,float incT,float level,float feedback=0.f){ on(p,o,incT,true); amp=level; last=0.f; fb=feedback; }
  struct Ramp{ float dinc,damp,dfr,i,a,f; };
  Ramp ramp(const Par&p,int o,float incT,float ampT,float&fT){ float di=K64*(incT-inc),da=K64*(ampT-amp); fT=target(p,o); return {di,da,K64*(fT-frame),inc,amp,frame}; }
  void keep(u32 h,float incT,float ampT,float fT){ ph=h; amp=ampT; frame=fT; inc=incT; }
  static const int16_t*row(const int16_t*tab,float f){ return tab+((size_t)(rint32(f)&255)<<11); }
  // The oscillator bends its own phase by its last sample.
  void feedback(const Par&p,int o,const int16_t*tab,float incT,float ampT,float fbT,float*x){ float fT; Ramp r=ramp(p,o,incT,ampT,fT); u32 h=ph; float b=0.0624694824f*fb,db=K64*(fbT*0.0624694824f-b),l=last;
    for(int n=0;n<N;n++){ b=db+b; r.i=r.dinc+r.i; r.f=r.dfr+r.f; r.a=r.damp+r.a; const int16_t*w=row(tab,r.f); float v=l*b+PHASE*(float)h; i32 k=(i32)v; float q=v-(float)k; l=q*(float)w[(k+1)&2047]+(1.f-q)*(float)w[k&2047]; x[n]=r.a*l; h+=phaseStep(r.i); }
    last=l; fb=fbT; keep(h,incT,ampT,fT); }
  // Phase modulation: x holds the modulator and receives the sound. Both halves of the interpolation are cut to whole numbers.
  void phaseMod(const Par&p,int o,const int16_t*tab,float incT,float ampT,float*x){ float fT; Ramp r=ramp(p,o,incT,ampT,fT); u32 h=ph;
    for(int n=0;n<N;n++){ r.i=r.dinc+r.i; r.f=r.dfr+r.f; r.a=r.damp+r.a; const int16_t*w=row(tab,r.f); float v=470.809998f*x[n]+PHASE*(float)h; i32 k=(i32)v; float q=v-(float)k; x[n]=r.a*cut16(q*(float)w[(k+1)&2047]+cut16((1.f-q)*(float)w[k&2047])); h+=phaseStep(r.i); }
    keep(h,incT,ampT,fT); }
  // Frequency modulation in two half steps: up to sixteen times upwards, half as deep downwards. The first half step takes its
  // direction from the slow random values instead of the modulator, as the original does.
  void freqMod(const Par&p,int o,const int16_t*tab,float incT,float ampT,float*x){ float fT; Ramp r=ramp(p,o,incT,ampT,fT); u32 h=ph; const float*rnd=noise96;
    for(int n=0;n<N;n++){ r.i=r.dinc+r.i; r.f=r.dfr+r.f; r.a=r.damp+r.a; const int16_t*w=row(tab,r.f); float m=x[n],c1=rnd[n]<-0.5f?0.5f:15.f,c2=2.14748365e+09f*m<-0.5f?0.5f:15.f; u32 k=h>>21; float fr=PHASE*(float)(h&0x1fffffu);
      x[n]=r.a*(fr*(float)w[(k+1)&2047]+(float)w[k]*(1.f-fr)); h+=phaseStep(r.i+(c1*r.i)*m)+phaseStep(m*(r.i*c2)+r.i); }
    keep(h,incT,ampT,fT); } };

// Straight decay of the modulators, from one to nothing.
struct ModDecay{ float e=1.f; bool live=true; void on(){ e=1.f; live=true; }
  // len = length in samples; x and, if given, y are multiplied. The rest of the last block is silent in x only.
  void run(float len,float*x,float*y=nullptr){ float s=-rcp(len); i32 n=(i32)(len*e);
    if(n>N){ float a=e,b=s+e,c=(s+s)+e,d=3.f*s+e,s4=s*4.f; for(int i=0;i<N;i+=4){ x[i]*=a; x[i+1]*=b; x[i+2]*=c; x[i+3]*=d; if(y){ y[i]*=a; y[i+1]*=b; y[i+2]*=c; y[i+3]*=d; } a=s4+a; b=s4+b; c=s4+c; d=s4+d; } e=a; return; }
    float a=e; for(int i=0;i<n;i++){ a=s+a; x[i]*=a; if(y)y[i]*=a; } for(int i=std::max(n,0);i<N;i++)x[i]=0.f; e=0.f; live=false; }
  void skip(float len){ e=e+(-rcp(len))*(float)N; if(e<=0.f){ e=0.f; live=false; } } };

// 128 ratios of the modulator's pitch to the carrier's
inline float fmRatio(i32 i){ static const struct T{ float r[128]; T(){ int k=0; auto run=[&](int from,int to,int step){ for(int v=from;v<=to;v+=step)r[k++]=(float)(v/100.0); }; run(50,150,5); run(160,1000,10); run(1025,1500,25); r[k++]=15.5f; r[k++]=15.99f; } } t; return t.r[std::clamp(i,0,127)]; }
inline float waveGain(i32 w){ return w>56&&w<60?2.f:1.f; } // three quiet tables are doubled

struct FmPar{ static constexpr int DECAY=56,CAR=64,RATIO=92,DEPTH=96,CAROFF=100,MOD=104,MODOFF=140,DRIVE=164,TICK=168,NOISE=184; };
inline float fmDepth(const Par&p){ float v=R127*(float)p.i(FmPar::DEPTH); i32 w=p.i(FmPar::MOD); return w>56&&w<60?v+v:v; }

// Noise of the snares: its level falls along 1-(1-x)^2, with x straight from one to nothing over the length.
struct SnareNoise{ Noise src; float level=0.f,x=1.f; i32 stage=1; void on(const Par&p,int o){ src.on(p,o); level=(float)p.i(o+4)*R127; x=1.f; stage=1; }
  void run(const Par&p,int o,float*mix){ if(p.i(o+28))return; float z[N],g=src.fill(p,o,z); if(stage<0)return; i32 t=p.i(o); if(t!=4)g=t==1?6.f:t==2?10.f:1.f;
    float h=1.f-(0.00314960629f*(float)p.i(o+4))*x,to=g*(1.f-h*h),d=K64*(to-level),a=level,b=d+a,c=a+(d+d),e=3.f*d+a,d4=4.f*d;
    for(int i=0;i<N;i+=4){ mix[i]+=a*z[i]; mix[i+1]+=b*z[i+1]; mix[i+2]+=c*z[i+2]; mix[i+3]+=e*z[i+3]; a=d4+a; b=d4+b; c=d4+c; e=d4+e; }
    float len=(float)(p.i(o+8)+1)*0.0078125f; level=to; x=x-rcp((len*len)*5000.f); if(x<=0.f){ x=0.f; stage=stage==1?0:-1; } } };

template<class NOISE> struct FmVoice:Voice{ Tick tk; NOISE ns; ModDecay decay; u32*seed()override; 
  // step of the carrier at note-on
  float startPitch(const Par&p,int oct)const{ auto&t=tb(); return t.ct(12*p.i(oct))*(t.st(p.i(60))*((float)incBase*t.ct(p.i(4)))); }
  void begin(const Par&p,int note,int velo){ base(note,velo); ns.on(p,FmPar::NOISE); tk.on(p,FmPar::TICK); decay.on(); }
  void finish(const Par&p,int env,float level,float*x,float*out){ tk.run(p,FmPar::TICK,x); ns.run(p,FmPar::NOISE,x); drive(p,FmPar::DRIVE,x); eg.run(p,env,x,out,level); } };

template<> inline u32*FmVoice<Noise>::seed(){ return &ns.seed; }
template<> inline u32*FmVoice<SnareNoise>::seed(){ return &ns.src.seed; }

// FM kick. FORM 0: the modulator bends the carrier's phase. 1: it bends the frequency. 2: two pairs, each wave modulated by the
// other, multiplied.
template<int FORM> struct BdFm:FmVoice<Noise>{ ModOsc mod,car,mod2,car2; float posCar=0.f,posMod=0.f;
  static constexpr int OCT=312,ENV=240;
  void on(const Par&p,int note,int velo,bool)override{ using F=FmPar; this->begin(p,note,velo); posCar=posMod=0.f; float inc=startPitch(p,OCT),mi=inc*fmRatio(p.i(F::RATIO)),ma=3.05175781e-05f*(R127*(float)p.i(F::DEPTH)),ca=3.05175781e-05f;
    mod.ri=1; mod.start(p,F::MOD,mi,ma); car.start(p,F::CAR,inc,ca); if(FORM==2){ mod2.start(p,F::CAR,inc,ca); car2.ri=1; car2.start(p,F::MOD,mi,ma); } }
  // straight sweep of the pitch: factor for this block, then a step onwards
  static float glide(float&pos,i32 amt,i32 time,float up,float down){ float s=pos*(float)amt; float r=1.f+(amt<0?down:up)*s; if(pos<1.f){ i32 k=time+1; pos=pos+rcp((float)(k+k)); if(1.f<pos)pos=1.f; } return r; }
  void render(const Par&p,float*out)override{ using F=FmPar; auto&t=tb(); float x[N]={},y[N]={}; float b=(float)incBase;
    float pitch=(t.ct(p.i(4))*t.st(p.i(60)))*t.ct(12*p.i(OCT)); float pm=pitch*glide(posMod,p.i(232),p.i(228),0.111111112f,0.013888889f);
    const int16_t*wc=p.i(F::CAROFF)?nullptr:t.table(p.i(F::CAR)),*wm=p.i(F::MODOFF)?nullptr:t.table(p.i(F::MOD)); float inM=pm*b,raM=fmRatio(p.i(F::RATIO))*inM,depth=3.05175781e-05f*fmDepth(p);
    if(decay.live){ if(wm){ if(FORM==1)mod.run(p,F::MOD,wm,raM,depth,[&](int n,float v){ x[n]=v; }); else mod.feedback(p,F::MOD,wm,raM,depth,0.f,x); }
      if(FORM==2&&wc)mod2.feedback(p,F::CAR,wc,inM,depth,0.f,y);
      float v=R127*(float)p.i(F::DECAY); decay.run(v*(159200.f*v)+800.f,x,FORM==2?y:nullptr); }
    float pc=pitch*glide(posCar,p.i(220),p.i(216),0.0158730168f,0.00793650839f),inC=pc*b,level=3.05175781e-05f*waveGain(p.i(F::CAR));
    if(!wc)std::fill(x,x+N,0.f); else if(FORM==1)car.freqMod(p,F::CAR,wc,inC,level,x); else car.phaseMod(p,F::CAR,wc,inC,level,x);
    if(FORM==2){ if(!wm)std::fill(y,y+N,0.f); else car2.phaseMod(p,F::MOD,wm,inC*fmRatio(p.i(F::RATIO)),level,y); for(int i=0;i<N;i++)x[i]=x[i]*y[i]; }
    finish(p,ENV,0.642444015f,x,out); } };

// FM snare: phase modulation without sweeps
struct SdFm:FmVoice<SnareNoise>{ ModOsc mod,car; static constexpr int OCT=288,ENV=216;
  void on(const Par&p,int note,int velo,bool)override{ using F=FmPar; this->begin(p,note,velo); float inc=startPitch(p,OCT); mod.ri=1; mod.start(p,F::MOD,inc*fmRatio(p.i(F::RATIO)),3.05175781e-05f*(R127*(float)p.i(F::DEPTH))); car.start(p,F::CAR,inc,3.05175781e-05f); }
  void render(const Par&p,float*out)override{ using F=FmPar; auto&t=tb(); float x[N]={}; float pitch=t.ct(12*p.i(OCT))*(t.st(p.i(60))*t.ct(p.i(4))),inc=pitch*(float)incBase;
    const int16_t*wc=p.i(F::CAROFF)?nullptr:t.table(p.i(F::CAR)),*wm=p.i(F::MODOFF)?nullptr:t.table(p.i(F::MOD));
    if(decay.live&&wm){ mod.feedback(p,F::MOD,wm,inc*fmRatio(p.i(F::RATIO)),3.05175781e-05f*fmDepth(p),0.f,x); float v=R127*(float)p.i(F::DECAY); decay.run(32000.f*(0.0250000004f+v*(4.9749999f*v)),x); }
    if(!wc)std::fill(x,x+N,0.f); else car.phaseMod(p,F::CAR,wc,inc,3.05175781e-05f*waveGain(p.i(F::CAR)),x);
    finish(p,ENV,0.42829603f,x,out); } };
} }
