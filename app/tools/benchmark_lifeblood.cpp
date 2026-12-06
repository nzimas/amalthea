// LIFEBLOOD CPU: each insert alone, then many grown networks including their
// crossfades, against the 5805 us deadline of a 256-frame block. With "master": only the
// mastering stage (EQ and compressor, every band in use). With "tracker": the TRACKER's twelve
// tracks playing alone, then through grown twelve-input networks (Y), crossfades included.
#include "fx_audio.hpp"
#include "audio.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
using namespace amalthea;
static long long frame=0;
static void block(FxAudio&a,std::vector<long long>*time){
 float in[512],out[512];for(int i=0;i<256;i++){float v=.25f*std::sin(.031f*(frame+i))+.1f*std::sin(.0071f*(frame+i));in[i*2]=in[i*2+1]=v;}frame+=256;
 a.feed(in,256,1,44100);auto t=std::chrono::steady_clock::now();a.render(out,256);
 if(time)time->push_back(std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-t).count());
}
int main(int argc,char**argv){
 if(argc>1&&!strcmp(argv[1],"master")){
  LifebloodMaster m;applyCompProfile(m,CompGlue);applyEqProfile(m,EqPowerNoise);m.compOn=m.eqOn=1;for(auto&b:m.band)if(!b)b=1;
  LifebloodMasterDsp d;d.set(m);d.reset();std::vector<float>x(512);std::vector<long long> t;uint32_t seed=7;
  for(int i=0;i<4000;i++){for(auto&v:x)v=((randomNext(seed)>>8)*(1.f/8388608.f)-1)*.7f;auto a=std::chrono::steady_clock::now();d.process(x.data(),256);
   t.push_back(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now()-a).count());}
  std::sort(t.begin(),t.end());printf("mastering (10 bands + compressor, AUTO release, SC filter): median %lld us, p99 %lld us per 256 frames; deadline 5805 us\n",t[t.size()/2]/1000,t[t.size()*99/100]/1000);
  return 0;
 }
 if(argc>1&&!strcmp(argv[1],"tracker")){
  // Synthetic and in memory: never reads or writes a session.
  DeviceSettings device;uint32_t generation=1;
  // "tracker light": the light engines only (VAP, PERC, CHIP), so the network's own cost shows.
  const bool light=argc>2&&!strcmp(argv[2],"light");
  Project p=blankProject();for(int i=0;i<Instruments;i++){p.patches[i].engine=light?i%3:i%SynthEngines;p.patches[i].seed=uint32_t(i*977+3);}
  for(int t=0;t<Tracks;t++)for(int r=0;r<16;r+=1+t%3){auto&st=p.tracks[t].steps[r];st.note=40+(t*5+r*3)%36;st.instrument=t%Instruments;}
  auto measure=[&](Audio&a,int blocks,std::vector<long long>&t){float out[512];for(int b=0;b<blocks;b++){auto s0=std::chrono::steady_clock::now();a.render(out,256);
   t.push_back(std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-s0).count());for(float v:out)if(!std::isfinite(v)){puts("NOT FINITE");exit(1);}}};
  {Audio a;a.submit(p,true);std::vector<long long> t;measure(a,200,t);t.clear();measure(a,1700,t);std::sort(t.begin(),t.end());
   printf("tracker alone, 12 tracks: median %lld us mean %lld us p99 %lld us max %lld us; deadline 5805 us\n",t[t.size()/2],[&]{long long s=0;for(auto v:t)s+=v;return s/(long long)t.size();}(),t[t.size()*99/100],t.back());fflush(stdout);}
  Audio a;AudioStats st;FxAudio fx(st);fx.setSource(&a);a.submit(p,true);
  std::vector<long long> all,steady;long long worst=0;int worstCost=0;
  for(int i=0;i<40;i++){uint32_t seed=i*2654435761u+29;auto n=growLifeblood({uint8_t(1+i%(LifebloodCharacters-1)),7,PathAny,Tracks,0xffff},seed,device);n.generation=++generation;
   std::vector<long long> t;while(!fx.submit(n,120,60,false,device))measure(a,1,t);fx.activate(true);a.setLifeblood(&fx);
   measure(a,260,t);long long m=*std::max_element(t.begin(),t.end());
   if(argc>3){int at=int(std::max_element(t.begin(),t.end())-t.begin()),over=0;for(auto v:t)over+=v>5805;printf("  network %d: %zu blocks, worst %lld us at block %d, %d over the deadline\n",i,t.size(),m,at,over);}int c=0;for(auto&k:n.node)if(k.active)c+=lifebloodCost(k.effect.type);
   if(m>worst){worst=m;worstCost=c;}all.insert(all.end(),t.begin(),t.end());steady.insert(steady.end(),t.begin()+100,t.end());}
  std::sort(all.begin(),all.end());std::sort(steady.begin(),steady.end());long long sum=0;for(auto v:steady)sum+=v;
  printf("tracker + 40 twelve-input networks: steady median %lld us mean %lld us p99 %lld us; with crossfades p99 %lld us, max %lld us (cost %d); deadline 5805 us\n",steady[steady.size()/2],sum/(long long)steady.size(),steady[steady.size()*99/100],all[all.size()*99/100],worst,worstCost);
  return 0;
 }
 DeviceSettings device;uint32_t generation=1;
 // One engine for the whole run: on the Brick, destroying it restores the USB role.
 AudioStats stats;FxAudio audio(stats);stats.usbState=4;
 {
  // Cost depends on the parameters, so each insert is measured over random draws.
  for(auto type:selectableEffects()){if(type==FxType::None||type==FxType::Random)continue;
   std::vector<long long> medians;uint32_t seed=0x1234+int(type);
   for(int draw=0;draw<20;draw++){
    auto n=blankLifeblood();n.link={};n.node[0].active=true;n.node[0].effect={type,70};n.node[0].rank=1;n.link[LifebloodIn][2]=100;n.link[2][LifebloodOut]=100;
    reseedLifebloodNode(n,0,seed);n.generation=++generation;while(!audio.submit(n,120,100,false,device))block(audio,nullptr);audio.activate(true);
    for(int i=0;i<100;i++)block(audio,nullptr);   // past the crossfade
    std::vector<long long> t;for(int i=0;i<60;i++)block(audio,&t);std::sort(t.begin(),t.end());medians.push_back(t[t.size()/2]);
   }
   std::sort(medians.begin(),medians.end());long long sum=0;for(auto m:medians)sum+=m;
   printf("%-16s cost %2d  mean %5lld us  p90 %5lld us  max %5lld us\n",fxName(type),lifebloodCost(type),sum/(long long)medians.size(),medians[medians.size()*9/10],medians.back());fflush(stdout);
  }}
 {std::vector<long long> all,steady;long long worst=0;int worstCost=0;
  for(int i=0;i<60;i++){uint32_t seed=i*2654435761u+11;auto n=growLifeblood({uint8_t(1+i%5),7},seed,device);n.generation=++generation;
   while(!audio.submit(n,120,100,false,device))block(audio,&all);audio.activate(true);
   std::vector<long long> t;for(int b=0;b<260;b++)block(audio,&t);   // 1.5 s: crossfade then steady
   long long m=*std::max_element(t.begin(),t.end());int c=0;for(auto&k:n.node)if(k.active)c+=lifebloodCost(k.effect.type);
   if(m>worst){worst=m;worstCost=c;}all.insert(all.end(),t.begin(),t.end());steady.insert(steady.end(),t.begin()+100,t.end());}
  std::sort(all.begin(),all.end());std::sort(steady.begin(),steady.end());
  fflush(stdout);printf("60 networks: steady p99 %lld us; with crossfades p99 %lld us, max %lld us (cost %d); deadline 5805 us\n",steady[steady.size()*99/100],all[all.size()*99/100],worst,worstCost);fflush(stdout);
 }
 // The FX appliance: twelve slots of random QDELAY and MATRIX draws.
 {DeviceSettings only;for(auto t:selectableEffects())if(t!=FxType::QDelay&&t!=FxType::ChowMatrix&&t!=FxType::None)only.disabledInserts.set(int(t));
  std::vector<long long> t;for(int round=0;round<10;round++){FxRack r;r.seed=round*7919+1;for(int k=0;k<12;k++)randomizeFxSlot(r,k,false,only);
   while(!audio.submit(r,only))block(audio,nullptr);for(int b=0;b<120;b++)block(audio,b>20?&t:nullptr);}
  std::sort(t.begin(),t.end());printf("FX 12 random QDELAY/MATRIX slots: p99 %lld us, max %lld us; deadline 5805 us\n",t[t.size()*99/100],t.back());fflush(stdout);}
}
