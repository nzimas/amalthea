#pragma once
// Shared blocks of the drum voices: pitch sweep, wavetable oscillator, tick, noise, drive, amplifier envelope.
// 32 kHz, blocks of 64 samples, 32-bit float, the original order of operations. Compile with -ffp-contract=off.
#include <cmath>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <atomic>
#include "tables.hpp"
namespace amalthea::mor {
using u32=uint32_t; using i32=int32_t; using u64=uint64_t; using i64=int64_t;
constexpr int N=64;
constexpr float R127=0.00787401572f, R63=0.0158730168f, K64=0.015625f;
inline u32 bits(float x){ u32 v; std::memcpy(&v,&x,4); return v; }
inline float fromBits(u32 v){ float x; std::memcpy(&x,&v,4); return x; }
inline i32 rint32(float x){ return (i32)std::nearbyintf(x); }
inline u32 toU32(float x){ return !(x>0.f)?0u:x>=4294967296.f?0xffffffffu:(u32)x; }
inline float sinQ(float x){ float q=x*x; return x*(1.57079101f+q*(-0.645892859f+q*(0.0794343427f+(-0.00433309516f*q)))); } // sin(pi/2 x)
inline float cheb(int n,float x){ if(n==0)return 1.f; if(n==1)return x; float a=cheb(n-1,x); return a*(x+x)-cheb(n-2,x); }

inline std::atomic<const int16_t*> wavesNow{nullptr}; // 64 tables of 256 waves of 2048 samples
struct Tables{
  float cents[2401],semi[128],note[128],rate[128]; u32 inv[256];
  Tables(){
    for(int c=0;c<=2400;c++)cents[c]=fromBits(bits((float)std::pow(2.0,(c-1200)/1200.0))+(u32)(kCentsFix[c]-'e'));
    for(int i=0;i<128;i++){ semi[i]=fromBits(bits((float)std::pow(2.0,(i-60)/12.0))+(u32)(kSemiFix[i]-'e')); note[i]=fromBits(bits((float)(440.0*std::pow(2.0,(i-69)/12.0)))+(u32)(kNoteFix[i]-'e')); double q=i/127.0; rate[i]=(float)(1.0/(1.0+9999.0*q*q*q*q*q)); }
    for(int i=0;i<256;i++){ double r=1.0/(1.0+(i+0.5)/256.0); r=std::floor(r*512.0+0.5)/512.0; inv[i]=bits((float)r); } }
  float ct(i32 c)const{ return cents[std::clamp(c,-1200,1200)+1200]; }
  float st(i32 n)const{ return semi[std::clamp(n,0,127)]; }
  float hz(i32 n)const{ return note[std::clamp(n,0,127)]; }
  const int16_t*table(i32 w)const{ const int16_t*q=wavesNow.load(std::memory_order_acquire); return q&&w>=0&&w<64?q+((size_t)w<<19):nullptr; }
};
inline Tables tablesNow; inline Tables&tb(){ return tablesNow; }
// 96 random values, new every block, a row its own (the original shares one set among its tracks)
struct Random{ u32 seed=0x2f6e2b1u; float v[96]{}; void next(){ u32 s=seed; for(float&r:v){ u32 x=s*0x19660du+0x3c6ef35fu; u32 y=x^(x<<13); y^=y>>17; y^=y<<5; s=y; r=(float)((y^x)&0xffffu)*3.05180438e-05f-1.f; } seed=s; } };
inline thread_local const float*noise96=nullptr;
// Reciprocal estimate, eight good bits; the original uses it raw.
inline float rcp(float x){ u32 b=bits(x),e=(b>>23)&255u,s=b&0x80000000u; if(!e)return fromBits(s|0x7f800000u); if(e==255u)return fromBits(s); u32 m=b&0x7fffffu; if(!m)return fromBits(s|((254u-e)<<23)); u32 r=tb().inv[m>>15]; return fromBits(s|(r+((127u-e)<<23))); }

// Parameter block of one voice, by byte offset, as the voices read it.
struct Par{ i32 w[84]; float f(int o)const{ return fromBits((u32)w[o>>2]); } i32 i(int o)const{ return w[o>>2]; } void setf(int o,float x){ w[o>>2]=(i32)bits(x); } void set(int o,i32 x){ w[o>>2]=x; } };

inline float bend(float x,float c){ return x*rcp(x+(c-c*x)); }
inline float bow(i32 v){ float q=R63*(float)v; q=q*q; return v<0?1.f-0.99000001f*q:1.f+99.f*q; }

// amount, time and curve of a pitch sweep; gives the pitch factor
struct Sweep{ float pos=0.f; void on(){ pos=0.f; }
  float run(i32 amt,i32 time,i32 curve){ float s=pos; if(s<1.f){ i32 k=time+1; pos=s+rcp((float)(k+k)); if(1.f<pos)pos=1.f; }
    float x=((float)amt*R63)*bend(s,bow(curve)); return amt<0?0.875f*x+1.f:1.f+7.f*x; } };

struct WaveOsc{ // o = offset of its parameters: wave, start, end, speed, curve, direction, restart
  float frame=0.f,inc=0.f,amp=0.f,pos=0.f,hold=0.f,rA=0.f,rStep=0.f; i32 cnt=0,sp=0,looped=0,mult=4,ri=0; u32 ph=0;
  void on(const Par&p,int o,float incT,bool restart){ if(restart){ pos=0.f; looped=0; ph=0; } hold=0.f; cnt=0; i32 d=p.i(o+20);
    rA=d==12?0.5f+0.5f*noise96[63-ri]:d==13?1.f:0.f; float b=0.5f+0.5f*noise96[ri]; sp=p.i(o+12); rStep=(b-rA)*rcp((float)(sp+1)); inc=incT; amp=3.05175781e-05f; }
  float smooth(i32 speed){ cnt++; if(speed!=sp||speed<cnt){ cnt=0; rStep=((0.5f+0.5f*noise96[ri])-rA)*rcp((float)(speed+1)); } rA=rStep+rA; return rA; }
  float shape(i32 d,i32 speed,float x){
    switch(d){ case 1: case 6: return 1.f-x;
      case 2: case 7: { float v=x+x; return 1.f<v?2.f-v:v; }
      case 3: case 8: { float v=x+x; return 1.f-(1.f<v?2.f-v:v); }
      case 4: case 9: return sine(x);
      case 10: { cnt++; if(speed<cnt){ cnt=0; hold=0.5f+0.5f*noise96[ri]; } return hold; }
      case 11: case 12: return smooth(speed);
      case 13: return looped==1?smooth(speed):(sp=speed,x);
      case 14: { float q=(float)(i32)(3.f*x); return q==3.f?1.f:q*0.5f; }
      case 15: { float q=(float)(i32)(4.f*x); return q==4.f?1.f:q*0.333333343f; }
      default: return x; } }
  static float sine(float x){ float v=x+x; v=(v>1.f?2.f-v:v)-0.5f; return 0.5f*(1.f+sinQ(v+v)); }
  float target(const Par&p,int o){ i32 rel=p.i(o+16),d=p.i(o+20),speed=p.i(o+12),st=p.i(o+4); float r=std::fabs((float)rel*R63),c=r*r; c=(c+c)+1.f; if(0<rel)c=rcp(c);
    float old=pos,x=shape(d,speed,old),v=rcp(x+(c-x*c)); float y=(x*v)*(2.00787401f*(float)(p.i(o+8)-st));
    if(old<1.f){ pos=rcp((float)(mult*(speed+1)))+old; if(1.f<=pos){ if(4<d){ looped=1; pos=pos-1.f; } else pos=1.f; } }
    y=y+2.00787401f*(float)st; return y>255.f?255.f:y; }
  // out(n, sample) for every sample of the block
  template<class F> void run(const Par&p,int o,const int16_t*tab,float incT,float ampT,F&&out){
    float dinc=K64*(incT-inc),damp=K64*(ampT-amp),fT=target(p,o),dfr=K64*(fT-frame),i=inc,a=amp,f=frame; u32 h=ph;
    for(int n=0;n<N;n++){ i=dinc+i; a=damp+a; f=dfr+f; u32 k=h>>21; const int16_t*w=tab+((size_t)(rint32(f)&255)<<11); float fr=4.76837386e-07f*(float)(h&0x1fffffu);
      out(n,a*(fr*(float)w[(k+1)&2047]+(float)w[k]*(1.f-fr))); h+=toU32(i); }
    ph=h; amp=ampT; frame=fT; inc=incT; } };

struct Tick{ float v=0.f,sgn=1.f; i32 pos=0; bool live=false; // o = type, level, length, off
  void on(const Par&p,int o){ i32 t=p.i(o); live=true; pos=0; float lv=R127*(float)p.i(o+4); switch(t){ case 0: case 2: case 3: v=lv; break; case 7: v=1.f; break; case 8: v=0.f; sgn=1.f; break; case 1: case 4: case 5: case 6: case 9: v=0.f; break; default: break; } }
  void run(const Par&p,int o,float*mix){
    static const float G[10]={1,1,1,1,1,3,4,1,1.5f,1},T[10]={488,488,488,488,488,480,576,392,424,320}; static const i32 L[10]={40,40,40,40,40,72,104,664,36,20};
    if(p.i(o+12)||!live)return; i32 t=p.i(o); if(t<0||t>9)return; i32 len=rint32(R127*((float)p.i(o+8)*T[t]))+L[t]; if(!(len>pos)){ live=false; return; }
    float lv=G[t]*(0.0157480314f*(float)p.i(o+4)); int n=N; if(pos+N>len){ n=len-pos; pos=len; } else pos+=N; float q=(float)pos*rcp((float)len),to=lv;
    switch(t){ case 1: to=lv*(rcp((float)len)*(float)pos); break; case 2: to=(q<=0.5f?1.f:-1.f)*lv; break; case 3: to=lv*(1.f-(q+q)); break;
      case 4: { float f=5.f*q; f=f-(float)(i32)f; float x=f<=0.5f?1.f-4.f*f:-3.f+4.f*f; float s=sinQ(x),d=s+s; to=lv*((d*cheb(1,s)-cheb(0,s))+0.699999988f*(cheb(3,s)*d-cheb(2,s))); break; }
      case 5: { float x; if(q<=0.5f)x=q+q; else { float e=q-0.5f; x=1.f-(e+e); } to=sinQ(x)*lv; break; }
      case 6: { float z=q-0.5f,g=49.9999962f*(z*z),g2=g*g,g3=g*g2,g5=g2*g3,g4=g2*g2,g6=g3*g3,g7=g*g6; float s=0.166666672f*g3+((1.f+g)+0.5f*g2); to=rcp(((0.00138888892f*g6)+(((0.0416666679f*g4)+s)+0.00833333377f*g5))+0.000198412701f*g7)*lv; break; }
      case 7: to=((rint32(q*20.f)&1)?1.f:0.f)*lv; break; default: break; }
    float d=rcp((float)n)*(to-v),x=v;
    if(t==8)for(int i=0;i<n;i++){ x=d+x; mix[i]=x*sgn+mix[i]; sgn=-sgn; } else if(t==9)for(int i=0;i<n;i++){ x=d+x; mix[i]=mix[i]+x*noise96[i]; } else for(int i=0;i<n;i++){ x=d+x; mix[i]=x+mix[i]; }
    v=to; } };

inline float lcg(u32&s){ u32 x=s*0x19660du+0x3c6ef35fu,y=x^(x<<13); y^=y>>17; y^=y<<5; s=y; return (float)((y^x)&0xffffu)*3.05180438e-05f-1.f; }
// 64-bit integer to float, halves rounded up
inline float fromI64(i64 v){ if(!v)return 0.f; u64 m=v<0?0ull-(u64)v:(u64)v; int z=__builtin_clzll(m); m<<=z; u32 q=(u32)(((m>>39)+1)>>1)+((u32)(189-z)<<23); return fromBits(v<0?q+0x80000000u:q); }
struct Pink{ u64 s=22222; i64 sum=0; i32 row[31]={},cnt=0; float scale=fromBits(0x321d89d9u);
  float next(){ constexpr u64 A=0x0bb38435ull,C=0x3619636bull; cnt=(cnt+1)&0xfff; if(cnt){ int k=__builtin_ctz((unsigned)cnt); s=s*A+C; i32 v=(i32)(s>>32)>>8; sum+=v-(i64)row[k]; row[k]=v; } s=s*A+C; i32 w=(i32)(s>>32)>>8; return scale*fromI64(sum+w); } };
struct Svf1{ float a=0.f,b=0.f; }; // two integrators
struct Noise{ u32 seed=0; float level=0.f,brown=0.f,last=0.f,e1=0.f,e2=0.f; i32 count=0; Svf1 f1,f2; Pink pink; // o = type, level, length, .. +24 colour, +28 off
  void on(const Par&p,int o){ level=(float)p.i(o+4)*R127; brown=noise96[0]; last=noise96[1]; count=0; }
  float fill(const Par&p,int o,float*x){ i32 t=p.i(o); u32 s=seed; float g=0.100000001f;
    if(t==1){ for(int i=0;i<N;i++)x[i]=pink.next(); return 0.600000024f; }
    for(int i=0;i<N;i++)x[i]=lcg(s); seed=s;
    if(t==3){ float l=last; for(int i=0;i<N;i++){ float c=x[i]; x[i]=c-l; l=c; } last=l; }
    else if(t==2){ float b=brown; for(int i=0;i<N;i++){ b=0.995000005f*b+x[i]; x[i]=0.0500000007f*b; } brown=b; float p1=e1,p2=e2; const float A1=fromBits(0xbf7f7f93u),A0=fromBits(0x3f7f7f93u),B1=fromBits(0x3f7eff26u);
      for(int i=0;i<N;i++){ float y=((p1*A1)+(x[i]*A0))+(p2*B1); x[i]=y; p1=y; p2=y; } e1=p1; e2=p2; g=1.f; }
    else if(t==4){ float c=R127*(float)p.i(o+24); float g1=fromBits(0x3e80a16cu)+(fromBits(0x4027d5f5u)-fromBits(0x3e80a16cu))*c,k=g1+fromBits(0x3fb58000u),d=rcp(1.f+g1*k);
      for(int i=0;i<N;i++){ float h=d*(x[i]-(f1.b+k*f1.a)),v=g1*h,m=f1.a+v,w=g1*m,l=f1.b+w; f1.b=l+w; f1.a=m+v; x[i]=h; }
      float lo=fromBits(0x3e0d2f32u),g2=lo+c*(fromBits(0x3f4b1ddeu)-lo),q=1.10000002f+((fromBits(0x3f68f5c3u)*c)+c*(-0.507000029f*c)),qi=rcp(q),k2=g2+qi; d=rcp(1.f+g2*k2);
      for(int i=0;i<N;i++){ float h=d*(x[i]-(f2.b+k2*f2.a)),v=g2*h,m=f2.a+v,w=g2*m,l=f2.b+w; f2.b=l+w; f2.a=m+v; x[i]=5.f*(qi*m)+x[i]; }
      g=c+1.f; }
    return g; }
  void run(const Par&p,int o,float*mix){ if(p.i(o+28))return; float x[N]; float g=fill(p,o,x)/127.f; float to=g*(float)p.i(o+4); i32 end=((p.i(o+8)<<6)+64)>>3; if(count>end){ level=to; return; }
    int n=N; float step=K64; if(!(count+N<end)){ n=end-count; step=n?1.f/(float)n:0.f; to=0.f; } float d=step*(to-level),l=level; for(int i=0;i<n;i++){ l=d+l; mix[i]=mix[i]+l*x[i]; } count+=n; level=to; } };

inline void drive(const Par&p,int o,float*x){ float v=R127*(float)(127-p.i(o)),b=1.f-0.99000001f*(1.f-v*v),c=1.f-b; for(int i=0;i<N;i++)x[i]=x[i]*rcp(c*std::fabs(x[i])+b); }

struct AmpEg{ float vel=0.f,value=0.f,slope=0.f,sign=1.f,gain=0.f; i32 stage=-1; bool hold=false,cut=false;
  void on(float v){ vel=v; stage=0; sign=1.f; cut=false; slope=0.f; gain=0.f; }
  // c = offset of the coefficients: +32 rates of the stages, +44 curve, +52 sustain, +56 scale, +60 release scale
  float next(const Par&p,int c,float level){ float out=value; bool full=false; if(stage>=0){ if(cut)value=slope+value; else { float r=p.f(c+32+4*stage)*p.f(c+56); if(stage==2)r=p.f(c+60)*r; value=r*sign+value; }
      if(stage==0){ if(1.f<=value){ value=1.f; sign=-1.f; stage=1; } }
      else if(stage==1){ float s=p.f(c+52); if(s==1.f){ full=true; if(value<=0.f){ value=1.f; if(!hold){ sign=-1.f; stage=2; } } } else if(value<=s){ if(s<=0.f)stop(); else { value=s; if(!hold){ sign=-1.f; stage=2; } } } }
      else if(stage==2&&value<=0.f)stop(); }
    out=full?1.f:value; float k=p.f(c+44); return level*((out*rcp(out+(k-out*k)))*vel); }
  void stop(){ value=0.f; stage=-1; cut=false; sign=1.f; }
  void run(const Par&p,int c,const float*x,float*out,float level=0.578257501f){ float to=next(p,c,level),d=K64*(to-gain),g0=gain,g1=d+gain,g2=(d+d)+gain,g3=3.f*d+gain,d4=4.f*d; for(int i=0;i<N;i+=4){ out[i]=x[i]*g0; out[i+1]=g1*x[i+1]; out[i+2]=g2*x[i+2]; out[i+3]=x[i+3]*g3; g0=d4+g0; g1=d4+g1; g2=d4+g2; g3=d4+g3; } gain=to; } };

// What every voice is to the engine.
struct Voice{ u32 incBase=0; float freq=0.f,vel=0.f; AmpEg eg; virtual ~Voice()=default; virtual void on(const Par&p,int note,int velo,bool legato)=0; virtual void render(const Par&p,float*out)=0; virtual u32*seed(){ return nullptr; } void cut(){ eg.stage=2; eg.cut=true; eg.slope=-1.f; } void release(){ eg.stage=2; eg.sign=-1.f; } bool active()const{ return eg.stage>=0; }
  void base(int note,int velo){ freq=tb().hz(note); incBase=toU32(freq*fromBits(0x4803126fu)); vel=R127*(float)velo; eg.on(vel); }
  float pitchOf(const Par&p)const{ auto&t=tb(); return t.ct(12*p.i(260))*(t.st(p.i(60))*t.ct(p.i(4))); } };
}
