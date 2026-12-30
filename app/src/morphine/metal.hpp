#pragma once
// Metallic voices: two hats of three oscillators in fixed ratios, and a cowbell of two, all with ring modulation.
#include "fade.hpp"
namespace amalthea::mor { namespace metal {
constexpr float kChord[10][3]={{1.f,1.61803401f,0.618034005f},{1.f,1.65999997f,3.42000008f},{1.f,1.89999998f,2.79999995f},{1.f,1.20000005f,2.07360029f},{1.f,1.25999999f,1.60000002f},
  {1.f,1.61803401f,2.61803389f},{1.85474515f,2.114784f,2.32874608f},{2.11450005f,2.69874501f,3.01458693f},{1.f,1.24593794f,1.76321507f},{1.f,1.20000005f,1.39999998f}};

// Three oscillators on one set of parameters (64 ..) and a straight pitch sweep.
struct Chord{ WaveOsc os[3]; float pos=0.f;
  static const float*ratios(const Par&p){ return kChord[std::clamp(p.i(24),0,9)]; }
  void on(const Par&p,int octave,u32 incBase){ auto&t=tb(); pos=0.f; const float*r=ratios(p); float inc=t.ct(12*p.i(octave))*(t.st(p.i(60))*(t.ct(p.i(4))*(float)incBase));
    for(int k=0;k<3;k++){ os[k].ri=k; os[k].on(p,64,inc*r[k],true); os[k].amp=1.01725263e-05f; } }
  // time, amount: offsets of the sweep; v[k] receives oscillator k. The first one has no ratio.
  void run(const Par&p,int octave,int time,int amount,u32 incBase,float v[3][N]){
    i32 a=p.i(amount); float f=pos*(float)a; f=a<0?1.f+f*HALF63:1.f+f*R63; float inc=(f*pitchAt(p,octave))*(float)incBase;
    if(pos<1.f){ i32 k=p.i(time)+1; pos=rcp((float)(k+k))+pos; if(pos>1.f)pos=1.f; }
    i32 w=p.i(64); const int16_t*tab=tb().table(w); if(!tab||p.i(100)){ std::memset(v,0,3*N*sizeof(float)); return; }
    const float*r=ratios(p); float amp=3.05175781e-05f*(loudTable(w)?0.666666687f:0.333333343f);
    for(int k=0;k<3;k++){ float*o=v[k]; os[k].run(p,64,tab,k?r[k]*inc:inc,amp,[o](int n,float y){ o[n]=y; }); } } };

struct HatClosed:Voice{ Chord ch; FadeNoise ns{0.00314960629f,5000.f}; Tick tk;
  Filter low{1.4994663f,10.2163124f,1.41796875f},high{0.198650524f,1.21836424f,1.41796875f};
  u32*seed()override{ return &ns.seed; }
  void on(const Par&p,int note,int velo,bool)override{ base(note,velo); ns.start(p,128); tk.on(p,160); ch.on(p,260,incBase); }
  void render(const Par&p,float*out)override{ FlushDenormals quiet; float v[3][N],n[N],mix[N]; ch.run(p,260,176,180,incBase,v); ns.block(p,128,n);
    for(int i=0;i<N;i++){ float x=v[0][i],y=v[1][i],z=v[2][i],q=n[i]; mix[i]=((q*z)+((q*y)+((q*x)+((z*y)+((z*x)+((y*x)+(z+(y+x))))))))+x; }
    tk.run(p,160,mix); high.run<Pass::High>(high.cutoff(p.i(36)),mix); low.run<Pass::Low>(low.cutoff(p.i(44)),mix); drive(p,124,mix); eg.run(p,188,mix,out,4.5f); } };

struct HatOpen:Voice{ Chord ch; FadeNoise ns{0.00314960629f,5000.f};
  Filter low{1.00015545f,10.2163124f,1.41796875f},high{0.0985582694f,0.302577704f,1.41796875f};
  u32*seed()override{ return &ns.seed; }
  void on(const Par&p,int note,int velo,bool)override{ base(note,velo); ns.start(p,128); ch.on(p,244,incBase); }
  void render(const Par&p,float*out)override{ FlushDenormals quiet; float v[3][N],n[N],mix[N]; ch.run(p,244,160,164,incBase,v); ns.block(p,128,n); float ring=R127*(float)p.i(48);
    for(int i=0;i<N;i++){ float x=v[0][i],y=v[1][i],z=v[2][i],s=z+(y+x); mix[i]=((s*n[i])+((((y*z)+(x*(z+y)))*ring)+s))+x; }
    low.run<Pass::Low>(low.cutoff(p.i(44)),mix); high.run<Pass::High>(high.cutoff(p.i(36)),mix); drive(p,124,mix); eg.run(p,172,mix,out,0.22134003f); } };

// Two oscillators with their own tables. 20 = balance, 92 = interval, 48 = ring modulation, 28 = noise in it, 36 = high pass.
struct Cowbell:Voice{ WaveOsc a,b; FadeNoise ns{0.00314960629f,5000.f}; Tick tk; Filter high{0.036324665f,0.10348618f,0.787109375f};
  static constexpr int A=64,B=104,NS=184,TK=168,OCT=288;
  u32*seed()override{ return &ns.seed; }
  static float interval(const Par&p){ return 1.f+0.875f*(0.0078125f*(float)(p.i(92)+1)); }
  void on(const Par&p,int note,int velo,bool)override{ base(note,velo); ns.start(p,NS); tk.on(p,TK); auto&t=tb(); b.ri=1;
    float inc=t.ct(12*p.i(OCT))*(t.st(p.i(60))*((float)incBase*t.ct(p.i(4)))),bal=HALF63*(float)p.i(20);
    a.on(p,A,inc,true); a.amp=(0.5f-bal)*3.05175781e-05f; b.on(p,B,interval(p)*inc,true); b.amp=3.05175781e-05f*(bal+0.5f); }
  static void oscillator(WaveOsc&o,const Par&p,int at,float inc,float level,float*x){ i32 w=p.i(at); const int16_t*tab=tb().table(w); if(!tab||p.i(at+36)){ FadeNoise::clear(x); return; }
    if(loudTable(w))level=level+level; o.run(p,at,tab,inc,3.05175781e-05f*level,[x](int n,float y){ x[n]=y; }); }
  void render(const Par&p,float*out)override{ FlushDenormals quiet; float x[N],y[N],n[N]; float inc=pitchAt(p,OCT)*(float)incBase,bal=HALF63*(float)p.i(20);
    oscillator(a,p,A,inc,0.5f-bal,x); oscillator(b,p,B,interval(p)*inc,0.5f+bal,y); ns.block(p,NS,n);
    float ring=R127*(float)p.i(48),dirt=R127*(float)p.i(28);
    for(int i=0;i<N;i++){ float q=n[i]*(y[i]*dirt)+x[i]*(y[i]+dirt*n[i]); x[i]=x[i]+(ring*q+(n[i]+y[i])); }
    tk.run(p,TK,x); high.run<Pass::High>(high.cutoff(p.i(36)),x); drive(p,164,x); eg.run(p,216,x,out,0.796214342f); } };
} }
