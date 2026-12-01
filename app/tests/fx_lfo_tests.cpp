// FX LFO: the step editor's LFO tab, which parameters it may move (never pitch), and what it does.
#include "audio.hpp"
#include "core.hpp"
#include "ui.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <string>
#include <vector>
using namespace amalthea;
static void check(bool b,const char*m){if(!b){fprintf(stderr,"FAIL: %s\n",m);exit(1);}}
int main(int argc,char**argv){
  // Every effect: nothing that shifts or glides pitch, no level, feedback or switch, ever.
  {const char *forbidden[]={"PITCH","SHIFT","TRANSPOSE","TUN","DETUNE","FINE","NOTE","SPEED","BEND","GLIDE","SLEW","WOW","FLUTTER",
     "VIB","DELAY","TIME","BUFFER","DISTANCE","SIZE","LEVEL","FEEDBACK","MIX","OUTPUT","VOLUME","FREEZE"};
   int effects=0,withLfo=0;
   for(auto t:selectableEffects()){if(t==FxType::None||t==FxType::Random)continue;effects++;
     InsertSettings s{};std::array<FxLfoTarget,MaxLfoTargets> all{};const int n=fxLfoEligible(t,s,&all);
     if(t==FxType::Stutter){check(n==0,"STUTTER: no LFO (it restarts when touched)");continue;}
     check(n>=1,"every other effect has something to move");withLfo++;
     for(int k=0;k<n;k++){
       const auto &g=all[size_t(k)];if(g.module<0){check(k==n-1&&n<=3,"DRY/WET only fills in, last");continue;}
       check(!steppedInsertParameter(t,g.field,g.module,s),"never a switch");
       const std::string name=insertParameterName(t,g.field,g.module,s);
       for(const char *w:forbidden)if(name.find(w)!=std::string::npos){fprintf(stderr,"%s: %s\n",fxName(t),name.c_str());check(false,"never pitch, time, level or feedback");}
       if(t==FxType::RingMod||t==FxType::Resonator||t==FxType::Warps||t==FxType::Amalgam)check(name.find("FREQ")==std::string::npos,"never a tuned frequency");
       if(t==FxType::Combulator)check(name.find("CENTER")==std::string::npos&&name.find("COMB")==std::string::npos,"never a comb's tuning");
       if(t==FxType::QDelay){bool safe=false;for(const char *q:{"PIPO WIDTH","HAAS WIDTH","STEREO","SWING","FEEL","TAPE AMT"})safe|=name==q;check(safe,"QDELAY: only what keeps it within the Brick's budget");}
     }}
   fprintf(stderr,"%d of %d effects take an LFO\n",withLfo,effects);}
  // Targets: at least three (or all there are), the seed's order, more keeping the ones already moving.
  {InsertSettings s{};FxLfo l;l.shape=LfoSine;l.seed=77;std::array<FxLfoTarget,MaxLfoTargets> a{},b{};
   const int n=fxLfoEligible(FxType::Frequalizer,s);check(n>6,"FREQUALIZER: many bands to move");
   l.targets=1;check(fxLfoTargets(FxType::Frequalizer,s,l,a)==1,"by hand: down to one");
   l.targets=5;const int five=fxLfoTargets(FxType::Frequalizer,s,l,a);l.targets=7;fxLfoTargets(FxType::Frequalizer,s,l,b);
   check(five==5&&!std::memcmp(a.data(),b.data(),5*sizeof a[0]),"more targets keep the first ones");
   l.targets=LfoAllTargets;check(fxLfoTargets(FxType::Frequalizer,s,l,a)==n,"ALL: every one");
   l.seed=78;l.targets=5;fxLfoTargets(FxType::Frequalizer,s,l,b);check(std::memcmp(a.data(),b.data(),5*sizeof a[0])!=0,"another seed, others");
   check(fxLfoTargets(FxType::Wavefold,s,l,a)==1&&a[0].module<0,"WAVEFOLD: its DRY/WET");}
  // The die: never OFF, every shape, targets within range.
  {uint32_t seed=5;std::set<int> shapes;FxLfo l;
   for(int k=0;k<200;k++){drawFxLfo(l,seed,12);shapes.insert(l.shape);check(l.shape!=LfoOff&&l.rate<=100&&l.depth<=100,"the die draws an LFO, never OFF");
     check(l.targets==LfoAllTargets||(l.targets>=3&&l.targets<12),"3 .. ALL targets");}
   check(shapes.size()==3,"SINE, TRIANGLE and RANDOM all come up");
   check(std::fabs(fxLfoHz(0)-.05f)<.001f&&std::fabs(fxLfoHz(100)-12)<.1f,"0.05 .. 12 Hz");
   check(fxLfoValue(LfoTriangle,.25f,0)==1&&fxLfoValue(LfoTriangle,.75f,0)==-1&&fxLfoValue(LfoRandom,.3f,.4f)==.4f,"shapes");}
  // The step editor: an LFO tab (and its CONDITION), OFF by default; SHAPE, RATE, DEPTH, TARGETS, the die.
  {Editor e;e.project=blankProject();e.track=0;e.column=2;e.row=0;
   e.project.tracks[0].steps[0].fx[0]={FxType::Frequalizer,60};
   e.action(Action::Enter);check(e.eventTabCount()==8,"EFFECT, LENGTH, RANDOM, LFO, each with its CONDITION");
   e.eventTab=6;e.eventField=0;check(e.lfoTab()&&e.fieldCount()==5,"the LFO tab: five fields");
   check(e.pending.fx[0].lfo.shape==LfoOff,"OFF by default");
   e.action(Action::Up);check(e.pending.fx[0].lfo.shape==LfoSine,"UP: SINE");e.action(Action::Up);e.action(Action::Up);check(e.pending.fx[0].lfo.shape==LfoRandom,"then TRIANGLE, RANDOM");
   e.action(Action::Up);check(e.pending.fx[0].lfo.shape==LfoOff,"then OFF");e.action(Action::Down);
   e.eventField=1;auto rate=e.pending.fx[0].lfo.rate;e.action(Action::Up);check(e.pending.fx[0].lfo.rate>rate,"RATE");
   e.eventField=2;auto depth=e.pending.fx[0].lfo.depth;e.action(Action::Down);check(e.pending.fx[0].lfo.depth<depth,"DEPTH");
   e.eventField=3;e.action(Action::Down);e.action(Action::Down);check(e.pending.fx[0].lfo.targets==1,"TARGETS: any number, down to one");
   e.action(Action::Down);check(e.pending.fx[0].lfo.targets==1,"not below one");
   for(int k=0;k<40;k++)e.action(Action::Up);check(e.pending.fx[0].lfo.targets==LfoAllTargets,"up to ALL");
   e.eventField=4;auto before=e.pending.fx[0].lfo;auto rolls=e.lfoRolls;e.action(Action::Down);
   check(e.lfoRolls==rolls+1&&e.pending.fx[0].lfo!=before&&e.pending.fx[0].lfo.shape!=LfoOff,"the die (DOWN too): a new LFO");
   before=e.pending.fx[0].lfo;e.action(Action::Up);check(e.pending.fx[0].lfo!=before,"UP rolls it again");
   if(argc>1){e.notice.clear();Canvas c(1024,768);AudioStats st;drawUI(c,e,st);writePPM(c,std::string(argv[1])+"/fx-lfo.ppm");}
   auto lfo=e.pending.fx[0].lfo;e.action(Action::Enter);check(e.project.tracks[0].steps[0].fx[0].lfo==lfo,"committed with the step");
   Project q;std::string err;check(decodeProject(q,encodeProject(e.project),err)&&q.tracks[0].steps[0].fx[0].lfo==lfo,"saved (AMAL34)");
   e.project.tracks[0].steps[0].fx[0].lfoCondition={1,2};
   check(playedEffect(e.project.tracks[0].steps[0],0,0).lfo.shape!=LfoOff&&playedEffect(e.project.tracks[0].steps[0],0,1).lfo.shape==LfoOff,"its CONDITION: not met, no LFO");
   Editor none;none.project=blankProject();none.column=2;none.action(Action::Enter);none.eventTab=6;none.eventField=0;none.action(Action::Up);
   check(none.pending.fx[0].lfo.shape==LfoOff&&none.notice.find("EFFECT")!=std::string::npos,"no effect yet: nothing to set");}
  // In playback: under the LFO the filtered tone moves; without it, it holds still. The LFO runs for
  // the effect's whole LENGTH, from the step that starts it, across empty FX rows.
  {auto render=[&](bool lfo){
     Project p=blankProject();p.bpm=120;auto &t=p.tracks[0];t.length=16;t.steps[0].note=48;t.steps[0].length=16;
     auto &f=t.steps[0].fx[0];f={FxType::Filter,100};f.length=16;
     if(lfo){f.lfo.shape=LfoSine;f.lfo.rate=60;f.lfo.depth=100;f.lfo.targets=LfoAllTargets;}
     Audio a;a.submit(p,true);std::vector<float> x(44100*2*2);
     for(size_t at=0;at<x.size()/2;at+=256)a.render(x.data()+at*2,int(std::min<size_t>(256,x.size()/2-at)));
     std::vector<double> rms;for(size_t w=22050;w+2205<=x.size()/2;w+=2205){double e=0;for(size_t i=w;i<w+2205;i++)e+=x[2*i]*x[2*i];rms.push_back(std::sqrt(e/2205));}
     double lo=1e9,hi=0;for(double r:rms){check(std::isfinite(r),"finite");lo=std::min(lo,r);hi=std::max(hi,r);}
     return hi/std::max(lo,1e-9);};
   const double still=render(false),moving=render(true);
   fprintf(stderr,"loudness swing over 50 ms windows: without LFO %.2f, with %.2f\n",still,moving);
   check(moving>still*1.5,"the LFO moves the effect over its LENGTH");}
  // A one-step effect, loaded on every step: the free-running LFO is heard across them (it used to restart
  // at zero each time and barely move).
  {auto swing=[&](bool lfo){
     Project p=blankProject();p.bpm=120;auto &t=p.tracks[0];t.length=16;t.steps[0].note=48;t.steps[0].length=16;
     for(int r=0;r<16;r++){auto &f=t.steps[r].fx[0];f={FxType::Filter,100};f.length=1;if(lfo){f.lfo.shape=LfoRandom;f.lfo.rate=90;f.lfo.depth=60;f.lfo.targets=LfoAllTargets;}}
     Audio a;a.submit(p,true);std::vector<float> x(44100*2*2);
     for(size_t at=0;at<x.size()/2;at+=256)a.render(x.data()+at*2,int(std::min<size_t>(256,x.size()/2-at)));
     std::vector<double> rms;for(size_t w=22050;w+2205<=x.size()/2;w+=2205){double e=0;for(size_t i=w;i<w+2205;i++)e+=x[2*i]*x[2*i];rms.push_back(std::sqrt(e/2205));}
     double lo=1e9,hi=0;for(double r:rms){lo=std::min(lo,r);hi=std::max(hi,r);}return hi/std::max(lo,1e-9);};
   const double still=swing(false),moving=swing(true);
   fprintf(stderr,"one-step effects: without LFO %.2f, with a RANDOM LFO %.2f\n",still,moving);
   check(moving>still*1.5,"a short effect step hears the LFO");}
  // RANDOM, EVERY: CYCLE draws when the step loads; STEP on every step of its LENGTH.
  {Editor e;e.project=blankProject();e.column=2;e.row=0;e.project.tracks[0].steps[0].fx[0]={FxType::Filter,60,8};
   e.action(Action::Enter);e.eventTab=4;e.eventField=0;check(e.randomTab()&&e.fieldCount()==2,"RANDOM: YES / NO, then EVERY");
   e.action(Action::Up);check(e.pending.fx[0].random&&!e.pending.fx[0].randomEveryStep,"YES, every CYCLE by default");
   e.eventField=1;e.action(Action::Up);check(e.pending.fx[0].randomEveryStep,"EVERY: STEP");
   if(argc>1){e.notice.clear();Canvas c(1024,768);AudioStats st;drawUI(c,e,st);writePPM(c,std::string(argv[1])+"/fx-random.ppm");}
   e.action(Action::Enter);Project q;std::string err;check(decodeProject(q,encodeProject(e.project),err)&&q.tracks[0].steps[0].fx[0].randomEveryStep,"saved (AMAL35)");
   auto steps=[&](bool every){
     Project p=blankProject();p.bpm=120;auto &t=p.tracks[0];t.length=16;t.steps[0].note=48;t.steps[0].length=16;
     auto &f=t.steps[0].fx[0];f={FxType::Filter,100,8};f.random=true;f.randomEveryStep=every;
     Audio a;a.submit(p,true);std::vector<float> x(size_t(44100*2)*2);
     for(size_t at=0;at<x.size()/2;at+=256)a.render(x.data()+at*2,int(std::min<size_t>(256,x.size()/2-at)));
     // Steps 1 .. 7 of the effect (5512 frames each at 120 BPM): how much the level jumps from step to step.
     std::vector<double> r;for(int k=1;k<8;k++){double e=0;size_t w=size_t(k)*5512+1500;for(size_t i=w;i<w+3000;i++)e+=x[2*i]*x[2*i];r.push_back(std::sqrt(e/3000));}
     double jumps=0;for(size_t k=1;k<r.size();k++)jumps+=std::fabs(r[k]-r[k-1])/std::max(1e-9,(r[k]+r[k-1])/2);return jumps;};
   const double cycle=steps(false),every=steps(true);
   fprintf(stderr,"step-to-step change within the LENGTH: CYCLE %.3f, STEP %.3f\n",cycle,every);
   check(every>cycle*2&&every>.05,"EVERY STEP: a new draw on each step");}
  // EVERY is relative to RANDOM's own CONDITION: it draws only on the cycles where that condition is met
  // (CYCLE: once on each of those; STEP: on each step of those cycles). On the others the step plays as
  // RANDOM NO; and when the cell's own condition fails, nothing plays.
  {Step s;s.fx[0]={FxType::Filter,60,8};s.fx[0].random=true;s.fx[0].randomCondition={2,2};
   for(bool every:{false,true}){s.fx[0].randomEveryStep=every;
     for(uint64_t c=0;c<6;c++){auto f=playedEffect(s,0,c);check(f.random==(c%2==1),"RANDOM draws only on the cycles its condition allows");
       check(f.randomEveryStep==every,"EVERY goes with it");}}
   eventCondition(s,2)={1,3};check(playedEffect(s,0,1).type==FxType::None,"the cell's own condition first: not met, nothing plays");}
  puts("PASS: FX LFO");
}
