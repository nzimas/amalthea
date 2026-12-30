// MOD column SHUFFLE: recipes that replay the NOTE column, per-step variations, editing, sessions.
#include "legacy_project.hpp"
#include "core.hpp"
#include "audio.hpp"
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace amalthea;
static void require(bool b,const char*s){if(!b){fprintf(stderr,"FAIL: %s\n",s);exit(1);}}
// Every strike on `track` over the first `steps` NOTE steps of track 0's walk: the note, and the
// NOTE step (of track 0's column) it fell in.
struct Strike{int note,step;};
static std::vector<Strike> strikes(const Project&p,int steps,int track=0){
  Audio a;a.submit(p,true);std::vector<Strike> out;std::vector<float> x(64*2);uint64_t seen=0;
  for(int guard=0;guard<400000;guard++){a.render(x.data(),64);
    int step=int(a.stats.advances[0].load())-1;if(step>=steps)break;
    if(a.stats.triggers[track]!=seen){seen=a.stats.triggers[track];out.push_back({a.stats.lastNote[track],step});}}
  return out;
}
static std::vector<int> notes(const std::vector<Strike>&s){std::vector<int> n;for(auto x:s)n.push_back(x.note);return n;}
static Modifier plain(int recipe){Modifier m{0,ModifierType::Shuffle};m.recipe=uint8_t(recipe);m.depth.fill(0);return m;}
// Sixteen rows, sixteen different notes (row r plays 60 + r).
static Project ramp(){Project p=blankProject();p.scale=0;auto&t=p.tracks[0];t.length=16;for(int r=0;r<16;r++)t.steps[r].note=int16_t(60+r);return p;}
int main(){
  // Names, the cell text and the recipe map.
  {require(modifierText(plain(RecipeAny))=="SHF","a SHUFFLE cell shows SHF");
   require(std::string(shuffleRecipeName(RecipeTrade))=="TRADE"&&std::string(shuffleDepthName(DepthRatchet))=="RATCHET"&&std::string(shuffleDepthName(DepthLock+NoteReverb))=="REVERB SEND","recipe and depth names");
   int covered=0;for(int t=0;t<ShuffleTabs;t++)covered+=int(shuffleTabDepths(t).size());require(covered==ShuffleDepths,"the three tabs hold every depth");
   std::array<uint8_t,4> chop{{0,2,1,3}};
   for(int k=0;k<8;k++){
     require(shuffleSource(RecipeRepeat,k,2,chop)==k%2,"REPEAT loops its window");
     require(shuffleSource(RecipeHalf,k,4,chop)==k/2,"HALF TIME");
     require(shuffleSource(RecipeDouble,k,4,chop)==2*k,"DOUBLE");
     static const int reverse[8]={0,3,2,1,4,7,6,5};require(shuffleSource(RecipeReverse,k,4,chop)==reverse[k],"REVERSE keeps each window's first step");
     require(shuffleSource(RecipeAsWritten,k,4,chop)==k&&shuffleSource(RecipeRoll,k,4,chop)==k,"AS WRITTEN and ROLL keep the steps");}
   for(int k=0;k<16;k++){static const int chopped[16]={0,1,2,3,8,9,10,11,4,5,6,7,12,13,14,15};require(shuffleSource(RecipeChop,k,4,chop)==chopped[k],"CHOP moves whole beats");}}
  // Playback: AS WRITTEN with every depth off plays exactly as written.
  {auto p=ramp();p.tracks[0].steps[0].modifier=plain(RecipeAsWritten);auto n=notes(strikes(p,32));
   require(n.size()==32,"one strike a step");for(int i=0;i<32;i++)require(n[i]==60+i%16,"AS WRITTEN, no depths: the steps as written");}
  // HALF TIME from row 1: the cycle plays its first half at half speed, then restarts as written.
  {auto p=ramp();p.tracks[0].steps[0].modifier=plain(RecipeHalf);auto n=notes(strikes(p,32));
   for(int i=0;i<16;i++)require(n[i]==60+i/2,"HALF TIME");
   p.tracks[0].steps[0].modifier=plain(RecipeDouble);n=notes(strikes(p,16));
   for(int i=0;i<16;i++)require(n[i]==60+(2*i)%16,"DOUBLE wraps along the column");}
  // From row 9, on a 1:2 condition: rows 1..8 and the second cycle play as written.
  {auto p=ramp();p.tracks[0].steps[8].modifier=plain(RecipeHalf);eventCondition(p.tracks[0].steps[8],4)={1,2};auto n=notes(strikes(p,48));
   for(int i=0;i<48;i++){int r=i%16,cycle=i/16;int want=cycle%2==0&&r>=8?68+(r-8)/2:60+r;require(n[i]==want,"SHUFFLE holds from its row to the cycle's end, on its condition");}}
  // A shorter MOD column ends the shuffle with its own cycle.
  {auto p=ramp();p.tracks[0].columns[4].length=8;p.tracks[0].steps[0].modifier=plain(RecipeHalf);eventCondition(p.tracks[0].steps[0],4)={1,2};
   auto n=notes(strikes(p,16));for(int i=0;i<16;i++)require(n[i]==(i<8?60+i/2:60+i),"the MOD column's next cycle plays as written");}
  // REPEAT and REVERSE draw their windows; ANY a breaking recipe each time.
  {auto p=ramp();p.tracks[0].steps[0].modifier=plain(RecipeRepeat);auto n=notes(strikes(p,16));
   int w=1;while(w<16&&n[w]!=60)w++;require(w==1||w==2||w==4||w==8,"REPEAT: a window of 1, 2, 4 or 8");
   for(int i=0;i<16;i++)require(n[i]==60+i%w,"REPEAT loops its window");
   // (ROLL, CHOP and TRADE may sound as written on one ramp without depths; most draws do not.)
   p.tracks[0].steps[0].modifier=plain(RecipeAny);int broken=0;auto m=notes(strikes(p,128));require(m.size()>=128,"ANY: every cycle plays");
   for(int c=0;c<8;c++){bool same=true;for(int i=0;i<16;i++)same&=m[c*16+i]==60+i;broken+=!same;}
   require(broken>=4,"ANY breaks the steps, with a new recipe each cycle");}
  // RATCHET 100: every step struck at least twice, inside its own step; ROLL also ratchets.
  {auto p=ramp();auto m=plain(RecipeAsWritten);m.depth[DepthRatchet]=100;p.tracks[0].steps[0].modifier=m;auto s=strikes(p,16);
   std::array<int,16> per{};for(auto x:s){require(x.step>=0&&x.step<16,"strikes stay in the cycle");per[x.step]++;require(x.note==60+x.step,"a ratchet repeats its step's note");}
   for(int k=0;k<16;k++)require(per[k]>=2&&per[k]<=4,"2 to 4 strikes a step");
   m.depth[DepthRatchet]=0;m.depth[DepthFlam]=100;p.tracks[0].steps[0].modifier=m;s=strikes(p,16);per={};for(auto x:s)per[x.step]++;
   for(int k=0;k<16;k++)require(per[k]==2,"FLAM: a grace strike and the full one");}
  // GAP 100: the step it starts on, then silence to the cycle's end.
  {auto p=ramp();auto m=plain(RecipeAsWritten);m.depth[DepthGap]=100;p.tracks[0].steps[4].modifier=m;auto s=strikes(p,32);
   std::vector<int> steps;for(auto x:s)steps.push_back(x.step);
   std::vector<int> want;for(int i=0;i<32;i++)if(i%16<=4)want.push_back(i);require(steps==want,"GAP keeps the downbeat, silences the rest");}
  // TRADE: track 0 plays track 1's rhythm with its own notes; with no other notes, its own steps.
  {auto p=ramp();for(int r=0;r<16;r+=4)p.tracks[1].steps[r].note=40;p.tracks[1].length=16;p.tracks[0].steps[0].modifier=plain(RecipeTrade);
   auto s=strikes(p,16);require(s.size()==4,"track 1's four strikes");for(auto x:s)require(x.step%4==0&&x.note==60+x.step,"on track 0's own notes");
   for(int r=0;r<16;r++)p.tracks[1].steps[r].note=-1;auto n=notes(strikes(p,16));
   require(n.size()==16,"no other track: the track's own steps");for(int i=0;i<16;i++)require(n[i]==60+i,"as written");
   // A borrowed step on an empty row of its own takes the track's last note.
   p=ramp();for(int r=1;r<16;r++)p.tracks[0].steps[r].note=-1;p.tracks[1].length=16;for(int r=0;r<16;r++)p.tracks[1].steps[r].note=40;p.tracks[0].steps[0].modifier=plain(RecipeTrade);
   n=notes(strikes(p,16));require(n.size()==16,"every step of track 1");for(int x:n)require(x==60,"the last note of its own");}
  // Variations, drawn: NOTE stays in the scale; the locks move around the step's values.
  {Project p=blankProject();p.scale=5;p.root=2;auto&t=p.tracks[0];t.delaySend=20;uint32_t seed=11;
   auto m=plain(RecipeAsWritten);m.depth[DepthNote]=100;m.depth[DepthLock+NotePan]=40;m.depth[DepthLock+NoteVolume]=100;m.depth[DepthLock+NoteDelay]=60;m.depth[DepthTone]=100;
   int moved=0,panned=0,thrown=0;
   for(int i=0;i<400;i++){Step s;int note=62;auto h=applyShuffleVariation(m,RecipeAsWritten,i,s,note,t,p,seed);
     require(h.play&&h.hits==1&&!h.flam,"no rhythm depths: one plain strike");require(h.tone>=0&&h.tone<ShuffleTones,"TONE 100: a variation every step");
     require(scaleNote(note,p)==note&&note>=50&&note<=74,"NOTE: of the scale, within an octave");moved+=note!=62;
     // (A depth is also how often: a step not varied keeps the track's value.)
     panned+=s.locks[NotePan]!=Inherit;thrown+=s.locks[NoteDelay]!=Inherit;
     require(s.locks[NotePan]==Inherit||(s.locks[NotePan]>=30&&s.locks[NotePan]<=70),"PAN 40: within 20 of centre");
     require(i%4?s.locks[NoteVolume]>=20&&s.locks[NoteVolume]<=DefaultTrackLevel:s.locks[NoteVolume]==DefaultTrackLevel,"VOLUME: accents on the beat, softer between");
     require(s.locks[NoteDelay]==Inherit||(s.locks[NoteDelay]>=20&&s.locks[NoteDelay]<=80),"DELAY 60: throws up from the track's send");
     require(s.locks[NoteReverb]==Inherit&&s.length==1,"depths at 0 leave their parameters");}
   require(moved>100&&panned>100&&panned<220&&thrown>180&&thrown<300,"each depth varies about its share of the steps");
   require(shuffleToneVariation(p,0,3,0)!=shuffleToneVariation(p,0,3,1)&&shuffleToneVariation(p,0,3,0)==shuffleToneVariation(p,0,3,0)&&shuffleToneVariation(p,1,3,0)!=0,"tone variations: distinct, stable, never the patch itself");}
  // TONE in playback: the variations are cooked and played without upsetting the steps.
  {auto p=ramp();auto m=plain(RecipeAsWritten);m.depth[DepthTone]=100;p.tracks[0].steps[0].modifier=m;auto n=notes(strikes(p,16));
   require(n.size()==16,"TONE keeps every strike");for(int i=0;i<16;i++)require(n[i]==60+i,"and every note");}
  // Editing: TYPE SHUFFLE (after RANDOM), RECIPE, three depth tabs; START commits; sessions keep it.
  {Editor e;e.project=blankProject();e.column=4;e.row=3;e.action(Action::Enter);
   for(int i=0;i<4;i++)e.action(Action::Up);
   require(e.pending.modifier.type==ModifierType::Shuffle&&e.eventTabCount()==5,"SHUFFLE: TYPE / RECIPE, three depth tabs, CONDITION");
   require(e.pending.modifier.recipe==RecipeAny&&e.pending.modifier.depth[DepthRatchet]==30,"a new SHUFFLE: ANY, some ratchets");
   e.action(Action::Right);require(e.eventField==1&&!e.fieldGreyed(1),"RECIPE is a field");
   e.action(Action::Up);e.action(Action::Up);require(e.pending.modifier.recipe==RecipeRepeat,"UP: the next recipe");
   e.action(Action::Left);e.action(Action::NextTrack);require(e.shuffleTab()==0&&e.fieldCount()==4&&!e.hasConditionField()&&e.shuffleDepth()==DepthRatchet,"RHYTHM, from TYPE: RATCHET, no CONDITION");
   e.action(Action::Up);require(e.pending.modifier.depth[DepthRatchet]==35,"depths move in fives");
   e.action(Action::Right);e.action(Action::Right);e.action(Action::Up);require(e.pending.modifier.depth[DepthGap]==5,"GAP");
   e.action(Action::NextTrack);require(e.shuffleTab()==1&&e.shuffleDepth()==DepthLock+NoteVolume,"the TONE tab keeps the field's place: VOLUME");
   e.action(Action::Left);require(e.shuffleDepth()==DepthTone,"TONE");
   for(int i=0;i<5;i++)e.action(Action::Up);require(e.pending.modifier.depth[DepthTone]==25,"TONE 25%");
   e.action(Action::NextTrack);require(e.shuffleTab()==2&&e.fieldCount()==5,"SENDS: five sends, no CONDITION");
   for(int i=0;i<4;i++)e.action(Action::Right);require(!e.conditionField()&&e.shuffleDepth()>=0,"the last field is a send");
   e.action(Action::NextTrack);require(e.modConditionTab()&&e.fieldCount()==1&&e.conditionField(),"then the cell's CONDITION, on its own tab");
   e.action(Action::Up);require(!eventCondition(e.pending,4).always(),"the cell's condition");
   e.action(Action::NextTrack);require(e.eventTab==0&&e.eventField==0,"back to TYPE / RECIPE");
   e.action(Action::Right);require(e.fieldCount()==2&&!e.conditionField(),"TYPE / RECIPE: no CONDITION");
   e.action(Action::Enter);auto m=e.project.tracks[0].steps[3].modifier;
   require(m.type==ModifierType::Shuffle&&m.recipe==RecipeRepeat&&m.depth[DepthRatchet]==35&&m.depth[DepthGap]==5&&m.depth[DepthTone]==25,"committed");
   // Hold X on a depth: a new draw for that depth only.
   e.action(Action::Enter);e.action(Action::NextTrack);auto before=e.pending.modifier;bool drew=false;
   for(int i=0;i<8&&!drew;i++){e.randomizeEventParameter(false);auto now=e.pending.modifier;drew=now.depth[DepthRatchet]!=before.depth[DepthRatchet];now.depth[DepthRatchet]=before.depth[DepthRatchet];require(now==before,"only the selected depth is drawn");}
   require(drew,"hold X draws the depth");e.action(Action::Cancel);
   Project q;std::string err;require(decodeProject(q,encodeProject(e.project),err),"AMAL31 round trip");
   require(q.tracks[0].steps[3].modifier==m&&q.tracks[0].steps[4].modifier.type==ModifierType::None,"SHUFFLE cells round trip");
   // A selection takes the whole edited cell.
   Editor f;f.project=blankProject();f.column=4;f.row=0;f.shift2=true;for(int i=0;i<3;i++)f.action(Action::NextTrack);f.shift2=false;
   f.action(Action::Enter);for(int i=0;i<4;i++)f.action(Action::Up);f.action(Action::Enter);
   for(int r=0;r<4;r++)require(f.project.tracks[0].steps[r].modifier.type==ModifierType::Shuffle,"every selected row gets the SHUFFLE");}
  // Older sessions load; a damaged depth is refused.
  {Project p=blankProject();p.tracks[2].steps[7].modifier=plain(RecipeChop);p.tracks[2].steps[7].modifier.depth[DepthFlam]=55;auto b=encodeProject(p);
   require(b[4]==40,"sessions are AMAL40");b=fifteenSlotBytes(b);
   b.resize(b.size()-2-Tracks);b[4]=35;legacyCrc(b);   // (as AMAL35: the compressor's two bytes and the tracks' OUT off the end)
   const size_t mod2=Tracks*3+4+2+2+2;   // (the AMAL32 MOD 2 column, without cells, AMAL33's REPEATS and AMAL34's FX LFOs)
   Project q;std::string err;
   Project r=blankProject();auto rb=fifteenSlotBytes(encodeProject(r));rb.resize(rb.size()-2-Tracks);rb[4]=35;legacyCrc(rb);auto legacy=twelveSlotBytes(rb);require(decodeProject(q,legacy,err),"an AMAL25 payload still loads");
   rb.resize(rb.size()-mod2-5-3);rb[4]=29;legacyCrc(rb);require(decodeProject(q,rb,err),"an AMAL29 payload still loads");
   auto b30=b;b30.resize(b30.size()-mod2-5);b30[4]=30;legacyCrc(b30);require(decodeProject(q,b30,err)&&q.tracks[2].steps[7].modifier.depth[DepthFlam]==55,"an AMAL30 payload still loads, with its SHUFFLE");
   const size_t tail=5+mod2;   // (the AMAL31 CHORD / ARP counts and the MOD 2 column after the SHUFFLE cells)
   auto bad=b;bad[bad.size()-tail-1]=101;legacyCrc(bad);require(!decodeProject(q,bad,err),"a depth past 100 is refused");
   auto wide=b;wide.insert(wide.end()-tail,uint8_t(0));size_t at=wide.size()-tail-1-(4+ShuffleDepths)-1;wide[at]=uint8_t(ShuffleDepths+1);legacyCrc(wide);
   require(decodeProject(q,wide,err)&&q.tracks[2].steps[7].modifier.depth[DepthFlam]==55,"a later build's extra depths are skipped");}
  puts("shuffle tests passed");
}
