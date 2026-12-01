// CHIP: the 1980s home-computer recipe book (build 79) and its SUPER SAW model. Every family sounds,
// stays finite and under the ceiling; SUPER SAW is a saw (strong even harmonics, where a square has none).
// With a folder argument it writes chip-demo.wav: a short riff for each family, in the book's order.
#include "audio.hpp"
#include "core.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <set>
#include <string>
#include <vector>
using namespace amalthea;
extern "C" void amalthea_patch(int, uint32_t, int32_t *);
static void check(bool b,const char*m){if(!b){fprintf(stderr,"FAIL: %s\n",m);exit(1);}}
constexpr int Chip=2;
static const char *Families[]={"SID LEAD","PWM LEAD","UNISON SAW","UNISON SQUARE","CHORD ARP","SID BASS","OCTAVE BASS",
  "TRIANGLE BASS","PLUCK","SID PAD","KICK","SNARE","HATS"};
static uint32_t seedOf(const char *family){
  for(uint32_t s=1;s<200000;s++)if(std::string(patchFamily({uint8_t(Chip),s}))==family)return s;
  return 0;
}
// A riff on track 0: the family's register, eight notes over 16 steps, 2 s at 120 BPM.
static std::vector<float> riff(uint32_t seed,bool bass,bool drum){
  Project p=blankProject();p.bpm=120;auto &t=p.tracks[0];t.length=16;t.instrument=0;
  p.patches[0]={uint8_t(Chip),seed};
  static const int lead[16]={72,-1,75,77,79,-1,77,75,72,-1,70,72,67,-1,70,-1};
  static const int low[16]={36,-1,36,48,36,-1,43,-1,34,-1,34,46,34,-1,41,-1};
  static const int hit[16]={60,-1,-1,-1,60,-1,-1,-1,60,-1,-1,-1,60,-1,60,-1};
  for(int r=0;r<16;r++){t.steps[r].note=int16_t((drum?hit:bass?low:lead)[r]);t.steps[r].length=uint8_t(drum?1:2);}
  Audio a;a.submit(p,true);std::vector<float> out(size_t(44100*2*2));
  for(size_t at=0;at<out.size()/2;at+=256)a.render(out.data()+at*2,int(std::min<size_t>(256,out.size()/2-at)));
  return out;
}
// The magnitude of harmonic k of a steady tone at f Hz (a single-bin DFT over whole cycles).
static double harmonic(const std::vector<float> &x,double f,int k){
  const int n=int(44100/f)*20;double re=0,im=0;
  for(int i=0;i<n;i++){double ph=2*M_PI*f*k*i/44100;re+=x[size_t(i)]*std::cos(ph);im+=x[size_t(i)]*std::sin(ph);}
  return std::sqrt(re*re+im*im)/n;
}
int main(int argc,char**argv){
  std::vector<float> demo;std::set<uint32_t> seeds;
  for(const char *f:Families){
    uint32_t seed=seedOf(f);
    if(!seed){fprintf(stderr,"no seed draws %s\n",f);check(false,"every family can be drawn");}
    seeds.insert(seed);
    const std::string n=f;const bool bass=n.find("BASS")!=std::string::npos,drum=n=="KICK"||n=="SNARE"||n=="HATS";
    auto x=riff(seed,bass,drum);float peak=0;double energy=0;
    for(float v:x){check(std::isfinite(v),"finite");peak=std::max(peak,std::fabs(v));energy+=double(v)*v;}
    fprintf(stderr,"%-14s seed %6u  peak %.2f\n",f,seed,peak);
    check(energy>1&&peak>.02f,"every family sounds");
    check(peak<.98f,"and stays under the ceiling");
    demo.insert(demo.end(),x.begin(),x.end());demo.insert(demo.end(),size_t(44100/4*2),0.f);
  }
  check(seeds.size()==sizeof Families/sizeof Families[0],"one family each");
  // SUPER SAW: drive the voice directly, filter open, no envelope movement, and look at its harmonics.
  {Project p=blankProject();auto &t=p.tracks[0];t.length=1;t.steps[0].note=57;t.steps[0].length=64;   // A3, 220 Hz
   uint32_t saw=0,square=0;
   for(uint32_t s=1;s<200000&&(!saw||!square);s++){int32_t v[96];amalthea_patch(Chip,s,v);
     const int model=(v[0]+32768)>>16;if(!saw&&model==8)saw=s;if(!square&&model==4)square=s;}
   check(saw&&square,"both unison models are drawn");
   auto tone=[&](uint32_t seed){p.patches[0]={uint8_t(Chip),seed};Audio a;a.submit(p,true);std::vector<float> st(44100*2),m(44100);
     a.render(st.data(),44100);for(int i=0;i<44100;i++)m[size_t(i)]=st[size_t(2*i)]+st[size_t(2*i+1)];
     return std::vector<float>(m.begin()+22050,m.end());};
   auto a=tone(saw),b=tone(square);
   const double sawEven=harmonic(a,220,2)/harmonic(a,220,1),squareEven=harmonic(b,220,2)/harmonic(b,220,1);
   fprintf(stderr,"2nd / 1st harmonic: super saw %.2f, super square %.2f\n",sawEven,squareEven);
   check(sawEven>.25,"SUPER SAW: a saw's second harmonic (about half the first)");}
  if(argc>1){writeWav(std::string(argv[1])+"/chip-demo.wav",demo.data(),demo.size()/2);fprintf(stderr,"wrote %s/chip-demo.wav\n",argv[1]);}
  puts("PASS: CHIP recipes and SUPER SAW");
}
