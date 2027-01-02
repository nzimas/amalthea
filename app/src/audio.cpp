#include "speakers.hpp"
#include "dj_filter.hpp"
#include "audio.hpp"
#include "studio_recorder.hpp"
#include "fx_rack.hpp"
#include "native_engines.hpp"
#include "walk.h"
#include "effects.hpp"
#include "track_macros.hpp"
#include "tracker_vault.hpp"
#include "tracker_morphine.hpp"
#include "morphine.hpp"
#include "fx_audio.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <thread>
#include <mutex>
#include <condition_variable>
#ifdef __linux__
#include <pthread.h>
#include <sched.h>
#endif
extern "C" {
#include "eng.h"
extern const eng_t ENG_VAP, ENG_PERC, ENG_CHIP, ENG_FIBER, ENG_HIVE, ENG_OP4, ENG_ANIMA, ENG_RUSSOLO, ENG_BAYAREA, ENG_RESURGENT, ENG_CALIGULA, ENG_FMDRUM, ENG_OBRADOR, ENG_RINGS, ENG_PLAITS, ENG_FIZMO, ENG_JD990, ENG_MORPHINE, ENG_ACXEL, ENG_GENDYN, ENG_STEAM;
int32_t eng_bpm10 = 1200;
void amalthea_patch(int, uint32_t, int32_t *);
void amalthea_patch_variant(int, uint32_t, uint32_t, int32_t *);
}
namespace amalthea {
static const eng_t *engines[] = {&ENG_VAP,&ENG_PERC,&ENG_CHIP,&ENG_FIBER,&ENG_HIVE,&ENG_OP4,&ENG_ANIMA,&ENG_RUSSOLO,&ENG_BAYAREA,&ENG_RESURGENT,&ENG_CALIGULA,&ENG_FMDRUM,&ENG_OBRADOR,&ENG_RINGS,&ENG_PLAITS,&ENG_FIZMO,&ENG_JD990,&ENG_MORPHINE,&ENG_ACXEL,&ENG_GENDYN,&ENG_STEAM};
struct Audio::Impl {
  struct Patch {
    // Not cleared: there are some 2400 of these, 60 KB each, and most engines use little of theirs. Memory never written to is
    // never taken from the machine (it was 143 MB, in every appliance). What an engine is given to cook in is cleared (fresh).
    alignas(16) uint8_t data[ENG_CK_MAX];
    size_t used=0;
    Patch(){}
    uint8_t *fresh(size_t n){used=n;std::memset(data,0,n);return data;}
    Patch(const Patch&o){*this=o;}
    Patch &operator=(const Patch&o){if(this!=&o){used=o.used;std::memcpy(data,o.data,used);}return *this;}
  };
  struct Voice {
    alignas(16) uint8_t data[ENG_V_MAX]{};
    NativeVoicePtr native;
    bool active = false, released = false, audition = false;
    bool live = false;   // played from an incoming MIDI note; its note off releases it
    int fadeOut = 0;   // samples left of a click-free kill fade (0: none)
    int engine = 0, track = 0, note = 60, instrumentSlot=-1;
    int part = 0;   // a CHORD's second and third notes: voices of their own (native engines too)
    int64_t gate = 0;
    uint64_t age = 0;
    float volume = 1, pan = 0;
    Patch patch;
    uint32_t patchSeed=0,variation=0;
    Voice(){}   // (written out, here and in Message: else all of it is cleared first, the patches too)
  };
  // Row variations (FUNC + hold X on the INSTRUMENT column): each varied (slot, variation)
  // of a track points at a patch cooked on the producer thread into the variant pool. The
  // pool's buffers are immutable while any message the audio may still read refers to them.
  // (headroom for edited / pasted rows, and SHUFFLE TONE's variations of up to four instruments)
  static constexpr int ShuffleToneSlots=4;
  static constexpr int VariantRefs=2*VariationsPerTrack+ShuffleToneSlots*ShuffleTones;
  struct VariantRef { uint8_t slot=NoInstrument; uint32_t variation=0; const Patch *patch=nullptr; };
  using VariantTable=std::array<std::array<VariantRef,VariantRefs>,Tracks>;
  struct VariantBuffer { std::unique_ptr<Patch> patch; bool waves=false; uint8_t engine=0; uint32_t seed=0,variation=0; unsigned lastRef=0; bool valid=false; };
  static constexpr size_t VariantPoolMax=Tracks*VariantRefs*2;
  std::vector<VariantBuffer> variantPool;   // producer only
  // The oldest message sequence the audio may still read (its current one, or a queued swap).
  alignas(64) std::atomic<unsigned> liveFloor{0};
  unsigned appliedSeq=0,pendingSeq=0;      // audio only
  VariantTable variants{};                  // audio: the current message's table
  const Patch *variantPatch(int t,int slot,uint32_t variation)const{
    if(!variation)return nullptr;
    for(const auto &r:variants[t])if(r.patch&&r.slot==slot&&r.variation==variation)return r.patch;
    return nullptr;
  }
  // RANDOM: per track FX slot, complete effect configurations drawn on the producer thread
  // (with their processors prepared); the audio thread only picks one at each trigger.
  static constexpr int RandomDraws=8;
  struct RandomPool { int count=0; std::array<Effect,RandomDraws> effect{}; std::array<InsertSettings,RandomDraws> settings{}; };
  // FX cells set to RANDOM: parameter sets drawn off the audio thread for each (track, slot,
  // effect) such a cell uses, shared out of one pool; each trigger takes one of its key's draws,
  // never the one that slot took last.
  static constexpr int ParamDraws=48;
  struct ParamPool { int count=0; std::array<uint8_t,ParamDraws> slot{}; std::array<FxType,ParamDraws> type{}; std::array<InsertSettings,ParamDraws> settings{}; };
  struct Message {
    Project project;
    DeviceSettings device;
    bool playing = false;
    int auditionTrack=-1;Step auditionStep{};bool endAudition=false;
    std::array<Patch, Tracks*Instruments> patches{};
    std::array<PortedPointers,Tracks*2> ported{};std::array<LushReverb*,Tracks*2> space{};
    std::array<RandomPool,Tracks*2> random{};
    ParamPool params{};
    VariantTable variants{};
    unsigned seq=0;
    PatternSync sync{};
    Message(){}
  };
  std::array<Message, 8> messages{};
  // A queued pattern: held here until the quantized bar, then applied like a message.
  Message pendingSwap{};
  bool pendingValid=false;
  uint32_t generation=0;
  uint8_t quantize=QuantizeLongest;
  // Only the producer constructs these. Owners outlive every callback pointer.
  std::array<std::array<std::unique_ptr<PortedProcessor>,PortedTypes>,Tracks*2> preparedPorted{};
  std::array<std::unique_ptr<LushReverb>,Tracks*2> preparedSpace{};
  // The producer's: whatever large processor an effect in that slot needs, made once. The audio gets it with the message.
  void prepareInsert(int slot,FxType type){
    const int kind=portedIndex(type);if(kind>=0&&!preparedPorted[slot][kind])preparedPorted[slot][kind]=std::make_unique<PortedProcessor>(type);
    if(type==FxType::Space&&!preparedSpace[slot])preparedSpace[slot]=std::make_unique<LushReverb>();
  }
  std::array<RandomPool,Tracks*2> preparedRandom{},random{};
  std::array<uint32_t,Tracks*2> preparedRandomSeed{};
  std::array<InsertSettings,Tracks*2> insertKeep{};   // a RANDOM row's current draw (kept across edits)
  ParamPool preparedParams{},params{};uint32_t preparedParamsSeed=0;
  std::array<int,Tracks*2> lastParamDraw=[]{std::array<int,Tracks*2>a{};a.fill(-1);return a;}();
  uint32_t randomPick=0x2f6b1d3u;
  uint32_t modifierPick=0x6d2b79f5u;   // RANDOM MOD cells' draws
  // A RANDOM step resolved to one of its slot's drawn configurations: the insert takes the draw's
  // settings, and its amount is the draw's scaled by the step's AMOUNT (0 bypasses).
  Effect resolveRandom(int t,int slot,Effect f){
    if(f.random&&f.type!=FxType::None&&f.type!=FxType::Random){
      // A RANDOM cell: the chosen effect with one of its drawn parameter sets, at the cell's own mix.
      int key=t*2+slot,matches=0,last=-1;
      for(int k=0;k<params.count;k++)if(params.slot[k]==key&&params.type[k]==f.type){if(k==lastParamDraw[key])last=matches;matches++;}
      if(!matches){insertKeep[key]=project.tracks[t].inserts[slot];return f;}   // (more keys than draws: the track's)
      randomPick^=randomPick<<13;randomPick^=randomPick>>17;randomPick^=randomPick<<5;
      int pick=matches>1&&last>=0?int(randomPick%uint32_t(matches-1)):int(randomPick%uint32_t(matches));
      if(matches>1&&last>=0&&pick>=last)pick++;
      for(int k=0;k<params.count;k++)if(params.slot[k]==key&&params.type[k]==f.type&&!pick--){
        inserts[t][slot].setSettings(params.settings[k]);insertKeep[key]=params.settings[k];lastParamDraw[key]=k;break;}
      return f;
    }
    if(f.type!=FxType::Random)return f;
    const auto &pool=random[t*2+slot];
    if(!pool.count||!f.value)return {};
    randomPick^=randomPick<<13;randomPick^=randomPick>>17;randomPick^=randomPick<<5;
    int k=int(randomPick%uint32_t(pool.count));
    inserts[t][slot].setSettings(pool.settings[k]);insertKeep[t*2+slot]=pool.settings[k];
    Effect e=pool.effect[k];e.value=uint8_t(std::max(1,e.value*f.value/100));
    return e;
  }
  alignas(64) std::atomic<unsigned> head{0}, tail{0};
  std::array<Patch, Tracks*Instruments> patches{}, prepared{};
  std::array<InstrumentPatch, Tracks*Instruments> preparedIdentity{};
  bool preparedValid = false;
  // MORPHINE: whether its patches were cooked with its waves there (they level a sound by playing it), and whether a track plays it.
  bool preparedWaves = false, wavesWanted = false;
  std::vector<Voice> voices;
  TrackerVault vault;   // FIZMO's, JD-990's, ACXEL's, GENDYN's and STEAMPIPE's machines
  Project project;
  DeviceSettings device;
  std::array<bool,Tracks> audible=[] {std::array<bool,Tracks>a{};a.fill(true);return a;}();
  bool playing = false;
  struct Transport {
    AmaltheaWalk walk{};
    int row=-1, advances=0;
    double remaining=0;
    uint64_t cycle=0,currentCycle=0;
  };
  std::array<std::array<Transport,Columns>,Tracks> transport{};
  double stepFrames(int t,int c=0) const {return 44100.*60/(project.bpm*4*clockRate(columnClock(project.tracks[t],c)));}
  // FX LENGTH: the effect a FX row triggered keeps its slot for that many FX-column
  // steps; empty rows inside it keep it running, a new effect replaces it.
  std::array<std::array<Effect,2>,Tracks> heldFx{};
  // FX LFO: started by a FX step with an LFO (its condition met), it moves its targets around the
  // settings the effect started with, for as long as the effect holds its slot (LENGTH).
  struct FxLfoRun {
    bool on=false;FxLfo lfo{};Effect effect{};InsertSettings base{};
    std::array<FxLfoTarget,MaxLfoTargets> target{};int targets=0;
    float phase=0,held=0;uint32_t seed=0x6d2b79f5u;int blocks=0;
  };
  std::array<std::array<FxLfoRun,2>,Tracks> fxLfo{};
  static constexpr int FxLfoBlocks=20;   // settings re-applied every 20 blocks (about 15 ms)
  void startFxLfo(int t,int slot,const Effect &f){
    auto &run=fxLfo[t][slot];run.on=false;
    if(f.lfo.shape==LfoOff||f.type==FxType::None||f.type==FxType::Random)return;
    const auto &insert=inserts[t][slot];
    run.effect=insert.setting();run.base=insert.currentSettings();run.lfo=f.lfo;
    run.targets=fxLfoTargets(run.effect.type,run.base,run.lfo,run.target);
    if(!run.targets)return;
    // (Free-running: the phase goes on from wherever this slot's LFO is; a step opens a window onto it.)
    run.on=true;run.blocks=FxLfoBlocks;   // (applied at once)
  }
  // Each block: the oscillator moves on; every FxLfoBlocks, the moved settings go to the insert.
  void runFxLfo(int t){
    for(int slot=0;slot<2;slot++){
      auto &run=fxLfo[t][slot];
      if(run.seed==0x6d2b79f5u)run.seed^=uint32_t(t*2+slot+1)*0x9e3779b9u;   // (each slot its own draws)
      run.phase+=fxLfoHz(run.lfo.rate)*ENG_BLK/44100.f;   // (free-running, on or off)
      if(run.phase>=1){run.phase-=std::floor(run.phase);run.held=float(randomNext(run.seed)%2001u)/1000.f-1;}
      if(!run.on)continue;
      auto &insert=inserts[t][slot];
      if(insert.setting().type!=run.effect.type){run.on=false;continue;}   // (replaced, or ended)
      if(++run.blocks<FxLfoBlocks)continue;
      run.blocks=0;
      const float v=fxLfoValue(run.lfo.shape,run.phase,run.held)*run.lfo.depth;   // (+-100 at full depth: end to end)
      Effect e=run.effect,be=run.effect;InsertSettings s=run.base,bs=run.base;bool mix=false;   // (be, bs: read only)
      for(int k=0;k<run.targets;k++){
        const auto &g=run.target[size_t(k)];
        if(g.module<0){e.value=uint8_t(std::clamp(int(std::lround(run.effect.value+v)),0,100));mix=true;continue;}
        const int base=insertParameter(be,bs,g.field,g.module);
        insertParameter(e,s,g.field,g.module)=uint8_t(std::clamp(int(std::lround(base+v)),0,100));
      }
      insert.setSettings(s);
      if(mix&&e.value!=insert.setting().value)insert.configure(e,project.bpm);
    }
  }
  // TRANSPOSE in effect on each track, per MOD column: set by a MOD row, back to 0 when that
  // column starts a new cycle. The two columns' add up.
  std::array<std::array<int,2>,Tracks> transposition{};
  // SHUFFLE in effect on each track: started by a MOD row (its condition met), held to the end of
  // the MOD column's cycle (or the next SHUFFLE). k counts the NOTE steps since it started; the
  // recipe replays the NOTE column from the walk as it stood then (anchor).
  struct ShuffleRun {
    bool on=false;Modifier cell{};int owner=4;   // the MOD column that started it
    int recipe=RecipeAsWritten,window=4;std::array<uint8_t,4> chop{{0,1,2,3}};
    int k=0,anchorRow=0;AmaltheaWalk anchor{};
    int source=-1,sourceLeft=0;   // TRADE: the track whose rhythm plays, for so many more steps
    int lastNote=-1;              // TRADE: the last note this track played (for a borrowed step on an empty row)
    uint32_t seed=1;
  };
  std::array<ShuffleRun,Tracks> shuffle{};
  std::array<int,Tracks> lastWritten=[]{std::array<int,Tracks>a{};a.fill(-1);return a;}();   // each track's last note, as written
  std::array<int,Tracks> lastRecipe=[]{std::array<int,Tracks>a{};a.fill(-1);return a;}();
  // Strikes still due inside the current NOTE step (SHUFFLE ratchets and flams), per track.
  struct Strike { int64_t due=0,gate=0;std::array<int,3> notes{};int count=1,instrument=0,velocity=127;uint32_t variation=0;float gain=1; };
  static constexpr int MaxStrikes=4;
  struct Strikes { int count=0;std::array<Strike,MaxStrikes> at{}; };
  std::array<Strikes,Tracks> strikes{};
  // ARP in effect on each track: started by a MOD row (its condition met), it plays its notes on
  // its own clock for LENGTH NOTE steps, rooted on the track's note (a later note moves it).
  struct ArpRun {
    bool on=false;Modifier cell{};int owner=4;   // the MOD column that started it
    int root=-1,instrument=0,n=0,previous=-1,size=0;uint32_t variation=0,seed=1;
    double countdown=0,left=0;std::array<int,MaxArpNotes> pool{};
  };
  std::array<ArpRun,Tracks> arps{};
  std::array<int,Tracks> lastPlayed=[]{std::array<int,Tracks>a{};a.fill(-1);return a;}();   // each track's last note played
  std::array<int,Tracks> lastSlot{};std::array<uint32_t,Tracks> lastVariation{};
  void beginArp(int t,const Modifier &m,int owner){
    auto &a=arps[t];const int root=a.on?a.root:lastPlayed[t];
    a=ArpRun{};a.on=true;a.cell=m;a.owner=owner;a.left=stepFrames(t,0)*std::clamp<int>(m.arp[ArpSetLength],1,MaxNoteLength);
    modifierPick^=modifierPick<<13;modifierPick^=modifierPick>>17;modifierPick^=modifierPick<<5;a.seed=modifierPick|1u;
    a.instrument=lastSlot[t];a.variation=lastVariation[t];rootArp(t,root);
  }
  void rootArp(int t,int note){auto &a=arps[t];a.root=note;if(note>=0)a.size=arpPool(note,a.cell.arp,project,a.pool);if(a.previous>=a.size)a.previous=-1;}
  // The arpeggio's notes due in this block.
  void playArp(int t,AudioStats &stats){
    auto &a=arps[t];if(!a.on)return;
    const double interval=stepFrames(t,0)/arpRate(a.cell.arp[ArpSetRate]);
    if(a.root>=0&&a.countdown<=0){
      const auto &k=a.cell.arp;
      int i=arpIndex(a.cell.arpMode,a.n,a.size,a.previous,a.seed),note=a.pool[std::clamp(i,0,a.size-1)];a.previous=i;
      const bool bass=k[ArpSetBass]>=2&&a.n%k[ArpSetBass]==0;
      if(bass)note=a.pool[0]-12;
      else if(k[ArpSetOctave]&&int(randomNext(a.seed)%100)<k[ArpSetOctave])note+=randomNext(a.seed)%2?12:-12;
      const bool plays=int(randomNext(a.seed)%100)<k[ArpSetDensity];
      a.n++;
      if(plays&&audible[t]&&note>=0&&note<=119){
        for(auto &v:voices)if(v.active&&!v.audition&&!v.released&&v.track==t&&!nativeEngine(v.engine))release(v);
        startVoice(t,note,a.instrument,std::max<int64_t>(ENG_BLK,int64_t(interval*k[ArpSetGate]/100)),false,stats,a.variation);
      }
      a.countdown+=interval;
    }
    a.countdown-=ENG_BLK;a.left-=ENG_BLK;
    if(a.left<=0)a.on=false;
  }
  void beginShuffle(int t,const Modifier &m,int owner){
    auto &r=shuffle[t];r=ShuffleRun{};r.on=true;r.cell=m;r.owner=owner;
    modifierPick^=modifierPick<<13;modifierPick^=modifierPick>>17;modifierPick^=modifierPick<<5;
    r.seed=modifierPick|1u;
    auto rnd=[&](uint32_t n){return n?randomNext(r.seed)%n:0u;};
    r.recipe=m.recipe;
    if(r.recipe==RecipeAny||r.recipe>=ShuffleRecipes){   // (a breaking recipe, never the same twice running)
      do r.recipe=RecipeRepeat+int(rnd(ShuffleRecipes-RecipeRepeat));while(r.recipe==lastRecipe[t]);
    }
    lastRecipe[t]=r.recipe;
    static const uint8_t windows[6]={1,2,2,4,4,8};
    r.window=r.recipe==RecipeRepeat?windows[rnd(6)]:r.recipe==RecipeReverse?(rnd(2)?8:4):4;
    for(int i=1;i<4;i++)if(rnd(100)<60){int j=1+int(rnd(3));std::swap(r.chop[i],r.chop[j]);}
    const auto &clock=transport[t][0];r.anchor=clock.walk;r.anchorRow=std::max(0,clock.row);
  }
  // The NOTE row k steps on from where the shuffle started, along the column's own walk.
  int shuffleRow(int t,int k){
    const auto &tr=project.tracks[t];auto &r=shuffle[t];
    const int dir=columnDirection(tr,0),len=columnLength(tr,0),period=std::max(1,amalthea_walk_period(dir,len));
    k%=period;if(k<=0)return r.anchorRow;
    auto walk=r.anchor;int row=r.anchorRow;for(int i=0;i<k;i++)row=amalthea_walk_next(&walk,dir,len);
    return row;
  }
  // The NOTE column's part of a row as it plays on its cycle (its locks, length on their conditions).
  static Step noteStep(const Step &at,uint64_t cycle){
    Step step;step.note=at.note;step.condition=at.condition;
    step.length=conditionMatches(at.lengthCondition,cycle)?at.length:1;
    if(conditionMatches(step.condition,cycle))for(int k=0;k<NoteParameters;k++)
      if(conditionMatches(at.lockConditions[k],cycle))step.locks[k]=at.locks[k];
    return step;
  }
  bool trackHasNotes(int tr)const{const auto &track=project.tracks[tr];for(int row=0;row<columnLength(track,0);row++)if(track.steps[row].note>=0)return true;return false;}
  std::array<std::array<int,2>,Tracks> heldLeft{};
  // The NOTE column's per-note parameters (pan, volume, sends) of the note playing on each track:
  // taken when a note starts and held until the next one, so the rows after it -- empty, tied or
  // carrying values of their own -- never move a note that is still sounding.
  std::array<std::array<uint8_t,NoteParameters>,Tracks> noteLocks=[]{std::array<std::array<uint8_t,NoteParameters>,Tracks> a;for(auto &t:a)t.fill(Inherit);return a;}();
  // Each track's applied left / right gains, gliding to the block's targets (a full swing in 5 ms,
  // in a straight line): a change of pan or level is never a step in the signal.
  std::array<float,Tracks> appliedLeft{},appliedRight{};
  void resetColumn(int t,int c,uint32_t seed){
    transport[t][c]=Transport{};
    if(c==0){noteLocks[t].fill(Inherit);strikes[t].count=0;arps[t].on=false;}
    if(c==2||c==3){heldLeft[t][c-2]=0;fxLfo[t][c-2].on=false;}
    if(modColumn(c)){transposition[t][c-4]=0;if(shuffle[t].owner==c)shuffle[t].on=false;if(arps[t].owner==c)arps[t].on=false;}
    // Equal inherited lanes retain the old track traversal, including random directions.
    amalthea_walk_start(&transport[t][c].walk,seed^(0x9e3779b9u*(t+1)));
  }
  void resetTrack(int t,uint32_t seed){for(int c=0;c<Columns;c++)resetColumn(t,c,seed);}
  void resetStats(int t,int c,AudioStats &stats){
    stats.columnRow[t][c].store(-1);stats.columnCycle[t][c].store(0);stats.columnAdvances[t][c].store(0);
    if(c==0){stats.trackRow[t].store(-1);stats.trackCycle[t].store(0);stats.advances[t].store(0);if(t==0){stats.row.store(-1);stats.cycle.store(0);}}
  }
  Step resolvedStep(int t)const {
    const auto &tr=project.tracks[t];
    auto at=[&](int c)->const Step&{return tr.steps[std::max(0,transport[t][c].row)];};
    auto enabled=[&](int c){return conditionMatches(eventCondition(at(c),c),transport[t][c].currentCycle);};
    // Each NOTE parameter on its own condition: LENGTH falls back to one step, a lock to the track's value.
    const uint64_t noteCycle=transport[t][0].currentCycle;
    Step step;step.note=at(0).note;step.condition=at(0).condition;
    step.length=conditionMatches(at(0).lengthCondition,noteCycle)?at(0).length:1;
    if(conditionMatches(step.condition,noteCycle))for(int k=0;k<NoteParameters;k++)
      if(conditionMatches(at(0).lockConditions[k],noteCycle))step.locks[k]=at(0).locks[k];
    step.instrument=enabled(1)?at(1).instrument:NoInstrument;step.variation=enabled(1)?at(1).variation:0;
    for(int slot=0;slot<2;slot++){
      auto f=playedEffect(at(slot+2),slot,transport[t][slot+2].currentCycle);
      step.fx[slot]=f.type!=FxType::None?f:heldLeft[t][slot]>0?heldFx[t][slot]:Effect{};
    }
    for(auto &fx:step.fx)if(!device.insertEnabled(fx.type))fx={};
    // (OFFSET and ARP cells also play on their REPEATS.)
    // (The resolved cell is met: REPEATS 1 under the step's plain 1:1, so nothing re-decides it.)
    if(modifierMet(at(4),4,transport[t][4].currentCycle)){step.modifier=at(4).modifier;step.modifier.repeats=1;}
    if(modifierMet(at(5),5,transport[t][5].currentCycle)){step.modifier2=at(5).modifier2;step.modifier2.repeats=1;}
    return step;
  }
  // The end of the current loop of the reference track: the longest (or shortest) loop
  // among the audible tracks holding notes (all tracks when none do). True in the block
  // where that track would advance into a new cycle -- every lane then restarts together.
  bool barBoundary() const {
    auto hasNotes=[&](int tr){const auto &track=project.tracks[tr];for(int row=0;row<columnLength(track,0);row++)if(track.steps[row].note>=0)return true;return false;};
    bool any=false;for(int tr=0;tr<Tracks;tr++)any|=audible[tr]&&hasNotes(tr);
    int ref=-1;double best=0;
    for(int tr=0;tr<Tracks;tr++){
      if(any&&!(audible[tr]&&hasNotes(tr)))continue;
      const auto &track=project.tracks[tr];
      double loop=amalthea_walk_period(columnDirection(track,0),columnLength(track,0))*stepFrames(tr,0);
      if(ref<0||(quantize==QuantizeShortest?loop<best:loop>best)){ref=tr;best=loop;}
    }
    const auto &lane=transport[ref][0];
    return lane.row>=0&&lane.advances==0&&lane.remaining<=0;
  }
  MasterEffects master{true};
  std::array<TrackMacros,Tracks> macros{};
  struct Insert:InsertEffect{Insert():InsertEffect(false){}};   // (LUSH comes with a message: prepareInsert)
  std::array<std::array<Insert, 2>, Tracks> inserts{};
  // LIFEBLOOD (Y): the FX audio running the network over the tracks (null: off). A block's tracks
  // are handed to it as they are (tracks()); the sends to the master DELAY and REVERB and the
  // sidechain key wait, each frame, for the network's output, which the master then processes.
  std::atomic<FxAudio*> lifeblood{nullptr};
  bool networkBlock=false;                       // this block's mix is the network's
  float sends[ENG_BLK][6]{};                     // each frame's delay, reverb and key (left, right)
  float netSend[256][6]{};                       // .. the frames handed to the network this chunk
  std::array<std::array<float,512>,Tracks> netStem{};   // .. and each track's lane (the stems)
  int netFrames=0;
  float netLane[Tracks][512],netRet[512],netRev[512];   // SPEAKERS: the network's OUT, a lane a track, and the returns
  std::atomic<uint32_t> hostHeld{0};uint32_t hostWasHeld=0,struckLive=0;
  std::array<float,Tracks> hostGain=[]{std::array<float,Tracks> a;a.fill(1.f);return a;}();   // (audio thread only)
  void networkTracks(float (*lanes)[512],int n,AudioStats &stats){
    networkBlock=true;n=std::min(n,256);
    for(int i=0;i<n;i++){
      if(cursor==ENG_BLK)makeBlock(stats);
      for(int tr=0;tr<Tracks;tr++){
        const bool on=audible[tr]||auditionActive[tr];
        float l=on?trackAudio[tr][cursor*2]:0.f,r=on?trackAudio[tr][cursor*2+1]:0.f;
        lanes[tr][i*2]=netStem[tr][i*2]=l;lanes[tr][i*2+1]=netStem[tr][i*2+1]=r;
      }
      std::copy(sends[cursor],sends[cursor]+6,netSend[i]);
      cursor++;
    }
    netFrames=n;
  }
  // After the network: the master (its DELAY and REVERB returns, compressor, sidechain), the ceiling and
  // the recorder (the mix as heard; the stems as the tracks went in).
  // lanes (SPEAKERS, else null): its OUT in a lane a track, each spread into chans as the master left it (the sidechain's
  // key unducked, as in the mix).
  void afterNetwork(float *out,int n,float (*lanes)[512]=nullptr,float *chans=nullptr){
    const int keyed=master.sidechain()?master.sidechainSource():-1;
    for(int i=0;i<n;i++){
      float l=out[i*2],r=out[i*2+1];if(!std::isfinite(l))l=0;if(!std::isfinite(r))r=0;
      const auto &k=netSend[i];master.process(l,r,k[0],k[1],k[2],k[3],k[4],k[5]);
      if(lanes){
        const auto &p=master.parts();const float g=p.gain*p.out,spare=(1-p.gain)*p.out;
        for(int tr=0;tr<Tracks;tr++){lanes[tr][i*2]*=g;lanes[tr][i*2+1]*=g;}
        if(keyed>=0&&keyed<Tracks){lanes[keyed][i*2]+=k[4]*spare;lanes[keyed][i*2+1]+=k[5]*spare;}
        netRet[i*2]=p.dl*p.out;netRet[i*2+1]=p.dr*p.out;netRev[i*2]=p.rl*p.out;netRev[i*2+1]=p.rr*p.out;
      }
      out[i*2]=std::clamp(l,-.95f,.95f);out[i*2+1]=std::clamp(r,-.95f,.95f);
    }
    if(lanes){
      const float *ln[Tracks];float dSent[Tracks],rSent[Tracks];uint8_t outs[Tracks];const float wet=master.delayWet();
      for(int tr=0;tr<Tracks;tr++){
        ln[tr]=lanes[tr];outs[tr]=project.tracks[tr].out;const float *in=netStem[tr].data();
        dSent[tr]=SpeakerTracks::sent(in,n,currentMix[tr].delay)+SpeakerTracks::sent(ln[tr],n,wet);rSent[tr]=SpeakerTracks::sent(in,n,currentMix[tr].reverb);
      }
      SpeakerTracks::Block b;
      b.frames=n;b.tracks=Tracks;b.lane=ln;b.delay=netRet;b.reverb=netRev;b.delaySent=dSent;b.reverbSent=rSent;b.out=outs;
      spread.mix(b,chans,spreadPresent);
    }
    if(auto *rec=recorder.load(std::memory_order_acquire)){
      static const float silent[512]={};
      const float *stems[StudioStemSlots]{};
      for(int tr=0;tr<Tracks;tr++)if(material[tr])stems[tr]=audible[tr]||auditionActive[tr]?netStem[tr].data():silent;
      rec->block(out,n,stems,playing);
    }
  }
  std::array<std::array<float, ENG_BLK * 2>, Tracks> trackAudio{};
  std::array<bool,Tracks> auditionActive{},auditionMixActive{};
  std::array<Step,Tracks> auditionSteps{};
  std::array<TrackMix,Tracks> currentMix{};
  std::array<float,Tracks> currentLeft{},currentRight{};
  uint64_t age = 0;
  float block[ENG_BLK * 2]{};
  // SPEAKERS (build 189): this block over every channel, when the tracks spread (spreadOn: render() decides)
  float chanBlock[ENG_BLK * SpeakerChannels]{};
  SpeakerTracks spread;bool spreadOn=false;uint16_t spreadPresent=3;
  std::array<std::array<float,ENG_BLK*2>,Tracks> spreadLane{};
  float spreadRet[ENG_BLK*2]{},spreadRev[ENG_BLK*2]{};
  // STUDIO: the recorder (UI sets it once), and the tracks holding notes (their stems).
  std::atomic<StudioRecorder*> recorder{nullptr};
  std::array<bool,Tracks> material{};
  int cursor = ENG_BLK;
  explicit Impl(size_t capacity) : voices(capacity) {
    for (int i = 0; i < SynthEngines; i++) {
      auto e = engines[i];
      if (e->v_size > ENG_V_MAX || e->ck_size > ENG_CK_MAX)
        throw std::runtime_error("engine exceeds voice storage");
      static std::once_flag initialized[SynthEngines];
      std::call_once(initialized[i],[e]{if(e->init)e->init();});
    }
    for(auto &v:voices)v.native=makeNativeVoice();
    startInsertWorker();
  }
  // Three persistent DSP workers partition tracks across the Brick's four cores.
  // Creation/allocation happens before audio starts; each track owns its DSP state.
  std::array<std::thread,3> insertWorkers;
  uint64_t insertGeneration=0;int insertRemaining=0;
  std::mutex insertMutex;
  std::condition_variable insertReady,insertDone;
  bool insertJob=false,insertExit=false,synthJob=false;
  // Monophonic tracks keep a few natural release tails, not dozens: past TrackTails the oldest
  // tail fades out over KillFade samples (no click) and frees its voice.
  static constexpr int TrackTails=3, KillFade=256;
  void limitTails(int t,const Voice *keep){
    for(;;){
      int n=0;Voice *oldest=nullptr;
      for(auto &v:voices)if(v.active&&!v.audition&&v.track==t&&v.released&&!v.fadeOut&&&v!=keep){n++;if(!oldest||v.age<oldest->age)oldest=&v;}
      if(n<=TrackTails||!oldest)return;
      oldest->fadeOut=KillFade;
    }
  }
  void renderVoices(int parity){
    for (auto &v : voices) {
      if(parity>=0&&v.track%4!=parity)continue;
      if(!v.active)continue;
      int32_t l[ENG_BLK]{}, r[ENG_BLK]{};
      if (v.gate <= 0)
        release(v);
      v.gate -= ENG_BLK;
      if (v.engine < SynthEngines) {
        auto e = engines[v.engine];
        int active = e->render(v.data, v.patch.data, l, r);
        if (!active)
          v.active = false;
        if (!e->stereo)
          std::copy(l, l + ENG_BLK, r);
      }
      // Muted sequencer voices still advance their envelopes; audition alone
      // may feed the muted track's output path.
      if(!audible[v.track]&&!v.audition){if(v.fadeOut){v.fadeOut=std::max(0,v.fadeOut-ENG_BLK);if(!v.fadeOut)v.active=false;}continue;}
      float gl=v.volume, gr=v.volume;
      const int fading=v.fadeOut;
      for (int i = 0; i < ENG_BLK; i++) {
        float a, b;
        a = l[i] / 32768.f;
        b = r[i] / 32768.f;
        float g=1.f;
        if(fading){int left=fading-i;g=left>0?float(left)/KillFade:0.f;}
        a *= gl*g;
        b *= gr*g;
        trackAudio[v.track][2 * i] += a;
        trackAudio[v.track][2 * i + 1] += b;
      }
      if(fading){v.fadeOut=std::max(0,fading-ENG_BLK);if(!v.fadeOut)v.active=false;}
    }
  }
  void processTrackInserts(int tr) {
    if(!audible[tr]&&!auditionActive[tr])return;
    for(auto &insert:inserts[tr]){
      auto type=insert.setting().type;
      if(!device.insertEnabled(type))continue;
      if(type!=FxType::Delay&&type!=FxType::Reverb&&type!=FxType::Pan&&type!=FxType::Volume)insert.processBlock(trackAudio[tr].data(),ENG_BLK);
    }
    // The same disjoint-track worker covers the new macros. Complete each
    // track's inserts, gain/pan and macro chain before the shared master sum.
    constexpr float glide=1.f/220;   // a gain moves at most 1 in 5 ms, in a straight line, and lands exactly on its target
    float gl=appliedLeft[tr],gr=appliedRight[tr];
    for(int frame=0;frame<ENG_BLK;frame++){
      float &l=trackAudio[tr][frame*2],&r=trackAudio[tr][frame*2+1];
      gl+=std::clamp(currentLeft[tr]-gl,-glide,glide);gr+=std::clamp(currentRight[tr]-gr,-glide,glide);
      l*=gl;r*=gr;macros[tr].process(l,r,currentMix[tr].macro);
    }
    appliedLeft[tr]=gl;appliedRight[tr]=gr;
  }
  void startInsertWorker(){
    for(int lane=1;lane<4;lane++)insertWorkers[lane-1]=std::thread([this,lane]{
#ifdef __linux__
      sched_param param{};param.sched_priority=12;
      pthread_setschedparam(pthread_self(),SCHED_FIFO,&param);
#endif
#if defined(__aarch64__)
      uint64_t fpcr;asm volatile("mrs %0, fpcr":"=r"(fpcr));fpcr|=uint64_t(1)<<24;asm volatile("msr fpcr, %0"::"r"(fpcr));
#endif
      std::unique_lock<std::mutex> lock(insertMutex);uint64_t seen=0;
      while(true){
        insertReady.wait(lock,[this,&seen]{return insertGeneration!=seen||insertExit;});if(insertExit)return;seen=insertGeneration;bool synth=synthJob;
        lock.unlock();if(synth)renderVoices(lane);else for(int tr=lane;tr<Tracks;tr+=4)processTrackInserts(tr);lock.lock();
        if(--insertRemaining==0){insertJob=false;insertDone.notify_one();}
      }
    });
  }
  ~Impl(){
    {std::lock_guard<std::mutex> lock(insertMutex);insertExit=true;}
    insertReady.notify_all();for(auto &worker:insertWorkers)if(worker.joinable())worker.join();
  }
  void release(Voice &v) {
    if (v.released)
      return;
    v.released = true;
    if (v.engine < SynthEngines)
      engines[v.engine]->off(v.data, v.patch.data, v.note * 65536);
  }
  void advanceColumn(int t,int c,AudioStats &stats){
    auto &clock=transport[t][c];const auto &tr=project.tracks[t];
    clock.row=amalthea_walk_next(&clock.walk,columnDirection(tr,c),columnLength(tr,c));
    clock.currentCycle=clock.cycle;
    if(c==0){if(shuffle[t].on)shuffle[t].k++;strikes[t].count=0;}   // (a step's strikes end with it)
    if(modColumn(c)){
      if(clock.advances==0){transposition[t][c-4]=0;if(shuffle[t].owner==c)shuffle[t].on=false;}   // the first row of this MOD column's cycle
      const auto &s=tr.steps[clock.row];const auto &m=cellModifier(s,c);const bool met=modifierMet(s,c,clock.currentCycle);
      if(m.type==ModifierType::Transpose&&met)transposition[t][c-4]=m.semitones;
      if(m.type==ModifierType::Shuffle&&met)beginShuffle(t,m,c);
      if(m.type==ModifierType::Arp&&met)beginArp(t,m,c);
    }
    stats.columnRow[t][c].store(clock.row);stats.columnCycle[t][c].store(clock.currentCycle);stats.columnAdvances[t][c].fetch_add(1);
    if(c==0){stats.trackRow[t].store(clock.row);stats.trackCycle[t].store(clock.currentCycle);stats.advances[t].fetch_add(1);if(t==0){stats.row.store(clock.row);stats.cycle.store(clock.currentCycle);}}
    if(++clock.advances>=amalthea_walk_period(columnDirection(tr,c),columnLength(tr,c))){clock.advances=0;clock.cycle++;}
    clock.remaining+=stepFrames(t,c);
    if(c==2 || c==3){
      int slot=c-2;auto f=playedEffect(tr.steps[clock.row],slot,clock.currentCycle);
      if(heldLeft[t][slot]>0)heldLeft[t][slot]--;
      bool trigger=f.type!=FxType::None;
      if(trigger){heldFx[t][slot]=f;heldLeft[t][slot]=std::clamp(int(f.length),1,MaxFxLength);}
      if(!auditionMixActive[t]){
        auto &insert=inserts[t][slot];
        if(trigger){insert.setSettings(tr.inserts[slot]);f=resolveRandom(t,slot,f);if(!device.insertEnabled(f.type))f={};insert.configure(f,project.bpm);startFxLfo(t,slot,f);}
        else if(heldLeft[t][slot]<=0&&insert.setting().type!=FxType::None){fxLfo[t][slot].on=false;insert.setSettings(tr.inserts[slot]);insert.configure({},project.bpm);}   // the effect ends; its tail rings out
        else if(heldLeft[t][slot]>0&&heldFx[t][slot].random&&heldFx[t][slot].randomEveryStep&&insert.setting().type==heldFx[t][slot].type){
          // RANDOM, EVERY STEP: a new parameter set on each step the effect holds (the LFO moves around it).
          resolveRandom(t,slot,heldFx[t][slot]);
          if(fxLfo[t][slot].on)fxLfo[t][slot].base=insert.currentSettings();
        }
      }
    }
  }
  // ---- MIDI (Bluetooth): live notes in, each track's notes, clock and transport out.
  std::atomic<MidiPort*> midiPort{nullptr};
  bool startingLive=false;
  struct PendingOff { uint8_t channel=0,note=0; int64_t due=0; };
  std::array<PendingOff,256> offs{};int offCount=0;
  double clockLeft=0;uint32_t blockMs=0;
  static constexpr int64_t LiveGate=int64_t(1)<<60;
  void midiOut(uint8_t a,uint8_t b,uint8_t c,int length){
    auto *port=midiPort.load(std::memory_order_acquire);if(!port||!port->connected.load(std::memory_order_relaxed))return;
    MidiEvent e;e.bytes[0]=a;e.bytes[1]=b;e.bytes[2]=c;e.length=uint8_t(length);e.milliseconds=blockMs;port->out.push(e);
  }
  // A sequenced note goes out on its track's channel; its note off follows when its gate ends
  // (or sooner, when the same note plays again).
  void sendNote(int t,int note,int velocity,int64_t gate){
    auto *port=midiPort.load(std::memory_order_acquire);
    if(!port||!port->connected.load(std::memory_order_relaxed)||!port->notesOut.load(std::memory_order_relaxed)||t>=16||note<0||note>127)return;
    const uint8_t channel=uint8_t(t);
    for(int i=0;i<offCount;i++)if(offs[i].channel==channel&&offs[i].note==note){midiOut(uint8_t(0x80|channel),uint8_t(note),0,3);offs[i]=offs[--offCount];break;}
    midiOut(uint8_t(0x90|channel),uint8_t(note),uint8_t(std::clamp(velocity,1,127)),3);
    if(offCount<int(offs.size()))offs[offCount++]={channel,uint8_t(note),std::max<int64_t>(gate,ENG_BLK)};
    else midiOut(uint8_t(0x80|channel),uint8_t(note),0,3);
  }
  void flushNoteOffs(){for(int i=0;i<offCount;i++)midiOut(uint8_t(0x80|offs[i].channel),offs[i].note,0,3);offCount=0;}
  void midiBlock(AudioStats &stats){
    blockMs=uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());
    auto *port=midiPort.load(std::memory_order_acquire);if(!port)return;
    MidiEvent e;
    while(!port->vault.load(std::memory_order_relaxed)&&port->in.pop(e)){
      const uint8_t kind=e.bytes[0]&0xf0;const int t=port->liveTrack.load(std::memory_order_relaxed);
      if(t<0||t>=Tracks)continue;
      if(kind==0x90&&e.length==3&&e.bytes[2]>0){
        int instrument=project.tracks[t].instrument;if(instrument<0||instrument>=Instruments)continue;
        ++struckLive;startingLive=true;startVoice(t,e.bytes[1],instrument,LiveGate,false,stats,0,e.bytes[2]);startingLive=false;
      }else if((kind==0x80||kind==0x90)&&e.length==3){
        for(auto &v:voices)if(v.active&&v.live&&!v.released&&v.track==t&&v.note==e.bytes[1])release(v);
      }else if(kind==0xb0&&e.length==3&&(e.bytes[1]==120||e.bytes[1]==123)){
        for(auto &v:voices)if(v.active&&v.live&&!v.released)release(v);
      }
    }
    for(int i=0;i<offCount;){offs[i].due-=ENG_BLK;if(offs[i].due<=0){midiOut(uint8_t(0x80|offs[i].channel),offs[i].note,0,3);offs[i]=offs[--offCount];}else i++;}
    if(playing&&port->clockOut.load(std::memory_order_relaxed)){
      clockLeft-=ENG_BLK;
      for(int guard=0;clockLeft<=0&&guard<8;guard++){midiOut(0xf8,0,0,1);clockLeft+=44100.*60/(std::max<int>(project.bpm,10)*24);}
    }
  }
  void startVoice(int t,int note,int instrument,int64_t gate,bool preview,AudioStats &stats,uint32_t variation=0,int velocity=127,float gain=1,int part=0){
    if(preview&&!part)for(auto &v:voices)if(v.active&&v.audition){if(v.released)v.active=false;else release(v);}
      const auto &identity=trackPatch(project,t,instrument);
      // These cores are complete played instruments, with internal fingers,
      // LPGs, feedback/delay state and envelopes. Retrigger that track's own
      // instrument rather than stacking another full appliance on every row.
      auto it=voices.end();
      // PERC is a whole kit in one voice (its pieces ring over each other inside it): a note
      // retriggers the track's kit voice instead of stacking another complete kit. MORPHINE likewise:
      // a new hit cuts the last one inside its voice, as the instrument does.
      const bool kit=identity.engine==1||identity.engine==MorphineEngine,whole=wholeEngine(identity.engine);   // (FIZMO, JD-990, ACXEL, GENDYN and STEAMPIPE play chords by themselves: one voice for all their notes)
      const Patch *varied=variantPatch(t,instrument,variation);
      if(!varied)variation=0;   // (not prepared: the row plays the instrument as it is)
      if((nativeEngine(identity.engine)||kit)&&!preview)it=std::find_if(voices.begin(),voices.end(),[&](const Voice&v){return v.active&&!v.audition&&!v.fadeOut&&v.track==t&&v.instrumentSlot==instrument&&v.engine==identity.engine&&v.patchSeed==identity.seed&&v.variation==variation&&(whole||v.part==part);});
      bool retrigger=it!=voices.end();
      // A different variation of a retriggered instrument is a fresh voice: the one playing
      // goes into its own release (its tail stays bounded by limitTails) instead of stacking.
      if(!retrigger&&!preview&&(nativeEngine(identity.engine)||kit))
        for(auto &o:voices)if(o.active&&!o.audition&&!o.released&&!o.fadeOut&&o.track==t&&o.instrumentSlot==instrument&&o.engine==identity.engine&&(whole||o.part==part))release(o);
      if(!retrigger)it=std::find_if(voices.begin(),voices.end(),[](const Voice&v){return !v.active;});
      if (it == voices.end()) {
        it = std::min_element(
            voices.begin(), voices.end(),
            [](const Voice &a, const Voice &b) { return a.age < b.age; });
        stats.steals.fetch_add(1, std::memory_order_relaxed);
      }
      auto &v = *it;
      v.active = true;
      v.released = false;
      v.fadeOut = 0;
      v.audition=preview;v.live=startingLive;
      v.engine = trackPatch(project,t,instrument).engine;
      v.patch = varied?*varied:patches[t*Instruments+instrument];
      v.patchSeed = trackPatch(project,t,instrument).seed;v.variation=variation;
      v.track = t;v.instrumentSlot=instrument;v.part=part;
      v.note = note;
      if(preview){stats.auditions.fetch_add(1);stats.auditionNote.store(note);}
      else{stats.triggers[t].fetch_add(1, std::memory_order_relaxed);stats.lastNote[t].store(note, std::memory_order_relaxed);}
      if(!preview&&!startingLive)sendNote(t,note,velocity,gate);
      v.age = ++age;
      if(!preview)limitTails(t,&v);
      v.gate = gate;
      // (A native or kit voice is retriggered: a change of its gain would click, so it takes the
      // velocity alone. Other voices are fresh at every note.)
      v.volume = nativeEngine(v.engine)||kit?1.f:gain;
      stats.lastInstrument[t].store(instrument);
      if (v.engine < SynthEngines) {
        auto e = engines[v.engine];
        if(whole){if(!retrigger)e->reset(v.data);vault.bind(v.data,t,part>0&&retrigger,preview);e->on(v.data,v.patch.data,v.note*65536,velocity);}
        else if(retrigger&&kit)e->on(v.data,v.patch.data,v.note*65536,velocity);
        else if(retrigger)retriggerNativeVoice(v.data,v.note,velocity);
        else {if(nativeEngine(v.engine))bindNativeVoice(v.data,v.native.get());e->reset(v.data);if(v.engine==MorphineEngine)morphineNoteTurn(v.data,uint32_t(v.age));e->on(v.data,v.patch.data,v.note*65536,velocity);}
      }
  }
  void triggerNote(int t,AudioStats &stats) {
      auto &clock=transport[t][0];const auto &tr=project.tracks[t];
      auto s=resolvedStep(t);uint64_t cycle=clock.currentCycle;
      if (!audible[t])
        return;
      // SHUFFLE: the NOTE column's part of the step comes from the recipe's row (or, TRADE,
      // another track's step with this track's note).
      auto &run=shuffle[t];const bool shuffled=run.on;
      if(shuffled){
        Step from;
        if(run.recipe==RecipeTrade){
          if(run.sourceLeft<=0){
            std::array<int,Tracks> pool{};int n=0;for(int o=0;o<Tracks;o++)if(o!=t&&trackHasNotes(o))pool[n++]=o;
            static const uint8_t pieces[4]={2,4,4,8};
            run.source=n?pool[randomNext(run.seed)%uint32_t(n)]:-1;run.sourceLeft=pieces[randomNext(run.seed)%4];
          }
          run.sourceLeft--;
          if(run.source>=0){
            const auto &other=transport[run.source][0];
            from=noteStep(project.tracks[run.source].steps[std::max(0,other.row)],other.currentCycle);
            const bool plays=conditionMatches(from.condition,other.currentCycle);from.condition={};
            if(plays&&from.note>=0){
              // This track's note: its own row's, else its last one, else its column's first.
              int own=tr.steps[std::max(0,clock.row)].note,pitch=own>=0?own:lastWritten[t];
              for(int row=0;pitch<0&&row<columnLength(tr,0);row++)if(tr.steps[row].note>=0)pitch=tr.steps[row].note;
              from.note=int16_t(pitch);
            }
            else if(!(plays&&from.note==-2))from.note=-1;
          }else from=noteStep(tr.steps[std::max(0,clock.row)],cycle);
        }else from=noteStep(tr.steps[shuffleRow(t,shuffleSource(run.recipe,run.k,run.window,run.chop))],cycle);
        s.note=from.note;s.condition=from.condition;s.length=from.length;s.locks=from.locks;
      }
      // ARP: every NOTE step it spans brings the pan / volume / sends its row sets (those it leaves
      // empty keep theirs), so a 16-step arpeggio can move through 16 rows of them.
      if(arps[t].on&&conditionMatches(s.condition,cycle))
        for(int k=0;k<NoteParameters;k++)if(s.locks[k]!=Inherit)noteLocks[t][k]=s.locks[k];
      if (!conditionMatches(s.condition, cycle))
        return;
      if (s.note == -2) {
        arps[t].on=false;   // (a note-off ends an arpeggio)
        for (auto &v : voices)
          if (v.active && v.track == t && !v.audition)
            release(v);
        return;
      }
      if (s.note < 0)
        return;
      int note = triggeredNote(s, cycle, transposition[t][0]+transposition[t][1]);
      if (note < 0)
        return;
      // A RANDOM MOD cell on this row (its condition met): new values for its targets.
      // (MOD 1's, then MOD 2's.)
      if(s.modifier.type==ModifierType::Random)applyRandomModifier(s.modifier,s,note,project,modifierPick);
      if(s.modifier2.type==ModifierType::Random)applyRandomModifier(s.modifier2,s,note,project,modifierPick);
      lastWritten[t]=s.note;
      ShuffleHit hit;
      if(shuffled){hit=applyShuffleVariation(run.cell,run.recipe,run.k,s,note,tr,project,run.seed);if(!hit.play)return;}
      {const int slot=effectiveInstrument(tr,s);lastPlayed[t]=note;lastSlot[t]=slot;lastVariation[t]=s.instrument==NoInstrument?0:s.variation;}
      // An ARP running on the track: the note moves it (with its locks) instead of sounding.
      if(arps[t].on){noteLocks[t]=s.locks;arps[t].instrument=lastSlot[t];arps[t].variation=lastVariation[t];rootArp(t,note);return;}
      const int period=amalthea_walk_period(columnDirection(tr,0),columnLength(tr,0));
      int ties = 1;
      auto lookahead=clock.walk;
      while(ties<period && tr.steps[amalthea_walk_next(&lookahead,columnDirection(tr,0),columnLength(tr,0))].note==-3)ties++;
      // LENGTH (or the tie rows, whichever is longer); the next onset (a note or a note-off) on
      // this track's walk decides whether the note ends on its own or runs legato into it.
      const int length=std::max<int>(s.length,ties);
      int distance=1;
      auto ahead=clock.walk;
      while(distance<period){int n=tr.steps[amalthea_walk_next(&ahead,columnDirection(tr,0),columnLength(tr,0))].note;if(n>=0||n==-2)break;distance++;}
      const bool legato=!shuffled&&length>=distance;   // (a shuffled step: its own length, never tied on)
      // Monophonic tracks: a note still held when this one starts goes into its own envelope
      // release (never a hard cut: no click), and this one starts with its own attack.
      for(auto &v:voices)if(v.active&&!v.audition&&!v.released&&v.track==t&&!nativeEngine(v.engine))release(v);
      noteLocks[t]=s.locks;   // this note's pan / volume / sends, until the next note
      int instrument=effectiveInstrument(tr,s);
      uint32_t variation=s.instrument==NoInstrument?0:s.variation;
      if(hit.tone>=0)variation=shuffleToneVariation(project,t,instrument,hit.tone);
      int64_t gate=int64_t(stepFrames(t)*(legato?length:shuffled?s.length-.2:length-.2));
      // CHORD: the row's note as a triad, each note a voice of its own.
      std::array<int,3> notes{{note,note,note}};int count=1;
      {const auto &m=s.modifier2.type==ModifierType::Chord?s.modifier2:s.modifier;   // (MOD 2's CHORD wins)
       if(m.type==ModifierType::Chord){notes=chordNotes(note,m.form,m.degree,project);count=3;}}
      auto &due=strikes[t];due.count=0;
      if(hit.hits>1){
        // RATCHET: the step's strikes evenly through it, each a little softer.
        const int64_t interval=int64_t(stepFrames(t)/hit.hits);gate=std::max<int64_t>(ENG_BLK,interval*7/10);
        for(int i=1;i<hit.hits&&due.count<MaxStrikes;i++)due.at[due.count++]={interval*i,gate,notes,count,instrument,127-14*i,variation,1-.1f*i};
      }else if(hit.flam){
        // FLAM: a soft grace strike now, the full one 25 ms later.
        due.at[due.count++]={FlamFrames,std::max<int64_t>(ENG_BLK,gate-FlamFrames),notes,count,instrument,127,variation,1};
        strike(t,notes,count,instrument,FlamFrames,stats,variation,64,.5f);
        return;
      }
      strike(t,notes,count,instrument,gate,stats,variation);
  }
  void strike(int t,const std::array<int,3> &notes,int count,int instrument,int64_t gate,AudioStats &stats,uint32_t variation,int velocity=127,float gain=1){
    for(int i=0;i<count;i++)startVoice(t,notes[i],instrument,gate,false,stats,variation,velocity,gain,i);
  }
  static constexpr int64_t FlamFrames=1100;
  // The strikes due in this block (SHUFFLE ratchets, a flam's main strike).
  void playStrikes(int t,AudioStats &stats){
    auto &due=strikes[t];
    for(int i=0;i<due.count;){
      auto &k=due.at[i];k.due-=ENG_BLK;
      if(k.due>0){i++;continue;}
      Strike hit=k;due.at[i]=due.at[--due.count];
      if(!audible[t])continue;
      for(auto &v:voices)if(v.active&&!v.audition&&!v.released&&v.track==t&&!nativeEngine(v.engine))release(v);
      strike(t,hit.notes,hit.count,hit.instrument,hit.gate,stats,hit.variation,hit.velocity,hit.gain);
    }
  }
  void makeBlock(AudioStats &stats) {
    auto t = tail.load(std::memory_order_relaxed);
    auto h = head.load(std::memory_order_acquire);
    while (t != h) {
      auto &m = messages[t % messages.size()];
      t++;
      if(m.sync.deferred){
        if(m.sync.generation>generation){pendingSwap=m;pendingValid=true;pendingSeq=m.seq;quantize=m.sync.quantize;}
        continue;
      }
      if(m.sync.generation<generation)continue;   // the editor has not yet taken the swapped-in pattern
      if(m.sync.generation>generation){generation=m.sync.generation;pendingValid=false;}
      if(!m.sync.keepPending)pendingValid=false;
      quantize=m.sync.quantize;
      applyMessage(m,stats);
    }
    tail.store(t, std::memory_order_release);
    if(pendingValid&&(!playing||barBoundary())){
      pendingValid=false;generation=pendingSwap.sync.generation;
      pendingSwap.playing=playing;pendingSwap.auditionTrack=-1;pendingSwap.endAudition=false;
      applyMessage(pendingSwap,stats);
      stats.patternGeneration.store(generation,std::memory_order_release);
    }
    liveFloor.store(pendingValid?std::min(appliedSeq,pendingSeq):appliedSeq,std::memory_order_release);
    renderBlock(stats);
  }
  void applyMessage(const Message &m,AudioStats &stats) {
    {
      bool start = m.playing && !playing;
      if(start)nativeTransportRestart();   // rhythmic inserts realign to the downbeat
      if(start)auditionMixActive.fill(false);   // (playback owns every track's mix and FX again)
      bool cleared=false;
      std::array<std::array<bool,Columns>,Tracks> changed{};
      for(int tr=0;tr<Tracks;tr++) {
        const auto &before=project.tracks[tr], &after=m.project.tracks[tr];
        bool wasEmpty=true,isEmpty=true;
        for(int row=0;row<columnLength(before,0);row++)wasEmpty &= before.steps[row].note==-1;
        for(int row=0;row<columnLength(after,0);row++)isEmpty &= after.steps[row].note==-1;
        bool explicitReset=project.trackReset[tr]!=m.project.trackReset[tr];
        bool becameEmpty=!wasEmpty&&isEmpty, rebuilt=wasEmpty&&!isEmpty;
        if(explicitReset || becameEmpty || rebuilt){
          cleared |= explicitReset || becameEmpty;
          for(auto &v:voices)if(v.track==tr){v.active=false;v.released=false;v.gate=0;}
          for(auto &insert:inserts[tr])insert.clear();
          macros[tr].clear();
          appliedLeft[tr]=appliedRight[tr]=0;   // (as a fresh track: the gains glide in from silence)
          stats.meters[tr].store(0);
        }
        for(int c=0;c<Columns;c++){
          double oldPeriod=stepFrames(tr,c);
          double newPeriod=44100.*60/(m.project.bpm*4*clockRate(columnClock(after,c)));
          bool noteRestart=(becameEmpty||rebuilt) && columnLength(after,c)==columnLength(after,0) && columnClock(after,c)==columnClock(after,0) && columnDirection(after,c)==columnDirection(after,0);
          changed[tr][c]=explicitReset||noteRestart||columnLength(before,c)!=columnLength(after,c)||columnDirection(before,c)!=columnDirection(after,c)||columnClock(before,c)!=columnClock(after,c);
          if(explicitReset || noteRestart || columnLength(before,c)!=columnLength(after,c) || columnDirection(before,c)!=columnDirection(after,c)){
            resetColumn(tr,c,m.project.seed);resetStats(tr,c,stats);
          }else transport[tr][c].remaining*=newPeriod/oldPeriod;
        }
      }
      // A column joins an existing lane with identical musical instructions. Use
      // an unchanged lane first, so editing one column cannot restart its peers.
      for(int tr=0;tr<Tracks;tr++)for(int c=0;c<Columns;c++)if(changed[tr][c]){
        const auto &track=m.project.tracks[tr];int source=-1;
        for(int k=0;k<Columns;k++)if(k!=c && (!changed[tr][k] || k<c) &&
          columnLength(track,k)==columnLength(track,c) && columnClock(track,k)==columnClock(track,c) && columnDirection(track,k)==columnDirection(track,c)){
          source=k;if(!changed[tr][k])break;
        }
        if(source>=0){
          transport[tr][c]=transport[tr][source];
          stats.columnRow[tr][c].store(stats.columnRow[tr][source].load());
          stats.columnCycle[tr][c].store(stats.columnCycle[tr][source].load());
          stats.columnAdvances[tr][c].store(stats.columnAdvances[tr][source].load());
          if(c==0){stats.trackRow[tr].store(transport[tr][c].row);stats.trackCycle[tr].store(transport[tr][c].currentCycle);stats.advances[tr].store(stats.columnAdvances[tr][c].load());if(tr==0){stats.row.store(transport[tr][c].row);stats.cycle.store(transport[tr][c].currentCycle);}}
        }
      }
      auto changedInserts=device.disabledInserts^m.device.disabledInserts;
      if(changedInserts.any())for(int tr=0;tr<Tracks;tr++)for(int slot=0;slot<2;slot++){
        auto type=inserts[tr][slot].setting().type;
        auto raw=m.project.tracks[tr].steps[std::max(0,transport[tr][slot+2].row)].fx[slot].type;
        if(changedInserts[int(type)]||changedInserts[int(raw)])inserts[tr][slot].clear();
      }
      device=m.device;
      if(m.endAudition){for(auto &v:voices)if(v.active&&v.audition)release(v);auditionMixActive.fill(false);}
      project = m.project;
      bool anySolo=false;for(const auto&t:project.tracks)anySolo|=t.solo;
      for(int tr=0;tr<Tracks;tr++)audible[tr]=!project.tracks[tr].mute&&(!anySolo||project.tracks[tr].solo);
      patches = m.patches;random=m.random;params=m.params;variants=m.variants;appliedSeq=m.seq;
      for(int tr=0;tr<Tracks;tr++){bool any=false;const auto&tk=project.tracks[tr];for(int row=0;row<columnLength(tk,0)&&!any;row++)any=tk.steps[row].note>=0;material[tr]=any;}
      for(int tr=0;tr<Tracks;tr++)for(int slot=0;slot<2;slot++){inserts[tr][slot].attachPorted(m.ported[tr*2+slot]);inserts[tr][slot].attachSpace(m.space[tr*2+slot]);}
      for(int tr=0;tr<Tracks;tr++)for(int slot=0;slot<2;slot++){
        auto &insert=inserts[tr][slot];insert.setSettings(project.tracks[tr].inserts[slot]);
        if(!device.insertEnabled(insert.setting().type))insert.configure({},project.bpm);
        int row=transport[tr][slot+2].row;
        if(!auditionMixActive[tr]&&((m.playing&&!start&&row>=0)||m.endAudition)){
          auto f=resolvedStep(tr).fx[slot],before=insert.setting();
          if(f.type==FxType::Random){if(before.type!=FxType::None)insert.setSettings(insertKeep[tr*2+slot]);}   // (keeps the current draw)
          else if(f.random&&f.type!=FxType::None&&f.type==before.type){insert.setSettings(insertKeep[tr*2+slot]);if(f.value!=before.value)insert.configure(f,project.bpm);}   // (likewise)
          else if(f.random&&f.type!=FxType::None)insert.configure(resolveRandom(tr,slot,f),project.bpm);
          else if(f.type!=before.type||f.value!=before.value)insert.configure(f,project.bpm);
        }
        // A stopped settings update must not re-engage a stored granular freeze.
        if(!m.playing)insert.release();
      }
      for(int tr=0;tr<Tracks;tr++)macros[tr].configure(effectiveMacros(project,tr));
      master.configure(project.master, project.bpm);
      if(cleared) {
        bool silent=true;
        for(const auto &track:project.tracks)for(int row=0;row<columnLength(track,0);row++)silent &= track.steps[row].note<0;
        for(const auto &voice:voices)silent &= !voice.active;
        // The last cleared source must not leave delay/filter/compressor history
        // poisoning its replacement. Other playing tracks keep the shared buses.
        if(silent)master.clear(project.bpm);
      }
      if (start) {
        for(int tr=0;tr<Tracks;tr++) {resetTrack(tr,project.seed);for(int c=0;c<Columns;c++)resetStats(tr,c,stats); }
        stats.cycle.store(0);
        if(auto *port=midiPort.load(std::memory_order_acquire);port&&port->clockOut.load(std::memory_order_relaxed))midiOut(0xfa,0,0,1);
        clockLeft=0;   // the first clock goes with the downbeat
      }
      if (!m.playing && playing) {
        // Stop the transport, release gates, and keep rendering every effect tail.
        for (auto &v : voices)if(v.active)release(v);
        flushNoteOffs();
        if(auto *port=midiPort.load(std::memory_order_acquire);port&&port->clockOut.load(std::memory_order_relaxed))midiOut(0xfc,0,0,1);
        stats.row.store(-1);
        for(auto &r:stats.trackRow)r.store(-1);
        for(auto &tr:stats.columnRow)for(auto &r:tr)r.store(-1);
      }
      if(m.auditionTrack>=0&&m.auditionTrack<Tracks&&m.auditionStep.note<0){
        for(auto &v:voices)if(v.active&&v.audition&&v.track==m.auditionTrack)release(v);
        auditionMixActive[m.auditionTrack]=false;
      }
      if(m.auditionTrack>=0&&m.auditionTrack<Tracks&&m.auditionStep.note>=0){
        int tr=m.auditionTrack;
        // Stopped: the audition carries the edited step's own mix and FX on its track. Playing:
        // the edited step already plays in the pattern (the preview project), so the track keeps
        // each row's own locks -- holding the whole track on the edited row's pan / volume / sends
        // until the audition's tail died made a fresh column randomization sound late.
        if(!m.playing){
          auditionSteps[tr]=m.auditionStep;auditionMixActive[tr]=true;
          for(int slot=0;slot<2;slot++){auto f=resolveRandom(tr,slot,m.auditionStep.fx[slot]);inserts[tr][slot].configure(device.insertEnabled(f.type)?f:Effect{},project.bpm);}
        }else if(auditionMixActive[tr]){
          auditionMixActive[tr]=false;
          for(int slot=0;slot<2;slot++)inserts[tr][slot].configure(resolveRandom(tr,slot,resolvedStep(tr).fx[slot]),project.bpm);
        }
        {const auto &a=m.auditionStep;const bool chord=a.modifier.type==ModifierType::Chord;   // (a CHORD cell auditions its triad)
         std::array<int,3> notes{{a.note,a.note,a.note}};if(chord)notes=chordNotes(a.note,a.modifier.form,a.modifier.degree,project);
         for(int i=0;i<(chord?3:1);i++)startVoice(tr,notes[i],effectiveInstrument(project.tracks[tr],a),8820,true,stats,a.instrument==NoInstrument?0:a.variation,127,1,i);}
      }
      playing = m.playing;
      eng_bpm10 = project.bpm * 10;
    }
  }
  void renderBlock(AudioStats &stats) {
    midiBlock(stats);
    if(playing){
      // Advance every due value lane of every track before sampling them for a simultaneous
      // NOTE tick (a SHUFFLE TRADE reads another track's step as it plays in this block).
      std::array<bool,Tracks> noteDue{};
      // PARLIAMENT (hold()): a track held waits at its start, so it plays from its first row once released
      const uint32_t held=hostHeld.load(std::memory_order_relaxed);
      if(const uint32_t shut=held&~hostWasHeld)for(auto &v:voices)if(v.active&&!v.audition&&!v.live&&(shut>>v.track&1))release(v);   // (its notes let go, as STOP does)
      hostWasHeld=held;
      for(int tr=0;tr<Tracks;tr++)if(held>>tr&1)for(int c=0;c<Columns;c++){resetColumn(tr,c,project.seed);resetStats(tr,c,stats);}
      for(int tr=0;tr<Tracks;tr++)if(!(held>>tr&1))for(int c=0;c<Columns;c++){
        auto &lane=transport[tr][c];
        if(lane.remaining<=0){advanceColumn(tr,c,stats);if(c==0)noteDue[tr]=true;}
        lane.remaining-=ENG_BLK;
      }
      for(int tr=0;tr<Tracks;tr++){if(noteDue[tr])triggerNote(tr,stats);playStrikes(tr,stats);playArp(tr,stats);runFxLfo(tr);}
    }
    std::fill(std::begin(block), std::end(block), 0.f);
    std::array<float, Tracks> peak{};
    auto &mix=currentMix;auto &leftGain=currentLeft;auto &rightGain=currentRight;
    for(int tr=0;tr<Tracks;tr++) {
      const auto &track=project.tracks[tr];
      Step at=auditionMixActive[tr]?auditionSteps[tr]:resolvedStep(tr);
      if(!auditionMixActive[tr])at.locks=noteLocks[tr];   // (the playing note's, not the current row's)
      mix[tr]=resolveTrackMix(track,at);
      mix[tr].level*=hostGain[tr];   // (PARLIAMENT: the seat's LEVEL)
      leftGain[tr]=mix[tr].level*std::sqrt((1-mix[tr].pan)*.5f);
      rightGain[tr]=mix[tr].level*std::sqrt((1+mix[tr].pan)*.5f);
    }
    for (auto &t : trackAudio)
      t.fill(0);
    int n = 0,nativeWeight=0;auditionActive.fill(false);
    vault.block(float(project.bpm));
    for(const auto &v:voices)if(v.active){n++;if(wholeEngine(v.engine))nativeWeight+=16;else if(nativeEngine(v.engine)||v.engine==MorphineEngine)nativeWeight+=3;if(v.audition)auditionActive[v.track]=true;}
    for(int tr=0;tr<Tracks;tr++)if(auditionMixActive[tr]&&!auditionActive[tr]){
      auditionMixActive[tr]=false;for(int slot=0;slot<2;slot++)inserts[tr][slot].configure(resolveRandom(tr,slot,resolvedStep(tr).fx[slot]),project.bpm);
    }
    if(n+nativeWeight>=24){
      {std::lock_guard<std::mutex> lock(insertMutex);synthJob=true;insertJob=true;insertRemaining=3;++insertGeneration;}insertReady.notify_all();
      renderVoices(0);
      std::unique_lock<std::mutex> lock(insertMutex);insertDone.wait(lock,[this]{return !insertJob;});
    }else renderVoices(-1);
    int cloudCount=0;
    for(int tr=0;tr<Tracks;tr++)if(audible[tr])for(auto &insert:inserts[tr])if(insert.setting().type==FxType::Clouds&&insert.setting().value)++cloudCount;
    int grainLimit=std::clamp(128/std::max(1,cloudCount),4,32);
    for(auto &track:inserts)for(auto &insert:track)if(insert.setting().type==FxType::Clouds)insert.setGrainLimit(grainLimit);
    int heavy=0;
    for(int tr=0;tr<Tracks;tr++)if(audible[tr])for(auto &insert:inserts[tr])if(insert.setting().value&&insert.setting().type>=FxType::Clouds&&(insert.setting().type<=FxType::Biztortion||insert.setting().type==FxType::Space||insert.setting().type==FxType::Filter||portedIndex(insert.setting().type)>=0))++heavy;
    for(int tr=0;tr<Tracks;tr++)if(audible[tr]||auditionActive[tr]){
      bool source=false;for(const auto&v:voices)source|=v.active&&v.track==tr;
      bool send=false;for(float amount:mix[tr].macro)send|=amount>0;
      if(macros[tr].active()||(source&&send))++heavy;
    }
    if(heavy>=2){
      {std::lock_guard<std::mutex> lock(insertMutex);synthJob=false;insertJob=true;insertRemaining=3;++insertGeneration;}insertReady.notify_all();
      for(int tr=0;tr<Tracks;tr+=4)processTrackInserts(tr);
      std::unique_lock<std::mutex> lock(insertMutex);insertDone.wait(lock,[this]{return !insertJob;});
    }else for(int tr=0;tr<Tracks;tr++)processTrackInserts(tr);
    // The Brick Pro's DJ filter locked to a track: on that track, after its inserts (its sends are taken after it).
    {static DjPartFilter dj;const int lockedTrack=dj.follow(DjTarget::Tracker);if(lockedTrack>=0&&lockedTrack<Tracks)dj.f.process(trackAudio[lockedTrack].data(),ENG_BLK,2,dj.value());}
    const int key=master.sidechain()?master.sidechainSource():-1;
    for (int frame = 0; frame < ENG_BLK; frame++) {
      float dl = 0, dr = 0, rl = 0, rr = 0, kl = 0, kr = 0;
      for (int tr = 0; tr < Tracks; tr++) {
        if(!audible[tr]&&!auditionActive[tr])continue;
        float l = trackAudio[tr][frame * 2], r = trackAudio[tr][frame * 2 + 1];
        dl+=l*mix[tr].delay;dr+=r*mix[tr].delay;
        rl+=l*mix[tr].reverb;rr+=r*mix[tr].reverb;
        block[frame * 2] += l;
        block[frame * 2 + 1] += r;
        if(tr==key){kl=l;kr=r;}
        peak[tr] = std::max(peak[tr], std::max(std::abs(l), std::abs(r)));
      }
      // LIFEBLOOD: the master waits for the network's output (afterNetwork).
      auto &k=sends[frame];k[0]=dl;k[1]=dr;k[2]=rl;k[3]=rr;k[4]=kl;k[5]=kr;
      if(!networkBlock)master.process(block[frame*2],block[frame*2+1],dl,dr,rl,rr,kl,kr);
      if(spreadOn&&!networkBlock){   // SPEAKERS: each track as the master's compressor and output stage left it (the key unducked)
        const auto &p=master.parts();
        for(int tr=0;tr<Tracks;tr++){
          const bool on=audible[tr]||auditionActive[tr];const float g=(tr==key?1.f:p.gain)*p.out;
          spreadLane[tr][frame*2]=on?trackAudio[tr][frame*2]*g:0.f;spreadLane[tr][frame*2+1]=on?trackAudio[tr][frame*2+1]*g:0.f;
        }
        spreadRet[frame*2]=p.dl*p.out;spreadRet[frame*2+1]=p.dr*p.out;spreadRev[frame*2]=p.rl*p.out;spreadRev[frame*2+1]=p.rr*p.out;
      }
    }
    if(spreadOn&&!networkBlock){
      const float *ln[Tracks];float dSent[Tracks],rSent[Tracks];uint8_t outs[Tracks];
      const float wet=master.delayWet();
      for(int tr=0;tr<Tracks;tr++){
        ln[tr]=spreadLane[tr].data();outs[tr]=project.tracks[tr].out;
        dSent[tr]=SpeakerTracks::sent(ln[tr],ENG_BLK,mix[tr].delay+wet);rSent[tr]=SpeakerTracks::sent(ln[tr],ENG_BLK,mix[tr].reverb);
      }
      SpeakerTracks::Block b;
      b.frames=ENG_BLK;b.tracks=Tracks;b.lane=ln;b.delay=spreadRet;b.reverb=spreadRev;b.delaySent=dSent;b.reverbSent=rSent;b.out=outs;
      spread.mix(b,chanBlock,spreadPresent);
    }
    for (int frame=0;frame<ENG_BLK;frame++) {
      block[2*frame] = std::clamp(block[2*frame], -.95f, .95f);
      block[2*frame+1] = std::clamp(block[2*frame+1], -.95f, .95f);
    }
    if(auto *rec=networkBlock?nullptr:recorder.load(std::memory_order_acquire)){
      static_assert(Tracks==StudioStemSlots,"one stem per track");
      static const float silent[ENG_BLK*2]={};
      const float *stems[StudioStemSlots]{};
      for(int tr=0;tr<Tracks;tr++)if(material[tr])stems[tr]=audible[tr]||auditionActive[tr]?trackAudio[tr].data():silent;
      rec->block(block,ENG_BLK,stems,playing);
    }
    for (int t = 0; t < Tracks; t++) {
      float old = stats.meters[t].load(std::memory_order_relaxed);
      stats.meters[t].store(std::max(peak[t], old * .97f),
                            std::memory_order_relaxed);
    }
    stats.voices.store(n, std::memory_order_relaxed);
    stats.blocks.fetch_add(1, std::memory_order_relaxed);
    cursor = 0;
  }
};
Audio::Audio(size_t n)
    : budget(std::max<size_t>(n, 12)) {wake();}
Audio::~Audio() = default;
void Audio::rest() {
  there.store(false);impl.reset();
  // what the screen reads of it: nothing plays
  stats.row=-1;stats.voices=0;stats.auditionNote=-1;stats.patternGeneration=0;
  for(int t=0;t<Tracks;t++){stats.meters[t]=0;stats.trackRow[t]=-1;for(auto &r:stats.columnRow[t])r.store(-1);}
}
void Audio::wake() {
  if(impl)return;
  for(auto &r:stats.trackRow)r.store(-1);
  impl=std::make_unique<Impl>(budget);impl->recorder.store(recorder);impl->midiPort.store(port);
  there.store(true,std::memory_order_release);
}
bool Audio::submit(const Project &p, bool play,int auditionTrack,const Step *auditionStep,const DeviceSettings *device,bool endAudition,PatternSync sync) {
  if(!impl)return true;
  auto &a = *impl;
  auto h = a.head.load(std::memory_order_relaxed);
  if (h - a.tail.load(std::memory_order_acquire) >= a.messages.size())
    return false;
  a.wavesWanted=trackerMorphineInUse(p,auditionTrack,auditionStep);
  if(a.wavesWanted)morphineWaves();   // (read from the card on a thread of its own, once for every appliance; stale() then asks for another submit)
  const bool waves=morphineReady(),wavesCame=waves!=a.preparedWaves;a.preparedWaves=waves;
  // Recipe generation and cooking stay on the producer/UI thread.
  for (int i=0;i<Tracks*Instruments;i++) {
    const auto &id=trackPatch(p,i/Instruments,i%Instruments);
    if (!a.preparedValid || (wavesCame && id.engine == MorphineEngine) || id.engine != a.preparedIdentity[i].engine || id.seed != a.preparedIdentity[i].seed) {
      bool copied=false;
      for(int j=0;j<i;j++)if(trackPatch(p,j/Instruments,j%Instruments).engine==id.engine&&trackPatch(p,j/Instruments,j%Instruments).seed==id.seed){a.prepared[i]=a.prepared[j];copied=true;break;}
      if (!copied && id.engine < SynthEngines) {
        int32_t parameters[ENG_NPAR]{};
        amalthea_patch(id.engine,id.seed,parameters);
        engines[id.engine]->cook(a.prepared[i].fresh(engines[id.engine]->ck_size),parameters);
      }
      a.preparedIdentity[i]=id;
    }
  }
  // Discover processors used by each active lane before publishing any message.
  // Large delay stores are never constructed by the audio callback.
  for(int tr=0;tr<Tracks;tr++)for(int slot=0;slot<2;slot++)for(int row=0;row<columnLength(p.tracks[tr],slot+2);row++){
    auto type=p.tracks[tr].steps[row].fx[slot].type;if(!device||device->insertEnabled(type))a.prepareInsert(tr*2+slot,type);
  }
  // RANDOM pools: drawn here (allocation and parameter naming stay off the audio thread),
  // redrawn when the project seed changes (any randomize action), processors prepared.
  for(int tr=0;tr<Tracks;tr++)for(int slot=0;slot<2;slot++){
    bool used=auditionStep&&auditionTrack==tr&&auditionStep->fx[slot].type==FxType::Random;
    for(int row=0;row<columnLength(p.tracks[tr],slot+2);row++)used|=p.tracks[tr].steps[row].fx[slot].type==FxType::Random;
    auto &pool=a.preparedRandom[tr*2+slot];
    if(!used){pool.count=0;continue;}
    uint32_t seed=(p.seed^(0x9e3779b9u*uint32_t(tr*2+slot+1)))|1u;
    if(pool.count&&a.preparedRandomSeed[tr*2+slot]==seed)continue;
    a.preparedRandomSeed[tr*2+slot]=seed;
    std::vector<FxType> types;for(auto type:selectableEffects())if(type!=FxType::None&&type!=FxType::Random&&(!device||device->insertEnabled(type)))types.push_back(type);
    pool.count=0;if(types.empty())continue;
    for(int k=0;k<int(pool.effect.size());k++){
      Effect e{types[randomNext(seed)%types.size()],0};InsertSettings cfg=p.tracks[tr].inserts[slot];
      randomizeFxParameters(e,cfg,seed);
      pool.effect[k]=e;pool.settings[k]=cfg;pool.count++;
      a.prepareInsert(tr*2+slot,e.type);
    }
  }
  // RANDOM cells: one key per (track, slot, effect) in use, the pool shared out between them
  // and redrawn when the keys or the project seed change.
  {
    struct Key{int slot;FxType type;};std::vector<Key> keys;
    auto consider=[&](int key,const Effect&f){
      if(!f.random||f.type==FxType::None||f.type==FxType::Random||(device&&!device->insertEnabled(f.type)))return;
      for(auto&k:keys)if(k.slot==key&&k.type==f.type)return;
      keys.push_back({key,f.type});
    };
    for(int tr=0;tr<Tracks;tr++)for(int slot=0;slot<2;slot++){
      for(int row=0;row<columnLength(p.tracks[tr],slot+2);row++)consider(tr*2+slot,p.tracks[tr].steps[row].fx[slot]);
      if(auditionStep&&auditionTrack==tr)consider(tr*2+slot,auditionStep->fx[slot]);
    }
    uint32_t seed=p.seed^0x7f4a7c15u;for(auto&k:keys){seed^=uint32_t(k.slot*131+int(k.type));seed*=0x01000193u;}seed|=1u;
    auto &pool=a.preparedParams;
    if(keys.empty())pool.count=0;
    else if(!pool.count||a.preparedParamsSeed!=seed){
      a.preparedParamsSeed=seed;pool.count=0;
      const int each=std::max(1,Impl::ParamDraws/int(keys.size()));
      for(auto&k:keys)for(int d=0;d<each&&pool.count<Impl::ParamDraws;d++){
        Effect e{k.type,50};InsertSettings cfg=p.tracks[k.slot/2].inserts[k.slot%2];
        randomizeFxParameters(e,cfg,seed);boundInsertCost(e,cfg);
        pool.slot[pool.count]=uint8_t(k.slot);pool.type[pool.count]=k.type;pool.settings[pool.count]=cfg;pool.count++;
      }
    }
  }
  if(auditionStep&&auditionTrack>=0&&auditionTrack<Tracks)for(int slot=0;slot<2;slot++)a.prepareInsert(auditionTrack*2+slot,auditionStep->fx[slot].type);
  a.preparedValid=true;
  a.vault.want(p,auditionTrack,auditionStep);
  // Row variations: cook each varied (slot, variation) once into the pool, reusing a buffer
  // no message the audio may still read refers to. A full pool leaves a row as it is.
  Impl::VariantTable table{};
  {
    if(a.variantPool.capacity()<Impl::VariantPoolMax)a.variantPool.reserve(Impl::VariantPoolMax);
    const unsigned floor=a.liveFloor.load(std::memory_order_acquire);
    for(int tr=0;tr<Tracks;tr++){
      auto &refs=table[tr];int n=0;
      auto consider=[&](const Step &s){
        if(!s.variation||s.instrument>=Instruments||n>=Impl::VariantRefs)return;
        for(int k=0;k<n;k++)if(refs[k].slot==s.instrument&&refs[k].variation==s.variation)return;
        const auto &id=trackPatch(p,tr,s.instrument);
        if(id.engine>=SynthEngines||wholeEngine(id.engine))return;   // (another sound would be another machine)
        Impl::VariantBuffer *buffer=nullptr;
        const bool cooked=id.engine==MorphineEngine&&waves;
        for(auto &b:a.variantPool)if(b.valid&&b.engine==id.engine&&b.seed==id.seed&&b.variation==s.variation&&b.waves==cooked){buffer=&b;break;}
        if(!buffer){
          for(auto &b:a.variantPool)if(!b.valid||int(b.lastRef-floor)<0){buffer=&b;break;}
          if(!buffer&&a.variantPool.size()<Impl::VariantPoolMax){a.variantPool.emplace_back();a.variantPool.back().patch=std::make_unique<Impl::Patch>();buffer=&a.variantPool.back();}
          if(!buffer)return;
          int32_t parameters[ENG_NPAR]{};
          amalthea_patch_variant(id.engine,id.seed,s.variation,parameters);
          engines[id.engine]->cook(buffer->patch->fresh(engines[id.engine]->ck_size),parameters);
          buffer->engine=id.engine;buffer->seed=id.seed;buffer->variation=s.variation;buffer->waves=cooked;buffer->valid=true;
        }
        buffer->lastRef=h;
        refs[n++]={s.instrument,s.variation,buffer->patch.get()};
      };
      const auto &track=p.tracks[tr];
      for(int row=0;row<columnLength(track,1);row++)consider(track.steps[row]);
      if(auditionStep&&auditionTrack==tr)consider(*auditionStep);
      // SHUFFLE TONE: a few variations of each instrument the track plays (the track's own first).
      bool tone=false;for(int c=4;c<=5;c++)for(int row=0;row<columnLength(track,c);row++){const auto &m=cellModifier(track.steps[row],c);tone|=m.type==ModifierType::Shuffle&&m.depth[DepthTone]>0;}
      if(tone){
        std::array<uint8_t,Impl::ShuffleToneSlots> slots{};int used=0;
        auto add=[&](int slot){if(slot<0||slot>=Instruments||used>=Impl::ShuffleToneSlots)return;for(int k=0;k<used;k++)if(slots[k]==slot)return;slots[used++]=uint8_t(slot);};
        add(track.instrument);for(int row=0;row<columnLength(track,1);row++)add(track.steps[row].instrument);
        for(int k=0;k<used;k++)for(int v=0;v<ShuffleTones;v++){Step s;s.instrument=slots[k];s.variation=shuffleToneVariation(p,tr,slots[k],v);consider(s);}
      }
    }
  }
  auto &m=a.messages[h % a.messages.size()];
  m.project=p; m.playing=play; m.patches=a.prepared;m.random=a.preparedRandom;m.params=a.preparedParams;m.device=device?*device:DeviceSettings{};
  for(int slot=0;slot<Tracks*2;slot++){for(int kind=0;kind<PortedTypes;kind++)m.ported[slot][kind]=a.preparedPorted[slot][kind].get();m.space[slot]=a.preparedSpace[slot].get();}
  m.endAudition=endAudition;m.sync=sync;m.variants=table;m.seq=h;
  m.auditionTrack=auditionStep?auditionTrack:-1;if(auditionStep)m.auditionStep=*auditionStep;
  a.head.store(h + 1, std::memory_order_release);
  return true;
}
bool Audio::settled(int milliseconds) { return impl->vault.wait(milliseconds); }
bool Audio::stale() const { return impl && impl->wavesWanted && !impl->preparedWaves && morphineWaves() == MwReady; }
// PARLIAMENT: the sends of the frames tracks() last handed out (the TRACKER's master reads them at full level).
void Audio::hold(uint32_t mask) { if (made()) impl->hostHeld.store(mask, std::memory_order_relaxed); }
uint32_t Audio::struck() const { return made() ? impl->struckLive : 0; }
void Audio::trim(const float *gain) { if (made()) for (int t = 0; t < Tracks; ++t) impl->hostGain[size_t(t)] = gain[t]; }
void Audio::sends(float *delay, float *reverb, int frames) {
  if (!made()) return;
  auto &a = *impl;const int n = std::min(frames, a.netFrames);
  for (int i = 0; i < n; i++) { delay[i*2] += a.netSend[i][0]; delay[i*2+1] += a.netSend[i][1]; reverb[i*2] += a.netSend[i][2]; reverb[i*2+1] += a.netSend[i][3]; }
}
void Audio::sendLevels(float *delay, float *reverb) { if (!made()) { std::fill(delay, delay + Tracks, 0.f);std::fill(reverb, reverb + Tracks, 0.f);return; } for (int tr = 0; tr < Tracks; tr++) { delay[tr] = impl->currentMix[tr].delay; reverb[tr] = impl->currentMix[tr].reverb; } }
bool Audio::render(float *stereo, int frames, float *chans) {
  if (!made()) { std::fill(stereo, stereo + frames * 2, 0.f);return false; }
  impl->hostHeld.store(0, std::memory_order_relaxed);impl->hostGain.fill(1.f);
#if defined(__aarch64__)
  // Subnormal filter/reverb tails can stall Cortex-A53 audio. Scope FTZ to this
  // callback and restore the caller's floating-point mode afterwards.
  uint64_t previousFpcr;
  asm volatile("mrs %0, fpcr" : "=r"(previousFpcr));
  uint64_t realtimeFpcr=previousFpcr|(uint64_t(1)<<24);
  asm volatile("msr fpcr, %0" :: "r"(realtimeFpcr));
#endif
  auto &a = *impl;
  a.spreadPresent=speakerPresent();
  {uint8_t outs[Tracks];for(int tr=0;tr<Tracks;tr++)outs[tr]=a.project.tracks[tr].out;a.spreadOn=chans&&SpeakerTracks::spreads(outs,Tracks,a.spreadPresent);}
  const bool spreads=a.spreadOn;
  if(auto *net=a.lifeblood.load(std::memory_order_acquire)){
    // LIFEBLOOD: the network pulls the tracks (tracks()) as it renders, then the master follows it.
    for(int at=0;at<frames;at+=256){
      const int n=std::min(256,frames-at);float *out=stereo+at*2;
      a.netFrames=0;bool laned=false;if(spreads)laned=net->render(out,n,a.netLane,Tracks);else net->render(out,n);
      if(a.netFrames!=n){   // (the network took no tracks: they play dry)
        auto &lanes=a.netLane;a.networkTracks(lanes,n,stats);laned=spreads;
        for(int i=0;i<n*2;i++){float v=0;for(int tr=0;tr<Tracks;tr++)v+=lanes[tr][i];out[i]=v;}
      }
      a.afterNetwork(out,n,laned?a.netLane:nullptr,chans?chans+at*SpeakerChannels:nullptr);
      if(spreads&&!laned){   // (a network giving no lanes: its mix on 1-2)
        std::fill(chans+at*SpeakerChannels,chans+(at+n)*SpeakerChannels,0.f);
        for(int i=0;i<n;i++){chans[(at+i)*SpeakerChannels]=out[i*2];chans[(at+i)*SpeakerChannels+1]=out[i*2+1];}
      }
    }
  }else{
    a.networkBlock=false;
    for (int i = 0; i < frames; i++) {
      if (a.cursor == ENG_BLK)
        a.makeBlock(stats);
      stereo[2 * i] = a.block[2 * a.cursor];
      stereo[2 * i + 1] = a.block[2 * a.cursor + 1];
      if(spreads)std::copy(a.chanBlock+a.cursor*SpeakerChannels,a.chanBlock+(a.cursor+1)*SpeakerChannels,chans+i*SpeakerChannels);
      a.cursor++;
    }
  }
#if defined(__aarch64__)
  asm volatile("msr fpcr, %0" :: "r"(previousFpcr));
#endif
  return spreads;
}
void Audio::setRecorder(StudioRecorder *r) { recorder = r;if (impl) impl->recorder.store(r, std::memory_order_release); }
void Audio::setLifeblood(FxAudio *net) { if (impl) impl->lifeblood.store(net, std::memory_order_release); }
bool Audio::lifebloodOn() const { return made() && impl->lifeblood.load(std::memory_order_acquire) != nullptr; }
void Audio::tracks(float (*lanes)[512], int frames) { if (!made()) { for (int t = 0; t < Tracks; ++t) std::fill(lanes[t], lanes[t] + frames * 2, 0.f);return; } impl->networkTracks(lanes, frames, stats); }
void Audio::setMidi(MidiPort *p) { port = p;if (impl) impl->midiPort.store(p, std::memory_order_release); }
void writeWav(const std::string &path, const float *data, size_t n) {
  std::ofstream f(path, std::ios::binary);
  auto put = [&](uint32_t v, int count) {
    while (count--) {
      f.put(v & 255);
      v >>= 8;
    }
  };
  f.write("RIFF", 4);
  put(36 + n * 4, 4);
  f.write("WAVEfmt ", 8);
  put(16, 4);
  put(1, 2);
  put(2, 2);
  put(44100, 4);
  put(176400, 4);
  put(4, 2);
  put(16, 2);
  f.write("data", 4);
  put(n * 4, 4);
  for (size_t i = 0; i < n * 2; i++)
    put(uint16_t(int16_t(std::clamp(data[i], -1.f, 1.f) * 32767)), 2);
}
} // namespace amalthea
