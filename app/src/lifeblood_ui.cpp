// LIFEBLOOD screens. The field follows Vascular: breathing circular nodes, swaying
// vessels drawn from the source's colour to the target's, and corpuscles that
// travel along each vessel in the direction of flow.
#include "orchestra.hpp"
#include "ui.hpp"
#include "lifeblood.hpp"
#include "fireflies.hpp"
#include "fx_rack.hpp"
#include "vault.hpp"
#include <utility>
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
constexpr uint32_t InColor=0xff7a45,OutColor=0xf1edd4,Key=0xf47b5b,Ink=0x07080b,Dim=0x8d99a8,Ivory=0xf3f1ea,Amber=0xffb35c,Accent=0x3fd9d0;
uint32_t familyColor(FxType t){
 switch(lifebloodFamily(t)){
  case LifebloodFamily::Space:return 0x8fb8ff;case LifebloodFamily::Time:return 0x3fd9d0;case LifebloodFamily::Texture:return 0xc49bff;
  case LifebloodFamily::Color:return 0xffd36c;case LifebloodFamily::Drive:return 0xff6b6b;case LifebloodFamily::Rhythm:return 0xff9de2;default:return 0x7dffa8;
 }
}
uint32_t mixColor(uint32_t a,uint32_t b,float t){
 t=std::clamp(t,0.f,1.f);uint32_t out=0;
 for(int sh=0;sh<24;sh+=8){float x=((a>>sh)&255)*(1-t)+((b>>sh)&255)*t;out|=uint32_t(std::lround(x))<<sh;}return out;
}
void blend(Canvas&c,int x,int y,uint32_t color,float alpha){
 if(x<0||y<0||x>=c.w||y>=c.h||alpha<=0)return;auto&p=c.pixels[y*c.w+x];
 p=0xff000000u|mixColor(p&0xffffff,color,std::min(alpha,1.f));
}
void disc(Canvas&c,float cx,float cy,float r,uint32_t color,float alpha){
 int x0=int(cx-r-1),x1=int(cx+r+1),y0=int(cy-r-1),y1=int(cy+r+1);
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){float d=std::hypot(x+.5f-cx,y+.5f-cy);float k=std::clamp(r+.5f-d,0.f,1.f);if(k>0)blend(c,x,y,color,alpha*k);}
}
// A soft halo: alpha falls off linearly from the centre.
void halo(Canvas&c,float cx,float cy,float r,uint32_t color,float alpha){
 int x0=int(cx-r),x1=int(cx+r),y0=int(cy-r),y1=int(cy+r);
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){float d=std::hypot(x+.5f-cx,y+.5f-cy);if(d<r)blend(c,x,y,color,alpha*(1-d/r));}
}
void ring(Canvas&c,float cx,float cy,float r,float width,uint32_t color,float alpha){
 float o=r+width/2+1;int x0=int(cx-o),x1=int(cx+o),y0=int(cy-o),y1=int(cy+o);
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){float d=std::hypot(x+.5f-cx,y+.5f-cy);float k=std::clamp(width/2+.5f-std::abs(d-r),0.f,1.f);if(k>0)blend(c,x,y,color,alpha*k);}
}
void segment(Canvas&c,float ax,float ay,float bx,float by,float width,uint32_t color,float alpha){
 float h=width/2+1;int x0=int(std::min(ax,bx)-h),x1=int(std::max(ax,bx)+h),y0=int(std::min(ay,by)-h),y1=int(std::max(ay,by)+h);
 float dx=bx-ax,dy=by-ay,len2=std::max(1e-4f,dx*dx+dy*dy);
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){float px=x+.5f-ax,py=y+.5f-ay,t=std::clamp((px*dx+py*dy)/len2,0.f,1.f);
  float d=std::hypot(px-t*dx,py-t*dy),k=std::clamp(width/2+.5f-d,0.f,1.f);if(k>0)blend(c,x,y,color,alpha*k);}
}
// Edge alphas eased toward the network's links, so vessels visibly grow and wither.
struct Shown { std::array<std::array<float,LifebloodVertices>,LifebloodVertices> edge{};float clock=-1;uint32_t generation=0; };
Shown shown;
}
void drawLifebloodMark(Canvas&c,int x,int y,int size,uint32_t accent){
 // Three vessels from a source node through two effect nodes into an outlet.
 float k=size/128.f;auto P=[&](float u,float v){return std::array<float,2>{x+u*k,y+v*k};};
 const std::array<float,2> n[5]={P(16,64),P(58,30),P(62,96),P(98,58),P(116,92)};
 const int e[6][2]={{0,1},{0,2},{1,3},{2,3},{1,2},{3,4}};
 for(auto&l:e)segment(c,n[l[0]][0],n[l[0]][1],n[l[1]][0],n[l[1]][1],5*k,0x55636b,1);
 const uint32_t color[5]={InColor,accent,0x8fb8ff,accent,OutColor};const float radius[5]={13,11,10,12,9};
 for(int i=0;i<5;i++){disc(c,n[i][0],n[i][1],radius[i]*k,color[i],1);disc(c,n[i][0],n[i][1],radius[i]*k*.45f,0x0a0f13,1);}
}
void drawLifebloodUI(Canvas&c,const Editor&e,const AudioStats&audio){
 c.rect(0,0,c.w,c.h,0);float scale=c.w/1024.f;auto X=[&](float v){return int(v*scale);};
 auto box=[&](int x,int y,int w,int h,uint32_t color){c.rect(X(x),X(y),X(w),X(h),color);};
 auto text=[&](int x,int y,int width,const std::string&s,int size,uint32_t color=Ivory){c.textFit(X(x),X(y),X(width),s,X(size),color);};
 auto centred=[&](float cx,int y,const std::string&s,int size,uint32_t color){int w=int(s.size())*X(size)*24/32;c.text(X(cx)-w/2,X(y),s,X(size),color);};
 static const LifebloodSession blank{};const auto&s=e.lifeblood?*e.lifeblood:blank;const auto&n=s.network;
 drawLifebloodMark(c,X(24),X(14),X(76),Accent);text(120,25,600,e.inOrchestra()?"ORCHESTRA / LIFEBLOOD":e.inParliament()?"PARLIAMENT / LIFEBLOOD":e.inVault()?"VAULT / LIFEBLOOD":e.inFireflies()?"FIREFLIES / LIFEBLOOD":e.inSeance()?"SEANCE / LIFEBLOOD":e.inGranola()?"GRANOLA / LIFEBLOOD":e.inDrumatic()?"DRUMATIC / LIFEBLOOD":e.trackerNetwork?"TRACKER / LIFEBLOOD":"AMALTHEA STUDIO / LIFEBLOOD",38);
 drawBattery(c,X(868),X(32),X(24),e.battery,e.charging,Dim);
 int state=audio.usbState.load(),channels=audio.usbChannels.load();
 std::string input=state==0?(!e.device.usbAudio?"USB AUDIO IN IS OFF":audio.usbPort==1?"USB: COMPUTER LINK":audio.usbPort==2?"USB: STARTING HOST":audio.usbPort==3?"USB HOST: WAITING":audio.usbPort==4?"USB: PORT ERROR":"USB: WAITING"):state==1?std::string(fm1Name(audio.usbFirmware))+" / "+std::to_string(channels)+" TRACKS"+(audio.lifebloodMirror?" + FX":""):state==4?std::string(fm1Name(audio.usbFirmware))+" / STEREO":state==2?"USB: FORMAT UNSUPPORTED":state==5?"USB: NO AUDIO INPUT":"USB: OPEN FAILED";
 if(e.inOrchestra())input=std::to_string(e.orchestra?e.orchestra->seats():0)+" SEATS";
 else if(e.inParliament())input="EIGHT SEATS";
 else if(e.inFireflies())input="FIREFLIES";
 else if(e.inSeance())input=n.inputs==2?"SOUNDS AND ONE ENGINE":n.inputs==3?"SOUNDS AND TWO ENGINES":"SOUNDS AND THREE ENGINES";
 else if(e.inVault())input=e.vault&&e.vault->patch.machine>=0?vaultMachineName(e.vault->patch.machine):"VAULT";
 else if(e.inGranola())input="SIX GRANOLA TRACKS";
 else if(e.inDrumatic())input="EIGHT DRUMATIC ROWS";   // a plug-in: no USB at all
 else if(e.trackerNetwork)input="TWELVE TRACKS";
 text(24,114,470,input,30,Dim);
 std::string status;uint32_t statusColor=Dim;
 const float there=audio.lifebloodPresence.load();const bool fading=there>0&&there<1&&(e.lbBypass||n.count()||s.fadeOut);
 if(fading){const int target=e.lbBypass||!n.count()?0:1;status=std::string(target?"FADE IN ":"FADE OUT ")+std::to_string(int(std::lround(100*there)))+"%";statusColor=Amber;}
 else if(e.lbBypass){status="BYPASS";statusColor=Amber;}
 else if(s.angiogenesis.active){status="ANGIOGENESIS";statusColor=Key;}
 else if(n.count()){status=std::string(lifebloodCharacterName(n.character))+" / "+std::to_string(n.count())+" NODES";}
 else status="IN > OUT / DRY";
 if(s.activeSnapshot>=0)status+="  S"+std::to_string(s.activeSnapshot+1);
 text(510,114,490,status,30,statusColor);box(24,169,976,2,0x1f2833);
 if(e.page==Page::LifebloodSnapshots||e.page==Page::LifebloodSessions){
  bool snapshots=e.page==Page::LifebloodSnapshots;int count=snapshots?LifebloodSnapshots:LifebloodSessionSlots;
  text(24,187,976,snapshots?"SNAPSHOTS":"LIFEBLOOD SESSIONS",38,Accent);
  int rowHeight=snapshots?63:58,cell=snapshots?57:49,top=snapshots?246:252;
  for(int i=0;i<count;i++){int x=24+(i%8)*122,y=top+(i/8)*rowHeight;
   bool selected=(snapshots?e.lbSnapshotSlot:e.lbSessionSlot)==i,active=snapshots?s.activeSnapshot==i:e.lbActiveSession==i;
   bool filled=snapshots?bool(s.stored[i]):e.lbSessionState[i]==1,damaged=!snapshots&&e.lbSessionState[i]==2;
   box(x,y,112,cell,active?0x73b5ff:selected?Accent:0x233040);box(x+3,y+3,106,cell-6,selected?0x123634:filled?0x18222e:0x0b1018);
   text(x+12,y+(snapshots?2:7),90,std::to_string(i+1)+(damaged?" !":filled?" +":""),snapshots?26:29,filled?Ivory:Dim);
   if(active)box(x+(snapshots?94:91),y+(snapshots?42:7),snapshots?8:10,snapshots?8:10,0x73b5ff);
   if(snapshots&&filled){const auto&k=std::as_const(s.snapshots)[size_t(i)];text(x+12,y+34,90,lifebloodCharacterName(k.character),16,Dim);}
  }
  if(!snapshots)text(24,722,976,"TAP: LOAD   HOLD: SAVE   ENTER: SETTINGS",24,Dim);
  return;
 }
 if(e.page==Page::LifebloodSettings){
  const auto&m=s.master;const int tab=e.lbSettingsTab;
  text(24,187,640,"SESSION SETTINGS",38,Accent);
  if(tab==1){   // the compressor's gain reduction, live
   float gr=audio.lifebloodReduction.load();char v[24];std::snprintf(v,sizeof v,"GR %.1f DB",gr);
   text(690,193,170,m.compOn?v:"GR --",28,m.compOn&&gr>.05f?Amber:Dim);
   box(870,197,130,22,0x1f2833);if(m.compOn)box(870,197,int(130*std::min(1.f,gr/24)),22,Amber);
  }
  // Tabs (F1 / F2), two at a time, as in the Tracker's step editor.
  static const char*tabs[LifebloodSettingsTabs]={"GENERAL","COMP","EQ"};
  int start=std::max(0,std::min((tab/2)*2,LifebloodSettingsTabs-2));
  for(int i=0;i<2;i++){int t=start+i,x=24+i*492;bool selected=t==tab;box(x,240,484,48,selected?Accent:0x1f2833);
   text(x+18,246,300,tabs[t],30,selected?Ink:Ivory);
   bool on=t==1?m.compOn:t==2?m.eqOn:false;if(t)text(x+380,250,90,on?"ON":"OFF",24,selected?Ink:on?Accent:Dim);}
  auto row=[&](int y,int height,bool selected,const std::string&name,const std::string&value){
   if(selected)box(24,y-6,976,height-8,Accent);text(48,y,400,name,36,selected?Ink:Dim);text(470,y,506,value,36,selected?Ink:Ivory);};
  if(tab==0){
   const char*names[]={"TEMPO","PATH","CHARACTER","NODES","GROWTH","MIX","FADE IN","FADE OUT"};
   int rate=int(std::lround(6+114*s.growth/100.f));
   std::string values[]={(e.inParliament()||e.inVault()||e.inFireflies()?std::string(e.inOrchestra()?"ORCHESTRA ":e.inParliament()?"PARLIAMENT ":e.inFireflies()?"FIREFLIES ":"VAULT ")+std::to_string(e.lbClockBpm>0?e.lbClockBpm:int(s.tempo))+" BPM":e.trackerNetwork?"TRACKER "+std::to_string(e.lbClockBpm>0?e.lbClockBpm:int(s.tempo))+" BPM":!e.inGranola()&&!e.inDrumatic()&&!e.inSeance()&&audio.usbClock&&audio.usbBpm>0?"EXT "+std::to_string(int(audio.usbBpm.load()+.5f))+" BPM":std::to_string(s.tempo)+" BPM"),lifebloodPathName(s.path),lifebloodCharacterName(s.character),"UP TO "+std::to_string(s.maxNodes),
    std::to_string(s.growth)+"% / "+std::to_string(rate)+" PER MIN",std::to_string(s.mix)+"% WET",lifebloodFadeText(s.fadeIn),lifebloodFadeText(s.fadeOut)};
   for(int f=0;f<LifebloodSettingsFields;f++)row(306+f*56,56,e.lbSettingsField==f,names[f],values[f]);
   return;
  }
  if(tab==1){
   // Six rows at a time; the profile's purpose under the list.
   int base=e.lbSettingsField/6*6;
   for(int f=base;f<std::min(base+6,MasterCompFields);f++)row(312+(f-base)*62,62,e.lbSettingsField==f,masterCompFieldName(f),masterCompValue(m,f));
   text(48,690,700,compProfileUse(m.compProfile),24,Dim);text(820,690,180,base?"PAGE 2 / 2":"PAGE 1 / 2",24,Dim);
   return;
  }
  // EQ: the switch and profile, then the ten bands as faders.
  row(312,62,e.lbSettingsField==0,"EQ",m.eqOn?"ON":"OFF");
  row(374,62,e.lbSettingsField==1,"PROFILE",eqProfileName(m.eqProfile));
  text(48,436,952,eqProfileUse(m.eqProfile),22,Dim);
  const int top=500,height=170,mid=top+height/2;
  box(24,mid,976,2,0x1f2833);
  for(int b=0;b<MasterBands;b++){
   int x=30+b*97;bool selected=e.lbSettingsField==2+b;int v=m.band[b];
   if(selected)box(x,top-4,89,height+48,0x123634);
   box(x+40,top,8,height,0x1f2833);
   int h=v*(height/2)/MasterBandRange;uint32_t ink=m.eqOn?(selected?Accent:Ivory):Dim;
   if(h>0)box(x+34,mid-h,20,h,ink);else if(h<0)box(x+34,mid,20,-h,ink);
   box(x+28,mid-h-3,32,6,selected?0xffffff:ink);
   std::string value=(v>0?"+":"")+std::to_string(v);
   centred(x+44,top-28,value,20,selected?Ivory:Dim);
   std::string hz=MasterBandHz[b]>=1000?std::to_string(MasterBandHz[b]/1000)+"K":std::to_string(MasterBandHz[b]);
   centred(x+44,top+height+10,hz,22,selected?Ivory:Dim);
  }
  return;
 }
 if(e.page==Page::LifebloodNode&&lifebloodNodeVertex(e.lbVertex)&&n.live(e.lbVertex)){
  const auto&k=n.node[e.lbVertex-2];
  text(24,187,976,"NODE "+std::to_string(k.rank)+" / "+fxName(k.effect.type),34,familyColor(k.effect.type));
  bool paged=k.effect.type==FxType::ChowMatrix||k.effect.type==FxType::Frequalizer||k.effect.type==FxType::Biztortion;
  text(24,235,976,std::string("PARAMETERS")+(paged?" / PAGE "+std::to_string(e.lbPage+1):"")+"   Y: REDRAW   X: NEW EFFECT",26,Dim);
  int count=1+insertParameterCount(k.effect.type,e.lbPage,k.settings),base=e.lbParameter/6*6;
  for(int f=base;f<std::min(base+6,count);f++){
   int y=295+(f-base)*72;bool selected=f==e.lbParameter;uint32_t color=selected?Ink:Ivory;if(selected)box(24,y-5,976,65,familyColor(k.effect.type));
   std::string name,value;
   if(f==0){name="EFFECT";value=fxName(k.effect.type);}
   else{name=insertParameterName(k.effect.type,f-1,e.lbPage,k.settings);Effect effect=k.effect;auto settings=k.settings;
    value=insertParameterDescription(k.effect.type,f-1,e.lbPage,k.settings,insertParameter(effect,settings,f-1,e.lbPage));}
   text(40,y+6,500,name,40,color);text(560,y+6,420,value,40,color);
  }
  return;
 }
 // The field.
 const float left=24,top=178,width=976,height=520;
 for(int y=0;y<int(height);y+=4)box(int(left),int(top)+y,int(width),4,mixColor(0x07080b,0x10131a,y/height));
 auto px=[&](int v){return left+n.x(v)*width;};auto py=[&](int v){return top+n.y(v)*height;};
 float t=e.lbClock,dt=shown.clock<0?1.f:std::clamp(t-shown.clock,0.f,.5f);shown.clock=t;
 if(shown.generation!=n.generation){shown.generation=n.generation;for(int a=0;a<LifebloodVertices;a++)for(int b=0;b<LifebloodVertices;b++)shown.edge[a][b]=n.link[a][b]*.01f;}
 const bool pulses=e.lbPulses();const bool tracks=e.lbTrackLanes(),lanes=(tracks||e.granolaMode)&&e.lbLanes;   // (FIREFLIES: an input a pulse, in its colour)
 // SPEAKERS: OUT is ports down the right edge. GRANOLA: six, one a lane; elsewhere one for each OUT the inputs play on.
 std::vector<std::string> ports;int portOf[LifebloodLanes]{};
 if(lanes){
  const int count=tracks?std::clamp(int(n.inputs),1,LifebloodLanes):LifebloodGranolaLanes;
  for(int k=0;k<count;k++){const auto&name=e.lbLaneNames[size_t(k)];auto at=tracks?std::find(ports.begin(),ports.end(),name):ports.end();portOf[k]=int(at-ports.begin());if(at==ports.end())ports.push_back(name);}
 }
 const int laneMany=std::max(1,int(ports.size()));const float portR=std::min(24.f,.36f*520/laneMany);
 auto colorOf=[&](int v){return pulses&&v>=LifebloodTrackBase?firefliesLight(v-LifebloodTrackBase):lifebloodInput(v)?InColor:v==LifebloodOut?OutColor:familyColor(n.node[v-2].effect.type);};
 // Twelve inputs (the TRACKER) are smaller, so they fit down the left edge.
 auto radiusOf=[&](int v){return float(X(v>=LifebloodTrackBase?(n.inputs>LifebloodGranolaLanes?15:24):v<2?36:28));};
 auto laneY=[&](int k){return top+(.1f+.8f*(k+.5f)/laneMany)*height;};
 // Vessels.
 for(int a=0;a<LifebloodVertices;a++)for(int b=0;b<LifebloodVertices;b++){
  float target=n.live(a)&&n.live(b)?n.link[a][b]*.01f:0.f,&g=shown.edge[a][b];
  g+=(target-g)*std::min(1.f,dt*5);if(g<.01f&&target<=0){g=0;continue;}
  float ax=X(px(a)),ay=X(py(a)),bx=X(px(b)),by=X(lanes&&b==LifebloodOut?laneY(portOf[n.laneOf(a)]):py(b)),dx=bx-ax,dy=by-ay,len=std::hypot(dx,dy);if(len<1)continue;
  float phase=(a*7+b*13)*.37f,sway=std::sin(.55f*t+phase)*(len*.035f+4*scale);
  float cx=(ax+bx)/2-dy/len*sway,cy=(ay+by)/2+dx/len*sway;
  int pieces=std::clamp(int(len/(11*scale)),6,40);float lx=ax,ly=ay;
  uint32_t ca=colorOf(a),cb=colorOf(b);
  for(int i=1;i<=pieces;i++){float u=float(i)/pieces,x=(1-u)*(1-u)*ax+2*(1-u)*u*cx+u*u*bx,y=(1-u)*(1-u)*ay+2*(1-u)*u*cy+u*u*by;
   uint32_t col=mixColor(ca,cb,u);segment(c,lx,ly,x,y,7*scale,col,.16f*g);segment(c,lx,ly,x,y,(1.5f+2.5f*g)*scale,col,.92f*g);lx=x;ly=y;}
  // Corpuscles carry the flow from a to b.
  for(int i=0;i<3;i++){float u=std::fmod(t*.32f+i/3.f+phase*.1f,1.f),x=(1-u)*(1-u)*ax+2*(1-u)*u*cx+u*u*bx,y=(1-u)*(1-u)*ay+2*(1-u)*u*cy+u*u*by;
   disc(c,x,y,3.2f*scale,Ivory,.85f*g*std::sin(3.14159265f*u));}
 }
 // Nodes, then labels on top.
 for(int v=0;v<LifebloodVertices;v++){
  if(!n.live(v))continue;
  if(lanes&&v==LifebloodOut){
   float level=std::min(1.f,audio.lifebloodLevels[v].load()*1.6f);
   for(int k=0;k<laneMany;k++){bool used=false;for(int u=0;u<LifebloodVertices;u++)used|=n.link[u][LifebloodOut]&&portOf[n.laneOf(u)]==k;
    bool off=ports[size_t(k)]=="OFF";float x=X(px(v)),y=X(laneY(k)),r=float(X(portR)),alpha=off?.3f:used?1.f:.5f;
    halo(c,x,y,r*2,OutColor,(.1f+(used?.3f*level:0))*alpha);disc(c,x,y,r,mixColor(0x0b0e14,OutColor,.2f),alpha);ring(c,x,y,r,3*scale,OutColor,alpha);
    if(v==e.lbVertex)ring(c,x,y,r+9*scale,3*scale,0xffffff,1);}
   continue;
  }
  bool linked=v<2||v>=LifebloodTrackBase;for(int u=0;u<LifebloodVertices;u++)linked|=n.link[u][v]||n.link[v][u];
  float level=std::min(1.f,audio.lifebloodLevels[v].load()*1.6f),breath=1+.06f*std::sin(1.35f*t+v*1.7f);
  float r=radiusOf(v)*breath,x=X(px(v)),y=X(py(v));uint32_t col=colorOf(v);float alpha=linked?1:.35f;
  if(v>=LifebloodTrackBase&&!(n.heard>>(v-LifebloodTrackBase)&1))alpha=.35f;   // a silent track, dimmed
  halo(c,x,y,r*2.2f,col,(.12f+.3f*level)*alpha);
  disc(c,x,y,r,mixColor(0x0b0e14,col,.18f+.25f*level),alpha);
  ring(c,x,y,r,3*scale,col,alpha);
  if(v==LifebloodOut)ring(c,x,y,r+7*scale,2*scale,col,.35f);
  if(v==e.lbVertex)ring(c,x,y,r+12*scale,3*scale,0xffffff,1);
 }
 for(int v=0;v<LifebloodVertices;v++){
  if(!n.live(v))continue;bool selected=v==e.lbVertex;
  if(lanes&&v==LifebloodOut){for(int k=0;k<laneMany;k++){const auto&name=ports[size_t(k)];int size=name.size()>2?18:24;
    centred(px(v),int(laneY(k))-size*44/64,name,size,name=="OFF"?Dim:OutColor);}continue;}
  std::string label=v>=LifebloodTrackBase?std::to_string(v-LifebloodTrackBase+1):v==LifebloodIn?"IN":v==LifebloodOut?"OUT":lifebloodLabel(n.node[v-2].effect.type);
  float r=radiusOf(v)/scale;int size=v>=LifebloodTrackBase&&n.inputs>LifebloodGranolaLanes?(selected?24:18):selected?30:22;
  if(!lifebloodNodeVertex(v))centred(px(v),int(py(v))-size*44/64,label,size,colorOf(v));
  else centred(px(v),int(py(v)+r+12),label,size,selected?0xffffff:Dim);
 }
 // The selected vertex, in full.
 std::string name,detail;
 if(e.lbVertex==LifebloodIn){name="IN";detail=e.lbBypass?"BYPASS: PASSING DRY":e.inVault()?"STEREO":"FM1 STEREO";}
 else if(e.lbVertex>=LifebloodTrackBase){int t=e.lbVertex-LifebloodTrackBase;name=e.lbParts()?e.seanceInputName(t):(pulses?"PULSE ":"TRACK ")+std::to_string(t+1);detail=e.lbBypass?"BYPASS: PASSING DRY":(n.heard>>t&1)?"HEARD":"SILENT";}
 else if(e.lbVertex==LifebloodOut){name=lanes?tracks?"OUT: SPEAKERS":"OUT: OUTBOX 8":"OUT";detail=std::to_string(s.mix)+"% WET";}
 else if(n.live(e.lbVertex)){const auto&k=n.node[e.lbVertex-2];name=fxName(k.effect.type);detail="MIX "+std::to_string(k.effect.value)+"%";}
 text(24,712,560,name,34,lifebloodNodeVertex(e.lbVertex)&&n.live(e.lbVertex)?colorOf(e.lbVertex):Ivory);text(600,716,400,detail,28,Dim);
}
}
