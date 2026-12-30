#pragma once
// Closed hat, open hat and cymbal: banks of detuned wavetable oscillators.
#include "ring.hpp"
namespace amalthea::mor { namespace ring {
// Ratios of the six oscillators; the last row belongs to one hat each
constexpr float HAT_RATIO[11][6]={
  {1.f,1.61803401f,0.618034005f,2.61803412f,0.381965995f,4.23606825f},
  {1.f,1.65999997f,3.42000008f,4.13000011f,5.90999985f,6.30999994f},
  {1.f,1.89999998f,2.79999995f,3.70000005f,4.5999999f,5.5f},
  {1.f,1.20000005f,2.07360029f,3.58318162f,6.19173861f,10.6993256f},
  {1.f,1.25999999f,1.60000002f,2.f,2.4000001f,3.20000005f},
  {1.f,1.61803401f,2.61803389f,4.23606777f,6.85410213f,11.0901699f},
  {1.f,0.689999998f,1.26450002f,1.84769869f,2.86500001f,11.5778608f},
  {1.f,0.684000015f,0.881359994f,1.24899995f,1.954f,5.94571018f},
  {1.f,0.686985135f,0.867596507f,1.26728618f,1.35689688f,1.66060603f},
  {1.f,1.20000005f,1.39999998f,1.60000002f,1.79999995f,2.f},
  {1.f,1.5f,2.f,2.25f,2.5f,3.f}};

struct ClosedHat:Voice{ Bank<6> bank; Tick tk; CountedNoise ns; Svf hp,lp; u32*seed()override{ return &ns.gen.seed; }
  static constexpr int OCT=300; static constexpr Range HP{0x3e4b6b0bu,0x3f9bf35cu},LP{0x3fbfee83u,0x41237604u};
  void on(const Par&p,int note,int velo,bool legato)override{ base(note,velo); ns.on(p,168); tk.on(p,200); bank.on(p,HAT_RATIO[std::clamp(p.i(24),0,9)],tunedInc(p,OCT,incBase),p.i(88)!=0||!legato); }
  void render(const Par&p,float*out)override{ float x[N]={},inc=tuned(p,OCT)*(float)incBase;
    for(int k=0;k<6;k++)bank.one(p,k,inc,[&](int n,float v){ x[n]=v+x[n]; }); // the ratios only colour the first block: all six glide to one pitch
    ns.run(p,168,NOISE,x); tk.run(p,200,x); hp.high(HP.at(R127*(float)p.i(36)),FLAT,x); lp.low(LP.at(R127*(float)p.i(44)),FLAT,x); drive(p,164,x); eg.run(p,228,x,out,1.58865643f); } };

struct OpenHat:Voice{ LineSweep sw; Bank<6> bank; CountedNoise ns; Svf hp; u32*seed()override{ return &ns.gen.seed; }
  static constexpr int OCT=284; static constexpr Range HP{0x3dc9d8ebu,0x3f2ad2f8u};
  static const float*ratio(const Par&p){ i32 r=std::clamp(p.i(24),0,9); return HAT_RATIO[r==9?10:r]; }
  void on(const Par&p,int note,int velo,bool)override{ base(note,velo); sw.on(); ns.on(p,168); bank.on(p,ratio(p),tunedInc(p,OCT,incBase),true); }
  void render(const Par&p,float*out)override{ float x[N]={},inc=(sw.factor(p.i(204))*tuned(p,OCT))*(float)incBase; sw.step(LineSweep::slow(p.i(200))); const float*r=ratio(p);
    for(int k=0;k<6;k++)bank.one(p,k,inc*r[k],[&](int n,float v){ x[n]=v+x[n]; });
    ns.run(p,168,NOISE,x); hp.high(HP.at(R127*(float)p.i(36)),FLAT,x); drive(p,164,x); eg.run(p,212,x,out,0.77623111f); } };

struct Cymbal:Voice{ LineSweep sw; Bank<3> bank; Tick tk; CountedNoise ns; Svf hp,lp; float bright=1.f; u32*seed()override{ return &ns.gen.seed; }
  static constexpr int OCT=300; static constexpr Range HP{0x3d20d97cu,0x3da17a55u},LP{0x3e17f97cu,0x401a54abu};
  static const float*ratio(const Par&p){ static constexpr float R[10][3]={{1.f,1.61803401f,0.618034005f},{1.f,1.65999997f,3.42000008f},{1.f,1.89999998f,2.79999995f},{1.f,1.20507395f,1.42494714f},{1.f,1.13152397f,1.35908139f},{1.f,1.61803401f,2.61803389f},{0.5f,0.846400023f,0.63499999f},{0.125f,0.464249998f,0.524999976f},{0.5f,0.846400023f,0.665000021f},{1.f,1.5f,2.f}}; return R[std::clamp(p.i(24),0,9)]; }
  void on(const Par&p,int note,int velo,bool)override{ base(note,velo); sw.on(); bright=1.f; ns.on(p,168); tk.on(p,200); bank.on(p,ratio(p),tunedInc(p,OCT,incBase),true); }
  void render(const Par&p,float*out)override{ float a[N]={},x[N]={},c[N]={},z[N]={},inc=(sw.factor(p.i(220))*tuned(p,OCT))*(float)incBase; sw.step(LineSweep::slow(p.i(216))); const float*r=ratio(p);
    bank.one(p,0,inc,[&](int n,float v){ a[n]=v; }); bank.one(p,1,inc*r[1],[&](int n,float v){ x[n]=v; }); bank.one(p,2,inc*r[2],[&](int n,float v){ c[n]=v; }); ns.run(p,168,NOISE+NOISE,z);
    for(int i=0;i<N;i++)x[i]=(z[i]+(c[i]+(a[i]+(z[i]*a[i]+c[i]*a[i]))))+x[i]; // the first oscillator rings against noise and the third
    hp.high(HP.at(R127*(float)p.i(36)),0.787109375f,x); lp.low(LP.at(bright*bright),FLAT,x);
    i32 d=p.i(32); bright=bright-0.00333333341f*(d<64?0.5f+R126*(float)d:1.f+R63*(float)(d-64)); if(bright<0.f)bright=0.f;
    tk.run(p,200,x); drive(p,164,x); eg.run(p,228,x,out,0.181405902f); } };
} }
