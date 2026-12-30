#pragma once
// The track filter: one state-variable core in six shapes, with its own delay / attack / decay envelope.
#include "core.hpp"
namespace amalthea::mor {
// per block of 2 ms: 0.1 (20 ms) down to 1/15000 (30 s); shared by the modulation envelope
inline float slowRate(int v){ float x=(float)(127-v)*R127; return x*x*x*fromBits(0x3dcca9d9u)+fromBits(0x388bcf65u); }
struct FilterPar{ int type=0; float cut=14400,k=.1f,gain=1,atk=0,dcy=0,depth=0; int delay=0; bool invert=false,loop=false; };
inline FilterPar filterPar(const int16_t*s){ FilterPar p; p.type=std::clamp<int>(s[63],0,6); auto q=[](int v){ return std::clamp(v,0,127); };
  double x=q(s[64])/127.0; p.cut=s[64]>0||p.type!=2?(float)std::floor(14360.0*x*x+40.0+0.5):20.f;
  float v=(float)q(s[65]); static const float A=9.9f*R127,B=1.9f*R127; p.k=p.type==3?rcp(1.f/(v*B+.1f)):rcp(v*A+.1f);
  p.gain=p.type>=4?std::clamp<int>(s[66],-63,63)*(1.f/63.f):1.f; p.depth=R127*(float)q(s[68]); p.delay=q(s[69])*1000/127; p.atk=slowRate(q(s[70])); p.dcy=slowRate(q(s[71])); p.invert=s[72]!=0; p.loop=s[73]!=0; return p; }
// delay, attack, decay; the filter and the modulation envelope share it
struct SlowEg{ int stage=-1,wait=0; float value=0,sign=1; void on(){ stage=0; value=0; sign=1; wait=0; }
  float next(int delay,float atk,float dcy,bool loop){ if(stage<0)return value; if(wait<delay){ wait++; return 0; }
    const float target[3]={1,1,0},rate[3]={atk,0,dcy}; value=rate[stage]*sign+value; float t=target[stage]; bool hit=sign>0?value>=t:value<=t; if(!hit)return value; value=t;
    if(stage==0){ stage=2; sign=target[2]>=value?1.f:-1.f; } else { sign=1; if(loop)stage=0; else { stage=-1; wait=0; } }
    return value; } };
struct TrackFilter{
  SlowEg eg; float s1=0,s2=0,cut=0;
  void on(){ eg.on(); }
  static float tanOf(float cut){ float v=cut*fromBits(0x38cde32eu),q=v*v; return v*rcp(1.f-q*rcp(3.f-q*rcp(5.f-rcp(7.f)*q))); }
  void run(const FilterPar&p,float*x){ if(!p.type)return;
    float e=eg.next(p.delay,p.atk,p.dcy,p.loop); e=p.depth*e; if(p.invert)e=-e; e=std::clamp(e,-1.f,1.f); cut=p.cut+e*(e<0?p.cut-40.f:14400.f-p.cut); cut=std::clamp(cut,40.f,14400.f);
    float g=tanOf(cut),k=p.k,A=p.gain,a=g+k,d=rcp(1.f+g*a);
    for(int i=0;i<64;i++){ float in=x[i],hp=d*(in-(s2+a*s1)),w=g*hp,bp=s1+w,u=g*bp,lp=s2+u;
      switch(p.type){ case 1:x[i]=lp;break; case 2:x[i]=hp;break; case 3:x[i]=k*bp;break; case 4:x[i]=A*lp+in;break; case 5:x[i]=A*hp+in;break; default:x[i]=A*(k*bp)+in; }
      s1=bp+w; s2=lp+u; } }
};
}
