#pragma once
// One track as the original plays it: patch, five modulators, voice, filter, level and pan. 32 kHz, blocks of 64.
#include "patch.hpp"
#include "filter.hpp"
#include "ranges.hpp"
namespace amalthea::mor {
constexpr int PAN=-2; // targets: place in the patch, -1 none
static const int8_t kTarget[72]={-1,20,25,23,22,24,21,30,35,33,32,34,31,41,42,43,44,45,46,49,50,16,26,27,28,3,2,8,9,10,11,12,13,15,18,19,52,53,54,55,56,57,58,59,60,61,62,64,65,66,68,69,70,71,87,88,89,90,92,-2,94,95,96,97,98,100,-1,-1,75,78,81,84};
inline float volumeOf(int v){ constexpr float LOW=0.251188636f; v=std::clamp(v,0,127); if(v<64){ float x=(float)v*R63; return (LOW*x)*x; } if(v<=100){ float x=(float)(v-63)*(1.f/37.f); return LOW+((1.f-LOW)*x)*x; } return 1.f+(float)(v-100)*(1.f/27.f); }
inline int sensed(int v,int s){ return s<127?v*s/127-s+127:v; }
Voice*make(u32 code,void*place); // in VoiceBytes of its own
constexpr size_t VoiceBytes=1024;
struct Track{
  Track()=default; Track(const Track&)=delete; Track&operator=(const Track&)=delete; // (a voice lives in it)
  int16_t base[113]{},live[113]{}; int vel=0,panBase=63,panLive=63; float raw=0,vm[2]{},left=0,right=0; SlowEg menv; TrackFilter filter; alignas(16) unsigned char place[VoiceBytes]; Voice*voice=nullptr; Random random; Par par{}; FilterPar fp; bool wait=false; int eg[4]{}; int hn=0,hv=0; u32 code=~0u;
  void patch(const int16_t*s,uint32_t seed){ std::memcpy(base,s,226); std::memcpy(live,s,226); for(int q=0;q<4;q++)eg[q]=s[87+q]; u32 k=(uint16_t)s[1]; if(k!=code){ code=k; if(voice)voice->~Voice(); voice=make(k,place); wait=false; if(voice)if(u32*q=voice->seed())*q=seed; } par=buildPar(live); fp=filterPar(live); }
  static float depth(int a){ return 0.0158730168f*(float)a; }
  static int moved(int v,int lo,int hi,float x){ int d=std::min(hi-lo,(int)(std::fabs(x)*(float)(hi-lo+1))); return std::clamp(v+(x<0?-d:d),lo,hi); }
  float velocityMod(int amt,int thr)const{ float t=R127*(float)thr; if(raw<=t||t>=1.f)return 0; return depth(amt)*((raw-t)*(1.f/(1.f-t))); }
  void note(int n,int v){ noise96=random.v; raw=R127*(float)v; vm[0]=velocityMod(live[75],base[76]); vm[1]=velocityMod(live[78],base[79]); menv.on(); hn=n; hv=sensed(v,base[6]); filter.on(); if(!voice)return; if(voice->active()){ if(!voice->eg.cut)voice->cut(); wait=true; } else start(false); }
  void start(bool stolen){ wait=false; voice->on(par,hn,hv,stolen); }
  void release(){ if(voice&&voice->active())voice->release(); }
  // the five sources onto the patch, then everything the voice reads
  void modulate(){ struct{ int t; float x; }m[3]={{base[74],vm[0]},{base[77],vm[1]},{base[86],0}}; bool any=false; for(auto&q:m)any|=q.t>0; if(!any)return;
    m[2].x=menv.next(eg[3]*1000/127,slowRate(eg[0]),slowRate(eg[1]),base[91]!=0)*depth(eg[2]);
    for(int k=0;k<4;k++){ eg[k]=base[87+k]; float x=0; bool on=false; for(int a=0;a<2;a++)if(m[a].t>0&&m[a].t<72&&kTarget[m[a].t]==87+k){ x+=m[a].x; on=true; } if(on)eg[k]=moved(eg[k],kLo[87+k],kHi[87+k],x); } // heard by the envelope a block later
    std::memcpy(live,base,226); panLive=panBase;
    for(int a=0;a<3;a++){ int t=m[a].t; if(t<=0||t>71)continue; float x=m[a].x; for(int b=a+1;b<3;b++)if(m[b].t==t){ x+=m[b].x; m[b].t=0; } int k=kTarget[t]; if(k==-1)continue; int lo=k==PAN?0:kLo[k],hi=k==PAN?127:kHi[k]; if(k==22||k==32)hi=std::max<int>(lo,base[k+2]); if(k==24||k==34)lo=std::min<int>(hi,base[k-2]); int v=moved(k==PAN?panBase:base[k],lo,hi,x); if(k==PAN)panLive=v; else live[k]=(int16_t)v; }
    par=buildPar(live); fp=filterPar(live); }
  void block(float*L,float*R){ random.next(); noise96=random.v; float x[64]{}; modulate(); if(voice&&voice->active())voice->render(par,x); filter.run(fp,x); if(wait)start(true); float v=volumeOf(live[92]),p=(float)(panLive<64?panLive:panLive-1)*0.00793650839f,l1=v*(1.f-p),r1=v*p,dl=(l1-left)*0.015625f,dr=(r1-right)*0.015625f; for(int i=0;i<64;i++){ left+=dl; right+=dr; L[i]+=left*x[i]; R[i]+=right*x[i]; } left=l1; right=r1; }
};
}
