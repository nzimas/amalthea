#pragma once
// Ride: two wavetable oscillators on a ratio, each read twice (plain, and with phase in floating point),
// ring modulation and phase modulation between them, fading noise, a mix of both paths.
#include "cluster.hpp"
namespace amalthea::mor { namespace cluster {
constexpr float kRideRatio1[10]={1.79499996f,1.73205078f,1.11803401f,1.41421354f,1.55555558f,2.5f,1.26744998f,2.13499999f,0.698639989f,1.42857146f};
constexpr float kRideRatio2[10]={0.5f,1.f,4.f,1.f,1.f,0.5f,0.850000024f,0.850000024f,1.84500003f,1.f};

// One oscillator read twice at the same phase. mod == nullptr: the second reading is plain;
// otherwise it is phase modulated by mod and rounded to 16 bits. mod may be the same buffer as second.
struct TwinOsc:WaveOsc{
  template<bool Mod> void run2(const Par&p,int o,const int16_t*tab,float incT,float ampT,float*first,float*second){
    float dinc=K64*(incT-inc),damp=K64*(ampT-amp),fT=target(p,o),dfr=K64*(fT-frame),i=inc,a=amp,f=frame; u32 h=ph;
    for(int n=0;n<N;n++){ i=dinc+i; a=damp+a; f=dfr+f; const int16_t*w=tab+((size_t)(rint32(f)&255)<<11); u32 k=h>>21; float fr=4.76837386e-07f*(float)(h&0x1fffffu);
      first[n]=a*(fr*(float)w[(k+1)&2047]+(float)w[k]*(1.f-fr));
      float q=4.76837386e-07f*(float)h; if(Mod)q=fromBits(0x43eb67aeu)*second[n]+q; i32 t=(i32)q; float r=q-(float)t; u32 j=(u32)t&2047u; float s0=(float)w[j],s1=(float)w[(j+1)&2047];
      if(Mod)second[n]=(float)(int16_t)(i32)(r*s1+(float)(int16_t)(i32)((1.f-r)*s0))*a; else second[n]=a*(r*s1+(1.f-r)*s0);
      h+=toU32(i); }
    ph=h; amp=ampT; frame=fT; inc=incT; } };

// Noise whose level follows an exponential fall: same colours as Noise, own gains and envelope.
struct FadingNoise{ Noise src; float left=0.f; int state=-1; // o as in Noise
  void on(const Par&p,int o){ src.on(p,o); left=1.f; state=1; }
  void run(const Par&p,int o,float*mix){ if(p.i(o+28))return; float x[N]; float g=src.fill(p,o,x); i32 t=p.i(o); g=t==1?6.f:t==2?10.f:t==4?1.f+R127*(float)p.i(o+24):1.f; if(state<0)return;
    float q=1.f-(fromBits(0x3b010204u)*(float)p.i(o+4))*left,to=g*(1.f-q*q),l=src.level,d=K64*(to-l),d4=4.f*d,l0=l,l1=d+l,l2=(d+d)+l,l3=3.f*d+l;
    for(int i=0;i<N;i+=4){ mix[i]=mix[i]+l0*x[i]; mix[i+1]=mix[i+1]+l1*x[i+1]; mix[i+2]=mix[i+2]+l2*x[i+2]; mix[i+3]=mix[i+3]+l3*x[i+3]; l0=d4+l0; l1=d4+l1; l2=d4+l2; l3=d4+l3; }
    src.level=to; float s=0.0078125f*(float)(p.i(o+8)+1); left=left-rcp((s*s)*1000.f); if(left<=0.f){ left=0.f; state=state==1?0:-1; } } };

// Parameters: 16 depth of phase modulation (0 deepest), 24 pair of ratios, 28 brightness, 48 mix, 164 drive, 168.. noise, 212.. envelope, 284 octave.
struct Ride:Voice{ TwinOsc a,b; FadingNoise ns; Svf1 fPhase,fRing,fOut; float phaseMix=0.f,ringMix=0.f; u32*seed()override{ return &ns.src.seed; }
  static int pair(i32 r){ return std::clamp(r,0,9); }
  static float level(i32 w){ return 3.05175781e-05f*(w>56&&60>w?1.f:0.5f); }
  void on(const Par&p,int note,int velo,bool)override{ base(note,velo); auto&t=tb(); float inc=t.ct(12*p.i(284))*(t.st(p.i(60))*(t.ct(p.i(4))*(float)incBase));
    ns.on(p,168); a.ri=0; b.ri=1; a.on(p,64,inc,true); b.on(p,104,kRideRatio1[pair(p.i(24))]*inc,true); a.amp=b.amp=fromBits(0x37800000u);
    float m=R127*(float)p.i(48),w=1.f-m; ringMix=m*5.f; phaseMix=w+w; }
  void render(const Par&p,float*out)override{ float x[N],y[N],z[N]; auto&t=tb(); int k=pair(p.i(24));
    float inc=kRideRatio2[k]*((t.ct(12*p.i(284))*(t.st(p.i(60))*t.ct(p.i(4))))*(float)incBase);
    const int16_t*wa=t.table(p.i(64)),*wb=t.table(p.i(104));
    if(wb&&!p.i(140)){ b.run2<false>(p,104,wb,kRideRatio1[k]*inc,level(p.i(104)),x,y); float g=1.f+9.f*(1.f-R127*(float)p.i(16)); for(float&v:y)v=g*v; } else for(int i=0;i<N;i++)x[i]=y[i]=0.f;
    if(wa&&!p.i(100))a.run2<true>(p,64,wa,inc,level(p.i(64)),z,y); else for(int i=0;i<N;i++)z[i]=y[i]=0.f;
    float c=R127*(float)p.i(28); highPass(fPhase,between(fromBits(0x3ed40eb9u),fromBits(0x3f2ad2f8u),c),0.5f,y,y);
    for(int i=0;i<N;i++)x[i]=(y[i]+1.f)*(z[i]*x[i]);
    bandPass(fRing,between(fromBits(0x3e4b6b0bu),fromBits(0x3ed40eb9u),c),1.5f,x,x);
    for(int i=0;i<N;i++)z[i]=x[i]*10.f; ns.run(p,168,z); highPass(fOut,fromBits(0x3f909814u),fromBits(0x3e998000u),z,z);
    float m=R127*(float)p.i(48),w=1.f-m,rT=5.f*m,pT=w+w,dr=K64*(rT-ringMix),dp=K64*(pT-phaseMix),dr4=4.f*dr,dp4=4.f*dp;
    float r[4]={ringMix,dr+ringMix,(dr+dr)+ringMix,dr*3.f+ringMix},q[4]={phaseMix,dp+phaseMix,phaseMix+(dp+dp),3.f*dp+phaseMix};
    for(int i=0;i<N;i+=4)for(int j=0;j<4;j++){ x[i+j]=r[j]*x[i+j]+(q[j]*y[i+j]+z[i+j]); r[j]=dr4+r[j]; q[j]=dp4+q[j]; }
    ringMix=rT; phaseMix=pT; drive(p,164,x); eg.run(p,212,x,out,0.709626794f); } };
} }
