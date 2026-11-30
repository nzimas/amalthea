// RECIPE: Shift + Right on the INST column lists the instrument's families; Enter picks the one
// hold X draws from (ANY: every family, as before).
#include "core.hpp"
#include "ui.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <set>
using namespace amalthea;
static void check(bool b,const char *m){if(!b){fprintf(stderr,"FAIL: %s\n",m);exit(1);}}
int main(){
  auto t0=std::chrono::steady_clock::now();
  for(int engine=0;engine<SynthEngines;engine++){
    const auto &f=engineFamilies(engine);check(!f.empty(),"every engine has families");
    std::set<std::string> u(f.begin(),f.end());check(u.size()==f.size(),"each family listed once");
    printf("%-10s %2zu families\n",instrumentName(engine),f.size());if(getenv("RECIPE_LIST")){for(auto &n:f)printf("%s | ",n.c_str());printf("\n");}
  }
  printf("listing every engine's families: %.0f ms\n",std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t0).count());
  Editor e;e.project=blankProject();e.page=Page::Pattern;e.column=1;e.splash=false;
  const int slot=e.project.tracks[0].instrument;const int engine=trackPatch(e.project,0,slot).engine;
  const auto &families=engineFamilies(engine);check(families.size()>=2,"a choice to make");
  e.action(Action::ShiftDown);e.action(Action::Right);
  check(e.recipeMenu&&e.recipeItem==0&&e.column==1,"Shift + Right on INST opens RECIPE on ANY");
  e.action(Action::ShiftUp);check(e.recipeMenu&&!e.shift,"letting Shift go keeps it open");
  e.action(Action::Up);check(e.recipeItem==int(families.size()),"the list wraps");
  e.action(Action::Down);e.action(Action::Down);check(e.recipeItem==1,"down to the first family");
  e.action(Action::Right);check(e.recipeItem==std::min<int>(8,int(families.size())),"Right jumps a page");e.action(Action::Left);check(e.recipeItem==1,"Left jumps back");
  e.action(Action::Enter);check(!e.recipeMenu&&e.recipeFamily(0,slot)==families[0]&&e.noticeDetail==families[0],"Enter picks it");
  std::set<uint32_t> seeds;
  for(int k=0;k<12;k++){e.action(Action::RandomizeColumn);const auto &p=trackPatch(e.project,0,slot);check(families[0]==patchFamily(p),"hold X draws from the chosen family");seeds.insert(p.seed);}
  check(seeds.size()>=10,"new sounds every time");
  e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);
  check(e.recipeMenu&&e.recipeItem==1,"reopened on the family in use");
  e.action(Action::Up);e.action(Action::Enter);check(e.recipeFamily(0,slot).empty(),"ANY again");
  std::set<std::string> seen;for(int k=0;k<60;k++){e.action(Action::RandomizeColumn);seen.insert(patchFamily(trackPatch(e.project,0,slot)));}
  check(seen.size()>1,"ANY draws from every family");
  e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);e.action(Action::Down);e.action(Action::Back);
  check(!e.recipeMenu&&e.recipeFamily(0,slot).empty()&&e.page==Page::Pattern,"Back closes without choosing");
  e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);e.action(Action::Cancel);check(!e.recipeMenu,"Cancel closes");
  e.column=0;e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);
  check(!e.recipeMenu&&e.column!=0,"on other columns Shift + Right moves as before");
  e.column=1;e.recipeChoice[0][size_t(slot)]={engine==0?1:0,"SOMETHING"};check(e.recipeFamily(0,slot).empty(),"a choice made on another engine means ANY");
  // The overlay, opaque at both sizes; a PPM when asked.
  e.recipeChoice[0][size_t(slot)]={engine,families[std::min<size_t>(2,families.size()-1)]};
  e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);e.action(Action::Down);e.notice.clear();
  AudioStats stats;
  for(int width:{640,1024}){Canvas c(width,width*3/4);drawUI(c,e,stats);for(auto p:c.pixels)check((p>>24)==255,"RECIPE renders opaque");
    if(const char *d=getenv("RECIPE_SCREENSHOTS"))if(width==1024)writePPM(c,std::string(d)+"/recipe.ppm");}
  puts("recipe ok");
}
