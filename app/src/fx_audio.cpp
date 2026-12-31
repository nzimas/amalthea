#include "fx_audio.hpp"
#include "studio_recorder.hpp"
#include "effects.hpp"
#include "usb_role.hpp"
#include "audio_probe.hpp"
#include "audio_health.hpp"
#include "persistent_audio_log.hpp"
#include "bigorna_master.h"
#include "sinc_table.hpp"
#include <unistd.h>
#include <csignal>
#include <cerrno>
#include <algorithm>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <chrono>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#ifdef AMALTHEA_USB_HOST
#include <alsa/asoundlib.h>
#endif
namespace amalthea {
static_assert(LifebloodVertices<=21,"AudioStats::lifebloodLevels holds every vertex");
namespace {
constexpr int Ring=8192,Queue=4,PrimeFrames=1536,TargetFrames=1792;
[[maybe_unused]] constexpr long CaptureGuardFrames=96; // two full-speed packets
double nowSeconds(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
// The output limiter: 1.5 ms of look-ahead, so the gain glides down before a peak instead of
// jumping on it; 150 ms release. Engaged only on peaks above -0.2 dBFS.
struct OutputLimiter {
 static constexpr int Ahead=LaneDelay::Ahead;static constexpr float Threshold=.977f;
 // need: what each of the last Ahead+1 samples asks for, the one leaving the delay included.
 std::array<float,Ahead*2> delay{};std::array<float,Ahead+1> need{};int at=0,j=0;float gain=1;
 OutputLimiter(){need.fill(1);}
 void reset(){delay.fill(0);need.fill(1);at=j=0;gain=1;}
 void process(float&l,float&r){
  float peak=std::max(std::abs(l),std::abs(r));need[j]=peak>Threshold?Threshold/peak:1.f;j=(j+1)%(Ahead+1);
  float target=1;for(float v:need)target=std::min(target,v);
  // Down: within the look-ahead (the gain reaches what the peak needs as it leaves the delay). Up: slowly.
  if(target<gain)gain+=(target-gain)*(1.f/12);else gain+=(target-gain)*(1.f/6615);
  float dl=delay[at*2],dr=delay[at*2+1];delay[at*2]=l;delay[at*2+1]=r;at=(at+1)%Ahead;
  l=std::clamp(dl*gain,-Threshold,Threshold);r=std::clamp(dr*gain,-Threshold,Threshold);
 }
};
struct SlotDSP {
 InsertEffect effect;std::unique_ptr<PortedProcessor> port;InsertSettings last{};Effect lastEffect{};int lastBpm=-1;bool configured=false;
 void apply(Effect e,const InsertSettings&s,int bpm){if(!configured||e.type!=lastEffect.type||e.value!=lastEffect.value||bpm!=lastBpm||memcmp(&s,&last,sizeof s)){effect.configure(e,bpm);effect.setSettings(s);last=s;lastEffect=e;lastBpm=bpm;configured=true;}}
 explicit SlotDSP(FxType type):effect(type==FxType::Space){int k=portedIndex(type);if(k>=0){port=std::make_unique<PortedProcessor>(type);PortedPointers ptr{};ptr[k]=port.get();effect.attachPorted(ptr);}}
};
}
struct FxAudio::Impl {
 std::unique_ptr<AudioProbe> probe;
 AudioStats&stats;std::atomic<bool> enabled{false},alive{true},usbAllowed{false};std::thread usb;
 std::atomic<StudioRecorder*> recorder{nullptr};std::atomic<FxTrackSource*> source{nullptr};float netIn[512]{},rackOut[6][512]{};bool lastRunning=false;
 // Each input frame: up to LifebloodUsbTracks stereo lanes (a mono track is sent as l = r).
 std::array<std::array<float,LifebloodUsbTracks*2>,Ring> ring{};std::atomic<uint64_t> written{0},consumed{0};
 std::atomic<bool> resetRequested{false};OutputLimiter limiter;SincTable sinc;uint64_t validFrom=0;   // (taps before it, from before a reset, read silence)
 std::atomic<int> inputRate{44100},inputChannels{6};double read=0,drift=0;bool primed=false;float inputGain=0;std::array<float,LifebloodUsbTracks*2> lastInput{};
 struct Message {FxRack rack;DeviceSettings device;std::array<SlotDSP*,12> dsp{};
  // LIFEBLOOD messages carry a network instead of a rack.
  bool network=false;LifebloodNetwork net;LifebloodMaster master;int netTempo=120,netMix=100,fadeIn=0,fadeOut=0;bool netBypass=false;uint32_t netEpoch=0;std::array<SlotDSP*,LifebloodMaxNodes> netDsp{};};
 std::array<Message,Queue> messages{};std::atomic<uint64_t> head{0},tail{0},completed{0};
 std::array<std::unique_ptr<SlotDSP>,12> owners{};std::array<FxType,12> ownerTypes{};
 // A retired processor is freed once the audio has taken a later message and, for a
 // network's processors, once the crossfade away from them has finished (epoch).
 struct Retired {uint64_t after;std::unique_ptr<SlotDSP> ptr;uint32_t epoch=0;};std::vector<Retired> retired;
 // LIFEBLOOD, submit side (UI thread).
 std::array<std::unique_ptr<SlotDSP>,LifebloodMaxNodes> netOwners{};std::array<FxType,LifebloodMaxNodes> netOwnerTypes{};
 uint32_t netGeneration=0,netEpochCounter=0;
 // LIFEBLOOD, audio side.
 struct Graph {
  LifebloodNetwork net;std::array<SlotDSP*,LifebloodMaxNodes> dsp{};uint32_t epoch=0;
  std::array<std::array<float,LifebloodVertices>,LifebloodVertices> gain{};
  std::array<float,LifebloodMaxNodes> wet{};std::array<uint8_t,LifebloodMaxNodes> dip{};   // 1 dipping, 2 returning
  std::array<int,LifebloodVertices> order{};int count=0;
  void sort(){count=0;for(int v=0;v<LifebloodVertices;v++)if(!lifebloodInput(v)&&net.live(v))order[count++]=v;
   std::sort(order.begin(),order.begin()+count,[&](int a,int b){return net.rank(a)<net.rank(b);});}
 };
 Graph graph,fadingGraph;bool networkMode=false,crossfading=false;float crossfade=1,netWet=.5f;int netTempo=120,netMix=50;bool netBypass=false;
 std::atomic<uint32_t> settledEpoch{0};
 // FADE IN / FADE OUT: how far the effects are there (0 the dry input .. 1), moved over seconds. A network cleared while
 // FADE OUT is set plays on until it has left; the blank one is taken then (leaving, clearedNet).
 double presence=1;int fadeIn=0,fadeOut=0;bool leaving=false;Message clearedNet;
 // Re-entering the appliance: the first new network starts clean instead of
 // crossfading from processors that were frozen while the appliance was closed.
 std::atomic<bool> freshStart{false};bool skipFade=false;
 float netBuffers[2][LifebloodVertices][128]{};
 LifebloodMasterDsp mastering;   // LIFEBLOOD: EQ into compressor, after everything else
 LevelMatch netLevel;   // LIFEBLOOD: the network's output keeps the input's loudness
 float trackIn[LifebloodTracks][512]{};                 // this block's FM1 track lanes, stereo
 std::array<float,LifebloodUsbTracks> panNow=[]{std::array<float,LifebloodUsbTracks> a{};a.fill(.5f);return a;}();
 // LIFEBLOOD's mirrored output stage (BIGORNA build 122): the FM1's stems carry no DELAY, REVERB
 // or CHORUS, so its own effects, compressor and ceiling (bigorna_master, its fx.c) run after the
 // network from the state it broadcasts (MidiFxMirror). Each message is stamped with the input
 // position it arrived at and applied when the audio read reaches it, so a change lands with the
 // audio it belongs to, not the input buffer's ~40 ms early.
 struct MirrorEvent{uint64_t at=0;Fm1FxMessage msg;};
 std::array<MirrorEvent,64> mirrorQ{};std::atomic<uint64_t> mirrorW{0},mirrorR{0};MidiFxMirror fxMirror;   // (the capture thread writes)
 bool mirrorOn=false;int64_t mirrorAge=int64_t(1)<<40;   // frames since the last effects message
 std::array<float,18> sendNow{},sendTarget{};          // each track's chorus, delay, reverb send (0..1)
 std::array<int32_t,3> duckNow{{65536,65536,65536}},duckTarget{{65536,65536,65536}};
 std::array<uint64_t,512> readAt{};                     // the input position behind each output frame
 float sendGain[LifebloodTracks][3][512]{};             // this block's sends, each frame
 float netW[8][LifebloodTracks][3]{};                   // .. each 64-frame chunk's, for the network
 float sendNew[3*512]{},sendOld[3*512]{};               // the network's sends at OUT, each graph
 float trackMono[LifebloodTracks][512]{};               // each track's stem, mono, at unity
 // SPEAKERS: the caller's output lanes (null: not asked), how many, and each graph's wet lanes.
 int laneMany=6;bool asOne=false;   // (asOne: the tracks are parts of one group, FxTrackSource::parts)
 float (*laneSink)[512]=nullptr;bool laneFilled=false;float laneWet[2][LifebloodLanes][512]{};float wetAt[256]{},limitAt[256]{};LaneDelay laneLate;bool laneWaits=false;
 // Take the messages the read has reached (at a 32-frame chunk's start). Returns true when the
 // effects' parameters changed.
 bool mirrorDrain(uint64_t pos){
  bool fx=false;
  while(true){auto r=mirrorR.load(std::memory_order_relaxed),w=mirrorW.load(std::memory_order_acquire);if(r==w)break;
   auto&e=mirrorQ[r%mirrorQ.size()];if(e.at>pos)break;const auto&m=e.msg;
   if(m.kind==1){if(!mirrorOn){bgm_reset();mirrorOn=true;}const uint8_t*f=m.fx.data();bgm_set(f,f+7,f+15,f+22,m.bpm10);mirrorAge=0;fx=true;}
   else if(m.kind==2)for(int k=0;k<18;k++)sendTarget[k]=m.sends[k]/32768.f;
   else if(m.kind==3)duckTarget=m.duck;
   mirrorR.store(r+1,std::memory_order_release);
  }
  return fx;
 }   // each track's stereo position now (0 left .. 1 right)
 std::array<int64_t,LifebloodTracks> silentFor=[]{std::array<int64_t,LifebloodTracks> a{};a.fill(int64_t(1)<<40);return a;}();
 // Render one graph over n <= 64 frames from in (interleaved stereo) into out.
 // in: the stereo IN for this chunk; tracks: each FM1 track's stereo lane, offset `at`.
 // send (mirrored output stage, else null): the chorus, delay, reverb sends at OUT, send[k*512+at+f].
 // Each vertex sends as the blend of what feeds it (by its vessels' gains); a track as the FM1 sets it.
 // lanes (OUTBOX 8 in GRANOLA, else null): OUT split by the vessels' lanes, lanes[k][(at+f)*2+c]; they sum to OUT.
 void renderGraph(Graph&g,const float*in,const float (*tracks)[512],int at,float*out,int n,int bpm,bool ramp,float*send=nullptr,float (*lanes)[512]=nullptr){
  auto&buf=netBuffers[&g==&graph?0:1];std::copy(in,in+n*2,buf[LifebloodIn]);
  for(int t=0;t<LifebloodTracks;t++)std::copy(tracks[t]+at*2,tracks[t]+at*2+n*2,buf[LifebloodTrackBase+t]);
  constexpr float EdgeStep=1.f/5292,DipDown=1.f/1102,DipUp=1.f/5292;   // 120 ms vessels, 25 ms dip, 120 ms return
  float vw[LifebloodVertices][3]{};float trackPart[3][64]{},nodePart[3][64]{};
  if(send)for(int t=0;t<LifebloodTracks;t++)for(int k=0;k<3;k++)vw[LifebloodTrackBase+t][k]=netW[at/64][t][k];
  for(int i=0;i<g.count;i++){
   int v=g.order[i];float*dst=buf[v];std::fill(dst,dst+n*2,0.f);
   const bool split=lanes&&v==LifebloodOut;if(split)for(int k=0;k<laneMany;k++)std::fill(lanes[k]+at*2,lanes[k]+(at+n)*2,0.f);
   float sum0=0,sum1=0,one0=0,one1=0,gsum=0,gw[3]{};
   // OUT: separate FM1 tracks passing straight through are independent parts of the
   // mix: they keep their level and stay out of the normalisation below.
   for(int u=0;u<LifebloodVertices;u++){
    float target=g.net.link[u][v]*.01f,&cur=g.gain[u][v];if(!ramp)cur=target;
    float start=cur,end=cur;if(cur<target)end=std::min(target,cur+EdgeStep*n);else if(cur>target)end=std::max(target,cur-EdgeStep*n);cur=end;
    if(start<=0&&end<=0)continue;if(asOne&&u>=LifebloodTrackBase){one0=std::max(one0,start);one1=std::max(one1,end);}else if(!(v==LifebloodOut&&u>=LifebloodTrackBase)){sum0+=start;sum1+=end;}const float*src=buf[u];
    for(int f=0;f<n;f++){float gn=start+(end-start)*(f+1)/n;dst[f*2]+=src[f*2]*gn;dst[f*2+1]+=src[f*2+1]*gn;}
    if(split){float*lane=lanes[g.net.laneOf(u)]+at*2;for(int f=0;f<n;f++){float gn=start+(end-start)*(f+1)/n;lane[f*2]+=src[f*2]*gn;lane[f*2+1]+=src[f*2+1]*gn;}}
    if(send){
     gsum+=end;for(int k=0;k<3;k++)gw[k]+=end*vw[u][k];
     if(v==LifebloodOut){bool track=u>=LifebloodTrackBase;const float*mono=track?trackMono[u-LifebloodTrackBase]+at:nullptr;
      for(int k=0;k<3;k++){float w=vw[u][k];if(w<=0)continue;auto&part=track?trackPart[k]:nodePart[k];
       for(int f=0;f<n;f++){float gn=start+(end-start)*(f+1)/n,x=track?mono[f]:(src[f*2]+src[f*2+1])*.70710678f;part[f]+=gn*w*x;}}}
    }
   }
   sum0+=one0;sum1+=one1;
   if(send&&v!=LifebloodOut&&gsum>0)for(int k=0;k<3;k++)vw[v][k]=gw[k]/gsum;
   // Several vessels into a node are averaged, never summed louder than one. Into OUT
   // they are summed louder (by the square root), so every vessel stays clearly heard;
   // the output limiter catches the rest.
   float n0=v==LifebloodOut?1/std::sqrt(std::max(1.f,sum0)):1/std::max(1.f,sum0),n1=v==LifebloodOut?1/std::sqrt(std::max(1.f,sum1)):1/std::max(1.f,sum1);
   for(int f=0;f<n;f++){float k=n0+(n1-n0)*(f+1)/n;dst[f*2]*=k;dst[f*2+1]*=k;}
   if(split)for(int l=0;l<laneMany;l++){float*lane=lanes[l]+at*2;for(int f=0;f<n;f++){float k=n0+(n1-n0)*(f+1)/n;lane[f*2]*=k;lane[f*2+1]*=k;}}
   if(v==LifebloodOut){if(send)for(int k=0;k<3;k++)for(int f=0;f<n;f++)send[k*512+at+f]=trackPart[k][f]+nodePart[k][f]*(n0+(n1-n0)*(f+1)/n);continue;}
   int k=v-2;auto*dsp=g.dsp[k];if(!dsp){std::fill(dst,dst+n*2,0.f);continue;}
   auto&node=g.net.node[k];
   bool differs=node.effect.type!=dsp->lastEffect.type||node.effect.value!=dsp->lastEffect.value||memcmp(&node.settings,&dsp->last,sizeof node.settings);
   if(differs&&!g.dip[k])g.dip[k]=1;
   if(!differs&&bpm!=dsp->lastBpm)dsp->apply(node.effect,node.settings,bpm);
   float w0=g.wet[k];
   if(g.dip[k]==1){g.wet[k]=std::max(0.f,w0-DipDown*n);if(g.wet[k]<=0){dsp->apply(node.effect,node.settings,bpm);g.dip[k]=2;}}
   else if(g.dip[k]==2){g.wet[k]=std::min(1.f,w0+DipUp*n);if(g.wet[k]>=1)g.dip[k]=0;}
   float w1=g.wet[k];float input[128];bool blend=w0<1||w1<1;if(blend)std::copy(dst,dst+n*2,input);
   dsp->effect.processBlock(dst,n);
   if(blend)for(int f=0;f<n;f++){float w=w0+(w1-w0)*(f+1)/n;for(int c=0;c<2;c++){float&x=dst[f*2+c];x=input[f*2+c]+w*(x-input[f*2+c]);}}
  }
  std::copy(buf[LifebloodOut],buf[LifebloodOut]+n*2,out);
 }
 void adoptNetwork(const Message&m){
  netTempo=m.netTempo;netMix=m.netMix;netBypass=m.netBypass;mastering.set(m.master);fadeIn=m.fadeIn;fadeOut=m.fadeOut;
  const bool was=graph.epoch&&!skipFade&&graph.net.count()>0,is=m.net.count()>0;
  if(was&&!is&&m.netEpoch!=graph.epoch&&fadeOut>0&&presence>0){clearedNet=m;leaving=true;return;}
  leaving=false;
  // From nothing but the input: the network is as good as dry now, so its effects start from none.
  if(!was&&is){if(fadeIn>0)presence=netWet=0;else if(!netBypass)presence=1;}
  if(m.netEpoch!=graph.epoch){
   // A new network: the current one fades out on its own processors.
   fadingGraph=graph;crossfading=fadingGraph.epoch!=0&&!skipFade;skipFade=false;if(!crossfading)fadingGraph=Graph{};crossfade=crossfading?0:1;
   graph=Graph{};graph.epoch=m.netEpoch;graph.wet.fill(1);graph.net=m.net;graph.dsp=m.netDsp;graph.sort();
   for(int a=0;a<LifebloodVertices;a++)for(int b=0;b<LifebloodVertices;b++)graph.gain[a][b]=graph.net.link[a][b]*.01f;
   if(!crossfading)settledEpoch.store(graph.epoch,std::memory_order_release);
   return;
  }
  graph.net=m.net;
  for(int k=0;k<LifebloodMaxNodes;k++){if(graph.dsp[k]!=m.netDsp[k]){graph.wet[k]=1;graph.dip[k]=0;}}
  graph.dsp=m.netDsp;graph.sort();
 }
 void renderNetwork(float (*lanes)[512],int count,float*out,int frames,int bpm){
  // A local source (GRANOLA's six tracks, the TRACKER's twelve) sends stereo tracks, placed already:
  // no FM1 pans, no mirrored stage.
  auto*const from=source.load(std::memory_order_acquire);const bool local=from!=nullptr;asOne=local&&from->parts();
  bool stereo=!local&&stats.usbState.load()==4;
  float in[512],peakIn=0;bool tracksIn=local||(!stereo&&count>1);
  // Separate FM1 tracks: each at unity and placed where the FM1 pans it, with the FM1's own
  // mixer law (cos / sin, 0.707 at the centre), so the dry sum is the FM1's own mix bus.
  // The FM1's stems are taken before its pan; it reports each track's pan as CC 10
  // (MidiTrackPan), and a track whose pan has not been heard stays centred; pans glide over 50 ms. They feed the track inputs;
  // their sum is the stereo IN.
  std::fill(&trackIn[0][0],&trackIn[0][0]+LifebloodTracks*512,0.f);
  std::array<float,LifebloodTracks> pl0{},pr0{},pl1{},pr1{};
  if(tracksIn&&!local)for(int c=0;c<count&&c<LifebloodUsbTracks;c++){
   int v=stats.usbPan[c].load(std::memory_order_relaxed);float target=v<0?.5f:midiPanPosition(v);
   float from=panNow[c];panNow[c]=target>from?std::min(target,from+frames/2205.f):std::max(target,from-frames/2205.f);
   pl0[c]=std::cos(from*1.5707963f);pr0[c]=std::sin(from*1.5707963f);pl1[c]=std::cos(panNow[c]*1.5707963f);pr1[c]=std::sin(panNow[c]*1.5707963f);
  }
  for(int i=0;i<frames;i++){
   float l=0,r=0,k=float(i+1)/frames;
   if(!tracksIn){l=lanes[0][i*2];r=lanes[0][i*2+1];}
   else if(local)for(int c=0;c<count&&c<LifebloodTracks;c++){float tl=lanes[c][i*2],tr=lanes[c][i*2+1];trackIn[c][i*2]=tl;trackIn[c][i*2+1]=tr;l+=tl;r+=tr;}
   else for(int c=0;c<count&&c<LifebloodUsbTracks;c++){
    float x=lanes[c][i*2],tl=x*(pl0[c]+(pl1[c]-pl0[c])*k),tr=x*(pr0[c]+(pr1[c]-pr0[c])*k);
    trackIn[c][i*2]=tl;trackIn[c][i*2+1]=tr;l+=tl;r+=tr;
   }
   in[i*2]=l;in[i*2+1]=r;peakIn=std::max(peakIn,std::max(std::abs(l),std::abs(r)));
  }
  // The mirrored output stage: messages reached by the read, each 32-frame chunk; the sends glide
  // over a chunk (as the FM1's over its block), the returns' ducking over a few.
  std::array<std::array<int32_t,3>,16> duckChunk{};int chunks=(frames+BigornaMasterBlock-1)/BigornaMasterBlock;
  if(!tracksIn||local)mirrorOn=false;
  for(int c=0;c<chunks;c++){
   int i0=c*BigornaMasterBlock,i1=std::min(frames,i0+BigornaMasterBlock);mirrorDrain(readAt[i0]);
   for(int t=0;t<LifebloodFm1Tracks;t++)for(int k=0;k<3;k++){float a=sendNow[t*3+k],b=sendTarget[t*3+k];
    for(int i=i0;i<i1;i++)sendGain[t][k][i]=a+(b-a)*float(i-i0+1)/float(i1-i0);sendNow[t*3+k]=b;}
   for(int k=0;k<3;k++){duckNow[k]+=(duckTarget[k]-duckNow[k])/3;if(std::abs(duckTarget[k]-duckNow[k])<4)duckNow[k]=duckTarget[k];}
   duckChunk[c]=duckNow;
  }
  mirrorAge+=frames;if(mirrorAge>int64_t(44100)*3)mirrorOn=false;   // (BIGORNA refreshes every second)
  bool mirror=mirrorOn&&tracksIn;
  stats.lifebloodMirror.store(mirror,std::memory_order_relaxed);
  if(mirror){
   for(int c=0;c<count&&c<LifebloodTracks;c++)for(int i=0;i<frames;i++)trackMono[c][i]=lanes[c][i*2];
   for(int c=count;c<LifebloodTracks;c++)std::fill(trackMono[c],trackMono[c]+frames,0.f);
   for(int j=0;j*64<frames;j++){int mid=std::min(frames-1,j*64+32);for(int t=0;t<LifebloodFm1Tracks;t++)for(int k=0;k<3;k++)netW[j][t][k]=sendGain[t][k][mid];}
  }
  // Which tracks are sounding: any sample above -70 dBFS within the last 30 seconds.
  uint16_t heard=0;
  for(int c=0;c<LifebloodTracks;c++){
   float p=0;if(tracksIn&&c<count)for(int i=0;i<frames;i++)p=std::max(p,std::max(std::abs(lanes[c][i*2]),local?std::abs(lanes[c][i*2+1]):0.f));
   if(p>.0003f)silentFor[c]=0;else silentFor[c]=std::min<int64_t>(silentFor[c]+frames,int64_t(1)<<40);
   if(tracksIn&&c<count&&silentFor[c]<44100LL*30)heard|=uint16_t(1u<<c);
  }
  stats.lifebloodHeard.store(heard,std::memory_order_relaxed);
  int clouds=0,spaces=0;for(auto*g:{&graph,&fadingGraph}){if(g==&fadingGraph&&!crossfading)continue;for(auto&k:g->net.node)if(k.active){clouds+=k.effect.type==FxType::Clouds;spaces+=k.effect.type==FxType::Space;}}
  for(auto*g:{&graph,&fadingGraph})for(auto*d:g->dsp)if(d){d->effect.setGrainLimit(std::clamp(128/std::max(1,clouds),4,32));d->effect.setSpaceLineLimit(std::clamp(36/std::max(1,spaces),2,12));}
  constexpr float FadeStep=1.f/22050,WetStep=1.f/2205;   // 0.5 s network crossfade, 50 ms wet
  std::copy(in,in+frames*2,netIn);   // (the STUDIO IN stem)
  std::array<float,LifebloodVertices> peaks{};float wetNew[512],wetOld[512];
  // During a crossfade the outgoing network renders on a worker at the same time.
  bool parallel=crossfading;
  const bool split=laneSink&&local;
  if(parallel){jobNetwork=true;jobNetIn=in;jobNetOut=wetOld;jobSend=mirror?sendOld:nullptr;jobLanes=split?laneWet[1]:nullptr;jobFrames=frames;jobBpm=bpm;
   {std::lock_guard<std::mutex>lock(jobMutex);remaining=2;generation++;}jobReady.notify_all();}
  for(int at=0;at<frames;at+=64){int n=std::min(64,frames-at);
   renderGraph(graph,in+at*2,trackIn,at,wetNew+at*2,n,bpm,true,mirror?sendNew:nullptr,split?laneWet[0]:nullptr);
   for(int v=0;v<LifebloodVertices;v++){if(v==LifebloodIn)continue;float p=0;for(int f=0;f<n*2;f++)p=std::max(p,std::abs(netBuffers[0][v][f]));peaks[v]=std::max(peaks[v],p);}
  }
  if(parallel){std::unique_lock<std::mutex>lock(jobMutex);jobDone.wait(lock,[&]{return remaining==0;});jobNetwork=false;jobLanes=nullptr;}
  if(split)laneFilled=true;
  // The new network crossfades in over the old; the whole network then keeps the input's
  // loudness (on top of each node's own match), and MIX / bypass blend it with the dry input.
  float wet[512],wetSend[3][512];
  for(int i=0;i<frames;i++){
   float gNew=1,gOld=0;if(parallel){crossfade=std::min(1.f,crossfade+FadeStep);gNew=std::sin(crossfade*1.5707963f);gOld=std::cos(crossfade*1.5707963f);}
   if(split)for(int k=0;k<laneMany;k++)for(int c=0;c<2;c++){float&x=laneWet[0][k][i*2+c];x=x*gNew+(parallel?laneWet[1][k][i*2+c]*gOld:0);}
   for(int c=0;c<2;c++)wet[i*2+c]=wetNew[i*2+c]*gNew+(parallel?wetOld[i*2+c]*gOld:0);
   if(mirror)for(int k=0;k<3;k++)wetSend[k][i]=sendNew[k*512+i]*gNew+(parallel?sendOld[k*512+i]*gOld:0);
  }
  float level0=netLevel.gain;netLevel.apply(in,wet,frames);float level1=netLevel.gain;
  float sendBus[3][512];
  for(int i=0;i<frames;i++){
   const double there=netBypass||leaving?0:1;const int over=there>presence?fadeIn:fadeOut;
   if(!over)presence=there;else if(presence!=there)presence=there>presence?std::min(there,presence+1/(44100.*over)):std::max(there,presence-1/(44100.*over));
   float target=netMix*.01f*float(presence*presence);netWet=target>netWet?std::min(target,netWet+WetStep):std::max(target,netWet-WetStep);
   for(int c=0;c<2;c++){float dry=in[i*2+c];out[i*2+c]=dry+netWet*(wet[i*2+c]-dry);}
   // The lanes blend as OUT does: each track's own lane dry, the network's lanes wet (with the
   // network's loudness match), so the six always sum to the mix above.
   if(split){wetAt[i]=netWet;float level=level0+(level1-level0)*float(i+1)/frames;
    for(int k=0;k<laneMany;k++)for(int c=0;c<2;c++){float dry=trackIn[k][i*2+c];laneSink[k][i*2+c]=dry+netWet*(laneWet[0][k][i*2+c]*level-dry);}}
   // The sends blend as the audio does: bypassed, exactly the FM1's (each stem by its sends).
   if(mirror)for(int k=0;k<3;k++){float dry=0;for(int t=0;t<count&&t<LifebloodFm1Tracks;t++)dry+=sendGain[t][k][i]*trackMono[t][i];
    float w=wetSend[k][i]*(level0+(level1-level0)*float(i+1)/frames);sendBus[k][i]=dry+netWet*(w-dry);}
  }
  // The output stage: BIGORNA's returns, compressor and ceiling on the mix, in its fixed point.
  if(mirror)for(int c=0;c<chunks;c++){
   int i0=c*BigornaMasterBlock;int32_t l[BigornaMasterBlock]{},r[BigornaMasterBlock]{},sc[3][BigornaMasterBlock]{};
   auto q15=[](float x){return int32_t(std::lrint(std::clamp(x,-16.f,16.f)*32768.f));};
   for(int i=0;i<BigornaMasterBlock&&i0+i<frames;i++){l[i]=q15(out[(i0+i)*2]);r[i]=q15(out[(i0+i)*2+1]);for(int k=0;k<3;k++)sc[k][i]=q15(sendBus[k][i0+i]);}
   bgm_block(l,r,sc[0],sc[1],sc[2],duckChunk[c].data());
   for(int i=0;i<BigornaMasterBlock&&i0+i<frames;i++){out[(i0+i)*2]=l[i]/32768.f;out[(i0+i)*2+1]=r[i]/32768.f;}
  }
  // Mastering: EQ into the compressor, on the whole output (bypass compares the network, not the master).
  mastering.process(out,frames);stats.lifebloodReduction.store(mastering.reduction(),std::memory_order_relaxed);
  stats.lifebloodPresence.store(float(presence),std::memory_order_relaxed);
  if(leaving&&presence<=0&&netWet<=0){leaving=false;skipFade=true;adoptNetwork(clearedNet);presence=netBypass?0.f:1.f;}
  if(crossfading&&crossfade>=1){crossfading=false;fadingGraph=Graph{};settledEpoch.store(graph.epoch,std::memory_order_release);}
  peaks[LifebloodIn]=peakIn;float po=0;for(int i=0;i<frames*2;i++)po=std::max(po,std::abs(out[i]));peaks[LifebloodOut]=po;
  for(int v=0;v<LifebloodVertices;v++)stats.lifebloodLevels[v]=std::max(peaks[v],stats.lifebloodLevels[v].load()*.94f);
 }
 uint64_t submittedReset=0;
 FxRack rack{};DeviceSettings device{};std::array<SlotDSP*,12> dsp{};
 std::array<AmaltheaWalk,12> walks{};std::array<int,12> current{},lengths{},directions{};std::array<double,12> phase{};std::array<float,6> wetMix{{1,1,1,1,1,1}};std::array<float,12> stepGate{{1,1,1,1,1,1,1,1,1,1,1,1}};
 std::atomic<uint64_t> clockTicks{0},clockEpoch{0};uint64_t lastTicks=0,lastEpoch=0;MidiClock clock{};MidiTrackPan trackPan{};int panFirmware=-1;
 std::array<std::thread,2> workers;std::mutex jobMutex;std::condition_variable jobReady,jobDone;
 uint64_t generation=0;int remaining=0;bool workersExit=false;
 bool jobNetwork=false;const float*jobNetIn=nullptr;float*jobNetOut=nullptr;float*jobSend=nullptr;float (*jobLanes)[512]=nullptr;   // LIFEBLOOD crossfade job
 float (*jobAudio)[512]=nullptr;int jobFrames=0;double jobPulses=0;bool jobRunning=false,jobExternal=false;int jobBpm=120;
 void channel(int c){
  // Each channel is rendered by exactly one thread, so wetMix[c] needs no synchronisation.
  constexpr float BypassStep=1.f/441; // 10 ms crossfade between processed and dry
  constexpr float GateStep=1.f/132;   // 3 ms step-gate fade: audible rhythm, no clicks
  for(int at=0;at<jobFrames;at+=32){int n=std::min(32,jobFrames-at);auto*data=jobAudio[c]+at*2;
   float target=rack.bypass[c]?0.f:1.f;bool process=wetMix[c]>0||target>0;
   bool fading=process&&(wetMix[c]<1||target<1);
   float dry[64];if(fading)std::copy(data,data+n*2,dry);
   for(int slot=0;slot<2;slot++){
    int k=c*2+slot;auto&s=rack.slots[k];
    // Internal clock: each slot runs at its own tempo (0 follows the session).
    int bpm=jobExternal?jobBpm:fxSlotTempo(rack,k);
    double pulses=jobExternal?jobPulses:double(jobFrames)*bpm*24/(60*44100);
    // Sequencers keep their position while bypassed so re-enabling stays in phase.
    if(jobRunning){if(current[k]<0)current[k]=amalthea_walk_next(&walks[k],s.direction,s.length);phase[k]+=pulses*clockRate(s.clock)/6*n/jobFrames;while(phase[k]>=1){phase[k]-=1;current[k]=amalthea_walk_next(&walks[k],s.direction,s.length);}}
    stats.fxStep[k]=jobRunning?current[k]:-1;
    if(!process||!dsp[k]||s.effect.type==FxType::None||!device.insertEnabled(s.effect.type)){stepGate[k]=1;continue;}
    // A running sequence applies the effect only on triggered steps; empty steps
    // pass dry. Stopped or unsequenced slots process continuously at defaults.
    int step=jobRunning?current[k]:-1;
    float gate=jobRunning&&s.sequenced?(step>=0&&step<s.length&&s.steps[step].enabled?1.f:0.f):1.f;
    bool gated=gate<1||stepGate[k]<1;float input[64];if(gated)std::copy(data,data+n*2,input);
    Effect e;InsertSettings settings;resolveFxStep(s,step,e,settings);dsp[k]->apply(e,settings,bpm);
    dsp[k]->effect.processBlock(data,n);
    if(gated)for(int i=0;i<n;i++){
     stepGate[k]=gate>stepGate[k]?std::min(gate,stepGate[k]+GateStep):std::max(gate,stepGate[k]-GateStep);
     for(int ch=0;ch<2;ch++){float&v=data[i*2+ch];v=input[i*2+ch]+stepGate[k]*(v-input[i*2+ch]);}
    }
   }
   if(fading)for(int i=0;i<n;i++){
    wetMix[c]=target>wetMix[c]?std::min(target,wetMix[c]+BypassStep):std::max(target,wetMix[c]-BypassStep);
    for(int ch=0;ch<2;ch++){float&v=data[i*2+ch];v=dry[i*2+ch]+wetMix[c]*(v-dry[i*2+ch]);}
   }
  }
 }
 void startWorkers(){for(int group=0;group<2;group++)workers[group]=std::thread([this,group]{
#ifdef __linux__
  sched_param priority{};priority.sched_priority=11;pthread_setschedparam(pthread_self(),SCHED_FIFO,&priority);
#endif
#if defined(__aarch64__)
  uint64_t fpcr;asm volatile("mrs %0, fpcr":"=r"(fpcr));fpcr|=uint64_t(1)<<24;asm volatile("msr fpcr, %0"::"r"(fpcr));
#endif
  std::unique_lock<std::mutex>lock(jobMutex);uint64_t seen=0;
  while(true){jobReady.wait(lock,[&]{return generation!=seen||workersExit;});if(workersExit)return;seen=generation;
   lock.unlock();
   if(jobNetwork){if(group==0)for(int at=0;at<jobFrames;at+=64){int n=std::min(64,jobFrames-at);renderGraph(fadingGraph,jobNetIn+at*2,trackIn,at,jobNetOut+at*2,n,jobBpm,true,jobSend,jobLanes);}}
   else {channel(group*2+2);channel(group*2+3);}
   lock.lock();if(--remaining==0)jobDone.notify_one();}
 });}
 explicit Impl(AudioStats&s):stats(s){
#ifdef AMALTHEA_USB_HOST
  if(std::filesystem::exists("/tmp/amalthea-audio-probe.enabled")){probe=std::make_unique<AudioProbe>("/mnt/UDISK/tracker-linux/logs/audio");std::remove("/tmp/amalthea-audio-probe.enabled");fprintf(stderr,"Five-second raw USB / codec-input audio diagnostic armed\n");}
#endif
  current.fill(-1);for(int i=0;i<12;i++)amalthea_walk_start(&walks[i],0x19852+i);startWorkers();usb=std::thread([this]{host();});}
 ~Impl(){alive=false;if(usb.joinable())usb.join();{std::lock_guard<std::mutex>lock(jobMutex);workersExit=true;}jobReady.notify_all();for(auto&worker:workers)if(worker.joinable())worker.join();}
 void push(const float*in,int frames,int channels,int rate){
  inputRate=rate;inputChannels=channels;auto w=written.load(std::memory_order_relaxed),r=consumed.load(std::memory_order_acquire);
  for(int i=0;i<frames;i++){
   if(w-r>=Ring-SincTaps*2){stats.usbOverruns++;break;}   // (the reader's taps reach back behind `consumed`)
   auto&frame=ring[w%Ring];for(int c=0;c<LifebloodUsbTracks*2;c++)frame[c]=c<channels*2?in[i*channels*2+c]:0;w++;
  }
  written.store(w,std::memory_order_release);
 }
 void byte(uint8_t b,double when){clock.byte(b,when);if(clock.reset){clockEpoch++;clock.reset=false;}clockTicks=clock.ticks;stats.usbBpm=float(clock.tempo);stats.usbClock=clock.locked&&clock.tempo>0;stats.usbRunning=clock.running;
  if(trackPan.byte(b))for(int t=0;t<LifebloodUsbTracks;t++)stats.usbPan[t].store(trackPan.pan[t],std::memory_order_relaxed);
  if(fxMirror.byte(b)){auto w=mirrorW.load(std::memory_order_relaxed);if(w-mirrorR.load(std::memory_order_acquire)<mirrorQ.size()){mirrorQ[w%mirrorQ.size()]={written.load(std::memory_order_relaxed),fxMirror.msg};mirrorW.store(w+1,std::memory_order_release);}}}
 void host(){
#ifdef AMALTHEA_USB_HOST
  PersistentAudioLog durable("/mnt/UDISK/tracker-linux/logs/audio");
  std::string lastDiagnostic;
  auto diagnostic=[&](const std::string&value){
   if(value==lastDiagnostic)return;
   lastDiagnostic=value;
   AudioHealthRecord event;event.seconds=nowSeconds();event.event="usb_status";durable.push(event,value.c_str());
   std::ofstream file("/tmp/amalthea-usb-status.next");file<<value<<"\n";file.close();
   std::rename("/tmp/amalthea-usb-status.next","/tmp/amalthea-usb-status");
   fprintf(stderr,"FX USB: %s\n",value.c_str());
  };
  sched_param capturePriority{};capturePriority.sched_priority=13;
  int captureRt=pthread_setschedparam(pthread_self(),SCHED_FIFO,&capturePriority);
  fprintf(stderr,"USB capture realtime scheduling: %s\n",captureRt?"unavailable":"enabled");
  auto record=[&](const char*event,int status=0,const char*detail=""){AudioHealthRecord r;
   r.seconds=nowSeconds();r.event=event;r.status=status;r.frames=stats.usbFrames.load();
   r.captureXruns=stats.usbCaptureXruns.load();r.starvation=stats.usbUnderruns.load();r.overflow=stats.usbOverruns.load();
   r.outputXruns=stats.overruns.load();r.maxGapUs=stats.usbCaptureMaxGapUs.load();r.maxRenderUs=stats.fxRenderMaxUs.load();
   r.fill=stats.usbFill.load();r.clock=stats.usbClock.load();r.running=stats.usbRunning.load();durable.push(r,detail);
  };
  double lastCapture=0,nextHealth=0,nextLease=0;bool packetLease=false;
  auto health=[&]{double now=nowSeconds();if(now<nextHealth)return;nextHealth=now+1;record("health");
   std::ofstream f("/tmp/amalthea-audio-health.next");
   f<<"Capture frames: "<<stats.usbFrames.load()<<"\nCapture xruns: "<<stats.usbCaptureXruns.load()
    <<"\nInput starvation: "<<stats.usbUnderruns.load()<<"\nRing overflow: "<<stats.usbOverruns.load()
    <<"\nInput fill frames: "<<stats.usbFill.load()<<"\nMaximum capture gap us: "<<stats.usbCaptureMaxGapUs.load()
    <<"\nOutput xruns: "<<stats.overruns.load()<<"\nMaximum FX render us: "<<stats.fxRenderMaxUs.load()
    <<"\nCapture buffer request us: 64000\nPlayback buffer request us: 80000\nInput prime frames: "<<PrimeFrames<<"\nPersistent logger dropped events: "<<durable.dropped()<<"\n";
   f.close();std::rename("/tmp/amalthea-audio-health.next","/tmp/amalthea-audio-health");
  };
  BrickUsbRole port;
  record("appliance_start");
  diagnostic("Host scanner ready; waiting for FX appliance");
  snd_pcm_t*pcm=nullptr;snd_rawmidi_t*midi=nullptr;int card=-1,deviceNumber=0,channels=0,rate=44100;UsbMapping mapping;auto next=std::chrono::steady_clock::now();
  snd_ctl_card_info_t*info;snd_ctl_card_info_alloca(&info);snd_pcm_hw_params_t*hw;snd_pcm_hw_params_alloca(&hw);
  std::array<int16_t,256*16> samples{};std::array<float,256*LifebloodUsbTracks*2> lanes{};
  auto close=[&]{if(pcm){record("capture_close");snd_pcm_close(pcm);}if(midi)snd_rawmidi_close(midi);pcm=nullptr;midi=nullptr;stats.usbState=0;stats.usbChannels=0;stats.usbClock=false;stats.usbRunning=false;};
  uint64_t previousStarvation=0,previousOverflow=0,previousOutput=0;double nextCounter=0;
  while(alive){
   health();double check=nowSeconds();
   if(check>=nextCounter){nextCounter=check+.1;auto a=stats.usbUnderruns.load(),b=stats.usbOverruns.load(),c=stats.overruns.load();
    if(a!=previousStarvation||b!=previousOverflow||c!=previousOutput){record("counter_change");previousStarvation=a;previousOverflow=b;previousOutput=c;}}
   if(!enabled||source.load()){if(pcm){nextHealth=0;health();close();}lastCapture=0;port.poll(false,nowSeconds());stats.usbPort=port.state;diagnostic("FX appliance inactive; capture closed");std::this_thread::sleep_for(std::chrono::milliseconds(40));continue;}
   double leaseTime=nowSeconds();
   if(leaseTime>=nextLease){nextLease=leaseTime+.25;int pid=0;std::ifstream lease("/tmp/amalthea-packet-transition.pid");lease>>pid;
    packetLease=pid>0&&(kill(pid,0)==0||errno==EPERM);
   }
   if(packetLease){if(pcm){nextHealth=0;health();close();}stats.usbState=0;diagnostic("Packet diagnostic owns USB; FX capture paused");std::this_thread::sleep_for(std::chrono::milliseconds(40));continue;}
   port.poll(usbAllowed.load(),leaseTime);stats.usbPort=port.state;
   auto time=std::chrono::steady_clock::now();
   if(!pcm&&time>=next){
    next=time+std::chrono::milliseconds(500);card=-1;bool candidate=false;std::string failure;
    while(snd_card_next(&card)>=0&&card>=0){
     char ctlName[32];snprintf(ctlName,sizeof ctlName,"hw:%d",card);snd_ctl_t*ctl=nullptr;if(snd_ctl_open(&ctl,ctlName,SND_CTL_NONBLOCK)<0)continue;
     if(snd_ctl_card_info(ctl,info)<0){snd_ctl_close(ctl);continue;}
     std::string description=std::string(snd_ctl_card_info_get_name(info))+" "+snd_ctl_card_info_get_longname(info);int firmware=fm1Firmware(description);
     if(!firmware){std::ifstream face("/sys/class/sound/card"+std::to_string(card)+"/device/interface");std::string words;std::getline(face,words);firmware=fm1Firmware(words);}   // (another Brick: "Amalthea Audio" is its interface's name)
     std::ifstream idFile("/proc/asound/card"+std::to_string(card)+"/usbid");std::string usbid;idFile>>usbid;
     if(!firmware&&usbid.rfind("1209:",0)!=0){snd_ctl_close(ctl);continue;}
     candidate=true;failure="FM1 ALSA card detected but no capture PCM: "+description+" ["+usbid+"]";deviceNumber=-1;
     while(snd_ctl_pcm_next_device(ctl,&deviceNumber)>=0&&deviceNumber>=0){
      char name[32];snprintf(name,sizeof name,"hw:%d,%d",card,deviceNumber);
      int opened=snd_pcm_open(&pcm,name,SND_PCM_STREAM_CAPTURE,SND_PCM_NONBLOCK);if(opened<0){failure=std::string(name)+" capture open: "+snd_strerror(opened);pcm=nullptr;stats.usbState=3;continue;}
      unsigned max=0;
      if(snd_pcm_hw_params_any(pcm,hw)<0||snd_pcm_hw_params_get_channels_max(hw,&max)<0||max>16){failure=std::string(name)+" unsupported capture channel range (max "+std::to_string(max)+")";stats.usbState=2;snd_pcm_close(pcm);pcm=nullptr;continue;}
      channels=max;mapping=fm1Mapping(firmware,channels);if(!mapping.count){failure=std::string(name)+" unsupported mapping for "+std::to_string(channels)+" channels";snd_pcm_close(pcm);pcm=nullptr;stats.usbState=2;continue;}
      // 44.1 kHz, else 48 kHz, else the device's own rate (12-STEP and DUELER: 24 kHz), converted after.
      unsigned rateMin=0,rateMax=0;int dir=0;snd_pcm_hw_params_get_rate_min(hw,&rateMin,&dir);snd_pcm_hw_params_get_rate_max(hw,&rateMax,&dir);
      int err=-EINVAL;for(int r:usbCaptureRates(rateMin,rateMax)){err=snd_pcm_set_params(pcm,SND_PCM_FORMAT_S16_LE,SND_PCM_ACCESS_RW_INTERLEAVED,channels,r,0,64000);rate=r;if(err>=0)break;}
      if(err<0){failure=std::string(name)+" audio parameters: "+snd_strerror(err);snd_pcm_close(pcm);pcm=nullptr;stats.usbState=3;continue;}
      int started=snd_pcm_start(pcm);if(started<0){failure=std::string(name)+" capture start: "+snd_strerror(started);snd_pcm_close(pcm);pcm=nullptr;stats.usbState=3;continue;}stats.usbChannels=mapping.count;stats.usbFirmware=firmware;
      // Pans heard from this FM1 stay known while the appliance closes and reopens; another firmware starts centred.
      if(firmware!=panFirmware){panFirmware=firmware;trackPan=MidiTrackPan{};for(auto&v:stats.usbPan)v.store(-1,std::memory_order_relaxed);}
      stats.usbState=mapping.stereo?4:1;
      char raw[32];snprintf(raw,sizeof raw,"hw:%d,0,0",card);snd_rawmidi_open(&midi,nullptr,raw,SND_RAWMIDI_NONBLOCK);
      lastCapture=0;record("capture_start",rate,description.c_str());
      snd_pcm_uframes_t bufferFrames=0,periodFrames=0;snd_pcm_get_params(pcm,&bufferFrames,&periodFrames);
      char geometry[160];snprintf(geometry,sizeof geometry,"card=%d device=%d channels=%d rate=%d buffer_frames=%lu period_frames=%lu",card,deviceNumber,channels,rate,(unsigned long)bufferFrames,(unsigned long)periodFrames);record("capture_parameters",0,geometry);nextHealth=0;resetRequested=true;clock=MidiClock{};clockEpoch++;diagnostic(description+": "+std::to_string(channels)+" channels at "+std::to_string(rate)+" Hz; MIDI "+(midi?"connected":"absent"));fprintf(stderr,"FX USB %s: %d channels at %d Hz, %d strips, MIDI %s\n",description.c_str(),channels,rate,mapping.count,midi?"connected":"absent");break;
     }
     snd_ctl_close(ctl);if(pcm)break;
    }
    if(!pcm){if(!candidate){stats.usbState=0;diagnostic(port.state==4?port.failure():port.state==1?"USB device link present; disconnect computer to enable host":port.state==2?"No USB device link; preparing host mode":"USB host active; waiting for FM1 ALSA card");}else {if(stats.usbState==0)stats.usbState=5;diagnostic(failure);}}
   }
   if(pcm){
    // The retained 4.9 snd-usb-audio advances hwptr for each iso packet before
    // copying that packet into the ring (retire_capture_urb). A reader on another
    // CPU can see the packet "available" before its bytes land and receive the
    // slot's contents from one buffer earlier. Only one packet (<=46 frames) is
    // ever in flight, so never consume the newest CaptureGuardFrames.
    // readi used to restart capture implicitly after snd_pcm_recover().
    if(snd_pcm_state(pcm)==SND_PCM_STATE_PREPARED)snd_pcm_start(pcm);
    snd_pcm_sframes_t ready=snd_pcm_avail(pcm),got;
    if(ready<0)got=ready;
    else if(ready<=CaptureGuardFrames)got=-EAGAIN;
    else got=snd_pcm_readi(pcm,samples.data(),std::min<snd_pcm_sframes_t>(256,ready-CaptureGuardFrames));
    if(got>0){double captured=nowSeconds();if(lastCapture>0){auto gap=uint64_t((captured-lastCapture)*1000000);stats.usbCaptureMaxGapUs=std::max(gap,stats.usbCaptureMaxGapUs.load());}lastCapture=captured;stats.usbFrames+=got;
     for(int i=0;i<got;i++)for(int c=0;c<mapping.count;c++){
      int index=i*channels+(mapping.stereo?0:mapping.offset+c);float l=samples[index]/32768.f,r=mapping.stereo?samples[index+1]/32768.f:l;
      lanes[i*mapping.count*2+c*2]=l;lanes[i*mapping.count*2+c*2+1]=r;
     }if(probe)probe->capture(lanes.data(),got,mapping.count,rate);push(lanes.data(),got,mapping.count,rate);
    }else if(got<0&&got!=-EAGAIN){if(got==-EPIPE||got==-ESTRPIPE)stats.usbCaptureXruns++;record("capture_error",int(got));int recovered=got==-ENODEV?int(got):snd_pcm_recover(pcm,got,1);
     record("capture_recovery",recovered);
     if(recovered<0){close();next=time;}else {resetRequested=true;lastCapture=0;}}
    if(midi){uint8_t bytes[256];auto n=snd_rawmidi_read(midi,bytes,sizeof bytes);for(int i=0;i<n;i++)byte(bytes[i],nowSeconds());}
    clock.expire(nowSeconds());stats.usbClock=clock.locked&&clock.tempo>0;stats.usbRunning=clock.running;
   }
   health();std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }
  close();record("appliance_stop");
#else
  while(alive)std::this_thread::sleep_for(std::chrono::milliseconds(20));
#endif
 }
 void configure(){
  auto t=tail.load(std::memory_order_relaxed),h=head.load(std::memory_order_acquire);
  while(t<h){auto&m=messages[t%Queue];
   if(!m.network&&m.rack.running&&!rack.running)nativeTransportRestart();   // internal Play: downbeat
   if(m.network){
    // A new network waits until the previous crossfade has finished.
    if(m.netEpoch!=graph.epoch&&crossfading)break;
    adoptNetwork(m);networkMode=true;device=m.device;t++;tail.store(t,std::memory_order_release);completed.store(t,std::memory_order_release);continue;
   }
   networkMode=false;
   if(rack.reset!=m.rack.reset||(!rack.running&&m.rack.running)){current.fill(-1);phase.fill(0);for(int k=0;k<12;k++)amalthea_walk_start(&walks[k],m.rack.seed+k);}
   rack=m.rack;device=m.device;dsp=m.dsp;
   for(int k=0;k<12;k++)if(lengths[k]!=rack.slots[k].length||directions[k]!=rack.slots[k].direction){amalthea_walk_start(&walks[k],rack.seed+k);current[k]=-1;phase[k]=0;lengths[k]=rack.slots[k].length;directions[k]=rack.slots[k].direction;}
   t++;tail.store(t,std::memory_order_release);completed.store(t,std::memory_order_release);
  }
 }
 // The USB input's next `frames` frames, each track its stereo lane, at 44.1 kHz on this machine's clock.
 void readInput(float (*lanes)[512],int frames,int count,uint64_t available,double ratio){
  for(int i=0;i<frames;i++){
   readAt[i]=uint64_t(read);
   if(primed&&uint64_t(read)+SincHalf<available){auto index=uint64_t(read);float h[SincTaps];sinc.taps(read-double(index),h);
    inputGain=std::min(1.f,inputGain+1.f/128);
    uint64_t first=index-(SincHalf-1);bool clean=index>=validFrom+(SincHalf-1);
    for(int c=0;c<count;c++)for(int ch=0;ch<2;ch++){
     int k=c*2+ch;float v=0;
     if(clean)for(int t=0;t<SincTaps;t++)v+=h[t]*ring[(first+t)%Ring][k];
     else for(int t=0;t<SincTaps;t++){int64_t at=int64_t(index)-(SincHalf-1)+t;if(at>=int64_t(validFrom))v+=h[t]*ring[uint64_t(at)%Ring][k];}
     lastInput[k]=v;lanes[c][i*2+ch]=v*inputGain;
    }read+=ratio;
   }else {
    if(primed){primed=false;read=available;stats.usbUnderruns++;}
    inputGain=std::max(0.f,inputGain-1.f/128);
    for(int c=0;c<count;c++)for(int ch=0;ch<2;ch++)lanes[c][i*2+ch]=lastInput[c*2+ch]*inputGain;
   }
  }
 }
 // PLEXUS: the USB input alone, no effects: each track a stereo lane, placed as LIFEBLOOD places it. Returns the tracks.
 int capture(float (*lanes)[512],int frames){
  freshStart=false;
  if(resetRequested.exchange(false)){read=written.load();consumed.store(uint64_t(read));validFrom=uint64_t(read);primed=false;inputGain=0;lastInput.fill(0);drift=0;}
  const int count=std::clamp(inputChannels.load(),1,LifebloodUsbTracks);
  const double depth=std::min(1.0,inputRate.load()/44100.0);const uint64_t prime=uint64_t(PrimeFrames*depth);const double target=TargetFrames*depth;
  const auto available=written.load(std::memory_order_acquire);
  if(!primed&&available-consumed.load()>=prime){read=consumed.load();primed=true;}
  const double fill=double(available)-read;stats.usbFill=std::max(0,int(fill));
  if(primed)drift+=(std::clamp((fill-target)*.000002,-.002,.002)-drift)*.005;
  const double ratio=double(inputRate.load())/44100*(1+drift);const int rate=inputRate.load();sinc.build(rate>44100?44100.0/rate*.96:1.0);
  readInput(lanes,frames,count,available,ratio);
  consumed.store(uint64_t(read),std::memory_order_release);
  mirrorDrain(readAt[frames-1]);mirrorOn=false;stats.lifebloodMirror.store(false,std::memory_order_relaxed);
  const int state=stats.usbState.load(std::memory_order_relaxed);
  if(state==1)for(int c=0;c<count;c++){   // (the tracks apart: each where its machine pans it)
   const int v=stats.usbPan[c].load(std::memory_order_relaxed);const float to=v<0?.5f:midiPanPosition(v),from=panNow[c];
   panNow[c]=to>from?std::min(to,from+frames/2205.f):std::max(to,from-frames/2205.f);
   const float l0=std::cos(from*1.5707963f),r0=std::sin(from*1.5707963f),l1=std::cos(panNow[c]*1.5707963f),r1=std::sin(panNow[c]*1.5707963f);
   for(int i=0;i<frames;i++){const float k=float(i+1)/frames,x=lanes[c][i*2];lanes[c][i*2]=x*(l0+(l1-l0)*k);lanes[c][i*2+1]=x*(r0+(r1-r0)*k);}
  }
  return state==1||state==4?count:0;
 }
 // The connected machine's bar while its clock runs: its length in frames, and how far into it this moment is.
 void hostBar(double&bar,double&at){
  bar=at=0;
  const float bpm=stats.usbBpm.load();
  if(!stats.usbClock.load()||!stats.usbRunning.load()||bpm<30||bpm>300)return;
  const auto epoch=clockEpoch.load();if(epoch!=barEpoch){barEpoch=epoch;barTicks=clockTicks.load();}
  bar=44100.0*240/bpm;at=double((clockTicks.load()-barTicks)%96)/96*bar;
 }
 uint64_t barEpoch=0,barTicks=0;
 void render(float*out,int frames){
  if(freshStart.exchange(false)){skipFade=true;mastering.reset();}
  configure();if(resetRequested.exchange(false)){read=written.load();consumed.store(uint64_t(read));validFrom=uint64_t(read);primed=false;inputGain=0;lastInput.fill(0);drift=0;limiter.reset();}int count=std::clamp(inputChannels.load(),1,LifebloodUsbTracks);
  // The input buffer's depth is held in time: a 24 kHz device (the BR25 firmwares) keeps as many
  // milliseconds in hand as a 44.1 kHz one, not 1.8 times as many.
  const double depth=std::min(1.0,inputRate.load()/44100.0);const uint64_t prime=uint64_t(PrimeFrames*depth);const double target=TargetFrames*depth;auto available=written.load(std::memory_order_acquire);
  if(!primed&&available-consumed.load()>=prime){read=consumed.load();primed=true;}
  auto epoch=clockEpoch.load();if(epoch!=lastEpoch){lastEpoch=epoch;nativeTransportRestart();lastTicks=clockTicks.load();current.fill(-1);phase.fill(0);for(int k=0;k<12;k++)amalthea_walk_start(&walks[k],rack.seed+k);}
  auto ticks=clockTicks.load();uint64_t delta=ticks>=lastTicks?ticks-lastTicks:0;lastTicks=ticks;
  bool external=stats.usbClock.load()&&!source.load(std::memory_order_acquire);bool running=external?stats.usbRunning.load():rack.running;float bpm=external?stats.usbBpm.load():float(rack.tempo);if(bpm<30||bpm>300)bpm=rack.tempo;
  double pulses=external?double(delta):double(frames)*rack.tempo*24/(60*44100);
  double fill=double(available)-read;stats.usbFill=std::max(0,int(fill));
  if(primed)drift+=(std::clamp((fill-target)*.000002,-.002,.002)-drift)*.005;
  double ratio=double(inputRate.load())/44100*(1+drift);
  float lanes[LifebloodTracks][512]{};std::fill(out,out+frames*2,0);
  int rate=inputRate.load();sinc.build(rate>44100?44100.0/rate*.96:1.0);
  auto*local=source.load(std::memory_order_acquire);
  if(local){local->tracks(lanes,frames);count=std::clamp(local->inputs(),1,LifebloodTracks);read=double(available);primed=false;for(int i=0;i<frames;i++)readAt[i]=uint64_t(read);}
  else readInput(lanes,frames,count,available,ratio);
  lastRunning=running;
  if(networkMode){renderNetwork(lanes,count,out,frames,external?int(bpm):netTempo);}
  else {
  mirrorDrain(readAt[frames-1]);mirrorOn=false;   // (FX: the queue kept moving; the stage is LIFEBLOOD's)
  stats.lifebloodMirror.store(false,std::memory_order_relaxed);
  jobAudio=lanes;jobFrames=frames;jobPulses=pulses;jobRunning=running;jobExternal=external;jobBpm=int(bpm);
  int heavy=0,clouds=0,spaces=0;for(auto&s:rack.slots){if(s.effect.type>=FxType::Clouds)heavy++;if(s.effect.type==FxType::Clouds)clouds++;if(s.effect.type==FxType::Space)spaces++;}
  for(int k=0;k<12;k++)if(dsp[k]){dsp[k]->effect.setGrainLimit(std::clamp(128/std::max(1,clouds),4,32));dsp[k]->effect.setSpaceLineLimit(std::clamp(36/std::max(1,spaces),2,12));}
  if(heavy>=2){
   {std::lock_guard<std::mutex>lock(jobMutex);remaining=2;generation++;}jobReady.notify_all();channel(0);channel(1);
   std::unique_lock<std::mutex>lock(jobMutex);jobDone.wait(lock,[&]{return remaining==0;});
  }else for(int c=0;c<6;c++)channel(c);
  auto*rec=recorder.load(std::memory_order_acquire);bool keep=rec&&rec->armed();
  for(int c=0;c<6;c++){
   float peak=0,gain=rack.levels[c]*.01f;for(int i=0;i<frames*2;i++){float v=lanes[c][i]*gain;peak=std::max(peak,std::abs(v));if(c<count)out[i]+=v;if(keep)rackOut[c][i]=v;}stats.fxMeters[c]=c<count?std::max(peak,stats.fxMeters[c].load()*.94f):0;
  }
  }
  consumed.store(uint64_t(read),std::memory_order_release);
  for(int i=0;i<frames;i++){
    float l=out[i*2],r=out[i*2+1];if(!std::isfinite(l))l=0;if(!std::isfinite(r))r=0;
    limiter.process(l,r);limitAt[i]=limiter.gain;out[i*2]=l;out[i*2+1]=r;
  }
  if(probe)probe->output(out,frames);
  // (Inside GRANOLA the network is part of GRANOLA's mix: GRANOLA records that, after its effects.)
  if(auto*rec=source.load(std::memory_order_acquire)?nullptr:recorder.load(std::memory_order_acquire)){
   const float*stems[StudioStemSlots]{};
   if(networkMode){stems[0]=netIn;stems[1]=out;}
   else if(rec->armed())for(int c=0;c<count&&c<6;c++)stems[c]=rackOut[c];
   // LIFEBLOOD has no transport of its own: the FM1's MIDI transport while it sends clock, else always running.
   bool run=networkMode?(external?stats.usbRunning.load():true):lastRunning;
   rec->block(out,frames,stems,run);
  }
 }
};
FxAudio::FxAudio(AudioStats&s):impl(std::make_unique<Impl>(s)){}
FxAudio::~FxAudio()=default;
void FxAudio::activate(bool v){if(v&&!impl->enabled.load()){impl->resetRequested=true;impl->freshStart=true;}impl->enabled=v;}
void FxAudio::rest(){
 auto&p=*impl;p.enabled=false;p.source.store(nullptr);p.resetRequested=true;
 // what is on its way, what plays and what fades: nothing points at a processor any more
 p.tail.store(p.head.load());p.completed.store(p.head.load());
 for(auto&m:p.messages){m.dsp={};m.netDsp={};}
 p.dsp={};p.graph={};p.fadingGraph={};p.clearedNet={};p.crossfading=p.leaving=p.networkMode=false;p.crossfade=1;p.rack=FxRack{};
 for(auto&o:p.owners)o.reset();for(auto&o:p.netOwners)o.reset();p.retired.clear();p.retired.shrink_to_fit();
 p.settledEpoch.store(p.netEpochCounter);
}
bool FxAudio::active()const{return impl->enabled;}
int FxAudio::capture(float (*lanes)[512],int frames){return impl->capture(lanes,std::min(frames,256));}
void FxAudio::hostBar(double&bar,double&at){impl->hostBar(bar,at);}
void FxAudio::allowUsb(bool v){impl->usbAllowed=v;}
bool FxAudio::submit(const FxRack&r,const DeviceSettings&device){auto&p=*impl;auto h=p.head.load(),t=p.tail.load(std::memory_order_acquire);if(h-t>=Queue)return false;
 auto done=p.completed.load(std::memory_order_acquire);auto settled=p.settledEpoch.load(std::memory_order_acquire);p.retired.erase(std::remove_if(p.retired.begin(),p.retired.end(),[&](const auto&v){return done>v.after&&settled>=v.epoch;}),p.retired.end());
 bool reset=r.reset!=p.submittedReset;p.submittedReset=r.reset;
 auto&m=p.messages[h%Queue];for(int k=0;k<12;k++){auto type=r.slots[k].effect.type;if(type==FxType::None){m.dsp[k]=nullptr;continue;}
  if(reset||!p.owners[k]||p.ownerTypes[k]!=type){if(p.owners[k])p.retired.push_back({h,std::move(p.owners[k])});p.owners[k]=std::make_unique<SlotDSP>(type);p.ownerTypes[k]=type;p.owners[k]->apply(r.slots[k].effect,r.slots[k].settings,r.tempo);float silence[64]{};p.owners[k]->effect.processBlock(silence,32);}m.dsp[k]=p.owners[k].get();}
 m.network=false;m.rack=r;m.device=device;p.head.store(h+1,std::memory_order_release);return true;
}
bool FxAudio::submit(const LifebloodNetwork&n,int tempo,int mix,bool bypass,const DeviceSettings&device,const LifebloodMaster&master,int fadeIn,int fadeOut){
 auto&p=*impl;auto h=p.head.load(),t=p.tail.load(std::memory_order_acquire);if(h-t>=Queue)return false;
 auto done=p.completed.load(std::memory_order_acquire);auto settled=p.settledEpoch.load(std::memory_order_acquire);
 p.retired.erase(std::remove_if(p.retired.begin(),p.retired.end(),[&](const auto&v){return done>v.after&&settled>=v.epoch;}),p.retired.end());
 // Entering the appliance, or a new generation, starts fresh processors.
 bool fresh=!p.netEpochCounter||!p.enabled.load()||n.generation!=p.netGeneration;
 if(fresh){p.netGeneration=n.generation;p.netEpochCounter++;}
 auto&m=p.messages[h%Queue];
 for(int k=0;k<LifebloodMaxNodes;k++){
  auto&owner=p.netOwners[k];bool active=n.node[k].active;auto type=n.node[k].effect.type;
  if(owner&&(fresh||!active||p.netOwnerTypes[k]!=type)){p.retired.push_back({h,std::move(owner),fresh?p.netEpochCounter:0});}
  if(!active){m.netDsp[k]=nullptr;continue;}
  if(!owner){owner=std::make_unique<SlotDSP>(type);p.netOwnerTypes[k]=type;owner->apply(n.node[k].effect,n.node[k].settings,tempo);float silence[64]{};owner->effect.processBlock(silence,32);}
  m.netDsp[k]=owner.get();
 }
 m.network=true;m.net=n;m.master=master;m.netTempo=tempo;m.netMix=mix;m.netBypass=bypass;m.fadeIn=std::clamp(fadeIn,0,LifebloodFadeMost);m.fadeOut=std::clamp(fadeOut,0,LifebloodFadeMost);m.netEpoch=p.netEpochCounter;m.device=device;
 p.head.store(h+1,std::memory_order_release);return true;
}
const float*FxAudio::wetness()const{return impl->wetAt;}
const float*FxAudio::limiting()const{return impl->limitAt;}
bool FxAudio::render(float*out,int frames,float (*lanes)[512],int many,bool late){
 // (At most 256 frames: a lane holds one block.)
 impl->laneMany=std::clamp(many,1,LifebloodLanes);impl->laneSink=lanes;impl->laneFilled=false;render(out,std::min(frames,256));impl->laneSink=nullptr;
 const bool filled=impl->laneFilled,wait=filled&&late;if(wait){if(!impl->laneWaits)impl->laneLate=LaneDelay{};for(int k=0;k<impl->laneMany;k++)impl->laneLate.run(k,lanes[k],std::min(frames,256),impl->limitAt);}
 impl->laneWaits=wait;return filled;
}
void FxAudio::render(float*out,int frames){
#if defined(__aarch64__)
 uint64_t previous;asm volatile("mrs %0, fpcr":"=r"(previous));uint64_t realtime=previous|(uint64_t(1)<<24);asm volatile("msr fpcr, %0"::"r"(realtime));
#endif
 for(int at=0;at<frames;at+=256)impl->render(out+at*2,std::min(256,frames-at));
#if defined(__aarch64__)
 asm volatile("msr fpcr, %0"::"r"(previous));
#endif
}
void FxAudio::feed(const float*data,int frames,int channels,int rate){impl->push(data,frames,channels,rate);}
void FxAudio::inputDiscontinuity(){impl->resetRequested=true;}
void FxAudio::midi(uint8_t b,double seconds){impl->byte(b,seconds);}
bool FxAudio::mirroring()const{return impl->mirrorOn;}
void FxAudio::setRecorder(StudioRecorder*r){impl->recorder.store(r,std::memory_order_release);}
void FxAudio::setSource(FxTrackSource*s){if(s!=impl->source.load())impl->resetRequested=true;impl->source.store(s,std::memory_order_release);}
}
