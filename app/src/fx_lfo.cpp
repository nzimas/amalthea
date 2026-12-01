// FX LFO: which parameters an LFO on a FX step may move, and the oscillator itself.
#include "core.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
int insertModules(FxType t){return t==FxType::ChowMatrix?9:t==FxType::Frequalizer?6:t==FxType::Biztortion?8:1;}
namespace {
bool has(const char *name,const char *word){return std::strstr(name,word)!=nullptr;}
// Anything that shifts or glides pitch: tuning, transposition, delay and buffer times (moving them bends
// the pitch), tape speed, wow, flutter, vibrato, and the frequency of a tuned resonator or oscillator.
const char *const PitchWords[]={"PITCH","SHIFT","TRANSPOSE","TUN","DETUNE","FINE","NOTE","SPEED","BEND","GLIDE","SLEW",
  "WOW","FLUTTER","VIB","TAPE STOP","DELAY","TIME","BUFFER","BUFSIZE","DISTANCE","SIZE","INSANITY","SPACING","WOBBLE",
  "ROTATE","DIVISOR","DIV LFO","BUF LFO","SLOW","SEEK"," FM"};
// Levels, feedback and switches: an LFO there could run the effect away or jump its loudness.
const char *const LevelWords[]={"LEVEL","TRIM","OUTPUT","VOLUME","MIX","DRY","WET","FEEDBACK","FREEZE","MODE","SYNC","SEED",
  "INPUT","BYPASS","ACTIVE","SOLO"};
}
bool fxLfoMovable(FxType type,int field,int module,const InsertSettings &s){
  if(field<1||field>=insertParameterCount(type,module,s)||steppedInsertParameter(type,field,module,s))return false;
  const char *n=insertParameterName(type,field,module,s);
  if(!n||!*n)return false;
  // QDELAY stays within the Brick's budget only with these few moved from their defaults (fx_rack.cpp).
  if(type==FxType::QDelay){for(const char *k:{"PIPO WIDTH","HAAS WIDTH","STEREO","SWING","FEEL","TAPE AMT"})if(!std::strcmp(n,k))return true;return false;}
  for(const char *w:PitchWords)if(has(n,w))return false;
  for(const char *w:LevelWords)if(has(n,w))return false;
  if(has(n,"GAIN")&&type!=FxType::Frequalizer)return false;   // (an equaliser band's gain is tone)
  switch(type){   // tuned frequencies: the pitch of a resonator, comb or oscillator
    case FxType::RingMod:case FxType::Amalgam:case FxType::Warps:case FxType::Resonator:case FxType::CrazyIvan:
      if(has(n,"FREQ")||has(n,"DIFFERENCE"))return false;break;
    case FxType::Combulator:if(has(n,"CENTER")||has(n,"OFFSET")||has(n,"COMB"))return false;break;
    case FxType::FreqShifter:if(has(n,"SWEEP"))return false;break;
    default:break;
  }
  return true;
}
int fxLfoEligible(FxType type,const InsertSettings &s,std::array<FxLfoTarget,MaxLfoTargets> *all){
  int n=0;
  if(type==FxType::None||type==FxType::Random||type==FxType::Stutter)return 0;   // (STUTTER restarts when touched)
  for(int m=0;m<insertModules(type);m++)for(int f=1;f<insertParameterCount(type,m,s)&&n<MaxLfoTargets;f++)
    if(fxLfoMovable(type,f,m,s)){if(all)(*all)[size_t(n)]={int8_t(m),uint8_t(f)};n++;}
  if(n<3&&n<MaxLfoTargets){if(all)(*all)[size_t(n)]={-1,0};n++;}   // the DRY/WET fills in
  return n;
}
int fxLfoTargets(FxType type,const InsertSettings &s,const FxLfo &lfo,std::array<FxLfoTarget,MaxLfoTargets> &out){
  std::array<FxLfoTarget,MaxLfoTargets> all{};
  const int n=fxLfoEligible(type,s,&all);
  if(!n)return 0;
  // The seed orders them; the first `targets` move (so more targets keep the ones already moving).
  uint32_t seed=lfo.seed?lfo.seed:1;
  for(int i=n-1;i>0;i--)std::swap(all[size_t(i)],all[size_t(randomNext(seed)%uint32_t(i+1))]);
  const int count=lfo.targets==LfoAllTargets?n:std::clamp<int>(lfo.targets,1,n);   // (set by hand: 1 .. all; the die: 3 .. all)
  std::copy(all.begin(),all.begin()+count,out.begin());
  return count;
}
float fxLfoHz(int rate){return .05f*std::pow(2.f,std::clamp(rate,0,100)/100.f*7.907f);}   // 0.05 .. 12 Hz
float fxLfoValue(uint8_t shape,float phase,float held){
  switch(shape){
    case LfoSine:return std::sin(6.2831853f*phase);
    case LfoTriangle:return phase<.25f?4*phase:phase<.75f?2-4*phase:4*phase-4;
    case LfoRandom:return held;
    default:return 0;
  }
}
void drawFxLfo(FxLfo &l,uint32_t &seed,int eligible){
  l.shape=uint8_t(LfoSine+randomNext(seed)%3);
  l.rate=uint8_t(10+randomNext(seed)%81);
  l.depth=uint8_t(20+5*(randomNext(seed)%13));   // 20 .. 80 %
  const int lo=std::min(3,eligible),hi=std::max(lo,eligible);
  int count=lo+int(randomNext(seed)%uint32_t(hi-lo+1));
  l.targets=count>=eligible?LfoAllTargets:uint8_t(count);
  l.seed=randomNext(seed)|1u;
}
std::string fxLfoTargetName(FxType type,const InsertSettings &s,FxLfoTarget t){
  if(t.module<0)return "DRY/WET";
  std::string n=insertParameterName(type,t.field,t.module,s);
  return insertModules(type)>1?std::to_string(t.module+1)+" "+n:n;
}
const char *fxLfoShapeName(int s){static const char *n[LfoShapes]={"OFF","SINE","TRIANGLE","RANDOM"};return n[std::clamp(s,0,LfoShapes-1)];}
}
