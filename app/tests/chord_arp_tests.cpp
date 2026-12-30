// MOD column CHORD and ARP, and BAY AREA's percussion (its families, its NOTE generation).
#include "legacy_project.hpp"
#include "core.hpp"
#include "audio.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <string>
#include <vector>
using namespace amalthea;
extern "C" const char *amalthea_native_family(int, unsigned);
extern "C" int amalthea_native_percussive(int, unsigned);
static void require(bool b,const char*s){if(!b){fprintf(stderr,"FAIL: %s\n",s);exit(1);}}
struct Hit{int note,step;unsigned voices;};
// Track 0's strikes over its first `steps` NOTE steps: the last note started in a block, how many
// voices started with it, and the NOTE step.
static std::vector<Hit> hits(const Project&p,int steps){
  Audio a;a.submit(p,true);std::vector<Hit> out;std::vector<float> x(32*2);uint64_t seen=0;
  for(int guard=0;guard<800000;guard++){a.render(x.data(),32);
    int step=int(a.stats.advances[0].load())-1;if(step>=steps)break;
    uint64_t now=a.stats.triggers[0];if(now!=seen){out.push_back({a.stats.lastNote[0],step,unsigned(now-seen)});seen=now;}}
  return out;
}
static std::vector<int> notes(const std::vector<Hit>&h){std::vector<int> n;for(auto x:h)n.push_back(x.note);return n;}
static Project major(){Project p=blankProject();p.scale=3;p.root=0;p.tracks[0].length=16;return p;}
static Modifier cell(ModifierType t){Modifier m;m.type=t;return m;}
int main(){
  // CHORD: triads of the scale, their forms and degrees.
  {Project p=major();
   auto is=[&](std::array<int,3> got,std::array<int,3> want,const char*s){require(got==want,s);};
   is(chordNotes(60,FormTriad,0,p),{60,64,67},"C major triad");
   is(chordNotes(62,FormTriad,0,p),{62,65,69},"on D: D minor, the scale's own quality");
   is(chordNotes(71,FormTriad,0,p),{71,74,77},"on B: diminished");
   is(chordNotes(60,FormTriad,1,p),{62,65,69},"degree II from C: D minor");
   is(chordNotes(60,FormTriad,4,p),{67,71,74},"degree V from C: G major");
   is(chordNotes(60,FormInv1,0,p),{64,67,72},"first inversion");
   is(chordNotes(60,FormInv2,0,p),{55,60,64},"second inversion: the fifth below");
   is(chordNotes(60,FormOpen,0,p),{60,67,76},"open");
   is(chordNotes(60,FormSus2,0,p),{60,62,67},"sus2");is(chordNotes(60,FormSus4,0,p),{60,65,67},"sus4");
   is(chordNotes(60,FormPower,0,p),{60,67,72},"power");is(chordNotes(60,FormLow,0,p),{48,60,67},"low root");
   for(int f=0;f<ChordForms;f++)for(int d=0;d<ChordDegrees;d++)for(int n=40;n<80;n++)for(int x:chordNotes(n,f,d,p))require(scaleNote(x,p)==x,"every chord note is of the scale");
   p.scale=0;is(chordNotes(61,FormTriad,0,p),{61,65,68},"CHROMATIC: a major triad on any note");
   require(modifierText(cell(ModifierType::Chord))=="TRI"&&modifierText(cell(ModifierType::Arp))=="ARP","cell texts");}
  // CHORD in playback: three voices at once, on the condition; a later plain note is one voice.
  {Project p=major();p.tracks[0].steps[0].note=60;p.tracks[0].steps[4].note=62;auto m=cell(ModifierType::Chord);m.form=FormInv1;p.tracks[0].steps[0].modifier=m;
   eventCondition(p.tracks[0].steps[0],4)={1,2};
   auto h=hits(p,32);require(h.size()==4,"two strikes a cycle");
   require(h[0].voices==3&&h[0].note==72&&h[0].step==0,"the chord: three voices (its last, the root an octave up)");
   require(h[1].voices==1&&h[1].note==62,"the plain note: one voice");
   require(h[2].voices==1&&h[2].note==60,"cycle 2: the condition is not met, the note alone");}
  // ARP: pools and the order of its modes.
  {Project p=major();auto a=Modifier{}.arp;std::array<int,MaxArpNotes> pool{};
   a[ArpSetRange]=2;int n=arpPool(60,a,p,pool);require(n==6&&pool[0]==60&&pool[1]==64&&pool[2]==67&&pool[3]==72&&pool[5]==79,"a triad over two octaves");
   a[ArpSetForm]=0;a[ArpSetRange]=3;n=arpPool(60,a,p,pool);require(n==3&&pool[2]==84,"the note alone over three octaves");
   a[ArpSetForm]=1+FormTriad;a[ArpSetRange]=4;n=arpPool(100,a,p,pool);for(int i=0;i<n;i++)require(pool[i]<=119,"never past note 119");
   uint32_t seed=5;auto seq=[&](int mode,int size,int count){std::vector<int> v;int prev=-1;for(int i=0;i<count;i++){prev=arpIndex(mode,i,size,prev,seed);v.push_back(prev);}return v;};
   require(seq(ArpUp,3,4)==std::vector<int>({0,1,2,0}),"UP");require(seq(ArpDown,3,4)==std::vector<int>({2,1,0,2}),"DOWN");
   require(seq(ArpUpDown,3,6)==std::vector<int>({0,1,2,1,0,1}),"UP DOWN");require(seq(ArpDownUp,3,5)==std::vector<int>({2,1,0,1,2}),"DOWN UP");
   require(seq(ArpUpDownInclusive,3,7)==std::vector<int>({0,1,2,2,1,0,0}),"UP DOWN +: the ends twice");
   require(seq(ArpConverge,4,4)==std::vector<int>({0,3,1,2}),"CONVERGE");require(seq(ArpDiverge,4,4)==std::vector<int>({2,1,3,0}),"DIVERGE");
   require(seq(ArpPinky,3,6)==std::vector<int>({0,2,1,2,0,2}),"PINKY");require(seq(ArpThumb,3,6)==std::vector<int>({1,0,2,0,1,0}),"THUMB");
   require(seq(ArpSkip,4,8)==std::vector<int>({0,2,1,3,2,0,3,1}),"SKIP");require(seq(ArpStutter,3,6)==std::vector<int>({0,0,1,1,2,2}),"STUTTER");
   auto r=seq(ArpRandom,4,200);for(size_t i=1;i<r.size();i++)require(r[i]!=r[i-1]&&r[i]>=0&&r[i]<4,"RANDOM: never twice running");
   auto w=seq(ArpWalk,5,200);for(size_t i=1;i<w.size();i++)require(std::abs(w[i]-w[i-1])==1,"WALK: a step at a time");
   for(int m=0;m<ArpModes;m++){auto v=seq(m,1,4);for(int x:v)require(x==0,"one note: always it");}}
  // ARP in playback: 2X, LENGTH 4, a triad: eight notes up, then silence to the next cycle.
  {Project p=major();p.tracks[0].steps[0].note=60;p.tracks[0].steps[0].modifier=cell(ModifierType::Arp);
   auto h=hits(p,16);require(notes(h)==std::vector<int>({60,64,67,60,64,67,60,64}),"UP at 2X for four steps");
   for(auto x:h)require(x.step<4&&x.voices==1,"inside its LENGTH, one voice a note");
   // A note inside the span moves it (the pattern goes on); a note-off ends it.
   p.tracks[0].steps[2].note=62;h=hits(p,16);require(notes(h)==std::vector<int>({60,64,67,60,65,69,62,65}),"a note moves the arpeggio to its triad");
   p.tracks[0].steps[2].note=-2;h=hits(p,16);require(h.size()==4,"a note-off ends it");
   // An empty row: the track's last note.
   p=major();p.tracks[0].steps[0].note=60;p.tracks[0].steps[8].modifier=cell(ModifierType::Arp);h=hits(p,16);
   require(notes(h)==std::vector<int>({60,60,64,67,60,64,67,60,64}),"rooted on the last note played");
   // RATE, RANGE, FORM NOTE, BASS, DENSITY, OCT RND, GATE.
   p=major();p.tracks[0].steps[0].note=60;auto m=cell(ModifierType::Arp);m.arp[ArpSetRate]=4;m.arp[ArpSetForm]=0;m.arp[ArpSetRange]=3;m.arp[ArpSetLength]=6;m.arpMode=ArpDown;
   p.tracks[0].steps[0].modifier=m;h=hits(p,16);require(notes(h)==std::vector<int>({84,72,60,84,72,60}),"1X, the note alone over three octaves, DOWN");
   m.arp[ArpSetBass]=3;p.tracks[0].steps[0].modifier=m;h=hits(p,16);require(notes(h)==std::vector<int>({48,72,60,48,72,60}),"BASS 3: every third note the lowest, an octave down");
   m.arp[ArpSetBass]=0;m.arp[ArpSetDensity]=50;m.arp[ArpSetLength]=64;m.arp[ArpSetRate]=8;p.tracks[0].length=64;p.tracks[0].steps[0].modifier=m;h=hits(p,64);
   require(h.size()>60&&h.size()<200,"DENSITY 50: about half of 256 notes");
   m.arp[ArpSetDensity]=100;m.arp[ArpSetOctave]=100;m.arp[ArpSetRange]=1;p.tracks[0].steps[0].modifier=m;h=hits(p,8);
   for(auto x:h)require(x.note==48||x.note==72,"OCT RND 100: every note an octave off");
   // A condition: cycle 2 plays the note as written.
   p=major();p.tracks[0].steps[0].note=60;p.tracks[0].steps[0].modifier=cell(ModifierType::Arp);eventCondition(p.tracks[0].steps[0],4)={1,2};h=hits(p,32);
   require(h.size()==9&&h[8].step==16&&h[8].note==60,"its condition not met: the note alone");}
  // ARP spans its LENGTH: the pan, volume and sends of every row it spans play, note or not.
  {Project p=major();auto &t=p.tracks[0];t.steps[0].note=60;auto m=cell(ModifierType::Arp);m.arp[ArpSetLength]=8;t.steps[0].modifier=m;
   t.steps[3].locks[NotePan]=0;t.steps[5].locks[NotePan]=100;   // empty rows: hard left, then hard right
   Audio a;a.submit(p,true);std::vector<float> x(32*2);std::array<double,16> left{},right{};
   for(int guard=0;guard<800000;guard++){a.render(x.data(),32);int step=int(a.stats.advances[0].load())-1;if(step>=8)break;if(step<0)continue;
     for(int i=0;i<32;i++){left[size_t(step)]+=x[size_t(2*i)]*x[size_t(2*i)];right[size_t(step)]+=x[size_t(2*i+1)]*x[size_t(2*i+1)];}}
   require(left[1]>0&&right[1]>0&&std::abs(left[1]-right[1])<.2*(left[1]+right[1]),"before: the note's own pan (centre)");
   require(left[4]>20*right[4],"row 4 of the arpeggio: hard left, from its row");
   require(right[6]>20*left[6],"row 6: hard right, from its row");
   auto rows=arpRows(t);require(rows[0]&&rows[7]&&!rows[8],"an ARP spans its LENGTH in NOTE rows");
   // Nothing on the rows it spans: every step repeats the values of the note that started it.
   {Project q=major();auto &u=q.tracks[0];u.steps[0].note=60;u.steps[0].modifier=m;u.steps[0].locks[NotePan]=0;
    Audio b;b.submit(q,true);std::array<double,16> l{},r{};
    for(int guard=0;guard<800000;guard++){b.render(x.data(),32);int step=int(b.stats.advances[0].load())-1;if(step>=8)break;if(step<0)continue;
      for(int i=0;i<32;i++){l[size_t(step)]+=x[size_t(2*i)]*x[size_t(2*i)];r[size_t(step)]+=x[size_t(2*i+1)]*x[size_t(2*i+1)];}}
    for(int k=0;k<8;k++)require(l[size_t(k)]>0&&l[size_t(k)]>20*r[size_t(k)],"no values on its rows: the starting note's pan on every step");}
   m.arp[ArpSetLength]=20;t.steps[12].modifier=m;rows=arpRows(t);int on=0;for(bool b:rows)on+=b;require(on==16,"a long one wraps round the column");}
  // Drawing NOTE with its parameters (Shift + hold X), or one parameter over the column: the rows an
  // ARP spans get pan, volume and sends too.
  {Editor e;e.project=major();auto &t=e.project.tracks[0];auto m=cell(ModifierType::Arp);m.arp[ArpSetLength]=16;t.steps[0].modifier=m;
   e.column=0;e.density[0][0]=25;e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
   int empty=0,drawn=0;for(int r=0;r<16;r++)if(t.steps[r].note<0){empty++;drawn+=t.steps[r].locks[NotePan]!=Inherit&&t.steps[r].locks[NoteVolume]!=Inherit;}
   require(empty>0&&drawn==empty,"Shift + hold X on NOTE: every row under the ARP gets its pan and volume");
   Editor w;w.project=major();auto &u=w.project.tracks[0];u.steps[0].note=60;u.steps[0].modifier=m;
   w.column=0;w.row=0;w.action(Action::Enter);w.eventTab=2+NotePan;w.eventField=0;w.action(Action::ShiftDown);w.action(Action::RandomizeColumn);w.action(Action::ShiftUp);
   int set=0;for(int r=0;r<16;r++)set+=u.steps[r].locks[NotePan]!=Inherit;require(set==16,"one parameter over the column: the ARP's rows too");
   Editor plain;plain.project=major();auto &v=plain.project.tracks[0];v.steps[0].note=60;
   plain.column=0;plain.row=0;plain.action(Action::Enter);plain.eventTab=2+NotePan;plain.eventField=0;plain.action(Action::ShiftDown);plain.action(Action::RandomizeColumn);plain.action(Action::ShiftUp);
   set=0;for(int r=0;r<16;r++)set+=v.steps[r].locks[NotePan]!=Inherit;require(set==1,"without an ARP: only rows that hold a note");}
  // Every step view's CONDITION gets the value overlay (here a NOTE lock tab).
  {Editor e;e.project=major();e.column=0;e.row=0;e.action(Action::Enter);e.eventTab=2;e.eventField=e.fieldCount()-1;
   require(e.conditionField(),"a lock tab's CONDITION");e.action(Action::Up);
   require(e.notice==std::string(noteParameterName(0))+" CONDITION"&&e.noticeDetail==conditionText(parameterCondition(e.pending,0,2))&&e.noticeDetailSerial==e.noticeSerial,"lock CONDITION overlaid");}
  // Editing: CHORD (FORM, DEGREE on one tab), ARP (MODE, then two tabs). Sessions keep them.
  {Editor e;e.project=major();e.column=4;e.row=1;e.action(Action::Enter);
   for(int i=0;i<5;i++)e.action(Action::Up);
   require(e.pending.modifier.type==ModifierType::Chord&&e.eventTabCount()==2&&e.fieldCount()==3,"CHORD: TYPE FORM DEGREE, then CONDITION");
   e.action(Action::Right);e.action(Action::Up);require(e.pending.modifier.form==FormInv1,"FORM");
   e.action(Action::Right);for(int i=0;i<4;i++)e.action(Action::Up);require(e.pending.modifier.degree==4,"DEGREE V");
   e.action(Action::Right);require(e.eventField==2,"DEGREE is the last field");e.action(Action::NextTrack);require(e.modConditionTab()&&e.conditionField(),"then the CONDITION tab");
   e.action(Action::Up);require(e.notice=="MODIFIER 1 CONDITION"&&e.noticeDetail==conditionText(eventCondition(e.pending,4))&&e.noticeDetailSerial==e.noticeSerial,"CONDITION: its value overlaid like the other fields");
   e.action(Action::Down);
   e.action(Action::Enter);auto chord=e.project.tracks[0].steps[1].modifier;
   e.row=2;e.action(Action::Enter);for(int i=0;i<6;i++)e.action(Action::Up);
   require(e.pending.modifier.type==ModifierType::Arp&&e.eventTabCount()==4&&e.fieldCount()==3,"ARP: TYPE / MODE / REPEATS, two tabs, CONDITION");
   e.action(Action::Right);e.action(Action::Up);e.action(Action::Up);require(e.pending.modifier.arpMode==ArpUpDown,"MODE");
   e.action(Action::Left);e.action(Action::NextTrack);require(e.arpSetting()==ArpSetRate&&e.fieldCount()==4,"ARP tab: RATE first, four fields, no CONDITION");
   e.action(Action::Up);require(e.pending.modifier.arp[ArpSetRate]==7,"RATE 3X");
   e.action(Action::Right);e.action(Action::Up);e.action(Action::Up);require(e.pending.modifier.arp[ArpSetLength]==6,"LENGTH");
   e.action(Action::Right);e.action(Action::Right);e.action(Action::Down);require(e.pending.modifier.arp[ArpSetGate]==45,"GATE in fives");
   e.action(Action::Right);require(e.arpSetting()==ArpSetGate&&!e.conditionField(),"GATE ends the ARP tab");
   {auto c=eventCondition(e.pending,4);e.action(Action::Up);e.action(Action::Down);require(eventCondition(e.pending,4).every==c.every&&eventCondition(e.pending,4).occurrence==c.occurrence&&e.pending.modifier.arp[ArpSetGate]==45,"the ARP tab leaves the condition alone");}
   e.action(Action::PrevTrack);require(e.repeatsField()&&!e.conditionField(),"the first tab ends with REPEATS");
   e.action(Action::Up);e.action(Action::Up);require(e.pending.modifier.repeats==3&&e.notice=="MODIFIER 1 REPEATS","REPEATS 3");
   e.action(Action::NextTrack);e.action(Action::Right);require(e.arpSetting()==ArpSetGate,"back to GATE");
   e.action(Action::NextTrack);require(e.arpSetting()==ArpSetBass,"NOTES keeps the field's place: BASS");
   e.action(Action::Up);require(e.pending.modifier.arp[ArpSetBass]==2,"BASS: OFF, then EVERY 2");
   e.action(Action::Down);require(e.pending.modifier.arp[ArpSetBass]==0,"and back to OFF");
   e.action(Action::Up);e.action(Action::Left);e.action(Action::Left);e.action(Action::Left);require(e.arpSetting()==ArpSetForm,"FORM");
   for(int i=0;i<3+ChordForms;i++)e.action(Action::Down);require(e.pending.modifier.arp[ArpSetForm]==0,"FORM stops at NOTE");
   e.action(Action::NextTrack);require(e.modConditionTab()&&e.conditionField(),"after NOTES: CONDITION");
   e.action(Action::Enter);auto arp=e.project.tracks[0].steps[2].modifier;require(arp.repeats==3,"REPEATS committed");
   require(arp.arpMode==ArpUpDown&&arp.arp[ArpSetRate]==7&&arp.arp[ArpSetLength]==6&&arp.arp[ArpSetBass]==2,"ARP committed");
   Project q;std::string err;require(decodeProject(q,encodeProject(e.project),err),"AMAL32 round trip");
   require(q.tracks[0].steps[1].modifier==chord&&q.tracks[0].steps[2].modifier==arp,"CHORD and ARP cells round trip");
   auto b=fifteenSlotBytes(encodeProject(e.project));auto bad=b;bad[bad.size()-1-(Tracks*3+4+2+2+2+5+Tracks+2)]=1;legacyCrc(bad);require(!decodeProject(q,bad,err),"BASS 1 is refused");   // (the empty MOD 2 column, REPEATS, FX LFOs and the tracks' OUT follow)
   // Hold X on a setting draws it alone.
   e.action(Action::Enter);e.action(Action::NextTrack);auto before=e.pending.modifier;for(int i=0;i<6;i++)e.randomizeEventParameter(false);
   auto now=e.pending.modifier;now.arp[ArpSetRate]=before.arp[ArpSetRate];require(now==before,"hold X: the selected setting only");e.action(Action::Cancel);}
  // BAY AREA: 54 families drawn, every new one sounds (finite, audible); percussion is struck.
  {std::set<std::string> names;std::vector<uint32_t> firstSeed;std::vector<std::string> order;
   for(uint32_t seed=1;seed<400000&&names.size()<54;seed++){std::string n=amalthea_native_family(8,seed);if(names.insert(n).second){order.push_back(n);firstSeed.push_back(seed);}}
   require(names.size()==54,"BAY AREA draws 54 families (58, four retired)");
   int percussive=0;for(auto s:firstSeed)percussive+=amalthea_native_percussive(8,s);require(percussive==28,"28 of them percussion");
   require(names.count("ANVIL")&&names.count("STEAM KICK")&&names.count("SCRAP SNARE")&&names.count("TURBINE"),"the new families");
   for(size_t k=0;k<firstSeed.size();k++){
     static const std::set<std::string> fresh={"ANVIL","PIPE HIT","RIVET","STEAM KICK","FOUNDRY KICK","SCRAP SNARE","SHEET METAL","GIRDER","CHAIN","PISTON","HAMMER","IRON TOM","STATIC SNARE","GEAR CLICK","FURNACE THUD","BOLT TICK","TANK DRUM","SPRING CLANG","WELD SPARK","RAIL STRIKE","SLAG HIT","PULSE KICK","RUST RIM","DUNGEON TOM","BOILER","CABLE SNAP","FORGE BELL","CRUSHER","TURBINE","RUST FIELD","SHORTWAVE","FURNACE BREATH","CORRODED AIR","GRAIN STORM"};
     if(!fresh.count(order[k]))continue;
     Project p=blankProject();p.tracks[0].steps[0].note=60;p.tracks[0].length=16;editTrackPatch(p,0,0).engine=8;editTrackPatch(p,0,0).seed=firstSeed[k];
     Audio a;a.submit(p,true);std::vector<float> x(64*2);float peak=0;bool finite=true;
     for(int i=0;i<44100/64;i++){a.render(x.data(),64);for(float v:x){finite&=std::isfinite(v);peak=std::max(peak,std::fabs(v));}}
     if(!finite||peak<1e-3f){fprintf(stderr,"%s: peak %g\n",order[k].c_str(),peak);require(false,"every new family sounds");}}
   // The NOTE generator: percussion gets hits (no long notes); other BAY AREA sounds few. Never a tie.
   auto ties=[&](uint32_t seed,int engine){Editor e;e.project=blankProject();editTrackPatch(e.project,0,0)={uint8_t(engine),seed};int n=0;
     for(int k=0;k<60;k++){e.project.seed=uint32_t(k*7919+1);e.density[0][0]=50;e.action(Action::RandomizeColumn);for(int r=0;r<16;r++){const auto&s=e.project.tracks[0].steps[r];require(s.note!=-3,"never a tie");n+=s.note>=0&&s.length>1;}}return n;};
   uint32_t perc=0,melodic=0;for(auto s:firstSeed){if(!perc&&amalthea_native_percussive(8,s))perc=s;if(!melodic&&!amalthea_native_percussive(8,s)&&std::string(amalthea_native_family(8,s))!="GRAIN STORM")melodic=s;}
   require(ties(perc,8)==0,"BAY AREA percussion: never a long note");
   int bay=ties(melodic,8),vap=ties(1234,0);require(bay*2<vap,"other BAY AREA sounds: far fewer long notes");}
  puts("chord / arp / bay area tests passed");
}
