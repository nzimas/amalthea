#pragma once
// Closed hat and cymbal: the shared cluster with their own ratios, band split and sum.
#include "cluster.hpp"
namespace amalthea::mor { namespace cluster {
constexpr float kHatRatio[12][6]={
  {1.f,1.61803401f,0.618034005f,2.61803412f,0.381965995f,4.23606825f},
  {1.f,1.93463409f,1.48487806f,2.54975605f,2.63414645f,3.90243912f},
  {1.f,1.81362963f,1.5f,2.49447274f,2.26916528f,1.12471712f},
  {1.f,1.00221729f,1.10864747f,1.11086476f,1.15742791f,1.49445677f},
  {1.f,1.13152397f,1.35908139f,1.65762007f,1.94780791f,2.39457202f},
  {1.f,1.61803401f,2.61803389f,4.23606777f,6.85410213f,11.0901699f},
  {1.f,0.689999998f,1.26450002f,1.84769869f,2.86500001f,8.57786083f},
  {1.f,0.684000015f,0.881359994f,1.24899995f,1.954f,5.94571018f},
  {1.f,0.489672005f,1.16540003f,1.24899995f,1.44755197f,1.88564205f},
  {1.f,1.12558138f,1.1534884f,1.19534886f,1.40465117f,1.72558141f},
  {1.f,1.61803401f,0.618034005f,2.61803412f,0.381965995f,4.23606825f},
  {1.f,1.65999997f,3.42000008f,4.13000011f,5.90999985f,6.30999994f}};
constexpr float kCymbalRatio[12][6]={
  {1.f,1.61803401f,0.618034005f,2.61803412f,0.381965995f,4.23606825f},
  {1.f,1.93463409f,1.48487806f,2.54975605f,2.63414645f,3.90243912f},
  {1.f,1.81362963f,1.5f,2.49447274f,2.26916528f,1.12471712f},
  {1.f,1.48270822f,1.80029225f,2.54603028f,1.75060892f,1.23867512f},
  {1.f,1.13152397f,1.35908139f,1.65762007f,1.94780791f,2.39457202f},
  {1.f,1.61803401f,2.61803389f,4.23606777f,6.85410213f,11.0901699f},
  {1.f,0.689999998f,1.26450002f,1.84769869f,2.86500001f,11.5778608f},
  {1.f,0.684000015f,0.881359994f,1.24899995f,1.954f,5.94571018f},
  {1.f,0.489672005f,1.16540003f,1.24899995f,1.44755197f,1.88564205f},
  {1.f,1.12558138f,1.1534884f,1.19534886f,1.40465117f,1.72558141f},
  {1.f,1.61803401f,0.618034005f,2.61803412f,0.381965995f,4.23606825f},
  {1.f,1.65999997f,3.42000008f,4.13000011f,5.90999985f,6.30999994f}};
// Parameters: 24 row of ratios, 28 balance of body and shimmer, 36 brightness (the three high-passes), 164 drive, 168.. envelope.
struct Metal:Voice{ Cluster cl; BodyEg body; ShimmerEg shimmer; Svf1 low,high,h1,h2,h3;
  static int row(i32 r){ return std::clamp(r,0,11); }
  void start(const Par&p,const float(*ratio)[6],int note,int velo){ base(note,velo); body.on(); shimmer.on(); auto&t=tb(); cl.on(p,ratio[row(p.i(24))],t.ct(12*p.i(240))*(t.st(p.i(60))*((float)incBase*t.ct(p.i(4))))); }
  float pitch(const Par&p)const{ auto&t=tb(); return t.ct(12*p.i(240))*(t.st(p.i(60))*t.ct(p.i(4))); }
  // The three high-passes; which one a buffer goes through differs between the voices.
  void brighten(const Par&p,float*a,float*b,float*c){ float t=R127*(float)p.i(36);
    highPass(h1,between(fromBits(0x3e4b6b0bu),fromBits(0x3ed40eb9u),t),1.f,a,a); highPass(h2,between(fromBits(0x3f800518u),fromBits(0x3fbfee83u),t),1.f,b,b); highPass(h3,between(fromBits(0x3f9bf35cu),fromBits(0x3fefbe29u),t),0.5f,c,c); }
  void finish(const Par&p,float level,float*x,float*out){ drive(p,164,x); eg.run(p,168,x,out,level); } };

struct HatClosed:Metal{ StrikeEg<false> strike;
  void on(const Par&p,int note,int velo,bool)override{ start(p,kHatRatio,note,velo); strike.on(); }
  void render(const Par&p,float*out)override{ float x[N]={},a[N],b[N]; cl.render(p,kHatRatio[row(p.i(24))],pitch(p)*(float)incBase,x);
    highPass(low,fromBits(0x3ea93448u),fromBits(0x3e468000u),x,a); highPass(high,fromBits(0x3f542416u),fromBits(0x3e120000u),x,b);
    float v=R127*(float)p.i(28),w=1.f-v; bool lo=p.i(28)<64; body.run(lo?1.f:w+w,a); strike.run(b,x); shimmer.run(lo?v+v:1.f,b);
    brighten(p,a,x,b); for(int i=0;i<N;i++)x[i]=(12.f*b[i]+2.5f*a[i])+x[i]; finish(p,0.517487407f,x,out); } };

struct Cymbal:Metal{ StrikeEg<true> strike;
  void on(const Par&p,int note,int velo,bool)override{ start(p,kCymbalRatio,note,velo); strike.on(); }
  void render(const Par&p,float*out)override{ float x[N]={},a[N],b[N]; cl.render(p,kCymbalRatio[row(p.i(24))],pitch(p)*(float)incBase,x);
    bandPass(high,fromBits(0x3f542416u),fromBits(0x3e120000u),x,b);
    float v=R127*(float)p.i(28),w=v-0.5f; bool lo=p.i(28)<64; body.run(lo?1.f:1.f-(w+w),x); strike.run(b,a); shimmer.run(lo?v+v:1.f,b);
    brighten(p,x,a,b); for(int i=0;i<N;i++)x[i]=(100.f*b[i]+20.f*a[i])+x[i]; finish(p,0.0888888836f,x,out); } };
} }
