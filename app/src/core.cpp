#include "core.hpp"
#include <random>
#include "granola.hpp"
#include "drumatic.hpp"
#include "studio.hpp"
#include "melody.hpp"
#include "fx_rack.hpp"
#include "walk.h"
#include "param_units.hpp"
#include "biofield_reverb.hpp"
#include "tracker_vault.hpp"
#include "tracker_morphine.hpp"
#include "morphine.hpp"
#include "vault_fizmo.hpp"
#include "vault_jd990.hpp"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <filesystem>
#include <map>
#include <fstream>
#include <sstream>
#include <unistd.h>
namespace amalthea {
// FIZMO, JD-990, ACXEL, GENDYN, STEAMPIPE or MORPHINE chosen for a track: what may keep it from sounding (nullptr: nothing)
static const char *wholeWord(const Project &p,int track,int slot){
  if(slot<0||slot>=Instruments)return nullptr;const int engine=trackPatch(p,track,slot).engine;
  if(engine==MorphineEngine)return morphineThere()?nullptr:"MORPHINE NEEDS ITS WAVES";
  if(!wholeEngine(engine))return nullptr;
  if(engine==FizmoEngine?!fizmoThere():engine==Jd990Engine&&!jd990There())return engine==FizmoEngine?"FIZMO NEEDS ITS TWO FILES":"JD-990 NEEDS ITS FOUR FILES";
  return trackerVaultInUse(p,track)>=TrackerVaultTracks?"WHOLE MACHINES: TWO TRACKS AT MOST":nullptr;
}
// A random INSTRUMENT, from a random number (core.hpp, DrawnInstruments)
static uint8_t drawnInstrument(uint32_t r){return uint8_t(morphineThere()?(r%=DrawnInstruments+1,r<uint32_t(DrawnInstruments)?r:uint32_t(MorphineEngine)):r%DrawnInstruments);}
bool trackAudible(const Project &p,int tr){
  if(p.tracks[tr].mute)return false;
  bool solo=false;for(const auto&t:p.tracks)solo|=t.solo;
  return !solo||p.tracks[tr].solo;
}
static void applyMusical(Project &project,const MusicalSettings &session,const PatternOverrides &o){
  int root=o.root==255?session.root:o.root;
  int delta=root-project.root;
  if(delta)for(auto&t:project.tracks)for(auto&s:t.steps)if(s.note>=0)s.note=std::clamp(int(s.note)+delta,0,119);
  project.bpm=o.bpm?o.bpm:session.bpm;
  project.root=root;
  project.scale=o.scale==255?session.scale:o.scale;
}
void Editor::applyMusicalSettings(){applyMusical(project,sessionDefaults,patternOverrides);}
std::array<bool,PatternRows> arpRows(const Track &t){
  std::array<bool,PatternRows> on{};const int length=std::clamp(columnLength(t,0),1,PatternRows);
  for(int r=0;r<PatternRows;r++)for(int c:{4,5}){
    const auto &m=cellModifier(t.steps[r],c);if(m.type!=ModifierType::Arp)continue;
    const int span=std::min(std::clamp<int>(m.arp[ArpSetLength],1,MaxNoteLength),length);
    for(int k=0;k<span;k++)on[size_t((r+k)%length)]=true;
  }
  return on;
}
const char *wifiKeyRow(int page,int row){
  static const char *rows[WifiKeyPages][WifiKeyRows]={
    {"1234567890","qwertyuiop","asdfghjkl-","zxcvbnm_.@"},
    {"1234567890","QWERTYUIOP","ASDFGHJKL-","ZXCVBNM_.@"},
    {"!\"#$%&'()*","+,-./:;<=>","?@[\\]^_`{|","}~"}};
  return rows[std::clamp(page,0,WifiKeyPages-1)][std::clamp(row,0,WifiKeyRows-1)];
}
const char *patternQuantizeName(int i){static const char *names[]={"LONGEST TRACK","SHORTEST TRACK"};return names[std::clamp(i,0,PatternQuantizeModes-1)];}
bool Editor::savePattern(int slot){
  if(slot<0||slot>=TrackerPatterns)return false;
  patterns[slot]={std::make_shared<Project>(project),patternOverrides,density};activePattern=slot;dirty=true;return true;
}
Project Editor::patternProject(int slot)const{
  Project p=*patterns[slot].state;applyMusical(p,sessionDefaults,patterns[slot].overrides);
  for(int t=0;t<Tracks;t++)p.trackReset[t]=project.trackReset[t]+1;
  return p;
}
bool Editor::loadPattern(int slot){
  if(slot<0||slot>=TrackerPatterns||!patterns[slot].state)return false;
  project=patternProject(slot);patternOverrides=patterns[slot].overrides;density=patterns[slot].density;
  cancelQueuedPattern();patternGeneration=++generationCounter;
  activePattern=slot;editing=false;undoStack.clear();redoStack.clear();projectEdits++;if(!parliamentMode)forgetUndo();row=std::min(row,columnLength(project.tracks[track],column)-1);dirty=true;return true;
}
bool Editor::queuePattern(int slot){
  if(slot<0||slot>=TrackerPatterns||!patterns[slot].state)return false;
  if(!playing)return loadPattern(slot);
  queuedPattern=slot;queuedProject=std::make_shared<Project>(patternProject(slot));
  queuedGeneration=++generationCounter;queueSubmitted=false;return true;
}
// The audio swapped the queued pattern in at the bar: the editor takes the very project it
// plays (its restart counters included), so the next message changes nothing audible.
void Editor::adoptQueuedPattern(){
  if(queuedPattern<0||!queuedProject)return;
  int slot=queuedPattern;
  project=*queuedProject;patternOverrides=patterns[slot].overrides;density=patterns[slot].density;
  applyMusicalSettings();   // (session settings changed while it waited)
  patternGeneration=queuedGeneration;cancelQueuedPattern();
  activePattern=slot;editing=false;undoStack.clear();redoStack.clear();projectEdits++;if(!parliamentMode)forgetUndo();row=std::min(row,columnLength(project.tracks[track],column)-1);dirty=true;
}
void Editor::rollScaleAndRoot(){
  checkpoint();uint32_t seed=freshSeed()|1u;
  int scale=sessionDefaults.scale,root=sessionDefaults.root;
  // A different scale and root each roll; CHROMATIC (0) is no scale, so it is never drawn.
  while(scale==sessionDefaults.scale)scale=1+int(randomNext(seed)%uint32_t(Scales-1));
  while(root==sessionDefaults.root)root=int(randomNext(seed)%12u);
  sessionDefaults.scale=uint8_t(scale);sessionDefaults.root=uint8_t(root);applyMusicalSettings();dirty=true;
  notice=std::string(scaleName(scale));noticeDetail="ROOT "+noteName(60+root).substr(0,2);
  noticeMs=1400;noticeDetailSerial=++noticeSerial;
}
static std::atomic<uint64_t> pressSeed{0};
void pressMomentsFrom(uint64_t seed) { pressSeed = seed; }
uint64_t pressMoment() {
  if (!pressSeed.load(std::memory_order_relaxed)) return uint64_t(std::chrono::steady_clock::now().time_since_epoch().count());
  uint64_t z = pressSeed.fetch_add(0x9e3779b97f4a7c15ull) + 0x9e3779b97f4a7c15ull;
  z = (z ^ z >> 30) * 0xbf58476d1ce4e5b9ull;z = (z ^ z >> 27) * 0x94d049bb133111ebull;return z ^ z >> 31;
}
uint32_t chanceSeed() { return pressSeed.load(std::memory_order_relaxed) ? uint32_t(pressMoment()) : std::random_device{}(); }
uint32_t randomNext(uint32_t &s) {
  s ^= s << 13;
  s ^= s >> 17;
  s ^= s << 5;
  return s;
}
int columnLength(const Track&t,int c){return t.columns[c].length?t.columns[c].length:t.length;}
int columnClock(const Track&t,int c){return t.columns[c].clock==255?t.clock:t.columns[c].clock;}
int columnDirection(const Track&t,int c){return t.columns[c].direction==255?t.direction:t.columns[c].direction;}
int trackDisplayLength(const Track&t){int length=1;for(int c=0;c<Columns;c++)length=std::max(length,columnLength(t,c));return length;}
const char *columnName(int c){static const char *names[]={"NOTE","INSTRUMENT","FX 1","FX 2","MODIFIER 1","MODIFIER 2"};return names[c];}
int effectiveInstrument(const Track &t,const Step &s) { return s.instrument==NoInstrument?t.instrument:s.instrument; }
double clockRate(int i) { static const double rates[]={.125,.25,.5,1,2,4};return rates[i]; }
const char *clockName(int i) { static const char *names[]={"1/8","1/4","1/2","1X","2X","4X"};return names[i]; }
int noteParameterDefault(const Track&t,int parameter){
 switch(parameter){case NotePan:return (t.pan+100)/2;case NoteVolume:return DefaultTrackLevel;case NoteDelay:return t.delaySend;case NoteReverb:return t.reverbSend;default:return t.macroSend[parameter-NoteAbrasion];}
}
const char *noteParameterName(int p){static const std::array<const char*,NoteParameters> names={"PAN","VOLUME","DELAY SEND","REVERB SEND","ABRASION SEND","CORROSION SEND","MODULATION SEND"};return names[p];}
Project Editor::previewProject() const {auto p=project;if(externalBpm>0)p.bpm=uint16_t(externalBpm);if(editing&&page==Page::Pattern){p.tracks[track].steps[row]=pending;if(pendingInsertSet&&(column==2||column==3))p.tracks[track].inserts[column-2]=pendingInsert;}return p;}
void Editor::randomizePendingEffect(){
  auto &t=project.tracks[track];int slot=column-2;
  std::vector<FxType> types;for(auto type:selectableEffects())if(type!=FxType::None&&device.insertEnabled(type))types.push_back(type);
  // A new draw is always a different effect from the one the row holds now.
  if(types.size()>1)types.erase(std::remove(types.begin(),types.end(),pending.fx[slot].type),types.end());
  if(types.empty())return;
  Effect f{types[randomNext(eventRandomSeed)%types.size()],0,pending.fx[slot].length};
  InsertSettings cfg=pendingInsertSet?pendingInsert:t.inserts[slot];
  randomizeFxParameters(f,cfg,eventRandomSeed);
  // The slot's deeper parameters are shared by every row of this column that uses the
  // same effect: they are drawn only when no other row uses it, so nothing else changes.
  bool shared=false;for(int r=0;r<columnLength(t,column);r++)if(r!=row&&t.steps[r].fx[slot].type==f.type)shared=true;
  if(!shared){pendingInsert=cfg;pendingInsertSet=true;}
  pending.fx[slot]=f;eventRandomized=true;
  effectBanner=true;++effectAnnouncement;
  notice=std::string("RANDOM ")+fxName(f.type)+(shared?" - SHARED SETTINGS KEPT":"");++noticeSerial;
}
void Editor::randomizePendingParameters(){
  // Hold X while editing an FX row: new parameters for the effect it already has.
  // Its DRY/WET MIX and LENGTH stay; an effect without deeper parameters gets a new mix.
  auto &t=project.tracks[track];int slot=column-2;auto &f=pending.fx[slot];
  if(f.type==FxType::None){randomizePendingEffect();return;}   // nothing chosen yet: draw one
  if(f.type==FxType::Random){say("RANDOM DRAWS ITS OWN PARAMETERS");++noticeSerial;return;}
  InsertSettings cfg=pendingInsertSet?pendingInsert:t.inserts[slot];
  Effect drawn=f;randomizeFxParameters(drawn,cfg,eventRandomSeed);
  bool deep=insertParameterCount(f.type,0,cfg)>1;
  if(!deep)f.value=drawn.value;
  else {pendingInsert=cfg;pendingInsertSet=true;}
  int shared=0;for(int r=0;r<columnLength(t,column);r++)if(r!=row&&t.steps[r].fx[slot].type==f.type)shared++;
  eventRandomized=true;
  say(std::string(fxName(f.type))+(deep?" PARAMETERS RANDOMIZED":" MIX RANDOMIZED")+(deep&&shared?" - ALSO ON "+std::to_string(shared)+(shared==1?" ROW":" ROWS"):""));
  ++noticeSerial;requestAudition();
}
// Notes sound only from the NOTE column, and only for a row that holds a note
// (a blank row being edited holds the C4 it starts on).
int Editor::modifierBaseNote() const {
  const auto &t=project.tracks[track];
  if(pending.note>=0)return pending.note;
  int n=columnLength(t,0);
  for(int k=1;k<=n;k++){int r=((row-k)%n+n)%n;if(t.steps[r].note>=0)return t.steps[r].note;}
  return -1;
}
// The MOD column auditions the note its OFFSET produces, so a change can be heard in context.
void Editor::requestAudition(){auditionRoot=false;if((column==0&&pending.note>=0)||(modColumn(column)&&modifierBaseNote()>=0))++auditionSerial;}
Step Editor::previewStep() const {
  if(auditionRoot){Step s{};s.note=60+project.root%12;s.instrument=project.tracks[track].instrument;return s;}   // C4 = 60
  auto s=pending;if(column!=0&&s.note<0)s.note=60;
  if(modColumn(column)){s.modifier=cellModifier(pending,column);s.modifier2={};   // (the audition plays the edited MOD cell alone)
    int base=modifierBaseNote();s.note=base<0?-1:std::clamp(base+(s.modifier.type==ModifierType::Offset||s.modifier.type==ModifierType::Transpose?int(s.modifier.semitones):0),0,119);}
  return s;}
TrackMix resolveTrackMix(const Track &t,const Step &s) {
  TrackMix m{t.level/100.f,t.pan/100.f,t.delaySend/100.f,t.reverbSend/100.f};
  for(int i=0;i<3;i++)m.macro[i]=t.macroSend[i]*.01f;
  for(auto f:s.fx) {
    if(f.type==FxType::Volume)m.level=f.value/100.f*t.level/float(DefaultTrackLevel);
    if(f.type==FxType::Pan)m.pan=f.value/50.f-1;
    if(f.type==FxType::Delay)m.delay=f.value/100.f;
    if(f.type==FxType::Reverb)m.reverb=f.value/100.f;
    if(f.type>=FxType::Abrasion&&f.type<=FxType::Modulation)m.macro[int(f.type)-int(FxType::Abrasion)]=f.value*.01f;
  }
  if(s.locks[NotePan]!=Inherit)m.pan=s.locks[NotePan]/50.f-1;
  if(s.locks[NoteVolume]!=Inherit)m.level=s.locks[NoteVolume]*.01f*t.level/float(DefaultTrackLevel);
  if(s.locks[NoteDelay]!=Inherit)m.delay=s.locks[NoteDelay]*.01f;
  if(s.locks[NoteReverb]!=Inherit)m.reverb=s.locks[NoteReverb]*.01f;
  for(int i=0;i<3;i++)if(s.locks[NoteAbrasion+i]!=Inherit)m.macro[i]=s.locks[NoteAbrasion+i]*.01f;
  return m;
}
std::array<MacroSettings,3> effectiveMacros(const Project&p,int track){auto s=p.master.macros;for(int i=0;i<3;i++)if(p.tracks[track].macroOverride&(1<<i))s[i]=p.tracks[track].macros[i];return s;}
const std::vector<FxType>&selectableEffects(){static const std::vector<FxType> list={FxType::None,FxType::Wavefold,FxType::Fuzz,FxType::Rectify,FxType::Tremolo,FxType::Stutter,FxType::Clouds,FxType::AmpSim,FxType::Biztortion,FxType::Rotor,FxType::Space,FxType::Filter,FxType::QDelay,FxType::ChowMatrix,FxType::CrushClone,FxType::Frequalizer,FxType::Rings,FxType::Fracture2,FxType::CrazyIvan,FxType::Bitmurderer,FxType::LoFi,FxType::Flanger,FxType::Phaser,
  FxType::Oops,FxType::BufferOverride,FxType::Livecut,FxType::SupaTrigga,FxType::BeatRepeat,FxType::TimeShaper,FxType::Jumblr,FxType::Scrubby,FxType::Glitchlets,FxType::Skidder,
  FxType::Choppr,FxType::GateShaper,FxType::TremoSquare,FxType::Beads,FxType::Softcut,FxType::Transverb,FxType::GlitchShifter,FxType::PitchNasty,FxType::Amalgam,FxType::Geometer,FxType::MultiBandDistortion,FxType::Disintegrate,FxType::BitGlitter,FxType::Pafnuty,
  FxType::Cyanide,FxType::Polarizer,FxType::Angr,FxType::Warps,FxType::FreqShifter,FxType::BrokenFft,FxType::Treemonster,FxType::RingMod,FxType::Combulator,FxType::Resonator,FxType::Vocoder,FxType::Smr,FxType::RezSynth,FxType::TalkBox,FxType::MdaVocoder,FxType::RePsycho,
  FxType::Random};return list;}
const InstrumentPatch &trackPatch(const Project&p,int track,int slot){return p.localPatchMask[track]&(1u<<slot)?p.trackPatches[track][slot]:p.patches[slot];}
InstrumentPatch &editTrackPatch(Project&p,int track,int slot){if(!(p.localPatchMask[track]&(1u<<slot))){p.trackPatches[track][slot]=p.patches[slot];p.localPatchMask[track]|=1u<<slot;}return p.trackPatches[track][slot];}
const char *instrumentName(int i) {
  static const char *n[] = {"VAP", "PERC", "CHIP", "FIBER", "HIVE", "OP4", "ANIMA", "RUSSOLO", "BAY AREA", "RESURGENT", "CALIGULA", "FM DRUM", "OBRADOR", "RINGS", "PLAITS", "FIZMO", "JD-990", "MORPHINE", "ACXEL", "GENDYN", "STEAMPIPE"};
  return n[std::clamp(i, 0, SynthEngines-1)];
}
std::string noteName(int n) {
  if (n == -3)
    return "TIE";
  if (n == -1)
    return "---";
  if (n == -2)
    return "OFF";
  static const char *ns[] = {"C-", "C#", "D-", "D#", "E-", "F-",
                             "F#", "G-", "G#", "A-", "A#", "B-"};
  return std::string(ns[n % 12]) + std::to_string(n / 12 - 1);
}
const char *fxName(FxType type) {
  if(auto*n=nativeInfo(type))return n->name;
  static const char *names[] = {
      "NONE",      "REVERB SEND", "DELAY SEND",  "DISTORTION", "SATURATION",
      "OVERDRIVE", "BITCRUSH",    "RATE REDUCE", "WAVEFOLD",   "FUZZ",
      "RECTIFY",   "DIODE",       "RAT DRIVE",   "LOWPASS",    "HIGHPASS",
      "TREMOLO",   "STUTTER",     "PAN",         "LEVEL", "CLOUDS GRANULAR", "AMP SIMULATOR", "BIZTORTION", "ROTOR", "CLOUDSEED SPACE", "ABRASION SEND", "CORROSION SEND", "MODULATION SEND", "MULTIMODE FILTER", "QDELAY", "CHOWMATRIX", "CRUSHCLONE", "FREQUALIZER", "RINGS", "FRACTURE 2", "CRAZY IVAN", "BITMURDERER", "LO-FI", "RANDOM", "FLANGER", "PHASER"};
  return names[std::clamp(int(type), 0, int(FxType::Count) - 1)];
}
std::string fxText(Effect e) {
  if (e.type == FxType::None)
    return "-----";
  static const char *codes[] = {"--", "RV", "DL", "DS", "SA", "OD", "BC",
                                "SR", "WF", "FZ", "RX", "DI", "RT", "LP",
                                "HP", "TM", "ST", "PN", "VL", "CL", "AM", "BZ", "RO", "CS", "AB", "CR", "MD", "MF", "QD", "CM", "CC", "FQ", "RG", "FR", "CI", "BM", "LF", "RN", "FL", "PH"};
  char b[16];
  auto*native=nativeInfo(e.type);
  snprintf(b, sizeof b, "%s%03d", native?native->code:codes[std::min<int>(int(e.type),int(std::size(codes))-1)], e.value);
  return b;
}
std::string conditionText(Condition c) {
  char b[16];
  snprintf(b, sizeof b, "%02d:%02d", c.occurrence, c.every);
  return b;
}
const char *randomTargetName(int t){
  if(t>=TargetLock&&t<RandomTargets)return noteParameterName(t-TargetLock);
  return t==TargetAny?"ANY":t==TargetNote?"NOTE":t==TargetLength?"LENGTH":"---";
}
// The values a target field may take: the first ANY or a parameter, the others none or a
// parameter; a parameter another target already holds is skipped.
static std::vector<uint8_t> targetChoices(const Modifier &m,int field){
  std::vector<uint8_t> c;
  for(int t=field==0?TargetAny:TargetNone;t<RandomTargets;t++){
    if(field>0&&t==TargetAny)continue;
    bool taken=false;if(t>=TargetNote)for(int i=0;i<ModifierTargets;i++)taken|=i!=field&&m.targets[i]==t;
    if(!taken)c.push_back(uint8_t(t));
  }
  return c;
}
static void setTarget(Modifier &m,int field,uint8_t value){
  m.targets[field]=value;
  if(field==0&&value==TargetAny)for(int i=1;i<ModifierTargets;i++)m.targets[i]=TargetNone;
}
void applyRandomModifier(const Modifier &m,Step &s,int &note,const Project &p,uint32_t &seed){
  if(m.type!=ModifierType::Random)return;
  if(!seed)seed=1;
  auto draw=[&](int target){
    if(target==TargetNote){
      // A note of the session scale and root note, within an octave of the row's note.
      std::array<int,25> choices{};int count=0;
      for(int n=std::max(0,note-12);n<=std::min(119,note+12);n++)if(scaleNote(60+n%12,p)==60+n%12)choices[count++]=n;
      if(count)note=choices[randomNext(seed)%count];
    }else if(target==TargetLength){static const uint8_t lengths[]={1,1,1,2,2,2,3,3,4,4,6,8,12,16};s.length=lengths[randomNext(seed)%14];}
    else if(target>=TargetLock&&target<RandomTargets){int k=target-TargetLock;s.locks[k]=uint8_t(k==NoteVolume?10+randomNext(seed)%91:randomNext(seed)%101);}
  };
  if(m.targets[0]==TargetAny)draw(TargetNote+int(randomNext(seed)%uint32_t(RandomTargets-TargetNote)));
  else for(auto t:m.targets)draw(t);
}
const char *shuffleRecipeName(int r){
  static const char *names[ShuffleRecipes]={"ANY","AS WRITTEN","REPEAT","HALF TIME","DOUBLE","REVERSE","CHOP","ROLL","TRADE"};
  return r>=0&&r<ShuffleRecipes?names[r]:"---";
}
const char *shuffleDepthName(int d){
  static const char *names[DepthLock]={"RATCHET","FLAM","GAP","LENGTH","NOTE","TONE"};
  return d>=0&&d<DepthLock?names[d]:d<ShuffleDepths?noteParameterName(d-DepthLock):"---";
}
std::vector<int> shuffleTabDepths(int tab){
  if(tab==0)return {DepthRatchet,DepthFlam,DepthGap,DepthLength};
  if(tab==1)return {DepthNote,DepthTone,DepthLock+NoteVolume,DepthLock+NotePan};
  return {DepthLock+NoteDelay,DepthLock+NoteReverb,DepthLock+NoteAbrasion,DepthLock+NoteCorrosion,DepthLock+NoteModulation};
}
const char *shuffleTabName(int tab){static const char *names[ShuffleTabs]={"RHYTHM","TONE","SENDS"};return tab>=0&&tab<ShuffleTabs?names[tab]:"";}
uint32_t shuffleToneVariation(const Project &p,int track,int slot,int k){
  // Never 0 (the patch as it is); fixed by the session's seed, so a tone sounds the same each time.
  uint32_t h=p.seed^(0x5f356495u*uint32_t(track+1))^(0x2c1b3c6du*uint32_t(slot+1))^(0x297a2d39u*uint32_t(k+1));
  h^=h>>15;h*=0x2c1b3c6du;h^=h>>12;h*=0x297a2d39u;h^=h>>15;
  return h?h:1;
}
int shuffleSource(int recipe,int k,int window,const std::array<uint8_t,4> &chop){
  window=std::max(1,window);
  switch(recipe){
    case RecipeRepeat:return k%window;
    case RecipeHalf:return k/2;
    case RecipeDouble:return 2*k;
    case RecipeReverse:return k-k%window+(window-k%window)%window;   // (each window: 0 3 2 1)
    case RecipeChop:return k-k%16+chop[(k%16)/4]*4+k%4;
    default:return k;
  }
}
ShuffleHit applyShuffleVariation(const Modifier &m,int recipe,int k,Step &s,int &note,const Track &t,const Project &p,uint32_t &seed){
  ShuffleHit hit;
  if(!seed)seed=1;
  auto roll=[&](int depth){return depth>0&&int(randomNext(seed)%100)<depth;};
  const auto &d=m.depth;
  // GAP: a silent step -- never the one the shuffle starts on, so a fill keeps its downbeat.
  if(k>0&&roll(d[DepthGap])){hit.play=false;return hit;}
  // RATCHET: 2 .. 4 strikes in the step (more, and more often, the deeper; ROLL doubles the chance).
  int ratchet=std::min(100,d[DepthRatchet]*(recipe==RecipeRoll?2:1)+(recipe==RecipeRoll?20:0));
  if(roll(ratchet))hit.hits=2+int(randomNext(seed)%uint32_t(1+std::min(2,d[DepthRatchet]/40+(recipe==RecipeRoll))));
  else if(roll(d[DepthFlam]))hit.flam=true;
  if(roll(d[DepthLength])){static const uint8_t lengths[]={1,1,1,2,2,3,4,6,8};int n=1+d[DepthLength]*8/100;s.length=lengths[randomNext(seed)%uint32_t(std::min(9,n+1))];}
  if(roll(d[DepthNote])){
    if(randomNext(seed)%2)note=std::clamp(note+(randomNext(seed)%2?12:-12),0,119);   // an octave leap
    else{
      // A note of the session scale, the deeper the further (up to a fifth either way).
      int range=std::max(1,d[DepthNote]*7/100);std::array<int,15> choices{};int count=0;
      for(int n=std::max(0,note-range);n<=std::min(119,note+range);n++)if(n!=note&&scaleNote(60+n%12,p)==60+n%12)choices[count++]=n;
      if(count)note=choices[randomNext(seed)%count];
    }
  }
  if(roll(d[DepthTone]))hit.tone=int(randomNext(seed)%ShuffleTones);
  for(int q=0;q<NoteParameters;q++){
    int depth=d[DepthLock+q];if(!roll(depth))continue;
    int base=s.locks[q]!=Inherit?s.locks[q]:noteParameterDefault(t,q),v;
    if(q==NotePan)v=base+int(randomNext(seed)%uint32_t(depth+1))-depth/2;          // around the step's place
    else if(q==NoteVolume)v=k%4==0?base:base-int(randomNext(seed)%uint32_t(depth*7/10+1));   // accents on the beat, softer between
    else v=base+int(randomNext(seed)%uint32_t(depth+1));                           // send throws
    s.locks[q]=uint8_t(std::clamp(v,0,100));
  }
  return hit;
}
// --- CHORD and ARP --------------------------------------------------------------
namespace {
struct FormShape { const char *name,*abbreviation;int8_t steps[3],semitones[3]; };
const FormShape forms[ChordForms]={
  {"TRIAD","TRI",{0,2,4},{0,4,7}},{"INV 1","IN1",{2,4,7},{4,7,12}},{"INV 2","IN2",{-3,0,2},{-5,0,4}},
  {"OPEN","OPN",{0,4,9},{0,7,16}},{"OPEN INV 1","OP1",{2,7,11},{4,12,19}},{"OPEN INV 2","OP2",{-3,2,7},{-5,4,12}},
  {"SUS2","SU2",{0,1,4},{0,2,7}},{"SUS4","SU4",{0,3,4},{0,5,7}},{"FOURTHS","4TH",{0,3,6},{0,5,10}},
  {"FIFTHS","5TH",{0,4,8},{0,7,14}},{"POWER","PWR",{0,4,7},{0,7,12}},{"CLUSTER","CLU",{0,1,2},{0,1,2}},
  {"LOW ROOT","LOW",{-7,0,4},{-12,0,7}}};
// A note moved so many steps along the session scale (from the scale note at or below it).
int scaleStep(int note,int steps,const Project &p){
  int n=scaleNote(note,p);const uint16_t mask=scaleMask(p.scale);
  auto in=[&](int x){return (mask>>(((x-p.root)%12+12)%12))&1;};
  for(;steps>0;steps--)do n++;while(!in(n)&&n<200);
  for(;steps<0;steps++)do n--;while(!in(n)&&n>-80);
  return n;
}
}
const char *chordFormName(int f){return f>=0&&f<ChordForms?forms[f].name:"---";}
const char *chordFormAbbreviation(int f){return f>=0&&f<ChordForms?forms[f].abbreviation:"---";}
const char *chordDegreeName(int d){static const char *n[ChordDegrees]={"I","II","III","IV","V","VI","VII"};return d>=0&&d<ChordDegrees?n[d]:"I";}
std::array<int,3> chordNotes(int note,int form,int degree,const Project &p){
  const auto &f=forms[std::clamp(form,0,ChordForms-1)];std::array<int,3> out{};
  degree=std::clamp(degree,0,ChordDegrees-1);
  if(scaleMask(p.scale)==0xfff){   // CHROMATIC: a major triad's shapes, its degrees the major scale's
    static const int major[ChordDegrees]={0,2,4,5,7,9,11};
    for(int i=0;i<3;i++)out[i]=std::clamp(note+major[degree]+f.semitones[i],0,119);
  }else{
    int root=scaleStep(note,degree,p);
    for(int i=0;i<3;i++)out[i]=std::clamp(scaleStep(root,f.steps[i],p),0,119);
  }
  return out;
}
const char *arpModeName(int m){static const char *n[ArpModes]={"UP","DOWN","UP DOWN","DOWN UP","UP DOWN +","RANDOM","WALK","CONVERGE","DIVERGE","PINKY","THUMB","SKIP","STUTTER"};return m>=0&&m<ArpModes?n[m]:"---";}
const char *arpRateName(int r){static const char *n[ArpRates]={"1/4","1/3","1/2","2/3","1X","3/2","2X","3X","4X"};return r>=0&&r<ArpRates?n[r]:"---";}
double arpRate(int r){static const double v[ArpRates]={.25,1./3,.5,2./3,1,1.5,2,3,4};return v[std::clamp(r,0,ArpRates-1)];}
const char *arpSettingName(int k){static const char *n[ArpSettings]={"RATE","LENGTH","RANGE","GATE","FORM","DENSITY","OCT RND","BASS"};return k>=0&&k<ArpSettings?n[k]:"---";}
int arpSettingMin(int k){static const int v[ArpSettings]={0,1,1,10,0,5,0,0};return v[std::clamp(k,0,ArpSettings-1)];}
int arpSettingMax(int k){static const int v[ArpSettings]={ArpRates-1,MaxNoteLength,4,100,ChordForms,100,100,8};return v[std::clamp(k,0,ArpSettings-1)];}
std::string arpSettingText(int k,int v){
  switch(k){
    case ArpSetRate:return arpRateName(v);
    case ArpSetLength:return std::to_string(v)+(v==1?" STEP":" STEPS");
    case ArpSetRange:return std::to_string(v)+(v==1?" OCT":" OCTS");
    case ArpSetForm:return v==0?"NOTE":chordFormName(v-1);
    case ArpSetBass:return v==0?"OFF":"EVERY "+std::to_string(v);
    case ArpSetOctave:return v?std::to_string(v)+"%":"OFF";
    default:return std::to_string(v)+"%";
  }
}
std::vector<int> arpTabSettings(int tab){if(tab==0)return {ArpSetRate,ArpSetLength,ArpSetRange,ArpSetGate};return {ArpSetForm,ArpSetDensity,ArpSetOctave,ArpSetBass};}
const char *arpTabName(int tab){return tab==0?"ARP":"NOTES";}
int arpPool(int note,const std::array<uint8_t,ArpSettings> &a,const Project &p,std::array<int,MaxArpNotes> &pool){
  std::array<int,3> base{{note,note,note}};int n=1;
  if(a[ArpSetForm]>0){base=chordNotes(note,a[ArpSetForm]-1,0,p);n=3;}
  int size=0;
  for(int o=0;o<std::clamp<int>(a[ArpSetRange],1,4);o++)for(int i=0;i<n;i++)if(base[i]+12*o<=119&&size<MaxArpNotes)pool[size++]=base[i]+12*o;
  std::sort(pool.begin(),pool.begin()+size);size=int(std::unique(pool.begin(),pool.begin()+size)-pool.begin());
  if(!size)pool[size++]=std::clamp(note,0,119);
  return size;
}
int arpIndex(int mode,int n,int size,int previous,uint32_t &seed){
  if(size<=1)return 0;
  if(!seed)seed=1;
  const int k=n%size;
  auto converge=[&](int i){return i%2==0?i/2:size-1-i/2;};
  switch(mode){
    case ArpDown:return size-1-k;
    case ArpUpDown:case ArpDownUp:{int period=2*size-2,i=n%period,up=i<size?i:period-i;return mode==ArpUpDown?up:size-1-up;}
    case ArpUpDownInclusive:{int i=n%(2*size);return i<size?i:2*size-1-i;}
    case ArpRandom:{   // (never the same note twice running)
      if(previous<0||previous>=size)return int(randomNext(seed)%uint32_t(size));
      int i=int(randomNext(seed)%uint32_t(size-1));return i>=previous?i+1:i;}
    case ArpWalk:{if(previous<0)return 0;int step=randomNext(seed)%2?1:-1;int i=previous+step;return i<0?1:i>=size?size-2:i;}
    case ArpConverge:return converge(k);
    case ArpDiverge:return converge(size-1-k);
    case ArpPinky:return n%2?size-1:(n/2)%(size-1);
    case ArpThumb:return n%2?0:1+(n/2)%(size-1);
    case ArpSkip:return (n/2+(n%2?2:0))%size;
    case ArpStutter:return (n/2)%size;
    default:return k;
  }
}
std::string modifierText(Modifier m) {
  if(m.type==ModifierType::Chord)return chordFormAbbreviation(m.form);
  if(m.type==ModifierType::Arp)return "ARP";
  if(m.type==ModifierType::None)return "---";
  if(m.type==ModifierType::Random)return "RND";
  if(m.type==ModifierType::Shuffle)return "SHF";
  char b[16];
  if(m.type==ModifierType::Transpose)snprintf(b, sizeof b, "T%+d", m.semitones);
  else snprintf(b, sizeof b, "%+03d", m.semitones);
  return b;
}
bool conditionMatches(Condition c, uint64_t cycle) {
  return c.every >= 1 && c.occurrence >= 1 && c.occurrence <= c.every &&
         cycle % c.every == c.occurrence - 1;
}
// REPEATS r (2 or more) on OCCURRENCE o of EVERY n: blocks of n + r cycles; the cell waits for its
// occurrence, plays r cycles in a row, then rests n full cycles before the next group (1:3, r 2:
// on on off off off). REPEATS 1 is the plain condition.
bool modifierMet(const Step &s,int column,uint64_t cycle){
  const auto &m=cellModifier(s,column);const Condition c=eventCondition(s,column);
  const int repeats=repeatingModifier(m.type)?std::clamp(int(m.repeats),1,MaxRepeats):1;
  if(repeats==1)return conditionMatches(c,cycle);
  if(c.every<1||c.occurrence<1||c.occurrence>c.every)return false;
  const uint64_t at=cycle%uint64_t(c.every+repeats),first=uint64_t(c.occurrence-1);
  return at>=first&&at<first+uint64_t(repeats);
}
Condition cycleCondition(int index){
  index=std::clamp(index,0,CycleConditions-1);
  for(int every=1;every<=8;every++)for(int occurrence=1;occurrence<=every;occurrence++)
    if(index--==0)return {uint8_t(occurrence),uint8_t(every)};
  return {};
}
int cycleConditionIndex(Condition c){
  for(int i=0;i<CycleConditions;i++){auto candidate=cycleCondition(i);if(candidate.every==c.every&&candidate.occurrence==c.occurrence)return i;}
  return 0; // Older saved periods remain playable until explicitly edited.
}
Condition &eventCondition(Step&s,int column){return column?s.eventConditions[column-1]:s.condition;}
Condition eventCondition(const Step&s,int column){return column?s.eventConditions[column-1]:s.condition;}
Condition &parameterCondition(Step&s,int column,int tab){
  if(column==0)return tab<=0?s.condition:tab==1?s.lengthCondition:s.lockConditions[std::min(tab-2,NoteParameters-1)];
  if(column==2||column==3){auto &f=s.fx[column-2];if(tab==1)return f.lengthCondition;if(tab==2)return f.randomCondition;if(tab==3)return f.lfoCondition;}
  return eventCondition(s,column);
}
Condition parameterCondition(const Step&s,int column,int tab){return parameterCondition(const_cast<Step&>(s),column,tab);}
Effect playedEffect(const Step&s,int slot,uint64_t cycle){
  if(!conditionMatches(eventCondition(s,slot+2),cycle))return {};
  Effect f=s.fx[slot];
  if(!conditionMatches(f.lengthCondition,cycle))f.length=1;
  if(!conditionMatches(f.randomCondition,cycle))f.random=false;
  if(!conditionMatches(f.lfoCondition,cycle))f.lfo.shape=LfoOff;
  return f;
}
int triggeredNote(const Step&s,uint64_t cycle,int transpose){
  if(s.note<0)return s.note;
  if(!conditionMatches(s.condition,cycle))return -1;
  int offset=0;   // (both MOD columns' OFFSETs add up)
  for(int c=4;c<=5;c++){const auto &m=cellModifier(s,c);if(m.type==ModifierType::Offset&&modifierMet(s,c,cycle))offset+=m.semitones;}
  return std::clamp(int(s.note)+transpose+offset,0,119);
}
const char *masterName(int i) {
  static const char *names[] = {"ABRASION", "LEGACY", "LEGACY", "CORROSION", "LEGACY", "MODULATION", "LEGACY", "COMPRESSOR", "DELAY", "REVERB", "OUTPUT LEVEL"};
  return names[std::clamp(i,0,MasterModules-1)];
}
// Scales after Tonitor (M-VAVE FM-1) and Bigorna, plus further modes and world scales.
// The first seven keep their numbers (stored in sessions); new ones are appended.
namespace {
constexpr uint16_t degrees(std::initializer_list<int> d){uint16_t m=0;for(int v:d)m=uint16_t(m|(1<<v));return m;}
struct ScaleDef { const char *name; uint16_t mask; };
constexpr ScaleDef ScaleTable[Scales] = {
  {"CHROMATIC",degrees({0,1,2,3,4,5,6,7,8,9,10,11})},
  {"DORIAN",degrees({0,2,3,5,7,9,10})},
  {"MINOR",degrees({0,2,3,5,7,8,10})},
  {"MAJOR",degrees({0,2,4,5,7,9,11})},
  {"PHRYGIAN",degrees({0,1,3,5,7,8,10})},
  {"MINOR PENTATONIC",degrees({0,3,5,7,10})},
  {"HARMONIC MINOR",degrees({0,2,3,5,7,8,11})},
  {"MELODIC MINOR",degrees({0,2,3,5,7,9,11})},
  {"LYDIAN",degrees({0,2,4,6,7,9,11})},
  {"MIXOLYDIAN",degrees({0,2,4,5,7,9,10})},
  {"LOCRIAN",degrees({0,1,3,5,6,8,10})},
  {"MAJOR PENTATONIC",degrees({0,2,4,7,9})},
  {"BLUES",degrees({0,3,5,6,7,10})},
  {"MAJOR BLUES",degrees({0,2,3,4,7,9})},
  {"WHOLE TONE",degrees({0,2,4,6,8,10})},
  {"HUNGARIAN MINOR",degrees({0,2,3,6,7,8,11})},
  {"HUNGARIAN MAJOR",degrees({0,3,4,6,7,9,10})},
  {"DOUBLE HARMONIC",degrees({0,1,4,5,7,8,11})},
  {"PHRYGIAN DOMINANT",degrees({0,1,4,5,7,8,10})},
  {"LYDIAN DOMINANT",degrees({0,2,4,6,7,9,10})},
  {"ALTERED",degrees({0,1,3,4,6,8,10})},
  {"NEAPOLITAN MINOR",degrees({0,1,3,5,7,8,11})},
  {"NEAPOLITAN MAJOR",degrees({0,1,3,5,7,9,11})},
  {"PERSIAN",degrees({0,1,4,5,6,8,11})},
  {"ENIGMATIC",degrees({0,1,4,6,8,10,11})},
  {"PROMETHEUS",degrees({0,2,4,6,9,10})},
  {"AUGMENTED",degrees({0,3,4,7,8,11})},
  {"OCTATONIC H-W",degrees({0,1,3,4,6,7,9,10})},
  {"OCTATONIC W-H",degrees({0,2,3,5,6,8,9,11})},
  {"BEBOP DOMINANT",degrees({0,2,4,5,7,9,10,11})},
  {"JAPANESE IN",degrees({0,1,5,7,8})},
  {"HIRAJOSHI",degrees({0,2,3,7,8})},
  {"IWATO",degrees({0,1,5,6,10})},
  {"KUMOI",degrees({0,2,3,7,9})},
  {"YO",degrees({0,2,5,7,9})},
  {"RYUKYU",degrees({0,4,5,7,11})},
  {"PELOG",degrees({0,1,3,7,8})},
  {"EGYPTIAN",degrees({0,2,5,7,10})},
};
static_assert(ScaleTable[0].mask==0xfff&&ScaleTable[1].mask==0x6ad&&ScaleTable[2].mask==0x5ad&&ScaleTable[3].mask==0xab5&&
  ScaleTable[4].mask==0x5ab&&ScaleTable[5].mask==0x4a9&&ScaleTable[6].mask==0x9ad,"stored scale numbers keep their notes");
}
const char *scaleName(int i) {return ScaleTable[std::clamp(i,0,Scales-1)].name;}
uint16_t scaleMask(int scale) {
  return ScaleTable[std::clamp(scale,0,Scales-1)].mask;
}
int scaleNote(int note, const Project &p) {
  int relative = note - p.root;
  for (int d=0;d<12;d++) if (scaleMask(p.scale) & (1 << ((relative-d+120)%12)))
    return std::clamp(note-d,0,119);
  return note;
}
extern "C" const char *amalthea_family(int, uint32_t);
extern "C" int amalthea_native_percussive(int, unsigned);
extern "C" int amalthea_note_speaks(int, uint32_t, double, double);
const char *patchFamily(const InstrumentPatch &p) { return amalthea_family(p.engine, p.seed); }
const std::vector<std::string> &engineFamilies(int engine){
  static std::array<std::vector<std::string>,SynthEngines> cache;static std::array<bool,SynthEngines> done{};
  engine=std::clamp(engine,0,SynthEngines-1);
  if(engine==MorphineEngine&&!morphineThere()){static const std::vector<std::string> none{"NO WAVES"};return none;}   // (not kept: the card may come later)
  if(!done[engine]){
    uint32_t seed=0x9e3779b9u;
    for(int i=0;i<4096;i++){seed=seed*1664525u+1013904223u;std::string f=amalthea_family(engine,seed|1u);
      if(std::find(cache[engine].begin(),cache[engine].end(),f)==cache[engine].end())cache[engine].push_back(f);}
    std::sort(cache[engine].begin(),cache[engine].end());done[engine]=true;
  }
  return cache[engine];
}
std::string Editor::recipeFamily(int t,int slot)const{
  if(t<0||t>=Tracks||slot<0||slot>=Instruments)return {};
  const auto &c=recipeChoice[size_t(t)][size_t(slot)];
  return c.engine==trackPatch(project,t,slot).engine?c.family:std::string();
}
int masterParameterCount(int module){if(macroIndex(module)>=0)return MacroParameters;return module==9?9:module==7?9:module>=7?5:MasterParameters;}
int masterRows(int module){return module==7?10:masterParameterCount(module);}
int masterRowParameter(int module,int row){
  static const int comp[]={7,MasterCompProfile,0,1,2,3,8,4,5,6};
  return module==7?comp[std::clamp(row,0,9)]:row;
}
static McValues masterComp(const MasterSettings &m){return {m.value(7,0),m.value(7,1),m.value(7,2),m.value(7,3),m.value(7,8)};}
std::string masterRowText(const MasterSettings &m,int module,int row){
  const int p=masterRowParameter(module,row);
  if(module==7&&p==MasterCompProfile)return mcProfileName(ChTracker,mcProfileOf(ChTracker,masterComp(m)));
  return masterValueText(module,p,m.value(module,p));
}
void masterRowStep(MasterSettings &m,int module,int row,int d,bool coarse){
  const int p=masterRowParameter(module,row);
  if(module==7&&p==MasterCompProfile){   // (MIX and SIDECHAIN stay the performer's)
    const auto &v=mcProfile(ChTracker,mcProfileStep(ChTracker,masterComp(m),d)).v;
    m.value(7,0)=uint8_t(v.threshold);m.value(7,1)=uint8_t(v.ratio);m.value(7,2)=uint8_t(v.attack);m.value(7,3)=uint8_t(v.release);m.value(7,8)=uint8_t(v.makeup);
    return;
  }
  auto &v=m.value(module,p);
  if(module==7&&(p==5||p==7))v=d>0;                              // SIDECHAIN, COMPRESSOR: OFF / ON
  else if(module==7&&p==6)v=uint8_t((int(v)+d+Tracks)%Tracks);   // SOURCE: tracks 1 .. 12
  else v=uint8_t(std::clamp(int(v)+d*(coarse?10:1),0,100));
}
// Master values in the units the bus DSP derives from them (effects.cpp, biofield_reverb.cpp).
std::string masterValueText(int module,int parameter,int value){
  using namespace units;float u=value*.01f;
  if(macroIndex(module)>=0)return macroValueText(macroIndex(module),parameter,value);
  if(module==7)switch(parameter){
    case 0:return decibels(20*std::log10(.02f+.93f*u))+"FS";case 1:return ratio(1+19*u);
    case 2:return seconds(.0001*std::pow(1000.,u));case 3:return seconds(.01*std::pow(200.,u));
    case 4:return wet(value);case 5:case 7:return value?"ON":"OFF";case 8:return decibels(mcMakeupDb(value));default:return "TRACK "+std::to_string(value+1);}
  if(module==8)switch(parameter){
    case 1:return seconds(std::clamp(44100*.02*std::pow(100.,u),256.,88200.)/44100);
    case 2:return gain(.009*value);case 3:return hz(200*std::pow(90.,u));default:return gain(u);}
  if(module==9)switch(parameter){
    case 1:return "~"+seconds(masterReverbSeconds(value));
    case 2:case 3:return decibels(-18+.18*value);
    case 4:return seconds((std::pow(20.,u)-1)/19);
    case 5:return value==0?"MONO":"SIDE "+gain(u);
    case 6:case 7:return hz(100+9900*(std::pow(20.,u)-1)/19);
    default:return gain(u);}
  if(module==10)switch(parameter){
    case 0:return gain(2.8*std::pow(u,1.5));case 1:return pan(value);
    case 2:return gain(.1+.85*u)+"FS";case 3:return seconds(.01*std::pow(100.,u));default:return wet(value);}
  return plain(value);
}
const char *masterParameterName(int module,int parameter) {
  if(macroIndex(module)>=0)return macroParameterName(macroIndex(module),parameter);
  if(module>=7&&parameter==(module==9?8:4))return "MIX";
  if(module==7&&parameter==5)return "SIDECHAIN";
  if(module==7&&parameter==6)return "SOURCE";
  if(module==7&&parameter==7)return "COMPRESSOR";
  if(module==7&&parameter==8)return "MAKEUP";
  if(module==7&&parameter==MasterCompProfile)return "PROFILE";
  if(module==9&&parameter>=4){static const char *extra[]={"PREDELAY","WIDTH","LOW FREQ","HIGH FREQ"};return extra[parameter-4];}
  static const char *names[MasterModules][MasterParameters]={
    {"DRIVE","WARMTH","TONE","MIX"},
    {"DRIVE","BIAS","TONE","MIX"},
    {"DRIVE","THRESHOLD","TONE","MIX"},
    {"REDUCTION","DITHER","TONE","MIX"},
    {"RATE REDUCE","JITTER","SLEW","MIX"},
    {"DEPTH","RATE","FEEDBACK","MIX"},
    {"DEPTH","RATE","FEEDBACK","MIX"},
    {"THRESHOLD","RATIO","ATTACK","RELEASE"},
    {"SEND","TIME","FEEDBACK","TONE"},
    {"RETURN","DECAY","LOW TONE","HIGH TONE"},
    {"LEVEL","BALANCE","CEILING","RELEASE"}
  };
  return names[module][parameter];
}
Project blankProject() {
  Project p;
  for(int t=0;t<Tracks;t++) p.tracks[t].instrument=t%Instruments;
  return p;
}
Project demoProject() {
  Project p;
  for (int t = 0; t < Tracks; t++) {
    for (int r = 0; r < PatternRows; r++) {
      auto &s = p.tracks[t].steps[r];
      s.instrument = t % Instruments;
      if (r % 4 == 0) {
        s.note = 48 + (t % 3) * 12 + (r / 4 % 4) * 2;
        if (t % 8 == 6)
          s.note = 36 + (r / 4 % 4) * 2;
      }
    }
    p.tracks[t].mute = false;
  }
  return p;
}
void Editor::checkpoint() {
  revision++;projectEdits++;
  undoStack.push_back({project,sessionDefaults,patternOverrides,density});
  if (undoStack.size() > 20)
    undoStack.erase(undoStack.begin());
  redoStack.clear();
  dirty = true;
}
void Editor::undo(bool redo) {
  editing = false;
  auto &from = redo ? redoStack : undoStack;
  auto &to = redo ? undoStack : redoStack;
  if (from.empty()) {
    status = "NOTHING TO UNDO";
    return;
  }
  to.push_back({project,sessionDefaults,patternOverrides,density});
  revision++;projectEdits++;
  project = from.back().project;
  sessionDefaults=from.back().sessionDefaults;patternOverrides=from.back().overrides;density=from.back().density;
  from.pop_back();
  row = std::min(row, columnLength(project.tracks[track],column) - 1);
  dirty = true;
  status = redo ? "REDONE" : "UNDONE";
}
uint32_t Editor::freshSeed() {
  uint32_t s=randomNext(project.seed);
  if(entropy){randomNext(entropy);s^=entropy*0x9e3779b9u;}
  return s?s:0x2545f491u;
}
void Editor::randomizeBlankPatches() {
  // A blank session opens with every track's instrument already drawn, at a tempo, root and scale of its own.
  for(int t=0;t<Tracks;t++)editTrackPatch(project,t,project.tracks[t].instrument).seed=freshSeed();
  uint32_t s=freshSeed();
  sessionDefaults.bpm=uint16_t(blankTempo(s));sessionDefaults.root=uint8_t(randomNext(s)%12u);sessionDefaults.scale=uint8_t(randomNext(s)%uint32_t(Scales));
  applyMusicalSettings();
}
int blankTempo(uint32_t &s){return BlankTempoMin+int(randomNext(s)%uint32_t(BlankTempoMax-BlankTempoMin+1));}
void Editor::varyInstrumentRows(){
  auto &t=project.tracks[track];
  const int length=columnLength(t,1);
  const int first=hasSelection()?selectionFirst():0,last=hasSelection()?std::min(selectionLast(),length-1):length-1;
  int rows=0;for(int r=first;r<=last;r++)rows+=t.steps[r].instrument<Instruments;
  if(!rows){say("NO INSTRUMENTS ON ROWS");++noticeSerial;status="PLACE INSTRUMENTS FIRST (HOLD X)";return;}
  checkpoint();
  uint32_t seed=freshSeed()|1u;
  // Up to VariationsPerTrack distinct draws; a later row reuses (in turn) the earlier
  // draws of its own instrument, so a long column never needs more prepared sounds.
  std::array<uint8_t,VariationsPerTrack> slots{};std::array<uint32_t,VariationsPerTrack> drawn{};int count=0;
  std::array<int,Instruments> reuse{};std::array<bool,Instruments> used{};
  for(int r=first;r<=last;r++){
    auto &s=t.steps[r];
    if(s.instrument>=Instruments){s.variation=0;continue;}
    used[s.instrument]=true;
    if(count<VariationsPerTrack){
      uint32_t v=0;while(!v)v=randomNext(seed);
      s.variation=v;slots[count]=s.instrument;drawn[count++]=v;continue;
    }
    int matches=0;for(int k=0;k<count;k++)matches+=slots[k]==s.instrument;
    s.variation=0;if(!matches)continue;
    int pick=reuse[s.instrument]++%matches;
    for(int k=0;k<count;k++)if(slots[k]==s.instrument&&pick--==0){s.variation=drawn[k];break;}
  }
  int instruments=0;for(bool u:used)instruments+=u;
  selectAnchor=-1;
  notice="INSTRUMENT ROWS VARIED";
  noticeDetail=std::to_string(rows)+(rows==1?" ROW / ":" ROWS / ")+std::to_string(instruments)+(instruments==1?" INSTRUMENT":" INSTRUMENTS")+" - PITCH KEPT";
  noticeMs=1600;noticeDetailSerial=++noticeSerial;
  status="ROW VARIATIONS DRAWN - UNDO AVAILABLE";
}
void Editor::varyPendingInstrument(){
  if(pending.instrument>=Instruments){say("CHOOSE AN INSTRUMENT FIRST");++noticeSerial;return;}
  if(!eventRandomSeed)eventRandomSeed=0x9e3779b9u;   // (xorshift never leaves zero)
  uint32_t v=0;while(!v)v=randomNext(eventRandomSeed);
  pending.variation=v;eventRandomized=true;
  say("ROW VARIATION DRAWN - PITCH KEPT");++noticeSerial;
}
// A sound just drawn that none of the track's notes is long enough to let out (a filter still shut when they end): drawn
// again, in its RECIPE's family when one is chosen.
void Editor::soundThatSpeaks(int track) {
  const auto &t=project.tracks[size_t(track)];const int slot=int(t.instrument);auto &patch=editTrackPatch(project,track,slot);
  const std::string wanted=recipeFamily(track,slot);
  const double row=60.0/std::max(1,int(project.bpm))/4/clockRate(t.clock);
  auto speaks=[&]{
    bool any=false;
    for(int r=0;r<int(t.length);r++){const auto &s=t.steps[size_t(r)];if(s.note<0)continue;any=true;
      if(amalthea_note_speaks(patch.engine,patch.seed,440*std::exp2((int(s.note)-69)/12.0),std::max(1,int(s.length))*row))return true;}
    return !any;
  };
  for(int tries=0;tries<20000&&(!speaks()||(!wanted.empty()&&wanted!=patchFamily(patch)));tries++)patch.seed=freshSeed();
}
void Editor::randomizeColumn() {
  checkpoint();
  auto &t = project.tracks[track];
  int length=columnLength(t,column);
  if (column == 1 && !shift) {
    // A new sound for the track's own instrument (TRACK SETTINGS), written to every row of
    // the column, so the column always follows the instrument chosen there.
    auto slot = int(t.instrument);
    auto &patch = editTrackPatch(project,track,slot);
    // RECIPE: draw until the sound falls in the chosen family (seeds decide the family).
    const std::string wanted=recipeFamily(track,slot);
    patch.seed = freshSeed();
    for(int tries=0;!wanted.empty()&&wanted!=patchFamily(patch)&&tries<20000;tries++)patch.seed=freshSeed();
    soundThatSpeaks(track);
    // A new sound is heard as drawn: the column's row variations are cleared with it.
    for(int r=0;r<length;r++){t.steps[r].instrument=uint8_t(slot);t.steps[r].variation=0;}
    status = std::string(instrumentName(patch.engine)) + " / " + patchFamily(patch) + " - UNDO AVAILABLE";
    notice="INSTRUMENT "+std::to_string(slot+1)+" RANDOMIZED";
    noticeDetail=std::string(instrumentName(patch.engine))+" / "+patchFamily(patch);
    noticeMs=1600;noticeDetailSerial=++noticeSerial;
    return;
  }
  // An exact, seeded number of populated rows (rounded to the nearest step).
  // Prefer the motif's original onsets before filling gaps, retaining its pitch contour.
  const bool euclid=euclideanMode(density[track][column]);
  int count=(length*densityPercent(density[track][column])+50)/100;
  int16_t notes[PatternRows];uint8_t lengths[PatternRows];
  const char *idiom="";
  if(column==0){
    MelodyRequest q;q.seed=freshSeed();q.length=length;q.count=count;q.root=project.root;q.scaleMask=scaleMask(project.scale);
    q.kit=trackPatch(project,track,t.instrument).engine==1;   // PERC: a drum pattern on the kit's note map
    const auto &sound=trackPatch(project,track,t.instrument);
    // FM DRUM, MORPHINE's drums and BAY AREA's percussion: one voice's rhythm. The rest of BAY AREA: few long notes.
    q.hits=sound.engine==FmDrumEngine||(sound.engine==MorphineEngine&&trackerMorphineStruck(sound.seed))||amalthea_native_percussive(sound.engine,sound.seed);
    q.shortNotes=sound.engine==8;
    q.euclid=euclid;
    idiom=generateMelody(q,notes,lengths);
  }
  std::array<int,PatternRows> order{};
  for(int r=0;r<length;r++)order[r]=r;
  for(int i=length-1;i>0;i--)std::swap(order[i],order[randomNext(project.seed)%(i+1)]);
  std::array<bool,PatternRows> active{};
  const auto arp=arpRows(t);   // (rows an ARP spans: their pan / volume / sends are drawn too)
  if(euclid){bool on[PatternRows]{};euclideanRows(length,count,int(randomNext(project.seed)%std::max(1,length)),on);for(int r=0;r<length;r++)active[r]=on[r];}
  else for(int i=0;i<count;i++)active[order[i]]=true;
  if(column==0)for(int r=0;r<length;r++)active[r]=notes[r]>=0;
  for(int r=0;r<length;r++) {
    auto &s=t.steps[r];
    if(column==0) {
      s.note=notes[r];s.length=lengths[r];   // sustain is the note's LENGTH, never a tie
      s.instrument=t.instrument;
      if(shift){
        s.condition=active[r]?cycleCondition(randomNext(project.seed)%CycleConditions):Condition{};
        const bool held=active[r]||arp[size_t(r)];
        for(int p=0;p<NoteParameters;p++)s.locks[p]=!held?Inherit:p==NoteVolume?10+randomNext(project.seed)%91:randomNext(project.seed)%101;
        // Each parameter draws its own condition, independent of the note's and of each other.
        for(auto &c:s.lockConditions)c=held?cycleCondition(randomNext(project.seed)%CycleConditions):Condition{};
        s.lengthCondition=active[r]&&s.length>1?cycleCondition(randomNext(project.seed)%CycleConditions):Condition{};
      }
    } else if(column==1) {
      s.instrument=active[r]?drawnInstrument(randomNext(project.seed)):NoInstrument;s.variation=0;
    } else if(column<4) {
      auto &f=s.fx[column-2];f={};
      if(active[r]) {
        std::vector<FxType> choices;for(auto type:selectableEffects())if(type!=FxType::None&&device.insertEnabled(type))choices.push_back(type);
        if(!choices.empty()){f.type=choices[randomNext(project.seed)%choices.size()];f.value=defaultFxMix(f.type)==100?70+randomNext(project.seed)%31:25+randomNext(project.seed)%66;}
      }
      if(shift)eventCondition(s,column)=active[r]?cycleCondition(randomNext(project.seed)%CycleConditions):Condition{};
    } else {
      auto &m=cellModifier(s,column);m={};
      if(active[r]) {
        static const int8_t shifts[]={-12,-7,-5,-3,-2,-1,1,2,3,5,7,12};
        m.semitones=shifts[randomNext(project.seed)%12];
        // Mostly offsets; about one row in six transposes everything after it.
        m.type=randomNext(project.seed)%6==0?ModifierType::Transpose:ModifierType::Offset;
      }
    }
  }
  // Every effect placed gets freshly drawn parameters (its row keeps the drawn mix). They
  // belong to the FX column, so rows sharing an effect share one draw. RANDOM draws its own.
  int drawn=0;
  if(column==2||column==3){
    std::vector<FxType> placed;
    for(int r=0;r<length;r++){auto type=t.steps[r].fx[column-2].type;if(type!=FxType::None&&type!=FxType::Random&&std::find(placed.begin(),placed.end(),type)==placed.end())placed.push_back(type);}
    for(auto type:placed){Effect e{type,0};randomizeFxParameters(e,t.inserts[column-2],project.seed);}
    drawn=int(placed.size());
  }
  // (A row already on the track instrument keeps its variation.)
  if(column==0)for(int r=0;r<columnLength(t,1);r++){auto &s=t.steps[r];if(s.instrument!=t.instrument){s.instrument=t.instrument;s.variation=0;}}
  if(column==1){
    // Shift draws which instruments play; their sounds stay as they are.
    std::array<bool,Instruments> used{};for(int r=0;r<length;r++)if(t.steps[r].instrument<Instruments)used[t.steps[r].instrument]=true;
    int n=0,rows=0;for(int i=0;i<Instruments;i++)n+=used[i];for(int r=0;r<length;r++)rows+=t.steps[r].instrument<Instruments;
    notice="INSTRUMENT COLUMN RANDOMIZED";
    noticeDetail=std::to_string(n)+(n==1?" INSTRUMENT ON ":" INSTRUMENTS ON ")+std::to_string(rows)+(rows==1?" ROW":" ROWS");
    noticeMs=1600;noticeDetailSerial=++noticeSerial;
  }
  const std::string pulse=euclid?"E("+std::to_string(count)+","+std::to_string(length)+") ":"";
  status = column == 0 ? pulse + idiom + " GENERATED - UNDO AVAILABLE"
                       : drawn ? pulse + "FX AND " + std::to_string(drawn) + (drawn==1?" PARAMETER SET":" PARAMETER SETS") + " RANDOMIZED - UNDO AVAILABLE"
                       : pulse + "SELECTED COLUMN RANDOMIZED - UNDO AVAILABLE";
}
void Editor::rotateColumn(int direction){
  // Only the column under the cursor turns, wrapping within its own length.
  auto &t=project.tracks[track];
  auto rotated=t.steps;int c=column,length=columnLength(t,c);
  for(int r=0;r<length;r++){
    const Step &from=t.steps[r];Step &to=rotated[((r+direction)%length+length)%length];
    if(c==0){to.note=from.note;to.length=from.length;to.locks=from.locks;to.lengthCondition=from.lengthCondition;to.lockConditions=from.lockConditions;}
    else if(c==1){to.instrument=from.instrument;to.variation=from.variation;}
    else if(c<4)to.fx[c-2]=from.fx[c-2];
    else cellModifier(to,c)=cellModifier(from,c);
    eventCondition(to,c)=eventCondition(from,c);
  }
  if(std::memcmp(rotated.data(),t.steps.data(),sizeof(Step)*t.steps.size())==0){status="COLUMN UNCHANGED";return;}
  checkpoint();t.steps=rotated;
  status=direction>0?"COLUMN ROTATED FORWARD":"COLUMN ROTATED BACKWARD";
}
void Editor::eraseCell(){
  auto &t=project.tracks[track];auto before=t.steps;
  for(int r=selectionFirst();r<=selectionLast();r++){
    Step &s=t.steps[r];
    if(column==0){s.note=-1;s.length=1;s.locks.fill(Inherit);s.lengthCondition={};s.lockConditions.fill({});}
    else if(column==1){s.instrument=NoInstrument;s.variation=0;}
    else if(column<4)s.fx[column-2]={};
    else cellModifier(s,column)={};
    eventCondition(s,column)={};
  }
  if(std::memcmp(before.data(),t.steps.data(),sizeof(Step)*t.steps.size())==0){status="ERASE MODE - CELL ALREADY EMPTY";return;}
  auto after=t.steps;t.steps=before;checkpoint();t.steps=after;
  bool many=hasSelection();selectAnchor=-1;
  status=many?"ROWS ERASED - UNDO AVAILABLE":"CELL ERASED - UNDO AVAILABLE";
}
// START: the step (and the selection) takes every change made in the editor.
void Editor::closeEdit(){
  // (Against the step as the editor opened: an empty NOTE cell opens on C4 and stays empty if nothing was edited.)
  bool changed=std::memcmp(&pending,&editOrigin,sizeof pending)!=0||pendingInsertSet;
  if(changed){
    checkpoint();
    if(hasSelection())applyToSelection();
    project.tracks[track].steps[row] = pending;
    if(pendingInsertSet&&(column==2||column==3))project.tracks[track].inserts[column-2]=pendingInsert;
    if(eventRandomized)project.seed=eventRandomSeed;
  }
  pendingInsertSet=false;
  editing=false;
  status=changed?"VALUE COMMITTED":"STEP UNCHANGED";
}
void Editor::applyToSelection(){
  // Write only what this edit changed (against the row as it opened) to every selected row.
  auto &t=project.tracks[track];const Step &o=editOrigin,&p=pending;
  for(int r=selectionFirst();r<=selectionLast();r++){
    if(r==row)continue;Step &s=t.steps[r];
    if(column==0){
      if(p.note!=o.note)s.note=p.note;
      if(p.length!=o.length)s.length=p.length;
      for(int k=0;k<NoteParameters;k++)if(p.locks[k]!=o.locks[k])s.locks[k]=p.locks[k];
    }else if(column==1){
      if(p.instrument!=o.instrument){s.instrument=p.instrument;s.variation=p.variation;}
      else if(p.variation!=o.variation&&s.instrument!=NoInstrument)s.variation=p.variation;
    }
    else if(column<4){
      int k=column-2;
      if(p.fx[k].type!=o.fx[k].type)s.fx[k].type=p.fx[k].type;
      if(p.fx[k].value!=o.fx[k].value||(p.fx[k].type!=o.fx[k].type&&s.fx[k].value==0))s.fx[k].value=p.fx[k].value;
      if(p.fx[k].length!=o.fx[k].length)s.fx[k].length=p.fx[k].length;
      if(p.fx[k].random!=o.fx[k].random)s.fx[k].random=p.fx[k].random;
      if(s.fx[k].type==FxType::None)s.fx[k].random=false;
    }else{
      if(cellModifier(p,column)!=cellModifier(o,column))cellModifier(s,column)=cellModifier(p,column);
    }
    // Every parameter's own condition, where this edit changed it.
    for(int tab=0;tab<paramTabs();tab++){auto pc=parameterCondition(p,column,tab),oc=parameterCondition(o,column,tab);
      if(pc.occurrence!=oc.occurrence||pc.every!=oc.every)parameterCondition(s,column,tab)=pc;}
  }
}
void Editor::leaveAppliance(){
  if(granola&&granola->perf)granolaPerfEnd(*granola,granolaLifeblood.get());   // (PERF never outlives GRANOLA)
  auto preferences=device;int output=volume,rows=visibleRows;
  auto resets=project.trackReset;auto serial=revision;
  auto noise=entropy;auto studioState=studio;auto harvestState=harvest;
  // GRANOLA and DRUMATIC are not kept: entered again, each starts from a blank slate, as after a restart.
  auto radio=bluetooth;auto radioView=bluetoothView;auto radioCommand=bluetoothCommand;int clockBpm=externalBpm;
  // What belongs to the device, not the appliance, survives: Wi-Fi (its settings, status and the join
  // counter the main loop watches: a reset would forget the network and save it switched off), the
  // update offer (its accept counter), the battery, and the serials the main loop compares.
  auto net=wifi;auto netView=wifiView;auto joins=wifiJoins;auto offer=update;int charge=battery;bool plugged=charging;
  auto auditions=auditionSerial;const bool asyncDraws=atticAsyncDraws;auto speakersNow=speakerMap;
  // the home screen comes back on the appliance left (and with the appliances installed), not on TRACKER
  const int homeItem=applianceItem;const uint32_t shown=appliancesShown;
  *this=Editor{};speakerMap=speakersNow;atticAsyncDraws=asyncDraws;project=blankProject();device=preferences;volume=output;visibleRows=rows;studio=studioState;harvest=harvestState;
  bluetooth=radio;bluetoothView=radioView;bluetoothCommand=radioCommand;externalBpm=clockBpm;
  wifi=net;wifiView=netView;wifiJoins=joins;update=offer;battery=charge;charging=plugged;auditionSerial=auditions;
  entropy=noise;if(entropy){project.seed^=randomNext(entropy);if(!project.seed)project.seed=1;randomizeBlankPatches();}
  for(int t=0;t<Tracks;t++)project.trackReset[t]=resets[t]+1;
  applianceItem=homeItem;appliancesShown=shown;
  revision=serial+1;page=Page::Appliances;
}
void Editor::randomizeEventParameter(bool wholeColumn){
  auto &t=project.tracks[track];
  if(wholeColumn)checkpoint();
  uint32_t &seed=wholeColumn?project.seed:eventRandomSeed;
  auto apply=[&](Step &s,bool emptyNote){
    auto next=[&](){return randomNext(seed);};
    if(conditionField())parameterCondition(s,column,paramTab())=cycleCondition(next()%CycleConditions);
    else if(randomTab()){auto &f=s.fx[column-2];if(f.type!=FxType::None)f.random=next()%2;}
    else if(lfoTab()){auto &f=s.fx[column-2];const int n=fxLfoEligible(f.type,project.tracks[track].inserts[column-2]);if(n)drawFxLfo(f.lfo,seed,n);}
    else if(lengthTab()){static const uint8_t lengths[]={1,1,1,2,2,2,3,3,4,4,6,8,12,16};auto n=lengths[next()%14];if(column==0)s.length=n;else s.fx[column-2].length=n;}
    else if(lockTab()>=0){int parameter=lockTab();s.locks[parameter]=parameter==NoteVolume?10+next()%91:next()%101;}
    else if(column==0){if(s.note>=0||emptyNote){int center=s.note>=0?s.note:60;std::array<int,25> choices{};int count=0;
      for(int n=std::max(0,center-12);n<=std::min(119,center+12);n++)if(scaleNote(60+n%12,project)==60+n%12)choices[count++]=n;
      if(count)s.note=choices[next()%count];}}
    else if(column==1){auto before=s.instrument;s.instrument=drawnInstrument(next());if(s.instrument!=before)s.variation=0;}
    else if(column<4){auto &f=s.fx[column-2];if(f.type!=FxType::None)f.value=next()%101;}
    else if(targetsTab()){if(cellModifier(s,column).type==ModifierType::Random&&!targetGreyed(eventField)){auto c=targetChoices(cellModifier(s,column),eventField);if(!c.empty())setTarget(cellModifier(s,column),eventField,c[next()%c.size()]);}}
    else if(repeatsField()){if(repeatingModifier(cellModifier(s,column).type))cellModifier(s,column).repeats=uint8_t(1+next()%4);}
    else if(cellModifier(s,column).type==ModifierType::Random){}
    else if(cellModifier(s,column).type==ModifierType::Shuffle){
      if(shuffleDepth()>=0)cellModifier(s,column).depth[shuffleDepth()]=uint8_t(10*(next()%11));
      else if(eventTab==0&&eventField==1)cellModifier(s,column).recipe=uint8_t(next()%ShuffleRecipes);
    }
    else if(cellModifier(s,column).type==ModifierType::Chord){
      if(eventField==1)cellModifier(s,column).form=uint8_t(next()%ChordForms);else if(eventField==2)cellModifier(s,column).degree=uint8_t(next()%ChordDegrees);
    }
    else if(cellModifier(s,column).type==ModifierType::Arp){
      if(arpSetting()>=0){int k=arpSetting(),lo=arpSettingMin(k),hi=arpSettingMax(k);int v=lo+int(next()%uint32_t(hi-lo+1));
        if(k==ArpSetGate||k==ArpSetDensity||k==ArpSetOctave)v=std::clamp(v-v%5,lo,hi);if(k==ArpSetBass&&v==1)v=0;cellModifier(s,column).arp[k]=uint8_t(v);}
      else if(eventTab==0&&eventField==1)cellModifier(s,column).arpMode=uint8_t(next()%ArpModes);
    }
    else {cellModifier(s,column).semitones=int(next()%49)-24;if(cellModifier(s,column).type==ModifierType::None)cellModifier(s,column).type=ModifierType::Offset;}
  };
  auto copy=[&](const Step &from,Step &to){
    if(conditionField())parameterCondition(to,column,paramTab())=parameterCondition(from,column,paramTab());
    else if(randomTab()){if(to.fx[column-2].type!=FxType::None){to.fx[column-2].random=from.fx[column-2].random;to.fx[column-2].randomEveryStep=from.fx[column-2].randomEveryStep;}}
    else if(lfoTab()){if(to.fx[column-2].type!=FxType::None)to.fx[column-2].lfo=from.fx[column-2].lfo;}
    else if(lengthTab()){if(column==0)to.length=from.length;else to.fx[column-2].length=from.fx[column-2].length;}
    else if(lockTab()>=0)to.locks[lockTab()]=from.locks[lockTab()];
    else if(column==0)to.note=from.note;
    else if(column==1){to.instrument=from.instrument;to.variation=from.variation;}
    else if(column<4)to.fx[column-2].value=from.fx[column-2].value;
    else cellModifier(to,column)=cellModifier(from,column);
  };
  if(wholeColumn){
    // NOTE column: only rows that hold a note (a parameter, length or condition on an empty, tied or
    // note-off row means nothing, and a pan there used to move the previous note's tail).
    // Under an ARP, every row it spans holds its pan / volume / sends (they play there), note or not.
    const auto arp=arpRows(t);
    for(int r=0;r<columnLength(t,column);r++)if(column!=0||t.steps[r].note>=0||(lockTab()>=0&&arp[size_t(r)]))apply(t.steps[r],false);
    copy(t.steps[row],pending);eventRandomSeed=project.seed;
    notice="COLUMN PARAMETER RANDOMIZED";++noticeSerial;
  }else {apply(pending,true);eventRandomized=true;}
  if((column==0&&eventTab==0&&!conditionField())||modColumn(column))requestAudition();   // (the note itself only)
}
bool Editor::focusedSetting(std::string &name,std::string &value) const {
  const auto &t=project.tracks[track];auto pct=[](int v){return std::to_string(v)+"%";};
  if(page==Page::Track){
    static const char *names[]={"LENGTH","CLOCK","DIRECTION","INSTRUMENT","VOLUME","PAN","ABRASION SEND","CORROSION SEND","MODULATION SEND","DELAY SEND","REVERB SEND","OUT"};
    if(trackField<0||trackField>=TrackFields)return false;
    const int setting=TrackFieldOrder[trackField];
    name=names[setting];
    switch(setting){
      case 0:value=std::to_string(t.length)+" STEPS";break;
      case 1:value=clockName(t.clock);break;
      case 2:value=amalthea_direction_name(t.direction);break;
      case 3:value=std::to_string(t.instrument+1)+" "+instrumentName(trackPatch(project,track,t.instrument).engine);break;
      case 4:value=pct(t.level);break;
      case 5:value=units::pan((int(t.pan)+100)/2);break;
      case 6:case 7:case 8:value=pct(t.macroSend[setting-6]);break;
      case 9:value=pct(t.delaySend);break;
      case 11:value=trackOutName(t.out);break;
      default:value=pct(t.reverbSend);break;
    }
    return true;
  }
  if(page==Page::Column){
    const auto &cfg=t.columns[column];
    static const char *names[]={"LENGTH","CLOCK","DIRECTION"};
    if(columnField<0||columnField>2)return false;
    name=std::string(columnName(column))+" "+names[columnField];
    value=columnField==0?std::string(cfg.length?"":"TRACK / ")+std::to_string(columnLength(t,column))+" STEPS":
          columnField==1?std::string(cfg.clock==255?"TRACK / ":"")+clockName(columnClock(t,column)):
          std::string(cfg.direction==255?"TRACK / ":"")+amalthea_direction_name(columnDirection(t,column));
    return true;
  }
  if(page==Page::Master){
    if(masterParameter>=masterRows(masterModule))return false;
    const int parameter=masterRowParameter(masterModule,masterParameter);
    name=masterModule==7&&parameter==7?std::string(masterName(masterModule)):std::string(masterName(masterModule))+" "+masterParameterName(masterModule,parameter);
    value=masterRowText(project.master,masterModule,masterParameter);
    return true;
  }
  if(page==Page::Macro){
    bool local=t.macroOverride&(1<<macroModule);auto profile=effectiveMacros(project,track)[macroModule];
    name=macroField?macroParameterName(macroModule,macroField-1):"SOURCE";
    value=macroField?macroValueText(macroModule,macroField-1,profile.value[macroField-1]):local?"TRACK":"MASTER";
    return true;
  }
  if(page==Page::Session||page==Page::PatternSettings){
    static const char *names[]={"TEMPO","SCALE","ROOT NOTE","SWITCH QUANTIZE"};
    bool session=page==Page::Session;const auto &d=sessionDefaults;
    if(sessionField<0||sessionField>(session?3:2))return false;
    if(sessionField==3){name=names[3];value=patternQuantizeName(d.quantize);return true;}
    auto o=(patternSlot==activePattern||(activePattern<0&&patternSlot==0))?patternOverrides:patterns[patternSlot].overrides;
    name=names[sessionField];
    if(sessionField==0)value=session?std::to_string(d.bpm)+" BPM":o.bpm?std::to_string(o.bpm)+" BPM":"SESSION / "+std::to_string(d.bpm);
    else if(sessionField==1)value=session?scaleName(d.scale):o.scale==255?std::string("SESSION / ")+scaleName(d.scale):scaleName(o.scale);
    else value=session?noteName(60+d.root).substr(0,2):o.root==255?"SESSION / "+noteName(60+d.root).substr(0,2):noteName(60+o.root).substr(0,2);
    return true;
  }
  return false;
}
uint32_t parseAppliances(const std::string &text){
  static const char*const ids[]={"tracker","fx-rack","lifeblood","recorder","harvester","granola","drumatic","arsonist","parliament","attic","plexus","universe","vault","orchestra","fireflies","seance"};
  static_assert(sizeof ids/sizeof*ids==HomeAppliances,"an id for every appliance");
  uint32_t mask=0;bool declined=false,atticDeclined=false,plexusDeclined=false,universeDeclined=false,vaultDeclined=false,orchestraDeclined=false,firefliesDeclined=false,seanceDeclined=false;std::istringstream in(text);std::string line;
  while(std::getline(in,line)){
    while(!line.empty()&&std::isspace((unsigned char)line.back()))line.pop_back();
    size_t b=0;while(b<line.size()&&std::isspace((unsigned char)line[b]))b++;line=line.substr(b);
    for(auto&c:line)c=char(std::tolower((unsigned char)c));
    for(int k=0;k<HomeAppliances;k++)if(line==ids[k])mask|=1u<<k;
    if(line=="!parliament")declined=true;
    if(line=="!attic")atticDeclined=true;
    if(line=="!plexus")plexusDeclined=true;
    if(line=="!universe")universeDeclined=true;
    if(line=="!vault")vaultDeclined=true;
    if(line=="!orchestra")orchestraDeclined=true;
    if(line=="!fireflies")firefliesDeclined=true;
    if(line=="!seance")seanceDeclined=true;
  }
  if(!mask)return (1u<<HomeAppliances)-1;
  // PARLIAMENT (build 159) came after the installer's choice (build 158): a file that does not name it was written
  // before it was offered, so it shows; an installer that offers it and is told no writes "!parliament".
  if(!declined)mask|=1u<<8;
  // ATTIC (item 9) likewise: shown unless the installer wrote "!attic".
  if(!atticDeclined)mask|=1u<<9;
  // PLEXUS (item 10) likewise: shown unless it wrote "!plexus".
  if(!plexusDeclined)mask|=1u<<10;
  // UNIVERSE (item 11) likewise: shown unless it wrote "!universe".
  if(!universeDeclined)mask|=1u<<11;
  // VAULT (item 12) likewise: shown unless it wrote "!vault".
  if(!vaultDeclined)mask|=1u<<12;
  // ORCHESTRA (item 13) likewise: shown unless it wrote "!orchestra".
  if(!orchestraDeclined)mask|=1u<<13;
  // FIREFLIES (item 14) likewise: shown unless it wrote "!fireflies".
  if(!firefliesDeclined)mask|=1u<<14;
  // SEANCE (item 15) likewise: shown unless it wrote "!seance".
  if(!seanceDeclined)mask|=1u<<15;
  return mask;
}
std::vector<int> Editor::homeList()const{
  std::vector<int> list;for(int k=0;k<HomeAppliances;k++)if(appliancesShown>>k&1)list.push_back(k);
  if(list.empty())for(int k=0;k<HomeAppliances;k++)list.push_back(k);
  return list;
}
void Editor::actionInner(Action a) {
  // The power menu: BACK (or HOME) closes it where it opened, before any appliance hears it.
  if(powerPrompt&&!poweringOff&&(a==Action::Back||a==Action::Home||a==Action::Dashboard||a==Action::Cancel)){powerPrompt=false;powerChoice=0;return;}
  // PARLIAMENT: after every action the session is written into the appliances it hosts again.
  if(parliamentMode&&!parliamentActing){parliamentActing=true;actionInner(a);parliamentActing=false;if(orchestraMode)orchestraAfterAction();else if(parliamentMode)parliamentAfterAction();return;}
  if(a==Action::Back&&recipeMenu){recipeMenu=false;return;}
  if(a==Action::Back&&orchestraMode){if(orchestraAction(a))return;}else
  if(a==Action::Back&&parliamentMode&&parliamentAction(a))return;   // (PARLIAMENT's, or the open seat's appliance's below)
  if(a==Action::Back&&granolaMode){granolaAction(a);return;}
  // (build 157) GRANOLA's LIFEBLOOD field: F1 (lit amber) returns to the track, as BACK does; F2 (dim) still steps on.
  if(a==Action::PrevTrack&&granolaMode&&page==Page::LifebloodField&&!shift&&!shift2){granolaAction(Action::Back);return;}
  if(a==Action::Back&&drumaticMode){drumaticAction(a);return;}
  if(a==Action::Back&&arsonistMode){arsonistAction(a);return;}
  if(a==Action::Back&&atticMode){atticAction(a);return;}
  if(a==Action::Back&&plexusMode){plexusAction(a);return;}
  if(a==Action::Back&&universeMode){universeAction(a);return;}
  if(a==Action::Back&&vaultMode){vaultAction(a);return;}
  if(a==Action::Back&&firefliesMode){firefliesAction(a);return;}
  if(a==Action::Back&&seanceMode){seanceAction(a);return;}
  if(a==Action::PrevTrack&&vaultMode&&!parliamentMode&&page==Page::LifebloodField&&!shift&&!shift2){vaultAction(Action::Back);return;}   // (F1, as in GRANOLA)
  if(a==Action::PrevTrack&&firefliesMode&&!parliamentMode&&page==Page::LifebloodField&&!shift&&!shift2){firefliesAction(Action::Back);return;}   // (likewise)
  if(a==Action::PrevTrack&&seanceMode&&!parliamentMode&&page==Page::LifebloodField&&!shift&&!shift2){seanceAction(Action::Back);return;}
  // The TRACKER's LIFEBLOOD: its inner pages return to the field, the field to the pattern.
  if(a==Action::Back&&trackerNetwork&&inLifeblood()){page=page==Page::LifebloodField?Page::Pattern:Page::LifebloodField;mixer=false;history.clear();return;}
  if(a==Action::Back){back();return;}
  Location before{page,mixer};bool wasFx=inFx(),wasLifeblood=inLifeblood(),wasStudio=inStudio(),wasHarvest=inHarvest();int trackBefore=track,columnBefore=column;
  std::string settingName,settingValue;bool setting=focusedSetting(settingName,settingValue);
  dispatch(a);
  if(page!=Page::Session)sessionEdit=false;
  // Stopping while a pattern waits for its bar: it loads at once.
  if(!playing&&queuedPattern>=0)loadPattern(queuedPattern);
  if(erasing&&(page!=Page::Pattern||mixer||editing))erasing=false;
  if(hasSelection()&&(page!=Page::Pattern||mixer||track!=trackBefore||column!=columnBefore||a==Action::Up||a==Action::Down)&&!editing&&!shift)selectAnchor=-1;
  // A value dialled on a settings page without its own slider: a large popup of it.
  if(setting&&page==before.page&&!mixer){
    std::string name,value;
    // (an instrument without its files: what it needs stays on the screen, not its name)
    const bool told=page==Page::Track&&trackField>=0&&trackField<TrackFields&&TrackFieldOrder[trackField]==3&&wholeWord(project,track,project.tracks[track].instrument);
    if(!told&&focusedSetting(name,value)&&name==settingName&&value!=settingValue){
      notice=name;noticeDetail=value;noticeMs=1000;noticeDetailSerial=++noticeSerial;
    }
  }
  Location after{page,mixer};
  if(after==before)return;
  if(before.page==Page::Appliances||after.page==Page::Appliances||wasFx!=inFx()||wasLifeblood!=inLifeblood()||wasStudio!=inStudio()||wasHarvest!=inHarvest()||splash){history.clear();return;}
  history.push_back(before);if(history.size()>32)history.erase(history.begin());
}
void Editor::settingsTab(int tab){
  deviceTab=tab;deviceItem=bluetoothItem=wifiItem=usbItem=0;
  page=tab==SettingsBluetooth?Page::Bluetooth:tab==SettingsWifi?Page::Wifi:Page::Device;
}
void Editor::leaveSettings(){
  // the tabs leave no steps behind them; from the home screen, home; else the DASHBOARD that opened them
  while(!history.empty()&&(history.back().page==Page::Device||history.back().page==Page::Bluetooth||history.back().page==Page::Wifi))history.pop_back();
  if(homeSettings){page=Page::Appliances;homeSettings=false;history.clear();return;}
  if(!history.empty()&&history.back().page==Page::Dashboard)history.pop_back();
  page=Page::Dashboard;
}
void Editor::back() {
  if(powerPrompt||poweringOff||exitStage!=ExitStage::None||page==Page::Appliances||splash)return;
  // Leave an in-place edit mode first; otherwise step back one page.
  if(inFx()&&fxLevelEdit){fxLevelEdit=false;return;}
  // (The Brick has no CANCEL: BACK does its work.) An open edit ends unwritten, as CANCEL ends it; ERASE ends.
  if(editing){editing=false;if(page==Page::Pattern&&!mixer)status="EDIT CANCELLED";return;}
  if(erasing){erasing=false;status="ERASE MODE OFF";return;}
  if(inSettings()){leaveSettings();return;}   // (the tabs are one place: BACK leaves them all)
  if(history.empty())return;
  auto to=history.back();history.pop_back();
  page=to.page;mixer=to.mixer;editing=fxLevelEdit=false;
  trackBanner=effectBanner=volumeBanner=false;notice.clear();
}
void Editor::dispatch(Action a) {
  if(poweringOff)return;
  // The appliance shell captures navigation before tracker shortcuts.
  if(updateDialog()&&a!=Action::PowerPrompt&&a!=Action::PowerConfirm){
    // The update dialog: YES / NO (left, right), Enter answers; a download cannot be interrupted.
    auto &u=update;
    if(a==Action::ShiftUp)shift=false;if(a==Action::Shift2Up)shift2=false;
    if(u.state==UpdateOffer::Offered){
      if(a==Action::Left||a==Action::Right)u.yes=!u.yes;
      else if(a==Action::Cancel)u.state=UpdateOffer::None;
      else if(a==Action::Enter){if(u.yes){u.state=UpdateOffer::Downloading;u.progress=0;++u.accepted;}else u.state=UpdateOffer::None;}
    } else if(u.state==UpdateOffer::NeedsInstaller||u.state==UpdateOffer::Failed){
      if(a==Action::Enter||a==Action::Cancel)u.state=UpdateOffer::None;
    }
    return;
  }
  if(page==Page::Appliances){
    if(a==Action::PowerPrompt||a==Action::PowerConfirm||powerPrompt){}
    else {
      if(a==Action::ShiftUp)shift=false;if(a==Action::Shift2Up)shift2=false;

      // Bank (a short press): the general settings.
      if(a==Action::Patterns){homeSettings=true;splash=false;settingsTab(SettingsScreen);return;}
      // The appliances, six to a page (two rows of three): TRACKER, FX RACK, LIFEBLOOD, RECORDER, HARVESTER, GRANOLA;
      // below them DRUMATIC and ARSONIST. Left / right within a row; up / down to the row above or below (past the last row of a
      // page, the next page's first).
      // (build 158) Only the appliances installed are shown: the grid is theirs, in order.
      {
        const auto list=homeList();const int n=int(list.size());
        int at=int(std::find(list.begin(),list.end(),applianceItem)-list.begin());if(at>=n)at=0;
        const int rows=(n+2)/3,row=at/3,inRow=std::min(3,n-row*3);
        if(a==Action::Left||a==Action::Right)at=row*3+(at%3+(a==Action::Right?1:inRow-1))%inRow;
        if(a==Action::Up||a==Action::Down){
          const int to=(row+(a==Action::Down?1:rows-1))%rows,count=std::min(3,n-to*3);
          at=to*3+std::min(at%3,count-1);
        }
        applianceItem=list[size_t(at)];
      }
      // USB DRIVE: FX RACK and LIFEBLOOD turn the bottom port into a USB host; the card stays the computer's.
      if(a==Action::Enter&&(applianceItem==1||applianceItem==2)&&studio&&studio->drive){notice="USB DRIVE IS ON";noticeMs=1600;++noticeSerial;return;}
      if(a==Action::Enter){
        if(applianceItem==15)openSeance();
        else if(applianceItem==14)openFireflies();
        else if(applianceItem==13)openOrchestra();
        else if(applianceItem==12)openVault();
        else if(applianceItem==11)openUniverse();
        else if(applianceItem==10)openPlexus();
        else if(applianceItem==9)openAttic();
        else if(applianceItem==8)openParliament();
        else if(applianceItem==7)openArsonist();
        else if(applianceItem==6)openDrumatic();
        else if(applianceItem==5)openGranola();
        else if(applianceItem==4)openHarvest();
        else if(applianceItem==3)openStudio();
        else if(applianceItem==2)openLifeblood();
        else {page=applianceItem?Page::FxAppliance:Page::Pattern;if(applianceItem&&!fxRack)fxRack=std::make_shared<FxRack>();}
        splash=false;}
      return;
    }
  }
  if(exitStage!=ExitStage::None){
    if(a==Action::ShiftUp)shift=false;if(a==Action::Shift2Up)shift2=false;
    if(exitStage==ExitStage::Saving)return;
    if(a==Action::Left||a==Action::Up)exitChoice=false;
    if(a==Action::Right||a==Action::Down)exitChoice=true;
    if(a==Action::Cancel){exitStage=ExitStage::None;return;}
    if(a==Action::Enter){
      // HARVESTER has nothing to save: kept samples are already in the archive.
      if(exitStage==ExitStage::Confirm&&exitChoice&&inHarvest()){exitStage=ExitStage::None;leaveAppliance();return;}
      if(exitStage==ExitStage::Confirm){if(!exitChoice)exitStage=ExitStage::None;else {exitStage=ExitStage::Save;exitChoice=false;playing=false;}}
      else if(!exitChoice)leaveAppliance();
      else {exitSaveRequested=true;exitStage=ExitStage::Saving;}
    }
    return;
  }
  // SETTINGS opened from the home screen: its own button (the one that opened it) closes it, as BACK and HOME do.
  if((a==Action::Home||a==Action::Dashboard||a==Action::Patterns)&&homeSettings){page=Page::Appliances;homeSettings=false;return;}
  if((a==Action::Home||a==Action::Dashboard)&&orchestraMode){if(orchestraAction(Action::Home))return;}else
  if((a==Action::Home||a==Action::Dashboard)&&parliamentMode&&parliamentAction(Action::Home))return;
  if((a==Action::Home||a==Action::Dashboard)&&granolaMode){granolaAction(Action::Home);return;}
  if((a==Action::Home||a==Action::Dashboard)&&drumaticMode){drumaticAction(Action::Home);return;}
  if((a==Action::Home||a==Action::Dashboard)&&arsonistMode){arsonistAction(Action::Home);return;}
  if((a==Action::Home||a==Action::Dashboard)&&atticMode){atticAction(a==Action::Dashboard?Action::Back:Action::Home);return;}   // (SHIFT + L2 as L2: the CHAIN)
  if((a==Action::Home||a==Action::Dashboard)&&vaultMode){vaultAction(a==Action::Dashboard?Action::Back:Action::Home);return;}
  if((a==Action::Home||a==Action::Dashboard)&&firefliesMode){firefliesAction(a==Action::Dashboard?Action::Back:Action::Home);return;}
  if((a==Action::Home||a==Action::Dashboard)&&seanceMode){seanceAction(a==Action::Dashboard?Action::Back:Action::Home);return;}
  if((a==Action::Home||a==Action::Dashboard)&&universeMode){universeAction(a==Action::Dashboard?Action::Back:Action::Home);return;}
  if((a==Action::Home||a==Action::Dashboard)&&plexusMode){plexusAction(a==Action::Dashboard?Action::Back:Action::Home);return;}
  if((a==Action::Home||a==Action::Dashboard)&&trackerNetwork&&inLifeblood()){page=page==Page::LifebloodField?Page::Pattern:Page::LifebloodField;mixer=false;return;}
  if((a==Action::Home||a==Action::Dashboard)&&inLifeblood()){lifebloodAction(Action::Home);return;}
  if((a==Action::Home||a==Action::Dashboard)&&inStudio()){studioAction(Action::Home);return;}
  if((a==Action::Home||a==Action::Dashboard)&&inHarvest()){harvestAction(Action::Home);return;}
  if(a==Action::Home&&inFx()){fxAction(a);return;}
  if(a==Action::Dashboard&&inFx()){fxAction(Action::Home);return;}
  if(a==Action::Home){
    page=Page::Pattern;editing=mixer=powerPrompt=false;powerChoice=0;
    trackBanner=effectBanner=volumeBanner=false;notice.clear();return;
  }
  if(a==Action::Dashboard){
    page=page==Page::Dashboard?Page::Pattern:Page::Dashboard;
    editing=mixer=powerPrompt=trackBanner=effectBanner=volumeBanner=false;powerChoice=0;notice.clear();return;
  }
  if(a==Action::PowerPrompt) {
    if(!powerPrompt){powerPrompt=true;powerChoice=0;trackBanner=false;}
    return;
  }
  if(a==Action::PowerConfirm) {
    if(powerPrompt) {
      if(powerChoice>0){poweringOff=true;rebooting=powerChoice==2;playing=false;}
      else powerPrompt=false;
    }
    return;
  }
  if(powerPrompt) {
    if(a==Action::Left || a==Action::Up)powerChoice=std::max(0,powerChoice-1);
    if(a==Action::Right || a==Action::Down)powerChoice=std::min(2,powerChoice+1);
    if(a==Action::ShiftUp)shift=false;
    if(a==Action::Shift2Up)shift2=false;
    return;
  }
  // SETTINGS opened from the home screen: no appliance is open behind it, so what its pages use is all there is.
  if(homeSettings)switch(a){
    case Action::ShiftDown:case Action::ShiftUp:shift=a==Action::ShiftDown;return;
    case Action::Shift2Down:case Action::Shift2Up:shift2=a==Action::Shift2Down;return;
    case Action::Up:case Action::Down:case Action::Left:case Action::Right:case Action::Enter:case Action::Cancel:
    case Action::PrevTrack:case Action::NextTrack:break;
    case Action::ColumnSettings:a=Action::Cancel;break;
    default:return;
  }
  if (a == Action::ShiftDown || a == Action::ShiftUp) {
    if(a==Action::ShiftDown&&!shift&&shift2){
      exitStage=ExitStage::Confirm;exitChoice=false;trackBanner=effectBanner=volumeBanner=false;notice.clear();
    }
    shift = a == Action::ShiftDown;
    return;
  }
  if (a == Action::Shift2Down || a == Action::Shift2Up) {
    shift2 = a == Action::Shift2Down;
    return;
  }

  // RECIPE: Shift + Right on the INST column lists the instrument's families; Enter picks one for X.
  if(recipeMenu&&project.tracks[track].instrument>=Instruments)recipeMenu=false;
  if(recipeMenu){
    const int slot=project.tracks[track].instrument,count=1+int(engineFamilies(trackPatch(project,track,slot).engine).size());
    if(a==Action::Up||a==Action::Down)recipeItem=(recipeItem+(a==Action::Down?1:count-1))%count;
    if(a==Action::Left||a==Action::Right)recipeItem=std::clamp(recipeItem+(a==Action::Right?7:-7),0,count-1);   // a page at a time
    if(a==Action::Enter){
      auto &c=recipeChoice[size_t(track)][size_t(slot)];c.engine=trackPatch(project,track,slot).engine;
      c.family=recipeItem?engineFamilies(c.engine)[size_t(recipeItem-1)]:std::string();
      notice="RECIPE";noticeDetail=c.family.empty()?"ANY":c.family;noticeMs=1200;noticeDetailSerial=++noticeSerial;
      recipeMenu=false;
    }
    if(a==Action::Cancel)recipeMenu=false;
    return;
  }
  if(shift&&!shift2&&a==Action::Right&&page==Page::Pattern&&column==1&&!editing&&!mixer&&project.tracks[track].instrument<Instruments){
    const int slot=project.tracks[track].instrument;const auto &list=engineFamilies(trackPatch(project,track,slot).engine);
    auto current=recipeFamily(track,slot);auto at=std::find(list.begin(),list.end(),current);
    recipeItem=current.empty()||at==list.end()?0:1+int(at-list.begin());recipeMenu=true;return;
  }
  // Shift + A: arm / disarm the STUDIO recorder, from any page of TRACKER, FX RACK, LIFEBLOOD or GRANOLA.
  if(a==Action::ColumnSettings&&shift){
    if(recordSource()>=0){++recordRequests;return;}
  }
  if(inFx()){fxAction(a);return;}
  // PARLIAMENT first: its pages, and what it keeps for itself on a seat's; the rest is the seat's appliance's.
  if(orchestraMode){if(orchestraAction(a))return;}else if(parliamentMode&&parliamentAction(a))return;
  // GRANOLA's own pages; on its LIFEBLOOD page LIFEBLOOD's controls take over (BACK returns).
  if(granolaMode&&(!inLifeblood()||a==Action::Mixer)){granolaAction(a);return;}
  if(drumaticMode&&(!inLifeblood()||a==Action::Mixer)){drumaticAction(a);return;}
  if(arsonistMode){arsonistAction(a);return;}
  if(atticMode){atticAction(a);return;}
  if(plexusMode){plexusAction(a);return;}
  if(universeMode){universeAction(a);return;}
  if(vaultMode&&(!inLifeblood()||a==Action::Mixer)){vaultAction(a);return;}   // (LIFEBLOOD's pages: LIFEBLOOD's controls)
  if(firefliesMode&&(!inLifeblood()||a==Action::Mixer)){firefliesAction(a);return;}
  if(seanceMode&&(!inLifeblood()||a==Action::Mixer)){seanceAction(a);return;}
  // The TRACKER's LIFEBLOOD: FUNC + bottom-middle opens the tracker's MIXER (BACK from it, the pattern).
  if(trackerNetwork&&inLifeblood()&&a==Action::Mixer){page=Page::Mixer;mixer=true;editing=trackBanner=effectBanner=false;mixerPage=mixerTrack/6;history.clear();return;}
  if(inLifeblood()){lifebloodAction(a);return;}
  if(inStudio()){studioAction(a);return;}
  if(inHarvest()){harvestAction(a);return;}

  if(shift && page==Page::Pattern && !mixer && (a==Action::Up || a==Action::Down)) {
    const int delta=a==Action::Up?12:-12;
    auto &t=project.tracks[track];bool any=false;
    auto fits=[&](int note) {return note<0 || (note+delta>=0 && note+delta<=119);};
    for(int r=0;r<columnLength(t,0);r++) {
      any |= t.steps[r].note>=0;
      if(!fits(t.steps[r].note)){status="OCTAVE LIMIT - NOTES UNCHANGED";return;}
    }
    if(editing && row<columnLength(t,0)) {
      any |= pending.note>=0;
      if(!fits(pending.note)){status="OCTAVE LIMIT - NOTES UNCHANGED";return;}
    }
    if(!any){status="NO NOTES TO TRANSPOSE";return;}
    checkpoint();
    for(int r=0;r<columnLength(t,0);r++)if(t.steps[r].note>=0)t.steps[r].note+=delta;
    if(editing && row<columnLength(t,0) && pending.note>=0)pending.note+=delta;
    status=delta>0?"TRACK OCTAVE UP - UNDO AVAILABLE":"TRACK OCTAVE DOWN - UNDO AVAILABLE";
    return;
  }
  if (a == Action::TrackSettings && shift) {
    checkpoint();
    project.tracks[track]=Track{};
    ++project.trackReset[track];
    editing=effectBanner=false;
    notice="TRACK "+std::to_string(track+1)+" CLEARED";
    ++noticeSerial;
    status="TRACK CLEARED - UNDO AVAILABLE";
    return;
  }
  if (a == Action::Play) {
    playing = !playing;
    status = playing ? "PLAYING" : "STOPPED";
    return;
  }
  if(a==Action::ColumnSettings) {
    if(page==Page::Pattern && !mixer){page=Page::Column;columnField=0;editing=effectBanner=trackBanner=false;return;}
    if(page==Page::Column){page=Page::Pattern;return;}
    a=Action::Cancel;
  }
  if(a==Action::Play){playing=!playing;return;}
  // Y: LIFEBLOOD over the twelve tracks; SHIFT + Y: the master effects.
  if(a==Action::Master&&!shift&&page!=Page::Master&&!inFx()&&!inLifeblood()){openTrackerLifeblood();return;}
  if(a==Action::Mixer){page=page==Page::Mixer?Page::Pattern:Page::Mixer;mixer=page==Page::Mixer;editing=trackBanner=effectBanner=false;mixerPage=mixerTrack/6;return;}
  if (a == Action::Session || a == Action::Master || a==Action::Patterns) {
    Page target = a == Action::Session ? Page::Sessions : a==Action::Patterns?Page::Patterns:Page::Master;
    page = a==Action::Session && page==Page::Session?Page::Sessions:page == target ? Page::Pattern : target;
    editing = mixer = trackBanner = effectBanner = false;
    return;
  }
  if(a==Action::Undo || a==Action::Redo) {undo(a==Action::Redo);return;}
  if(page==Page::Dashboard){
    if(a==Action::Cancel){page=Page::Pattern;return;}
    if(a==Action::Left)dashboardItem=(dashboardItem+4)%5;
    if(a==Action::Right)dashboardItem=(dashboardItem+1)%5;
    if(a==Action::Up||a==Action::Down){int target=dashboardItem+(dashboardItem<3?3:-3);if(target<5)dashboardItem=target;}
    if(a==Action::Enter){
      const Page targets[]={Page::Pattern,Page::Mixer,Page::Master,Page::GlobalInserts,Page::Device};
      page=targets[dashboardItem];editing=false;mixer=page==Page::Mixer;if(page==Page::Device)settingsTab(SettingsScreen);
      if(mixer)mixerPage=mixerTrack/6;
    }return;
  }
  if(page==Page::GlobalInserts){
    if(a==Action::Cancel){page=Page::Dashboard;return;}
    if(a==Action::Up||a==Action::Down)globalInsertItem=(globalInsertItem+(a==Action::Down?1:GlobalInsertCount-1))%GlobalInsertCount;
    int bit=int(globalInsertTypes()[globalInsertItem]);
    if(a==Action::Enter)device.disabledInserts.flip(bit);
    if(a==Action::Left)device.disabledInserts.set(bit);
    if(a==Action::Right)device.disabledInserts.reset(bit);
    return;
  }
  if(inSettings()){
    if(a==Action::Cancel){leaveSettings();return;}
    if(a==Action::PrevTrack||a==Action::NextTrack){settingsTab((deviceTab+(a==Action::NextTrack?1:SettingsTabs-1))%SettingsTabs);return;}
  }
  if(page==Page::Device&&deviceTab==SettingsUsb){   // USB AUDIO IN and USB DRIVE
    if(a==Action::Up||a==Action::Down){usbItem=1-usbItem;return;}
    if(usbItem==1){   // the whole SD card, seen by the computer the Brick is connected to (RECORDER's settings have it too)
      const bool on=studio&&studio->drive;
      if(a==Action::Enter||(a==Action::Right&&!on)||(a==Action::Left&&on))driveRequest=on?2:1;
      return;
    }
    if(a==Action::Enter)device.usbAudio=!device.usbAudio;
    if(a==Action::Left)device.usbAudio=false;
    if(a==Action::Right)device.usbAudio=true;
    return;
  }
  if(page==Page::Device){
    if(a==Action::Up||a==Action::Down){deviceItem=(deviceItem+(a==Action::Down?1:2))%3;return;}   // BRIGHTNESS, SCREEN OFF, POWER OFF
    if(deviceItem==1||deviceItem==2){   // minutes in fives; the screen goes dark first, so POWER OFF follows SCREEN OFF up
      if(a!=Action::Left&&a!=Action::Right)return;int d=(a==Action::Right?1:-1)*IdleStep*(shift?2:1);
      if(deviceItem==1)device.screenMinutes=uint8_t(std::clamp(int(device.screenMinutes)+d,ScreenOffMin,ScreenOffMax));
      else device.powerMinutes=uint8_t(std::clamp(int(device.powerMinutes)+d,std::max(PowerOffMin,int(device.screenMinutes)),PowerOffMax));
      device.powerMinutes=uint8_t(std::max(device.powerMinutes,device.screenMinutes));return;
    }
    if(a==Action::Left||a==Action::Right){int d=a==Action::Right?1:-1;device.brightness=std::clamp(int(device.brightness)+d*(shift?10:5),0,100);}return;
  }
  if(page==Page::Wifi){
    const int count=WifiRows+(wifi.enabled?int(wifiView.networks.size()):0);
    if(a==Action::Up||a==Action::Down){wifiItem=(wifiItem+(a==Action::Down?1:count-1))%count;return;}
    wifiItem=std::min(wifiItem,count-1);
    if(wifiItem==0){
      if(a==Action::Enter)wifi.enabled=!wifi.enabled;
      if(a==Action::Left)wifi.enabled=false;
      if(a==Action::Right)wifi.enabled=true;
      return;
    }
    if(wifiItem==WifiFindItem){if(a==Action::Enter&&update.find!=UpdateOffer::Looking){update.find=UpdateOffer::Looking;++update.finds;}return;}
    if(a!=Action::Enter)return;
    const auto n=wifiView.networks[size_t(wifiItem-WifiRows)];
    if(n.ssid==wifi.ssid){   // the network in use: leave and forget it
      wifi.ssid.clear();wifi.passphrase.clear();++wifiJoins;
      say("WI-FI: "+n.ssid+" FORGOTTEN");noticeMs=1400;++noticeSerial;return;
    }
    if(!n.supported){say("WI-FI: THIS KIND OF NETWORK IS NOT SUPPORTED");noticeMs=1600;++noticeSerial;return;}
    if(!n.secured){wifi.ssid=n.ssid;wifi.passphrase.clear();++wifiJoins;return;}
    wifiKeyboard=WifiKeyboard{};wifiKeyboard.network=n.ssid;page=Page::WifiPassword;
    return;
  }
  if(page==Page::WifiPassword){
    auto &k=wifiKeyboard;
    if(a==Action::Cancel){page=Page::Wifi;k=WifiKeyboard{};return;}
    auto width=[&](int row){return row<WifiKeyRows?int(std::strlen(wifiKeyRow(k.page,row))):int(WifiWideKeys);};
    if(a==Action::Up||a==Action::Down){
      int was=width(k.row);k.row=(k.row+(a==Action::Down?1:WifiKeyRows))%(WifiKeyRows+1);
      k.column=std::min(width(k.row)-1,k.column*width(k.row)/std::max(1,was));   // (about the same place across)
      return;
    }
    if(a==Action::Left||a==Action::Right){int w=width(k.row);k.column=(k.column+(a==Action::Right?1:w-1))%w;return;}
    if(a!=Action::Enter)return;
    if(k.row<WifiKeyRows){if(k.typed.size()<63)k.typed+=wifiKeyRow(k.page,k.row)[k.column];return;}
    switch(k.column){
      case WifiKeyPage:k.page=(k.page+1)%WifiKeyPages;return;
      case WifiKeySpace:if(k.typed.size()<63)k.typed+=' ';return;
      case WifiKeyDelete:if(!k.typed.empty())k.typed.pop_back();return;
      default:
        if(k.typed.size()<8){say("8 CHARACTERS AT LEAST");noticeMs=1400;++noticeSerial;return;}
        wifi.ssid=k.network;wifi.passphrase=k.typed;wifi.enabled=true;++wifiJoins;
        page=Page::Wifi;wifiItem=0;k=WifiKeyboard{};
        return;
    }
  }
  if(page==Page::Bluetooth){
    const int count=bluetoothCount(),step=a==Action::Right?1:a==Action::Left?-1:0;
    if(a==Action::Up||a==Action::Down){bluetoothItem=(bluetoothItem+(a==Action::Down?1:count-1))%count;return;}
    bluetoothItem=std::min(bluetoothItem,count-1);
    const auto listed=bluetoothListed();const int toggle=bluetoothItem-BluetoothRows-int(listed.size());
    if(bluetoothItem==0||toggle>=0){
      bool *flag[]={&bluetooth.clockOut,&bluetooth.notesOut,&bluetooth.followClock};bool &f=bluetoothItem==0?bluetooth.enabled:*flag[std::min(toggle,BluetoothToggles-1)];
      if(a==Action::Enter)f=!f;else if(step)f=step>0;
      return;
    }
    if(step||(a==Action::Enter&&bluetoothItem==BluetoothSideItem)){   // MIDI | AUDIO
      const int side=step?(step>0?BluetoothSound:BluetoothMidi):1-bluetoothSide;
      if(side!=bluetoothSide){bluetoothSide=side;bluetoothItem=std::min(bluetoothItem,BluetoothSearchItem);}
      return;
    }
    if(bluetoothItem==BluetoothSearchItem){   // SEARCH: look for a while (not for speakers while two play: there is no room, and looking breaks their sound up)
      if(a!=Action::Enter)return;
      int there=0;for(auto &v:bluetoothView.devices)there+=v.audio&&v.connected;
      if(bluetoothSide==BluetoothSound&&there>=2){notice="TWO SPEAKERS PLAY ALREADY";noticeMs=1600;++noticeSerial;return;}
      ++bluetoothSearch;return;
    }
    if(a==Action::Enter){
      const auto &d=bluetoothView.devices[size_t(listed[size_t(bluetoothItem-BluetoothRows)])];
      bluetoothCommand.serial++;bluetoothCommand.address=d.address;bluetoothCommand.type=d.type;
      bluetoothCommand.connect=!(d.connected||d.connecting);
      if(d.audio){   // a speaker: the stereo output goes there (and comes back to it whenever it is on); again: not any more
        bluetoothCommand.type=0;
        // (build 158) two speakers at once: a third waits until one is let go
        auto &sp=bluetooth.speakers;
        if(bluetoothCommand.connect){
          if(std::find(sp.begin(),sp.end(),d.address)==sp.end()){
            // only the speakers there count: one chosen earlier but off or out of reach gives up its place
            auto there=[&](const std::string &a){for(auto &v:bluetoothView.devices)if(v.address==a&&(v.connected||v.connecting))return true;return false;};
            for(size_t k=sp.size();k-->0&&sp.size()>=2;)if(!there(sp[k]))sp.erase(sp.begin()+long(k));
            if(sp.size()>=2){bluetoothCommand.serial--;notice="TWO SPEAKERS PLAY ALREADY";noticeMs=1600;++noticeSerial;return;}
            sp.push_back(d.address);
          }
        }else sp.erase(std::remove(sp.begin(),sp.end(),d.address),sp.end());
      }
      else if(bluetoothCommand.connect&&!d.host){bluetooth.remembered=d.address;bluetooth.rememberedType=d.type;}
      else if(bluetooth.remembered==d.address)bluetooth.remembered.clear();
    }
    return;
  }
  if(page==Page::Mixer){
    if(a==Action::Cancel){if(editing)editing=false;else {page=Page::Pattern;mixer=false;}return;}
    if(a==Action::Enter){editing=!editing;return;}
    if(a==Action::PrevTrack||a==Action::NextTrack){mixerPage=1-mixerPage;mixerTrack=mixerPage*6+mixerTrack%6;editing=false;return;}
    if(editing){
      auto &t=project.tracks[mixerTrack];
      if(a==Action::Up||a==Action::Down||a==Action::Left||a==Action::Right){
        checkpoint();if(mixerField==0){if(a==Action::Up||a==Action::Down)t.level=std::clamp(int(t.level)+(a==Action::Up?1:-1)*(shift?10:1),0,100);}
        else if(mixerField==1)t.mute=!t.mute;else t.solo=!t.solo;
      }
    }else{
      if(a==Action::Left||a==Action::Right)mixerTrack=mixerPage*6+(mixerTrack%6+(a==Action::Right?1:5))%6;
      if(a==Action::Up||a==Action::Down)mixerField=(mixerField+(a==Action::Down?1:2))%3;
    }return;
  }
  if(page==Page::Patterns){
    if(a==Action::Cancel){page=Page::Pattern;return;}
    if(a==Action::Left)patternSlot=patternSlot/8*8+(patternSlot+7)%8;
    if(a==Action::Right)patternSlot=patternSlot/8*8+(patternSlot+1)%8;
    if(a==Action::Up)patternSlot=(patternSlot+TrackerPatterns-8)%TrackerPatterns;
    if(a==Action::Down)patternSlot=(patternSlot+8)%TrackerPatterns;
    if(a==Action::Enter){page=Page::PatternSettings;sessionField=0;}return;
  }
  if(page==Page::PatternSettings){
    if(a==Action::Cancel){page=Page::Patterns;return;}
    if(a==Action::Up||a==Action::Down)sessionField=(sessionField+(a==Action::Down?1:2))%3;
    if(a==Action::Left||a==Action::Right){
      if(patternSlot==activePattern||(activePattern<0&&patternSlot==0))checkpoint();
      int d=a==Action::Right?1:-1;auto &o=(patternSlot==activePattern||(activePattern<0&&patternSlot==0))?patternOverrides:patterns[patternSlot].overrides;
      if(sessionField==0){int v=o.bpm?o.bpm-29:0;v=(v+d+272)%272;o.bpm=v?v+29:0;}
      if(sessionField==1){int v=o.scale==255?0:o.scale+1;v=(v+d+Scales+1)%(Scales+1);o.scale=v?v-1:255;}
      if(sessionField==2){int v=o.root==255?0:o.root+1;v=(v+d+13)%13;o.root=v?v-1:255;}
      if(patternSlot==activePattern||(activePattern<0&&patternSlot==0))applyMusicalSettings();dirty=true;
    }return;
  }
  if(page==Page::Sessions) {
    // + above the slots: ENTER clears the TRACKER to a blank slate, as leaving it and coming back does
    if(sessionNew){
      if(a==Action::Down||a==Action::Left||a==Action::Right)sessionNew=false;
      else if(a==Action::Cancel){sessionNew=false;page=Page::Pattern;}
      else if(a==Action::Enter){leaveAppliance();page=Page::Pattern;splash=false;notice="NEW SESSION";noticeDetail.clear();noticeMs=1000;++noticeSerial;}
      return;
    }
    if(a==Action::Up&&sessionSlot<8){sessionNew=true;return;}
    if(a==Action::Cancel){page=Page::Pattern;return;}
    if(a==Action::Left)sessionSlot=(sessionSlot/8)*8+(sessionSlot+7)%8;
    if(a==Action::Right)sessionSlot=(sessionSlot/8)*8+(sessionSlot+1)%8;
    if(a==Action::Up)sessionSlot=(sessionSlot+56)%64;
    if(a==Action::Down)sessionSlot=(sessionSlot+8)%64;
    if(a==Action::Enter){page=Page::Session;sessionField=0;sessionEdit=false;}
    return;
  }
  // ERASE mode: Shift+Enter on any column of the spreadsheet.
  if(page==Page::Pattern&&!editing&&!mixer&&shift&&a==Action::Enter){
    erasing=!erasing;status=erasing?"ERASE MODE - ENTER CLEARS  SHIFT+ENTER EXITS":"ERASE MODE OFF";return;
  }
  if(erasing&&page==Page::Pattern&&!mixer){
    if(a==Action::Cancel){erasing=false;status="ERASE MODE OFF";return;}
    if(a==Action::Enter){eraseCell();return;}
  }
  // FUNC + short X on the instrument column: hear the sound hold X drew for the track
  // instrument, on the root note of the scale in octave 4 (D4 in D). Nothing is redrawn.
  if(shift2&&!shift&&!editing&&!mixer&&page==Page::Pattern&&column==1&&a==Action::RandomizerOptions){
    auto slot=int(project.tracks[track].instrument);const auto &patch=trackPatch(project,track,slot);
    auditionRoot=true;++auditionSerial;
    notice="INSTRUMENT "+std::to_string(slot+1)+" ON "+noteName(60+project.root%12);
    noticeDetail=std::string(instrumentName(patch.engine))+" / "+patchFamily(patch);
    noticeMs=1200;noticeDetailSerial=++noticeSerial;return;
  }
  // FUNC + hold X on the instrument column: per-row variations of the rows' instruments
  // (pitch and tuning kept). With rows selected, only those rows; editing, the edited row.
  if(shift2&&!shift&&!mixer&&page==Page::Pattern&&column==1&&a==Action::RandomizeColumn){
    if(editing)varyPendingInstrument();else varyInstrumentRows();
    return;
  }
  if(editing&&page==Page::Pattern&&(a==Action::RandomizerOptions||a==Action::RandomizeColumn)){
    if(a==Action::RandomizerOptions)randomizeEventParameter(false);
    else if(fxColumn()&&!conditionField()){if(shift)randomizePendingEffect();else randomizePendingParameters();}
    else if(fxColumn())randomizeEventParameter(shift);
    else if(shift)randomizeEventParameter(true);
    return;
  }
  if(a==Action::RandomizerOptions) {
    page=page==Page::Randomizer?Page::Pattern:Page::Randomizer;
    editing=mixer=effectBanner=trackBanner=false;return;
  }
  if(page==Page::Randomizer) {
    if(a==Action::Cancel || a==Action::Enter){page=Page::Pattern;return;}
    if(a==Action::Up || a==Action::Down)randomizerField^=1;
    if(a==Action::Left || a==Action::Right) {
      auto &value=density[track][column];
      if(randomizerField==0)value^=EuclideanMode;
      else value=uint8_t((value&EuclideanMode)|std::clamp(densityPercent(value)+(a==Action::Right?1:-1)*(shift?10:1),0,100));
    }
    if(a==Action::RandomizeColumn){page=Page::Pattern;randomizeColumn();}
    return;
  }
  if(a==Action::TrackSettings) {
    page=page==Page::Track?Page::Pattern:Page::Track;
    editing=mixer=effectBanner=trackBanner=false;return;
  }
  if(editing&&page==Page::Pattern&&(a==Action::PrevTrack||a==Action::NextTrack)){
    bool onCondition=column==0&&conditionField();
    eventTab=(eventTab+(a==Action::NextTrack?1:eventTabCount()-1))%eventTabCount();effectBanner=false;
    eventField=onCondition?fieldCount()-1:std::clamp(eventField,0,fieldCount()-(column==0?2:1));   // (NOTE: CONDITION keeps its place)
    if(fieldGreyed(eventField))eventField=0;return;
  }
  if(shift2&&!shift&&!editing&&!mixer&&page==Page::Pattern&&(a==Action::PrevTrack||a==Action::NextTrack)){
    int last=columnLength(project.tracks[track],column)-1;
    if(!hasSelection())selectAnchor=row;
    row=std::clamp(row+(a==Action::NextTrack?1:-1),0,last);
    status=std::to_string(selectionLast()-selectionFirst()+1)+" ROWS SELECTED - ENTER EDITS ALL";return;
  }
  if(shift&&!editing&&!mixer&&page==Page::Pattern&&(a==Action::PrevTrack||a==Action::NextTrack)){
    rotateColumn(a==Action::NextTrack?1:-1);return;
  }
  if((a==Action::PrevTrack || a==Action::NextTrack) && page!=Page::Master) {
    editing=false; track=(track+(a==Action::PrevTrack?Tracks-1:1))%Tracks;
    row=std::min(row,columnLength(project.tracks[track],column)-1);trackBanner=true;return;
  }
  if(page==Page::Column) {
    if(a==Action::Cancel || a==Action::Enter){page=Page::Pattern;return;}
    if(a==Action::Up || a==Action::Down)columnField=(columnField+(a==Action::Down?1:2))%3;
    if(a==Action::Left || a==Action::Right){
      checkpoint();auto &t=project.tracks[track];auto &s=t.columns[column];int d=a==Action::Right?1:-1;
      if(columnField==0)s.length=(int(s.length)+d+17)%17;
      if(columnField==1){int i=s.clock==255?0:s.clock+1;i=(i+d+7)%7;s.clock=i?i-1:255;}
      if(columnField==2){int i=s.direction==255?0:s.direction+1;i=(i+d+Directions+1)%(Directions+1);s.direction=i?i-1:255;}
      row=std::min(row,columnLength(t,column)-1);
    }
    return;
  }
  if(page==Page::Track) {
    if(a==Action::Cancel) {page=Page::Pattern;return;}
    if(a==Action::Up || a==Action::Down) trackField=(trackField+(a==Action::Down?1:TrackFields-1))%TrackFields;
    if(a==Action::Left || a==Action::Right) {
      checkpoint();auto &t=project.tracks[track];int d=a==Action::Right?1:-1;
      auto change=[&](uint8_t &v,int lo,int hi,int delta) {v=std::clamp(int(v)+delta,lo,hi);};
      const int setting=TrackFieldOrder[std::clamp(trackField,0,TrackFields-1)];
      switch(setting) {
        case 0: change(t.length,1,PatternRows,d);row=std::min(row,columnLength(t,column)-1);break;
        case 1: change(t.clock,0,5,d);break;
        case 2: t.direction=(t.direction+d+Directions)%Directions;break;
        case 3: change(t.instrument,0,Instruments-1,d);if(const char *w=wholeWord(project,track,t.instrument)){notice=w;noticeMs=1600;++noticeSerial;}break;
        case 4: change(t.level,0,100,d*(shift?10:1));break;
        case 5: t.pan=std::clamp(int(t.pan)+d*(shift?20:2),-100,100);break;
        case 6:case 7:case 8: change(t.macroSend[setting-6],0,100,d*(shift?10:1));break;
        case 9: change(t.delaySend,0,100,d*(shift?10:1));break;
        case 10: change(t.reverbSend,0,100,d*(shift?10:1));break;
        case 11: t.out=uint8_t(trackOutStep(t.out,d,speakerMap.present));break;   // OUT: the channels an output plays
      }
    }
    return;
  }
  if(page==Page::Macro){
    if(a==Action::Cancel||a==Action::Enter||a==Action::TrackSettings){page=Page::Track;return;}
    if(a==Action::Up||a==Action::Down)macroField=(macroField+(a==Action::Down?1:8))%9;
    if(a==Action::Left||a==Action::Right){
      checkpoint();auto &t=project.tracks[track];int mask=1<<macroModule;
      if(macroField==0){if(a==Action::Left)t.macroOverride&=~mask;else{if(!(t.macroOverride&mask))t.macros[macroModule]=project.master.macros[macroModule];t.macroOverride|=mask;}}
      else{if(!(t.macroOverride&mask))t.macros[macroModule]=project.master.macros[macroModule];t.macroOverride|=mask;auto &v=t.macros[macroModule].value[macroField-1];v=std::clamp(int(v)+(a==Action::Right?1:-1)*(shift?10:1),0,100);}
    }return;
  }
  if (page == Page::Session && (a == Action::PrevTrack || a == Action::NextTrack)) {   // F1 / F2: SESSION and SPEAKERS
    sessionSpeakers = !sessionSpeakers; sessionEdit = false; return;
  }
  if (page == Page::Session && sessionSpeakers && a != Action::Cancel) { bool moved = false; speakersAction(trackerSpeakers, trackerSpeakersField, a, moved); return; }
  if (page != Page::Pattern) {
    if (a == Action::Cancel && page==Page::Session && sessionEdit) { sessionEdit = false; return; }
    if (a == Action::Cancel) { page = page==Page::Session?Page::Sessions:Page::Pattern; return; }
    int d = (a == Action::Up || a == Action::Right || a == Action::NextTrack) ? 1 : -1;
    if (page == Page::Master) {
      if (a == Action::NextTrack || a == Action::PrevTrack)
        {masterModule = masterPageModule((masterPageIndex(masterModule)+d+MasterPages)%MasterPages);masterParameter=std::min(masterParameter,masterRows(masterModule)-1);}
      else if (a == Action::Up || a == Action::Down)
        masterParameter=(masterParameter+(a==Action::Down?1:masterRows(masterModule)-1))%masterRows(masterModule);
      else if (a == Action::Left || a == Action::Right) {
        checkpoint();
        masterRowStep(project.master,masterModule,masterParameter,d,shift);
      }
    } else {
      // The cross moves between TEMPO, SCALE, ROOT NOTE, SWITCH QUANTIZE and the die beside
      // SCALE / ROOT NOTE (RIGHT from either). START puts the selected value in edit mode,
      // where LEFT / RIGHT change it, and START or A leave it; START on the die rolls.
      bool dieRow = sessionField == 1 || sessionField == 2 || sessionField == SessionDie;
      if (a == Action::RandomizeColumn && dieRow) { sessionEdit = false; rollScaleAndRoot(); return; }
      if (sessionEdit && a == Action::Enter) { sessionEdit = false; return; }
      if (a == Action::Up || a == Action::Down) {
        sessionEdit = false;
        if (sessionField == SessionDie) sessionField = a == Action::Up ? 0 : 3;
        else sessionField = (sessionField - d + SessionFields) % SessionFields;
        return;
      }
      if (!sessionEdit) {
        if (a == Action::Enter) { if (sessionField == SessionDie) rollScaleAndRoot(); else sessionEdit = true; }
        else if (a == Action::Right && (sessionField == 1 || sessionField == 2)) { sessionDieFrom = sessionField; sessionField = SessionDie; }
        else if (a == Action::Left && sessionField == SessionDie) sessionField = sessionDieFrom;
        return;
      }
      if (a == Action::Left || a == Action::Right) {
        checkpoint();
        if (sessionField == 0) sessionDefaults.bpm = std::clamp(int(sessionDefaults.bpm) + d, TempoMin, TempoMax);
        if (sessionField == 1) sessionDefaults.scale = (sessionDefaults.scale + d + Scales) % Scales;
        if (sessionField == 2) sessionDefaults.root = (sessionDefaults.root + d + 12) % 12;
        if (sessionField == 3) sessionDefaults.quantize = uint8_t((sessionDefaults.quantize + d + PatternQuantizeModes) % PatternQuantizeModes);
        applyMusicalSettings();
      }
    }
    return;
  }
  if (a == Action::RandomizeColumn) {
    editing = false;
    randomizeColumn();
    return;
  }
  if (a == Action::PrevTrack || a == Action::NextTrack) {
    editing = false;
    track = (track + (a == Action::PrevTrack ? 11 : 1)) % 12;
    trackBanner = true;
    return;
  }

  if (a == Action::Cancel) {
    if(!editing&&hasSelection()){selectAnchor=-1;status="SELECTION CLEARED";return;}
    editing = false;
    status = "EDIT CANCELLED";
    return;
  }
  if (editing) {
    // LEFT / RIGHT select a field of the tab (its value fields, then its CONDITION), UP / DOWN
    // change the selected field, START commits the step, A cancels it.
    Step before=pending;
    if (a == Action::Enter) {
      closeEdit();
      return;
    } else if (a == Action::Left || a == Action::Right) {
      int d=a==Action::Right?1:-1;
      int f=eventField+d;
      while(f>=0&&f<fieldCount()&&fieldGreyed(f))f+=d;   // (ANY: the other targets; RANDOM: SEMITONES)
      if(f>=0&&f<fieldCount())eventField=f;
      return;
    } else if(conditionField()&&(a==Action::Up||a==Action::Down)){
      int d=a==Action::Up?1:-1;
      auto &c=parameterCondition(pending,column,paramTab());c=cycleCondition(std::clamp(cycleConditionIndex(c)+d*(shift?8:1),0,CycleConditions-1));
      // The chosen condition, large, like every other field's value.
      notice=std::string(lockTab()>=0?noteParameterName(lockTab()):lengthTab()?(column==0?"NOTE LENGTH":"FX "+std::to_string(column-1)+" LENGTH"):randomTab()?"FX "+std::to_string(column-1)+" RANDOM":lfoTab()?"FX "+std::to_string(column-1)+" LFO":columnName(column))+" CONDITION";
      noticeDetail=conditionText(c);noticeMs=1000;noticeDetailSerial=++noticeSerial;
    } else if (a == Action::Up || a == Action::Down) {
      int d = a == Action::Up ? 1 : -1;
      if(lockTab()>=0){
        // TRACK (the track's value) sits below 0: UP from it starts at the track's value.
        auto &v=pending.locks[lockTab()];
        if(v==Inherit){if(d>0)v=uint8_t(noteParameterDefault(project.tracks[track],lockTab()));}
        else if(d<0&&v==0)v=Inherit;
        else v=uint8_t(std::clamp(int(v)+d*(shift?10:1),0,100));
      }
      else if(lengthTab()&&column==0)pending.length=uint8_t(std::clamp(int(pending.length)+d*(shift?4:1),1,MaxNoteLength));
      else if(lengthTab()){auto &n=pending.fx[column-2].length;n=uint8_t(std::clamp(int(n)+d*(shift?4:1),1,MaxFxLength));}
      else if(randomTab()){auto &f=pending.fx[column-2];if(f.type!=FxType::None){if(eventField==0)f.random=d>0;else f.randomEveryStep=d>0;}}
      else if(lfoTab()){
        auto &f=pending.fx[column-2];auto &l=f.lfo;
        const InsertSettings &is=project.tracks[track].inserts[column-2];const int eligible=fxLfoEligible(f.type,is);
        if(f.type==FxType::None||f.type==FxType::Random){say("CHOOSE AN EFFECT FIRST");noticeMs=1200;++noticeSerial;return;}
        if(!eligible){say("NOTHING TO MOVE ON "+std::string(fxName(f.type)));noticeMs=1400;++noticeSerial;return;}
        switch(eventField){
          case LfoShapeField:l.shape=uint8_t((l.shape+d+LfoShapes)%LfoShapes);break;
          case LfoRateField:l.rate=uint8_t(std::clamp(int(l.rate)+d*(shift?10:2),0,100));break;
          case LfoDepthField:l.depth=uint8_t(std::clamp(int(l.depth)+d*(shift?10:5),0,100));break;
          case LfoTargetsField:{   // 1 .. every one it may move (ALL)
            int n=l.targets==LfoAllTargets?eligible:std::clamp<int>(l.targets,1,eligible);
            n=std::clamp(n+d,1,eligible);l.targets=n>=eligible?LfoAllTargets:uint8_t(n);break;}
          default:{   // the die (either way): a whole new LFO
            uint32_t &seed=eventRandomSeed;if(!seed)seed=0x9e3779b9u;randomNext(seed);drawFxLfo(l,seed,eligible);++lfoRolls;break;}
        }
      }
      else if (column == 0){
        pending.note = std::clamp(int(pending.note) + d, -3, 119);
      }
      else if (column == 1){
        pending.instrument =
            uint8_t(std::clamp((pending.instrument==NoInstrument?-1:int(pending.instrument)) + d, -1, Instruments - 1));
        if(pending.instrument!=before.instrument)pending.variation=0;   // a variation belongs to its instrument
        if(const char *w=wholeWord(project,track,pending.instrument))if(pending.instrument!=before.instrument){notice=w;noticeMs=1600;++noticeSerial;}
      }
      else if (modColumn(column) && eventTab == 0 && eventField == 0) {
        // TYPE: EMPTY, OFFSET, TRANSPOSE, RANDOM.
        auto &m=pmod();
        m.type=ModifierType((int(m.type)+d+ModifierTypes)%ModifierTypes);
        if(!validTargets(m.targets))m.targets=Modifier{}.targets;
        static const char *names[ModifierTypes]={"MOD EMPTY","OFFSET","TRANSPOSE","RANDOM","SHUFFLE","CHORD","ARP"};
        say(names[int(m.type)]);++noticeSerial;
      }
      else if (modColumn(column) && eventTab == 0 && pmod().type==ModifierType::Chord) {
        // FORM, then DEGREE.
        auto &m=pmod();
        if(eventField==1){m.form=uint8_t((m.form+d+ChordForms)%ChordForms);notice="CHORD FORM";noticeDetail=chordFormName(m.form);}
        else{m.degree=uint8_t((m.degree+d+ChordDegrees)%ChordDegrees);notice="CHORD DEGREE";noticeDetail=chordDegreeName(m.degree);}
        noticeMs=1000;noticeDetailSerial=++noticeSerial;
      }
      else if (repeatsField()) {
        // REPEATS: the cycles in a row the cell plays once its condition is met.
        auto &m=pmod();m.repeats=uint8_t(std::clamp(int(m.repeats)+d,1,MaxRepeats));
        notice=std::string(columnName(column))+" REPEATS";noticeDetail=m.repeats==1?"ONCE":std::to_string(m.repeats)+" CYCLES";noticeMs=1000;noticeDetailSerial=++noticeSerial;
      }
      else if (modColumn(column) && eventTab == 0 && pmod().type==ModifierType::Arp) {
        auto &m=pmod();m.arpMode=uint8_t((m.arpMode+d+ArpModes)%ArpModes);
        notice="ARP MODE";noticeDetail=arpModeName(m.arpMode);noticeMs=1000;noticeDetailSerial=++noticeSerial;
      }
      else if (arpSetting()>=0) {
        // An ARP setting: GATE, DENSITY and OCT RND in fives; BASS OFF, then EVERY 2 .. 8.
        int k=arpSetting();auto &v=pmod().arp[k];
        int step=k==ArpSetGate||k==ArpSetDensity||k==ArpSetOctave?5:1;
        int x=std::clamp(int(v)+d*step,arpSettingMin(k),arpSettingMax(k));
        if(k==ArpSetBass&&x==1)x=d>0?2:0;
        v=uint8_t(x);
        notice="ARP "+std::string(arpSettingName(k));noticeDetail=arpSettingText(k,v);noticeMs=1000;noticeDetailSerial=++noticeSerial;
      }
      else if (shuffleDepth()>=0) {
        // A SHUFFLE depth: 0 (off) .. 100 in fives.
        auto &v=pmod().depth[shuffleDepth()];
        v=uint8_t(std::clamp(int(v)+d*5,0,100));
        notice="SHUFFLE "+std::string(shuffleDepthName(shuffleDepth()));noticeDetail=v?std::to_string(v)+"%":"OFF";noticeMs=1000;noticeDetailSerial=++noticeSerial;
      }
      else if (modColumn(column) && eventTab == 0 && pmod().type==ModifierType::Shuffle) {
        // RECIPE: how the steps are replayed.
        auto &m=pmod();m.recipe=uint8_t((m.recipe+d+ShuffleRecipes)%ShuffleRecipes);
        notice="SHUFFLE RECIPE";noticeDetail=shuffleRecipeName(m.recipe);noticeMs=1000;noticeDetailSerial=++noticeSerial;
      }
      else if (targetsTab()) {
        // TARGETS: the first ANY or a NOTE parameter, the others none or a further parameter.
        auto &m=pmod();
        if(!targetGreyed(eventField)){
          auto c=targetChoices(m,eventField);auto at=std::find(c.begin(),c.end(),m.targets[eventField]);
          int i=at==c.end()?0:int(at-c.begin());setTarget(m,eventField,c[(i+d+int(c.size()))%int(c.size())]);
          notice="RANDOM TARGET "+std::to_string(eventField+1);noticeDetail=randomTargetName(m.targets[eventField]);noticeMs=1000;noticeDetailSerial=++noticeSerial;
        }
      }
      else if (modColumn(column)) {
        // SEMITONES: an empty cell becomes an OFFSET; RANDOM has none.
        if(pmod().type==ModifierType::Random)return;
        if(pmod().type==ModifierType::None)pmod().type=ModifierType::Offset;
        pmod().semitones=std::clamp(int(pmod().semitones)+d,-24,24);
      } else if (eventField == 0) {
        // EFFECT: the effect type.
        auto &f = pending.fx[column - 2];
        const auto &choices=selectableEffects();auto found=std::find(choices.begin(),choices.end(),f.type);int at=found==choices.end()?0:int(found-choices.begin());
        bool fresh=f.type==FxType::None;auto prior=f.type;
        f.type=choices[(at+d+choices.size())%choices.size()];
        // A mix still at the previous effect's default follows the new effect's default.
        if(f.type!=FxType::None&&((fresh&&f.value==0)||(!fresh&&f.value==defaultFxMix(prior))))f.value=defaultFxMix(f.type);
        if(f.type==FxType::None)f.random=false;
        effectBanner = true;
        ++effectAnnouncement;
        // The chosen effect, large, while scrolling through them.
        notice="FX "+std::to_string(column-1)+" EFFECT";noticeDetail=f.type==FxType::None?"NONE":fxName(f.type);noticeMs=1000;noticeDetailSerial=++noticeSerial;
      } else {
        auto &f = pending.fx[column - 2];
        f.value = std::clamp(int(f.value) + d * (shift ? 10 : 1), 0, 100);
        notice="FX "+std::to_string(column-1)+" DRY/WET";noticeDetail=units::wet(f.value);noticeMs=1000;noticeDetailSerial=++noticeSerial;
      }
    }
    // Only the note itself (or the MOD cell that moves it) sounds while scrolling; LENGTH,
    // the locks, conditions and other columns change silently.
    {const auto &was=cellModifier(before,column),&now=pmod();
     if(column==0?pending.note!=before.note:modColumn(column)&&(was.type!=now.type||was.semitones!=now.semitones||(now.type==ModifierType::Chord&&(was.form!=now.form||was.degree!=now.degree))))requestAudition();}
    return;
  }
  switch (a) {
  case Action::Up:
    if (mixer) {
      checkpoint();
      auto &l = project.tracks[track].level;
      l = std::min(100, int(l) + 5);
    } else
      row = (row + columnLength(project.tracks[track],column) - 1) % columnLength(project.tracks[track],column);
    break;
  case Action::Down:
    if (mixer) {
      checkpoint();
      auto &l = project.tracks[track].level;
      l = std::max(0, int(l) - 5);
    } else
      row = (row + 1) % columnLength(project.tracks[track],column);
    break;
  case Action::Left:
    if (mixer)
      track = (track + 11) % 12;
    else
      {column = ColumnOrder[(columnPosition(column) + Columns-1) % Columns];row=std::min(row,columnLength(project.tracks[track],column)-1);}
    break;
  case Action::Right:
    if (mixer)
      track = (track + 1) % 12;
    else
      {column = ColumnOrder[(columnPosition(column) + 1) % Columns];row=std::min(row,columnLength(project.tracks[track],column)-1);}
    break;
  case Action::Enter:
    if (mixer) {
      checkpoint();
      project.tracks[track].mute = !project.tracks[track].mute;
    } else {
      pending = project.tracks[track].steps[row];
      // Each edit draws its own stream: without fresh entropy a cancelled edit would
      // replay the same draws (same effects in the same order) on the next edit.
      eventRandomSeed=project.seed;if(entropy){randomNext(entropy);eventRandomSeed^=entropy*0x9e3779b9u;}
      if(!eventRandomSeed)eventRandomSeed=0x9e3779b9u;eventRandomized=false;pendingInsertSet=false;
      if(column==0&&pending.note<0)pending.note=60;
      editOrigin=pending;
      requestAudition();
      editing = true;
      fxPart = eventTab = eventField = 0;
      status = hasSelection()?"EDITING "+std::to_string(selectionLast()-selectionFirst()+1)+" ROWS":"LEFT/RIGHT FIELD  UP/DOWN VALUE";
    }
    break;
  case Action::RandomizeColumn:
    randomizeColumn();
    break;
  case Action::Reserved:
    break;
  case Action::PrevTrack:
    track = (track + 11) % 12;
    break;
  case Action::NextTrack:
    track = (track + 1) % 12;
    break;
  case Action::Play:
    playing = !playing;
    status = playing ? "PLAYING" : "STOPPED";
    break;
  case Action::Mixer:
    mixer = !mixer;
    break;
  case Action::Rows:
    visibleRows = visibleRows == 16 ? 8 : 16;
    break;
  case Action::Undo:
    undo();
    break;
  case Action::Redo:
    undo(true);
    break;
  case Action::Clear:
    checkpoint();
    project.tracks[track].steps[row] = Step{};
    break;
  case Action::Copy:
    clipboard = project.tracks[track].steps;
    copied = true;
    status = "TRACK COPIED";
    break;
  case Action::Paste:
    if (copied) {
      checkpoint();
      project.tracks[track].steps = clipboard;
      status = "TRACK PASTED";
    }
    break;
  case Action::TempoUp:
    checkpoint();
    project.bpm = std::min(TempoMax, int(project.bpm) + 1);
    break;
  case Action::TempoDown:
    checkpoint();
    project.bpm = std::max(TempoMin, int(project.bpm) - 1);
    break;
  default:
    break;
  }
}
// Portable little-endian format with CRC32, strict bounds and atomic
// replacement.
static uint32_t crc(const std::vector<uint8_t> &b) {
  uint32_t c = ~0u;
  for (uint8_t x : b) {
    c ^= x;
    for (int i = 0; i < 8; i++)
      c = (c >> 1) ^ (0xedb88320u & uint32_t(-int(c & 1)));
  }
  return ~c;
}
static void put(std::vector<uint8_t> &b, uint32_t x, int n) {
  while (n--) {
    b.push_back(x & 255);
    x >>= 8;
  }
}
std::vector<uint8_t> encodeProject(const Project &p) {
  std::vector<uint8_t> b;
  put(b, p.seed, 4);
  put(b, p.bpm, 2);
  put(b, PatternRows, 2);
  for (const auto &t : p.tracks) {
    put(b, t.level, 1);
    put(b, uint8_t(t.pan), 1);
    put(b, t.mute | (t.solo?2:0), 1);
    for (const auto &s : t.steps) {
      put(b, uint16_t(s.note), 2);
      put(b, s.instrument, 1);
      for (auto f : s.fx) {
        put(b, int(f.type), 1);
        put(b, f.value, 1);
      }
      put(b, s.condition.occurrence, 1);
      put(b, s.condition.every, 1);
      put(b, uint8_t(s.modifier.semitones), 1);
      put(b, uint8_t(s.modifier.type), 1);   // AMAL25: 0 empty, 1 OFFSET, 2 TRANSPOSE
    }
  }
  put(b, p.root, 1);
  put(b, p.scale, 1);
  for (int slot=0;slot<BankSlots;slot++) { const auto &patch=p.patches[size_t(slot)]; put(b, patch.engine, 1); put(b, patch.seed, 4); }
  for (auto amount : p.master.amount) put(b, amount, 1);
  for(const auto &module:p.master.extra) for(auto value:module) put(b,value,1);
  for(const auto &t:p.tracks) for(auto v:{t.length,t.clock,t.direction,t.instrument,t.delaySend,t.reverbSend}) put(b,v,1);
  for(const auto &t:p.tracks)for(const auto &s:t.inserts) {
    for(auto v:s.clouds)put(b,v,1);for(auto v:s.amp)put(b,v,1);for(auto v:s.rotor)put(b,v,1);for(auto v:s.bizLevel)put(b,v,1);
    for(const auto &m:s.biz){put(b,m.module,1);for(auto v:m.value)put(b,v,1);}
  }
  // Keep the six legacy geometry positions so old Project payloads stay readable.
  for(const auto &t:p.tracks)for(int old=0;old<6;old++){auto c=old==4?ColumnSettings{}:t.columns[old==5?4:old];put(b,c.length,1);put(b,c.clock,1);put(b,c.direction,1);}
  for(auto v:p.master.reverbSpace)put(b,v,1);
  for(const auto &t:p.tracks)for(const auto &s:t.inserts)for(auto v:s.space)put(b,v,1);
  for(auto v:p.master.busMix)put(b,v,1);
  for(const auto&m:p.master.macros)for(auto v:m.value)put(b,v,1);
  for(const auto&t:p.tracks){for(auto v:t.macroSend)put(b,v,1);put(b,t.macroOverride,1);for(const auto&m:t.macros)for(auto v:m.value)put(b,v,1);}
  for(const auto&t:p.tracks)for(const auto&s:t.steps)for(int k=0;k<4;k++){auto c=s.eventConditions[k];put(b,c.occurrence,1);put(b,c.every,1);}   // (INST, FX 1, FX 2, MOD 1)
  for(int tr=0;tr<Tracks;tr++){put(b,p.localPatchMask[tr]&0xffff,2);for(int slot=0;slot<BankSlots;slot++){const auto &patch=p.trackPatches[tr][size_t(slot)];put(b,patch.engine,1);put(b,patch.seed,4);}}
  for(const auto&t:p.tracks)for(const auto&s:t.steps)for(auto v:s.locks)put(b,v,1);
  for(const auto&t:p.tracks)for(const auto&i:t.inserts)for(auto v:i.filter)put(b,v,1);
  for(const auto&t:p.tracks)for(const auto&i:t.inserts){for(auto v:i.qdelay)put(b,v,1);for(auto v:i.matrix)put(b,v,1);for(const auto&n:i.nodes)for(auto v:n)put(b,v,1);for(auto v:i.crush)put(b,v,1);for(auto v:i.frequalizer)put(b,v,1);for(auto v:i.rings)put(b,v,1);for(auto v:i.fracture)put(b,v,1);for(auto v:i.ivan)put(b,v,1);for(auto v:i.murder)put(b,v,1);for(auto v:i.lofi)put(b,v,1);}
  for(auto v:p.master.sidechain)put(b,v,1);
  for(const auto&t:p.tracks)for(const auto&s:t.steps)put(b,s.length,1);
  for(const auto&t:p.tracks)for(const auto&s:t.steps)for(const auto&f:s.fx)put(b,f.length,1);
  for(const auto&t:p.tracks)for(const auto&i:t.inserts){for(auto v:i.flanger)put(b,v,1);for(auto v:i.phaser)put(b,v,1);}
  // AMAL23: native effect profiles, preceded by their count and width so later builds
  // with more effects (or wider profiles) still read this payload.
  put(b,NativeCount,1);put(b,NativeParams,1);
  for(const auto&t:p.tracks)for(const auto&i:t.inserts)for(const auto&profile:i.native)for(auto v:profile)put(b,v,1);
  // AMAL24: per-row instrument variations (FUNC + hold X on the INSTRUMENT column), sparse:
  // their count, then track, row (two bytes) and seed for each varied row.
  {int count=0;for(const auto&t:p.tracks)for(const auto&s:t.steps)count+=s.variation&&s.instrument<Instruments;
   put(b,count,2);
   for(int tr=0;tr<Tracks;tr++)for(int r=0;r<MaxRows;r++){const auto&s=p.tracks[tr].steps[r];if(s.variation&&s.instrument<Instruments){put(b,tr,1);put(b,r,2);put(b,s.variation,4);}}}
  // AMAL27: FX cells set to RANDOM, sparse: their count, then track, row (two bytes) and slot.
  {int count=0;for(const auto&t:p.tracks)for(const auto&s:t.steps)for(const auto&f:s.fx)count+=f.random&&f.type!=FxType::None;
   put(b,count,2);
   for(int tr=0;tr<Tracks;tr++)for(int r=0;r<MaxRows;r++)for(int k=0;k<2;k++){const auto&f=p.tracks[tr].steps[r].fx[k];if(f.random&&f.type!=FxType::None){put(b,tr,1);put(b,r,2);put(b,k,1);}}}
  // AMAL28: per-parameter conditions other than 1:1, sparse: their count, then track, row (two
  // bytes), parameter (0 NOTE LENGTH, 1..7 the NOTE locks, 8 / 9 FX 1 LENGTH / RANDOM,
  // 10 / 11 FX 2 LENGTH / RANDOM), occurrence and every.
  {auto each=[&](auto visit){for(int tr=0;tr<Tracks;tr++)for(int r=0;r<MaxRows;r++){const auto&s=p.tracks[tr].steps[r];
     visit(tr,r,0,s.lengthCondition);for(int k=0;k<NoteParameters;k++)visit(tr,r,1+k,s.lockConditions[k]);
     for(int k=0;k<2;k++){visit(tr,r,8+2*k,s.fx[k].lengthCondition);visit(tr,r,9+2*k,s.fx[k].randomCondition);}}};
   int count=0;each([&](int,int,int,Condition c){count+=!c.always();});put(b,count,2);
   each([&](int tr,int r,int k,Condition c){if(!c.always()){put(b,tr,1);put(b,r,2);put(b,k,1);put(b,c.occurrence,1);put(b,c.every,1);}});}
  // AMAL29: RANDOM MOD cells' targets, sparse: their count, then track, row (two bytes) and
  // the three targets.
  {int count=0;for(const auto&t:p.tracks)for(const auto&s:t.steps)count+=s.modifier.type==ModifierType::Random;
   put(b,count,2);
   for(int tr=0;tr<Tracks;tr++)for(int r=0;r<MaxRows;r++){const auto&m=p.tracks[tr].steps[r].modifier;if(m.type==ModifierType::Random){put(b,tr,1);put(b,r,2);for(auto v:m.targets)put(b,v,1);}}}
  // AMAL30: SHUFFLE MOD cells, sparse: their count, then track, row (two bytes), the recipe and
  // the depths (their count first, so later builds with more depths still read this payload).
  {int count=0;for(const auto&t:p.tracks)for(const auto&s:t.steps)count+=s.modifier.type==ModifierType::Shuffle;
   put(b,count,2);put(b,ShuffleDepths,1);
   for(int tr=0;tr<Tracks;tr++)for(int r=0;r<MaxRows;r++){const auto&m=p.tracks[tr].steps[r].modifier;if(m.type==ModifierType::Shuffle){put(b,tr,1);put(b,r,2);put(b,m.recipe,1);for(auto v:m.depth)put(b,v,1);}}}
  // AMAL31: CHORD cells (track, row, form, degree) and ARP cells (track, row, mode, then the
  // settings, their count first), sparse, each preceded by its count.
  {int count=0;for(const auto&t:p.tracks)for(const auto&s:t.steps)count+=s.modifier.type==ModifierType::Chord;
   put(b,count,2);
   for(int tr=0;tr<Tracks;tr++)for(int r=0;r<MaxRows;r++){const auto&m=p.tracks[tr].steps[r].modifier;if(m.type==ModifierType::Chord){put(b,tr,1);put(b,r,2);put(b,m.form,1);put(b,m.degree,1);}}
   count=0;for(const auto&t:p.tracks)for(const auto&s:t.steps)count+=s.modifier.type==ModifierType::Arp;
   put(b,count,2);put(b,ArpSettings,1);
   for(int tr=0;tr<Tracks;tr++)for(int r=0;r<MaxRows;r++){const auto&m=p.tracks[tr].steps[r].modifier;if(m.type==ModifierType::Arp){put(b,tr,1);put(b,r,2);put(b,m.arpMode,1);for(auto v:m.arp)put(b,v,1);}}}
  // AMAL32: the MOD 2 column. Its settings (length, clock, direction per track), then its cells,
  // sparse: their count, the depth and ARP setting counts, then for each cell track, row (two
  // bytes), type, semitones, condition, targets, recipe, depths, form, degree, mode, settings.
  for(const auto&t:p.tracks){const auto&c=t.columns[5];put(b,c.length,1);put(b,c.clock,1);put(b,c.direction,1);}
  {auto stored=[](const Step&s){return s.modifier2.type!=ModifierType::None||!s.eventConditions[4].always();};
   int count=0;for(const auto&t:p.tracks)for(const auto&s:t.steps)count+=stored(s);
   put(b,count,2);put(b,ShuffleDepths,1);put(b,ArpSettings,1);
   for(int tr=0;tr<Tracks;tr++)for(int r=0;r<MaxRows;r++){const auto&s=p.tracks[tr].steps[r];if(!stored(s))continue;const auto&m=s.modifier2;
     put(b,tr,1);put(b,r,2);put(b,uint8_t(m.type),1);put(b,uint8_t(m.semitones),1);put(b,s.eventConditions[4].occurrence,1);put(b,s.eventConditions[4].every,1);
     for(auto v:m.targets)put(b,v,1);put(b,m.recipe,1);for(auto v:m.depth)put(b,v,1);put(b,m.form,1);put(b,m.degree,1);put(b,m.arpMode,1);for(auto v:m.arp)put(b,v,1);}}
  // AMAL33: MOD cells' REPEATS, sparse: their count, then track, row (two bytes), column and repeats.
  {int count=0;for(const auto&t:p.tracks)for(const auto&s:t.steps)count+=(s.modifier.repeats!=1)+(s.modifier2.repeats!=1);
   put(b,count,2);
   for(int tr=0;tr<Tracks;tr++)for(int r=0;r<MaxRows;r++)for(int c=4;c<=5;c++){const auto&m=cellModifier(p.tracks[tr].steps[r],c);
     if(m.repeats!=1){put(b,tr,1);put(b,r,2);put(b,c,1);put(b,m.repeats,1);}}}
  // AMAL34: FX LFOs, sparse: their count, then track, row (two bytes), slot, shape, rate, depth, targets,
  // seed (four bytes) and the LFO's condition (occurrence, every).
  {auto stored=[](const Effect &f){return f.lfo!=FxLfo{}||!f.lfoCondition.always();};
   int count=0;for(const auto&t:p.tracks)for(const auto&s:t.steps)for(const auto&f:s.fx)count+=stored(f);
   put(b,count,2);
   for(int tr=0;tr<Tracks;tr++)for(int r=0;r<MaxRows;r++)for(int k=0;k<2;k++){const auto&f=p.tracks[tr].steps[r].fx[k];if(!stored(f))continue;
     put(b,tr,1);put(b,r,2);put(b,k,1);put(b,f.lfo.shape,1);put(b,f.lfo.rate,1);put(b,f.lfo.depth,1);put(b,f.lfo.targets,1);put(b,f.lfo.seed,4);
     put(b,f.lfoCondition.occurrence,1);put(b,f.lfoCondition.every,1);}}
  // AMAL35: RANDOM FX cells redrawn every step (EVERY STEP), sparse: their count, then track, row (two bytes), slot.
  {int count=0;for(const auto&t:p.tracks)for(const auto&s:t.steps)for(const auto&f:s.fx)count+=f.randomEveryStep;
   put(b,count,2);
   for(int tr=0;tr<Tracks;tr++)for(int r=0;r<MaxRows;r++)for(int k=0;k<2;k++)if(p.tracks[tr].steps[r].fx[k].randomEveryStep){put(b,tr,1);put(b,r,2);put(b,k,1);}}
  // AMAL36: each track's OUT (SPEAKERS, build 189).
  for(const auto&t:p.tracks)put(b,t.out,1);
  // AMAL37: the master compressor's ON / OFF and MAKEUP.
  for(auto v:p.master.comp)put(b,v,1);
  // AMAL38: the sixteenth instrument slot (FIZMO), every track's after it. AMAL39: the seventeenth (JD-990) likewise, AMAL40: the eighteenth (MORPHINE), AMAL41: the nineteenth (ACXEL), AMAL42: the twentieth (GENDYN), AMAL43: the twenty-first (STEAMPIPE); then which tracks have their own of those past the sixteenth.
  for(int slot=BankSlots;slot<Instruments;slot++){put(b,p.patches[size_t(slot)].engine,1);put(b,p.patches[size_t(slot)].seed,4);for(const auto &own:p.trackPatches){put(b,own[size_t(slot)].engine,1);put(b,own[size_t(slot)].seed,4);}}
  for(uint32_t mask:p.localPatchMask)put(b,mask>>16,1);
  std::vector<uint8_t> h={'A','M','A','L',43,0,0,0};put(h,crc(b),4);h.insert(h.end(),b.begin(),b.end());return h;
}
bool saveProject(const Project &p,const std::string &path,std::string &err){
  auto b=encodeProject(p);
  std::string tmp = path + ".tmp";
  FILE *f = fopen(tmp.c_str(), "wb");
  if (!f) {
    err = "CANNOT OPEN SAVE";
    return false;
  }
  bool ok = fwrite(b.data(), 1, b.size(), f) == b.size() && fflush(f) == 0 &&
            fsync(fileno(f)) == 0;
  if (fclose(f) != 0)
    ok = false;
  if (ok)
    ok = rename(tmp.c_str(), path.c_str()) == 0;
  if (ok) {
    auto dir = std::filesystem::path(path).parent_path();
    int fd = open(dir.empty() ? "." : dir.c_str(), O_RDONLY);
    if (fd >= 0) {
      fsync(fd);
      close(fd);
    }
  } else {
    remove(tmp.c_str());
    err = "SAVE FAILED";
  }
  return ok;
}
bool loadProject(Project &out, const std::string &path, std::string &err) {
  std::ifstream f(path, std::ios::binary);
  f.seekg(0,std::ios::end);auto size=f.tellg();if(size<0||size>200000){err="INVALID PROJECT SIZE";return false;}
  f.seekg(0);std::vector<uint8_t>b(size);if(!f.read((char*)b.data(),size)){err="PROJECT READ FAILED";return false;}
  return decodeProject(out,b,err);
}
bool decodeProject(Project &out,const std::vector<uint8_t>&b,std::string &err){
  constexpr size_t VariationBytes=2+size_t(Tracks)*MaxRows*7;   // (the most a sparse AMAL24 tail can hold)
  constexpr size_t RandomFxBytes=2+size_t(Tracks)*MaxRows*2*4;   // (the most a sparse AMAL27 tail can hold)
  constexpr size_t ParameterConditionBytes=2+size_t(Tracks)*MaxRows*12*6;   // (and an AMAL28 one)
  constexpr size_t RandomModifierBytes=2+size_t(Tracks)*MaxRows*6;   // (and an AMAL29 one)
  constexpr size_t ShuffleModifierBytes=3+size_t(Tracks)*MaxRows*(4+255);   // (and an AMAL30 one)
  constexpr size_t ChordArpBytes=5+size_t(Tracks)*MaxRows*(4+255);   // (and the AMAL31 ones)
  constexpr size_t Mod2Bytes=Tracks*3+4+size_t(Tracks)*MaxRows*(14+255+255);   // (and AMAL32's)
  constexpr size_t RepeatsBytes=2+size_t(Tracks)*MaxRows*2*5;                   // (and AMAL33's)
  constexpr size_t FxLfoBytes=2+size_t(Tracks)*MaxRows*2*14;                    // (and AMAL34's)
  constexpr size_t EveryStepBytes=2+size_t(Tracks)*MaxRows*2*4;                 // (and AMAL35's)
  auto size=std::streamoff(b.size());
  constexpr size_t legacySize = 12 + 8 + Tracks * (3 + MaxRows * 11);
  constexpr size_t extra = 2 + BankSlots * 5 + MasterModules, LateSlotBytes = size_t(Instruments - BankSlots) * 5 * (1 + Tracks) + Tracks;
  constexpr size_t macroBytes=MacroCount*MacroParameters+Tracks*(MacroCount+1+MacroCount*MacroParameters);
  if(size<std::streamoff(legacySize)||size>std::streamoff(legacySize+extra+MasterModules*3+Tracks*6+Tracks*2*InsertSettingsBytes+Tracks*6*3+4+Tracks*2*7+4+macroBytes+EventConditionBytes+TrackPatchBytes+NoteLockBytes+FilterSettingsBytes+PortSettingsBytes+2+Tracks*MaxRows+Tracks*MaxRows*2+ModulationSettingsBytes+2+Tracks*2*255*255+VariationBytes+RandomFxBytes+ParameterConditionBytes+RandomModifierBytes+ShuffleModifierBytes+ChordArpBytes+Mod2Bytes+RepeatsBytes+FxLfoBytes+EveryStepBytes+Tracks+2+LateSlotBytes)){
    err="INVALID PROJECT SIZE";return false;
  }
  if (b.size() != size || std::string(b.begin(), b.begin() + 4) != "AMAL" ||
      (b[4] < 1 || b[4] > 43) || b[5] || b[6] || b[7]) {
    err = "INVALID PROJECT OR VERSION";
    return false;
  }
  // AMAL26: 15 instrument slots (OBRADOR, RINGS, PLAITS); AMAL18..25: 12 (FM DRUM); AMAL15..17: 11; older: 8.
  const int storedInstruments=b[4]>=26?BankSlots:b[4]>=18?12:b[4]>=15?11:8;
  const int knownInstruments=b[4]>=43?Instruments:b[4]>=42?BankSlots+5:b[4]>=41?BankSlots+4:b[4]>=40?BankSlots+3:b[4]>=39?BankSlots+2:b[4]>=38?BankSlots+1:storedInstruments;   // (AMAL38: a sixteenth, AMAL39: a seventeenth, AMAL40: an eighteenth, AMAL41: a nineteenth, AMAL42: a twentieth, AMAL43: a twenty-first, their patches at the end)
  const size_t storedExtra=2+storedInstruments*5+MasterModules;
  const size_t storedTrackPatchBytes=Tracks*((b[4]>=15?2:1)+storedInstruments*5);
  const size_t versionSize=legacySize + (b[4] >= 3 ? storedExtra : 0) + (b[4] >= 4 ? MasterModules*3 : 0) + (b[4] >= 5 ? Tracks*6 : 0) + (b[4] >= 6 ? Tracks*2*InsertSettingsBytes : 0) + (b[4] >= 7 ? Tracks*6*3 : 0) + (b[4] >= 9 ? 4 : 0) + (b[4] >= 10 ? Tracks*2*7+4 : 0) + (b[4] >= 11 ? macroBytes : 0)+(b[4]>=13?EventConditionBytes:0)+(b[4]>=14?storedTrackPatchBytes:0)+(b[4]>=16?NoteLockBytes+FilterSettingsBytes:0)+(b[4]>=17?PortSettingsBytes:0)+(b[4]>=19?2:0)+(b[4]>=20?Tracks*MaxRows:0)+(b[4]>=21?Tracks*MaxRows*2:0)+(b[4]>=22?ModulationSettingsBytes:0);
  // AMAL23 ends with the native profiles: their count and width, then the values.
  size_t nativeCount=0,nativeWidth=0;
  if(b[4]>=23){if(versionSize+2>b.size()){err="VERSION SIZE MISMATCH";return false;}nativeCount=b[versionSize];nativeWidth=b[versionSize+1];}
  const size_t nativeEnd=versionSize+(b[4]>=23?2+Tracks*2*nativeCount*nativeWidth:0);
  size_t variationCount=0;
  if(b[4]>=24){if(nativeEnd+2>b.size()){err="VERSION SIZE MISMATCH";return false;}variationCount=b[nativeEnd]|size_t(b[nativeEnd+1])<<8;}
  const size_t variationEnd=nativeEnd+(b[4]>=24?2+variationCount*7:0);
  size_t randomCount=0;
  if(b[4]>=27){if(variationEnd+2>b.size()){err="VERSION SIZE MISMATCH";return false;}randomCount=b[variationEnd]|size_t(b[variationEnd+1])<<8;}
  const size_t randomEnd=variationEnd+(b[4]>=27?2+randomCount*4:0);
  size_t conditionCount=0;
  if(b[4]>=28){if(randomEnd+2>b.size()){err="VERSION SIZE MISMATCH";return false;}conditionCount=b[randomEnd]|size_t(b[randomEnd+1])<<8;}
  const size_t conditionEnd=randomEnd+(b[4]>=28?2+conditionCount*6:0);
  size_t modifierCount=0;
  if(b[4]>=29){if(conditionEnd+2>b.size()){err="VERSION SIZE MISMATCH";return false;}modifierCount=b[conditionEnd]|size_t(b[conditionEnd+1])<<8;}
  const size_t modifierEnd=conditionEnd+(b[4]>=29?2+modifierCount*6:0);
  size_t shuffleCount=0,shuffleWidth=0;
  if(b[4]>=30){if(modifierEnd+3>b.size()){err="VERSION SIZE MISMATCH";return false;}shuffleCount=b[modifierEnd]|size_t(b[modifierEnd+1])<<8;shuffleWidth=b[modifierEnd+2];}
  const size_t shuffleEnd=modifierEnd+(b[4]>=30?3+shuffleCount*(4+shuffleWidth):0);
  size_t chordCount=0,arpCount=0,arpWidth=0,arpAt=0;
  if(b[4]>=31){
    if(shuffleEnd+2>b.size()){err="VERSION SIZE MISMATCH";return false;}
    chordCount=b[shuffleEnd]|size_t(b[shuffleEnd+1])<<8;arpAt=shuffleEnd+2+chordCount*5;
    if(arpAt+3>b.size()){err="VERSION SIZE MISMATCH";return false;}
    arpCount=b[arpAt]|size_t(b[arpAt+1])<<8;arpWidth=b[arpAt+2];
  }
  const size_t arpEnd=b[4]>=31?arpAt+3+arpCount*(4+arpWidth):shuffleEnd;
  size_t mod2Count=0,mod2Depths=0,mod2Arp=0;const size_t mod2At=arpEnd+Tracks*3;
  if(b[4]>=32){if(mod2At+4>b.size()){err="VERSION SIZE MISMATCH";return false;}mod2Count=b[mod2At]|size_t(b[mod2At+1])<<8;mod2Depths=b[mod2At+2];mod2Arp=b[mod2At+3];}
  const size_t mod2End=b[4]>=32?mod2At+4+mod2Count*(14+mod2Depths+mod2Arp):arpEnd;
  size_t repeatsCount=0;
  if(b[4]>=33){if(mod2End+2>b.size()){err="VERSION SIZE MISMATCH";return false;}repeatsCount=b[mod2End]|size_t(b[mod2End+1])<<8;}
  const size_t repeatsEnd=b[4]>=33?mod2End+2+repeatsCount*5:mod2End;
  size_t lfoCount=0;
  if(b[4]>=34){if(repeatsEnd+2>b.size()){err="VERSION SIZE MISMATCH";return false;}lfoCount=b[repeatsEnd]|size_t(b[repeatsEnd+1])<<8;}
  const size_t lfoEnd=b[4]>=34?repeatsEnd+2+lfoCount*14:repeatsEnd;
  size_t everyCount=0;
  if(b[4]>=35){if(lfoEnd+2>b.size()){err="VERSION SIZE MISMATCH";return false;}everyCount=b[lfoEnd]|size_t(b[lfoEnd+1])<<8;}
  const size_t everyEnd=b[4]>=35?lfoEnd+2+everyCount*4:lfoEnd;
  if (size != std::streamoff(everyEnd+(b[4]>=36?Tracks:0)+(b[4]>=37?2:0)+(b[4]>=38?size_t(knownInstruments-BankSlots)*5*(1+Tracks):0)+(b[4]>=39?Tracks:0))) {
    err = "VERSION SIZE MISMATCH"; return false;
  }
  size_t i = 8;
  auto get = [&](int n) {
    uint32_t v = 0;
    for (int j = 0; j < n; j++)
      v |= uint32_t(b[i++]) << (8 * j);
    return v;
  };
  auto sum = get(4);
  if (crc(std::vector<uint8_t>(b.begin() + 12, b.end())) != sum) {
    err = "PROJECT CHECKSUM FAILED";
    return false;
  }
  Project p;
  p.seed = get(4);
  p.bpm = get(2);
  auto storedLength = get(2);
  p.length = PatternRows;
  bool ok = p.seed && p.bpm >= TempoMin && p.bpm <= TempoMax && storedLength >= 1 &&
            storedLength <= MaxRows;
  for (auto &t : p.tracks) {
    t.level = get(1);
    t.pan = int8_t(get(1));
    auto mute = get(1);
    t.mute = mute&1;t.solo=b[4]>=12 && (mute&2);
    ok &= t.level <= 100 && t.pan >= -100 && t.pan <= 100 && mute <= (b[4]>=12?3:1);
    for (auto &s : t.steps) {
      s.note = int16_t(get(2));
      s.instrument = get(1);
      ok &= s.note >= -3 && s.note <= 119 && (s.instrument < knownInstruments || (b[4]>=5 && s.instrument==NoInstrument));
      if (b[4] == 1) {
        for (int slot = 0; slot < 4; slot++) {
          auto type = get(1), value = get(1);
          ok &= type <= 5 && value <= 100;
          if (slot < 2 && type <= 2)
            s.fx[slot] = {type == 1 ? FxType::Volume
                                    : type == 2 ? FxType::Pan : FxType::None,
                          uint8_t(value)};
        }
      } else {
        for (auto &x : s.fx) {
          x.type = FxType(get(1));
          x.value = get(1);
          ok &= int(x.type) < (b[4]>=23?int(FxType::Count):b[4]>=22?int(FxType::Phaser)+1:b[4]>=17?int(FxType::Random)+1:b[4]>=16?28:b[4]>=11?27:b[4]>=10?24:b[4]>=6?23:19) && x.value <= 100;
        }
        s.condition.occurrence = get(1);
        s.condition.every = get(1);
        s.modifier.semitones = int8_t(get(1));
        auto mode = get(1);
        // Before AMAL25 every MOD cell was an offset (+00 by default): a zero offset did
        // nothing, so it loads as an empty cell, and any other value as an OFFSET.
        if(b[4]>=25)s.modifier.type=ModifierType(mode);
        else s.modifier.type=s.modifier.semitones?ModifierType::Offset:ModifierType::None;
        if(s.modifier.type==ModifierType::None&&b[4]>=25)ok&=s.modifier.semitones==0;
        ok &= s.condition.every >= 1 && s.condition.every <= 16 &&
              s.condition.occurrence >= 1 &&
              s.condition.occurrence <= s.condition.every &&
              s.modifier.semitones >= -24 && s.modifier.semitones <= 24 &&
              mode <= (b[4]>=31?6u:b[4]>=30?4u:b[4]>=29?3u:b[4]>=25?2u:1u);
      }
    }
  }
  if (b[4] >= 3) {
    p.root = get(1); p.scale = get(1);
    ok &= p.root < 12 && p.scale < Scales;
    for (int slot=0;slot<storedInstruments;slot++) { auto &patch=p.patches[slot]; patch.engine = get(1); patch.seed = get(4); ok &= patch.engine < (b[4]>=8?SynthEngines:8); }
    for (auto &amount : p.master.amount) { amount = get(1); ok &= amount <= 100; }
  }
  if(b[4]<3)for(int i=0;i<8;i++)p.patches[i].engine=i;
  if(b[4]<8){
    // Retained voices keep their recipes; removed engines receive a fresh replacement.
    static const uint8_t map[]={3,4,0,5,4,2,1,3};
    for(int slot=0;slot<8;slot++){auto &patch=p.patches[slot];auto old=patch.engine;patch.engine=old<8?map[old]:0;if(old!=2&&old!=5&&old!=6)patch.seed=0;}
  }
  if (b[4] >= 4) {
    for(auto &module:p.master.extra) for(auto &value:module) { value=get(1); ok &= value<=100; }
  } else if(b[4] == 3) {
    auto old=p.master.amount[7];
    p.master.amount[7]=uint8_t((.85f-.7f*old/100.f-.02f)/.93f*100);
    p.master.extra[7][0]=uint8_t(old*7/19);
  }
  if(b[4]>=5) for(auto &t:p.tracks) {
    t.length=get(1);t.clock=get(1);t.direction=get(1);t.instrument=get(1);t.delaySend=get(1);t.reverbSend=get(1);
    ok &= t.length>=1 && t.length<=PatternRows && t.clock<6 && t.direction<Directions && t.instrument<knownInstruments && t.delaySend<=100 && t.reverbSend<=100;
  }
  else for(int t=0;t<Tracks;t++)p.tracks[t].instrument=t%storedInstruments;
  if(b[4]>=6)for(auto &t:p.tracks)for(auto &s:t.inserts) {
    auto read=[&](auto &a){for(auto &v:a){v=get(1);ok &= v<=100;}};
    read(s.clouds);read(s.amp);read(s.rotor);read(s.bizLevel);
    for(auto &m:s.biz){m.module=get(1);ok &= m.module<=100;read(m.value);}
  }
  if(b[4]>=7)for(auto &t:p.tracks)for(int old=0;old<6;old++){
    ColumnSettings c;c.length=get(1);c.clock=get(1);c.direction=get(1);
    ok &= c.length<=PatternRows && (c.clock==255 || c.clock<6) && (c.direction==255 || c.direction<Directions);
    if(old!=4)t.columns[old==5?4:old]=c;
  }
  if(b[4]>=9)for(auto &v:p.master.reverbSpace){v=get(1);ok &= v<=100;}
  else p.master.amount[9]=100; // Former whole-mix send becomes a track-only wet return.
  if(b[4]>=10){
    for(auto &t:p.tracks)for(auto &s:t.inserts)for(auto &v:s.space){v=get(1);ok &= v<=100;}
    for(auto &v:p.master.busMix){v=get(1);ok &= v<=100;}
  }else {
    // Earlier master space settings belong to a different algorithm.
    auto defaults=MasterSettings{};p.master.extra[9]=defaults.extra[9];p.master.reverbSpace=defaults.reverbSpace;
  }
  if(b[4]>=11){
    for(auto&m:p.master.macros)for(auto&v:m.value){v=get(1);ok &= v<=100;}
    for(auto&t:p.tracks){for(auto&v:t.macroSend){v=get(1);ok &= v<=100;}t.macroOverride=get(1);ok &= t.macroOverride<8;for(auto&m:t.macros)for(auto&v:m.value){v=get(1);ok &= v<=100;}}
  }else{
    const auto &a=p.master.amount;
    if(a[0]||a[1]||a[2]){p.master.macros[0].value[0]=std::max({a[0],a[1],a[2]});for(auto&t:p.tracks)t.macroSend[0]=100;}
    if(a[3]||a[4]){p.master.macros[1].value[0]=a[3];p.master.macros[1].value[1]=a[4];for(auto&t:p.tracks)t.macroSend[1]=100;}
    if(a[5]||a[6]){p.master.macros[2].value[0]=a[5];p.master.macros[2].value[1]=a[6];for(auto&t:p.tracks)t.macroSend[2]=100;}
    for(auto&t:p.tracks)for(auto&s:t.steps)for(auto&f:s.fx){
      if(f.type>=FxType::Distortion&&f.type<=FxType::Overdrive)f.type=FxType::Abrasion;
      if(f.type==FxType::Bitcrush||f.type==FxType::Redux)f.type=FxType::Corrosion;
    }
  }
  if(b[4]>=13)for(auto&t:p.tracks)for(auto&s:t.steps)for(int k=0;k<4;k++){auto&c=s.eventConditions[k];c.occurrence=get(1);c.every=get(1);ok &= c.every>=1&&c.every<=8&&c.occurrence>=1&&c.occurrence<=c.every;}
  if(b[4]>=14)for(int tr=0;tr<Tracks;tr++){p.localPatchMask[tr]=get(b[4]>=15?2:1);ok &= p.localPatchMask[tr]<(1u<<knownInstruments);for(int slot=0;slot<storedInstruments;slot++){auto &patch=p.trackPatches[tr][slot];patch.engine=get(1);patch.seed=get(4);ok &= patch.engine<SynthEngines;}}
  if(b[4]>=16){
    for(auto&t:p.tracks)for(auto&s:t.steps)for(auto &v:s.locks){v=get(1);ok &= v<=100||v==Inherit;}
    for(auto&t:p.tracks)for(auto&i:t.inserts)for(auto &v:i.filter){v=get(1);ok &= v<=100;}
  }else{
    // Transfer old automation out of the two insert lanes without losing values.
    for(auto&t:p.tracks)for(auto&s:t.steps)for(auto &f:s.fx){
      int lock=f.type==FxType::Pan?NotePan:f.type==FxType::Volume?NoteVolume:f.type==FxType::Delay?NoteDelay:f.type==FxType::Reverb?NoteReverb:f.type>=FxType::Abrasion&&f.type<=FxType::Modulation?NoteAbrasion+int(f.type)-int(FxType::Abrasion):-1;
      if(lock>=0){s.locks[lock]=f.value;f={};}
      if(f.type==FxType::Diode||f.type==FxType::Rat)f={};
      if(f.type==FxType::Lowpass||f.type==FxType::Highpass){auto&cfg=t.inserts[&f-s.fx.data()];cfg.filter[0]=f.type==FxType::Highpass?40:0;f.type=FxType::Filter;}
    }
  }
  if(b[4]>=17)for(auto&t:p.tracks)for(auto&i:t.inserts){auto read=[&](auto&a){for(auto&v:a){v=get(1);ok &= v<=100;}};read(i.qdelay);read(i.matrix);for(auto&n:i.nodes)read(n);read(i.crush);read(i.frequalizer);read(i.rings);read(i.fracture);read(i.ivan);read(i.murder);read(i.lofi);}
  if(b[4]>=19){p.master.sidechain[0]=get(1);p.master.sidechain[1]=get(1);ok &= p.master.sidechain[0]<=1&&p.master.sidechain[1]<Tracks;}
  if(b[4]>=20)for(auto&t:p.tracks)for(auto&s:t.steps){s.length=get(1);ok &= s.length>=1&&s.length<=MaxNoteLength;}
  // AMAL21: FX LENGTH per FX cell; older payloads keep one-step effects.
  if(b[4]>=21)for(auto&t:p.tracks)for(auto&s:t.steps)for(auto&f:s.fx){f.length=get(1);ok &= f.length>=1&&f.length<=MaxFxLength;}
  // AMAL22: FLANGER and PHASER profiles; older payloads keep the defaults.
  if(b[4]>=22)for(auto&t:p.tracks)for(auto&i:t.inserts){for(auto&v:i.flanger){v=get(1);ok &= v<=100;}for(auto&v:i.phaser){v=get(1);ok &= v<=100;}}
  // AMAL23: native profiles; effects or values this build lacks are skipped, missing ones keep defaults.
  if(b[4]>=23){get(2);for(auto&t:p.tracks)for(auto&ins:t.inserts)for(size_t k=0;k<nativeCount;k++)for(size_t v=0;v<nativeWidth;v++){
    auto x=get(1);ok &= x<=100;if(k<size_t(NativeCount)&&v<size_t(NativeParams))ins.native[k][v]=uint8_t(x);}}
  // AMAL24: row variations; a variation without an instrument on its row means nothing.
  if(b[4]>=24){get(2);for(size_t k=0;k<variationCount;k++){auto tr=get(1),r=get(2),v=get(4);ok &= tr<uint32_t(Tracks)&&r<uint32_t(MaxRows);
    if(tr<uint32_t(Tracks)&&r<uint32_t(MaxRows)&&p.tracks[tr].steps[r].instrument<Instruments)p.tracks[tr].steps[r].variation=v;}}
  // AMAL27: FX cells set to RANDOM; older payloads keep the track's parameters on every row.
  if(b[4]>=27){get(2);for(size_t k=0;k<randomCount;k++){auto tr=get(1),r=get(2),slot=get(1);ok &= tr<uint32_t(Tracks)&&r<uint32_t(MaxRows)&&slot<2;
    if(tr<uint32_t(Tracks)&&r<uint32_t(MaxRows)&&slot<2&&p.tracks[tr].steps[r].fx[slot].type!=FxType::None)p.tracks[tr].steps[r].fx[slot].random=true;}}
  // AMAL28: per-parameter conditions; older payloads play every parameter whenever its cell plays.
  if(b[4]>=28){get(2);for(size_t k=0;k<conditionCount;k++){auto tr=get(1),r=get(2),param=get(1);Condition c{uint8_t(get(1)),uint8_t(get(1))};
    ok &= tr<uint32_t(Tracks)&&r<uint32_t(MaxRows)&&param<12&&c.every>=1&&c.every<=8&&c.occurrence>=1&&c.occurrence<=c.every;
    if(!ok)continue;auto &s=p.tracks[tr].steps[r];
    (param==0?s.lengthCondition:param<=7?s.lockConditions[param-1]:param%2==0?s.fx[(param-8)/2].lengthCondition:s.fx[(param-8)/2].randomCondition)=c;}}
  // AMAL29: RANDOM MOD targets; a cell without them keeps ANY.
  if(b[4]>=29){get(2);for(size_t k=0;k<modifierCount;k++){auto tr=get(1),r=get(2);std::array<uint8_t,ModifierTargets> t{};for(auto&v:t)v=uint8_t(get(1));
    ok &= tr<uint32_t(Tracks)&&r<uint32_t(MaxRows)&&validTargets(t);
    if(ok&&p.tracks[tr].steps[r].modifier.type==ModifierType::Random)p.tracks[tr].steps[r].modifier.targets=t;}}
  // AMAL30: SHUFFLE recipes and depths; depths this build lacks are skipped, missing ones keep defaults.
  if(b[4]>=30){get(3);for(size_t k=0;k<shuffleCount;k++){auto tr=get(1),r=get(2),recipe=get(1);std::array<uint8_t,ShuffleDepths> depth=Modifier{}.depth;
    for(size_t v=0;v<shuffleWidth;v++){auto x=get(1);ok &= x<=100;if(v<size_t(ShuffleDepths))depth[v]=uint8_t(x);}
    ok &= tr<uint32_t(Tracks)&&r<uint32_t(MaxRows)&&recipe<uint32_t(ShuffleRecipes);
    if(ok&&p.tracks[tr].steps[r].modifier.type==ModifierType::Shuffle){auto &m=p.tracks[tr].steps[r].modifier;m.recipe=uint8_t(recipe);m.depth=depth;}}}
  // AMAL31: CHORD forms and degrees, ARP modes and settings; settings this build lacks are skipped.
  if(b[4]>=31){
    get(2);for(size_t k=0;k<chordCount;k++){auto tr=get(1),r=get(2),form=get(1),degree=get(1);
      ok &= tr<uint32_t(Tracks)&&r<uint32_t(MaxRows)&&form<uint32_t(ChordForms)&&degree<uint32_t(ChordDegrees);
      if(ok&&p.tracks[tr].steps[r].modifier.type==ModifierType::Chord){auto &m=p.tracks[tr].steps[r].modifier;m.form=uint8_t(form);m.degree=uint8_t(degree);}}
    get(3);for(size_t k=0;k<arpCount;k++){auto tr=get(1),r=get(2),mode=get(1);auto settings=Modifier{}.arp;
      for(size_t v=0;v<arpWidth;v++){auto x=get(1);if(v<size_t(ArpSettings)){ok &= int(x)>=arpSettingMin(int(v))&&int(x)<=arpSettingMax(int(v))&&!(v==ArpSetBass&&x==1);settings[v]=uint8_t(x);}}
      ok &= tr<uint32_t(Tracks)&&r<uint32_t(MaxRows)&&mode<uint32_t(ArpModes);
      if(ok&&p.tracks[tr].steps[r].modifier.type==ModifierType::Arp){auto &m=p.tracks[tr].steps[r].modifier;m.arpMode=uint8_t(mode);m.arp=settings;}}
  }
  // AMAL32: the MOD 2 column; older payloads have it empty, on the track's traversal.
  if(b[4]>=32){
    for(auto&t:p.tracks){auto&c=t.columns[5];c.length=get(1);c.clock=get(1);c.direction=get(1);ok &= c.length<=PatternRows&&(c.clock<=5||c.clock==255)&&(c.direction<Directions||c.direction==255);}
    get(4);for(size_t k=0;k<mod2Count;k++){
      auto tr=get(1),r=get(2),type=get(1);Modifier m;m.type=ModifierType(type);m.semitones=int8_t(get(1));Condition c{uint8_t(get(1)),uint8_t(get(1))};
      for(auto&v:m.targets)v=uint8_t(get(1));m.recipe=uint8_t(get(1));
      for(size_t v=0;v<mod2Depths;v++){auto x=get(1);ok &= x<=100;if(v<size_t(ShuffleDepths))m.depth[v]=uint8_t(x);}
      m.form=uint8_t(get(1));m.degree=uint8_t(get(1));m.arpMode=uint8_t(get(1));
      for(size_t v=0;v<mod2Arp;v++){auto x=get(1);if(v<size_t(ArpSettings)){ok &= int(x)>=arpSettingMin(int(v))&&int(x)<=arpSettingMax(int(v))&&!(v==ArpSetBass&&x==1);m.arp[v]=uint8_t(x);}}
      ok &= tr<uint32_t(Tracks)&&r<uint32_t(MaxRows)&&type<uint32_t(ModifierTypes)&&m.semitones>=-24&&m.semitones<=24&&c.every>=1&&c.every<=8&&c.occurrence>=1&&c.occurrence<=c.every&&
            validTargets(m.targets)&&m.recipe<ShuffleRecipes&&m.form<ChordForms&&m.degree<ChordDegrees&&m.arpMode<ArpModes;
      if(ok){auto &s=p.tracks[tr].steps[r];s.modifier2=m;s.eventConditions[4]=c;}}
  }
  // AMAL33: OFFSET and ARP REPEATS; older payloads play every cell once.
  if(b[4]>=33){get(2);for(size_t k=0;k<repeatsCount;k++){auto tr=get(1),r=get(2),c=get(1),n=get(1);
    ok &= tr<uint32_t(Tracks)&&r<uint32_t(MaxRows)&&(c==4||c==5)&&n>=1&&n<=uint32_t(MaxRepeats);
    if(ok)cellModifier(p.tracks[tr].steps[r],int(c)).repeats=uint8_t(n);}}
  if(b[4]>=34){get(2);for(size_t k=0;k<lfoCount;k++){auto tr=get(1),r=get(2),slot=get(1),shape=get(1),rate=get(1),depth=get(1),targets=get(1),seed=get(4),occ=get(1),every=get(1);
    ok &= tr<uint32_t(Tracks)&&r<uint32_t(MaxRows)&&slot<2&&shape<LfoShapes&&rate<=100&&depth<=100&&(targets>=1||targets==LfoAllTargets)&&every>=1&&every<=8&&occ>=1&&occ<=every;
    if(ok){auto &f=p.tracks[tr].steps[r].fx[slot];f.lfo={uint8_t(shape),uint8_t(rate),uint8_t(depth),uint8_t(targets),seed};f.lfoCondition={uint8_t(occ),uint8_t(every)};}}}
  if(b[4]>=35){get(2);for(size_t k=0;k<everyCount;k++){auto tr=get(1),r=get(2),slot=get(1);
    ok &= tr<uint32_t(Tracks)&&r<uint32_t(MaxRows)&&slot<2;if(ok)p.tracks[tr].steps[r].fx[slot].randomEveryStep=true;}}
  // AMAL36: each track's OUT; older payloads play every track on 1-2.
  if(b[4]>=36)for(auto &t:p.tracks){auto v=get(1);ok&=v<uint32_t(TrackOutValues);t.out=uint8_t(v);}
  // AMAL37: the compressor's ON / OFF and MAKEUP; before, it was always on.
  if(b[4]>=37){p.master.comp[0]=get(1);p.master.comp[1]=get(1);ok&=p.master.comp[0]<=1&&p.master.comp[1]<=100;}
  else p.master.comp={{1,0}};
  // AMAL38: the sixteenth instrument slot, AMAL39: the seventeenth, AMAL40: the eighteenth, AMAL41: the nineteenth, AMAL42: the twentieth, AMAL43: the twenty-first; before, FIZMO, JD-990, MORPHINE, ACXEL, GENDYN and STEAMPIPE as a new session has them.
  if(b[4]>=38)for(int slot=BankSlots;slot<knownInstruments;slot++){auto one=[&](InstrumentPatch &patch){patch.engine=uint8_t(get(1));patch.seed=get(4);ok&=patch.engine<SynthEngines;};one(p.patches[size_t(slot)]);for(auto &own:p.trackPatches)one(own[size_t(slot)]);}
  if(b[4]>=39)for(auto &mask:p.localPatchMask){const uint32_t high=get(1);ok&=high<(1u<<(knownInstruments-16));mask|=high<<16;}
  if (!ok) {
    err = "PROJECT VALUES OUT OF RANGE";
    return false;
  }
  out = p;
  return true;
}
} // namespace amalthea
namespace amalthea {
bool Editor::speakersAction(SpeakerSettings &s,int &field,Action a,bool &changed){
  changed=false;
  const auto &m=speakerMap;const int fields=speakerFields(m);
  field=std::clamp(field,0,fields-1);
  if(a==Action::Up){field=(field+fields-1)%fields;return true;}
  if(a==Action::Down){field=(field+1)%fields;return true;}
  const int d=a==Action::Right?1:a==Action::Left?-1:0;
  if(!d)return false;
  const SpeakerSettings was=s;
  speakerStep(s,m,field,d);
  if(s==was)return true;
  changed=true;
  // what it plays now (the map is resolved again by the main loop; said from the settings)
  std::string name,value;
  if(field>=int(m.outputs.size())){name="ALIGN";value=s.align?std::to_string(s.align)+" MS":"OFF";}
  else{const auto &o=m.outputs[size_t(field)];name=o.device+" "+o.side;const int c=s.find(o.key);value=c>0?"CHANNEL "+std::to_string(c):"OFF";}
  notice=name;noticeDetail=value;noticeMs=900;noticeDetailSerial=++noticeSerial;
  return true;
}
std::vector<int> Editor::bluetoothListed()const{
  std::vector<int> r;for(size_t i=0;i<bluetoothView.devices.size();i++)if(bluetoothView.devices[i].audio==(bluetoothSide==BluetoothSound))r.push_back(int(i));return r;
}
void Editor::bluetoothFound(std::vector<BluetoothView::Device> found){
  const auto before=bluetoothListed();const int at=bluetoothItem-BluetoothRows,past=at-int(before.size());
  const std::string on=bluetooth.enabled&&at>=0&&past<0?bluetoothView.devices[size_t(before[size_t(at)])].address:"";
  for(auto &was:bluetoothView.devices)if(was.connected&&!was.audio&&!was.host&&was.address==bluetooth.remembered&&bluetooth.enabled){   // a controller gone by itself: said, wherever the player is
    if(std::any_of(found.begin(),found.end(),[&](const BluetoothView::Device &d){return d.address==was.address&&d.connected;}))continue;
    notice=(was.name.empty()?was.address:was.name)+" LOST";noticeDetail.clear();noticeMs=2500;++noticeSerial;
  }
  bluetoothView.devices=std::move(found);const auto after=bluetoothListed();
  if(!on.empty()){   // (gone from the list: SEARCH, never another device under the thumb)
    bluetoothItem=BluetoothSearchItem;for(size_t i=0;i<after.size();i++)if(bluetoothView.devices[size_t(after[i])].address==on)bluetoothItem=BluetoothRows+int(i);
  }else if(past>=0)bluetoothItem=BluetoothRows+int(after.size())+past;
}
void numberTwins(std::vector<BluetoothView::Device> &d){
  std::map<std::string,std::vector<size_t>> of;
  for(size_t i=0;i<d.size();i++)if(!d[i].name.empty())of[d[i].name].push_back(i);
  for(auto &[name,at]:of){
    if(at.size()<2)continue;
    std::sort(at.begin(),at.end(),[&](size_t a,size_t b){return d[a].address<d[b].address;});
    for(size_t k=0;k<at.size();k++)d[at[k]].name=name+" "+std::to_string(k+1);
  }
}
} // namespace amalthea
