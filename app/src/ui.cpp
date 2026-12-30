#include "ui.hpp"
#include "plexus.hpp"
#include "universe.hpp"
#include "vault.hpp"
#include "fireflies.hpp"
#include "seance.hpp"
#include "studio.hpp"
#include "orchestra.hpp"
#include "parliament.hpp"
#include "param_units.hpp"
#include "walk.h"
#include "font.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
namespace amalthea {
static constexpr uint32_t BG = 0x000000, FG = 0xeaf1ed, MINT = 0x82e6af,
                          DIM = 0x9aafa6, LINE = 0x294038, SELECT = 0x385b4b,
                          EDIT = 0xf3c873;
void Canvas::blit(const Canvas &source,int x,int y) {
  int left=std::max(0,-x),right=std::min(source.w,w-x);
  if(right<=left)return;
  for(int row=std::max(0,-y);row<std::min(source.h,h-y);row++)
    std::copy(source.pixels.begin()+row*source.w+left,
              source.pixels.begin()+row*source.w+right,
              pixels.begin()+(y+row)*w+x+left);
}
void Canvas::text(int x, int y, const std::string &s, int size,
                  uint32_t color) {
  int gw = size * 24 / 32, gh = size * 44 / 32;
  for (unsigned char c : s) {
    if (c < 32 || c > 127)
      c = '?';
    int k = c - 32;
    for (int j = 0; j < gh; j++) {
      int yy = y + j;
      if (yy < 0 || yy >= h)
        continue;
      for (int i = 0; i < gw; i++) {
        int xx = x + i;
        if (xx < 0 || xx >= w)
          continue;
        unsigned a = fontMask[((k / 16) * 44 + j * 44 / gh) * 384 +
                              (k % 16) * 24 + i * 24 / gw];
        if (!a)
          continue;
        auto old = pixels[yy * w + xx];
        uint32_t out = 0xff000000u;
        for (int sh = 0; sh < 24; sh += 8)
          out |=
              ((((color >> sh) & 255) * a + ((old >> sh) & 255) * (255 - a)) /
               255)
              << sh;
        pixels[yy * w + xx] = out;
      }
    }
    x += gw;
  }
}
void Canvas::textFit(int x,int y,int width,const std::string &text,int size,uint32_t color) {
  if(width<=0 || text.empty())return;
  while(size>2 && int(text.size())*(size*24/32)>width)--size;
  int glyph=size*24/32;
  if(glyph<1)return;
  this->text(x,y,text.substr(0,width/glyph),size,color);
}
uint32_t trackColor(int t) {
  static const uint32_t colors[12] = {0x40e0ff, 0xff9c38, 0xff65df, 0x8cff55,
                                      0x789dff, 0xff6969, 0x4bffc2, 0xd6a2ff,
                                      0xffd36c, 0xf3a0b5, 0xa7d9ff, 0xd4ff91};
  return colors[(t % 12 + 12) % 12];
}
static void drawScreen(Canvas &c, const Editor &e, const AudioStats &audio, bool help);
// BLUETOOTH on the DEVICE SETTINGS page: off, starting, failed, on, or how many devices are linked.
static std::string bluetoothSummary(const Editor &e){
  const auto &v=e.bluetoothView;
  if(!e.bluetooth.enabled)return "OFF";
  if(v.power==BluetoothView::Failed)return "FAILED";
  if(v.power!=BluetoothView::On)return "...";
  int linked=0;for(auto &d:v.devices)linked+=d.connected||d.host;
  return linked?std::to_string(linked)+" LINKED":"ON";
}
static std::string wifiSummary(const Editor &e){
  const auto &v=e.wifiView;
  if(!e.wifi.enabled)return "OFF";
  if(v.power==WifiView::Failed)return "FAILED";
  if(v.power!=WifiView::On)return "...";
  if(v.link==WifiView::Connected)return e.wifi.ssid;
  return e.wifi.ssid.empty()?"ON":"...";
}
// Printable, for the screen: a network name may hold any bytes.
static std::string wifiName(const std::string &s){std::string o;for(unsigned char c:s)o+=c>=32&&c<127?char(c):'?';return o;}
void drawUI(Canvas &c, const Editor &e, const AudioStats &audio, bool help) {
  drawScreen(c,e,audio,help);
  if(!e.splash&&e.page!=Page::Appliances&&e.exitStage==Editor::ExitStage::None&&!e.powerPrompt&&!e.poweringOff){if(e.inOrchestra()&&!e.orchestraOwnPage()&&!e.inLifeblood()&&!e.volumeBanner)drawOrchestraRecorder(c,e);drawRecordBadge(c,e);}
}
std::string amaltheaBuildText();
// UPDATE: a dialog over the home screen. The installed build and the new one, big; YES / NO.
static void drawUpdate(Canvas &c,const Editor &e){
  const auto &u=e.update;float k=c.w/1024.f;
  auto R=[&](int x,int y,int w,int h,uint32_t col){c.rect(int(x*k),int(y*k),int(w*k),int(h*k),col);};
  auto T=[&](int x,int y,const std::string &s,int size,uint32_t col){c.text(int(x*k),int(y*k),s,std::max(15,int(size*k)),col);};
  auto F=[&](int x,int y,int w,const std::string &s,int size,uint32_t col){c.textFit(int(x*k),int(y*k),int(w*k),s,std::max(15,int(size*k)),col);};
  const uint32_t panel=0x0d1714,ink=0xeaf1ed,dim=0x9aafa6,mint=0x82e6af;
  R(0,0,1024,768,0x000000);R(60,90,904,588,mint);R(64,94,896,580,panel);
  if(u.state==Editor::UpdateOffer::Failed){T(110,140,"UPDATE FAILED",56,0xff8060);F(110,250,804,u.failure,40,ink);
    R(362,540,300,100,mint);T(472,566,"OK",48,panel);return;}
  T(110,124,u.state==Editor::UpdateOffer::NeedsInstaller?"NEW SYSTEM":"NEW BUILD",48,dim);
  // installed -> available
  T(110,214,std::to_string(AMALTHEA_BUILD),150,dim);
  R(400,272,110,12,mint);R(486,252,24,52,mint);
  T(560,214,std::to_string(u.available),150,mint);
  if(!u.date.empty())T(566,392,u.date,36,dim);
  if(u.state==Editor::UpdateOffer::NeedsInstaller){F(110,470,804,"USE THE INSTALLER ON A COMPUTER",40,ink);R(362,560,300,90,mint);T(472,582,"OK",48,panel);return;}
  if(u.state==Editor::UpdateOffer::Downloading||u.state==Editor::UpdateOffer::Restarting){
    R(110,500,804,60,0x26303c);R(110,500,int(804*std::clamp(u.progress,0.f,1.f)),60,mint);
    T(110,584,u.state==Editor::UpdateOffer::Restarting?"RESTARTING":"DOWNLOADING",40,ink);return;}
  for(int b=0;b<2;b++){bool chosen=(b==0)==u.yes;int x=b?532:110;
    R(x,520,382,120,chosen?mint:0x26303c);T(x+(b?122:136),550,b?"NO":"YES",60,chosen?panel:ink);}
}
static void drawScreen(Canvas &c, const Editor &e, const AudioStats &audio, bool help) {
  if((e.splash||e.page==Page::Appliances)&&!e.powerPrompt&&!e.poweringOff){drawSystemUI(c,e);if(!e.splash&&e.update.state!=Editor::UpdateOffer::None)drawUpdate(c,e);return;}
  if((e.page==Page::Device||e.page==Page::Wifi)&&e.updateDialog()&&!e.poweringOff){drawUpdate(c,e);return;}
  // (The TRACKER's LIFEBLOOD pages are drawn as LIFEBLOOD's.)
  // (PARLIAMENT's TRACKER seat is drawn as the TRACKER, below.)
  if((e.inAppliance()||e.inLifeblood())&&!e.parliamentTracker()&&e.exitStage==Editor::ExitStage::None&&!e.powerPrompt){if(e.inLifeblood())drawLifebloodUI(c,e,audio);else if(e.orchestraOwnPage())drawOrchestraUI(c,e);else if(e.inStudio())drawStudioUI(c,e);else if(e.inHarvest())drawHarvestUI(c,e);else if(e.inParliament()&&!e.inGranola()&&!e.inDrumatic()&&!e.inArsonist()&&!e.inAttic()&&!e.inPlexus()&&!e.inUniverse()&&!e.inVault()&&!e.inFireflies()&&!e.inSeance())drawParliamentUI(c,e);else if(e.inGranola())drawGranolaUI(c,e);else if(e.inDrumatic())drawDrumaticUI(c,e);else if(e.inArsonist())drawArsonistUI(c,e);else if(e.inAttic())drawAtticUI(c,e);else if(e.inUniverse())drawUniverseUI(c,e);else if(e.inVault())drawVaultUI(c,e);else if(e.inFireflies())drawFirefliesUI(c,e);else if(e.inSeance())drawSeanceUI(c,e);else if(e.inPlexus())drawPlexusUI(c,e);else drawFxUI(c,e,audio);
    // Volume keys: the same overlay as the Tracker's, in the appliance's colour.
    if(e.volumeBanner&&e.notice.empty()){
      float k=c.w/1024.f;auto R=[&](int x,int y,int w,int h,uint32_t col){c.rect(int(x*k),int(y*k),int(w*k),int(h*k),col);};
      uint32_t accent=e.inLifeblood()?0x3fd9d0:e.orchestraOwnPage()?OrchestraAccent:e.inParliament()&&!e.inGranola()&&!e.inDrumatic()&&!e.inArsonist()&&!e.inAttic()&&!e.inPlexus()&&!e.inUniverse()&&!e.inVault()&&!e.inFireflies()&&!e.inSeance()?ParliamentAccent:e.inStudio()?StudioAccent:e.inHarvest()?HarvestAccent:e.inGranola()?GranolaAccent:e.inDrumatic()?DrumaticAccent:e.inArsonist()?ArsonistAccent:e.inAttic()?AtticAccent:e.inPlexus()?PlexusAccent:e.inUniverse()?UniverseAccent:e.inVault()?VaultAccent:e.inFireflies()?FirefliesAccent:e.inSeance()?SeanceAccent:0xc4a0ff;
      R(130,260,764,218,0x101822);R(130,260,764,4,accent);
      c.text(int(170*k),int(280*k),"VOLUME",std::max(15,int(40*k)),accent);
      c.text(int(640*k),int(280*k),std::to_string(e.volume)+"%",std::max(15,int(48*k)),0xf3f5fa);
      R(170,386,684,40,0x26303c);R(170,386,684*std::clamp(e.volume,0,100)/100,40,accent);
      return;
    }
    // GRANOLA draws its own popups (over the parameters, never over the waveform).
    if((e.inGranola()||e.inDrumatic()||e.inArsonist()||e.inParliament()||e.inAttic()||e.inPlexus()||e.inUniverse()||e.inVault()||e.inFireflies()||e.inSeance())&&!e.inLifeblood())return;
    // LIFEBLOOD keeps the field visible: plain notices sit in the bar beneath it.
    if(!e.notice.empty()&&e.inLifeblood()&&!(e.noticeDetailSerial==e.noticeSerial&&!e.noticeDetail.empty())){
      int y=c.h*702/768,h=c.h*62/768,size=std::max(18,c.w*34/1024);c.rect(0,y,c.w,h,0x07080b);c.rect(c.w*24/1024,y,c.w*976/1024,std::max(2,c.w/512),0xe8603c);
      c.textFit(c.w*24/1024,y+(h-size*44/32)/2+2,c.w*976/1024,e.notice,size,0xf3f1ea);return;}
    if(!e.notice.empty()){int b=std::max(2,c.w/256);
     if(e.noticeDetailSerial==e.noticeSerial&&!e.noticeDetail.empty()){
      // Parameter popup: name above, value very large.
      int x=c.w/16,y=c.h*5/16,w=c.w*7/8,h=c.h*3/8,small=std::max(24,c.w*40/1024),big=std::max(48,c.w*120/1024);
      c.rect(x,y,w,h,e.inLifeblood()?0x3fd9d0:e.inStudio()?StudioAccent:e.inHarvest()?HarvestAccent:0xc4a0ff);c.rect(x+b,y+b,w-2*b,h-2*b,0x101822);
      c.textFit(x+32,y+h/8,w-64,e.notice,small,0x95a4b6);c.textFit(x+32,y+h/8+small+c.h/40,w-64,e.noticeDetail,big,0xf3f5fa);
     }else{int x=c.w/10,y=c.h*3/8,w=c.w*4/5,h=c.h/4,size=std::max(28,c.w*56/1024);
      c.rect(x,y,w,h,e.inStudio()?StudioAccent:e.inHarvest()?HarvestAccent:0xc4a0ff);c.rect(x+b,y+b,w-2*b,h-2*b,0x101822);c.textFit(x+28,y+h/2-size/2,w-56,e.notice,size,0xf3f5fa);}}return;}
  c.rect(0, 0, c.w, c.h, BG);
  float scale = c.w / 1024.f;
  auto X = [&](int n) { return int(n * scale); };
  auto txt = [&](int x, int y, const std::string &s, int size,
                 uint32_t color = FG) {
    c.text(X(x), X(y), s, std::max(15, X(size)), color);
  };
  auto fit = [&](int x,int y,int width,const std::string &s,int size,uint32_t color=FG) {
    c.textFit(X(x),X(y),X(width),s,std::max(2,X(size)),color);
  };
  auto rect = [&](int x, int y, int w, int h, uint32_t col) {
    c.rect(X(x), X(y), X(w), X(h), col);
  };
  if(e.powerPrompt || e.poweringOff) {
    rect(52,176,920,432,0x101010);rect(52,176,920,6,0xffff00);
    fit(100,214,824,e.poweringOff?(e.rebooting?"REBOOTING...":"POWERING OFF..."):"POWER",64,0xffff00);
    if(e.poweringOff) {
      fit(100,374,824,"PLEASE WAIT",36,FG);
    } else {
      static const char *names[3]={"CANCEL","SHUT DOWN","REBOOT"};
      for(int choice=0;choice<3;choice++) {
        bool selected=choice==e.powerChoice;
        int x=100+choice*284;
        rect(x,334,256,112,selected?trackColor(e.track):0x303030);
        fit(x+18,366,220,names[choice],44,selected?BG:FG);
      }
      fit(100,500,824,"SHORT PRESS POWER",32,FG);
      if(e.dirty || e.editing)fit(76,628,872,"UNSAVED CHANGES WILL BE LOST",28,0xffff00);
    }
    return;
  }
  if(e.exitStage!=Editor::ExitStage::None){
    constexpr uint32_t brand=0x6ee7dc;
    drawAmaltheaMark(c,X(448),X(66),X(128),brand);
    rect(64,242,896,322,0x101a20);rect(64,242,896,3,brand);
    bool save=e.exitStage==Editor::ExitStage::Save;
    bool saving=e.exitStage==Editor::ExitStage::Saving;
    fit(108,281,808,saving?"SAVING SESSION":save?"SAVE BEFORE EXIT?":(e.inOrchestra()?"EXIT ORCHESTRA?":e.inParliament()?"EXIT PARLIAMENT?":e.inGranola()?"EXIT GRANOLA?":e.inDrumatic()?"EXIT DRUMATIC?":e.inArsonist()?"EXIT ARSONIST?":e.inAttic()?"EXIT ATTIC?":e.inPlexus()?"EXIT PLEXUS?":e.inUniverse()?"EXIT UNIVERSE?":e.inVault()?"EXIT VAULT?":e.inFireflies()?"EXIT FIREFLIES?":e.inSeance()?"EXIT SEANCE?":e.inHarvest()?"EXIT HARVESTER?":e.inStudio()?"EXIT RECORDER?":e.inLifeblood()?"EXIT LIFEBLOOD?":e.inFx()?"EXIT FX RACK?":"EXIT TRACKER?"),54,FG);
    if(!saving)for(int choice=0;choice<2;choice++){
      bool selected=e.exitChoice==bool(choice);int x=108+choice*420;
      rect(x,409,388,108,selected?brand:0x26333b);
      fit(x+36,431,316,save?(choice?"YES":"NO"):(choice?"OK":"CANCEL"),50,selected?BG:FG);
    }
    return;
  }
  auto volumeOverlay = [&]() {
    if(!e.notice.empty()&&e.noticeDetailSerial==e.noticeSerial&&!e.noticeDetail.empty()) {
      // A value being dialled: its name above, the value very large (as in the FX appliance).
      uint32_t frame=trackColor(e.track);
      rect(64,240,896,288,frame);rect(70,246,884,276,0x101010);
      fit(104,268,816,e.notice,40,0xb0b0b0);
      fit(104,334,816,e.noticeDetail,120,FG);
      return;
    }
    if(!e.notice.empty()) {
      rect(64,260,896,220,0x101010);rect(64,260,896,5,trackColor(e.track));
      int size=std::min(52,int(800*32/std::max<size_t>(1,e.notice.size())/24));
      txt(104,326,e.notice,size,0xffff00);
      return;
    }
    if (!e.volumeBanner) return;
    rect(130,260,764,218,0x151515); rect(130,260,764,4,0xffff00);
    txt(170,280,"VOLUME",40,0xffff00);
    txt(640,280,std::to_string(e.volume)+"%",48,FG);
    rect(170,386,684,40,0x404040);
    rect(170,386,684*e.volume/100,40,0xffff00);
  };
  const bool bankPage=e.page==Page::Sessions||e.page==Page::Session||e.page==Page::Patterns||e.page==Page::PatternSettings;
  const bool globalPage=e.page==Page::Dashboard||e.page==Page::GlobalInserts||e.page==Page::Device||e.page==Page::Bluetooth||e.page==Page::Wifi||e.page==Page::WifiPassword;
  const auto accent = globalPage?0xc4d3eb:bankPage?0x739fff:trackColor(e.track);
  // SETTINGS: its four tabs across the top (F1 / F2 move between them)
  auto settingsTabs=[&]{
    static const char *names[SettingsTabs]={"SCREEN","BLUETOOTH","USB","WI-FI"};
    for(int t=0;t<SettingsTabs;t++){
      const bool on=t==e.deviceTab;const int x=24+t*244;
      rect(x+2,124,240,56,on?accent:LINE);
      const int w=int(std::strlen(names[t]))*21;txt(x+(244-w)/2,136,names[t],32,on?BG:FG);
    }
  };
  if (e.trackBanner && e.hostSeat() < 0) {   // (a seat shows its own track alone: no track numbers)
    txt(332, 180, "TRACK", 72, 0xffff00);
    char number[16];
    snprintf(number, sizeof number, "%02d", e.track + 1);
    txt(320, 280, number, 240, accent);
    volumeOverlay();
    return;
  }
  drawAmaltheaMark(c,X(24),X(6),X(52),accent,1);
  txt(88, 10, e.homeSettings?"SETTINGS":e.parliamentTracker()&&e.parliament?"SEAT "+std::to_string((e.inOrchestra()&&e.orchestra?e.orchestra->focus:e.parliament->focus)+1):"TRACKER", 38, accent);   // (opened from the home screen: no tracker here)
  char b[160];b[0]=0;
  if(e.homeSettings){}
  else if(e.externalBpm>0)snprintf(b, sizeof b, "%s  %03d EXT", e.playing ? "PLAY" : "STOP", e.externalBpm);   // following a MIDI clock
  else snprintf(b, sizeof b, "%s  %03d BPM", e.playing ? "PLAY" : "STOP",
           e.project.bpm);
  txt(410, 18, b, 28);
  drawBattery(c, X(e.homeSettings?640:300), X(22), X(20), e.battery, e.charging, DIM);   // (SETTINGS is wider than TRACKER and has no tempo line: further right)
  const std::string trackBadge=globalPage?(e.page==Page::Dashboard?"MENU":e.page==Page::GlobalInserts?"FX":e.page==Page::Bluetooth?"BT":e.page==Page::Wifi||e.page==Page::WifiPassword?"NET":"SYS"):bankPage?(e.page==Page::Sessions||e.page==Page::Session?"S":"P")+((e.page==Page::Sessions||e.page==Page::Session?e.activeSession:e.activePattern)<0?"--":std::to_string((e.page==Page::Sessions||e.page==Page::Session?e.activeSession:e.activePattern)+1)):e.page==Page::Mixer?std::to_string(e.mixerPage+1)+"/2":"T"+std::to_string(e.track+1);
  if(e.hostSeat()<0||globalPage||bankPage){rect(788,6,204,104,accent);rect(780,14,220,88,accent);
  txt(780+(220-int(trackBadge.size())*54)/2,8,trackBadge,72,BG);}
  const auto &s =
      e.editing ? e.pending : e.project.tracks[e.track].steps[e.row];
  int instrument=effectiveInstrument(e.project.tracks[e.track],s);
  snprintf(b,sizeof b,"PATTERN %02d / %02d %s%s",e.activePattern+1,instrument+1,
           instrumentName(trackPatch(e.project,e.track,instrument).engine),e.project.tracks[e.track].mute?" / MUTED":"");
  if(e.activePattern<0&&!bankPage)snprintf(b,sizeof b,"NEW PATTERN / %02d %s%s",instrument+1,instrumentName(trackPatch(e.project,e.track,instrument).engine),e.project.tracks[e.track].mute?" / MUTED":"");
  if(e.queuedPattern>=0&&!bankPage){size_t n=strlen(b);snprintf(b+n,sizeof b-n," > NEXT %02d",e.queuedPattern+1);}
  if(globalPage)snprintf(b,sizeof b,"%s",e.page==Page::Dashboard?"DASHBOARD":e.page==Page::GlobalInserts?"GLOBAL INSERTS":e.page==Page::Bluetooth?"BLUETOOTH":e.page==Page::Wifi||e.page==Page::WifiPassword?"WI-FI":"DEVICE SETTINGS");
  if(bankPage)snprintf(b,sizeof b,"%s",e.page==Page::Sessions||e.page==Page::Session?"SESSION BANK":"PATTERN BANK");
  if(e.erasing&&e.page==Page::Pattern)fit(24,66,e.shift||e.shift2?610:730,"ERASE MODE - ENTER CLEARS / SHIFT+ENTER EXITS",26,0xff3b30);
  else if(e.hasSelection()&&e.page==Page::Pattern&&!e.editing)fit(24,66,e.shift||e.shift2?610:730,std::to_string(e.selectionLast()-e.selectionFirst()+1)+" ROWS SELECTED - ENTER EDITS ALL",26,0xffff00);
  else fit(24,66,e.shift||e.shift2?610:730,b,26,0xffff00);
  if(e.shift||e.shift2)fit(650,66,116,e.shift?"SHIFT":"FUNC",24,0xffff00);
  rect(24, 111, 976, 2, LINE);
  if (e.page != Page::Pattern) {
    if(e.page==Page::Dashboard){
      txt(32,132,"DASHBOARD",42,FG);
      const char *labels[]={"TRACK","MIXER","MASTER FX","INSERT FX","DEVICE"};
      for(int tile=0;tile<5;tile++){
        int x=24+tile%3*328,y=204+tile/3*274;bool selected=tile==e.dashboardItem;
        uint32_t fill=selected?0x263347:0x111720,ink=selected?0xf4f7ff:0x91a5c1;
        rect(x,y,304,246,selected?accent:0x263140);rect(x+3,y+3,298,240,fill);
        int cx=x+152,cy=y+96;
        if(tile==0){
          rect(cx-55,cy-45,110,90,ink);rect(cx-50,cy-40,100,80,fill);
          for(int n=1;n<4;n++)rect(cx-50,cy-40+n*20,100,3,ink);
          rect(cx-18,cy-40,3,80,ink);rect(cx+18,cy-40,3,80,ink);
        }else if(tile==1){
          for(int n=0;n<3;n++){int fx=cx-38+n*38;rect(fx-2,cy-49,4,98,ink);rect(fx-12,cy-25+n*20,24,12,ink);}
        }else if(tile==2){
          for(int n=0;n<5;n++){int h=30+(n%3)*22;rect(cx-52+n*24,cy+45-h,10,h,ink);}
          rect(cx-57,cy+52,118,4,ink);
        }else if(tile==3){
          for(int n=0;n<3;n++){rect(cx-57+n*40,cy-25,34,50,ink);rect(cx-53+n*40,cy-21,26,42,fill);}
          rect(cx-65,cy-2,10,4,ink);rect(cx+57,cy-2,10,4,ink);
        }else{
          rect(cx-38,cy-38,76,76,ink);rect(cx-18,cy-55,36,110,ink);rect(cx-55,cy-18,110,36,ink);
          rect(cx-30,cy-30,60,60,fill);rect(cx-12,cy-12,24,24,ink);
        }
        int labelWidth=int(std::string(labels[tile]).size())*24;
        txt(x+(304-labelWidth)/2,y+180,labels[tile],32,ink);
      }
    }else if(e.page==Page::GlobalInserts){
      txt(32,132,"INSERT EFFECTS",42,FG);
      int first=std::clamp(e.globalInsertItem-7,0,GlobalInsertCount-8),enabled=0;
      for(auto type:globalInsertTypes())enabled+=e.device.insertEnabled(type);
      txt(820,142,std::to_string(enabled)+"/"+std::to_string(GlobalInsertCount),28,DIM);
      for(int n=first;n<std::min(first+8,GlobalInsertCount);n++){
        int y=198+(n-first)*68;bool selected=n==e.globalInsertItem,on=e.device.insertEnabled(globalInsertTypes()[n]);
        if(selected)rect(24,y,976,62,accent);auto ink=selected?BG:on?FG:DIM;
        fit(48,y+8,730,fxName(globalInsertTypes()[n]),34,ink);
        txt(858,y+6,on?"ON":"OFF",36,ink);
      }
      rect(996,198,4,538,LINE);rect(996,198+first*538/GlobalInsertCount,4,538*8/GlobalInsertCount,accent);
    }else if(e.page==Page::Device&&e.deviceTab==SettingsUsb){
      settingsTabs();
      // USB AUDIO IN, USB DRIVE, and what the port found
      const bool drive=e.studio&&e.studio->drive;
      for(int row=0;row<2;row++){
        const bool selected=e.usbItem==row;const int y=196+row*94;const auto ink=selected?BG:FG;
        if(selected)rect(24,y,976,86,accent);
        txt(48,y+24,row?"USB DRIVE":"USB AUDIO IN",40,ink);txt(840,y+16,(row?drive:e.device.usbAudio)?"ON":"OFF",56,ink);
      }
      if(drive)fit(48,430,928,"SD CARD ON COMPUTER",64,MINT);
      else if(e.device.usbAudio){
        const auto &o=e.speakerMap.outboxStatus;
        const std::string name=!o.empty()?"OUTBOX 8":e.usbName;
        fit(48,430,928,name.empty()?"NOTHING CONNECTED":name,64,name.empty()?DIM:MINT);
        if(!name.empty())fit(48,514,928,o.empty()?e.usbDetail:o,40,DIM);
      }
    }else if(e.page==Page::Device){
      settingsTabs();
      bool bright=e.deviceItem==0;auto ink=bright?BG:FG;
      if(bright)rect(24,180,976,118,accent);
      txt(48,190,"BRIGHTNESS",40,ink);txt(780,182,std::to_string(e.device.brightness)+"%",56,ink);
      rect(48,246,928,36,bright?0x7d8ba3:LINE);rect(48,246,928*e.device.brightness/100,36,bright?BG:accent);
      // SCREEN OFF and POWER OFF (minutes, with a bar)
      for(int row=0;row<2;row++){
        bool selected=e.deviceItem==row+1;int y=306+row*92;ink=selected?BG:FG;
        if(selected)rect(24,y,976,86,accent);
        txt(48,y+24,row?"POWER OFF":"SCREEN OFF",40,ink);
        int minutes=row?e.device.powerMinutes:e.device.screenMinutes;
        rect(380,y+34,300,18,selected?0x7d8ba3:LINE);rect(380,y+34,300*minutes/60,18,selected?BG:accent);
        txt(720,y+14,std::to_string(minutes)+" MIN",52,ink);
      }
    }else if(e.page==Page::Wifi){
      const auto &v=e.wifiView;
      // The network card: its name, the signal as bars, and the state (the address once joined).
      settingsTabs();
      const bool joined=!e.wifi.ssid.empty()&&e.wifi.enabled;
      rect(24,188,976,136,joined&&v.link==WifiView::Connected?MINT:LINE);rect(28,192,968,128,BG);
      if(!e.wifi.enabled)txt(56,226,"WI-FI OFF",60,DIM);
      else if(v.power==WifiView::Failed)fit(56,232,912,v.failure.empty()?"WI-FI FAILED":v.failure,44,0xff8060);
      else if(v.power!=WifiView::On)txt(56,226,"STARTING",60,DIM);
      else if(!joined)txt(56,226,"PICK A NETWORK",56,DIM);
      else {
        fit(56,200,760,wifiName(e.wifi.ssid),56,FG);
        const char *state=v.link==WifiView::Connected?"":v.link==WifiView::Address?"GETTING AN ADDRESS":v.link==WifiView::WrongPassword?"WRONG PASSWORD":v.link==WifiView::NotFound?"NOT IN RANGE":"JOINING";
        if(v.link==WifiView::Connected)fit(56,262,760,v.address,48,MINT);
        else fit(56,266,760,state,40,v.link==WifiView::WrongPassword||v.link==WifiView::NotFound?0xff8060:0xffd060);
        if(v.link==WifiView::Connected||v.link==WifiView::Address){
          int bars=v.signal>=-55?4:v.signal>=-65?3:v.signal>=-75?2:1;
          for(int b=0;b<4;b++){int h=20+b*20;rect(850+b*34,310-h,24,h,b<bars?MINT:LINE);}
        }
      }
      // WI-FI on / off, FIND UPDATE, then the networks in range (strongest first; the one in use marked).
      const int networks=e.wifi.enabled?int(v.networks.size()):0,total=WifiRows+networks,visible=6;
      const int first=std::clamp(e.wifiItem-visible+1,0,std::max(0,total-visible));
      for(int item=first;item<std::min(total,first+visible);item++){
        int y=336+(item-first)*70;bool selected=item==e.wifiItem;auto ink=selected?BG:FG;
        if(selected)rect(24,y,976,64,accent);
        if(item==0){txt(48,y+12,"WI-FI",36,ink);txt(860,y+8,e.wifi.enabled?"ON":"OFF",42,selected?BG:e.wifi.enabled?MINT:DIM);continue;}
        if(item==WifiFindItem){
          using F=Editor::UpdateOffer;const auto f=e.update.find;
          const std::string state=f==F::Looking?"LOOKING":f==F::UpToDate?"UP TO DATE":f==F::NoWifi?"NO WI-FI":f==F::NotFound?"NOT REACHED":amaltheaBuildText();
          txt(48,y+12,"FIND UPDATE",36,ink);fit(440,y+14,540,state,32,f==F::NoWifi&&!selected?0xff8060:f==F::None&&!selected?DIM:ink);continue;
        }
        const auto &n=v.networks[size_t(item-WifiRows)];const bool used=n.ssid==e.wifi.ssid;
        int bars=n.signal>=-55?4:n.signal>=-65?3:n.signal>=-75?2:1;
        for(int b=0;b<4;b++){int h=10+b*9;rect(48+b*14,y+48-h,10,h,b<bars?(selected?BG:used?MINT:FG):(selected?0x7d8ba3:LINE));}
        fit(124,y+12,640,wifiName(n.ssid),36,!n.supported&&!selected?DIM:ink);
        if(used)txt(830,y+12,"IN USE",32,selected?BG:MINT);
        else if(n.secured){int lx=930,ly=y+14;uint32_t col=selected?BG:DIM;rect(lx+5,ly,18,18,col);rect(lx+9,ly+4,10,14,selected?accent:BG);rect(lx,ly+14,28,22,col);}   // a padlock
      }
      if(e.wifi.enabled&&v.power==WifiView::On&&!networks&&total-first<visible)txt(48,336+(total-first)*70+16,"SEARCHING",32,DIM);
      if(total>visible){rect(996,336,4,visible*70,LINE);rect(996,336+first*visible*70/total,4,visible*visible*70/total,accent);}
    }else if(e.page==Page::WifiPassword){
      const auto &k=e.wifiKeyboard;
      // The network, then the password as typed (big, so it can be checked), then the keys.
      fit(32,128,952,wifiName(k.network),40,DIM);
      rect(24,180,976,84,LINE);rect(28,184,968,76,BG);
      std::string shown=k.typed;if(shown.size()>26)shown="..."+shown.substr(shown.size()-23);
      fit(48,196,900,shown+"_",48,FG);
      int widest=0;for(int r=0;r<WifiKeyRows;r++)widest=std::max<int>(widest,int(std::strlen(wifiKeyRow(k.page,r))));
      const int key=std::min(96,976/widest);
      for(int r=0;r<WifiKeyRows;r++){
        const char *row=wifiKeyRow(k.page,r);int n=int(std::strlen(row)),x0=24+(976-n*key)/2,y=284+r*86;
        for(int i=0;i<n;i++){
          bool selected=k.row==r&&k.column==i;int x=x0+i*key;
          rect(x+3,y,key-6,78,selected?accent:0x1c2a24);
          char s[2]={row[i],0};txt(x+(key-26)/2,y+16,s,44,selected?BG:FG);
        }
      }
      static const char *const pages[WifiKeyPages]={"ABC","#+=","abc"};   // where the page key goes next
      const char *wide[WifiWideKeys]={pages[k.page],"SPACE","DEL","OK"};
      for(int i=0;i<WifiWideKeys;i++){
        bool selected=k.row==WifiKeyRows&&k.column==i;int x=24+i*244,y=284+WifiKeyRows*86;
        uint32_t fill=selected?accent:i==WifiKeyOk?0x1f4a36:0x1c2a24;rect(x+3,y,238,78,fill);
        int w=int(std::strlen(wide[i]))*26;txt(x+(244-w)/2,y+18,wide[i],40,selected?BG:i==WifiKeyOk?MINT:FG);
      }
    }else if(e.page==Page::Bluetooth){
      settingsTabs();
      const auto &v=e.bluetoothView;
      const bool sound=e.bluetoothSide==BluetoothSound;
      std::string power=!e.bluetooth.enabled?"":v.power==BluetoothView::Failed?v.failure:v.power==BluetoothView::Starting?"STARTING":v.power==BluetoothView::On&&sound?v.audioFailure:"";
      const char *names[BluetoothToggles]={"CLOCK OUT","NOTES OUT","FOLLOW CLOCK"};
      const bool flags[BluetoothToggles]={e.bluetooth.clockOut,e.bluetooth.notesOut,e.bluetooth.followClock};
      const auto listed=e.bluetoothListed();const int devices=int(listed.size()),total=e.bluetoothCount(),visible=7;
      const int first=std::clamp(e.bluetoothItem-visible+1,0,std::max(0,total-visible));
      for(int item=first;item<std::min(total,first+visible);item++){
        int y=196+(item-first)*76;bool selected=item==e.bluetoothItem;auto ink=selected?BG:FG;
        const int toggle=item-BluetoothRows-devices;
        if(item==BluetoothSideItem){   // MIDI | AUDIO, half the screen each; the side shown is lit, the cursor lights it fully
          for(int q=0;q<2;q++){
            const bool on=q==e.bluetoothSide;const int x=24+q*492;const char *n=q?"AUDIO":"MIDI";
            rect(x,y,484,70,on?selected?accent:LINE:0x10161a);if(on&&!selected)rect(x,y+64,484,6,accent);
            txt(x+(484-int(std::strlen(n))*27)/2,y+12,n,42,on?selected?BG:FG:DIM);
          }
          continue;
        }
        if(selected)rect(24,y,976,70,accent);
        if(item==0||toggle>=0){
          const bool flag=item==0?e.bluetooth.enabled:flags[toggle];
          txt(48,y+14,item==0?"BLUETOOTH":names[toggle],36,ink);
          if(item==0&&!power.empty())fit(340,y+20,480,power,28,selected?BG:v.power==BluetoothView::Failed?0xff8060:DIM);   // its state beside it
          txt(860,y+10,flag?"ON":"OFF",42,selected?BG:flag?MINT:DIM);
        }else if(item==BluetoothSearchItem){
          txt(48,y+14,v.searching?"SEARCHING":"SEARCH",36,selected?BG:v.searching?0xffd060:ink);
          if(v.searching)for(int q=0;q<3;q++)rect(900+q*28,y+28,14,14,selected?BG:0xffd060);
        }else{
          const auto &d=v.devices[size_t(listed[size_t(item-BluetoothRows)])];
          const uint32_t lamp=selected?BG:d.connected||d.host?MINT:d.connecting?0xffd060:LINE;   // linked, linking, or found
          if(d.audio){   // a speaker: its cone (and, playing, the waves leaving it)
            rect(46,y+26,10,18,lamp);
            for(int q=0;q<14;q++)rect(56+q,y+26-q*10/14,1,18+q*20/14,lamp);
            if(d.streaming)for(int w=0;w<2;w++){rect(76+w*8,y+24-w*4,3,22+w*8,lamp);}
          }else rect(48,y+22,26,26,lamp);
          fit(96,y+14,700,d.name.empty()?d.address:d.name,36,ink);
          if(d.streaming)txt(790,y+14,"PLAYING",36,selected?BG:MINT);
          else if(d.connected||d.host)txt(820,y+14,"LINKED",36,selected?BG:MINT);
          else if(d.connecting)txt(880,y+14,"...",36,ink);
          else if(d.known)txt(820,y+14,"PAIRED",36,selected?BG:DIM);
        }
      }
      if(total>visible){rect(996,196,4,visible*76,LINE);rect(996,196+first*visible*76/total,4,visible*visible*76/total,accent);}
    }else if(e.page==Page::Column){
      const auto &t=e.project.tracks[e.track];const auto &cfg=t.columns[e.column];
      fit(32,135,952,std::string(columnName(e.column))+" / COLUMN",42,0xffff00);
      const char *names[]={"LENGTH","CLOCK","DIRECTION"};
      std::string values[]={std::string(cfg.length?"":"TRACK / ")+std::to_string(columnLength(t,e.column))+" STEPS",
        std::string(cfg.clock==255?"TRACK / ":"")+clockName(columnClock(t,e.column)),
        std::string(cfg.direction==255?"TRACK / ":"")+amalthea_direction_name(columnDirection(t,e.column))};
      for(int field=0;field<3;field++){
        int y=220+field*174;bool selected=field==e.columnField;
        if(selected)rect(24,y,976,158,accent);
        auto ink=selected?BG:FG;txt(48,y+10,names[field],32,selected?BG:DIM);fit(48,y+64,928,values[field],56,ink);
      }
    } else if(e.page==Page::Sessions||e.page==Page::Patterns) {
      bool sessions=e.page==Page::Sessions;int selectedSlot=sessions?e.sessionSlot:e.patternSlot;
      int active=sessions?e.activeSession:e.activePattern,count=sessions?64:TrackerPatterns;
      txt(32,130,sessions?"SESSIONS":"PATTERNS",44,0x94b6ff);
      auto saved=[&](int slot){return sessions?e.sessionState[slot]:uint8_t(bool(e.patterns[slot].state));};
      std::string live=active<0?"NEW":std::to_string(active+1);
      std::string next=!sessions&&e.queuedPattern>=0?" > NEXT "+std::to_string(e.queuedPattern+1):"";
      if(sessions){   // + : a blank slate
        const bool on=e.sessionNew;
        if(on)rect(873,121,120,70,0xf0f4ff);
        rect(876,124,114,64,on?0x315aca:0x0d1017);
        rect(876+57-4,124+12,8,40,on?0xffffff:0x9fc0ff);rect(876+57-20,124+28,40,8,on?0xffffff:0x9fc0ff);
      }
      fit(420,142,sessions?440:564,"LOADED "+live+next+" / "+std::to_string(selectedSlot+1)+(saved(selectedSlot)==1?" SAVED":saved(selectedSlot)==2?" DAMAGED":" EMPTY"),24,DIM);
      for(int slot=0;slot<count;slot++){
        int x=24+slot%8*122,y=198+slot/8*68,height=60;
        bool selected=slot==selectedSlot&&!(sessions&&e.sessionNew),loaded=slot==active;
        // Slots holding data stand apart from empty ones: a lighter body, a bright top band and a
        // white number; empty slots stay dark with a dimmed number. The loaded slot keeps its vivid
        // blue and underline; a damaged file is amber.
        const int state=saved(slot);
        uint32_t fill=loaded?0x315aca:state==1?0x2a4a7c:state==2?0x5a3a12:0x0d1017;
        if(selected)rect(x-3,y-3,120,height+6,0xf0f4ff);
        rect(x,y,114,height,fill);
        if(!loaded&&state==1)rect(x,y,114,6,0x9fc0ff);
        if(!loaded&&state==2)rect(x,y,114,6,0xffb35c);
        if(!loaded&&!state)rect(x,y,114,1,0x1e2430);
        snprintf(b,sizeof b,"%02d%s",slot+1,state==1?"+":state==2?"!":"");
        txt(x+12,y+5,b,32,loaded||state?0xffffff:0x4a5468);
        if(loaded)rect(x+12,y+height-10,90,4,0xc4d6ff);
        // The pattern waiting for its bar: an amber frame and number (NEXT and the number are at the top).
        if(!sessions&&slot==e.queuedPattern){
          rect(x,y,114,4,0xffb35c);rect(x,y+height-4,114,4,0xffb35c);rect(x,y,4,height,0xffb35c);rect(x+110,y,4,height,0xffb35c);
          txt(x+12,y+5,b,32,0xffb35c);
        }
      }
    } else if(e.page==Page::Mixer){
      fit(32,132,780,"MIXER",44,FG);
      txt(800,142,std::to_string(e.mixerPage*6+1)+" - "+std::to_string(e.mixerPage*6+6),28,DIM);
      bool anySolo=false;for(const auto&t:e.project.tracks)anySolo|=t.solo;
      for(int channel=0;channel<6;channel++){
        int tr=e.mixerPage*6+channel,x=24+channel*164;const auto&t=e.project.tracks[tr];
        auto color=trackColor(tr);bool selected=e.mixerTrack==tr;uint32_t panel=selected?0x1b2028:0x101318;
        rect(x,200,156,546,panel);rect(x,200,156,5,color);
        txt(x+20,216,"T"+std::to_string(tr+1),42,color);
        txt(x+20,280,std::to_string(t.level)+"%",32,FG);
        // Recessed fader rail, calibrated ticks and a geometric handle.
        rect(x+69,342,6,238,0x050607);
        for(int tick=0;tick<=10;tick++)rect(x+38,342+tick*23,16,tick%5?1:2,0x48505d);
        int fy=572-t.level*222/100;
        if(selected&&e.mixerField==0)rect(x+21,328,112,266,e.editing?color:0x8896ad);
        if(selected&&e.mixerField==0){rect(x+24,331,106,260,panel);rect(x+69,342,6,238,0x050607);}
        rect(x+47,fy,50,14,color);rect(x+51,fy+6,42,2,0x06080a);
        int meter=int(std::min(1.f,audio.meters[tr].load()*4)*238);
        rect(x+139,342,5,238,0x252c34);if(trackAudible(e.project,tr))rect(x+139,580-meter,5,meter,color);
        for(int f=1;f<3;f++){
          int y=610+(f-1)*66;bool value=f==1?t.mute:t.solo,focus=selected&&e.mixerField==f;
          if(focus)rect(x+9,y-3,138,56,e.editing?color:0x8896ad);
          rect(x+12,y,132,50,value?(f==1?0xc17535:0xb7c83b):0x242b34);
          txt(x+22,y+8,f==1?"MUTE":"SOLO",28,value?BG:FG);
        }
        if(anySolo&&!t.solo)rect(x+20,264,116,3,0x434b58);
      }
    } else if(e.page==Page::Randomizer) {
      const char *columns[]={"NOTE","INSTRUMENT","FX 1","FX 2","MODIFIER 1","MODIFIER 2"};
      txt(32,140,"RANDOMIZER",48,0xffff00);
      fit(32,220,952,std::string(columns[e.column])+" / "+std::to_string(columnLength(e.project.tracks[e.track],e.column))+" STEPS",40,accent);
      const auto setting=e.density[e.track][e.column];
      // MODE first, DENSITY below; the selected row is filled.
      bool modeRow=e.randomizerField==0;
      if(modeRow)rect(24,300,976,110,accent);
      txt(48,322,"MODE",48,modeRow?BG:DIM);
      std::string mode=euclideanMode(setting)?"EUCLIDEAN":"RANDOM";
      txt(976-int(mode.size())*48*24/32,322,mode,48,modeRow?BG:FG);
      if(!modeRow)rect(24,440,976,140,accent);
      txt(48,472,"DENSITY",48,modeRow?DIM:BG);
      txt(720,452,std::to_string(densityPercent(setting))+"%",80,modeRow?FG:BG);
      rect(48,620,928,40,LINE);
      rect(48,620,928*densityPercent(setting)/100,40,accent);
    } else if(e.page==Page::Macro){
      const auto &t=e.project.tracks[e.track];bool local=t.macroOverride&(1<<e.macroModule);
      fit(32,135,952,std::string(macroName(e.macroModule))+" / TRACK",42,0xffff00);
      int first=e.macroField/4*4;auto profile=effectiveMacros(e.project,e.track)[e.macroModule];
      for(int field=first;field<std::min(first+4,9);field++){
        int y=244+(field-first)*120;bool selected=field==e.macroField;
        if(selected)rect(24,y,976,110,accent);auto ink=selected?BG:FG;
        txt(48,y+22,field?macroParameterName(e.macroModule,field-1):"SOURCE",40,ink);
        std::string value=field?macroValueText(e.macroModule,field-1,profile.value[field-1]):local?"TRACK":"MASTER";
        txt(740,y+18,value,44,ink);
      }
      txt(900,190,std::to_string(first/4+1)+"/3",26,DIM);
    } else if(e.page==Page::Track) {
      const auto &t=e.project.tracks[e.track];
      txt(32,130,"TRACK SETTINGS",42,0xffff00);
      const char *names[]={"LENGTH","CLOCK","DIRECTION","INSTRUMENT","VOLUME","PAN","ABRASION SEND","CORROSION SEND","MODULATION SEND","DELAY SEND","REVERB SEND","OUT"};
      std::string values[]={std::to_string(t.length)+" STEPS",clockName(t.clock),amalthea_direction_name(t.direction),
        std::to_string(t.instrument+1)+" "+instrumentName(trackPatch(e.project,e.track,t.instrument).engine),
        std::to_string(t.level)+"%",units::pan((int(t.pan)+100)/2),
        std::to_string(t.macroSend[0])+"%",std::to_string(t.macroSend[1])+"%",std::to_string(t.macroSend[2])+"%",
        std::to_string(t.delaySend)+"%",std::to_string(t.reverbSend)+"%",trackOutName(t.out)};
      int first=std::clamp(e.trackField-7,0,TrackFields-8);
      for(int i=first;i<std::min(first+8,TrackFields);i++) {
        int y=198+(i-first)*68;bool selected=i==e.trackField;
        if(selected)rect(24,y,976,62,accent);auto ink=selected?BG:FG;
        const int k=TrackFieldOrder[i];
        txt(48,y+6,names[k],34,ink);
        if(k==11){drawTrackOut(c,t.out,e.speakerMap.present,420,y+6,50);continue;}   // OUT: its channels in their colours
        int x=std::max(420,970-int(values[k].size())*38*24/32);
        fit(x,y+4,970-x,values[k],38,ink);
      }
      rect(996,198,4,538,LINE);rect(996,198+first*538/TrackFields,4,538*8/TrackFields,accent);
    } else if (e.page == Page::Session&&e.sessionSpeakers) {   // SPEAKERS (F1 / F2 from SESSION): every appliance's
      txt(32,132,"SESSION "+std::to_string(e.sessionSlot+1),36,DIM);
      rect(560,118,440,58,0x94b6ff);txt(600,128,"SPEAKERS",38,BG);
      float meters[SpeakerOutputs];for(int k=0;k<SpeakerOutputs;k++)meters[k]=speakerMeters()[size_t(k)].load(std::memory_order_relaxed);
      drawSpeakersTab(c,e.speakerMap,e.trackerSpeakersField,0x94b6ff,meters,190);
    } else if (e.page == Page::Session||e.page==Page::PatternSettings) {
      bool session=e.page==Page::Session;
      txt(32,132,(session?"SESSION ":"PATTERN ")+std::to_string((session?e.sessionSlot:e.patternSlot)+1),44,0x94b6ff);
      if(session){rect(560,118,440,58,LINE);txt(600,128,"SPEAKERS",38,DIM);}   // (F1 / F2: the SPEAKERS tab)
      auto o=(e.patternSlot==e.activePattern||(e.activePattern<0&&e.patternSlot==0))?e.patternOverrides:e.patterns[e.patternSlot].overrides;
      const auto&d=e.sessionDefaults;
      std::string values[]={session?std::to_string(d.bpm)+" BPM":o.bpm?std::to_string(o.bpm)+" BPM":"SESSION / "+std::to_string(d.bpm),
        session?scaleName(d.scale):o.scale==255?std::string("SESSION / ")+scaleName(d.scale):scaleName(o.scale),
        session?noteName(60+d.root).substr(0,2):o.root==255?"SESSION / "+noteName(60+d.root).substr(0,2):noteName(60+o.root).substr(0,2)};
      const char *names[]={"TEMPO","SCALE","ROOT NOTE"};
      if(!session)for(int i=0;i<3;i++){
        int y=224+i*174;if(i==e.sessionField)rect(24,y,976,158,accent);
        auto ink=i==e.sessionField?BG:FG;
        txt(48,y+10,names[i],32,ink);fit(48,y+64,928,values[i],52,ink);
      }else{
        // SESSION: TEMPO, then SCALE and ROOT NOTE joined by a bracket to the die that rolls
        // them both, then SWITCH QUANTIZE. A selected row is framed; in edit mode (START) it
        // fills and LEFT / RIGHT change its value. The die fills when selected.
        const std::string rows[]={values[0],values[1],values[2],patternQuantizeName(d.quantize)};
        const char *labels[]={"TEMPO","SCALE","ROOT NOTE","SWITCH QUANTIZE"};
        for(int i=0;i<SessionFields;i++){
          int y=200+i*130,width=i==1||i==2?800:976;bool selected=i==e.sessionField,editing=selected&&e.sessionEdit;
          if(editing)rect(24,y,width,118,accent);
          else if(selected){rect(24,y,width,118,accent);rect(30,y+6,width-12,106,BG);}
          auto ink=editing?BG:FG;
          txt(48,y+8,editing?std::string(labels[i])+"  < EDIT >":labels[i],30,editing?BG:selected?accent:DIM);fit(48,y+46,width-48,rows[i],52,ink);
        }
        bool dieSelected=e.sessionField==SessionDie,armed=dieSelected||e.sessionField==1||e.sessionField==2;uint32_t joint=armed?accent:LINE;
        rect(832,387,24,4,joint);rect(832,517,24,4,joint);rect(852,387,4,134,joint);rect(856,450,14,4,joint);
        int dx=870,dy=390,ds=124;
        rect(dx,dy,ds,ds,dieSelected?accent:armed?accent:0x1c2230);
        if(!dieSelected)rect(dx+(armed?6:3),dy+(armed?6:3),ds-(armed?12:6),ds-(armed?12:6),0x121722);
        uint32_t pip=dieSelected?BG:FG;
        // (five: one in each corner and the centre)
        const int at[5][2]={{26,26},{80,26},{53,53},{26,80},{80,80}};
        for(auto &q:at)rect(dx+q[0]-2,dy+q[1]-2,22,22,pip);
        fit(dx,dy+ds+8,ds,"ROLL",26,armed?accent:DIM);
      }
    } else {
      txt(32,136,"MASTER EFFECTS",42,0xffff00);
      txt(32,211,std::to_string(masterPageIndex(e.masterModule)+1)+" / "+std::to_string(MasterPages),30,DIM);
      txt(220,200,masterName(e.masterModule),42,FG);
      int first=e.masterParameter/MasterParameters*MasterParameters;
      for(int parameter=first;parameter<std::min(first+MasterParameters,masterRows(e.masterModule));parameter++) {
        int y=282+(parameter-first)*114;
        bool selected=parameter==e.masterParameter;
        if(selected)rect(24,y,976,104,accent);
        uint32_t ink=selected?BG:FG;
        txt(48,y+20,masterParameterName(e.masterModule,masterRowParameter(e.masterModule,parameter)),44,ink);
        {const auto value=masterRowText(e.project.master,e.masterModule,parameter);txt(value.size()>7?600:760,y+12,value,52,ink);}
      }
      if(masterRows(e.masterModule)>4)txt(900,211,std::to_string(first/4+1)+"/"+std::to_string((masterRows(e.masterModule)+3)/4),26,DIM);
    }
    volumeOverlay();return;
  }
  if (help) {
    txt(32, 140, "CONTROLS", 36, MINT);
    const char *lines[] = {"CROSS: MOVE   START: EDIT / COMMIT",
                           "EDIT: UP/DOWN CHANGES VALUE",
                           "FX: LEFT/RIGHT TYPE, UP/DOWN AMOUNT",
                           "TAP X: DENSITY   HOLD X: RANDOMIZE",
                           "F1/F2: PREVIOUS / NEXT TRACK",
                           "L1: SHIFT   R1: FUNC",
                           "Y: MASTER FX   A: COLUMN / BACK",
                           "BOTTOM: PLAY / PATTERNS / ENTER",
                           "L2: DASHBOARD   R2: HOME",
                           "SHIFT: SESSIONS   FUNC: MIXER"};
    int y = 202;
    for (auto l : lines) {
      txt(32, y, l, 28);
      y += 43;
    }
    volumeOverlay();return;
  }
  {
    // Six equal slots across the width after ROW, in ColumnOrder (NOTE, INST, MOD 1, MOD 2, FX 1,
    // FX 2), indexed here by stored column. Each column's values (NOTE 3, INST 2, MOD up to 4,
    // FX 5 characters) form a block centred in its slot, and the header is centred over it.
    constexpr int SlotLeft=96,SlotWidth=150,SlotStep=151;
    const int chars[Columns]={3,2,5,5,4,4};
    const int valueSize=e.visibleRows==8?38:32,glyph=valueSize*24/32;
    int left[Columns],widths[Columns],block[Columns];
    for(int p=0;p<Columns;p++){int c=ColumnOrder[p];left[c]=SlotLeft+p*SlotStep;widths[c]=SlotWidth;block[c]=left[c]+(SlotWidth-chars[c]*glyph)/2;}
    const char *names[] = {"NOTE", "INST", "FX1", "FX2", "MOD1", "MOD2"};
    txt(24, 122, "ROW", 23, DIM);
    for (int col = 0; col < Columns; col++)
      txt(left[col]+(SlotWidth-int(strlen(names[col]))*21)/2, 119, names[col], 28, col == e.column ? accent : DIM);
    int rh = e.visibleRows == 16 ? 36 : 72,
        base = (e.row / e.visibleRows) * e.visibleRows;
    std::array<int,Columns> play{};bool hasColumnStats=false;
    for(int c=0;c<Columns;c++){play[c]=e.playing?audio.columnRow[e.track][c].load():-1;hasColumnStats|=play[c]>=0;}
    // Legacy diagnostic views may publish only the NOTE/track playhead.
    if(e.playing&&!hasColumnStats)play.fill(audio.trackRow[e.track].load());
    bool aligned=true;
    const auto &shown=e.project.tracks[e.track];
    for(int c=1;c<Columns;c++)aligned &= play[c]==play[0] && columnLength(shown,c)==columnLength(shown,0) && columnClock(shown,c)==columnClock(shown,0) && columnDirection(shown,c)==columnDirection(shown,0);
    uint32_t playColor=0;
    for(int shift=0;shift<24;shift+=8)playColor|=(((accent>>shift)&255)*38/100)<<shift;
    for (int i = 0; i < e.visibleRows; i++) {
      int row = base + i, y = 164 + i * rh;
      if (row >= trackDisplayLength(e.project.tracks[e.track]))
        break;
      bool sel = row == e.row;
      auto step = e.project.tracks[e.track].steps[row];
      if (sel && e.editing)
        step = e.pending;
      if(aligned && play[0]==row)rect(24,y,976,rh,playColor);
      else if(play[0]==row)rect(24,y,68,rh,playColor);
      if (row % 4 == 0)
        rect(20, y, 3, rh, accent);
      if (play[0] == row)
        rect(20, y, 5, rh, accent);
      snprintf(b, sizeof b, "%03d", row);
      txt(27, y, b, 26, sel ? MINT : DIM);
      for (int col = 0; col < Columns; col++) {
        int length=columnLength(e.project.tracks[e.track],col);
        if(row>=length){txt(block[col],y+(e.visibleRows==8?12:0),"...",e.visibleRows==8?38:32,0x303030);continue;}
        if(!aligned && play[col]==row){rect(left[col],y,widths[col],rh,playColor);uint32_t edge=0;for(int shift=0;shift<24;shift+=8)edge|=(((accent>>shift)&255)*60/100)<<shift;rect(left[col],y,4,rh,edge);}
        if(row==length-1)rect(left[col],y+rh-1,widths[col]-4,1,LINE);
        bool picked=col==e.column&&e.rowSelected(row)&&!sel;
        if(picked){rect(left[col],y,widths[col]-4,rh,playColor);rect(left[col],y,4,rh,accent);}
        if (sel && col == e.column) {
          // ERASE mode: the cursor keeps the track colour inside a red frame.
          if (e.erasing) {
            rect(left[col] - 3, y - 3, widths[col] + 2, rh + 6, 0xff3b30);
            rect(left[col] + 3, y + 3, widths[col] - 10, rh - 6, accent);
          } else
            rect(left[col], y, widths[col] - 4, rh, accent);
        }
        std::string val;
        if (col == 0)
          val = noteName(step.note);
        else if (col == 1) {
          snprintf(b, sizeof b, "%02d", step.instrument + 1);
          val = step.instrument==NoInstrument?"--":b;
        } else if (col < 4)
          val = fxText(step.fx[col - 2]);
        else val = modifierText(cellModifier(step,col));
        txt(block[col], y + (e.visibleRows == 8 ? 12 : 0), val, valueSize,
            sel && col == e.column ? BG : FG);
        // A varied row (FUNC + hold X): a small square after its instrument number.
        if(col==1&&step.variation&&step.instrument!=NoInstrument)
          rect(block[col]+chars[col]*glyph+6,y+rh/2-5,10,10,sel&&col==e.column?BG:accent);
        // A RANDOM FX cell (new parameters each time it plays): a small square at the slot's edge.
        if((col==2||col==3)&&step.fx[col-2].random&&step.fx[col-2].type!=FxType::None)
          rect(left[col]+widths[col]-10,y+rh/2-5,8,10,sel&&col==e.column?BG:accent);
        // An FX cell with an LFO: a small wave under its text.
        if((col==2||col==3)&&step.fx[col-2].lfo.shape!=LfoOff&&step.fx[col-2].type!=FxType::None){
          const uint32_t ink=sel&&col==e.column?BG:accent;const int x0=left[col]+6,y0=y+rh-4;
          for(int k=0;k<4;k++)rect(x0+k*8,y0-(k%2?4:0),8,3,ink);}
      }
    }
  }
  if (e.editing && !e.mixer) {
    const char *columns[]={"NOTE", "INSTRUMENT", "FX 1", "FX 2", "MODIFIER 1", "MODIFIER 2"};
    // Render into a bounded surface, then center it with a full eighth-screen
    // margin on each side. No magnifier content can escape this surface.
    Canvas panel(X(768),X(336));
    panel.rect(0,0,panel.w,panel.h,0x101010);
    panel.rect(0,0,panel.w,X(5),accent);
    const int padding=X(32), contentWidth=panel.w-2*padding;
    auto label=[&](int x,int y,int width,const std::string &text,int size,uint32_t ink) {
      panel.textFit(X(x),X(y),X(width),text,std::max(2,X(size)),ink);
    };
    label(32,20,e.column==2 || e.column==3?190:704,columns[e.column],32,accent);
    // Parameter tabs (F1 / F2), two at a time.
    const int tabs=e.eventTabCount(),shownTabs=std::min(2,tabs),tabStart=std::max(0,std::min((e.eventTab/2)*2,tabs-2));
    for(int visible=0;visible<shownTabs;visible++){
      int tab=tabStart+visible;
      int x=32+visible*352;bool selected=e.eventTab==tab;
      panel.rect(X(x),X(64),X(344),X(48),selected?accent:0x282828);
      bool fx=e.fxColumn();
      bool shuffleCell=modColumn(e.column)&&e.pmod().type==ModifierType::Shuffle,arpCell=modColumn(e.column)&&e.pmod().type==ModifierType::Arp,chordCell=modColumn(e.column)&&e.pmod().type==ModifierType::Chord;
      const bool mod=modColumn(e.column),split=e.splitConditions(),conditionTab=mod?tab==e.modContentTabs():split&&tab%2==1;
      const int t=split?tab/2:tab;   // (INST, FX: the parameter this tab or its CONDITION belongs to)
      std::string name=conditionTab?"CONDITION":shuffleCell&&t>=1?shuffleTabName(t-1):shuffleCell?"TYPE / RECIPE":arpCell&&t>=1?arpTabName(t-1):arpCell?"TYPE / MODE":chordCell?"TYPE / CHORD":mod&&t==1?"TARGETS":
        t==0?(mod?(e.pmod().type==ModifierType::Offset?"TYPE / OFFSET":"TYPE / SEMITONES"):fx?"EFFECT / MIX":"VALUE"):(e.column==0||fx)&&t==1?"LENGTH":fx&&t==2?"RANDOM":fx&&t==3?"LFO":noteParameterName(t-2);
      label(x+16,70,312,name,30,selected?BG:FG);
    }
    std::string value,description;
    if(e.lengthTab()&&e.fxColumn()&&e.eventTab==2){
      auto fx=e.pending.fx[e.column-2];int n=fx.length;
      label(248,20,488,fxName(fx.type),32,FG);
      value=std::to_string(n)+(n==1?" STEP":" STEPS");
      description=ringingEffect(fx.type)?"THEN ITS TAIL FADES OUT":"A NEW EFFECT REPLACES IT";
    }
    else if(e.lengthTab()&&e.column==0){
      int n=e.pending.length;value=std::to_string(n)+(n==1?" STEP":" STEPS");
      description="REACHING THE NEXT NOTE: LEGATO";
    }
    else if(e.lockTab()>=0){
      int p=e.lockTab();auto v=e.pending.locks[p];int shown=v==Inherit?noteParameterDefault(e.project.tracks[e.track],p):v;
      value=v==Inherit?"TRACK":p==NotePan?units::pan(shown):std::to_string(shown)+"%";
      description=v==Inherit?"THE TRACK'S "+(p==NotePan?units::pan(shown):std::to_string(shown)+"%")+" - UP: SET ON THIS STEP":"STEP VALUE - DOWN PAST "+std::string(p==NotePan?units::pan(0):"0%")+": TRACK";
    }
    else if(e.randomTab()){
      auto fx=e.pending.fx[e.column-2];
      label(248,20,488,fxName(fx.type),32,FG);
      value=fx.random?"YES":"NO";
      description=fx.type==FxType::None?"CHOOSE AN EFFECT FIRST":fx.random?"NEW PARAMETERS EACH TIME IT PLAYS":"THE TRACK'S PARAMETERS";
    }
    else if(e.column==0) {value=noteName(e.pending.note);description="UP/DOWN: NOTE";}
    else if(e.column==1) {
      auto slot=effectiveInstrument(e.project.tracks[e.track],e.pending);
      value=std::to_string(slot+1)+" "+instrumentName(trackPatch(e.project,e.track,slot).engine);
      description=e.pending.instrument==NoInstrument?"TRACK DEFAULT / "+std::string(patchFamily(trackPatch(e.project,e.track,slot))):patchFamily(trackPatch(e.project,e.track,slot));
      if(e.pending.instrument!=NoInstrument&&e.pending.variation)description+=" / ROW VARIATION";
    }
    // The tab's value field(s) (a CONDITION tab: the condition alone). The selected field gets a
    // border in the track colour and yellow text on black (no inversion);
    // LEFT / RIGHT select, UP / DOWN change it.
    auto condition=parameterCondition(e.pending,e.column,e.paramTab());
    auto field=[&](int x,int width,int index,const char *name,const std::string &text,int size,bool greyed=false){
      bool selected=e.eventField==index;constexpr uint32_t Yellow=0xffff00,Greyed=0x3a3a3a;
      if(selected){panel.rect(X(x),X(124),X(width),X(144),accent);panel.rect(X(x+5),X(129),X(width-10),X(134),BG);}
      else panel.rect(X(x),X(124),X(width),X(144),greyed?0x121212:0x1a1a1a);
      label(x+16,132,width-32,name,24,selected?Yellow:greyed?Greyed:DIM);
      panel.textFit(X(x+16),X(166),X(width-32),text,X(size),selected?Yellow:greyed?Greyed:FG);
    };
    if(e.column!=0&&e.hasConditionField()){
      // A CONDITION, alone on its tab.
      field(32,704,0,"CONDITION",conditionText(condition),80);
    } else if(e.arpTab()>=0){
      // ARP settings: the tab's four across the panel.
      const auto &m=e.pmod();auto settings=arpTabSettings(e.arpTab());
      const int n=int(settings.size()),width=(712-8*n)/n;
      for(int i=0;i<n;i++)field(32+i*(width+8),width,i,arpSettingName(settings[i]),arpSettingText(settings[i],m.arp[settings[i]]),36);
      static const char *what[ArpSettings]={"NOTES PER NOTE STEP","HOW MANY NOTE STEPS IT PLAYS","OCTAVES IT SPANS","EACH NOTE'S LENGTH",
        "THE NOTE ALONE, OR A TRIAD OF THE SCALE","THE CHANCE EACH NOTE PLAYS","THE CHANCE OF AN OCTAVE JUMP","EVERY SO MANY NOTES, THE LOWEST AN OCTAVE DOWN"};
      int k=e.arpSetting();description=k>=0?what[k]:"";
    } else if(modColumn(e.column)&&e.eventTab==0&&e.pmod().type==ModifierType::Chord){
      // CHORD: TYPE, FORM, DEGREE.
      const auto &m=e.pmod();
      field(32,232,0,"TYPE","CHORD",48);
      field(272,312,1,"FORM",chordFormName(m.form),44);
      field(592,144,2,"DEGREE",chordDegreeName(m.degree),48);
      static const char *what[ChordForms]={"ROOT, THIRD, FIFTH","THE THIRD AT THE BOTTOM","THE FIFTH BELOW THE ROOT","ROOT, FIFTH, THE THIRD AN OCTAVE UP",
        "THE THIRD, THE ROOT AND FIFTH AN OCTAVE UP","THE FIFTH BELOW, THE THIRD, THE ROOT AN OCTAVE UP","THE THIRD REPLACED BY THE SECOND","THE THIRD REPLACED BY THE FOURTH",
        "STACKED FOURTHS","STACKED FIFTHS","ROOT, FIFTH, OCTAVE","THREE NEIGHBOURING NOTES OF THE SCALE","THE ROOT AN OCTAVE DOWN, THE ROOT, THE FIFTH"};
      description=e.eventField==2?(m.degree?std::string("BUILT ON DEGREE ")+chordDegreeName(m.degree)+" FROM THIS ROW'S NOTE":"BUILT ON THIS ROW'S NOTE"):e.eventField==1?what[m.form]:"A TRIAD OF THE SCALE ON THIS ROW'S NOTE";
    } else if(e.shuffleTab()>=0){
      // SHUFFLE depths: the tab's depths across the panel.
      const auto &m=e.pmod();auto depths=shuffleTabDepths(e.shuffleTab());
      const int n=int(depths.size()),width=(712-8*n)/n;
      for(int i=0;i<n;i++){std::string name=shuffleDepthName(depths[i]);auto send=name.find(" SEND");if(send!=std::string::npos)name.erase(send);
        int v=m.depth[depths[i]];field(32+i*(width+8),width,i,name.c_str(),v?std::to_string(v)+"%":"OFF",36);}
      static const char *what[ShuffleDepths]={"STRIKES THE STEP 2 TO 4 TIMES","A SOFT GRACE STRIKE FIRST","LEAVES STEPS SILENT","A NEW NOTE LENGTH",
        "OCTAVE LEAPS AND NOTES OF THE SCALE","A VARIATION OF THE STEP'S SOUND","PANS AROUND THE STEP'S PLACE","ACCENTS ON THE BEAT, SOFTER BETWEEN",
        "DELAY THROWS","REVERB THROWS","ABRASION THROWS","CORROSION THROWS","MODULATION THROWS"};
      int d=e.shuffleDepth();description=d>=0?std::string(what[d])+" - HOW OFTEN, HOW FAR":"";
    } else if(e.targetsTab()){
      // RANDOM TARGETS: three targets.
      static const char *names[ModifierTargets]={"TARGET 1","TARGET 2","TARGET 3"};
      const auto &m=e.pmod();
      for(int i=0;i<ModifierTargets;i++){bool greyed=e.targetGreyed(i);std::string name=randomTargetName(m.targets[i]);auto send=name.find(" SEND");if(send!=std::string::npos)name.erase(send);   // (the banner names the send in full)
        field(32+i*240,232,i,names[i],greyed?"---":name,40,greyed);}
      int chosen=0;for(int i=1;i<ModifierTargets;i++)chosen+=m.targets[i]!=TargetNone;
      int t=m.targets[std::clamp(e.eventField,0,ModifierTargets-1)];
      description=m.targets[0]==TargetAny?"ONE PARAMETER AT RANDOM EACH TIME":
        e.eventField<ModifierTargets&&t==TargetNote?"A NOTE OF THE SCALE AND ROOT NOTE":
        chosen?"EVERY TARGET REDRAWN EACH TIME":"UP/DOWN: ADD MORE TARGETS";
    } else if(e.randomTab()){
      // RANDOM, and how often it redraws: every CYCLE (when the step loads) or every STEP of its LENGTH.
      const auto &fx=e.pending.fx[e.column-2];
      field(32,340,0,"RANDOM",fx.random?"YES":"NO",64);
      field(380,356,1,"EVERY",fx.randomEveryStep?"STEP":"CYCLE",64,!fx.random);
      description=fx.type==FxType::None?"":!fx.random?"THE TRACK'S PARAMETERS":fx.randomEveryStep?"NEW PARAMETERS ON EACH OF ITS "+std::to_string(fx.length)+(fx.length==1?" STEP":" STEPS"):"NEW PARAMETERS EACH TIME THE STEP LOADS";
    } else if(e.lfoTab()){
      // LFO: SHAPE, RATE, DEPTH, TARGETS and the die; beneath, the parameters it moves.
      const auto &fx=e.pending.fx[e.column-2];const auto &l=fx.lfo;const bool off=l.shape==LfoOff;
      const InsertSettings &is=e.project.tracks[e.track].inserts[e.column-2];
      label(248,20,488,fx.type==FxType::None?"":fxName(fx.type),32,FG);
      char hz[16];float f=fxLfoHz(l.rate);std::snprintf(hz,sizeof hz,f<1?"%.2f":f<10?"%.1f":"%.0f",double(f));
      const int eligible=fxLfoEligible(fx.type,is);
      field(32,160,0,"SHAPE",fxLfoShapeName(l.shape),40);
      field(200,136,1,"HZ",hz,44,off);
      field(344,128,2,"DEPTH",std::to_string(l.depth)+"%",40,off);
      field(480,140,3,"TARGETS",l.targets==LfoAllTargets||l.targets>=eligible?"ALL "+std::to_string(eligible):std::to_string(std::max<int>(l.targets,1))+"/"+std::to_string(eligible),40,off);
      field(628,108,4,"","",40);
      // The die: a face of pips, turning with each roll.
      {const bool chosen=e.eventField==4;const uint32_t ink=chosen?0xffff00:FG;const int face=int(e.lfoRolls%6)+1,x0=650,y0=150,sz=64;
       panel.rect(X(x0),X(y0),X(sz),X(sz),ink);panel.rect(X(x0+4),X(y0+4),X(sz-8),X(sz-8),chosen?BG:0x1a1a1a);
       static const int pips[7][6][2]={{},{{1,1}},{{0,0},{2,2}},{{0,0},{1,1},{2,2}},{{0,0},{2,0},{0,2},{2,2}},{{0,0},{2,0},{1,1},{0,2},{2,2}},{{0,0},{2,0},{0,1},{2,1},{0,2},{2,2}}};
       for(int k=0;k<face;k++)panel.rect(X(x0+12+pips[face][k][0]*16),X(y0+12+pips[face][k][1]*16),X(10),X(10),ink);}
      if(fx.type!=FxType::None&&!off){
        std::array<FxLfoTarget,MaxLfoTargets> targets{};const int n=fxLfoTargets(fx.type,is,l,targets);
        for(int k=0;k<n&&k<4;k++)description+=(k?"  ":"")+fxLfoTargetName(fx.type,is,targets[size_t(k)]);
        if(n>4)description+="  +"+std::to_string(n-4);
      }
    } else if(modColumn(e.column)||(e.fxColumn()&&e.eventTab==0)){
      std::string first,second;const char *names[2];
      if(modColumn(e.column)){auto m=e.pmod();names[0]="TYPE";names[1]="SEMITONES";
        const bool shuffleCell=m.type==ModifierType::Shuffle,arpCell=m.type==ModifierType::Arp;if(shuffleCell)names[1]="RECIPE";if(arpCell)names[1]="MODE";
        static const char *types[ModifierTypes]={"EMPTY","OFFSET","TRANSPOSE","RANDOM","SHUFFLE","CHORD","ARP"};
        first=types[int(m.type)];
        second=arpCell?arpModeName(m.arpMode):shuffleCell?shuffleRecipeName(m.recipe):m.type==ModifierType::None||m.type==ModifierType::Random?"---":(m.semitones>0?"+":"")+std::to_string(m.semitones);
        static const char *recipes[ShuffleRecipes]={"A NEW RECIPE EACH TIME IT STARTS","THE STEPS AS WRITTEN, VARIED","LOOPS A FEW STEPS","THE STEPS AT HALF SPEED","THE STEPS AT DOUBLE SPEED",
          "WINDOWS OF STEPS BACKWARDS","THE BEATS SWAPPED","AS WRITTEN, ROLLING RATCHETS","ANOTHER TRACK'S RHYTHM, THIS TRACK'S NOTES"};
        static const char *modes[ArpModes]={"LOW TO HIGH","HIGH TO LOW","UP, THEN DOWN","DOWN, THEN UP","UP, THEN DOWN, ENDS TWICE","ANY NOTE, NEVER TWICE RUNNING",
          "A STEP UP OR DOWN EACH TIME","FROM THE ENDS INWARD","FROM THE MIDDLE OUTWARD","THE TOP NOTE BETWEEN EACH OTHER","THE LOWEST NOTE BETWEEN EACH OTHER","1 3 2 4 3 5 ...","EACH NOTE TWICE"};
        if(arpCell)description=e.eventField==1?std::string(modes[std::min<int>(m.arpMode,ArpModes-1)]):"AN ARPEGGIO FROM HERE - F2: RATE, LENGTH, NOTES";
        else description=m.type==ModifierType::None?"EMPTY CELL":m.type==ModifierType::Offset?"OFFSETS THIS ROW'S NOTE":m.type==ModifierType::Transpose?"TRANSPOSES FROM HERE":m.type==ModifierType::Random?"REDRAWS THIS NOTE - F2: TARGETS":
          e.eventField==1?std::string(recipes[std::min<int>(m.recipe,ShuffleRecipes-1)]):"VARIES FROM HERE TO THE CYCLE'S END - F2: DEPTHS";}
      else {auto fx=e.pending.fx[e.column-2];names[0]="EFFECT";names[1]="DRY/WET";
        first=fx.type==FxType::None?"NONE":fxName(fx.type);second=units::wet(fx.value);
        description=fx.type==FxType::None?"UP/DOWN: CHOOSE AN EFFECT":fx.value==0?"DRY":"";}
      if(modColumn(e.column)){
        // TYPE and its value; OFFSET, TRANSPOSE and ARP add REPEATS.
        const auto &m=e.pmod();
        if(repeatingModifier(m.type)){
          field(32,280,0,names[0],first,56);
          field(320,248,1,names[1],second,m.type==ModifierType::Arp?40:56);
          field(576,160,2,"REPEATS",m.repeats==1?"1":std::to_string(m.repeats),56);
          if(e.eventField==2)description=m.repeats==1?"PLAYS ON ITS CONDITION'S CYCLE":"PLAYS "+std::to_string(m.repeats)+" CYCLES IN A ROW";
        } else {
          field(32,400,0,names[0],first,56);
          field(440,296,1,names[1],second,56,e.fieldGreyed(1));
        }
      } else {
        // EFFECT, DRY/WET and LENGTH: the steps the effect holds its slot.
        const auto &fx=e.pending.fx[e.column-2];
        field(32,320,0,names[0],first,48);
        field(364,196,1,names[1],second,48,e.fieldGreyed(1));
        field(572,164,2,"LENGTH",std::to_string(fx.length),56);
        if(e.eventField==2)description=std::to_string(fx.length)+(fx.length==1?" STEP, ":" STEPS, ")+(ringingEffect(fx.type)?"THEN ITS TAIL FADES OUT":"THEN A NEW EFFECT REPLACES IT");
      }
    } else if(e.column==0){
      field(32,456,0,"VALUE",value,80);
      field(500,236,1,"CONDITION",conditionText(condition),64);
    } else field(32,704,0,"VALUE",value,80);
    if(e.conditionField())description=condition.always()?"EVERY COLUMN CYCLE":"COLUMN CYCLE "+std::to_string(condition.occurrence)+" OF EVERY "+std::to_string(condition.every);
    panel.textFit(padding,X(284),contentWidth,description,X(26),DIM);
    c.blit(panel,(c.w-panel.w)/2,X(220));
  }
  // RECIPE (Shift + Right on INST): ANY, then the instrument's families; the one X draws from is marked.
  if(e.recipeMenu&&e.page==Page::Pattern&&e.project.tracks[e.track].instrument<Instruments){
    const int slot=e.project.tracks[e.track].instrument,engine=trackPatch(e.project,e.track,slot).engine;
    const auto &families=engineFamilies(engine);const auto chosen=e.recipeFamily(e.track,slot);
    const int count=1+int(families.size()),visible=7,first=std::clamp(e.recipeItem-visible/2,0,std::max(0,count-visible));
    const uint32_t frame=trackColor(e.track);
    rect(48,118,928,620,0x101010);rect(48,118,928,6,frame);
    txt(80,138,"RECIPE",40,frame);fit(330,146,620,instrumentName(engine),32,DIM);
    for(int k=first;k<std::min(count,first+visible);k++){
      const int y=204+(k-first)*74;const bool selected=k==e.recipeItem;
      const std::string name=k?families[size_t(k-1)]:"ANY";const bool active=k?name==chosen:chosen.empty();
      if(selected)rect(64,y,896,66,frame);
      if(active)rect(84,y+21,24,24,selected?BG:MINT);
      fit(132,y+12,800,name,40,selected?BG:FG);
    }
    if(count>visible){rect(964,204,4,visible*74,LINE);rect(964,204+first*visible*74/count,4,std::max(8,visible*visible*74/count),frame);}
  }
  volumeOverlay();
}
void writePPM(const Canvas &c, const std::string &path) {
  std::ofstream f(path, std::ios::binary);
  f << "P6\n" << c.w << " " << c.h << "\n255\n";
  for (auto p : c.pixels) {
    f.put((p >> 16) & 255);
    f.put((p >> 8) & 255);
    f.put(p & 255);
  }
}
} // namespace amalthea

namespace amalthea {
void drawDjBadge(Canvas &c,float value,bool locked,const std::string &part) {
  if(value==0&&!locked)return;
  const uint32_t ink=locked?0xffff00:0xffffff, curve=value<0?0x4fc3f7:value>0?0xff7ab6:0x808080;
  const int x=locked?520:640,y=4,w=locked?320:200,h=56;
  c.rect(x,y,w,h,ink);c.rect(x+3,y+3,w-6,h-6,0x101010);
  // the response: a low pass falls at the right, a band rises and falls, a high pass rises at the left
  const float t=std::fabs(value);
  const int cx=x+10,cw=150,cy=y+10,ch=36;
  for(int i=0;i<cw;i+=3){
    const float f=float(i)/float(cw);   // 0 .. 1, low to high frequencies
    float g=1;
    if(value<0){const float edge=1-t*0.9f;g=f<edge?1.f:std::max(0.f,1-(f-edge)*6);}
    else if(value>0){const float lo=t*0.85f,hi=t<0.5f?1-t*0.9f:0.55f+(t-0.5f)*0.9f;
      g=f<lo?std::max(0.f,1-(lo-f)*6):1.f;if(t<0.95f&&f>hi)g*=std::max(0.f,1-(f-hi)*6);}
    const int py=cy+int((1-g)*float(ch-6));
    c.rect(cx+i,py,4,6,curve);
  }
  if(!locked)return;
  // a padlock and the part
  const int lx=x+172,ly=y+12;
  c.rect(lx+4,ly,16,4,ink);c.rect(lx+4,ly,4,14,ink);c.rect(lx+16,ly,4,14,ink);
  c.rect(lx,ly+12,24,20,ink);
  c.textFit(lx+32,y+12,w-(lx+32-x)-8,part,30,ink);
}
}
