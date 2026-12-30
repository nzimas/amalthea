#pragma once
// Blocks shared by the hats, the cowbell and the hand clap: noise with its own fade, a two-pole filter
// whose cutoff follows one parameter, the amplifier with a gain per voice, a tick with adjustable level.
#include "core.hpp"
namespace amalthea::mor { namespace metal {
// The original has no denormal numbers. Held for one block, so that quiet tails are equal too; restores the caller's mode.
struct FlushDenormals{
#if defined(__aarch64__)
  u64 old; FlushDenormals(){ asm volatile("mrs %0, fpcr":"=r"(old)::"memory"); u64 on=old|(1ull<<24); asm volatile("msr fpcr, %0"::"r"(on):"memory"); } ~FlushDenormals(){ asm volatile("msr fpcr, %0"::"r"(old):"memory"); }
#else
  FlushDenormals(){}
#endif
  FlushDenormals(const FlushDenormals&)=delete; FlushDenormals&operator=(const FlushDenormals&)=delete; };
constexpr float HALF63=0.00793650839f; // 1/126

// Noise that fades along a curve instead of a straight line. fade = level of the curve per parameter step, slow = longest time in blocks.
struct FadeNoise:Noise{ float fade=0.00314960629f,slow=5000.f,env=0.f; i32 stage=-1;
  FadeNoise(float f,float s):fade(f),slow(s){}
  void start(const Par&p,int o){ Noise::on(p,o); env=1.f; stage=1; }
  // fills n with this block of noise, silence when it has ended or is switched off
  void block(const Par&p,int o,float*n){
    if(p.i(o+28)){ clear(n); return; }
    float g=fill(p,o,n); i32 t=p.i(o); g=t==1?6.f:t==2?10.f:t==4?g:1.f; // the generator goes on when the noise is silent
    if(stage<0){ clear(n); return; }
    float q=1.f-(fade*(float)p.i(o+4))*env,to=g*(1.f-q*q),d=K64*(to-level);
    float g0=level,g1=d+level,g2=level+(d+d),g3=3.f*d+level,d4=4.f*d;
    for(int i=0;i<N;i+=4){ n[i]=g0*n[i]; n[i+1]=g1*n[i+1]; n[i+2]=n[i+2]*g2; n[i+3]=n[i+3]*g3; g0+=d4; g1+=d4; g2+=d4; g3+=d4; }
    float len=K64*0.5f*(float)(p.i(o+8)+1); level=to; env=env-rcp((len*len)*slow);
    if(env<=0.f){ stage=stage==1?0:-1; env=0.f; } }
  static void clear(float*n){ std::memset(n,0,N*sizeof(float)); } };

enum class Pass{ Low,High };
// lo..hi = cutoff coefficient at 0 and at 127, damp = damping
struct Filter{ float lo,hi,damp; Svf1 s{};
  float cutoff(i32 v)const{ return lo+(R127*(float)v)*(hi-lo); }
  template<Pass M> void run(float g,float*x){ float k=g+damp,d=rcp(1.f+g*k),a=s.a,b=s.b;
    for(int i=0;i<N;i++){ float h=d*(x[i]-(b+k*a)),v=g*h,m=a+v,w=g*m,l=b+w; b=l+w; a=m+v; x[i]=M==Pass::High?h:l; }
    s.a=a; s.b=b; } };

inline float pitchAt(const Par&p,int octave){ auto&t=tb(); return t.ct(12*p.i(octave))*(t.st(p.i(60))*t.ct(p.i(4))); }
inline bool loudTable(i32 w){ return w>56&&60>w; } // tables that play at double level
} }
