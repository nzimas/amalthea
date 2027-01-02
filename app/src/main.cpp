#include "dj_filter.hpp"
#include "audio.hpp"
#include "audio_door.hpp"
#include "attic_gong.hpp"
#include "attic_recipes.hpp"
#include "corpus.hpp"
#include "kept_canvas.hpp"
#include "morphine.hpp"
#include "fx_audio.hpp"
#include "lifeblood.hpp"
#include "usb_audio_out.hpp"
#include "i2c_guard.hpp"
#include "core.hpp"
#include "sessions.hpp"
#include "ui.hpp"
#include "studio.hpp"
#include "studio_recorder.hpp"
#include "bluetooth.hpp"
#include "wifi.hpp"
#include "updater.hpp"
#include "harvester.hpp"
#include "harvest_dsp.hpp"
#include "granola.hpp"
#include "granola_dsp.hpp"
#include "granola_ballsy.hpp"
#include "drumatic.hpp"
#include "drumatic_dsp.hpp"
#include "arsonist.hpp"
#include "arsonist_dsp.hpp"
#include "attic.hpp"
#include "attic_dsp.hpp"
#include "attic_perf.hpp"
#include "attic_recipes.hpp"
#include "plexus.hpp"
#include "plexus_dsp.hpp"
#include "universe.hpp"
#include "universe_dsp.hpp"
#include "vault.hpp"
#include "vault_dsp.hpp"
#include "fireflies.hpp"
#include "fireflies_dsp.hpp"
#include "seance.hpp"
#include "seance_dsp.hpp"
#include "seance_harvest.hpp"
#include "orchestra.hpp"
#include "orchestra_dsp.hpp"
#include "parliament.hpp"
#include "parliament_dsp.hpp"
#include "outbox.hpp"
#include "speakers.hpp"
#include "harvest_net.hpp"
#include <ctime>
#include <SDL.h>
#include <algorithm>
#include <cctype>
#include <deque>
#include <chrono>
#include <random>
#include <cmath>
#include <csignal>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <functional>
#ifdef __GLIBC__
#include <malloc.h>
#endif
#include <map>
#include <optional>
#include <sstream>
#include <thread>
#ifdef AMALTHEA_BRICK
#include <alsa/asoundlib.h>
#include <fcntl.h>
#include <linux/fb.h>
#include <linux/input.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <spawn.h>
extern char **environ;
#include <unistd.h>
#endif
using namespace amalthea;
static volatile sig_atomic_t running = 1;
static void stop(int) { running = 0; }
// (The TRACKER with LIFEBLOOD on runs the network itself: it comes before the FX appliance.)
struct AudioRouter {Audio&tracker;FxAudio&fx;StudioPlayer&player;GranolaAudio&granola;DrumaticAudio&drumatic;ArsonistAudio&arsonist;OrchestraAudio&orchestra;ParliamentAudio&parliament;AtticAudio&attic;PlexusAudio&plexus;UniverseAudio&universe;VaultAudio&vault;FirefliesAudio&fireflies;SeanceAudio&seance;void render(float*out,int n){AudioDoor::Pass pass(audioDoor());if(player.active())player.render(out,n);else if(!pass.open)std::fill(out,out+n*2,0.f);else if(orchestra.active())orchestra.render(out,n);else if(parliament.active())parliament.render(out,n);else if(granola.active())granola.render(out,n);else if(drumatic.active())drumatic.render(out,n);else if(arsonist.active()){for(int at=0;at<n;at+=256)arsonist.render(out+at*2,std::min(256,n-at));}else if(attic.active())attic.render(out,n);else if(plexus.active())plexus.render(out,n);else if(universe.active())universe.render(out,n);else if(vault.active())vault.render(out,n);else if(fireflies.active())fireflies.render(out,n);else if(seance.active())seance.render(out,n);else if(tracker.lifebloodOn())tracker.render(out,n);else if(fx.active())fx.render(out,n);else tracker.render(out,n);}};
static void callback(void *p, Uint8 *stream, int len) {static_cast<AudioRouter*>(p)->render(reinterpret_cast<float*>(stream),len/8);}
struct Button {
  int x, y, w, h;
  const char *label;
  Action action;
};
static std::vector<Button> buttons(int w, int h) {
  std::vector<Button> result = {
      {w + 76, 40, 78, 42, "UP", Action::Up},
      {w + 8, 90, 78, 42, "LEFT", Action::Left},
      {w + 148, 90, 78, 42, "RIGHT", Action::Right},
      {w + 76, 140, 78, 42, "DOWN", Action::Down},
      {w + 76, 210, 78, 42, "X", Action::RandomizeColumn},
      {w + 8, 260, 78, 42, "Y", Action::Master},
      {w + 148, 260, 78, 42, "A", Action::ColumnSettings},
      {w + 76, 310, 78, 42, "B", Action::TrackSettings},
      {w + 8, 385, 100, 42, "SHIFT", Action::ShiftDown},
      {w + 126, 385, 100, 42, "FUNC", Action::Shift2Down},
      {w + 8, 440, 100, 42, "F1", Action::PrevTrack},
      {w + 126, 440, 100, 42, "F2", Action::NextTrack},
      {w + 8, 495, 100, 42, "DASH", Action::Dashboard},
      {w + 126, 495, 100, 42, "HOME", Action::Home},
      {w + 8, 550, 100, 42, "PLAY", Action::Play},
      {w + 126, 550, 100, 42, "ENTER", Action::Enter},
      {w + 8, 605, 218, 40, "PATTERNS", Action::Session}};
  for (auto &b : result) {
    b.y = b.y * h / 768;
    b.h = b.h * h / 768;
  }
  return result;
}
static std::optional<Action> key(SDL_Keycode k) {
  switch (k) {
  case SDLK_LSHIFT:
    return Action::ShiftDown;
  case SDLK_RSHIFT:
    return Action::Shift2Down;
  case SDLK_UP:
    return Action::Up;
  case SDLK_DOWN:
    return Action::Down;
  case SDLK_LEFT:
    return Action::Left;
  case SDLK_RIGHT:
    return Action::Right;
  case SDLK_RETURN:
    return Action::Enter;
  case SDLK_HOME:
    return Action::Home;
  case SDLK_ESCAPE:
    return Action::Cancel;
  case SDLK_a:
    return Action::ColumnSettings;
  case SDLK_x:
    return Action::RandomizeColumn;
  case SDLK_b:
    return Action::TrackSettings;
  case SDLK_y:
    return Action::Master;
  case SDLK_SPACE:
    return Action::Play;
  case SDLK_p:
    return Action::Session;
  case SDLK_q:
    return Action::PrevTrack;
  case SDLK_e:
    return Action::NextTrack;
  case SDLK_m:
    return Action::Mixer;
  case SDLK_TAB:
    return Action::Dashboard;
  case SDLK_BACKQUOTE:
    return Action::Back;
  case SDLK_z:
    return Action::Undo;
  case SDLK_r:
    return Action::Redo;
  case SDLK_s:
    return Action::Save;
  case SDLK_l:
    return Action::Load;
  case SDLK_BACKSPACE:
    return Action::Clear;
  case SDLK_c:
    return Action::Copy;
  case SDLK_v:
    return Action::Paste;
  case SDLK_EQUALS:
    return Action::TempoUp;
  case SDLK_MINUS:
    return Action::TempoDown;
  default:
    return {};
  }
}
#ifdef AMALTHEA_BRICK
struct Brick {
  // The F1 / F2 keys' LEDs (the TrimUI LED animation driver). TRACKER: both dimly lit in a
  // cool tone (they move between tracks); GRANOLA's LIFEBLOOD field: F1 amber (it returns to the track), F2 a dim
  // white (build 157); elsewhere (the other appliances, the appliance menu): off.
  // (build 166) SHIFT and FUNC held where undo works: both lit green (F1 UNDO, F2 REDO).
  enum class Keys { Off, Tracker, Back, Undo, Universe };
  static void writeLed(const char*name,const char*value){FILE*f=fopen((std::string("/sys/class/led_anim/")+name).c_str(),"w");if(f){fputs(value,f);fclose(f);}}
  // Off is black, lit as any colour: effect 0 only stops the driver's animation, and the key keeps its last colour
  // (the Brick Pro: UNDO's green stayed when SHIFT and FUNC were let go).
  static void led(const char*key,const char*rgb){
    std::string k(key);
    if(!rgb)rgb="000000 ";
    writeLed(("effect_rgb_hex_"+k).c_str(),rgb);writeLed(("effect_cycles_"+k).c_str(),"-1");writeLed(("effect_"+k).c_str(),"4");
  }
  Keys keys=Keys::Off;bool keysSet=false;
  void lightKeys(Keys k){
    if(keysSet&&k==keys)return;
    keys=k;keysSet=true;
    if(k==Keys::Tracker){led("f1","1E4A6E ");led("f2","1E4A6E ");}
    else if(k==Keys::Back){led("f1","E06A0A ");led("f2","141414 ");}
    else if(k==Keys::Universe){led("f1","0C3C36 ");led("f2","0C3C36 ");}   // (UNIVERSE: undo and redo, dim)
    else if(k==Keys::Undo){led("f1","28E070 ");led("f2","28E070 ");}
    else {led("f1",nullptr);led("f2",nullptr);}
  }
  int fb = -1, input = -1, disp = -1, previousBrightness = -1;
  uint8_t *memory = nullptr;
  fb_fix_screeninfo fix{};
  fb_var_screeninfo var{};
  snd_pcm_t *pcm = nullptr;
  snd_ctl_t *control = nullptr;
  int volumeInput=-1, powerInput=-1, previousHeadphone=-1;
  long mixerValue(const char *name,long value=-1) {
    if(!control) return -1;
    snd_ctl_elem_value_t *v; snd_ctl_elem_value_alloca(&v);
    snd_ctl_elem_value_set_interface(v,SND_CTL_ELEM_IFACE_MIXER);
    snd_ctl_elem_value_set_name(v,name);
    if(value>=0) { snd_ctl_elem_value_set_integer(v,0,value); if(snd_ctl_elem_write(control,v)<0)return -1; }
    if(snd_ctl_elem_read(control,v)<0)return -1;
    return snd_ctl_elem_value_get_integer(v,0);
  }
  int volumePercent() {
    long raw=mixerValue("digital volume");
    if(raw<0)return -1;
    if(raw>=63)return 0;
    return std::clamp(int(std::lround((38-raw)*20./38))*5,0,100);
  }
  std::atomic<bool> audioRun{true};
  std::atomic<uint64_t> maxRenderUs{0};
  // Shared USB audio output: every appliance renders through this thread.
  UsbAudioOut usbOut;
  // OUTBOX 8 (docs/OUTBOX8.md): eight outputs while one is connected. GRANOLA routes its tracks,
  // returns and mix there; any other appliance's mix plays on OUT 1-2.
  OutboxOut outbox;
  StudioPlayer *player=nullptr;   // STUDIO TAKES audition: plays instead of the appliances
  GranolaAudio *granola=nullptr;  // GRANOLA: plays instead of the tracker while it is open
  DrumaticAudio *drumatic=nullptr;   // DRUMATIC, likewise
  ArsonistAudio *arsonist=nullptr;   // ARSONIST, likewise
  OrchestraAudio *orchestra=nullptr;     // ORCHESTRA: first (it plays what PARLIAMENT hosts)
  ParliamentAudio *parliament=nullptr;   // PARLIAMENT: before them all (it plays them)
  AtticAudio *attic=nullptr;   // ATTIC: its eight channels go to an OUTBOX 8 as they are
  UniverseAudio *universe=nullptr;
  VaultAudio *vault=nullptr;
  FirefliesAudio *fireflies=nullptr;
  SeanceAudio *seance=nullptr;
  PlexusAudio *plexus=nullptr;   // PLEXUS: the loop and what is played into it
  std::thread thread;
  static constexpr const char *governorPath="/sys/devices/system/cpu/cpu0/cpufreq/scaling_governor";
  std::string previousGovernor;
  bool governorChanged=false;
  ~Brick() {
    if(keysSet&&keys!=Keys::Off)lightKeys(Keys::Off);
    if(control) {
      if(previousHeadphone>=0)mixerValue("Headphone Volume",previousHeadphone);
      snd_ctl_close(control);
    }
    if(volumeInput>=0)close(volumeInput);
    if(powerInput>=0){ioctl(powerInput,EVIOCGRAB,0);close(powerInput);}
    if (disp >= 0) {
      if (previousBrightness >= 0) {
        unsigned long args[4] = {0, (unsigned long)previousBrightness, 0, 0};
        ioctl(disp, 0x102, args);
      }
      close(disp);
    }
    audioRun = false;
    if (thread.joinable())
      thread.join();
    if(governorChanged) {
      std::ofstream policy(governorPath);
      policy << previousGovernor;
    }
    if (pcm)
      snd_pcm_close(pcm);
    if (memory)
      munmap(memory, fix.smem_len);
    if (fb >= 0)
      close(fb);
    if (input >= 0)
      close(input);
  }
  // SCREEN OFF (device settings): the backlight and the panel go dark; waking restores the brightness.
  bool dark=false;
  void setDark(bool off,int brightness){
    if(off==dark)return;dark=off;unsigned long args[4]{};
    if(off){if(disp>=0)ioctl(disp,0x105,args);if(fb>=0)ioctl(fb,FBIOBLANK,FB_BLANK_POWERDOWN);}   // DISP_LCD_BACKLIGHT_DISABLE
    else{if(fb>=0)ioctl(fb,FBIOBLANK,FB_BLANK_UNBLANK);if(disp>=0)ioctl(disp,0x104,args);setBrightnessPercent(brightness);}
  }
  bool setBrightnessPercent(int percent){
    if(disp<0)return false;unsigned long args[4]{};args[1]=4+172*std::clamp(percent,0,100)/100;return ioctl(disp,0x102,args)>=0;
  }
  bool init(Audio &audio, FxAudio &effects, int brightness) {
    // Short bursts of synthesis must not wait for the ondemand frequency ramp.
    // This uses the stock maximum and keeps the kernel's thermal limits active.
    std::ifstream(governorPath) >> previousGovernor;
    if(!previousGovernor.empty()) {
      std::ofstream policy(governorPath);
      policy << "performance";policy.flush();governorChanged=bool(policy);
      fprintf(stderr,"CPU governor: %s -> %s\n",previousGovernor.c_str(),governorChanged?"performance":"unchanged");
    }
    fb = open("/dev/fb0", O_RDWR);
    if (fb < 0 || ioctl(fb, FBIOGET_FSCREENINFO, &fix) ||
        ioctl(fb, FBIOGET_VSCREENINFO, &var))
      return false;
    if (var.xres != 1024 || var.yres != 768 || var.bits_per_pixel != 32 ||
        var.red.offset != 16 || var.green.offset != 8 || var.blue.offset != 0)
      return false;
    memory = (uint8_t *)mmap(nullptr, fix.smem_len, PROT_READ | PROT_WRITE,
                             MAP_SHARED, fb, 0);
    if (memory == MAP_FAILED) {
      memory = nullptr;
      return false;
    }
    disp = open("/dev/disp", O_RDWR);
    // The panel may be off: an app ended while SCREEN OFF had it dark (an install, a crash) leaves it so, and this one
    // would believe it lit and never wake it.
    ioctl(fb, FBIOBLANK, FB_BLANK_UNBLANK);
    if (disp >= 0) { unsigned long lit[4]{}; ioctl(disp, 0x104, lit); }   // DISP_LCD_BACKLIGHT_ENABLE
    if (disp >= 0) {
      unsigned long args[4]{};
      previousBrightness = ioctl(disp, 0x103, args);
      if (previousBrightness >= 0) {
        args[1] = (std::clamp(brightness, 0, 100) * 172) / 100 + 4;
        int result = ioctl(disp, 0x102, args);
        fprintf(stderr, "brightness: previous=%d requested=%lu result=%d\n",
                previousBrightness, args[1], result);
      }
    }
    // Own only the power-key device. Vendor volume/charging/input services keep running.
    powerInput=open("/dev/input/event1",O_RDONLY|O_NONBLOCK);
    char powerName[128]{};
    if(powerInput<0 || ioctl(powerInput,EVIOCGNAME(sizeof powerName),powerName)<0 ||
       !strstr(powerName,"pek") || ioctl(powerInput,EVIOCGRAB,1)<0) {
      fprintf(stderr,"Cannot claim power key; leaving stock power behavior active\n");
      if(powerInput>=0)close(powerInput);powerInput=-1;
    } else fprintf(stderr,"Power key claimed: %s\n",powerName);
    input = open("/dev/input/event3", O_RDONLY | O_NONBLOCK);
    if (input < 0)
      return false;
    volumeInput=open("/dev/input/event0",O_RDONLY|O_NONBLOCK);
    if(snd_ctl_open(&control,"hw:0",0)>=0) {
      previousHeadphone=mixerValue("Headphone Volume");
      // The A133 codec's headphone control is attenuation: raw0 is loudest.
      // The stock driver's ascending dB TLV is misleading; do not use raw7.
      mixerValue("Headphone Volume",0);
      fprintf(stderr,"headphone attenuation: %d -> 0 (maximum output)\n",previousHeadphone);
    }
    int err = snd_pcm_open(&pcm, "hw:0,0", SND_PCM_STREAM_PLAYBACK, 0);
    if (err < 0) {
      fprintf(stderr, "ALSA open: %s\n", snd_strerror(err));
      return false;
    }
    err = snd_pcm_set_params(pcm, SND_PCM_FORMAT_S16_LE,
                             SND_PCM_ACCESS_RW_INTERLEAVED, 2, 44100, 0, 80000);
    if (err < 0) {
      fprintf(stderr, "ALSA setup: %s\n", snd_strerror(err));
      return false;
    }
    thread = std::thread([&audio, &effects, this]() {
      float data[256 * 2], out8[256 * OutboxOutputs], btLanes[256 * 2 * SpeakerBluetooth];
      static float chans[256 * SpeakerChannels];
      // ALIGN: the wired outputs (the Brick's two, the OUTBOX's eight) held back to meet Bluetooth
      constexpr int AlignWires = 10, AlignRing = 32768;   // (0.74 s: more than ALIGN's 500 ms)
      static std::vector<float> alignRing(size_t(AlignRing) * AlignWires, 0.f);uint32_t alignAt = 0;
      float wires[256 * AlignWires];
      int16_t pcmData[256 * 2];
      float speakerGain = 1.f;
      std::array<float, SpeakerOutputs> peaks{};
      sched_param param{};
      param.sched_priority = 12;
      int rt = pthread_setschedparam(pthread_self(), SCHED_FIFO, &param);
      fprintf(stderr, "audio realtime scheduling: %s\n",
              rt ? "unavailable" : "enabled");
      while (audioRun) {
        bool fxMode=effects.active();
        AudioDoor::Pass pass(audioDoor());   // (the home screen: the engines are let go, or being made)
        auto renderStart=std::chrono::steady_clock::now();
        const SpeakerRoute route=speakerNow();
        const bool outboxOn=outbox.present();bool routed=false;
        // SPEAKERS: an appliance plays onto the channels (chans, SpeakerChannels a frame) when its tracks go beyond
        // 1-2 (routed); else its stereo mix is channels 1 and 2.
        float *ch=chans;
        static_assert(SpeakerBluetooth==BluetoothSpeakers,"a speaker's two lanes each");
        if(player&&player->active())player->render(data,256);else if(!pass.open)std::fill(data,data+512,0.f);else if(orchestra&&orchestra->active())routed=orchestra->render(data,256,ch);else if(parliament&&parliament->active())routed=parliament->render(data,256,ch);else if(granola&&granola->active())routed=granola->render(data,256,ch);else if(drumatic&&drumatic->active())routed=drumatic->render(data,256,ch);else if(arsonist&&arsonist->active())routed=arsonist->render(data,256,ch);else if(attic&&attic->active())routed=attic->render(data,256,ch);else if(plexus&&plexus->active())routed=plexus->render(data,256,ch);else if(universe&&universe->active())routed=universe->render(data,256,ch);else if(vault&&vault->active())routed=vault->render(data,256,ch);else if(fireflies&&fireflies->active())routed=fireflies->render(data,256,ch);else if(seance&&seance->active())routed=seance->render(data,256,ch);else if(audio.lifebloodOn())routed=audio.render(data,256,ch);else if(effects.active())effects.render(data,256);else routed=audio.render(data,256,ch);
        // The Brick Pro's DJ filter, unlocked: on the whole output (and on each channel when the appliance
        // plays onto them). Locked to a part, it works inside the appliance; here it eases back to neutral.
        {static DjFilter djMix,djChans;auto &dj=djFilter();const float v=dj.locked()?0.f:dj.value.load(std::memory_order_relaxed);
         djMix.process(data,256,2,v);if(routed)djChans.process(chans,256,SpeakerChannels,v);}
        if(!routed){std::fill(chans,chans+256*SpeakerChannels,0.f);for(int i=0;i<256;i++){chans[i*SpeakerChannels]=data[i*2];chans[i*SpeakerChannels+1]=data[i*2+1];}}
        // Each output its channel: the wired ones (through ALIGN's wait), the Bluetooth speakers' lanes.
        auto at=[&](int frame,int8_t c){return c>=0?chans[frame*SpeakerChannels+c]:0.f;};
        for(int i=0;i<256;i++){
          float *w=wires+i*AlignWires;
          w[0]=at(i,route.brick[0]);w[1]=at(i,route.brick[1]);
          for(int o=0;o<8;o++)w[2+o]=at(i,route.outbox[size_t(o)]);
          for(int k=0;k<2*SpeakerBluetooth;k++)btLanes[i*2*SpeakerBluetooth+k]=at(i,route.bt[size_t(k)]);
        }
        if(route.alignFrames>0){
          const uint32_t back=uint32_t(std::min(route.alignFrames,AlignRing-256));
          for(int i=0;i<256;i++){
            float *w=wires+i*AlignWires,*in=alignRing.data()+size_t((alignAt+uint32_t(i))&(AlignRing-1))*AlignWires;
            std::copy(w,w+AlignWires,in);
            const float *out=alignRing.data()+size_t((alignAt+uint32_t(i)-back)&(AlignRing-1))*AlignWires;
            std::copy(out,out+AlignWires,w);
          }
          alignAt+=256;
        }
        // the levels, for the SPEAKERS tab
        for(int i=0;i<256;i++){
          for(int k=0;k<AlignWires;k++)peaks[size_t(k)]=std::max(peaks[size_t(k)],std::fabs(wires[i*AlignWires+k]));
          for(int k=0;k<2*SpeakerBluetooth;k++)peaks[size_t(AlignWires+k)]=std::max(peaks[size_t(AlignWires+k)],std::fabs(btLanes[i*2*SpeakerBluetooth+k]));
        }
        for(int k=0;k<SpeakerOutputs;k++){auto &m=speakerMeters()[size_t(k)];m.store(std::max(peaks[size_t(k)],m.load(std::memory_order_relaxed)*.9f),std::memory_order_relaxed);peaks[size_t(k)]=0;}
        if(outboxOn){
          for(int i=0;i<256;i++)for(int o=0;o<OutboxOutputs;o++)out8[i*OutboxOutputs+o]=wires[i*AlignWires+2+o];
          outbox.push(out8,256);
        }
        auto renderUs=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-renderStart).count();
        maxRenderUs.store(std::max(maxRenderUs.load(),uint64_t(renderUs)));
        if(fxMode)audio.stats.fxRenderMaxUs.store(std::max(audio.stats.fxRenderMaxUs.load(),uint64_t(renderUs)));
        // Stereo mix to USB (pre codec volume, like a line output). Never blocks.
        usbOut.push(data,256);
        bluetoothAudio().push(data,256,btLanes,2*SpeakerBluetooth);   // each speaker its channels, while one plays
        // The Brick's codec plays its first channel on the jack's right side: the frames go
        // to it with left and right exchanged, so the jack matches the mix (and USB out).
        // The Brick's own output goes quiet (faded over a block) while a Bluetooth speaker plays its channels unaligned.
        const float spkTo = route.brickQuiet && bluetoothAudio().taking() ? 0.f : 1.f, spkStep = (spkTo - speakerGain) / 256.f;
        for (int i = 0; i < 256; i++) {
          speakerGain += spkStep;
          pcmData[2 * i] = int16_t(std::clamp(wires[i * AlignWires + 1] * speakerGain, -1.f, 1.f) * 32767);
          pcmData[2 * i + 1] = int16_t(std::clamp(wires[i * AlignWires] * speakerGain, -1.f, 1.f) * 32767);
        }
        speakerGain = spkTo;
        int pos = 0;
        while (pos < 256 && audioRun) {
          auto n = snd_pcm_writei(pcm, pcmData + pos * 2, 256 - pos);
          if (n < 0) {
            audio.stats.overruns.fetch_add(1);
            if (snd_pcm_recover(pcm, int(n), 1) < 0) {
              audioRun = false;
              running = 0;
              break;
            }
          } else
            pos += n;
        }
      }
      snd_pcm_drop(pcm);
    });
    return true;
  }
  void present(const Canvas &c) {
    if (ioctl(fb, FBIOGET_VSCREENINFO, &var))
      return;
    size_t off = size_t(var.yoffset) * fix.line_length + var.xoffset * 4;
    if (off + size_t(c.h - 1) * fix.line_length + c.w * 4 > fix.smem_len)
      return;
    // Use ordered 32-bit pixel stores for this device-memory mapping, and flush
    // the completed frame even when playback is idle.
    for (int y = 0; y < c.h; y++) {
      volatile uint32_t *destination=reinterpret_cast<volatile uint32_t *>(memory+off+y*fix.line_length);
      const uint32_t *source=c.pixels.data()+y*c.w;
      for(int x=0;x<c.w;x++)destination[x]=source[x];
    }
    std::atomic_thread_fence(std::memory_order_seq_cst);
    size_t first=off & ~size_t(4095),end=(off+size_t(c.h)*fix.line_length+4095)&~size_t(4095);
    msync(memory+first,end-first,MS_SYNC);
  }
};
#endif
// The board: the Brick Pro (TG4040) has the Brick's guts plus two sticks; its hardware serial names it.
static bool brickPro() {
  static const bool pro = [] {
    std::ifstream f("/proc/cpuinfo"); std::string line;
    while (std::getline(f, line)) if (line.find("TG4040") != std::string::npos) return true;
    return false;
  }();
  return pro;
}

// The Brick Pro's DJ filter: where its click locks it. The appliance shown and its part chosen: a TRACKER or
// GRANOLA track, an ARSONIST member, an ATTIC module, a PARLIAMENT seat (the one open, else the one chosen).
// Anything else has no parts to lock to (Mix): the filter stays on the whole output.
struct DjLock { DjTarget target = DjTarget::Mix; int part = -1; std::string name; };
static DjLock djLockHere(const Editor &e) {
  auto in = [&](Page a, Page b) { return int(e.page) >= int(a) && int(e.page) <= int(b); };
  if (e.inOrchestra() && e.orchestra) {
    const int seat = e.orchestra->focus >= 0 ? e.orchestra->focus : e.orchestra->selected;
    return {DjTarget::Orchestra, seat, "SEAT " + std::to_string(seat + 1)};
  }
  if (e.inParliament() && e.parliament) {
    const int seat = e.parliament->focus >= 0 ? e.parliament->focus : e.parliament->selected;
    return {DjTarget::Parliament, seat, "SEAT " + std::to_string(seat + 1)};
  }
  if (in(Page::GranolaTrack, Page::GranolaMixer) && e.granola) return {DjTarget::Granola, e.granola->selected, "TRACK " + std::to_string(e.granola->selected + 1)};
  if (in(Page::ArsonistBand, Page::ArsonistLfo) && e.arsonist) return {DjTarget::Arsonist, e.arsonist->selected, "TRACK " + std::to_string(e.arsonist->selected + 1)};
  if (in(Page::AtticChain, Page::AtticSettings) && e.attic) {
    const int k = e.attic->selected;
    std::string name = "MODULE " + std::to_string(k + 1);
    if (k >= 0 && k < int(e.attic->patch.chain.size())) name = std::to_string(k + 1) + " " + atticKindName(e.attic->patch.chain[size_t(k)].kind);
    return {DjTarget::Attic, k, name};
  }
  switch (e.page) {
    case Page::Pattern: case Page::Track: case Page::Column: case Page::Macro: case Page::Mixer: case Page::Master:
      return {DjTarget::Tracker, e.track, "TRACK " + std::to_string(e.track + 1)};
    default: return {};
  }
}

// The card's samples as GRANOLA's picker shelves them (ATTIC's LOAD too): a shelf for each folder under AMALTHEA/SAMPLES
// that holds samples and for each folder within it, the loose files last.
static std::vector<GranolaShelf> cardShelves(const std::string&card){
  std::vector<GranolaShelf> out;
  namespace fs=std::filesystem;std::error_code ec;
  // The HARVESTER's older samples into their characters' folders first (as its LIBRARY does), so the
  // folders here are the HARVESTER's whether or not it was opened since.
  harvestSortArchive(card);
  fs::path root=fs::path(card)/"AMALTHEA"/"SAMPLES";
  auto wav=[](const fs::path&p){auto e=p.extension().string();for(auto&ch:e)ch=char(std::toupper((unsigned char)ch));return e==".WAV";};
  auto upper=[](std::string n){for(auto&ch:n)ch=char(std::toupper((unsigned char)ch));return n;};
  // A shelf for each folder that holds samples: the folder's own loose files under its name, then a
  // shelf for each folder within (the HARVESTER's characters and topics), named for it.
  auto shelfOf=[&](const fs::path&dir,const std::string&name){
    std::map<std::string,GranolaShelf> inner;GranolaShelf own;own.name=name;own.group=name;
    for(fs::recursive_directory_iterator it(dir,fs::directory_options::skip_permission_denied,ec),end;it!=end&&!ec;it.increment(ec)){
      const auto file=it->path().filename().string();
      if(it->is_directory(ec)&&file[0]=='.'){it.disable_recursion_pending();continue;}
      if(!it->is_regular_file(ec)||!wav(it->path())||file[0]=='.')continue;
      GranolaEntry entry{it->path().string(),upper(it->path().stem().string())};
      const auto parent=it->path().parent_path();
      if(parent==dir){own.entries.push_back(entry);continue;}
      auto rel=parent.lexically_relative(dir).generic_string();
      auto&shelf=inner[rel];if(shelf.name.empty()){shelf.name=upper(rel);shelf.group=name;}
      shelf.entries.push_back(entry);
    }
    auto byName=[](const GranolaEntry&a,const GranolaEntry&b){return a.name<b.name;};
    std::sort(own.entries.begin(),own.entries.end(),byName);
    if(!own.entries.empty())out.push_back(std::move(own));
    for(auto&[rel,shelf]:inner){std::sort(shelf.entries.begin(),shelf.entries.end(),byName);out.push_back(std::move(shelf));}
  };
  std::vector<fs::path> dirs;GranolaShelf loose;loose.name=loose.group="SAMPLES";
  for(fs::directory_iterator it(root,ec),end;it!=end&&!ec;it.increment(ec)){
    if(it->is_directory(ec))dirs.push_back(it->path());
    else if(it->is_regular_file(ec)&&wav(it->path()))loose.entries.push_back({it->path().string(),upper(it->path().stem().string())});
  }
  std::sort(dirs.begin(),dirs.end());
  for(auto&d:dirs)shelfOf(d,upper(d.filename().string()));
  std::sort(loose.entries.begin(),loose.entries.end(),[](const GranolaEntry&a,const GranolaEntry&b){return a.name<b.name;});
  if(!loose.entries.empty())out.push_back(std::move(loose));
  return out;
}

int main(int argc, char **argv) {
  std::string screenshot, render, projectPath = "session.amalthea";
#ifndef AMALTHEA_BRICK
  if (const char *userHome = getenv("HOME")) {
    std::filesystem::path dir = std::filesystem::path(userHome) /
                                "Library/Application Support/Amalthea";
    std::filesystem::create_directories(dir);
    projectPath = (dir / "session.amalthea").string();
  }
#endif
  int w = 1024, h = 768, seconds = 0, rows = 16, brightness = 10;
  bool headless = false, help = false, autoplay = false, stress = false, recall = false;
  size_t budget = 128;
  for (int i = 1; i < argc; i++) {
    std::string a = argv[i];
    auto val = [&]() {
      if (i + 1 >= argc) {
        fprintf(stderr, "Missing value for %s\n", a.c_str());
        exit(2);
      }
      return std::string(argv[++i]);
    };
    if (a == "--load")
      recall = true;
    else if (a == "--screenshot")
      screenshot = val();
    else if (a == "--render")
      render = val();
    else if (a == "--project")
      projectPath = val();
    else if (a == "--rg35xx") {
      w = 640;
      h = 480;
    } else if (a == "--brightness")
      brightness = std::stoi(val());
    else if (a == "--rows")
      rows = std::stoi(val());
    else if (a == "--seconds")
      seconds = std::stoi(val());
    else if (a == "--voices")
      budget = std::stoul(val());
    else if (a == "--stress")
      stress = true;
    else if (a == "--headless")
      headless = true;
    else if (a == "--play")
      autoplay = true;
    else {
      fprintf(stderr, "Unknown option: %s\n", a.c_str());
      return 2;
    }
  }
  if (rows != 8 && rows != 16) {
    fprintf(stderr, "--rows must be 8 or 16\n");
    return 2;
  }
  signal(SIGINT, stop);
  signal(SIGTERM, stop);
  Editor editor;
  editor.project = stress ? demoProject() : blankProject();
  if(!stress){
    // Each boot draws from fresh entropy: generators no longer replay the same
    // sequence, and the blank session's instruments start on drawn patches.
    std::random_device device;
    editor.entropy=device()^uint32_t(std::chrono::steady_clock::now().time_since_epoch().count());
    if(!editor.entropy)editor.entropy=0x6d2b79f5u;
    editor.project.seed^=randomNext(editor.entropy);if(!editor.project.seed)editor.project.seed=1;
    editor.randomizeBlankPatches();
  }
  editor.status="BLANK SESSION - HOLD SESSION TO SAVE";
  editor.visibleRows = rows;
  const auto devicePath=(std::filesystem::path(projectPath).parent_path()/"device-settings.amalthea").string();
  std::string err;
  editor.device.brightness=std::clamp(brightness*10,0,100);
  if(std::filesystem::exists(devicePath))loadDeviceSettings(editor.device,devicePath,err);
  if (recall && std::ifstream(projectPath).good()) {
    if (!loadProject(editor.project, projectPath, err))
      editor.status = err + " - ORIGINAL PRESERVED";
    else
      editor.status = "SESSION LOADED";
        editor.dirty=false;
  }
  if (stress)
    for (auto &t : editor.project.tracks)
      t.mute = false;
  // STUDIO: declared before the audio, so they outlive the audio thread.
  StudioRecorder recorder;StudioPlayer player;GranolaAudio granola;DrumaticAudio drumatic;ArsonistAudio arsonist;AtticAudio attic;AtticRackAudio atticRack;PlexusAudio plexus;PlexusRackAudio plexusRack;UniverseAudio universe;UniverseRackAudio universeRack;VaultAudio vault;VaultRackAudio vaultRack;FirefliesAudio fireflies;FirefliesRackAudio firefliesRack;SeanceAudio seance;SeanceRackAudio seanceRack;
  Audio audio(budget);FxAudio effects(audio.stats);ParliamentAudio parliament(audio,drumatic,granola,arsonist,&atticRack,&plexusRack,&universeRack,&vaultRack,&firefliesRack,&seanceRack);OrchestraAudio orchestra(parliament);AudioRouter router{audio,effects,player,granola,drumatic,arsonist,orchestra,parliament,attic,plexus,universe,vault,fireflies,seance};
  audio.setRecorder(&recorder);effects.setRecorder(&recorder);granola.setRecorder(&recorder);drumatic.setRecorder(&recorder);arsonist.setRecorder(&recorder);parliament.setRecorder(&recorder);orchestra.setRecorder(&recorder);attic.setRecorder(&recorder);plexus.setRecorder(&recorder);universe.setRecorder(&recorder);vault.setRecorder(&recorder);fireflies.setRecorder(&recorder);seance.setRecorder(&recorder);
  plexus.setInput(&effects);   // (PLEXUS hears what is plugged into the USB port)
  // Bluetooth MIDI: the radio's thread and the audio meet in the port.
  MidiPort midiPort;audio.setMidi(&midiPort);plexus.setMidiPort(&midiPort);vault.setMidiPort(&midiPort);vaultRack.setMidiPort(&midiPort);fireflies.setMidiPort(&midiPort);
  UsbMidi usbMidi(midiPort);   // sequencers and keyboards on the USB port (VAULT)
  {   // (build 158) the appliances the installer put on the home screen
    std::ifstream in(std::filesystem::path(projectPath).parent_path()/"appliances.amalthea");
    if(in){std::stringstream text;text<<in.rdbuf();editor.appliancesShown=parseAppliances(text.str());editor.applianceItem=editor.homeList().front();}
  }
  const auto bluetoothPath=(std::filesystem::path(projectPath).parent_path()/"bluetooth.amalthea").string();
  if(std::filesystem::exists(bluetoothPath)&&!loadBluetoothSettings(editor.bluetooth,bluetoothPath,err))std::fprintf(stderr,"%s\n",err.c_str());
  Bluetooth bluetooth(midiPort,"/mnt/UDISK/amalthea-linux/app/bluetooth");
  bluetooth.keys((std::filesystem::path(projectPath).parent_path()/"bluetooth-keys.amalthea").string());   // the speakers' pairings
  bluetooth.names((std::filesystem::path(projectPath).parent_path()/"bluetooth-names.amalthea").string());   // and their names
  // No speaker connects by itself: each is chosen on the BLUETOOTH page, in the order it should be speaker 1, 2 (the
  // paired ones are listed from their pairings)
  editor.bluetooth.speakers.clear();
  BluetoothSettings bluetoothApplied=editor.bluetooth,bluetoothSaved=editor.bluetooth;
  bluetooth.enable(editor.bluetooth.enabled);
  if(!editor.bluetooth.remembered.empty())bluetooth.remember(editor.bluetooth.remembered,editor.bluetooth.rememberedType);
  uint64_t bluetoothSearched=editor.bluetoothSearch;auto searchUntil=std::chrono::steady_clock::now();int searchSide=BluetoothMidi;
  uint64_t bluetoothShown=~0ull,bluetoothDone=editor.bluetoothCommand.serial;uint32_t midiStarts=0,midiStops=0;
  auto bluetoothAt=std::chrono::steady_clock::now();
  // Wi-Fi: its settings beside the others (root only); on at start when it was on, joining its network.
  const auto wifiPath=(std::filesystem::path(projectPath).parent_path()/"wifi.amalthea").string();
  if(std::filesystem::exists(wifiPath)&&!loadWifiSettings(editor.wifi,wifiPath,err))std::fprintf(stderr,"%s\n",err.c_str());
  Wifi wifi("/mnt/UDISK/amalthea-linux/app/wifi");
  WifiSettings wifiSaved=editor.wifi;bool wifiOn=editor.wifi.enabled;uint64_t wifiJoined=editor.wifiJoins,wifiShown=~0ull;
  if(!editor.wifi.ssid.empty())wifi.join(editor.wifi.ssid,editor.wifi.passphrase);
  wifi.enable(wifiOn);
  auto wifiAt=std::chrono::steady_clock::now();
  std::vector<std::string> wifiDns;
  // Updates: checked once a start, on the home screen, once Wi-Fi is joined. The root image the
  // installer last wrote decides whether a build can come over Wi-Fi or needs the installer.
  std::string installedRoot;
  {std::ifstream f("/mnt/UDISK/amalthea-linux/installed-root.sha256");f>>installedRoot;}
  Updater updater("/mnt/UDISK/amalthea-linux/app/amalthea",AMALTHEA_BUILD,installedRoot,update::Base,brickPro());
  bool updateChecked=false,updateLooking=false;uint64_t updateShown=0,updateAccepted=editor.update.accepted,updateFinds=editor.update.finds;int updateOffered=0;
  auto updateRestartAt=std::chrono::steady_clock::now();
  Canvas canvas(w, h);
  editor.playing = autoplay;
  audio.submit(editor.project, editor.playing,-1,nullptr,&editor.device);
  if (!render.empty()) {
    audio.submit(editor.project, true,-1,nullptr,&editor.device);
    size_t frames = 44100 * size_t(seconds > 0 ? seconds : 8);
    std::vector<float> data(frames * 2);
    auto start = std::chrono::steady_clock::now();
    audio.render(data.data(), int(frames));
    double elapsed =
        std::chrono::duration<double>(std::chrono::steady_clock::now() - start)
            .count();
    writeWav(render, data.data(), frames);
    printf("rendered %zu frames in %.6f seconds; steals=%llu\n", frames,
           elapsed, (unsigned long long)audio.stats.steals.load());
  }
  if (!screenshot.empty()) {
    drawUI(canvas, editor, audio.stats);
    writePPM(canvas, screenshot);
  }
  if (headless)
    return 0;
  editor.page=Page::Appliances;editor.playing=false;editor.splash=true;
  audio.submit(editor.project,false,-1,nullptr,&editor.device);
  SDL_Window *window = nullptr;
  SDL_Renderer *renderer = nullptr;
  SDL_Texture *texture = nullptr;
  SDL_AudioDeviceID device = 0;
#ifdef AMALTHEA_BRICK
  loadI2cGuard();
  Brick brick;brick.player=&player;brick.granola=&granola;brick.drumatic=&drumatic;brick.arsonist=&arsonist;brick.parliament=&parliament;brick.orchestra=&orchestra;brick.attic=&attic;brick.plexus=&plexus;brick.universe=&universe;brick.vault=&vault;brick.fireflies=&fireflies;brick.seance=&seance;
  if (!brick.init(audio,effects, editor.device.brightness)) {
    fprintf(stderr, "Brick initialization failed\n");
    return 1;
  }
  drawUI(canvas,editor,audio.stats);brick.present(canvas);
  std::map<int, Action> physical = {
      {304, Action::TrackSettings},  {305, Action::ColumnSettings},
      {307, Action::Master},      {308, Action::RandomizeColumn},
      {310, Action::ShiftDown}, {311, Action::Shift2Down},
      {314, Action::Session},     {315, Action::Enter},
      {316, Action::Play}, {317, Action::PrevTrack}, {318, Action::NextTrack},
      // The Brick Pro (TG4040): its input bridge sends F1 / F2 as the keyboard's F1 / F2 (317 / 318 are
      // its sticks' clicks there). The Brick never sends these codes.
      {KEY_F1, Action::PrevTrack}, {KEY_F2, Action::NextTrack}};
  // On the Brick Pro, 317 / 318 are the sticks' clicks: kept free of F1 / F2's work (the sticks get their own).
  if (brickPro()) { physical.erase(317); physical.erase(318); fprintf(stderr, "Brick Pro (TG4040): F1 / F2 on KEY_F1 / KEY_F2; stick clicks free\n"); }
  // Optional local override file: evdev-code action-name. No dependency on SDL
  // button indices.
  std::map<std::string, Action> names = {
      {"enter", Action::Enter},        {"column", Action::RandomizeColumn},
      {"column-settings", Action::ColumnSettings}, {"track", Action::TrackSettings}, {"effects", Action::Master}, {"session", Action::Session},   {"cancel", Action::Cancel},
      {"play", Action::Play},          {"mixer", Action::Mixer},
      {"dashboard", Action::Dashboard}, {"back", Action::Back}, {"home", Action::Home}, {"rows", Action::Rows},          {"undo", Action::Undo},
      {"previous", Action::PrevTrack}, {"next", Action::NextTrack}};
  {
    std::ifstream map("/mnt/UDISK/tracker-linux/input.map");
    int code;
    std::string name;
    while (map >> code >> name)
      if (names.count(name))
        physical[code] = names[name];
  }
#else
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS)) {
    fprintf(stderr, "SDL: %s\n", SDL_GetError());
    return 1;
  }
  window = SDL_CreateWindow("Amalthea - Brick simulator",
                            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                            w + 240, h, SDL_WINDOW_RESIZABLE);
  renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
  if (!window || !renderer) {
    fprintf(stderr, "SDL display: %s\n", SDL_GetError());
    return 1;
  }
  texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                              SDL_TEXTUREACCESS_STREAMING, w + 240, h);
  SDL_RenderSetLogicalSize(renderer, w + 240, h);
  SDL_AudioSpec want{}, got{};
  want.freq = 44100;
  want.format = AUDIO_F32SYS;
  want.channels = 2;
  want.samples = 256;
  want.callback = callback;
  want.userdata = &router;
  device = SDL_OpenAudioDevice(nullptr, 0, &want, &got, 0);
  if (!device) {
    fprintf(stderr, "SDL audio: %s\n", SDL_GetError());
    return 1;
  }
  SDL_PauseAudioDevice(device, 0);
#endif
#ifdef AMALTHEA_BRICK
  OutboxOut&outboxDevice=brick.outbox;
#else
  OutboxOut outboxDevice;   // (nothing outside the Brick)
#endif
  bool uiDirty = true, syncNeeded = false, savePending = false;
  DjKnob atticKnob;   // (the right one in ATTIC: its targets. Only how far it turned since the last event is read: the patch holds where it is)
  DjKnob granolaKnob;   // (the right one in GRANOLA: the selected track's targets; likewise only how far it turned)
  DjKnob djKnob;std::string djLockName;   // (the Brick Pro's DJ filter: the left stick as a knob; the part it is locked to)
  std::array<float,4> sticks{};auto sticksAt=std::chrono::steady_clock::now();   // (the Brick Pro's sticks as they are: left x, y, right x, y; y up)
  auto start=std::chrono::steady_clock::now(), lastDraw=start, saveAt=start, noticeUntil=start;
  SessionBank sessionBank(projectPath);
  // The TRACKER's LIFEBLOOD (Y) is saved beside its session (slot-NN.lifeblood, LIFEBLOOD's format, its
  // snapshots with it); a session saved without it has none, and loading one without it turns it off.
  auto trackerNetworkPath=[&](int slot){return std::filesystem::path(sessionBank.path(slot)).replace_extension(".lifeblood").string();};
  auto trackerSave=[&](int slot,std::string&why){
    if(!sessionBank.save(slot,editor,why))return false;
    auto net=trackerNetworkPath(slot);
    if(editor.trackerNetwork&&editor.trackerLifeblood)return saveLifeblood(*editor.trackerLifeblood,net,why);
    std::error_code ec;std::filesystem::remove(net,ec);return true;
  };
  auto trackerLoadNetwork=[&](int slot){
    LifebloodSession s;std::string why;std::error_code ec;auto net=trackerNetworkPath(slot);
    if(std::filesystem::exists(net,ec)&&loadLifeblood(s,net,why)){
      if(s.network.inputs!=Tracks){uint32_t seed=s.seed;lifebloodSetInputs(s.network,Tracks,0xffff,seed);s.seed=seed;}
      editor.trackerLifeblood=std::make_shared<LifebloodSession>(std::move(s));editor.trackerNetwork=true;
      editor.lifeblood=editor.trackerLifeblood;editor.lifeblood->network.generation=++editor.lbGeneration;editor.lbBypass=false;editor.lbInputs=Tracks;
    }else{
      if(editor.inLifeblood())editor.page=Page::Pattern;
      if(editor.lifeblood&&editor.lifeblood==editor.trackerLifeblood)editor.lifeblood.reset();
      editor.trackerLifeblood.reset();editor.trackerNetwork=false;editor.lbBypass=false;
    }
  };
  const auto fxBankRoot=(std::filesystem::path(projectPath).parent_path()/"fx-session-slots").string();
  const auto lifebloodBankRoot=(std::filesystem::path(projectPath).parent_path()/"lifeblood-session-slots").string();
  // STUDIO: session files beside the other banks; takes on the SD card (a local folder off the Brick).
  const auto studioBankRoot=(std::filesystem::path(projectPath).parent_path()/"studio-session-slots").string();
  const auto studioLocalCard=(std::filesystem::path(projectPath).parent_path()/"studio-card").string();
  // ATTIC's PLAY: sounds from the card's HARVESTER library (a draw picks one; up to 60 s of it is loaded).
  atticSetDrawRate(AtticRate);
  atticSetSoundPicker([studioLocalCard](uint32_t seed)->std::string{
    std::string status;const auto card=studioCardRoot(studioLocalCard,status);
    if(card.empty())return {};
    auto lib=harvestLibrary(card,false);
    if(lib.empty())return {};
    return lib[seed%lib.size()].path;
  });
  // UNIVERSE's TAPE and GRAINS: any recording on the card, HARVESTER's and the sample folders' (the list kept a while).
  uniSoundPicker([studioLocalCard](uint32_t seed)->std::string{
    static std::vector<std::string> all;static std::chrono::steady_clock::time_point read{};const auto t=std::chrono::steady_clock::now();
    if(read.time_since_epoch().count()==0||t-read>std::chrono::seconds(60)){
      read=t;all.clear();std::string status;const auto card=studioCardRoot(studioLocalCard,status);
      if(!card.empty()){for(const auto&h:harvestLibrary(card,false))all.push_back(h.path);for(auto&s:cardShelves(card))for(auto&en:s.entries)all.push_back(en.path);}
    }
    return all.empty()?std::string():all[seed%all.size()];
  });
  atticSetSoundLister([studioLocalCard]{   // (PLAY's SAMPLE row: the same library, as HARVESTER names its sounds)
    std::vector<AtticSoundEntry> out;std::string status;const auto card=studioCardRoot(studioLocalCard,status);
    if(card.empty())return out;
    for(const auto&h:harvestLibrary(card,false))out.push_back({h.path,h.name(),h.peaks});
    return out;
  });
  atticSetShelfLister([studioLocalCard]{   // (PLAY's LOAD: the card's samples by folder, as GRANOLA's picker has them)
    std::vector<AtticShelf> out;std::string status;const auto card=studioCardRoot(studioLocalCard,status);
    if(card.empty())return out;
    for(auto&s:cardShelves(card)){AtticShelf a;a.name=s.name;a.group=s.group;for(auto&en:s.entries)a.entries.push_back({en.path,en.name,{}});out.push_back(std::move(a));}
    return out;
  });
  vaultSetShelfLister([studioLocalCard]{   // (ACXEL's SOUND A and B: the same)
    std::vector<VaultShelf> out;std::string status;const auto card=studioCardRoot(studioLocalCard,status);
    if(card.empty())return out;
    for(auto&s:cardShelves(card)){VaultShelf a;a.name=s.name;for(auto&en:s.entries)a.entries.push_back({en.path,en.name});out.push_back(std::move(a));}
    return out;
  });
  atticSetSoundLoader([](const std::string&path)->std::shared_ptr<const AtticSample>{
    std::vector<float> st;int rate=0;std::string err;
    if(!harvest::readWav(path,st,rate,err)||rate<=0||st.size()<2)return nullptr;
    auto smp=std::make_shared<AtticSample>();
    smp->channels=2;smp->rate=rate;
    st.resize(std::min(st.size(),size_t(rate)*120));
    smp->frames=int(st.size()/2);smp->data=std::move(st);
    return smp;
  });
  std::string studioCard;
  bool savingStudio=false;
  editor.sessionState=sessionBank.scan();
  int saveSlot=0;
  bool savingPattern=false,exitAfterSave=false,savingFx=false,savingLifeblood=false;
  // SAVE BEFORE EXIT: a session of its own goes to its slot, a new one only ever to an empty slot (sessionSlotFor).
  auto leavingSlot=[&]()->int{
    if(savingStudio)return editor.studio?sessionSlotFor(editor.studio->activeSession,editor.studio->sessionSlot,scanStudioSessions(studioBankRoot)):-1;
    if(savingLifeblood)return sessionSlotFor(editor.lbActiveSession,editor.lbSessionSlot,scanLifeblood(lifebloodBankRoot));
    if(savingFx)return sessionSlotFor(editor.fxActiveSession,editor.fxSessionSlot,scanFxSessions(fxBankRoot));
    return sessionSlotFor(editor.activeSession,editor.sessionSlot,sessionBank.scan());
  };
  bool arsonistExitSave=false;  // ARSONIST: likewise (arsonistWork)
  bool atticExitSave=false;     // ATTIC: likewise (atticWork)
  bool universeExitSave=false;  // UNIVERSE: likewise (universeWork)
  bool vaultExitSave=false;     // VAULT: likewise (vaultWork)
  bool firefliesExitSave=false; // FIREFLIES: likewise (firefliesWork)
  bool seanceExitSave=false; // SEANCE: likewise (seanceWork)
  bool plexusExitSave=false;    // PLEXUS: likewise (plexusWork)
  bool drumaticExitSave=false;  // DRUMATIC: likewise (drumaticWork)
  bool granolaExitSave=false;   // GRANOLA: leave after saving (its file work is in granolaWork)
  bool orchestraExitSave=false;   // ORCHESTRA: likewise (orchestraWork)
  bool parliamentExitSave=false;   // PARLIAMENT: likewise (parliamentWork)
  SessionButton sessionButton;
  RandomizerButton randomizerButton;
  PerfButton perfButton;   // GRANOLA: A / B tap or hold
  struct { bool down=false, fired=false; uint64_t at=0; } sideKey;   // the Brick Pro's side button (ATTIC's PERFORMANCE)
  // GRANOLA's track page: A taps (new LFOs) or, held, clears them (PerfButton's lock).
  auto perfPage=[&]{return editor.inGranola()&&editor.page==Page::GranolaTrack&&!editor.shift;};
  // GRANOLA: B held anywhere B means something (the track, its settings, the LFOs) turns PERF on and off.
  auto granolaPerfPage=[&]{return editor.inGranola()&&!editor.shift&&(editor.page==Page::GranolaTrack||editor.page==Page::GranolaSettings||editor.page==Page::GranolaLfo);};
  // DRUMATIC's row page: SHIFT + B held draws the selected module anew (B alone stays a plain press).
  auto drumaticRowPage=[&]{return editor.inDrumatic()&&!editor.inLifeblood()&&editor.page==Page::DrumaticRow;};
  // ARSONIST: SHIFT + B held on the BAND page (the tracks) draws the member a new part of any kind; on the TRACK page,
  // the unit drawn anew. (SHIFT + A stays the STUDIO recorder.)
  // PARLIAMENT's Seats view: SHIFT + A held draws the seat a new sequence (a tap stays the STUDIO recorder).
  auto parliamentSeats=[&]{return editor.inParliament()&&!editor.inLifeblood()&&editor.page==Page::ParliamentChamber;};
  // ARSONIST's TRACK page: SHIFT + A held, the member's part as any type (a tap stays the STUDIO recorder); A held
  // there and on its LFO page switches the member's LFOS off and on (a tap opens and closes the LFO page).
  auto arsonistTrackPage=[&]{return editor.inArsonist()&&!editor.inLifeblood()&&(editor.page==Page::ArsonistTrack||editor.page==Page::ArsonistLfo);};
  auto arsonistShiftB=[&]{return editor.inArsonist()&&(editor.page==Page::ArsonistTrack||editor.page==Page::ArsonistBand);};
  // ATTIC's CHAIN: SHIFT + B held replaces the selected processor by another kind (a SHIFT + B tap stays a step down).
  auto atticChainB=[&]{return editor.inAttic()&&!editor.inLifeblood()&&editor.page==Page::AtticChain;};
  // UNIVERSE: FUNC + A held, a gentle VARIATION (A alone stays a plain press: which cables are seen).
  auto universeVary=[&]{return editor.inUniverse()&&!editor.inLifeblood();};
  // VAULT, alone or in its seat: SHIFT + B held draws a new sequence (a tap stays SETTINGS).
  auto vaultSeqB=[&]{return editor.vaultMode&&editor.vault&&editor.vault->patch.machine>=0&&!editor.inLifeblood()&&(editor.page==Page::VaultPanel||editor.page==Page::VaultSettings||editor.page==Page::VaultSnapshots);};
  // FIREFLIES, alone or in its seat: A held is FREEZE (a tap stays where they gather).
  auto firefliesFreeze=[&]{return editor.firefliesMode&&editor.fireflies&&!editor.inLifeblood()&&int(editor.page)>=int(Page::FirefliesRing)&&int(editor.page)<=int(Page::FirefliesSettings);};
  // SEANCE's A with FUNC: held, a piece within what the settings ask for; tapped, or with FUNC let go first, nothing.
  auto seanceDraws=[&]{return editor.seanceDrawsHere();};
  auto perfKey=[&](Action a){return (seanceDraws()&&a==Action::ColumnSettings)||(firefliesFreeze()&&!editor.shift&&!editor.shift2&&a==Action::ColumnSettings)||(vaultSeqB()&&editor.shift&&a==Action::TrackSettings)||(perfPage()&&a==Action::ColumnSettings)||(granolaPerfPage()&&a==Action::TrackSettings)||(drumaticRowPage()&&editor.shift&&a==Action::TrackSettings)
                                    ||(arsonistShiftB()&&editor.shift&&a==Action::TrackSettings)
                                    ||(atticChainB()&&editor.shift&&a==Action::TrackSettings)
                                    ||(parliamentSeats()&&editor.shift&&a==Action::ColumnSettings)
                                    ||(arsonistTrackPage()&&a==Action::ColumnSettings)||(universeVary()&&editor.shift2&&!editor.shift&&a==Action::ColumnSettings);};
  auto perfOrGranola=[&]{if(perfButton.onlyHeld)return seanceDraws();return (firefliesFreeze()&&perfButton.tap==Action::ColumnSettings)||(vaultSeqB()&&perfButton.tap==Action::TrackSettings)||perfPage()||granolaPerfPage()||(drumaticRowPage()&&perfButton.tap==Action::TrackSettings)
                                ||(arsonistShiftB()&&perfButton.tap==Action::TrackSettings)||(atticChainB()&&perfButton.tap==Action::TrackSettings)||(parliamentSeats()&&perfButton.tap==Action::ColumnSettings)
                                ||(arsonistTrackPage()&&perfButton.tap==Action::ColumnSettings)||(universeVary()&&perfButton.tap==Action::ColumnSettings);};
  PowerButton powerButton;
  IdleWatch idle;   // SCREEN OFF / POWER OFF: minutes since the last button
  auto shutdownAt=start;
  bool shutdownLaunched=false;
#ifdef AMALTHEA_BRICK
  pid_t shutdownChild=-1;
#endif
  auto millis=[&]() { return uint64_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-start).count()); };
  int held = -1;
  bool triggers[2]{};
  auto repeat = start;
  auto bannerUntil = start, effectUntil = start, volumeUntil = start, atticStickUntil = start;
#ifdef AMALTHEA_BRICK
  editor.volume = std::max(0,brick.volumePercent());
  bluetoothAudio().volume(brick.mixerValue("digital volume"));
  auto volumePoll = start;
#endif
  auto apply = [&](Action a) {
    uiDirty = true;
    if(editor.splash)editor.splash=false;
    if (help) {
      help = false;
      if (a == Action::Cancel)
        return;
    }
    if(a==Action::Home||a==Action::Dashboard||a==Action::Back){
      editor.action(a);held=-1;
      sessionButton.down=randomizerButton.down=powerButton.down=false;
      syncNeeded=true;return;
    }
    if(editor.powerPrompt || editor.poweringOff || a==Action::PowerPrompt || a==Action::PowerConfirm) {
      bool wasOff=editor.poweringOff;
      editor.action(a);held=-1;sessionButton.down=false;randomizerButton.down=false;
      if(!wasOff && editor.poweringOff)shutdownAt=std::chrono::steady_clock::now()+std::chrono::milliseconds(250);
      syncNeeded=true;return;
    }
    if(editor.exitStage!=Editor::ExitStage::None||editor.page==Page::Appliances ){
      held=-1;sessionButton.down=randomizerButton.down=false;
      if(savePending){if(a==Action::ShiftUp||a==Action::Shift2Up)editor.action(a);return;}
      editor.action(a);
      if(editor.exitSaveRequested&&editor.inOrchestra()){editor.exitSaveRequested=false;orchestraExitSave=true;}
    if(editor.exitSaveRequested&&editor.inParliament()){editor.exitSaveRequested=false;parliamentExitSave=true;}
      if(editor.exitSaveRequested&&editor.inGranola()){editor.exitSaveRequested=false;granolaExitSave=true;}
      if(editor.exitSaveRequested&&editor.inDrumatic()){editor.exitSaveRequested=false;drumaticExitSave=true;}
      if(editor.exitSaveRequested&&editor.inArsonist()){editor.exitSaveRequested=false;arsonistExitSave=true;}
      if(editor.exitSaveRequested&&editor.inAttic()){editor.exitSaveRequested=false;atticExitSave=true;}
      if(editor.exitSaveRequested&&editor.inPlexus()){editor.exitSaveRequested=false;plexusExitSave=true;}
      if(editor.exitSaveRequested&&editor.inUniverse()){editor.exitSaveRequested=false;universeExitSave=true;}
      if(editor.exitSaveRequested&&editor.inVault()){editor.exitSaveRequested=false;vaultExitSave=true;}
      if(editor.exitSaveRequested&&editor.inFireflies()){editor.exitSaveRequested=false;firefliesExitSave=true;}
      if(editor.exitSaveRequested&&editor.inSeance()){editor.exitSaveRequested=false;seanceExitSave=true;}
      if(editor.exitSaveRequested){editor.exitSaveRequested=false;exitAfterSave=savePending=true;savingFx=editor.inFx();savingLifeblood=editor.inLifeblood()&&!editor.trackerNetwork;savingStudio=editor.inStudio();
        saveSlot=leavingSlot();
        saveAt=std::chrono::steady_clock::now()+std::chrono::milliseconds(180);}
      syncNeeded=true;return;
    }
    if(savePending){if(a==Action::ShiftUp||a==Action::Shift2Up)editor.action(a);return;}
    // SETTINGS opened from the home screen: no appliance is open whose session could be saved or loaded
    if(editor.homeSettings&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern))return;
    // STUDIO bank: tap loads, hold saves the selected slot (the work is done below, with the files).
    if(editor.inStudio()&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern)){
      if(editor.page==Page::StudioSessions&&editor.studio)editor.studio->request=a==Action::Save||a==Action::SaveSession||a==Action::SavePattern?StudioState::SaveSession:StudioState::LoadSession;
      syncNeeded=true;return;
    }
    // PARLIAMENT's banks: SNAPSHOTS (the editor) and SESSIONS (parliamentWork does the files). (On a seat's pages the
    // appliance's banks are PARLIAMENT's: the editor passes over them.)
    if(editor.inParliament()&&!editor.inLifeblood()&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern)){
      bool snapshots=editor.page==Page::ParliamentSnapshots||editor.page==Page::OrchestraSnapshots;
      if(a==Action::Save)a=snapshots?Action::SavePattern:Action::SaveSession;
      if(a==Action::Load)a=snapshots?Action::LoadPattern:Action::LoadSession;
      auto before=editor.noticeSerial;
      if(snapshots||editor.page==Page::ParliamentSessions||editor.page==Page::OrchestraSessions)editor.action(a);
      if(editor.noticeSerial!=before){noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;}
      syncNeeded=true;return;
    }
    // GRANOLA's banks: SNAPSHOTS (the editor keeps them) and SESSIONS (granolaWork does the files).
    if(editor.inGranola()&&!editor.inLifeblood()&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern)){
      bool snapshots=editor.page==Page::GranolaSnapshots;
      if(a==Action::Save)a=snapshots?Action::SavePattern:Action::SaveSession;
      if(a==Action::Load)a=snapshots?Action::LoadPattern:Action::LoadSession;
      auto before=editor.noticeSerial;
      if(snapshots||editor.page==Page::GranolaSessions)editor.action(a);
      if(editor.noticeSerial!=before){noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;}
      syncNeeded=true;return;
    }
    // DRUMATIC's banks, as GRANOLA's (drumaticWork does the session files).
    if(editor.inDrumatic()&&!editor.inLifeblood()&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern)){
      bool snapshots=editor.page==Page::DrumaticSnapshots;
      if(a==Action::Save)a=snapshots?Action::SavePattern:Action::SaveSession;
      if(a==Action::Load)a=snapshots?Action::LoadPattern:Action::LoadSession;
      auto before=editor.noticeSerial;
      if(snapshots||editor.page==Page::DrumaticSessions)editor.action(a);
      if(editor.noticeSerial!=before){noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;}
      syncNeeded=true;return;
    }
    // ARSONIST's banks: SNAPSHOTS (the editor) and SESSIONS (arsonistWork does the files).
    if(editor.inArsonist()&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern)){
      bool snaps=editor.page==Page::ArsonistSnapshots;
      if(a==Action::Save)a=snaps?Action::SavePattern:Action::SaveSession;
      if(a==Action::Load)a=snaps?Action::LoadPattern:Action::LoadSession;
      auto before=editor.noticeSerial;
      if(snaps||editor.page==Page::ArsonistSessions)editor.action(a);
      if(editor.noticeSerial!=before){noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;}
      syncNeeded=true;return;
    }
    // ATTIC's banks: SNAPSHOTS (the editor) and SESSIONS (atticWork does the files).
    if(editor.inAttic()&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern)){
      bool snaps=editor.page==Page::AtticSnapshots;
      if(a==Action::Save)a=snaps?Action::SavePattern:Action::SaveSession;
      if(a==Action::Load)a=snaps?Action::LoadPattern:Action::LoadSession;
      auto before=editor.noticeSerial;
      if(snaps||editor.page==Page::AtticSessions)editor.action(a);
      if(editor.noticeSerial!=before){noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;}
      syncNeeded=true;return;
    }
    // PLEXUS's banks: SNAPSHOTS (the editor) and SESSIONS (plexusWork does the files, and reads the loops).
    if(editor.inPlexus()&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern)){
      bool snaps=editor.page==Page::PlexusSnapshots;
      if(a==Action::Save)a=snaps?Action::SavePattern:Action::SaveSession;
      if(a==Action::Load)a=snaps?Action::LoadPattern:Action::LoadSession;
      auto before=editor.noticeSerial;
      if(snaps||editor.page==Page::PlexusSessions)editor.action(a);
      if(editor.noticeSerial!=before){noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;}
      syncNeeded=true;return;
    }
    // VAULT's banks: SNAPSHOTS (the editor) and SESSIONS (vaultWork does the files).
    if(editor.inVault()&&!editor.inLifeblood()&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern)){
      bool snaps=editor.page==Page::VaultSnapshots;
      if(a==Action::Save)a=snaps?Action::SavePattern:Action::SaveSession;
      if(a==Action::Load)a=snaps?Action::LoadPattern:Action::LoadSession;
      auto before=editor.noticeSerial;
      if(snaps||editor.page==Page::VaultSessions)editor.action(a);
      if(editor.noticeSerial!=before){noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;}
      syncNeeded=true;return;
    }
    // FIREFLIES' banks: SNAPSHOTS (the editor) and SESSIONS (firefliesWork does the files).
    if(editor.inFireflies()&&!editor.inLifeblood()&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern)){
      bool snaps=editor.page==Page::FirefliesSnapshots;
      if(a==Action::Save)a=snaps?Action::SavePattern:Action::SaveSession;
      if(a==Action::Load)a=snaps?Action::LoadPattern:Action::LoadSession;
      auto before=editor.noticeSerial;
      if(snaps||editor.page==Page::FirefliesSessions)editor.action(a);
      if(editor.noticeSerial!=before){noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;}
      syncNeeded=true;return;
    }
    // SEANCE' banks: SNAPSHOTS (the editor) and SESSIONS (seanceWork does the files).
    if(editor.inSeance()&&!editor.inLifeblood()&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern)){
      bool snaps=editor.page==Page::SeanceSnapshots;
      if(a==Action::Save)a=snaps?Action::SavePattern:Action::SaveSession;
      if(a==Action::Load)a=snaps?Action::LoadPattern:Action::LoadSession;
      auto before=editor.noticeSerial;
      if(snaps||editor.page==Page::SeanceSessions)editor.action(a);
      if(editor.noticeSerial!=before){noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;}
      syncNeeded=true;return;
    }
    // UNIVERSE's banks: SNAPSHOTS (the editor) and SESSIONS (universeWork does the files).
    if(editor.inUniverse()&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern)){
      bool snaps=editor.page==Page::UniverseSnapshots;
      if(a==Action::Save)a=snaps?Action::SavePattern:Action::SaveSession;
      if(a==Action::Load)a=snaps?Action::LoadPattern:Action::LoadSession;
      auto before=editor.noticeSerial;
      if(snaps||editor.page==Page::UniverseSessions)editor.action(a);
      if(editor.noticeSerial!=before){noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;}
      syncNeeded=true;return;
    }
    // Keyboard shortcuts resolve the current page; timed physical gestures carry
    // their bank identity from button-down, even if another control changes pages.
    // LIFEBLOOD banks: the editor handles snapshot gestures; session file work follows below.
    bool lifebloodBank=editor.inLifeblood()&&(a==Action::Save||a==Action::Load||a==Action::SavePattern||a==Action::LoadPattern||a==Action::SaveSession||a==Action::LoadSession);
    if(lifebloodBank&&(a==Action::Save||a==Action::Load)){
      bool snapshots=editor.page==Page::LifebloodSnapshots;
      a=a==Action::Save?(snapshots?Action::SavePattern:Action::SaveSession):(snapshots?Action::LoadPattern:Action::LoadSession);
    }
    // FX RACK's SNAPSHOTS likewise: the editor keeps them, the file work follows below.
    if(editor.inFx()){
      if(editor.page==Page::FxSnapshots){
        if(a==Action::Save)a=Action::SavePattern;
        if(a==Action::Load)a=Action::LoadPattern;
        if(a==Action::SavePattern||a==Action::LoadPattern)lifebloodBank=true;
      }else if(a==Action::SavePattern||a==Action::LoadPattern)return;   // (held while the page changed)
    }
    if(!lifebloodBank&&(a==Action::Save||a==Action::Load)){
      bool pattern=editor.page==Page::Patterns||editor.page==Page::PatternSettings;
      a=a==Action::Save?(pattern?Action::SavePattern:Action::SaveSession):(pattern?Action::LoadPattern:Action::LoadSession);
    }
    if(!lifebloodBank&&(a==Action::SavePattern||a==Action::LoadPattern)){
      // Playing: the pattern waits for the quantized bar (SESSION > SWITCH QUANTIZE).
      bool ok=a==Action::SavePattern?editor.savePattern(editor.patternSlot):editor.queuePattern(editor.patternSlot);
      bool queued=a==Action::LoadPattern&&ok&&editor.queuedPattern>=0;
      editor.say(ok?"PATTERN "+std::to_string(editor.patternSlot+1)+(a==Action::SavePattern?" SAVED":queued?" NEXT":" LOADED"):"EMPTY PATTERN SLOT");
      noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(1400);syncNeeded=true;
      if(a==Action::LoadPattern||!ok)return;
      savingPattern=true;a=Action::SaveSession;
    }
    if(editor.page==Page::Sessions&&editor.sessionNew&&(a==Action::SaveSession||a==Action::LoadSession))return;   // (the cursor is on +)
    if (!lifebloodBank&&a == Action::SaveSession) {
      if(savePending)return;
      savingFx=editor.inFx();savingLifeblood=false;
      saveSlot=savingFx?editor.fxSessionSlot:savingPattern?sessionSlotFor(editor.activeSession,editor.sessionSlot,sessionBank.scan()):editor.sessionSlot;
      editor.say(savingPattern?"SAVING PATTERN "+std::to_string(editor.patternSlot+1):"SAVING SESSION "+std::to_string(saveSlot+1));
      savePending=true;
      // Present the message before the atomic write, following the Bigorna-derived UI.
      saveAt=std::chrono::steady_clock::now()+std::chrono::milliseconds(180);
      noticeUntil=saveAt+std::chrono::seconds(2);
      return;
    }
    if (!lifebloodBank&&a == Action::LoadSession) {
      if(editor.inFx()){
        if(loadFxRack(*editor.fxRack,fxSessionPath(fxBankRoot,editor.fxSessionSlot),err,editor.fxBank.get())){editor.forgetUndo();
          editor.fxActiveSession=editor.fxSessionSlot;editor.say("FX RACK SESSION "+std::to_string(editor.fxSessionSlot+1)+" LOADED");
        }else editor.say(err);
        noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(1400);syncNeeded=true;return;
      }
      if (sessionBank.load(editor.sessionSlot,editor,err)) {editor.forgetUndo();
        trackerLoadNetwork(editor.sessionSlot);
        editor.activeSession=editor.sessionSlot;
        editor.status = "SESSION "+std::to_string(editor.sessionSlot+1)+" LOADED";
      } else
        editor.status = err;
      editor.say(editor.status);
      noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(1600);
      syncNeeded = true;
      return;
    }
    const auto oldDevice=editor.device;
    auto oldTrack = editor.track;
    auto oldAnnouncement = editor.effectAnnouncement;
    auto oldNotice=editor.noticeSerial;
    editor.action(a);
    if(editor.exitSaveRequested&&editor.inOrchestra()){editor.exitSaveRequested=false;orchestraExitSave=true;}
    if(editor.exitSaveRequested&&editor.inParliament()){editor.exitSaveRequested=false;parliamentExitSave=true;}
      if(editor.exitSaveRequested&&editor.inGranola()){editor.exitSaveRequested=false;granolaExitSave=true;}
      if(editor.exitSaveRequested&&editor.inDrumatic()){editor.exitSaveRequested=false;drumaticExitSave=true;}
      if(editor.exitSaveRequested&&editor.inArsonist()){editor.exitSaveRequested=false;arsonistExitSave=true;}
      if(editor.exitSaveRequested&&editor.inAttic()){editor.exitSaveRequested=false;atticExitSave=true;}
      if(editor.exitSaveRequested&&editor.inPlexus()){editor.exitSaveRequested=false;plexusExitSave=true;}
      if(editor.exitSaveRequested&&editor.inUniverse()){editor.exitSaveRequested=false;universeExitSave=true;}
      if(editor.exitSaveRequested&&editor.inVault()){editor.exitSaveRequested=false;vaultExitSave=true;}
      if(editor.exitSaveRequested&&editor.inFireflies()){editor.exitSaveRequested=false;firefliesExitSave=true;}
      if(editor.exitSaveRequested&&editor.inSeance()){editor.exitSaveRequested=false;seanceExitSave=true;}
    if(editor.exitSaveRequested){
      editor.exitSaveRequested=false;exitAfterSave=true;savePending=true;savingFx=editor.inFx();savingLifeblood=editor.inLifeblood()&&!editor.trackerNetwork;savingStudio=editor.inStudio();
      saveSlot=leavingSlot();
      saveAt=std::chrono::steady_clock::now()+std::chrono::milliseconds(180);
    }
    if(editor.exitStage!=Editor::ExitStage::None){held=-1;sessionButton.down=randomizerButton.down=false;}
    if(editor.device!=oldDevice){
#ifdef AMALTHEA_BRICK
      if(editor.device.brightness!=oldDevice.brightness)brick.setBrightnessPercent(editor.device.brightness);
#endif
      if(!saveDeviceSettings(editor.device,devicePath,err)){editor.say(err);noticeUntil=std::chrono::steady_clock::now()+std::chrono::seconds(2);}
    }
    if(editor.inFx()&&editor.page==Page::FxSessions)editor.fxSessionState=scanFxSessions(fxBankRoot);
    else if(a==Action::Session)editor.sessionState=sessionBank.scan();
    if(editor.inLifeblood()&&editor.page==Page::LifebloodSessions)editor.lbSessionState=scanLifeblood(lifebloodBankRoot);
    if(editor.lbSessionRequest&&editor.lifeblood){
      int request=editor.lbSessionRequest;editor.lbSessionRequest=0;
      if(request==1){
        int slot=editor.lbSessionSlot;
        if(loadLifeblood(*editor.lifeblood,lifebloodPath(lifebloodBankRoot,slot),err)){editor.forgetUndo();
          editor.lifeblood->network.generation=++editor.lbGeneration;editor.lbActiveSession=slot;editor.lbVertex=LifebloodIn;
          editor.say("LIFEBLOOD SESSION "+std::to_string(slot+1)+" LOADED");
        }else editor.say(err);
        noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(1400);
      }else if(!savePending){
        // 2: save the selected slot; 3: keep a stored snapshot in the active session.
        savingLifeblood=savePending=true;savingFx=false;saveSlot=request==3?editor.lbActiveSession:editor.lbSessionSlot;
        if(request==2)editor.say("SAVING LIFEBLOOD SESSION "+std::to_string(saveSlot+1));
        saveAt=std::chrono::steady_clock::now()+std::chrono::milliseconds(180);noticeUntil=saveAt+std::chrono::seconds(2);
      }
    }
    if(editor.fxSessionRequest){
      int request=editor.fxSessionRequest;editor.fxSessionRequest=0;
      if(request==1){if(loadFxRack(*editor.fxRack,fxSessionPath(fxBankRoot,editor.fxSessionSlot),err,editor.fxBank.get())){editor.forgetUndo();editor.fxActiveSession=editor.fxSessionSlot;editor.say("FX RACK SESSION LOADED");}else editor.say(err);noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(1400);}
      else if(!savePending){savingFx=savePending=true;savingLifeblood=false;saveSlot=request==3?editor.fxActiveSession:editor.fxSessionSlot;if(request==2)editor.say("SAVING FX RACK SESSION "+std::to_string(saveSlot+1));saveAt=std::chrono::steady_clock::now()+std::chrono::milliseconds(180);noticeUntil=saveAt+std::chrono::seconds(2);}
    }
    if (editor.effectAnnouncement != oldAnnouncement)
      effectUntil = std::chrono::steady_clock::now() + std::chrono::milliseconds(900);
    if (editor.track != oldTrack) {
      editor.trackBanner = true;
      bannerUntil =
          std::chrono::steady_clock::now() + std::chrono::milliseconds(650);
    }
    syncNeeded = true;
    if(editor.noticeSerial!=oldNotice){noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;}
  };
  // DRUMATIC's PERFORMANCE: while it is on, X, A, B, Y are pads, sent pressed and let go (SHIFT + A still arms the
  // recorder, FUNC + B still turns PERF off). A pad's release always reaches it, PERF on or not.
  auto drumaticPerfOn=[&]{return editor.inDrumatic()&&!editor.inLifeblood()&&editor.drumatic&&editor.drumatic->perf;};
  std::array<int,DrumaticPads> padHeld{-1,-1,-1,-1};   // the key holding each pad
  // PLEXUS: A, B and Y are footswitches, pressed and let go (with FUNC and SHIFT the others), and ENTER holds the switch
  // under the cursor. A release always reaches the looper that took the press, whatever is shown by then.
  // (SHIFT + A stays the STUDIO recorder; Y alone in a PARLIAMENT seat stays LIFEBLOOD.)
  std::array<std::shared_ptr<PlexusState>,DrumaticPads> padLooper;std::shared_ptr<PlexusState> enterLooper;
  auto plexusPad=[&](int pad){
    if(pad==DpX||!editor.inPlexus()||!editor.plexus||editor.inLifeblood()||editor.exitStage!=Editor::ExitStage::None||editor.powerPrompt||editor.poweringOff||savePending)return false;
    if(editor.plexus->saving||(editor.shift&&editor.shift2))return false;
    if(pad==DpY)return !editor.inParliament()||editor.shift||editor.shift2;
    return !editor.shift;
  };
  auto plexusLift=[&](std::shared_ptr<PlexusState>&looper,Action up){
    auto shown=editor.plexus;editor.plexus=looper;editor.plexusAction(up);editor.plexus=shown;looper.reset();uiDirty=true;
  };
  auto enterPressed=[&]{if(editor.inPlexus()&&editor.plexus&&editor.plexus->enterSwitch>=0)enterLooper=editor.plexus;};   // (after ENTER was acted on)
  auto enterLifted=[&]{if(enterLooper)plexusLift(enterLooper,Action::EnterUp);};
  auto padKey=[&](Action a,int code,bool down)->bool{
    const int pad=a==Action::RandomizeColumn?DpX:a==Action::ColumnSettings?DpA:a==Action::TrackSettings?DpB:a==Action::Master?DpY:-1;
    if(pad<0)return false;
    if(!down){if(padHeld[size_t(pad)]!=code)return false;padHeld[size_t(pad)]=-1;if(padLooper[size_t(pad)])plexusLift(padLooper[size_t(pad)],Action(int(Action::PerfXUp)+pad*2));else apply(Action(int(Action::PerfXUp)+pad*2));return true;}
    const bool looper=plexusPad(pad);
    if(!looper&&(!drumaticPerfOn()||(pad==DpB&&editor.shift2)||(pad==DpA&&editor.shift)))return false;
    if(padHeld[size_t(pad)]<0){padHeld[size_t(pad)]=code;if(looper)padLooper[size_t(pad)]=editor.plexus;apply(Action(int(Action::PerfXDown)+pad*2));}
    return true;
  };
  uint64_t auditionSeen=editor.auditionSerial;
  // ---- STUDIO: the card, the session files, the recorder and the player (docs/STUDIO.md).
  auto tell=[&](const std::string&text,int ms=1400){editor.say(text);noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(ms);uiDirty=true;};
  auto studioState=[&]()->StudioState&{if(!editor.studio)editor.studio=std::make_shared<StudioState>();return *editor.studio;};
  auto studioRefresh=[&]{
    auto&s=studioState();studioCard=studioCardRoot(studioLocalCard,s.storage);s.cardReady=!studioCard.empty();
    s.takes=s.cardReady?scanStudioTakes(studioSessionFolder(studioCard,s.activeSession)):std::vector<StudioTake>{};
    s.take=std::clamp(s.take,0,std::max(0,int(s.takes.size())-1));s.sessionState=scanStudioSessions(studioBankRoot);uiDirty=true;
  };
  auto studioSave=[&](int slot,std::string&why){studioRefresh();if(player.active())player.stop();bool ok=saveStudioSession(studioState(),studioBankRoot,studioCard,slot,why);studioRefresh();return ok;};
  // STUDIO profiler: one background analysis at a time; it writes profile.txt beside the take.
  std::thread profiler;std::atomic<float> profileProgress{0};std::atomic<bool> profileCancel{false},profileDone{false};
  StudioProfile profileResult;std::string profileError;
  auto stopProfiler=[&]{
    if(profiler.joinable()){profileCancel=true;profiler.join();}
    profileCancel=false;profileDone=false;if(editor.studio)editor.studio->profiling=false;
  };
  auto startProfiler=[&](const std::string&take,const std::string&folder){
    stopProfiler();auto&s=studioState();
    s.profiling=true;s.profileReady=false;s.profileTake=take;s.profileError.clear();s.profileProgress=0;profileProgress=0;
    profiler=std::thread([&profileResult,&profileError,&profileProgress,&profileCancel,&profileDone,folder]{
      StudioProfile r;std::string why;bool ok=analyseTake(folder+"/mix.wav",r,&profileProgress,&profileCancel,why);
      if(ok)if(FILE*f=fopen((folder+"/profile.txt").c_str(),"w")){auto t=profileText(r);fwrite(t.data(),1,t.size(),f);fflush(f);fclose(f);}
      profileResult=std::move(r);profileError=ok?std::string():why;profileDone.store(true,std::memory_order_release);
    });
  };
  // STUDIO background jobs (a master, a remix, an export): one at a time, with progress.
  struct Job { std::thread thread; std::atomic<float> progress{0}; std::atomic<bool> done{false}, cancel{false}; bool ok=false; std::string error; std::function<void(bool,const std::string&)> after; } job;
  auto startJob=[&](const std::string&label,std::function<bool(std::atomic<float>&,std::atomic<bool>&,std::string&)> work,std::function<void(bool,const std::string&)> after){
    auto&s=studioState();
    if(job.thread.joinable()){tell("BUSY");return;}
    s.busy=true;s.busyLabel=label;s.busyProgress=0;job.progress=0;job.done=false;job.cancel=false;job.after=std::move(after);
    job.thread=std::thread([&job,work]{std::string why;bool ok=work(job.progress,job.cancel,why);job.ok=ok;job.error=why;job.done.store(true,std::memory_order_release);});
  };
  auto takeFolder=[&]()->std::string{auto&s=studioState();if(!s.cardReady||s.take>=int(s.takes.size()))return {};return (std::filesystem::path(studioSessionFolder(studioCard,s.activeSession))/s.takes[s.take].name).string();};
  // The highest numbered "<prefix>N.wav" in a take folder (empty: none), and the next free number.
  auto numbered=[](const std::string&folder,const std::string&prefix,int&next)->std::string{
    int best=0;std::error_code ec;
    for(auto&e:std::filesystem::directory_iterator(folder,ec)){auto n=e.path().filename().string();
      if(n.size()>prefix.size()+4&&n.compare(0,prefix.size(),prefix)==0&&n.substr(n.size()-4)==".wav"){int v=atoi(n.c_str()+prefix.size());best=std::max(best,v);}}
    next=best+1;return best?prefix+std::to_string(best)+".wav":std::string();
  };
  auto readValue=[](const std::string&path,const std::string&key,float fallback){std::ifstream f(path);std::string line;while(std::getline(f,line))if(line.rfind(key+"=",0)==0)return std::strtof(line.c_str()+key.size()+1,nullptr);return fallback;};
  auto readText=[](const std::string&path,const std::string&key){std::ifstream f(path);std::string line;while(std::getline(f,line))if(line.rfind(key+"=",0)==0)return line.substr(key.size()+1);return std::string();};
  auto masterLine=[&](const std::string&folder,const std::string&name){
    auto txt=folder+"/"+name.substr(0,name.size()-4)+".txt";char b[160];
    std::snprintf(b,sizeof b,"%s: %.1f LUFS, %.1f DBTP, PLR %.1f, SET BY %s",name.substr(0,name.size()-4).c_str(),readValue(txt,"integrated",0),readValue(txt,"true_peak",0),readValue(txt,"plr",0),readText(txt,"bound_by").c_str());
    std::string line=b;for(auto&c:line)c=char(std::toupper((unsigned char)c));return line;
  };
  auto refreshTakeFiles=[&]{
    auto&s=studioState();auto folder=takeFolder();if(folder.empty())return;int next;
    s.latestMaster=numbered(folder,"master-",next);s.latestRemix=numbered(folder,"remix-",next);
    if(!s.latestMaster.empty()){auto txt=folder+"/"+s.latestMaster.substr(0,s.latestMaster.size()-4)+".txt";s.masterLoudness=readValue(txt,"integrated",-14);s.masterStatus=masterLine(folder,s.latestMaster);s.masterSignature=readText(txt,"signature");}
    else{s.masterStatus.clear();s.masterSignature.clear();}
    if(s.latestRemix.empty())s.plan.source=0;
  };
  // USB DIRECT: the FX engine as a plain pass-through (no effects, full level, transport running).
  FxRack directRack;directRack.levels.fill(100);directRack.running=true;bool directSubmitted=false;
  // USB DRIVE: a card still given to a computer (the app restarted) is picked up, never mounted under it.
  if(usbDriveInserted())studioState().drive=true;
  auto driveCheck=std::chrono::steady_clock::now();
  // ---- HARVESTER: the engine, the card's archive and the audition (docs/HARVESTER.md).
  Harvester harvester;
  bool harvestActive=false,harvestReady=false;uint64_t harvestSeen=~0ull;
  std::string harvestCard,harvestPreparedCard;std::vector<std::string> harvestPreparedDns;
  auto harvestCheckAt=std::chrono::steady_clock::now();
#ifdef AMALTHEA_BRICK
  const std::string harvestHelpers="/mnt/UDISK/amalthea-linux/harvester";
#else
  const std::string harvestHelpers=(std::filesystem::path(projectPath).parent_path()/"harvester-helper").string();
#endif
  auto harvestDns=[&]{
#ifdef AMALTHEA_BRICK
    return wifiDns;
#else
    return wifiDns.empty()?std::vector<std::string>{"1.1.1.1","8.8.8.8"}:wifiDns;
#endif
  };
  // Why nothing can be harvested right now (empty: ready). Mounts the card when it is there.
  auto harvestCheck=[&]()->bool{
    auto&h=*editor.harvest;std::string problem,status;
    if(editor.studio&&editor.studio->drive)problem="USB DRIVE IS ON";
    else{
      harvestCard=studioCardRoot(studioLocalCard,status);
      if(harvestCard.empty())problem="NO SD CARD";
#ifdef AMALTHEA_BRICK
      else if(editor.wifiView.link!=WifiView::Connected||wifiDns.empty())problem="NO WI-FI";
      else if(std::time(nullptr)<1735689600)problem="SETTING THE CLOCK";   // 2025: certificates check out from here
#endif
    }
    if(problem!=h.problem){h.problem=problem;uiDirty=true;}
    return problem.empty();
  };
  auto harvestPrepare=[&]()->bool{
    auto dns=harvestDns();
    if(harvestReady&&harvestPreparedCard==harvestCard&&harvestPreparedDns==dns)return true;
    tell("GETTING READY",4000);
    Harvester::Environment env;env.cardRoot=harvestCard;env.helperRoot=harvestHelpers;env.dns=dns;
    if(const char*y=std::getenv("AMALTHEA_YTDLP"))env.ytDlp=y;
    env.entropy=uint64_t(std::chrono::steady_clock::now().time_since_epoch().count())^editor.entropy;
    std::string why;
    harvestReady=harvester.prepare(env,why);
    if(!harvestReady){tell(why,2000);return false;}
    harvestPreparedCard=harvestCard;harvestPreparedDns=dns;
    editor.harvest->youtube=harvester.youtube();noticeUntil=std::chrono::steady_clock::now();uiDirty=true;
    return true;
  };
  auto harvestStopAudition=[&]{auto&h=*editor.harvest;if(h.playingTile>=0||h.playingEntry>=0){player.stop();h.playingTile=h.playingEntry=-1;uiDirty=true;}};
  // ---- GRANOLA: the samples (loaded off the UI thread), the picker's shelves and audition, the
  // audio's state and LIFEBLOOD over the six tracks (docs/GRANOLA.md).
  std::array<std::shared_ptr<const GranolaSample>,GranolaTracks> granolaSamples{};
  // HUMUS tracks: their SAMPLE 2 (the second looper's), loaded as the first is (a load's track + GranolaTracks).
  std::array<std::shared_ptr<const GranolaSample>,GranolaTracks> granolaSamples2{};std::array<std::string,GranolaTracks> granolaFailed2{};
  std::array<std::shared_ptr<GranolaInstrument>,GranolaTracks> granolaInstruments{};   // the SYNTH tracks' engines, played live by BALLSY
  // HOLOS tracks: their racks, made on a thread (one at a time) whenever a track's structure or the key changes.
  std::array<std::shared_ptr<HolosRack>,GranolaTracks> granolaRacks{};
  struct GranolaRackJob { std::thread thread; std::atomic<bool> done{false}; std::shared_ptr<HolosRack> rack; HolosPatch patch; int track=0,root=0,scale=0; uint64_t build=0,serial=0; ~GranolaRackJob(){if(thread.joinable())thread.join();} };
  std::unique_ptr<GranolaRackJob> granolaRackJob;
  std::array<uint64_t,GranolaTracks> granolaRackBuilt{};uint64_t granolaRackSerial=0;
  std::shared_ptr<const GranolaSample> granolaPicked;   // the audition's sample (Enter keeps it)
  struct GranolaJob { std::thread thread; std::atomic<bool> done{false}; std::shared_ptr<GranolaSample> sample; std::string path,error; bool keep=false; int track=0; uint64_t reload=0; ~GranolaJob(){if(thread.joinable())thread.join();} };
  std::unique_ptr<GranolaJob> granolaJob;
  // SYNTH tracks: their line rendered by the hybrid on a thread, one track at a time, a moment after the last edit.
  struct GranolaSynthJob { std::thread thread; std::atomic<bool> done{false}; std::shared_ptr<GranolaSample> sample; std::shared_ptr<GranolaInstrument> instrument; std::vector<GranolaNote> steps; int ticks=0,track=0; uint64_t serial=0; std::shared_ptr<const CorpusCreature> creature; bool whole=false; int root=0; ~GranolaSynthJob(){if(thread.joinable())thread.join();} };
  std::unique_ptr<GranolaSynthJob> granolaSynthJob;
  std::array<uint64_t,GranolaTracks> granolaSynthWanted{},granolaSynthDone{};std::array<bool,GranolaTracks> granolaWasSynth{},granolaWasLil{};
  // CORPUS: the creature each track's sound was rendered from, whether all its notes were there, the key then; whether the store was asked.
  std::array<std::shared_ptr<const CorpusCreature>,GranolaTracks> granolaBred{};std::array<bool,GranolaTracks> granolaBredWhole{},granolaAsked{};std::array<int,GranolaTracks> granolaBredRoot{};
  std::array<std::chrono::steady_clock::time_point,GranolaTracks> granolaSynthAt{};
  // Loads waiting their turn, one at a time: a session brings up to six; a newer audition
  // replaces one still waiting.
  struct GranolaWant { std::string path; bool keep; int track; };
  std::deque<GranolaWant> granolaQueue;
  uint64_t granolaSeenRevision=~0ull,granolaSeenBrowse=0,granolaSeenAudition=0,granolaSeenLoad=0;
  bool trackerNetworkDue=false,trackerNetworkActive=false;   // the TRACKER's LIFEBLOOD (Y)
  bool granolaActive=false,granolaNetworkDue=false;std::array<uint64_t,GranolaTracks> granolaSeenHeads{},granolaSeenReload{};
  auto granolaAuditionAt=std::chrono::steady_clock::now();bool granolaAuditionDue=false;
  const auto granolaBankRoot=(std::filesystem::path(projectPath).parent_path()/"granola-session-slots").string();
  auto granolaScan=[&]{
    auto&g=*editor.granola;std::string status;g.shelves.clear();g.problem.clear();
    std::string card=studioCardRoot(studioLocalCard,status);
    if(card.empty()){g.problem="NO SD CARD";return;}
    namespace fs=std::filesystem;std::error_code ec;
    g.shelves=cardShelves(card);
    if(g.shelves.empty())g.problem="NO SAMPLES";
    // A track's sample the sort just moved: its new place (by file name). The picker opens in the
    // selected track's folder, on its sample, when it has one.
    for(auto&t:g.track){
      if(t.path.empty()||fs::exists(t.path,ec))continue;
      const auto file=fs::path(t.path).filename();
      for(auto&s:g.shelves)for(auto&en:s.entries)if(fs::path(en.path).filename()==file){t.path=en.path;goto moved;}
      moved:;
    }
    if(editor.page==Page::GranolaPicker){
      const auto&own=g.pickSecond?g.track[size_t(g.selected)].path2:g.track[size_t(g.selected)].path;
      for(int s=0;s<int(g.shelves.size());++s)for(int k=0;k<int(g.shelves[size_t(s)].entries.size());++k)
        if(!own.empty()&&g.shelves[size_t(s)].entries[size_t(k)].path==own){g.shelf=s;g.entry=k;g.pickFolder=false;}
    }
    g.shelf=std::clamp(g.shelf,0,std::max(0,int(g.shelves.size())-1));
    g.entry=g.shelves.empty()?0:std::clamp(g.entry,0,std::max(0,int(g.shelves[size_t(g.shelf)].entries.size())-1));
  };
  auto granolaStartJob=[&](const std::string&path,bool keep,int track){
    granolaJob=std::make_unique<GranolaJob>();auto*job=granolaJob.get();job->path=path;job->keep=keep;job->track=track;job->reload=editor.granola->reload[size_t(track%GranolaTracks)];
    job->thread=std::thread([job]{job->sample=granolaLoad(job->path,job->error);job->done=true;});
  };
  auto granolaKeep=[&](std::shared_ptr<const GranolaSample> s,int track){
    auto&g=*editor.granola;
    if(track>=GranolaTracks){auto&t=g.track[size_t(track-GranolaTracks)];granolaSamples2[size_t(track-GranolaTracks)]=s;t.path2=s->path;++g.revision;uiDirty=true;return;}   // (SAMPLE 2)
    auto&t=g.track[size_t(track)];
    if(t.synth||t.holos||t.chown||t.knossos||t.luna||t.thrifty){t.path=s->path;return;}   // (switched to SYNTH, HOLOS or CHOWN while it loaded: kept for SAMPLE)
    granolaSamples[size_t(track)]=s;t.path=s->path;if(!t.weasel&&!t.atom&&!t.testy&&!t.circuits&&!t.garden&&!t.audrey&&!t.lyra&&!t.humus)t.name=s->name;t.seconds=s->seconds();t.peaks=s->peaks;   // (WEASEL, ATOMSMASH, TESTY and CIRCUITS keep their recipe's name: the sample is their TAPE)
    g.heads[size_t(track)]++;
    ++g.revision;uiDirty=true;
  };
  auto granolaWant=[&](const std::string&path,bool keep,int track){
    if(!keep)granolaQueue.erase(std::remove_if(granolaQueue.begin(),granolaQueue.end(),[](const GranolaWant&w){return !w.keep;}),granolaQueue.end());
    else granolaQueue.erase(std::remove_if(granolaQueue.begin(),granolaQueue.end(),[&](const GranolaWant&w){return w.keep&&w.track==track;}),granolaQueue.end());
    granolaQueue.push_back({path,keep,track});
  };
  // A GRANOLA session: the file, its LIFEBLOOD, then the samples, one by one.
  auto granolaSave=[&](int slot,std::string&why)->bool{
    auto&g=*editor.granola;
    static const LifebloodSession none{};
    // During PERF the session is saved as it was before PERF began (PERF is never kept).
    bool ok;
    if(g.perf){auto copy=g;LifebloodSession net=editor.granolaLifeblood?*editor.granolaLifeblood:none;granolaPerfUndone(copy,&net);ok=saveGranola(copy,net,granolaBankRoot,slot,why);}
    else ok=saveGranola(g,editor.granolaLifeblood?*editor.granolaLifeblood:none,granolaBankRoot,slot,why);
    if(ok)g.activeSession=slot;
    g.sessionState=scanGranola(granolaBankRoot);
    return ok;
  };
  // A sample the session names that is no longer where it was (the HARVESTER's samples moved into their
  // characters' folders in build 113): the file of the same name anywhere under SAMPLES.
  // (The card is walked once, at the first such sample, for the whole load.)
  auto granolaFind=[&](std::string&path,std::map<std::string,std::string>&index,bool&indexed){
    namespace fs=std::filesystem;std::error_code ec;
    if(path.empty()||fs::exists(path,ec))return;
    if(!indexed){
      indexed=true;std::string status,card=studioCardRoot(studioLocalCard,status);if(card.empty())return;
      for(fs::recursive_directory_iterator it(fs::path(card)/"AMALTHEA"/"SAMPLES",fs::directory_options::skip_permission_denied,ec),end;it!=end&&!ec;it.increment(ec))
        if(it->is_regular_file(ec))index.emplace(it->path().filename().string(),it->path().string());
    }
    auto at=index.find(fs::path(path).filename().string());if(at!=index.end())path=at->second;
  };
  // A session's GRANOLA just loaded into the state: its samples found and loaded anew, its SYNTH tracks rendered.
  auto granolaAfterLoad=[&]{
    auto&g=*editor.granola;
    granolaPerfDrop(g);   // (a session loaded is the new state: PERF ends with nothing to restore)
    {std::map<std::string,std::string> index;bool indexed=false;
     for(auto&tr:g.track){granolaFind(tr.path,index,indexed);granolaFind(tr.path2,index,indexed);}
     for(int k=0;k<GranolaSnapshots;k++)if(g.stored[size_t(k)])for(auto&tr:g.snapshots[size_t(k)].track)granolaFind(tr.path,index,indexed);}
    granolaQueue.clear();granolaPicked.reset();granola.audition(nullptr);
    for(int t=0;t<GranolaTracks;t++){
      granolaSamples[size_t(t)].reset();granolaSamples2[size_t(t)].reset();granolaFailed2[size_t(t)].clear();granolaBred[size_t(t)].reset();granolaBredWhole[size_t(t)]=false;g.heads[size_t(t)]++;
      auto&tr=g.track[size_t(t)];granolaWasSynth[size_t(t)]=tr.synth;granolaSynthWanted[size_t(t)]=granolaSynthDone[size_t(t)]=~0ull;
      tr.steps.clear();tr.stepTicks=0;
      granolaWasLil[size_t(t)]=tr.lilliput;
      if(!tr.synth&&!tr.lilliput&&!tr.path.empty())granolaWant(tr.path,true,t);
    }
    ++g.revision;
  };
  auto granolaLoadSession=[&](int slot){
    auto&g=*editor.granola;std::string why;
    LifebloodSession network;
    if(!loadGranola(g,network,granolaBankRoot,slot,why)){tell(why);return;}
    editor.forgetUndo();
    // LIFEBLOOD: the session's network on the six tracks (a session without one starts it blank).
    if(network.network.inputs!=GranolaTracks){uint32_t seed=network.seed;lifebloodSetInputs(network.network,GranolaTracks,0x3f,seed);network.seed=seed;}
    network.network.generation=++editor.lbGeneration;
    *editor.granolaLifeblood=network;editor.lbBypass=false;
    granolaAfterLoad();
    g.activeSession=slot;++g.revision;granolaNetworkDue=true;
    tell("GRANOLA SESSION "+std::to_string(slot+1)+" LOADED");
  };
  // A GRANOLA no longer there (left, or + on SESSIONS): its samples, engines and racks go, and the jobs
  // still running are waited for and dropped, so the next one starts as after a restart.
  // ---- SPEAKERS: the shown appliance's session (PARLIAMENT's, for its seats too; the TRACKER's outside the
  // appliances) against the outputs there are: the map for its tab and its tracks' OUT, the route for the audio.
  std::array<std::string,BluetoothSpeakers> btAddress{},btName{};auto btNamesAt=std::chrono::steady_clock::now();
  uint8_t btSeen=0;bool outboxSeen=false,speakersPublished=false;SpeakerRoute routeSeen;
  auto speakersWork=[&]{
    static const SpeakerSettings none;
    const SpeakerSettings *s=editor.inOrchestra()&&editor.orchestra?&editor.orchestra->speakers:editor.inParliament()&&editor.parliament?&editor.parliament->speakers
      :editor.inGranola()&&editor.granola?&editor.granola->speakers:editor.inDrumatic()&&editor.drumatic?&editor.drumatic->speakers
      :editor.inArsonist()&&editor.arsonist?&editor.arsonist->speakers:editor.inAttic()&&editor.attic?&editor.attic->speakers
      :editor.inPlexus()&&editor.plexus?&editor.plexus->speakers:editor.inUniverse()&&editor.universe?&editor.universe->speakers
      :editor.inVault()&&editor.vault?&editor.vault->speakers
      :editor.inFireflies()&&editor.fireflies?&editor.fireflies->speakers
      :editor.inSeance()&&editor.seance?&editor.seance->speakers
      :editor.inTracker()?&editor.trackerSpeakers:&none;
    // Every appliance offers the OUTBOX 8 (the bottom port turns host once no computer is attached; FX RACK and
    // LIFEBLOOD take the host role themselves, and so does PLEXUS: what it loops comes in there).
    // (USB AUDIO off: never, and the port stays a computer's.)
    effects.allowUsb(editor.device.usbAudio);
    outboxDevice.want(editor.device.usbAudio&&(editor.inGranola()||editor.inDrumatic()||editor.inArsonist()||editor.inAttic()||editor.inUniverse()||editor.inVault()||editor.inFireflies()||editor.inSeance()||editor.inParliament()||!editor.inAppliance()));
    {   // SETTINGS > USB: whatever is on the port, by its name (an FM1 firmware, the 12-STEP, DUELER, another Brick)
      const bool shown=editor.page==Page::Device&&editor.deviceTab==SettingsUsb&&editor.device.usbAudio;
      outboxDevice.look(shown);
      if(shown){
        const auto f=outboxDevice.found();const bool computer=f.name.empty()&&outboxDevice.port()==1;
        const std::string name=computer?"COMPUTER":f.name,detail=computer?"":f.detail;
        if(name!=editor.usbName||detail!=editor.usbDetail){editor.usbName=name;editor.usbDetail=detail;uiDirty=true;}
      }else{editor.usbName.clear();editor.usbDetail.clear();}
    }
    const uint8_t playing=bluetoothAudio().playing();
    const auto now=std::chrono::steady_clock::now();
    if(playing!=btSeen||now>=btNamesAt){   // the speakers' addresses and names (each second, and as one comes or goes)
      btNamesAt=now+std::chrono::seconds(1);btSeen=playing;
      std::array<std::string,BluetoothSpeakers> a{},n{};
      if(playing)for(const auto&d:bluetooth.status().found)if(d.audio&&d.speaker>=0&&d.speaker<BluetoothSpeakers){a[size_t(d.speaker)]=d.address;n[size_t(d.speaker)]=d.name;}
      btAddress=a;btName=n;
    }
    SpeakerPresence p;
    p.outbox=outboxDevice.present();p.outboxSpeakers=editor.device.outboxSpeakers?editor.device.outboxSpeakers:0xff;
    for(int k=0;k<BluetoothSpeakers;k++)if(playing>>k&1){p.btAddress[size_t(k)]=btAddress[size_t(k)].empty()?"SPEAKER "+std::to_string(k+1):btAddress[size_t(k)];p.btName[size_t(k)]=btName[size_t(k)];}
    if(p.outbox!=outboxSeen){outboxSeen=p.outbox;tell(p.outbox?"OUTBOX 8 CONNECTED":"OUTBOX 8 DISCONNECTED",1400);}
    auto m=speakerResolve(*s,p);
    m.outboxStatus=p.outbox?outboxDevice.status():std::string();
    auto same=[](const SpeakerMap&x,const SpeakerMap&y){
      if(x.outputs.size()!=y.outputs.size()||x.present!=y.present||x.align!=y.align||x.alignSet!=y.alignSet||x.brickQuiet!=y.brickQuiet||x.bluetooth!=y.bluetooth||x.outboxStatus!=y.outboxStatus)return false;
      for(size_t k=0;k<x.outputs.size();k++){const auto&a=x.outputs[k],&b=y.outputs[k];if(a.key!=b.key||a.device!=b.device||a.channel!=b.channel||a.set!=b.set)return false;}
      return true;
    };
    if(!same(m,editor.speakerMap)){editor.speakerMap=m;uiDirty=true;}
    const auto r=speakerRoute(m);
    auto routeSame=[](const SpeakerRoute&a,const SpeakerRoute&b){return a.brick==b.brick&&a.outbox==b.outbox&&a.bt==b.bt&&a.present==b.present&&a.alignFrames==b.alignFrames&&a.brickQuiet==b.brickQuiet;};
    if(!speakersPublished||!routeSame(r,routeSeen)){speakerPublish(r);routeSeen=r;speakersPublished=true;}
  };
  uint64_t granolaBorn=0;
  auto granolaForget=[&]{
    granolaJob.reset();granolaSynthJob.reset();granolaRackJob.reset();granolaQueue.clear();granolaPicked.reset();
    granolaSamples={};granolaSamples2={};granolaFailed2={};granolaInstruments={};granolaRacks={};granolaRackBuilt={};
    granolaSynthWanted={};granolaSynthDone={};granolaWasSynth={};granolaWasLil={};granolaAuditionDue=false;granolaBred={};granolaBredWhole={};granolaBredRoot={};
    for(int k=0;k<GranolaTracks;k++)if(granolaAsked[size_t(k)]){granolaAsked[size_t(k)]=false;CorpusStore::get().rest(k);}
  };
  auto granolaWork=[&]{
    // GRANOLA offers the OUTBOX 8: the bottom port turns host once no computer is attached.
    // (PARLIAMENT hosts GRANOLA: it works while PARLIAMENT is open, its seats or not; parliamentWork does the rest)
    const bool hosted=editor.inParliament();
    if((!editor.inGranola()&&!hosted)||!editor.granola){
      if(granolaActive){
        granolaActive=false;granola.audition(nullptr);granolaPicked.reset();granolaQueue.clear();
        granola.setLifeblood(nullptr);if(!editor.inParliament()){effects.setSource(nullptr);effects.activate(false);}granola.activate(false);
        GranolaState stopped;if(editor.granola){stopped=*editor.granola;stopped.playAll(false);}granola.submit(stopped,granolaSamples,granolaInstruments,granolaRacks,granolaSamples2);
        if(!editor.granola)granolaForget();   // (left: nothing of it is kept, so it comes back blank)
      }
      return;
    }
    auto&g=*editor.granola;
    if(granolaExitSave&&!hosted){
      granolaExitSave=false;std::string why=SessionsFull;const int slot=sessionSlotFor(g.activeSession,g.sessionSlot,scanGranola(granolaBankRoot));
      if(slot>=0&&granolaSave(slot,why)){tell("GRANOLA SESSION "+std::to_string(slot+1)+" SAVED");editor.leaveAppliance();uiDirty=syncNeeded=true;return;}
      editor.exitStage=Editor::ExitStage::None;tell(why);
    }
    if(g.born!=granolaBorn){granolaBorn=g.born;granolaForget();granola.audition(nullptr);granolaActive=false;}   // (a new GRANOLA)
    if(!granolaActive){granolaActive=true;granolaSeenRevision=~0ull;granolaSeenBrowse=g.browse;++g.browse;granolaSeenLoad=g.load;granolaSeenAudition=g.audition;granolaSeenHeads.fill(~0ull);granolaSeenReload=g.reload;granola.activate(true);g.sessionState=scanGranola(granolaBankRoot);}
    // SPEAKERS: LIFEBLOOD's lanes follow the tracks' OUTs (its field draws them while any track plays off 1-2).
    if(!hosted){
      std::array<uint8_t,GranolaTracks> outs{};decltype(editor.lbLaneNames) names;
      for(int k=0;k<GranolaTracks;k++){outs[size_t(k)]=uint8_t(trackOutHeard(g.track[size_t(k)].out,editor.speakerMap.present));names[size_t(k)]=trackOutName(outs[size_t(k)]);}
      const bool lanes=SpeakerTracks::spreads(outs.data(),GranolaTracks,editor.speakerMap.present);const uint8_t mask=0x3f;
      if(editor.lbLanes!=lanes||editor.lbLaneMask!=mask||editor.lbLaneNames!=names){editor.lbLanes=lanes;editor.lbLaneMask=mask;editor.lbLaneNames=names;uiDirty=true;}
    }
    // LIFEBLOOD (Y): a plug-in over the six tracks, no USB involved, until GRANOLA is left.
    if(hosted)granola.setLifeblood(nullptr);
    else if(g.lifeblood){effects.setSource(&granola);if(!effects.active())granolaNetworkDue=true;granola.setLifeblood(effects.active()?&effects:nullptr);}
    else{granola.setLifeblood(nullptr);if(effects.active())effects.activate(false);effects.setSource(nullptr);}
    if(g.browse!=granolaSeenBrowse){granolaSeenBrowse=g.browse;granolaScan();g.sessionState=scanGranola(granolaBankRoot);uiDirty=true;}
    if(g.sessionRequest&&!hosted){
      int request=g.sessionRequest;g.sessionRequest=0;std::string why;
      if(request==1)granolaLoadSession(g.sessionSlot);
      else if(granolaSave(g.sessionSlot,why))tell("GRANOLA SESSION "+std::to_string(g.sessionSlot+1)+" SAVED");else tell(why);
    }
    auto now=std::chrono::steady_clock::now();
    // The audition follows the cursor, once it rests for a moment.
    if(g.audition!=granolaSeenAudition){granolaSeenAudition=g.audition;granolaAuditionDue=true;granolaAuditionAt=now+std::chrono::milliseconds(g.auditionPath.empty()?0:220);}
    if(granolaAuditionDue&&now>=granolaAuditionAt){
      granolaAuditionDue=false;
      if(g.auditionPath.empty()){granola.audition(nullptr);}
      else if(granolaPicked&&granolaPicked->path==g.auditionPath)granola.audition(granolaPicked);
      else granolaWant(g.auditionPath,false,g.selected);
    }
    if(g.load!=granolaSeenLoad){
      granolaSeenLoad=g.load;granola.audition(nullptr);
      if(granolaPicked&&granolaPicked->path==g.loadPath){granolaKeep(granolaPicked,g.loadTrack);granolaPicked.reset();}
      else granolaWant(g.loadPath,true,g.loadTrack);
      g.auditionPath.clear();
    }
    if(granolaJob&&granolaJob->done){
      granolaJob->thread.join();auto job=std::move(granolaJob);
      if(!job->sample){
        if(job->keep&&job->track>=GranolaTracks){granolaFailed2[size_t(job->track-GranolaTracks)]=job->path;granolaSamples2[size_t(job->track-GranolaTracks)].reset();++g.revision;}   // (SAMPLE 2: not asked for again)
        else if(job->keep){auto&t=g.track[size_t(job->track)];t.peaks.clear();t.seconds=0;granolaSamples[size_t(job->track)].reset();++g.revision;}
        tell((job->keep?"TRACK "+std::to_string(job->track%GranolaTracks+1)+": ":std::string())+job->error,1800);
      }
      else if(job->keep&&job->track>=GranolaTracks){if(job->path==g.track[size_t(job->track-GranolaTracks)].path2)granolaKeep(job->sample,job->track);}   // (SAMPLE 2, still wanted)
      // (a snapshot recalled since, with another sample on the track: this one is no longer wanted)
      else if(job->keep&&job->reload!=g.reload[size_t(job->track)]&&job->path!=g.track[size_t(job->track)].path){}
      else if(job->keep)granolaKeep(job->sample,job->track);
      else{granolaPicked=job->sample;if(editor.page==Page::GranolaPicker&&g.auditionPath==job->path)granola.audition(granolaPicked);}
    }
    // A snapshot set a track's sample: load it (none: the track falls silent).
    for(int k=0;k<GranolaTracks;k++){
      const size_t i=size_t(k);if(g.reload[i]==granolaSeenReload[i])continue;
      granolaSeenReload[i]=g.reload[i];auto&tr=g.track[i];if(tr.synth||tr.lilliput)continue;
      if(tr.path.empty()){granolaSamples[i].reset();tr.peaks.clear();tr.seconds=0;++g.revision;uiDirty=true;}
      else if(!granolaSamples[i]||granolaSamples[i]->path!=tr.path)granolaWant(tr.path,true,k);
    }
    // HUMUS: each track's SAMPLE 2 as it names it (a session, a snapshot or undo may change it); none, or not HUMUS: let go.
    for(int k=0;k<GranolaTracks;k++){
      const size_t i=size_t(k);const auto&tr=g.track[i];const std::string want=tr.humus?tr.path2:std::string();
      if(want.empty()){if(granolaSamples2[i]){granolaSamples2[i].reset();++g.revision;}continue;}
      if(granolaSamples2[i]&&granolaSamples2[i]->path==want)continue;
      if(granolaSamples2[i]){granolaSamples2[i].reset();++g.revision;}
      if(granolaFailed2[i]==want)continue;
      const int slot=k+GranolaTracks;
      const bool asked=(granolaJob&&granolaJob->keep&&granolaJob->track==slot&&granolaJob->path==want)||std::any_of(granolaQueue.begin(),granolaQueue.end(),[&](const GranolaWant&w){return w.keep&&w.track==slot&&w.path==want;});
      if(!asked)granolaWant(want,true,slot);
    }
    if(!granolaJob&&!granolaQueue.empty()){auto w=granolaQueue.front();granolaQueue.pop_front();granolaStartJob(w.path,w.keep,w.track);}
    // SOURCE: SAMPLE <-> SYNTH, and the SYNTH tracks' renders.
    for(int k=0;k<GranolaTracks;k++){
      auto&tr=g.track[size_t(k)];const size_t i=size_t(k);
      if(tr.synth!=granolaWasSynth[i]||tr.lilliput!=granolaWasLil[i]){   // (SOURCE: SAMPLE, SYNTH or LILLIPUT, which needs neither)
        granolaWasSynth[i]=tr.synth;granolaWasLil[i]=tr.lilliput;granolaSamples[i].reset();granolaInstruments[i].reset();granolaBred[i].reset();tr.peaks.clear();tr.seconds=0;++g.revision;
        if(tr.synth)granolaSynthDone[i]=~0ull;else if(!tr.lilliput&&!tr.path.empty())granolaWant(tr.path,true,k);
      }
      if(tr.synth&&tr.synthSerial!=granolaSynthWanted[i]){granolaSynthWanted[i]=tr.synthSerial;granolaSynthAt[i]=now+std::chrono::milliseconds(160);}
    }
    if(granolaSynthJob&&granolaSynthJob->done){
      granolaSynthJob->thread.join();auto job=std::move(granolaSynthJob);auto&tr=g.track[size_t(job->track)];
      if(tr.synth&&job->sample){
        // CORPUS: the same creature with more of its notes ready: what plays it goes on (it finds them by itself).
        const uint64_t bred=job->creature?job->creature->key:0;const auto&before=granolaBred[size_t(job->track)];const bool same=bred&&before&&before->key==bred&&granolaSynthDone[size_t(job->track)]==job->serial&&granolaInstruments[size_t(job->track)]&&granolaBredRoot[size_t(job->track)]==job->root;
        granolaSamples[size_t(job->track)]=job->sample;if(!same)granolaInstruments[size_t(job->track)]=job->instrument;
        granolaBred[size_t(job->track)]=job->creature;granolaBredWhole[size_t(job->track)]=job->whole;granolaBredRoot[size_t(job->track)]=job->root;
        tr.seconds=job->sample->seconds();tr.peaks=job->sample->peaks;
        tr.steps=std::move(job->steps);tr.stepTicks=job->ticks;granolaSynthDone[size_t(job->track)]=job->serial;++g.revision;
      }
    }
    // CORPUS: what its tracks wait for (its thread starts with the first of them, and only then looks at the samples).
    {
      GranolaState::Corpus c;bool any=false;auto&store=CorpusStore::get();
      for(int k=0;k<GranolaTracks;k++){
        auto&tr=g.track[size_t(k)];auto&bred=granolaBred[size_t(k)];if(!tr.corpus())bred.reset();
        if(tr.heard!=(bred?bred->key:0)){   // (undo and snapshots bring back a track, not what it plays now)
          tr.heard=bred?bred->key:0;tr.heardRecipe=bred?bred->recipe:0;for(int r=0;r<CorpusRoles;r++)tr.parents[size_t(r)]=bred?bred->parent(r):std::string();uiDirty=true;
        }
        if(!tr.corpus()||!tr.syn.wish.seed){if(granolaAsked[size_t(k)]){granolaAsked[size_t(k)]=false;store.rest(k);}continue;}
        any=true;store.open();store.want(k,tr.syn.wish);granolaAsked[size_t(k)]=true;
        if(tr.heard!=tr.syn.wish.key())c.waiting|=uint8_t(1u<<k);
      }
      if(any){
        const auto v=store.view();c.files=v.files;c.measured=v.measured;c.barren=v.barren;
        for(int k=0;k<GranolaTracks;k++)if(c.waiting>>k&1){const auto key=g.track[size_t(k)].syn.wish.key();c.progress[size_t(k)]=uint8_t(store.find(key)?94:v.key==key?int(v.progress*90):0);}   // (bred: its line is being rendered)
      }
      if(!(c==g.corpus)){g.corpus=c;uiDirty=true;}
      granolaFitSetting(g);
      if(any&&store.lost())tell("A CREATURE COULD NOT BE KEPT",1800);
    }
    if(!granolaSynthJob)
      for(int k=0;k<GranolaTracks;k++){
        auto&tr=g.track[size_t(k)];const size_t i=size_t(k);
        // CORPUS: its creature first; until it is there the track plays on as it was, and others render.
        std::shared_ptr<const CorpusCreature> creature;
        if(tr.corpus()){
          const bool wanted=granolaSynthDone[i]!=granolaSynthWanted[i]||(granolaBred[i]&&!granolaBredWhole[i]&&granolaBred[i]->whole());
          if(!wanted||now<granolaSynthAt[i])continue;
          creature=CorpusStore::get().find(tr.syn.wish.key());if(!creature)continue;
        }
        else if(!tr.synth||granolaSynthDone[i]==granolaSynthWanted[i]||now<granolaSynthAt[i])continue;
        granolaSynthJob=std::make_unique<GranolaSynthJob>();auto*job=granolaSynthJob.get();job->track=k;job->serial=granolaSynthWanted[i];job->creature=creature;job->whole=creature&&creature->whole();job->root=g.root;
        job->thread=std::thread([job,syn=tr.syn,root=g.root,scale=g.scale]{float level=1;job->sample=granolaRenderSynth(syn,root,scale,job->steps,job->ticks,&level);if(job->sample)job->instrument=GranolaInstrument::make(syn,root,level,scale);job->done=true;});
        break;
      }
    // HOLOS: a rack for each HOLOS track whose structure (or the key) is not the rack's
    if(granolaRackJob&&granolaRackJob->done){
      granolaRackJob->thread.join();auto job=std::move(granolaRackJob);const size_t i=size_t(job->track);
      if(g.track[i].holos&&job->rack){granolaRacks[i]=job->rack;granolaRackBuilt[i]=job->build;++g.revision;}
    }
    for(int k=0;k<GranolaTracks;k++)if(!g.track[size_t(k)].holos&&granolaRacks[size_t(k)]){granolaRacks[size_t(k)].reset();++g.revision;}
    if(!granolaRackJob)
      for(int k=0;k<GranolaTracks;k++){
        auto&tr=g.track[size_t(k)];const size_t i=size_t(k);
        if(!tr.holos||!tr.holSeed)continue;
        const auto&rk=granolaRacks[i];
        if(rk&&granolaRackBuilt[i]==tr.holBuild&&rk->root()==((g.root%12)+12)%12&&rk->scale()==g.scale)continue;
        granolaRackJob=std::make_unique<GranolaRackJob>();auto*job=granolaRackJob.get();
        job->track=k;job->patch=tr.hol;job->root=g.root;job->scale=g.scale;job->build=tr.holBuild;job->serial=++granolaRackSerial;
        job->thread=std::thread([job]{job->rack=HolosRack::make(job->patch,job->root,job->scale,job->serial);job->done=true;});
        break;
      }
    g.rendering=granolaSynthJob!=nullptr;
    g.loading=(granolaJob&&granolaJob->keep)||std::any_of(granolaQueue.begin(),granolaQueue.end(),[](const GranolaWant&w){return w.keep;});
    if(editor.page!=Page::GranolaPicker&&granola.auditioning()&&g.auditionPath.empty())granola.audition(nullptr);
    if(g.revision!=granolaSeenRevision||g.heads!=granolaSeenHeads){granolaSeenRevision=g.revision;granolaSeenHeads=g.heads;granola.submit(g,granolaSamples,granolaInstruments,granolaRacks,granolaSamples2);}
    granola.report(g);
  };
  // DRUMATIC: a rack for each row (built off the audio thread), the session files, LIFEBLOOD over the rows.
  struct DrumaticRackJob { std::thread thread; std::atomic<bool> done{false}; std::shared_ptr<HolosRack> rack; HolosPatch patch; int row=0,root=0,scale=0; uint64_t build=0,serial=0; ~DrumaticRackJob(){if(thread.joinable())thread.join();} };
  std::unique_ptr<DrumaticRackJob> drumaticRackJob;uint64_t drumaticRackSerial=0;
  std::array<std::shared_ptr<HolosRack>,DrumaticRows> drumaticRacks{};std::array<uint64_t,DrumaticRows> drumaticRackBuilt{};
  bool drumaticActive=false;uint64_t drumaticSeenRevision=~0ull,drumaticBorn=0;
  const auto drumaticBankRoot=(std::filesystem::path(projectPath).parent_path()/"drumatic-session-slots").string();
  auto drumaticSave=[&](int slot,std::string&why)->bool{
    auto&d=*editor.drumatic;static const LifebloodSession none{};
    bool ok=saveDrumatic(d,editor.drumaticLifeblood?*editor.drumaticLifeblood:none,drumaticBankRoot,slot,why);
    if(ok)d.activeSession=slot;
    d.sessionState=scanDrumatic(drumaticBankRoot);
    return ok;
  };
  auto drumaticLoad=[&](int slot){
    auto&d=*editor.drumatic;std::string why;LifebloodSession network;
    if(!loadDrumatic(d,network,drumaticBankRoot,slot,why)){tell(why);return;}
    editor.forgetUndo();
    if(network.network.inputs!=DrumaticRows){uint32_t seed=network.seed;lifebloodSetInputs(network.network,DrumaticRows,0xff,seed);network.seed=seed;}
    network.network.generation=++editor.lbGeneration;
    if(!editor.drumaticLifeblood)editor.drumaticLifeblood=std::make_shared<LifebloodSession>();
    *editor.drumaticLifeblood=network;editor.lbBypass=false;
    d.activeSession=slot;++d.revision;granolaNetworkDue=true;
    tell("DRUMATIC SESSION "+std::to_string(slot+1)+" LOADED");
  };
  auto drumaticWork=[&]{
    const bool hosted=editor.inParliament();
    if((!editor.inDrumatic()&&!hosted)||!editor.drumatic){
      if(drumaticActive){
        drumaticActive=false;drumatic.setLifeblood(nullptr);if(!editor.inParliament()){effects.setSource(nullptr);effects.activate(false);}
        DrumaticState stopped;if(editor.drumatic){stopped=*editor.drumatic;stopped.playAll(false);}
        drumatic.submit(stopped,drumaticRacks);drumatic.activate(false);
        if(!editor.drumatic){drumaticRackJob.reset();drumaticRacks={};drumaticRackBuilt={};}   // (left: it comes back blank)
      }
      return;
    }
    auto&d=*editor.drumatic;
    if(drumaticExitSave&&!hosted){
      drumaticExitSave=false;std::string why=SessionsFull;const int slot=sessionSlotFor(d.activeSession,d.sessionSlot,scanDrumatic(drumaticBankRoot));
      if(slot>=0&&drumaticSave(slot,why)){tell("DRUMATIC SESSION "+std::to_string(slot+1)+" SAVED");editor.leaveAppliance();uiDirty=syncNeeded=true;return;}
      editor.exitStage=Editor::ExitStage::None;tell(why);
    }
    if(d.born!=drumaticBorn){drumaticBorn=d.born;drumaticRackJob.reset();drumaticRacks={};drumaticRackBuilt={};drumaticActive=false;}   // (a new DRUMATIC: left, or + on SESSIONS)
    if(!drumaticActive){drumaticActive=true;drumaticSeenRevision=~0ull;drumatic.activate(true);d.sessionState=scanDrumatic(drumaticBankRoot);}
    // LIFEBLOOD (Y): a plug-in over the eight rows until DRUMATIC is left.
    if(hosted)drumatic.setLifeblood(nullptr);
    else if(d.lifeblood){effects.setSource(&drumatic);if(!effects.active())granolaNetworkDue=true;drumatic.setLifeblood(effects.active()?&effects:nullptr);}
    else{drumatic.setLifeblood(nullptr);if(effects.active())effects.activate(false);effects.setSource(nullptr);}
    if(d.sessionRequest&&!hosted){
      int request=d.sessionRequest;d.sessionRequest=0;std::string why;
      if(request==1)drumaticLoad(d.sessionSlot);
      else if(drumaticSave(d.sessionSlot,why))tell("DRUMATIC SESSION "+std::to_string(d.sessionSlot+1)+" SAVED");else tell(why);
    }
    if(drumaticRackJob&&drumaticRackJob->done){
      drumaticRackJob->thread.join();auto job=std::move(drumaticRackJob);const size_t i=size_t(job->row);
      if(job->rack){drumaticRacks[i]=job->rack;drumaticRackBuilt[i]=job->build;++d.revision;}
    }
    if(!drumaticRackJob)
      for(int k=0;k<DrumaticRows;k++){
        auto&row=d.row[size_t(k)];const size_t i=size_t(k);
        if(!row.seed)continue;
        const auto&rk=drumaticRacks[i];
        if(rk&&drumaticRackBuilt[i]==row.build&&rk->root()==((d.root%12)+12)%12&&rk->scale()==d.scale)continue;
        drumaticRackJob=std::make_unique<DrumaticRackJob>();auto*job=drumaticRackJob.get();
        job->row=k;job->patch=row.hol;job->root=d.root;job->scale=d.scale;job->build=row.build;job->serial=++drumaticRackSerial;
        job->thread=std::thread([job]{job->rack=HolosRack::make(job->patch,job->root,job->scale,job->serial);job->done=true;});
        break;
      }
    if(d.revision!=drumaticSeenRevision){drumaticSeenRevision=d.revision;drumatic.submit(d,drumaticRacks);}
    drumatic.report(d);
  };
  // ARSONIST: the packs (mapped once, on a thread, kept while the app runs), the session files, the audio's copy.
  struct ArsonistPackJob { std::thread thread; std::atomic<bool> done{false}; std::shared_ptr<ArsonistPacks> packs; ~ArsonistPackJob(){if(thread.joinable())thread.join();} };
  std::unique_ptr<ArsonistPackJob> arsonistPackJob;std::shared_ptr<ArsonistPacks> arsonistPacks;
  bool arsonistActive=false;uint64_t arsonistSeenRevision=~0ull,arsonistBorn=0;uint32_t arsonistSeenEnd=0;ArsonistFeed arsonistFeedState;
  const auto arsonistBankRoot=(std::filesystem::path(projectPath).parent_path()/"arsonist-session-slots").string();
  auto arsonistSave=[&](int slot,std::string&why)->bool{
    auto&s=*editor.arsonist;
    bool ok=saveArsonist(s,arsonistBankRoot,slot,why);
    if(ok)s.activeSession=slot;
    s.sessionState=scanArsonist(arsonistBankRoot);
    return ok;
  };
  auto arsonistLoad=[&](int slot){
    auto&s=*editor.arsonist;std::string why;ArsonistState loaded;
    if(!loadArsonist(loaded,arsonistBankRoot,slot,why)){tell(why);return;}
    editor.forgetUndo();
    // The session's music and sounds; the editor's cursors, the card's state and the transport stay this state's.
    loaded.sessionSlot=s.sessionSlot;loaded.sessionState=s.sessionState;loaded.born=s.born;loaded.packsMissing=s.packsMissing;loaded.missing=s.missing;
    loaded.playing=false;loaded.revision=s.revision+1;loaded.cue=s.cue+1;loaded.cueSection=0;loaded.activeSession=slot;
    s=loaded;
    tell("ARSONIST SESSION "+std::to_string(slot+1)+" LOADED");
  };
  auto arsonistWork=[&]{
    const bool hosted=editor.inParliament();
    if((!editor.inArsonist()&&!hosted)||!editor.arsonist){
      if(arsonistActive){
        arsonistActive=false;
        ArsonistState stopped;if(editor.arsonist){stopped=*editor.arsonist;stopped.playing=false;}
        arsonist.submit(stopped);arsonist.activate(false);
      }
      if(!editor.arsonist){   // (left: its samples too)
        if(arsonistPackJob&&arsonistPackJob->done)arsonistPackJob.reset();
        arsonistPacks.reset();
      }
      return;
    }
    auto&s=*editor.arsonist;
    if(arsonistExitSave&&!hosted){
      arsonistExitSave=false;std::string why=SessionsFull;const int slot=sessionSlotFor(s.activeSession,s.sessionSlot,scanArsonist(arsonistBankRoot));
      if(slot>=0&&arsonistSave(slot,why)){tell("ARSONIST SESSION "+std::to_string(slot+1)+" SAVED");editor.leaveAppliance();uiDirty=syncNeeded=true;return;}
      editor.exitStage=Editor::ExitStage::None;tell(why);
    }
    if(!arsonistPacks&&!arsonistPackJob){
      arsonistPackJob=std::make_unique<ArsonistPackJob>();auto*job=arsonistPackJob.get();
      job->thread=std::thread([job]{job->packs=arsonistLoadPacks(arsonistPackDir());job->done=true;});
    }
    if(arsonistPackJob&&arsonistPackJob->done){
      arsonistPackJob->thread.join();arsonistPacks=arsonistPackJob->packs;arsonistPackJob.reset();
      arsonist.setPacks(arsonistPacks);
    }
    if(arsonistPacks){s.packsMissing=!arsonistPacks->any();s.missing=arsonistPacks->missing;}
    if(s.born!=arsonistBorn){arsonistBorn=s.born;arsonistActive=false;}   // (a new ARSONIST: left, or + on SESSIONS)
    if(!arsonistActive){arsonistActive=true;arsonistSeenRevision=~0ull;arsonistFeedState=ArsonistFeed{};arsonist.activate(true);s.sessionState=scanArsonist(arsonistBankRoot);if(arsonistPacks)arsonist.setPacks(arsonistPacks);}
    if(s.sessionRequest&&!hosted){
      int request=s.sessionRequest;s.sessionRequest=0;std::string why;
      if(request==1)arsonistLoad(s.sessionSlot);
      else if(arsonistSave(s.sessionSlot,why))tell("ARSONIST SESSION "+std::to_string(s.sessionSlot+1)+" SAVED");else tell(why);
    }
    arsonistFeed(arsonist,s,arsonistFeedState);   // (MANUAL's song of snapshots: each row's sound sent ahead, build 155)
    const int was=s.nowSection;const double wasStep=s.nowStep;
    arsonist.report(s);
    if(s.ended!=arsonistSeenEnd){arsonistSeenEnd=s.ended;if(s.playing&&!hosted){s.playing=false;++s.revision;}uiDirty=true;}
    if(s.playing&&(s.nowSection!=was||int(s.nowStep)!=int(wasStep)))uiDirty=true;   // (the song strip and the fretboard move)
  };
  // ATTIC: the session files, the patch sent to the audio (an engine built here when its shape changes), PLAY, the
  // field's live values back. Eight channels while an OUTBOX 8 streams, else two.
  bool atticActive=false;uint64_t atticSeenRevision=~0ull,atticBorn=0;uint32_t atticSeenMorph=0;int atticChannels=2;
  // LOAD's audition: the sample under its cursor, sent once the cursor has rested a moment (a sample is read whole)
  uint64_t atticSeenAudition=0,atticAuditionLast=0;auto atticAuditionSince=std::chrono::steady_clock::now();
  const auto atticBankRoot=(std::filesystem::path(projectPath).parent_path()/"attic-session-slots").string();
  auto atticSave=[&](int slot,std::string&why)->bool{
    auto&s=*editor.attic;
    bool ok;
    if(editor.atticPerfOn()&&editor.atticPerf->base){AtticState kept=s;atticPerfRestore(kept,*editor.atticPerf->base);ok=saveAttic(kept,atticBankRoot,slot,why);}   // (PERF: the machine as it was before it)
    else ok=saveAttic(s,atticBankRoot,slot,why);
    if(ok)s.activeSession=slot;
    s.sessionState=scanAttic(atticBankRoot);
    return ok;
  };
  auto atticLoad=[&](int slot){
    auto&s=*editor.attic;std::string why;AtticState loaded;
    if(!loadAttic(loaded,atticBankRoot,slot,why)){tell(why);return;}
    editor.forgetUndo();
    editor.atticPerf.reset();if(editor.page==Page::AtticPerf)editor.page=Page::AtticChain;   // (a session loaded is the new state: PERF ends with nothing to restore)
    // The session's machine; the editor's cursors and the card's state stay this state's; nothing plays.
    loaded.sessionSlot=s.sessionSlot;loaded.sessionState=s.sessionState;loaded.born=s.born;loaded.selected=s.selected;
    loaded.playing=false;loaded.revision=s.revision+1;loaded.morphSerial=s.morphSerial;loaded.activeSession=slot;
    loaded.trace=s.trace;loaded.traceAt=s.traceAt;loaded.channels=s.channels;
    loaded.selected=std::clamp(loaded.selected,0,std::max(0,int(loaded.patch.chain.size())-1));loaded.row=std::min(s.row,0);
    s=loaded;
    tell("ATTIC SESSION "+std::to_string(slot+1)+" LOADED");
  };
  editor.atticAsyncDraws=true;   // (ATTIC's draws on a worker thread: atticPoll lands them)
  // PLAY's RECORD: a take armed when the editor asks for one (takeAsk); when that PLAY's RECORD goes off, or the minute
  // is full, the take is written to the card (AMALTHEA/SAMPLES/ATTIC) and the module plays it, a step of the undo
  // history. A RECORD left on another way (a snapshot, a session, undo) is switched off: only a press starts a take.
  const AtticState*takeState=nullptr,*takeSeenFor=nullptr;int takeIndex=-1;std::string takeSource;uint64_t takeSeenAsk=0;
  auto atticTakeWork=[&](AtticState&s){
    const auto&pd=atticKind(AkPlay);const int rs=atticSlot(pd,atticParamIndex(pd,"record"));
    auto recording=[&](int k){return k>=0&&k<int(s.patch.chain.size())&&s.patch.chain[size_t(k)].kind==AkPlay&&s.patch.chain[size_t(k)].v[size_t(rs)]>0.5f;};
    auto finish=[&]{
      int rate=0;const auto st=atticTakeCollect(rate);
      const bool mine=takeState==&s;const int at=takeIndex;const std::string src=takeSource;
      takeState=nullptr;takeIndex=-1;
      if(rate<=0||st.size()<size_t(rate/4)*2){tell("TAKE TOO SHORT");return;}   // (under a quarter of a second)
      std::string status;const auto card=studioCardRoot(studioLocalCard,status);
      if(card.empty()){tell("NO SD CARD");return;}
      if(rate!=harvest::OutputRate){tell("TAKE NOT SAVED");return;}
      namespace fs=std::filesystem;std::error_code ec;
      const fs::path dir=fs::path(card)/"AMALTHEA"/"SAMPLES"/"ATTIC";fs::create_directories(dir,ec);
      char name[64];const std::time_t now=std::time(nullptr);std::tm tm{};localtime_r(&now,&tm);
      std::strftime(name,sizeof name,"TAKE %Y-%m-%d %H-%M-%S.wav",&tm);
      const std::string path=(dir/name).string();std::string why;
      if(!harvest::writeWav24(path,st,why)){tell(why);return;}
      tell("TAKE SAVED");
      if(mine&&at<int(s.patch.chain.size())&&s.patch.chain[size_t(at)].kind==AkPlay&&s.patch.chain[size_t(at)].source==src){
        auto give=[&]{auto&q=s.patch.chain[size_t(at)];q.source=path;q.v[size_t(rs)]=0;++s.revision;};
        if(editor.attic.get()==&s){++editor.undoDepth;editor.recorded(Action::Enter,give);--editor.undoDepth;}else give();
      }
      uiDirty=true;
    };
    if(takeSeenFor!=&s){takeSeenFor=&s;takeSeenAsk=s.takeAsk;}
    if(s.takeAsk!=takeSeenAsk){
      const bool asked=s.takeAsk>takeSeenAsk;takeSeenAsk=s.takeAsk;   // (a session loaded brings its own count: no press)
      if(asked&&recording(s.takeIndex)){
        if(atticTakeArmed())finish();
        atticTakeArm(60);takeState=&s;takeIndex=s.takeIndex;takeSource=s.patch.chain[size_t(takeIndex)].source;
      }
    }
    if(takeState==&s&&(!recording(takeIndex)||atticTakeFull()))finish();
    bool strays=false;
    for(int k=0;k<int(s.patch.chain.size());++k)if(recording(k)&&!(takeState==&s&&k==takeIndex)){s.patch.chain[size_t(k)].v[size_t(rs)]=0;strays=true;}
    if(strays){++s.revision;uiDirty=true;}
    if(takeState==&s&&editor.page==Page::AtticChain)uiDirty=true;   // (the seconds counted on RECORD's button)
  };
  auto atticWork=[&]{
    if(editor.atticPoll())uiDirty=true;
    if(!editor.inAttic()||!editor.attic||editor.inParliament()){   // (a seated ATTIC: atticRackWork)
      if(atticActive){atticActive=false;attic.transport(false,0);attic.activate(false);}
      return;
    }
    auto&s=*editor.attic;
    if(atticExitSave){
      atticExitSave=false;std::string why=SessionsFull;const int slot=sessionSlotFor(s.activeSession,s.sessionSlot,scanAttic(atticBankRoot));
      if(slot>=0&&atticSave(slot,why)){tell("ATTIC SESSION "+std::to_string(slot+1)+" SAVED");editor.leaveAppliance();uiDirty=syncNeeded=true;return;}
      editor.exitStage=Editor::ExitStage::None;tell(why);
    }
    if(s.born!=atticBorn){atticBorn=s.born;atticActive=false;attic.restart();}   // (a new ATTIC: entered, or + on SESSIONS)
    if(!atticActive){atticActive=true;atticSeenRevision=~0ull;atticSeenMorph=s.morphSerial;s.sessionState=scanAttic(atticBankRoot);attic.activate(true);}
    if(s.sessionRequest){
      int request=s.sessionRequest;s.sessionRequest=0;std::string why;
      if(request==1)atticLoad(s.sessionSlot);
      else if(atticSave(s.sessionSlot,why))tell("ATTIC SESSION "+std::to_string(s.sessionSlot+1)+" SAVED");else tell(why);
    }
    atticTakeWork(s);
    // SPEAKERS: a channel for each one some output plays (the session's SPEAKERS tab), up to ATTIC's eight: the lowest.
    uint16_t lanes=0;int channels=0;
    for(int c=0;c<SpeakerChannels&&channels<8;c++)if(editor.speakerMap.present>>c&1){lanes|=uint16_t(1u<<c);channels++;}
    if(!channels){lanes=3;channels=2;}
    attic.setOutputs(lanes);
    // PERFORMANCE: the page's gates to the audio (none while it is off), each lane's gate back to the page
    if(editor.atticPerfOn()){auto&pf=*editor.atticPerf;pf.channels=lanes;attic.gates(pf.mode,pf.pace,pf.serial,pf.held);}
    else attic.gates(-1,.5f,0,0);
    if(editor.atticPerf){
      const uint64_t r=attic.gateLevels();bool moved=false;
      for(int k=0;k<AtticPerfLanes;k++){const uint8_t v=uint8_t(r>>(8*k));if(editor.atticPerf->level[size_t(k)]!=v){editor.atticPerf->level[size_t(k)]=v;moved=true;}}
      if(moved&&editor.page==Page::AtticPerf)uiDirty=true;
    }
    if(channels!=s.routeChannels&&s.routeChannels>0)tell(channels>2?std::to_string(channels)+" CHANNELS":"STEREO",1400);
    if(s.routeChannels!=channels){   // ROUTING follows the speakers there are: every route drawn again for them, and
      // every module given units for the speakers added (the patch drawn before they came: a unit a speaker)
      s.routeChannels=channels;
      atticCoverSpeakers(s.patch,channels,s.seed^uint32_t(channels*0x9e3779b1u),s.budget);
      atticDrawRoutes(s.patch,s.routing,channels,s.seed^uint32_t(channels*0x27d4eb2du));++s.revision;
    }
    if(s.audition!=atticAuditionLast){atticAuditionLast=s.audition;atticAuditionSince=std::chrono::steady_clock::now();}
    const bool auditionDue=s.audition!=atticSeenAudition&&std::chrono::steady_clock::now()-atticAuditionSince>=std::chrono::milliseconds(s.loading?220:0);
    if(s.revision!=atticSeenRevision||s.morphSerial!=atticSeenMorph||channels!=atticChannels||auditionDue){
      const bool morph=s.morphSerial!=atticSeenMorph;
      atticSeenRevision=s.revision;atticSeenMorph=s.morphSerial;atticChannels=channels;atticSeenAudition=s.audition;
      attic.submit(s,channels,morph);
    }
    attic.transport(s.playing,s.level);
    attic.report(s);
  };
  // PARLIAMENT's ATTICs: each its patch and PLAY to its engine in the rack (PARLIAMENT's gate holds it to the bar);
  // the one open shows its live values. Two channels each.
  bool atticRackActive=false;uint64_t atticRackBorn=0;
  std::array<uint64_t,AtticRackTracks> rackSeenRevision{},rackSeenAudition{};std::array<uint32_t,AtticRackTracks> rackSeenMorph{};
  auto atticRackWork=[&]{
    if(!editor.inParliament()||!editor.parliament){
      if(atticRackActive){atticRackActive=false;for(int t=0;t<AtticRackTracks;++t)atticRack.track(t).transport(false,0);atticRack.activate(false);}
      return;
    }
    auto&p=*editor.parliament;
    if(p.born!=atticRackBorn){atticRackBorn=p.born;atticRackActive=false;}
    if(!atticRackActive){
      atticRackActive=true;
      for(int t=0;t<AtticRackTracks;++t){atticRack.track(t).restart();rackSeenRevision[size_t(t)]=~0ull;rackSeenMorph[size_t(t)]=p.attic[size_t(t)]?p.attic[size_t(t)]->morphSerial:0;}
      atticRack.activate(true);
    }
    for(int t=0;t<AtticRackTracks;++t){
      auto&a=p.attic[size_t(t)];
      if(!a)continue;
      auto&au=atticRack.track(t);
      au.setKey(p.root,scaleMask(p.scale));   // (in PARLIAMENT's key and scale, with the other seats)
      au.setTempo(float(p.tempo));   // (CLONE on PARLIAMENT's tempo)
      if(a.get()==editor.attic.get())atticTakeWork(*a);   // (the seat being edited: its RECORD)
      if(a->routeChannels!=2){a->routeChannels=2;atticDrawRoutes(a->patch,a->routing,2,a->seed^0x27d4eb2du);++a->revision;}   // (a seat plays two)
      if(a->revision!=rackSeenRevision[size_t(t)]||a->morphSerial!=rackSeenMorph[size_t(t)]||a->audition!=rackSeenAudition[size_t(t)]){   // (LOAD's audition too)
        const bool morph=a->morphSerial!=rackSeenMorph[size_t(t)];
        rackSeenRevision[size_t(t)]=a->revision;rackSeenMorph[size_t(t)]=a->morphSerial;rackSeenAudition[size_t(t)]=a->audition;
        au.submit(*a,2,morph);
      }
      atticRack.mix(t,a->pan,a->delaySend,a->reverbSend);   // (after the patch: they go with its MORPH)
      au.transport(a->playing&&!a->patch.chain.empty(),a->level);
      au.report(*a);
    }
  };
  // PLEXUS: the loop read out of the memory for a snapshot or a session.
  // The loop as it is (null: none). False: still to be read; asked again on the next turn.
  auto plexusLoopOf=[&](PlexusState&s,PlexusUnit&u,std::shared_ptr<const PlexusLoop>&out){
    if(!s.commands.empty())return false;
    if(auto has=plexusKept(s,s.report.loopId)){out=has;return true;}
    u.ask();return u.given(out);
  };
  auto plexusStores=[&](PlexusState&s,PlexusUnit&u,bool seat){   // the snapshots asked for, each with its loop
    while(!s.store.empty()){
      std::shared_ptr<const PlexusLoop> loop;if(!plexusLoopOf(s,u,loop))return;
      const int slot=s.store.front();s.store.erase(s.store.begin());
      int64_t unwritten=s.report.unwritten;   // (both of PARLIAMENT's loopers may still fill their memory)
      if(seat&&editor.parliament)for(auto&a:editor.parliament->plexus)if(a&&a.get()!=&s)unwritten+=a->report.unwritten;
      const bool room=!loop||plexusKept(s,loop->id)||plexusRoomFor(unwritten);
      if(!room||!plexusStore(s,slot,loop))tell("MEMORY FULL",1800);else if(!seat)tell("SNAPSHOT "+std::to_string(slot+1)+" STORED",1200);
      uiDirty=true;
    }
  };
  // Each seated PLEXUS's loop in its state, for PARLIAMENT's session (parliamentSave lets them go).
  std::array<bool,PlexusRackTracks> plexusSeatRead{};
  auto plexusSeatsReady=[&]{
    auto&p=*editor.parliament;bool all=true;
    for(int t=0;t<PlexusRackTracks;++t){
      auto&a=p.plexus[size_t(t)];if(!a||p.seatOf(PkPlexus,t)<0||plexusSeatRead[size_t(t)])continue;
      std::shared_ptr<const PlexusLoop> loop;
      if(!a->store.empty()||!plexusLoopOf(*a,plexusRack.unit(t),loop)){all=false;continue;}
      a->now.loop=loop;plexusSeatRead[size_t(t)]=true;
    }
    if(all)plexusSeatRead.fill(false);
    return all;
  };
  // The appliance: its session files, the setup and the presses sent to the audio, the panel's report back.
  bool plexusActive=false;uint64_t plexusBorn=0;
  const auto plexusBankRoot=(std::filesystem::path(projectPath).parent_path()/"plexus-session-slots").string();
  auto plexusSave=[&](int slot,std::shared_ptr<const PlexusLoop> loop,std::string&why){
    auto&s=*editor.plexus;s.now.loop=std::move(loop);
    const bool ok=savePlexus(s,plexusBankRoot,slot,why);s.now.loop=nullptr;
    if(ok)s.activeSession=slot;
    s.sessionState=scanPlexus(plexusBankRoot);
    return ok;
  };
  // (the time since the last turn of the main loop, for AUTO)
  auto plexusClock=[]{return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();};
  double plexusTurn=0,plexusTurnAt=plexusClock();
  auto plexusWork=[&]{
    if(!editor.inPlexus()||!editor.plexus||editor.inParliament()){   // (a seated PLEXUS: plexusRackWork)
      if(plexusActive){plexusActive=false;plexus.activate(false);if(!editor.inParliament())effects.activate(false);syncNeeded=true;}
      return;
    }
    const auto keep=editor.plexus;auto&s=*keep;auto&u=plexus.unit();
    if(s.born!=plexusBorn){plexusBorn=s.born;plexusActive=false;u.restart();}   // (a new PLEXUS: entered, or + on SESSIONS)
    if(!plexusActive){plexusActive=true;s.sessionState=scanPlexus(plexusBankRoot);plexus.activate(true);}
    // The port: a computer keeps the card while USB DRIVE is on
    const bool hears=editor.device.usbAudio&&!(editor.studio&&editor.studio->drive);
    if(effects.active()!=hears)effects.activate(hears);
    plexus.listen(s.now);
    u.submit(s);u.report(s);
    if(editor.plexusHold(plexusClock())|plexusAutoTick(s,plexusTurn))uiDirty=true;
    plexusStores(s,u,false);
    if(plexusExitSave||s.sessionRequest>1){
      std::shared_ptr<const PlexusLoop> loop;std::string why;
      if(s.store.empty()&&plexusLoopOf(s,u,loop)){
        const bool leave=plexusExitSave;const int slot=leave?sessionSlotFor(s.activeSession,s.sessionSlot,scanPlexus(plexusBankRoot)):s.sessionSlot;
        plexusExitSave=false;s.sessionRequest=0;
        if(slot<0)why=SessionsFull;const bool ok=slot>=0&&plexusSave(slot,loop,why);
        if(ok)tell("PLEXUS SESSION "+std::to_string(slot+1)+" SAVED");else tell(why);
        if(leave){if(ok){editor.leaveAppliance();uiDirty=syncNeeded=true;return;}editor.exitStage=Editor::ExitStage::None;}
      }
    }else if(s.sessionRequest==1){
      s.sessionRequest=0;std::string why;const int slot=s.sessionSlot;
      if(loadPlexus(s,plexusBankRoot,slot,why)){editor.forgetUndo();s.activeSession=slot;tell("PLEXUS SESSION "+std::to_string(slot+1)+" LOADED");}
      else tell(why);
    }
    // what is plugged in, for INPUT
    const int state=hears?audio.stats.usbState.load():0,count=state==1||state==4?std::clamp(audio.stats.usbChannels.load(),1,16):0;
    const bool one=state==4||count==1;const int tracks=one&&count?1:count;
    const std::string name=tracks?fm1Name(audio.stats.usbFirmware):"";
    if(tracks!=s.inputTracks||name!=s.inputName||one!=s.inputStereo){
      if(tracks&&(!s.inputTracks||name!=s.inputName))tell(name+" CONNECTED",1400);else if(!tracks&&s.inputTracks)tell(s.inputName+" DISCONNECTED",1400);
      s.inputTracks=tracks;s.inputName=name;s.inputStereo=one;
      for(int k=0;k<16;k++)s.inputNames[size_t(k)]="TRACK "+std::to_string(k+1);
    }
    plexus.meters(s.inputMeter);
  };
  // PARLIAMENT's PLEXUSes: each its setup and its presses to its looper in the rack; the gate holds PLAY to the bar.
  bool plexusRackActive=false;uint64_t plexusRackBorn=0;
  auto plexusRackWork=[&]{
    if(!editor.inParliament()||!editor.parliament){if(plexusRackActive){plexusRackActive=false;plexusSeatRead.fill(false);plexusRack.activate(false);}return;}
    auto&p=*editor.parliament;
    if(p.born!=plexusRackBorn){plexusRackBorn=p.born;plexusRackActive=false;}
    if(!plexusRackActive){plexusRackActive=true;for(int t=0;t<PlexusRackTracks;++t)plexusRack.unit(t).restart();plexusRack.activate(true);}
    for(int t=0;t<PlexusRackTracks;++t){
      auto&a=p.plexus[size_t(t)];if(!a)continue;
      auto&u=plexusRack.unit(t);
      if(a->stick!=0&&a.get()!=editor.plexus.get()){a->stick=0;++a->moves;}   // (the stick is the open seat's pedal only)
      plexusRack.mix(t,a->now);u.submit(*a);u.report(*a);
      if(a.get()==editor.plexus.get()&&editor.plexusHold(plexusClock()))uiDirty=true;
      if(plexusAutoTick(*a,plexusTurn)&&a.get()==editor.plexus.get())uiDirty=true;
      plexusStores(*a,u,true);
    }
  };
  // UNIVERSE: the patch to its engine whenever it changed, PLAY, and what its knobs and lamps do back to the rack.
  bool universeActive=false;uint64_t universeBorn=0,universeSeen=~0ull;
  const auto universeBankRoot=(std::filesystem::path(projectPath).parent_path()/"universe-session-slots").string();
  auto universeWork=[&]{
    if(!editor.inUniverse()||!editor.universe||editor.inParliament()){   // (a seated UNIVERSE: universeRackWork)
      if(universeActive){universeActive=false;universe.transport(false,0);universe.activate(false);}
      return;
    }
    const auto keep=editor.universe;auto&s=*keep;
    auto save=[&](int slot,std::string&why){const bool ok=saveUniverse(s,universeBankRoot,slot,why);if(ok)s.activeSession=slot;s.sessionState=scanUniverse(universeBankRoot);return ok;};
    if(universeExitSave){
      universeExitSave=false;std::string why=SessionsFull;const int slot=sessionSlotFor(s.activeSession,s.sessionSlot,scanUniverse(universeBankRoot));
      if(slot>=0&&save(slot,why)){tell("UNIVERSE SESSION "+std::to_string(slot+1)+" SAVED");editor.leaveAppliance();uiDirty=syncNeeded=true;return;}
      editor.exitStage=Editor::ExitStage::None;tell(why);
    }
    if(s.born!=universeBorn){universeBorn=s.born;universeActive=false;universe.restart();}   // (a new UNIVERSE: entered, or + on SESSIONS)
    if(!universeActive){universeActive=true;universeSeen=~0ull;s.sessionState=scanUniverse(universeBankRoot);universe.activate(true);}
    if(s.sessionRequest){
      const int request=s.sessionRequest,slot=s.sessionSlot;s.sessionRequest=0;std::string why;
      if(request==1){if(loadUniverse(s,universeBankRoot,slot,why)){editor.forgetUndo();s.activeSession=slot;tell("UNIVERSE SESSION "+std::to_string(slot+1)+" LOADED");}else tell(why);}
      else if(save(slot,why))tell("UNIVERSE SESSION "+std::to_string(slot+1)+" SAVED");else tell(why);
    }
    universe.setKey(s.root,scaleMask(s.scale));
    if(s.revision!=universeSeen&&universe.submit(s))universeSeen=s.revision;   // (false: the last one is still on its way in; asked again)
    universe.transport(s.playing,s.level);universe.report(s);
  };
  // VAULT: its knobs and switches to its synthesizer whenever they changed, PLAY, and what MIDI did back to the panel.
  bool vaultActive=false;uint64_t vaultBorn=0;int vaultNetTempo=0;
  const auto vaultBankRoot=(std::filesystem::path(projectPath).parent_path()/"vault-session-slots").string();
  editor.vaultMidiPath=(std::filesystem::path(projectPath).parent_path()/"vault-midi.amalthea").string();
  for(int m=0;m<vaultMachines();++m){VaultMidi k;if(loadVaultMidi(k,m,editor.vaultMidiPath))vaultMidiKept(m)=std::make_shared<VaultMidi>(k);}   // (KEEP: what new sessions start from)
  const auto vaultMidiFile=editor.vaultMidiPath;
  auto vaultWork=[&]{
    editor.vaultMidiPath=vaultMidiFile;   // (an appliance left takes the editor's words with it)
    const bool alone=editor.inVault()&&editor.vault&&!editor.inParliament(),seats=editor.inParliament()&&editor.parliament&&editor.parliament->count(PkVault)>0;
    const bool flies=editor.inFireflies()&&!editor.inParliament();   // (FIREFLIES takes its chord from a keyboard)
    midiPort.vault=alone||seats||flies;usbMidi.want((alone||seats||flies)&&editor.device.usbAudio);   // (USB AUDIO IN off: the port stays a computer's)
    {const auto name=usbMidi.name();if(name!=editor.vaultUsb){editor.vaultUsb=name;if((alone||seats||flies)&&!name.empty())tell(name,1400);uiDirty=true;}}
    if(!alone){if(vaultActive){vaultActive=false;vault.setLifeblood(nullptr);if(!editor.inParliament()){effects.setSource(nullptr);effects.activate(false);}vault.transport(false);vault.activate(false);}return;}
    const auto keep=editor.vault;auto&s=*keep;
    auto save=[&](int slot,std::string&why){const bool ok=(!editor.vaultLifeblood||saveVaultNetwork(*editor.vaultLifeblood,vaultBankRoot,slot,why))&&saveVault(s,vaultBankRoot,slot,why);if(ok)s.activeSession=slot;s.sessionState=scanVault(vaultBankRoot);return ok;};
    if(vaultExitSave){
      vaultExitSave=false;std::string why=SessionsFull;const int slot=sessionSlotFor(s.activeSession,s.sessionSlot,scanVault(vaultBankRoot));
      if(slot>=0&&save(slot,why)){tell("VAULT SESSION "+std::to_string(slot+1)+" SAVED");editor.leaveAppliance();uiDirty=syncNeeded=true;return;}
      editor.exitStage=Editor::ExitStage::None;tell(why);
    }
    if(s.born!=vaultBorn){vaultBorn=s.born;vaultActive=false;}
    if(!vaultActive){vaultActive=true;s.sessionState=scanVault(vaultBankRoot);vault.restart();vault.activate(true);}
    if(s.sessionRequest){
      const int request=s.sessionRequest,slot=s.sessionSlot;s.sessionRequest=0;std::string why;
      if(request==1){LifebloodSession net;if(loadVaultNetwork(net,vaultBankRoot,slot,why)&&loadVault(s,vaultBankRoot,slot,why)){editor.forgetUndo();editor.vaultNetwork();*editor.vaultLifeblood=std::move(net);editor.vaultLifeblood->network.generation=++editor.lbGeneration;editor.lbBypass=false;editor.lbVertex=LifebloodIn;s.activeSession=slot;editor.page=Page::VaultPanel;tell("VAULT SESSION "+std::to_string(slot+1)+" LOADED");}else tell(why);}
      else if(save(slot,why))tell("VAULT SESSION "+std::to_string(slot+1)+" SAVED");else tell(why);
    }
    {const auto heard=s.view.events;vault.report(s);if(s.view.events!=heard)idle.played=millis();}editor.vaultHeard();if(s.moved)uiDirty=true;
    vault.submit(s,s.scale,s.root);vault.transport(s.playing);
    // LIFEBLOOD (Y): a plug-in over the synthesizer, at VAULT's TEMPO, until VAULT is left.
    if(s.lifeblood){effects.setSource(vault.source());if(!effects.active()||vaultNetTempo!=s.tempo)granolaNetworkDue=true;vaultNetTempo=s.tempo;vault.setLifeblood(effects.active()?&effects:nullptr);}
    else{vault.setLifeblood(nullptr);if(effects.active())effects.activate(false);effects.setSource(nullptr);}
  };
  // PARLIAMENT's VAULTs: four synthesizers, each on its own MIDI channel; SCALE ON keeps a seat in PARLIAMENT's key.
  bool vaultRackActive=false;uint64_t vaultRackBorn=0;
  auto vaultRackWork=[&]{
    if(!editor.inParliament()||!editor.parliament){
      if(vaultRackActive){vaultRackActive=false;for(int t=0;t<VaultRackTracks;++t)vaultRack.track(t).transport(false);vaultRack.activate(false);}
      return;
    }
    auto&p=*editor.parliament;if(p.born!=vaultRackBorn){vaultRackBorn=p.born;vaultRackActive=false;}
    if(!vaultRackActive){vaultRackActive=true;for(int t=0;t<VaultRackTracks;++t)vaultRack.track(t).restart();vaultRack.activate(true);}
    for(int t=0;t<VaultRackTracks;++t){
      auto&a=p.vault[size_t(t)];if(!a)continue;auto&u=vaultRack.track(t);
      u.setTempo(float(p.tempo));{const auto heard=a->view.events;u.report(*a);if(a->view.events!=heard)idle.played=millis();}
      {const auto shown=editor.vault;const bool mode=editor.vaultMode;editor.vault=a;editor.vaultHeard();editor.vault=shown;editor.vaultMode=mode;}
      if(a->moved&&a.get()==editor.vault.get())uiDirty=true;
      u.submit(*a,a->scale>=0?p.scale:-1,p.root,p.scale,p.root);vaultRack.mix(t,a->pan,a->delaySend,a->reverbSend);u.transport(a->playing);
    }
  };
  // FIREFLIES: the group to its engine whenever it changed, PLAY, and where its pulses are back to the ring.
  bool firefliesActive=false;uint64_t firefliesBorn=0;int firefliesNetTempo=0;uint32_t firefliesStarts=midiPort.starts.load(),firefliesStops=midiPort.stops.load();
  const auto firefliesBankRoot=(std::filesystem::path(projectPath).parent_path()/"fireflies-session-slots").string();
  auto firefliesWork=[&]{
    const bool alone=editor.inFireflies()&&editor.fireflies&&!editor.inParliament();
    if(!alone){if(firefliesActive){firefliesActive=false;fireflies.setLifeblood(nullptr);if(!editor.inParliament()){effects.setSource(nullptr);effects.activate(false);}fireflies.transport(false);fireflies.activate(false);}return;}
    const auto keep=editor.fireflies;auto&s=*keep;
    auto save=[&](int slot,std::string&why){const bool ok=(!editor.firefliesLifeblood||saveFirefliesNetwork(*editor.firefliesLifeblood,firefliesBankRoot,slot,why))&&saveFireflies(s,firefliesBankRoot,slot,why);if(ok)s.activeSession=slot;s.sessionState=scanFireflies(firefliesBankRoot);return ok;};
    if(firefliesExitSave){
      firefliesExitSave=false;std::string why=SessionsFull;const int slot=sessionSlotFor(s.activeSession,s.sessionSlot,scanFireflies(firefliesBankRoot));
      if(slot>=0&&save(slot,why)){tell("FIREFLIES SESSION "+std::to_string(slot+1)+" SAVED");editor.leaveAppliance();uiDirty=syncNeeded=true;return;}
      editor.exitStage=Editor::ExitStage::None;tell(why);
    }
    if(s.born!=firefliesBorn){firefliesBorn=s.born;firefliesActive=false;}
    if(!firefliesActive){firefliesActive=true;s.sessionState=scanFireflies(firefliesBankRoot);fireflies.restart();fireflies.activate(true);}
    if(s.sessionRequest){
      const int request=s.sessionRequest,slot=s.sessionSlot;s.sessionRequest=0;std::string why;
      if(request==1){LifebloodSession net;if(loadFirefliesNetwork(net,firefliesBankRoot,slot,why)&&loadFireflies(s,firefliesBankRoot,slot,why)){editor.forgetUndo();editor.firefliesNetwork();*editor.firefliesLifeblood=std::move(net);editor.firefliesLifeblood->network.generation=++editor.lbGeneration;editor.lbBypass=false;editor.firefliesInputs();s.activeSession=slot;editor.page=Page::FirefliesRing;fireflies.restart();tell("FIREFLIES SESSION "+std::to_string(slot+1)+" LOADED");}else tell(why);}
      else if(save(slot,why))tell("FIREFLIES SESSION "+std::to_string(slot+1)+" SAVED");else tell(why);
    }
    // CLOCK: an incoming MIDI clock leads it (tempo, start, stop), as it leads the tracker.
    const bool follow=s.clock&&editor.bluetooth.followClock;s.externalBpm=follow?editor.externalBpm:0;
    {const uint32_t starts=midiPort.starts.load(),stops=midiPort.stops.load();if(follow&&starts!=firefliesStarts&&!s.playing){s.playing=true;++s.revision;}if(follow&&stops!=firefliesStops&&s.playing){s.playing=false;++s.revision;}firefliesStarts=starts;firefliesStops=stops;}
    {const auto heard=s.view.events;fireflies.report(s);if(s.view.events!=heard)idle.played=millis();}
    fireflies.submit(s,s.root,s.scale,s.bpm());fireflies.transport(s.playing);
    // LIFEBLOOD (Y): a plug-in over the pulses, an input each, at its TEMPO, until FIREFLIES is left.
    if(s.lifeblood){effects.setSource(fireflies.source());if(!effects.active()||firefliesNetTempo!=s.bpm())granolaNetworkDue=true;firefliesNetTempo=s.bpm();fireflies.setLifeblood(effects.active()?&effects:nullptr);}
    else{fireflies.setLifeblood(nullptr);if(effects.active())effects.activate(false);effects.setSource(nullptr);}
  };
  // SEANCE: the piece to its helpers whenever the hand moved, PLAY, what they say back, the files.
  bool seanceActive=false;uint64_t seanceBorn=0;
  const auto seanceBankRoot=(std::filesystem::path(projectPath).parent_path()/"seance-session-slots").string();
  auto seanceWork=[&]{
    if(!editor.inSeance()||!editor.seance||editor.inParliament()){if(seanceActive){seanceActive=false;seance.setLifeblood(nullptr);if(!editor.inParliament()){effects.setSource(nullptr);effects.activate(false);}seance.activate(false);}return;}
    const auto keep=editor.seance;auto&s=*keep;
    auto save=[&](int slot,std::string&why){const bool ok=(!editor.seanceLifeblood||saveSeanceNetwork(*editor.seanceLifeblood,seanceBankRoot,slot,why))&&saveSeance(s,seanceBankRoot,slot,why);if(ok)s.activeSession=slot;s.sessionState=scanSeance(seanceBankRoot);return ok;};
    if(seanceExitSave){
      seanceExitSave=false;std::string why=SessionsFull;const int slot=sessionSlotFor(s.activeSession,s.sessionSlot,scanSeance(seanceBankRoot));
      if(slot>=0&&save(slot,why)){tell("SEANCE SESSION "+std::to_string(slot+1)+" SAVED");editor.leaveAppliance();uiDirty=syncNeeded=true;return;}
      editor.exitStage=Editor::ExitStage::None;tell(why);
    }
    if(!seanceActive){seanceActive=true;seanceBorn=s.born;s.sessionState=scanSeance(seanceBankRoot);seance.activate(true);std::string status;const auto card=studioCardRoot(studioLocalCard,status);seance.folder(card.empty()?"":card+"/AMALTHEA/SAMPLES/SEANCE");}
    if(s.born!=seanceBorn){seanceBorn=s.born;s.sessionState=scanSeance(seanceBankRoot);seance.restart();}
    if(s.sessionRequest){
      const int request=s.sessionRequest,slot=s.sessionSlot;s.sessionRequest=0;std::string why;
      if(request==1){LifebloodSession net;if(loadSeanceNetwork(net,seanceBankRoot,slot,why)&&loadSeance(s,seanceBankRoot,slot,why)){editor.forgetUndo();editor.seanceNetwork();*editor.seanceLifeblood=std::move(net);editor.seanceLifeblood->network.generation=++editor.lbGeneration;editor.lbBypass=false;editor.seanceInputs();s.activeSession=slot;editor.page=Page::SeancePiece;seance.restart();tell("SEANCE SESSION "+std::to_string(slot+1)+" LOADED");}else tell(why);}
      else if(save(slot,why))tell("SEANCE SESSION "+std::to_string(slot+1)+" SAVED");else tell(why);
    }
    if(s.keepRequest){s.keepRequest=0;const int k=seance.keep();if(k==SkNothing)tell("NOTHING TO SAVE");else if(k==SkWhenOver)tell("SAVED WHEN IT ENDS",1600);else if(k==SkSaved)tell("SAVED ALREADY");}
    {static auto looked=std::chrono::steady_clock::time_point{};const auto at=std::chrono::steady_clock::now();if(at-looked>=std::chrono::seconds(2)){looked=at;std::string status;const auto card=studioCardRoot(studioLocalCard,status);seance.folder(card.empty()?"":card+"/AMALTHEA/SAMPLES/SEANCE");}}   // (a card put in meanwhile)
    // CONTINUOUS: the next piece is drawn ahead, and follows a moment after this one's end, unless a hand did something meanwhile.
    static uint64_t followsAt=0,followsRevision=0;if(!s.goesOn){s.next.reset();followsAt=0;}else if(!s.next){uint32_t seed=editor.entropy?randomNext(editor.entropy):uint32_t(millis())*2654435761u;auto follows=seanceFresh(s,seed|1u,true);if(follows.sections.empty())follows=seanceFresh(s,seed|1u);s.next=std::make_shared<const SeancePlan>(std::move(follows));}   // (a found piece that cannot be made: any other)
    if(followsAt&&(s.playing||s.revision!=followsRevision))followsAt=0;if(followsAt&&uint64_t(millis())>=followsAt){followsAt=0;if(seanceNext(s)){s.playing=true;s.activeSnap=-1;editor.seanceInputs();uiDirty=true;}}
    seance.submit(s);const bool was=s.playing;seance.report(s);if(s.view.ended&&s.goesOn){followsAt=uint64_t(millis())+2500;followsRevision=s.revision;}if(s.playing)idle.played=millis();if(was!=s.playing)uiDirty=true;
    if(s.playing){static auto drawn=std::chrono::steady_clock::now();const auto at=std::chrono::steady_clock::now();if(at-drawn>=std::chrono::milliseconds(50)){drawn=at;uiDirty=true;}}
    if(const auto news=seance.news();!news.empty())tell(news,2000);
    // LIFEBLOOD (Y): over SOUNDS and the engines, an input each, until SEANCE is left.
    if(s.lifeblood){effects.setSource(seance.source());if(!effects.active())granolaNetworkDue=true;seance.setLifeblood(effects.active()?&effects:nullptr);}
    else{seance.setLifeblood(nullptr);if(effects.active())effects.activate(false);effects.setSource(nullptr);}
  };
  // ORCHESTRA's SEANCE: made when it is first opened over a seat.
  bool seanceRackActive=false;uint64_t seanceRackBorn=0;
  auto seanceRackWork=[&]{
    auto&u=seanceRack.audio();
    if(!editor.inOrchestra()||!editor.parliament||!editor.parliament->seance||editor.parliament->seatOf(PkSeance,0)<0){if(seanceRackActive){seanceRackActive=false;u.activate(false);}return;}
    auto&a=*editor.parliament->seance;a.keepRequest=0;
    if(!seanceRackActive){seanceRackActive=true;seanceRackBorn=a.born;u.activate(true);}
    if(a.born!=seanceRackBorn){seanceRackBorn=a.born;u.restart();}
    u.submit(a);u.report(a);if(a.playing&&editor.inSeance()){static auto drawn=std::chrono::steady_clock::now();const auto at=std::chrono::steady_clock::now();if(at-drawn>=std::chrono::milliseconds(50)){drawn=at;uiDirty=true;}}
  };
  // SEANCE's store of found sounds, filled while it is open, here or in a seat (docs/SEANCE.md).
  std::unique_ptr<SeanceHarvest> seanceCollector;
  auto seanceCollectWork=[&]{
    SeanceState*s=seanceActive&&editor.seance?editor.seance.get():seanceRackActive&&editor.parliament&&editor.parliament->seance?editor.parliament->seance.get():nullptr;
    static bool ending=false;static auto looked=std::chrono::steady_clock::time_point{};if(seanceCollector&&!s&&!ending){ending=true;seanceCollector->end();}
    if(ending){if(!seanceCollector->over())return;seanceCollector.reset();ending=false;}if(!s)return;
    const auto at=std::chrono::steady_clock::now();if(seanceCollector&&at-looked<std::chrono::milliseconds(500))return;looked=at;if(!seanceCollector)seanceCollector=std::make_unique<SeanceHarvest>();
    SeanceHarvestInputs in;std::string status;const bool drive=editor.studio&&editor.studio->drive;const auto card=drive?std::string():studioCardRoot(studioLocalCard,status);if(!card.empty())in.folder=card+"/AMALTHEA/SEANCE/FOUND";in.dns=harvestDns();
    in.sessions={seanceBankRoot,(std::filesystem::path(projectPath).parent_path()/"parliament-session-slots").string()};in.playing=s->playing;in.loading=s->view.waiting||s->view.stage==SgSounds;
    if(drive)in.why="USB DRIVE IS ON";else if(card.empty())in.why="NO SD CARD";
#ifdef AMALTHEA_BRICK
    else if(editor.wifiView.link!=WifiView::Connected||wifiDns.empty())in.why="NO WI-FI";
    else if(std::time(nullptr)<1735689600)in.why="SETTING THE CLOCK";
#endif
    seanceCollector->submit(in);const auto was=s->collecting;s->collecting=seanceCollector->report();const auto&now=s->collecting;
    if(s->foundAsked){if(was.forms!=now.forms||was.done!=now.done||was.what!=now.what||was.why!=now.why)uiDirty=true;const int form=s->wish.form;if(form>=0?!seanceFoundForm(form)||seanceFormThere(form):s->wish.kind!=FkFound||now.forms>0){s->foundAsked=false;uiDirty=true;if(now.forms>was.forms)tell(std::string(form>=0?seanceFormName(form):"FOUND")+" IS READY",2500);}}
  };
  // PARLIAMENT's FIREFLIES: two groups at most, in PARLIAMENT's key and tempo.
  bool firefliesRackActive=false;uint64_t firefliesRackBorn=0;
  auto firefliesRackWork=[&]{
    if(!editor.inParliament()||!editor.parliament){
      if(firefliesRackActive){firefliesRackActive=false;for(int t=0;t<FirefliesRackTracks;++t)firefliesRack.track(t).transport(false);firefliesRack.activate(false);}
      return;
    }
    auto&p=*editor.parliament;if(p.born!=firefliesRackBorn){firefliesRackBorn=p.born;firefliesRackActive=false;}
    if(!firefliesRackActive){firefliesRackActive=true;for(int t=0;t<FirefliesRackTracks;++t)firefliesRack.track(t).restart();firefliesRack.activate(true);}
    for(int t=0;t<FirefliesRackTracks;++t){
      auto&a=p.fireflies[size_t(t)];if(!a)continue;auto&u=firefliesRack.track(t);
      u.report(*a);u.submit(*a,p.root,p.scale,p.tempo);firefliesRack.mix(t,a->pan,a->delaySend,a->reverbSend);u.transport(a->playing);
    }
  };
  // PARLIAMENT's UNIVERSEs: two systems at most, in PARLIAMENT's key and tempo.
  bool universeRackActive=false;uint64_t universeRackBorn=0;std::array<uint64_t,UniRackTracks> universeRackSeen{};
  auto universeRackWork=[&]{
    if(!editor.inParliament()||!editor.parliament){
      if(universeRackActive){universeRackActive=false;for(int t=0;t<UniRackTracks;++t)universeRack.track(t).transport(false,0);universeRack.activate(false);}
      return;
    }
    auto&p=*editor.parliament;if(p.born!=universeRackBorn){universeRackBorn=p.born;universeRackActive=false;}
    if(!universeRackActive){universeRackActive=true;for(int t=0;t<UniRackTracks;++t)universeRack.track(t).restart();universeRackSeen.fill(~0ull);universeRack.activate(true);}
    for(int t=0;t<UniRackTracks;++t){
      auto&a=p.universe[size_t(t)];if(!a)continue;auto&u=universeRack.track(t);
      u.setKey(p.root,scaleMask(p.scale));u.setTempo(float(p.tempo));
      if(a->revision!=universeRackSeen[size_t(t)]&&u.submit(*a))universeRackSeen[size_t(t)]=a->revision;
      universeRack.mix(t,a->pan,a->delaySend,a->reverbSend);u.transport(a->playing&&!a->patch.mod.empty(),a->level);u.report(*a);
    }
  };
  // PARLIAMENT: the engines it hosts work in their own lambdas above (hosted); here its audio, LIFEBLOOD over the
  // seats and its session folders.
  bool parliamentActive=false;uint64_t parliamentSeenRevision=~0ull,parliamentBorn=0;uint32_t parliamentSeenStarts=0;bool parliamentSeenRunning=false;
  const auto parliamentBankRoot=(std::filesystem::path(projectPath).parent_path()/"parliament-session-slots").string();
  auto parliamentSave=[&](int slot,std::string&why)->bool{
    auto&p=*editor.parliament;
    bool ok=saveParliament(editor,parliamentBankRoot,slot,why);
    if(ok)p.activeSession=slot;
    for(auto&a:p.plexus)if(a)a->now.loop=nullptr;   // (read out for the file)
    p.sessionState=scanParliament(parliamentBankRoot);
    return ok;
  };
  // ORCHESTRA: its audio plays what PARLIAMENT hosts (the engines' own lambdas above are the same), its loops and its
  // sessions are on the card.
  bool orchestraActive=false;uint64_t orchestraBorn=0;std::string orchestraCard,orchestraStatus;auto orchestraCardAt=start;
  auto orchestraWork=[&]{
    if(!editor.inOrchestra()||!editor.orchestra||!editor.parliament){
      if(orchestraActive){
        orchestraActive=false;orchestra.setLifeblood(nullptr);orchestra.activate(false);
        effects.setSource(nullptr);effects.activate(false);syncNeeded=true;
      }
      return;
    }
    auto&s=*editor.orchestra;auto&p=*editor.parliament;const auto at=std::chrono::steady_clock::now();
    const bool opened=!orchestraActive;
    if(opened||at>=orchestraCardAt){orchestraCardAt=at+std::chrono::seconds(2);orchestraCard=studioCardRoot(studioLocalCard,orchestraStatus);}
    if(opened){orchestraActive=true;parliamentSeenRevision=~0ull;orchestra.activate(true);syncNeeded=true;orchestraTidy(orchestraCard,{});}   // (nothing is recorded yet: only the sessions' loops are kept)
    if(s.born!=orchestraBorn||opened){orchestraBorn=s.born;parliamentSeenRevision=~0ull;s.sessionState=scanOrchestra(orchestraCard);}
    // a session is saved once every take in it is on the card
    if((orchestraExitSave||s.sessionRequest==2)&&(orchestraCard.empty()||!orchestra.busy())){
      const bool leave=orchestraExitSave;const int slot=leave&&!orchestraCard.empty()?sessionSlotFor(s.activeSession,s.sessionSlot,scanOrchestra(orchestraCard)):s.sessionSlot;std::string why=slot<0?SessionsFull:orchestraStatus;
      orchestraExitSave=false;s.sessionRequest=0;
      if(slot>=0&&!orchestraCard.empty()&&saveOrchestra(editor,orchestraCard,slot,why)){
        s.activeSession=slot;s.sessionState=scanOrchestra(orchestraCard);tell("ORCHESTRA SESSION "+std::to_string(slot+1)+" SAVED");
        if(leave){editor.leaveAppliance();uiDirty=syncNeeded=true;return;}
      }else{if(leave)editor.exitStage=Editor::ExitStage::None;tell(why);}
      uiDirty=true;
    }else if(s.sessionRequest==1){
      s.sessionRequest=0;std::string why=orchestraStatus;const int slot=s.sessionSlot;
      if(!orchestraCard.empty()&&loadOrchestra(editor,orchestraCard,slot,why)){editor.forgetUndo();s.activeSession=slot;granolaNetworkDue=syncNeeded=true;tell("ORCHESTRA SESSION "+std::to_string(slot+1)+" LOADED");}
      else tell(why);
      uiDirty=true;
    }
    if(s.lifeblood){effects.setSource(&orchestra);if(!effects.active())granolaNetworkDue=true;orchestra.setLifeblood(effects.active()?&effects:nullptr);}
    else{orchestra.setLifeblood(nullptr);if(effects.active())effects.activate(false);effects.setSource(nullptr);}
    const auto told=editor.noticeSerial;
    if(orchestraTick(editor))uiDirty=syncNeeded=true;   // (a snapshot on its bar)
    if(orchestra.work(editor,orchestraCard,orchestraStatus))uiDirty=true;
    if(editor.noticeSerial!=told)noticeUntil=at+std::chrono::milliseconds(editor.noticeMs);
    p.beat=std::max(0.,s.beat);
    if(p.revision!=parliamentSeenRevision||p.starts!=parliamentSeenStarts||p.running!=parliamentSeenRunning){
      parliamentSeenRevision=p.revision;parliamentSeenStarts=p.starts;parliamentSeenRunning=p.running;parliament.submit(p);syncNeeded=true;
    }
    if(s.running&&(s.focus<0||s.recorder!=OrOff)){static auto drawn=at;if(at-drawn>=std::chrono::milliseconds(50)){drawn=at;uiDirty=true;}}   // (the donuts turn)
  };
  // Made when opened, let go when left. PARLIAMENT and ORCHESTRA host the others. (All are there at the start, untouched;
  // the home screen's first turn lets them go.)
  bool enginesThere=true,storesThere=true;
  auto wakeEngines=[&]{
    const bool host=editor.inParliament();
    if((host||editor.inTracker())&&!audio.made()){audio.wake();syncNeeded=true;}
    if(host||editor.inGranola())granola.wake();
    if(host||editor.inDrumatic())drumatic.wake();
    if(host||editor.inArsonist())arsonist.wake();
    if(host){atticRack.wake();plexusRack.wake();universeRack.wake();vaultRack.wake();firefliesRack.wake();parliament.wake();if(editor.inOrchestra())orchestra.wake();}
    else{
      if(editor.inAttic())attic.wake();
      if(editor.inPlexus())plexus.wake();
      if(editor.inUniverse())universe.wake();
      if(editor.inVault())vault.wake();
      if(editor.inFireflies())fireflies.wake();
    }
    storesThere=true;
    if(!enginesThere){enginesThere=true;audioDoor().open();}
  };
  auto restEngines=[&]{
    syncNeeded=false;
    if(enginesThere){
      enginesThere=false;audioDoor().close();
      effects.rest();
      orchestra.rest();parliament.rest();audio.rest();granola.rest();drumatic.rest();arsonist.rest();attic.rest();atticRack.rest();
      plexus.rest();plexusRack.rest();universe.rest();universeRack.rest();vault.rest();vaultRack.rest();fireflies.rest();firefliesRack.rest();
      granolaForget();drumaticRackJob.reset();drumaticRacks={};drumaticRackBuilt={};
    }
    {MidiEvent e;while(midiPort.in.pop(e));while(midiPort.usb.pop(e));}   // (nobody is there to play them: they do not wait for the next appliance)
    // What the appliances share: ROMs, waves, samples. Some may still be on their way from the card: asked again next turn.
    if(storesThere){
      dropKeptCanvases();vaultRest();atticSoundsRest();attic::gongRest();
      const bool waves=morphineRest(),creatures=CorpusStore::get().letGo();
      if(waves&&creatures){
        storesThere=false;
#ifdef __GLIBC__
        malloc_trim(0);   // back to the machine, not kept for later
#endif
      }
    }
  };
  auto parliamentWork=[&]{
    if(!editor.inParliament()||!editor.parliament||editor.inOrchestra()){
      if(parliamentActive){
        parliamentActive=false;parliament.setLifeblood(nullptr);parliament.activate(false);
        effects.setSource(nullptr);effects.activate(false);syncNeeded=true;
      }
      return;
    }
    auto&p=*editor.parliament;
    if(parliamentExitSave&&plexusSeatsReady()){
      parliamentExitSave=false;std::string why=SessionsFull;const int slot=sessionSlotFor(p.activeSession,p.sessionSlot,scanParliament(parliamentBankRoot));
      if(slot>=0&&parliamentSave(slot,why)){tell("PARLIAMENT SESSION "+std::to_string(slot+1)+" SAVED");editor.leaveAppliance();uiDirty=syncNeeded=true;return;}
      editor.exitStage=Editor::ExitStage::None;tell(why);
    }
    if(p.born!=parliamentBorn){parliamentBorn=p.born;parliamentActive=false;}   // (a new PARLIAMENT: entered, or + on SESSIONS)
    if(!parliamentActive){parliamentActive=true;parliamentSeenRevision=~0ull;p.sessionState=scanParliament(parliamentBankRoot);parliament.activate(true);syncNeeded=true;}
    if(p.sessionRequest&&(p.sessionRequest==1||plexusSeatsReady())){
      int request=p.sessionRequest;p.sessionRequest=0;std::string why;const int slot=p.sessionSlot;
      if(request==1){
        if(loadParliament(editor,parliamentBankRoot,slot,why)){editor.forgetUndo();
          granolaAfterLoad();p.activeSession=slot;editor.parliamentFocus(-1);parliamentSync(editor);
          if(editor.parliamentLifeblood&&!editor.parliamentLifeblood->network.live(editor.lbVertex))editor.lbVertex=LifebloodOut;
          granolaNetworkDue=syncNeeded=true;tell("PARLIAMENT SESSION "+std::to_string(slot+1)+" LOADED");
        }else tell(why);
      }else if(parliamentSave(slot,why))tell("PARLIAMENT SESSION "+std::to_string(slot+1)+" SAVED");else tell(why);
      uiDirty=true;
    }
    // LIFEBLOOD (Y): a plug-in over the eight seats, until PARLIAMENT is left.
    if(p.lifeblood){effects.setSource(&parliament);if(!effects.active())granolaNetworkDue=true;parliament.setLifeblood(effects.active()?&effects:nullptr);}
    else{parliament.setLifeblood(nullptr);if(effects.active())effects.activate(false);effects.setSource(nullptr);}
    const double beat=p.beat;parliament.report(p);
    if(parliamentTick(editor))uiDirty=syncNeeded=true;   // (a snapshot on its bar)
    if(p.revision!=parliamentSeenRevision||p.starts!=parliamentSeenStarts||p.running!=parliamentSeenRunning){
      parliamentSeenRevision=p.revision;parliamentSeenStarts=p.starts;parliamentSeenRunning=p.running;parliament.submit(p);
    }
    if(p.running&&int(beat)!=int(p.beat))uiDirty=true;
  };
  auto harvestWork=[&]{
    if(!editor.harvest)return;
    auto&h=*editor.harvest;
    if(!editor.inHarvest()){
      // Leaving stops the work (what is kept is already in the archive).
      if(harvestActive){harvester.cancel();harvestStopAudition();harvestActive=false;}
      return;
    }
    harvestActive=true;
    auto now=std::chrono::steady_clock::now();
    if(now>=harvestCheckAt){harvestCheckAt=now+std::chrono::seconds(2);harvestCheck();}
    auto request=h.request;h.request=HarvestState::None;
    std::string why;
    auto audition=[&](const std::string&path,int tile,int entry){
      player.stop();h.playingTile=h.playingEntry=-1;
      if(path.empty())return;
      if(player.start(path,why,0,1.f)){h.playingTile=tile;h.playingEntry=entry;}else tell(why);
    };
    switch(request){
    case HarvestState::Open:if(harvestCheck())harvestPrepare();else editor.harvest->youtube=false;break;
    case HarvestState::Harvest:
      if(!h.settings.anySource()){tell("NO SOURCE",1600);break;}
      if(!harvestCheck()){tell(h.problem,1600);break;}
      if(!harvestPrepare())break;
      harvestStopAudition();harvester.start(h.settings);h.selected=0;break;
    case HarvestState::Replace:
      if(!h.settings.anySource()){tell("NO SOURCE",1600);break;}
      if(!harvestCheck()){tell(h.problem,1600);break;}
      if(!harvestPrepare())break;
      if(h.playingTile==h.selected)harvestStopAudition();
      harvester.replace(h.selected,h.settings);break;
    case HarvestState::Keep:
      if(h.selected<int(h.tiles.size())&&h.tiles[size_t(h.selected)].state==HarvestTile::Ready){
        if(h.playingTile==h.selected)harvestStopAudition();   // the file moves
        bool ok=h.tiles[size_t(h.selected)].sample.kept?harvester.unkeep(h.selected,why):harvester.keep(h.selected,why);
        if(!ok&&!why.empty())tell(why);
      }
      break;
    case HarvestState::Audition:
      if(editor.page==Page::HarvestLibrary){if(h.libraryItem<int(h.library.size()))audition(h.library[size_t(h.libraryItem)].path,-1,h.libraryItem);}
      else if(h.selected<int(h.tiles.size())&&h.tiles[size_t(h.selected)].state==HarvestTile::Ready)audition(h.tiles[size_t(h.selected)].sample.path,h.selected,-1);
      else harvestStopAudition();
      break;
    case HarvestState::StopAudition:harvestStopAudition();break;
    case HarvestState::Library:
      harvestStopAudition();
      if(harvestCheck()||!harvestCard.empty())harvestSortArchive(harvestCard);
      h.library=harvestCheck()||!harvestCard.empty()?harvestLibrary(harvestCard,h.shelf==1):std::vector<HarvestSample>{};
      h.libraryItem=std::clamp(h.libraryItem,0,std::max(0,int(h.library.size())-1));uiDirty=true;break;
    case HarvestState::Delete:
      if(h.libraryItem<int(h.library.size())){
        harvestStopAudition();
        const auto path=h.library[size_t(h.libraryItem)].path;
        std::remove(path.c_str());std::remove((path.substr(0,path.size()-4)+".txt").c_str());
        {std::error_code ec;auto folder=std::filesystem::path(path).parent_path();   // a character's folder left empty goes too
         if(folder!=std::filesystem::path(harvestShelfFolder(harvestCard,h.shelf==1))&&std::filesystem::is_empty(folder,ec)&&!ec)std::filesystem::remove(folder,ec);}
        h.library=harvestLibrary(harvestCard,h.shelf==1);
        h.libraryItem=std::clamp(h.libraryItem,0,std::max(0,int(h.library.size())-1));uiDirty=true;
      }
      break;
    default:break;
    }
    if(request!=HarvestState::None)uiDirty=true;
    if(harvester.serial()!=harvestSeen){
      harvestSeen=harvester.serial();h.tiles=harvester.tiles();h.running=harvester.busy();
      h.selected=std::clamp(h.selected,0,std::max(0,int(h.tiles.size())-1));uiDirty=true;
    }
    if(h.playingTile>=0||h.playingEntry>=0){
      if(!player.active()){h.playingTile=h.playingEntry=-1;uiDirty=true;}
      else{h.playPosition=player.position();h.playLength=player.length();}
    }
  };
  std::thread clockThread;std::atomic<bool> clockDone{false},clockOk{false};bool clockSet=false;auto clockRetry=std::chrono::steady_clock::now();
  auto studioWork=[&]{
    // USB DRIVE: the computer ejected the card (or the cable was pulled): it comes back to the Brick.
    if(editor.studio&&std::chrono::steady_clock::now()>=driveCheck){
      driveCheck=std::chrono::steady_clock::now()+std::chrono::milliseconds(500);
      bool in=usbDriveInserted();auto&s=*editor.studio;
      if(s.drive&&!in){s.drive=false;studioRefresh();tell("CARD BACK ON THE BRICK",1800);}
      else if(!s.drive&&in){s.drive=true;studioRefresh();}
    }
    // Shift + A (TRACKER, FX RACK, LIFEBLOOD, GRANOLA): arm into the loaded STUDIO session, or disarm.
    while(editor.recordRequests>0){
      editor.recordRequests--;
      if(recorder.armed()){recorder.disarm();tell("RECORDER OFF");continue;}
      int source=editor.recordSource();if(source<0)continue;
      auto&s=studioState();
      if(source==3&&s.drive){tell("USB DRIVE IS ON",1600);continue;}
      studioRefresh();
      if(studioCard.empty()){tell("NO SD CARD",1800);continue;}
      std::string why;
      if(recorder.arm(studioSessionFolder(studioCard,s.activeSession),StudioSource(source),s.stems,s.tailMax,why)){
        if(source==3){s.direct=true;directSubmitted=false;}
        tell(source==3?"USB DIRECT":"ARMED",1200);
      }
      else tell(why,2000);
    }
    // Only the appliance that armed it can be recorded: home disarms (and ends a take).
    if(recorder.armed()&&editor.recordSource()<0)recorder.disarm();
    StudioTakeResult take;
    while(recorder.poll(take)){
      tell(take.failed?"TAKE FAILED":"TAKE "+take.name.substr(5)+" SAVED",take.failed?2000:1400);
      if(editor.inStudio())studioRefresh();
    }
    {
      int state=recorder.armed()?std::max(int(RecordArmed),recorder.state()):0;
      double seconds=state>=RecordRunning?recorder.seconds():0;bool dropout=state>=RecordRunning&&recorder.dropout(),failed=recorder.writeFailed();
      if(state!=editor.recordState||int(seconds)!=int(editor.recordSeconds)||dropout!=editor.recordDropout||failed!=editor.recordFailed)uiDirty=true;
      editor.recordState=state;editor.recordSeconds=seconds;editor.recordDropout=dropout;editor.recordFailed=failed;
    }
    if(player.active()&&!editor.inStudio()&&!editor.inHarvest())player.stop();
    // USB DIRECT runs while its recorder is armed: the FX engine passes the device through.
    if(editor.studio&&editor.studio->direct){
      if(!recorder.armed()){editor.studio->direct=false;effects.activate(false);syncNeeded=true;}
      else if(!directSubmitted){directSubmitted=effects.submit(directRack,editor.device);if(directSubmitted)effects.activate(true);}
      if(editor.studio->direct){
        int st=audio.stats.usbState.load(),ch=audio.stats.usbChannels.load(),port=audio.stats.usbPort.load();
        std::string line=st==1?std::string(fm1Name(audio.stats.usbFirmware))+" / "+std::to_string(ch)+" CHANNELS":st==4?std::string(fm1Name(audio.stats.usbFirmware))+" / STEREO":port==1?"UNPLUG THE COMPUTER, THEN CONNECT THE DEVICE":"WAITING FOR THE USB DEVICE";
        if(line!=editor.studio->directStatus){editor.studio->directStatus=line;uiDirty=true;}
      }
    }
    if(job.done.load(std::memory_order_acquire)){
      job.thread.join();job.done=false;auto&s=studioState();s.busy=false;
      if(job.after)job.after(job.ok,job.error);
      uiDirty=true;
    }
    if(editor.studio&&editor.studio->busy)editor.studio->busyProgress=job.progress.load(std::memory_order_relaxed);
    // MASTER: propose the plan once the take's profile is there.
    if(editor.page==Page::StudioMaster&&editor.studio){
      auto&s=*editor.studio;
      if(s.profileReady&&s.take<int(s.takes.size())&&s.profileTake==s.takes[s.take].name&&(!s.planReady||s.planTake!=s.profileTake)){
        proposeMaster(s.profile,s.plan);s.planReady=true;s.planTake=s.profileTake;s.masterField=0;refreshTakeFiles();uiDirty=true;
      }
    }
    if(profileDone.load(std::memory_order_acquire)){
      profiler.join();profileDone=false;auto&s=studioState();s.profiling=false;
      if(profileError.empty()){s.profile=std::move(profileResult);s.profileReady=true;}else s.profileError=profileError;
      uiDirty=true;
    }
    if(editor.studio&&editor.studio->profiling){
      if(!editor.inTakeWorkspace())stopProfiler();
      else editor.studio->profileProgress=profileProgress.load(std::memory_order_relaxed);
    }
    if(editor.inStudio()){
      bool playing=player.active();
      if(playing!=editor.studioPlaying)uiDirty=true;
      editor.studioPlaying=playing;editor.studioPosition=player.position();editor.studioLength=player.length();
    }
    if(editor.driveRequest){studioState().request=editor.driveRequest==1?StudioState::DriveOn:StudioState::DriveOff;editor.driveRequest=0;}   // (SETTINGS, USB)
    if(!editor.studio||!editor.studio->request)return;
    auto&s=*editor.studio;int request=s.request;s.request=StudioState::None;std::string why;
    if(request==StudioState::Refresh)studioRefresh();
    else if(request==StudioState::LoadSession){
      if(player.active())player.stop();
      if(loadStudioSession(s,studioBankRoot,s.sessionSlot,why)){editor.forgetUndo();tell("RECORDER SESSION "+std::to_string(s.sessionSlot+1)+" LOADED");}else tell(why);
      studioRefresh();
    }else if(request==StudioState::SaveSession){
      int slot=s.sessionSlot;
      tell(studioSave(slot,why)?"RECORDER SESSION "+std::to_string(slot+1)+" SAVED":"SAVE FAILED: "+why,1800);
    }else if(request==StudioState::Profile||request==StudioState::Reprofile){
      if(s.cardReady&&s.take<int(s.takes.size())){
        const auto&t=s.takes[s.take];auto folder=(std::filesystem::path(studioSessionFolder(studioCard,s.activeSession))/t.name).string();
        std::ifstream f(folder+"/profile.txt");std::stringstream text;if(f)text<<f.rdbuf();
        StudioProfile loaded;
        if(t.damaged){s.profileTake=t.name;s.profileReady=false;s.profileError="THIS TAKE IS DAMAGED OR UNFINISHED";}
        else if(request==StudioState::Profile&&s.profileReady&&s.profileTake==t.name){}
        else if(request==StudioState::Profile&&f&&parseProfile(text.str(),loaded)){stopProfiler();s.profile=std::move(loaded);s.profileReady=true;s.profileTake=t.name;s.profileError.clear();}
        else startProfiler(t.name,folder);
      }
      uiDirty=true;
    }else if(request==StudioState::Plan){
      if(s.cardReady&&s.take<int(s.takes.size())){
        const auto&t=s.takes[s.take];
        if(s.planReady&&s.planTake==t.name)refreshTakeFiles();
        else{s.planReady=false;s.request=StudioState::Profile;}   // the profile first; the plan follows it
      }
      uiDirty=true;
    }else if(request==StudioState::RenderMaster){
      auto folder=takeFolder();
      if(!folder.empty()&&s.planReady){
        if(player.active())player.stop();
        int next;numbered(folder,"master-",next);int r;std::string remix=numbered(folder,"remix-",r);
        std::string in=folder+"/"+(s.plan.source&&!remix.empty()?remix:std::string("mix.wav")),name="master-"+std::to_string(next);
        auto plan=s.plan;s.rendering=true;
        startJob("MASTERING",[in,folder,name,plan](std::atomic<float>&pr,std::atomic<bool>&stop,std::string&why){
          MasterReport rep;
          if(!renderMaster(in,folder+"/"+name+".wav",folder+"/master-work.tmp",plan,rep,&pr,&stop,why))return false;
          if(FILE*f=fopen((folder+"/"+name+".txt").c_str(),"w")){auto t=masterText(plan,rep);fwrite(t.data(),1,t.size(),f);fclose(f);}
          return true;
        },[&,name](bool ok,const std::string&why){
          auto&st=studioState();st.rendering=false;bool play=st.playAfterRender;st.playAfterRender=false;
          if(ok){
            refreshTakeFiles();std::string e2;
            if(play&&!st.latestMaster.empty()){st.abMaster=true;if(!player.start(takeFolder()+"/"+st.latestMaster,e2,0,1.f))tell(e2);}
            else tell("MASTER "+name.substr(7)+" READY",1600);
          }else tell("MASTER FAILED",2000);
        });
      }
    }else if(request==StudioState::PlayMaster||request==StudioState::SwitchAB||request==StudioState::PlayRemix){
      auto folder=takeFolder();
      if(!folder.empty()){
        // The master always plays at its own level; the raw take is brought to the master's
        // loudness for A/B (at most +12 dB), so the comparison is about the sound, not the level.
        float raw=s.profileReady?s.profile.integrated:-14;
        auto gainOf=[&](bool master){return master?1.f:std::pow(10.f,std::min(12.f,s.masterLoudness-raw)/20.f);};
        if(request==StudioState::PlayRemix){
          if(player.active())player.stop();
          else if(s.latestRemix.empty())tell("NO REMIX");
          else if(!player.start(folder+"/"+s.latestRemix,why))tell(why);
        }else if(request==StudioState::PlayMaster){
          if(player.active())player.stop();
          else if(s.planReady&&(s.latestMaster.empty()||masterSignature(s.plan)!=s.masterSignature)){
            // The settings on screen have not been rendered yet: render them, then play.
            s.playAfterRender=true;s.request=StudioState::RenderMaster;
          }else{
            s.abMaster=!s.latestMaster.empty();
            if(!s.abMaster)tell("RAW TAKE");
            if(!player.start(folder+"/"+(s.abMaster?s.latestMaster:std::string("mix.wav")),why,0,1.f))tell(why);
          }
        }else if(player.active()&&!s.latestMaster.empty()&&s.profileReady){
          uint64_t at=player.frame();s.abMaster=!s.abMaster;
          if(!player.start(folder+"/"+(s.abMaster?s.latestMaster:std::string("mix.wav")),why,at,gainOf(s.abMaster)))tell(why);
        }else if(s.latestMaster.empty())tell("NO MASTER");
      }
      uiDirty=true;
    }else if(request==StudioState::Stems){
      auto folder=takeFolder();
      if(!folder.empty()){
        std::vector<StudioState::Stem> list;std::error_code ec;
        for(auto&e:std::filesystem::directory_iterator(folder,ec)){auto n=e.path().filename().string();
          if(n.rfind("stem-",0)==0&&n.size()>12&&n.substr(n.size()-4)==".wav"){
            StudioState::Stem st;st.file=n;std::string base=n.substr(8,n.size()-12);
            for(auto&c:base)c=c=='-'?' ':char(std::toupper((unsigned char)c));
            if(base.rfind("CHANNEL ",0)==0)base="CH "+base.substr(8);
            st.name=base;list.push_back(st);}}
        std::sort(list.begin(),list.end(),[](const auto&a,const auto&b){return a.file<b.file;});
        bool same=s.stemsTake==s.takes[s.take].name&&list.size()==s.stemMix.size();
        if(!same){s.stemMix=list;s.stem=0;s.mixRow=0;s.stemsTake=s.takes[s.take].name;}
        refreshTakeFiles();
      }
      uiDirty=true;
    }else if(request==StudioState::RenderRemix){
      auto folder=takeFolder();
      if(!folder.empty()&&!s.stemMix.empty()){
        if(player.active())player.stop();
        int next;numbered(folder,"remix-",next);std::string name="remix-"+std::to_string(next);auto stems=s.stemMix;
        startJob("REMIXING",[folder,name,stems](std::atomic<float>&pr,std::atomic<bool>&stop,std::string&why){
          std::vector<std::unique_ptr<StudioWavReader>> in;uint64_t frames=0;
          for(auto&st:stems){in.push_back(std::make_unique<StudioWavReader>());if(!in.back()->open(folder+"/"+st.file,why))return false;frames=std::max(frames,in.back()->frames());}
          StudioWavWriter out;if(!out.open(folder+"/"+name+".wav",32,why))return false;
          constexpr size_t Chunk=8192;std::vector<float> sum(Chunk*2),buf(Chunk*2);uint64_t done=0;
          while(done<frames){
            if(stop){out.close();std::filesystem::remove(folder+"/"+name+".wav");why="CANCELLED";return false;}
            size_t n=size_t(std::min<uint64_t>(Chunk,frames-done));std::fill(sum.begin(),sum.begin()+long(n*2),0.f);
            for(size_t k=0;k<in.size();k++){
              in[k]->read(buf.data(),n);
              float g=stems[k].volOn?std::pow(10.f,stems[k].vol/20):1.f,gl=g,gr=g;
              if(stems[k].panOn){float a=(stems[k].pan+1)*0.785398f;gl*=std::cos(a)*1.414214f;gr*=std::sin(a)*1.414214f;}
              for(size_t i=0;i<n;i++){sum[i*2]+=buf[i*2]*gl;sum[i*2+1]+=buf[i*2+1]*gr;}
            }
            if(!out.write(sum.data(),n)){why="CARD WRITE FAILED";return false;}
            done+=n;pr=float(double(done)/double(frames));
          }
          if(!out.close()){why="CARD WRITE FAILED";return false;}
          if(FILE*f=fopen((folder+"/"+name+".txt").c_str(),"w")){fprintf(f,"STUDIO REMIX 1\n");for(auto&st:stems)fprintf(f,"stem=%s|vol=%s|pan=%s\n",st.file.c_str(),st.volOn?std::to_string(st.vol).c_str():"as recorded",st.panOn?std::to_string(st.pan).c_str():"as recorded");fclose(f);}
          return true;
        },[&,name](bool ok,const std::string&why){if(ok){refreshTakeFiles();tell("REMIX "+name.substr(6)+" READY",1600);}else tell("REMIX FAILED",2000);});
      }
    }else if(request==StudioState::Export){
      auto folder=takeFolder();
      if(!folder.empty()){
        int next;std::string master=numbered(folder,"master-",next),remix=numbered(folder,"remix-",next);
        std::vector<std::pair<std::string,std::string>> files;   // source, export name part
        if(s.exportWhat==0){if(master.empty()){tell("NO MASTER YET");return;}files.push_back({master,master.substr(0,master.size()-4)});}
        else if(s.exportWhat==1)files.push_back({"mix.wav","mix"});
        else if(s.exportWhat==2){if(remix.empty()){tell("NO REMIX YET");return;}files.push_back({remix,remix.substr(0,remix.size()-4)});}
        else{std::error_code ec;for(auto&e:std::filesystem::directory_iterator(folder,ec)){auto n=e.path().filename().string();if(n.rfind("stem-",0)==0&&n.substr(n.size()-4)==".wav")files.push_back({n,n.substr(0,n.size()-4)});}
          std::sort(files.begin(),files.end());if(files.empty()){tell("THIS TAKE HAS NO STEMS");return;}}
        int bits=s.exportBits;std::string take=s.takes[s.take].name;
        startJob("EXPORTING",[folder,files,bits,take](std::atomic<float>&pr,std::atomic<bool>&stop,std::string&why){
          std::error_code ec;auto dir=folder+"/EXPORT";std::filesystem::create_directories(dir,ec);
          for(size_t i=0;i<files.size();i++){
            StudioWavReader in;if(!in.open(folder+"/"+files[i].first,why))return false;
            std::string base=dir+"/"+take+"-"+files[i].second+"-"+std::to_string(bits),path=base+".wav";
            for(int k=2;std::filesystem::exists(path);k++)path=base+"-"+std::to_string(k)+".wav";
            StudioWavWriter out;if(!out.open(path,bits,why))return false;
            std::vector<float> buf(16384);uint64_t done=0;
            while(size_t n=in.read(buf.data(),8192)){
              if(stop){out.close();std::filesystem::remove(path);why="CANCELLED";return false;}
              if(!out.write(buf.data(),n)){why="CARD WRITE FAILED";return false;}
              done+=n;pr=float((double(i)+double(done)/double(std::max<uint64_t>(1,in.frames())))/double(files.size()));
            }
            if(!out.close()){why="CARD WRITE FAILED";return false;}
          }
          return true;
        },[&,n=files.size(),take](bool ok,const std::string&why){
          auto&st=studioState();st.exportStatus=ok?"EXPORTED":"EXPORT FAILED";(void)n;(void)why;
          tell(st.exportStatus,1600);
        });
      }
    }else if(request==StudioState::DriveOn){
      if(recorder.armed()||recorder.busy())tell("RECORDER ARMED",1600);
      else{
        if(player.active())player.stop();
        if(usbDriveInsert(why)){s.drive=true;studioRefresh();tell("USB DRIVE ON",1600);}
        else{studioRefresh();tell(why,2200);}
      }
    }else if(request==StudioState::DriveOff){
      if(usbDriveEject(why)){s.drive=false;studioRefresh();tell("CARD BACK ON THE BRICK",1800);}else tell(why,2400);
    }else if(request==StudioState::Audition){
      if(player.active())player.stop();
      else if(s.cardReady&&s.take<int(s.takes.size())){
        const auto&t=s.takes[s.take];
        if(t.damaged)tell("DAMAGED TAKE");
        else if(!player.start((std::filesystem::path(studioSessionFolder(studioCard,s.activeSession))/t.name/"mix.wav").string(),why))tell(why);
      }
      uiDirty=true;
    }
  };
#ifdef AMALTHEA_BRICK
  // Battery charge from the AXP2202 fuel gauge, read on the UI thread every 20 s.
  auto pollBattery=[&]{
    int percent=-1;char status[32]{};
    if(FILE*f=fopen("/sys/class/power_supply/axp2202-battery/capacity","r")){if(fscanf(f,"%d",&percent)!=1)percent=-1;fclose(f);}
    if(FILE*f=fopen("/sys/class/power_supply/axp2202-battery/status","r")){if(fscanf(f,"%31s",status)!=1)status[0]=0;fclose(f);}
    bool charging=!strcmp(status,"Charging")||!strcmp(status,"Full");
    if(percent!=editor.battery||charging!=editor.charging){editor.battery=percent;editor.charging=charging;uiDirty=true;}
  };
  pollBattery();
  auto batteryAt=std::chrono::steady_clock::now()+std::chrono::seconds(20);
  // Outside power: any USB or mains supply the PMIC reports online (a charger, a computer). Without
  // such a file, the battery charging stands in. SCREEN OFF / POWER OFF count only without it.
  auto outsidePower=[&]{
    bool any=false;std::error_code ec;
    for(auto&e:std::filesystem::directory_iterator("/sys/class/power_supply",ec)){
      char type[32]{};int online=0;
      if(FILE*f=fopen((e.path()/"type").c_str(),"r")){if(fscanf(f,"%31s",type)!=1)type[0]=0;fclose(f);}
      if(strcmp(type,"USB")&&strcmp(type,"Mains"))continue;
      FILE*f=fopen((e.path()/"online").c_str(),"r");if(!f)continue;
      any=true;if(fscanf(f,"%d",&online)!=1)online=0;fclose(f);
      if(online)return true;
    }
    return !any&&editor.charging;
  };
  idle.plugged(millis(),outsidePower());
  auto powerAt=std::chrono::steady_clock::now()+std::chrono::seconds(2);
#endif
  while (running) {
    auto now = std::chrono::steady_clock::now();
#ifdef AMALTHEA_BRICK
    if(now>=batteryAt){pollBattery();batteryAt=now+std::chrono::seconds(20);}
    if(now>=powerAt){
      powerAt=now+std::chrono::seconds(2);
      if(idle.plugged(millis(),outsidePower())){brick.setDark(false,editor.device.brightness);uiDirty=true;}
    }
#endif
    if(editor.inFx()){
      int count=audio.stats.usbChannels.load();if(count<1||count>6)count=6;
      if(count!=editor.fxVisibleChannels){editor.fxVisibleChannels=count;editor.fxChannel%=count;uiDirty=true;}
    }
    if(editor.splash&&now-start>=std::chrono::milliseconds(1400)){editor.splash=false;uiDirty=true;}
#ifdef AMALTHEA_BRICK
    brick.lightKeys(idle.dark||editor.splash?Brick::Keys::Off:editor.undoKeysLit()?Brick::Keys::Undo:editor.universeKeysLit()?Brick::Keys::Universe:(editor.granolaMode||((editor.vaultMode||editor.firefliesMode||editor.seanceMode)&&!editor.parliamentMode))&&editor.page==Page::LifebloodField?Brick::Keys::Back:
                    editor.inTracker()?Brick::Keys::Tracker:Brick::Keys::Off);
#endif
    if(auto gesture=powerButton.tick(millis());gesture!=Action::Reserved)apply(gesture);
    if(auto gesture=sessionButton.tick(millis());gesture!=Action::Reserved)apply(gesture);
    if(auto gesture=randomizerButton.tick(millis());gesture!=Action::Reserved)apply(gesture);
    if(sideKey.down&&!sideKey.fired&&millis()-sideKey.at>=700){   // the side button held: ATTIC's PERFORMANCE on / off
      sideKey.fired=true;
      if(editor.atticPerfHere()){editor.atticPerfHold();noticeUntil=now+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;uiDirty=true;}
    }
    if(perfButton.down&&!perfOrGranola())perfButton.down=false;
    // Unattended: the screen goes dark, then the Brick powers off (as the POWER OFF prompt does).
    if(idle.screenDue(millis(),editor.device)){
      idle.dark=true;
#ifdef AMALTHEA_BRICK
      brick.setDark(true,editor.device.brightness);
#endif
      uiDirty=true;
    }
    if(idle.powerDue(millis(),editor.device)&&!editor.poweringOff){editor.poweringOff=true;editor.rebooting=editor.powerPrompt=false;shutdownAt=now;}
    if(auto gesture=perfButton.tick(millis());gesture!=Action::Reserved)apply(gesture);
    if(!editor.notice.empty() && now>=noticeUntil && !savePending) {editor.notice.clear();uiDirty=true;}
    if (editor.effectBanner && now >= effectUntil) { editor.effectBanner=false;uiDirty=true; }
    if ((editor.atticStickBig||editor.universeStickBig||editor.vaultStickBig) && now >= atticStickUntil) { editor.atticStickBig=editor.universeStickBig=editor.vaultStickBig=false;uiDirty=true; }   // (the ATTIC knob back to its size)
    if (editor.volumeBanner && now >= volumeUntil) { editor.volumeBanner=false;uiDirty=true; }
    if (editor.trackBanner && now >= bannerUntil) {
      editor.trackBanner = false;
      uiDirty = true;
    }
    if (seconds > 0 && now - start > std::chrono::seconds(seconds))
      break;
#ifdef AMALTHEA_BRICK
    input_event ev{};
    // Any button counts as use. A press that wakes the dark screen does nothing else.
    auto wake=[&]{brick.setDark(false,editor.device.brightness);uiDirty=true;};
    while(read(brick.powerInput,&ev,sizeof ev)==sizeof ev) {
      if(ev.type==EV_KEY && ev.code==KEY_POWER) {
        if(idle.touch(millis())){wake();continue;}
        if(ev.value==1)powerButton.press(millis());
        if(ev.value==0){auto gesture=powerButton.release(millis());if(gesture!=Action::Reserved)apply(gesture);}
      }
    }
    bool volumeKey=false;
    while(read(brick.volumeInput,&ev,sizeof ev)==sizeof ev)
      if(ev.type==EV_KEY && ev.value && (ev.code==KEY_VOLUMEUP || ev.code==KEY_VOLUMEDOWN)){volumeKey=true;if(idle.touch(millis()))wake();}
    if(volumeKey || now>=volumePoll) {
      int actual=brick.volumePercent();
      bluetoothAudio().volume(brick.mixerValue("digital volume"));   // the same volume over Bluetooth
      if(volumeKey || (actual>=0 && actual!=editor.volume)) {
        if(actual>=0)editor.volume=actual;
        editor.volumeBanner=true;volumeUntil=now+std::chrono::milliseconds(1500);uiDirty=true;
      }
      volumePoll=now+std::chrono::milliseconds(80);
    }
    if(brickPro()){   // CHOWN's cursor moves while SHIFT + the left stick push it (its pad plays while touched), 50 times a second
      const auto at=std::chrono::steady_clock::now();const double dt=std::chrono::duration<double>(at-sticksAt).count();
      if(dt>=.02){sticksAt=at;if(editor.granolaSticks(sticks,std::min(dt,.1))||editor.firefliesSticks(sticks,std::min(dt,.1)))uiDirty=true;}
    }
    while (read(brick.input, &ev, sizeof ev) == sizeof ev) {
      // The Brick Pro's sticks: the left one turned like a knob is the DJ filter, its click locks the filter to
      // the part chosen (and unlocks it). In ATTIC the right one turns its random
      // targets (attic_editor.cpp: its click draws them, SHIFT + click lets them go); in GRANOLA the selected track's,
      // MATRIX destinations no LFO moves (granola_editor.cpp, the same gestures, CHOWN too); elsewhere it does nothing. On a
      // CHOWN track page with SHIFT held the left one plays CHOWN's pad instead (the loop below moves its cursor while
      // pushed) and its click HOLDs it.
      if(brickPro()&&ev.type==EV_ABS&&(ev.code==ABS_X||ev.code==ABS_Y||ev.code==ABS_RX||ev.code==ABS_RY)){
        const float axis=std::clamp(float(ev.value)/32767.f,-1.f,1.f);
        sticks[size_t(ev.code==ABS_X?0:ev.code==ABS_Y?1:ev.code==ABS_RX?2:3)]=ev.code==ABS_Y||ev.code==ABS_RY?-axis:axis;
        if(editor.firefliesSticksHere()&&!((ev.code==ABS_X||ev.code==ABS_Y)&&editor.shift)){djKnob.valid=atticKnob.valid=granolaKnob.valid=false;if(std::fabs(axis)>.2f&&idle.touch(millis()))wake();continue;}   // (FIREFLIES: both play it, the loop above)
        if((ev.code==ABS_X||ev.code==ABS_Y)&&editor.granolaSticksHere()){djKnob.valid=false;if(idle.touch(millis()))wake();continue;}
        if(ev.code==ABS_X||ev.code==ABS_Y){
          if(djKnob.move(ev.code==ABS_X?axis:djKnob.x,ev.code==ABS_Y?-axis:djKnob.y)){
            djFilter().value.store(djKnob.value(),std::memory_order_relaxed);uiDirty=true;
          }
          if(idle.touch(millis()))wake();
        }else if(editor.plexusStickHere()){   // PLEXUS: pushed up the EXP pedal, left and right SCROLL
          atticKnob.valid=granolaKnob.valid=false;
          editor.plexusStick(sticks[2],-sticks[3]);uiDirty=true;
          if(std::max(std::fabs(sticks[2]),std::fabs(sticks[3]))>.2f&&idle.touch(millis()))wake();
        }else if(editor.atticStickHere()||editor.universeStickHere()||editor.vaultStickHere()){
          atticKnob.acc=0;granolaKnob.valid=false;
          if(atticKnob.move(ev.code==ABS_RX?axis:atticKnob.x,ev.code==ABS_RY?-axis:atticKnob.y)){
            const bool uni=editor.universeStickHere(),vlt=editor.vaultStickHere();if(vlt?editor.vaultStickTurn(atticKnob.acc):uni?editor.universeStickTurn(atticKnob.acc):editor.atticStickTurn(atticKnob.acc)){(vlt?editor.vaultStickBig:uni?editor.universeStickBig:editor.atticStickBig)=true;atticStickUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(700);uiDirty=true;}
            if(idle.touch(millis()))wake();
          }
        }else if(editor.granolaStickHere()){
          granolaKnob.acc=0;atticKnob.valid=false;
          if(granolaKnob.move(ev.code==ABS_RX?axis:granolaKnob.x,ev.code==ABS_RY?-axis:granolaKnob.y)){
            if(editor.granolaStickTurn(granolaKnob.acc)){noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;uiDirty=true;}
            if(idle.touch(millis()))wake();
          }
        }else{atticKnob.valid=false;granolaKnob.valid=false;}
        continue;
      }
      if(brickPro()&&ev.type==EV_KEY&&(ev.code==BTN_THUMBL||ev.code==BTN_THUMBR)){
        if(ev.code==BTN_THUMBL&&editor.granolaSticksHere()){if(ev.value==1){editor.granolaStickClick(0);noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;uiDirty=true;}if(idle.touch(millis()))wake();continue;}
        if(editor.firefliesSticksHere()&&!(ev.code==BTN_THUMBL&&editor.shift)){if(idle.touch(millis())){wake();continue;}if(ev.value==1){editor.firefliesStickClick(ev.code==BTN_THUMBR);noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;uiDirty=true;}continue;}
        if(ev.code==BTN_THUMBL&&ev.value==1){
          auto &dj=djFilter();
          if(dj.locked())dj.unlock();
          else if(const DjLock here=djLockHere(editor);here.target!=DjTarget::Mix&&here.part>=0){
            djLockName=here.name;dj.part.store(here.part);dj.target.store(int(here.target));
          }
          uiDirty=true;
        }
        if(idle.touch(millis())){wake();continue;}   // (a dark screen: the press only lights it)
        if(ev.code==BTN_THUMBR&&ev.value==1&&editor.plexusStickHere()){editor.plexusStickClick();uiDirty=true;}
        else if(ev.code==BTN_THUMBR&&ev.value==1&&(editor.atticStickHere()||editor.universeStickHere()||editor.vaultStickHere())){
          if(editor.vaultStickHere())editor.vaultStickClick();else if(editor.universeStickHere())editor.universeStickClick();else editor.atticStickClick();noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;uiDirty=true;
        }else if(ev.code==BTN_THUMBR&&ev.value==1&&editor.granolaStickHere()){
          editor.granolaStickClick();noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;uiDirty=true;
        }
        continue;
      }
      if(ev.type==EV_KEY||(ev.type==EV_ABS&&(ev.code==ABS_HAT0X||ev.code==ABS_HAT0Y||ev.code==ABS_Z||ev.code==ABS_RZ))){
        const bool press=ev.type==EV_KEY?ev.value==1:(ev.code==ABS_Z||ev.code==ABS_RZ)?ev.value>127:ev.value!=0;
        if(idle.touch(millis())){wake();if(press)continue;}
      }
      if(ev.type==EV_KEY&&(ev.value==0||ev.value==1)&&physical.count(ev.code)&&padKey(physical[ev.code],ev.code,ev.value==1))continue;
      // The Brick Pro's side button (below the volume keys; KEY_HOMEPAGE from its input bridge): ATTIC's PERFORMANCE
      // (attic_perf.hpp). Held 700 ms: on / off (the loop above); tapped: its page and back.
      if(brickPro()&&ev.type==EV_KEY&&ev.code==KEY_HOMEPAGE){
        if(ev.value==1&&!sideKey.down){sideKey.down=true;sideKey.fired=false;sideKey.at=millis();}
        else if(ev.value==0&&sideKey.down){
          sideKey.down=false;
          if(!sideKey.fired&&editor.atticPerfHere()){editor.atticPerfTap();noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;uiDirty=true;}
        }
        continue;
      }
      // PERFORMANCE's page: X fires on the press (no hold to wait for)
      if(ev.type==EV_KEY && physical.count(ev.code) && physical[ev.code]==Action::RandomizeColumn && editor.inAttic() && editor.page==Page::AtticPerf){
        if(ev.value==1)apply(Action::RandomizerOptions);
        continue;
      }
      if(ev.type==EV_KEY && physical.count(ev.code) && physical[ev.code]==Action::RandomizeColumn) {
        if(ev.value==1)randomizerButton.press(millis());
        if(ev.value==0){auto gesture=randomizerButton.release(millis());if(gesture!=Action::Reserved)apply(gesture);}
        continue;
      }
      if(ev.type==EV_KEY && (ev.value==0||ev.value==1) && physical.count(ev.code) && (perfKey(physical[ev.code])||(ev.value==0&&perfButton.down&&perfButton.code==ev.code))) {
        if(ev.value==1)perfButton.press(millis(),physical[ev.code],ev.code,seanceDraws());
        else {auto gesture=perfButton.release(millis(),ev.code);if(gesture!=Action::Reserved&&perfOrGranola())apply(gesture);}
        continue;
      }
      if(ev.type==EV_KEY && physical.count(ev.code) && physical[ev.code]==Action::Session) {
        if(ev.value==1)sessionButton.press(millis(),editor);
        if(ev.value==0) {auto gesture=sessionButton.release(millis());if(gesture!=Action::Reserved)apply(gesture);}
        continue;
      }
      if (ev.type == EV_KEY && (ev.code == 310 || ev.code == 311)) {
        apply(ev.code == 310
                  ? (ev.value ? Action::ShiftDown : Action::ShiftUp)
                  : (ev.value ? Action::Shift2Down : Action::Shift2Up));
        continue;
      }
      if (ev.type == EV_KEY && ev.value == 1) {
        fprintf(stderr, "input key %d\n", ev.code);
        if (physical.count(ev.code)) {
          apply(physical[ev.code]);
          if(physical[ev.code]==Action::Enter)enterPressed();
        }
      }
      if(ev.type==EV_KEY&&ev.value==0&&physical.count(ev.code)&&physical[ev.code]==Action::Enter)enterLifted();
      if (ev.type == EV_ABS && (ev.code == ABS_Z || ev.code == ABS_RZ)) {
        int index = ev.code == ABS_Z ? 0 : 1;
        bool pressed = ev.value > 127;
        if (pressed && !triggers[index])
          apply(index == 0 ? (editor.shift ? Action::Dashboard : Action::Back) : Action::Home); // L2 Back, Shift+L2 Dashboard
        triggers[index] = pressed;
      }
      if (ev.type == EV_ABS && (ev.code == ABS_HAT0X || ev.code == ABS_HAT0Y)) {
        held = ev.value == 0
                   ? -1
                   : int(ev.code == ABS_HAT0X
                             ? (ev.value < 0 ? Action::Left : Action::Right)
                             : (ev.value < 0 ? Action::Up : Action::Down));
        if (held >= 0) {
          apply(Action(held));
          // Octave transposition is one gesture per physical press, not key repeat.
          if(editor.shift && ((editor.page==Page::Pattern && !editor.mixer) || editor.page==Page::GranolaTrack) && ev.code==ABS_HAT0Y)held=-1;
          if(editor.inUniverse()&&editor.shift2)held=-1;   // (UNIVERSE: a cable, or a module, a press)
          repeat = now + std::chrono::milliseconds(350);
        }
      }
    }
    if (held >= 0 && now >= repeat) {
      apply(Action(held));
      repeat = now + std::chrono::milliseconds(90);
    }
#else
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
      if (ev.type == SDL_QUIT)
        running = 0;
      if(ev.type==SDL_KEYDOWN||ev.type==SDL_KEYUP||ev.type==SDL_MOUSEBUTTONDOWN||ev.type==SDL_MOUSEBUTTONUP)
        if(idle.touch(millis())){uiDirty=true;if(ev.type==SDL_KEYDOWN||ev.type==SDL_MOUSEBUTTONDOWN)continue;}
      if((ev.type==SDL_KEYDOWN||ev.type==SDL_KEYUP)&&!ev.key.repeat){
        auto pa=key(ev.key.keysym.sym);
        if(pa&&padKey(*pa,int(ev.key.keysym.sym),ev.type==SDL_KEYDOWN))continue;
        if(pa&&*pa==Action::Enter&&ev.type==SDL_KEYUP)enterLifted();
      }
      if(ev.type==SDL_KEYDOWN&&ev.key.repeat&&editor.inUniverse()&&editor.shift2)continue;   // (a cable, or a module, a press)
      if(ev.type==SDL_KEYDOWN&&ev.key.repeat&&editor.inPlexus())   // (a switch held is one press)
        if(auto pa=key(ev.key.keysym.sym);pa&&(*pa==Action::Enter||*pa==Action::TrackSettings||*pa==Action::Master))continue;
      if (ev.type == SDL_KEYUP && (ev.key.keysym.sym == SDLK_LSHIFT ||
                                   ev.key.keysym.sym == SDLK_RSHIFT))
        apply(ev.key.keysym.sym == SDLK_LSHIFT ? Action::ShiftUp
                                               : Action::Shift2Up);
      if(ev.type==SDL_KEYUP && (ev.key.keysym.sym==SDLK_F12 || ev.key.keysym.sym==SDLK_POWER)) {
        auto gesture=powerButton.release(millis());if(gesture!=Action::Reserved)apply(gesture);
      }
      if(ev.type==SDL_KEYUP && (ev.key.keysym.sym==SDLK_a||ev.key.keysym.sym==SDLK_b||ev.key.keysym.sym==SDLK_y)){
        auto gesture=perfButton.release(millis(),int(ev.key.keysym.sym));if(gesture!=Action::Reserved&&perfOrGranola())apply(gesture);}
      if(ev.type==SDL_KEYUP && ev.key.keysym.sym==SDLK_x){auto gesture=randomizerButton.release(millis());if(gesture!=Action::Reserved)apply(gesture);}
      if(ev.type==SDL_KEYUP && ev.key.keysym.sym==SDLK_p) {auto gesture=sessionButton.release(millis());if(gesture!=Action::Reserved)apply(gesture);}
      if(ev.type==SDL_WINDOWEVENT && ev.window.event==SDL_WINDOWEVENT_FOCUS_LOST){for(int pd=0;pd<DrumaticPads;++pd)if(padHeld[size_t(pd)]>=0){padHeld[size_t(pd)]=-1;apply(Action(int(Action::PerfXUp)+pd*2));}perfButton.down=false;sessionButton.down=false;powerButton.down=false;randomizerButton.down=false;}
      if (ev.type == SDL_MOUSEBUTTONUP) {
        enterLifted();
        auto randomGesture=randomizerButton.release(millis());if(randomGesture!=Action::Reserved)apply(randomGesture);
        auto perfGesture=perfButton.release(millis(),-2);if(perfGesture!=Action::Reserved&&perfOrGranola())apply(perfGesture);
        auto gesture=sessionButton.release(millis());if(gesture!=Action::Reserved)apply(gesture);
        apply(Action::ShiftUp);
        apply(Action::Shift2Up);
      }
      if (ev.type == SDL_KEYDOWN) {
        auto k = ev.key.keysym.sym;
        if(k==SDLK_F12 || k==SDLK_POWER){if(!ev.key.repeat)powerButton.press(millis());}
        else if(ev.key.repeat && editor.shift && ((editor.page==Page::Pattern && !editor.mixer) || editor.page==Page::GranolaTrack) && (k==SDLK_UP || k==SDLK_DOWN))continue;
        else if((k==SDLK_a||k==SDLK_b||k==SDLK_y)&&perfKey(*key(k))){if(!ev.key.repeat)perfButton.press(millis(),*key(k),int(k),seanceDraws());}
        else if(k==SDLK_a){if(!ev.key.repeat)apply(Action::ColumnSettings);}
        else if(k==SDLK_x){if(!ev.key.repeat)randomizerButton.press(millis());}
        else if(k==SDLK_p) {if(!ev.key.repeat)sessionButton.press(millis(),editor);}
        else if (k == SDLK_F1 || k == SDLK_F2) {
          uiDirty = true;
          w = k == SDLK_F1 ? 1024 : 640;
          h = w * 3 / 4;
          canvas = Canvas(w, h);
          SDL_DestroyTexture(texture);
          texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                                      SDL_TEXTUREACCESS_STREAMING, w + 240, h);
          SDL_SetWindowSize(window, w + 240, h);
          SDL_RenderSetLogicalSize(renderer, w + 240, h);
          SDL_SetWindowTitle(window, w == 1024
                                         ? "Amalthea - Brick simulator"
                                         : "Amalthea - RG35XX H simulator");
        } else if (k == SDLK_h) {
          help = !help;
          uiDirty = true;
        } else if (auto a = key(k)) {
          apply(*a);
          if(*a==Action::Enter)enterPressed();
        }
      }
      if (ev.type == SDL_MOUSEBUTTONDOWN) {
        int ww, hh;
        SDL_GetWindowSize(window, &ww, &hh);
        float sc = std::min(float(ww) / (w + 240), float(hh) / h);
        int mx = int((ev.button.x - (ww - (w + 240) * sc) / 2) / sc),
            my = int((ev.button.y - (hh - h * sc) / 2) / sc);
        for (auto b : buttons(w, h))
          if (mx >= b.x && mx < b.x + b.w && my >= b.y && my < b.y + b.h)
            {if(b.action==Action::Session)sessionButton.press(millis(),editor);else if(b.action==Action::RandomizeColumn)randomizerButton.press(millis());else if(perfKey(b.action))perfButton.press(millis(),b.action,-2,seanceDraws());else{apply(b.action);if(b.action==Action::Enter)enterPressed();}}
      }
    }
#endif
    // An appliance's engines are made when it opens; on the home screen none is kept (below, once every part has stopped).
    const bool homeBefore=editor.atHome();
    if(!homeBefore)wakeEngines();
    studioWork();
    harvestWork();
    speakersWork();
    granolaWork();
    drumaticWork();
    arsonistWork();
    atticWork();
    atticRackWork();
    {const double at=plexusClock();plexusTurn=at-plexusTurnAt;plexusTurnAt=at;}
    plexusRackWork();
    universeRackWork();
    vaultRackWork();
    firefliesRackWork();
    seanceRackWork();
    parliamentWork();
    orchestraWork();
    plexusWork();
    universeWork();
    vaultWork();
    firefliesWork();
    seanceWork();
    seanceCollectWork();
    // ---- Wi-Fi
    {
      const auto &s=editor.wifi;
      if(editor.wifiJoins!=wifiJoined){wifiJoined=editor.wifiJoins;if(s.ssid.empty())wifi.forget();else wifi.join(s.ssid,s.passphrase);}
      if(s.enabled!=wifiOn){wifiOn=s.enabled;wifi.enable(wifiOn);}
      if(s!=wifiSaved){if(!saveWifiSettings(s,wifiPath,err)){editor.say(err);noticeUntil=now+std::chrono::seconds(2);}wifiSaved=s;}
      wifi.scan(s.enabled&&editor.page==Page::Wifi);
      if(now>=wifiAt){
        wifiAt=now+std::chrono::milliseconds(150);
        auto st=wifi.status();
        if(st.serial!=wifiShown){
          wifiShown=st.serial;auto &v=editor.wifiView;
          v.power=WifiView::Power(int(st.power));v.link=WifiView::Link(int(st.link));v.failure=st.failure;v.address=st.address;v.signal=st.signal;wifiDns=st.dns;
          v.networks.clear();for(auto &n:st.found)v.networks.push_back({n.ssid,n.signal,n.secured,n.supported});
          if(editor.page==Page::Wifi||editor.page==Page::Device)uiDirty=true;
        }
      }
    }
    // ---- The clock: set from a time server once Wi-Fi is up (the Brick starts in 1970). In the
    // background; it never stalls the screen.
#ifdef AMALTHEA_BRICK
    if(!clockSet&&!clockThread.joinable()&&editor.wifiView.link==WifiView::Connected&&!wifiDns.empty()&&now>=clockRetry){
      clockRetry=now+std::chrono::seconds(60);
      clockThread=std::thread([dns=wifiDns,&clockDone,&clockOk]{std::string why;clockOk=harvest::syncClock(dns,why);if(!clockOk)std::fprintf(stderr,"clock: %s\n",why.c_str());clockDone=true;});
    }
    if(clockThread.joinable()&&clockDone){clockThread.join();clockDone=false;clockSet=clockOk;}
#endif
    // ---- Updates
    {
      auto &u=editor.update;
#ifdef AMALTHEA_BRICK
      if(!updateChecked&&editor.page==Page::Appliances&&!editor.splash&&editor.wifiView.link==WifiView::Connected&&!wifiDns.empty()){updateChecked=true;updater.check(wifiDns);}
#endif
      // FIND UPDATE: look now (and offer again a build that was declined before).
      if(u.finds!=updateFinds){
        updateFinds=u.finds;uiDirty=true;
#ifdef AMALTHEA_BRICK
        if(editor.wifiView.link==WifiView::Connected&&!wifiDns.empty()){updateChecked=true;updateOffered=0;updateLooking=true;updater.check(wifiDns);}
        else u.find=Editor::UpdateOffer::NoWifi;
#else
        u.find=Editor::UpdateOffer::NoWifi;
#endif
      }
      if(u.accepted!=updateAccepted){updateAccepted=u.accepted;updater.install();}
      auto st=updater.status();
      if(st.serial!=updateShown){
        updateShown=st.serial;uiDirty=true;
        using S=UpdateStatus::State;
        if((st.state==S::Available||st.state==S::NeedsInstaller)&&u.state==Editor::UpdateOffer::None&&updateOffered!=st.info.build){
          updateOffered=st.info.build;u.available=st.info.build;u.date=update::formatDate(st.info.date);u.yes=true;
          u.state=st.state==S::Available?Editor::UpdateOffer::Offered:Editor::UpdateOffer::NeedsInstaller;
        }
        if(st.state==S::Downloading&&u.state==Editor::UpdateOffer::Downloading)u.progress=st.progress;
        if(st.state==S::Ready&&u.state==Editor::UpdateOffer::Downloading){u.state=Editor::UpdateOffer::Restarting;u.progress=1;updateRestartAt=now+std::chrono::milliseconds(1500);}
        if(st.state==S::Failed&&u.state==Editor::UpdateOffer::Downloading){u.state=Editor::UpdateOffer::Failed;u.failure=st.failure;}
        if(updateLooking&&st.state!=S::Checking){
          updateLooking=false;
          u.find=st.state==S::UpToDate?Editor::UpdateOffer::UpToDate:st.state==S::Failed?Editor::UpdateOffer::NotFound:Editor::UpdateOffer::Idle;
        }
        if(st.state!=S::Checking)std::fprintf(stderr,"Update: state %d build %d %s\n",int(st.state),st.info.build,st.failure.c_str());
      }
      if(u.state==Editor::UpdateOffer::Downloading&&(editor.page==Page::Appliances||editor.page==Page::Device||editor.page==Page::Wifi))uiDirty=true;
      // The new binary is in place: the supervisor starts it, blank and stopped (never --load).
      if(u.state==Editor::UpdateOffer::Restarting&&now>=updateRestartAt)running=0;
    }
    // ---- Bluetooth MIDI
    {
      auto &b=editor.bluetooth;
      if(b.enabled!=bluetoothApplied.enabled)bluetooth.enable(b.enabled);
      if(b.remembered!=bluetoothApplied.remembered&&!b.remembered.empty())bluetooth.remember(b.remembered,b.rememberedType);
      if(b.speakers!=bluetoothApplied.speakers)bluetooth.rememberSpeakers(b.speakers);
      bluetoothApplied=b;
      if(b!=bluetoothSaved){if(!saveBluetoothSettings(b,bluetoothPath,err)){editor.say(err);noticeUntil=now+std::chrono::seconds(2);}bluetoothSaved=b;}
      if(editor.bluetoothCommand.serial!=bluetoothDone){
        bluetoothDone=editor.bluetoothCommand.serial;const auto &c=editor.bluetoothCommand;
        if(c.connect)bluetooth.connect(c.address,c.type);else bluetooth.disconnect(c.address);
      }
      // SEARCH pressed: look for a while, on this page only (nothing is scanned for otherwise)
      if(editor.bluetoothSearch!=bluetoothSearched){bluetoothSearched=editor.bluetoothSearch;searchUntil=now+std::chrono::seconds(BluetoothSearchSeconds);searchSide=editor.bluetoothSide;}
      if(editor.page!=Page::Bluetooth||editor.bluetoothSide!=searchSide)searchUntil=now;
      {const bool looking=b.enabled&&now<searchUntil;bluetooth.scan(!looking?Bluetooth::LookNowhere:searchSide==BluetoothMidi?Bluetooth::LookMidi:Bluetooth::LookSpeakers);if(editor.bluetoothView.searching!=looking){editor.bluetoothView.searching=looking;uiDirty=true;}}
      if(now>=bluetoothAt){
        bluetoothAt=now+std::chrono::milliseconds(100);
        auto st=bluetooth.status();
        if(st.serial!=bluetoothShown){
          bluetoothShown=st.serial;auto &v=editor.bluetoothView;
          v.power=BluetoothView::Power(int(st.power));v.failure=st.failure;v.audioFailure=st.audioFailure;std::vector<BluetoothView::Device> found;
          for(auto &d:st.found)found.push_back({d.name,d.address,d.addressType,d.connected,d.connecting,false,d.audio,d.streaming,d.known});
          for(auto &l:st.links)if(!l.central)found.push_back({l.name,l.address,1,true,false,true});
          numberTwins(found);
          const auto said=editor.noticeSerial;editor.bluetoothFound(std::move(found));
          if(editor.noticeSerial!=said){noticeUntil=now+std::chrono::milliseconds(editor.noticeMs);editor.noticeMs=1200;uiDirty=true;}
          if(editor.page==Page::Bluetooth||editor.page==Page::Device)uiDirty=true;
        }
      }
      // Incoming notes play the selected track; an incoming clock leads the tracker (tempo, start, stop).
      const bool tracker=editor.inTracker();
      midiPort.liveTrack=tracker?editor.track:-1;
      int follow=0;float incoming=midiPort.clockBpm.load();
      if(b.followClock&&incoming>0)follow=std::abs(incoming-float(editor.externalBpm))<.75f&&editor.externalBpm?editor.externalBpm:std::clamp(int(std::lround(incoming)),20,300);
      if(follow!=editor.externalBpm){editor.externalBpm=follow;syncNeeded=uiDirty=true;}
      uint32_t starts=midiPort.starts.load(),stops=midiPort.stops.load();
      if(starts!=midiStarts||stops!=midiStops){
        if(b.followClock&&tracker){
          if(starts!=midiStarts&&!editor.playing){editor.playing=true;syncNeeded=uiDirty=true;}
          if(stops!=midiStops&&editor.playing){editor.playing=false;syncNeeded=uiDirty=true;}
        }
        midiStarts=starts;midiStops=stops;
      }
      midiPort.clockOut=b.clockOut&&!editor.externalBpm;   // (never echo a clock the tracker follows)
      midiPort.notesOut=b.notesOut;
    }
    // The TRACKER's LIFEBLOOD (Y): the FX audio runs the network over the tracker's twelve tracks
    // (the tracker's own audio is its source and plays the result) while the tracker is shown.
    const bool trackerNet=editor.trackerNetwork&&editor.trackerLifeblood&&editor.inTracker();
    if(trackerNet){effects.setSource(&audio);if(!effects.active())trackerNetworkDue=true;audio.setLifeblood(effects.active()?&effects:nullptr);trackerNetworkActive=true;}
    else if(trackerNetworkActive){trackerNetworkActive=false;audio.setLifeblood(nullptr);effects.setSource(nullptr);effects.activate(false);syncNeeded=true;}
    const bool parliamentNet=editor.inOrchestra()?editor.orchestra&&editor.orchestra->lifeblood:editor.inParliament()&&editor.parliament&&editor.parliament->lifeblood;
    const bool networkShown=editor.inLifeblood()||trackerNet||parliamentNet||(editor.inGranola()&&editor.granola&&editor.granola->lifeblood)||(editor.inDrumatic()&&editor.drumatic&&editor.drumatic->lifeblood)||(editor.inVault()&&!editor.inParliament()&&editor.vault&&editor.vault->lifeblood)||(editor.inFireflies()&&!editor.inParliament()&&editor.fireflies&&editor.fireflies->lifeblood)||(editor.inSeance()&&!editor.inParliament()&&editor.seance&&editor.seance->lifeblood);
    if(networkShown){
      // USB inputs: a stereo firmware is one IN; separate tracks (3, 6, or the DUELER's 8) are track inputs.
      // In GRANOLA the inputs are its six tracks, in the TRACKER its twelve (at the tracker's tempo).
      int usb=audio.stats.usbState.load(),channels=audio.stats.usbChannels.load();
      editor.lbInputs=trackerNet?Tracks:editor.inOrchestra()?OrchestraLanes:editor.inParliament()?ParliamentSeats:editor.inGranola()?GranolaTracks:editor.inDrumatic()?DrumaticRows:editor.inFireflies()&&editor.fireflies?editor.fireflies->patch.bodies:editor.inSeance()&&editor.seance?1+int(editor.seance->plan.engines.size()):editor.inVault()?0:usb==4||(usb==1&&channels==1)?0:usb==1?std::min(channels,LifebloodUsbTracks):-1;
      editor.lbHeard=audio.stats.lifebloodHeard.load();
      editor.lbClockBpm=trackerNet?(editor.externalBpm>0?editor.externalBpm:int(editor.project.bpm)):editor.inParliament()&&editor.parliament?editor.parliament->tempo:editor.inVault()&&editor.vault?editor.vault->tempo:editor.inFireflies()&&editor.fireflies?editor.fireflies->bpm():editor.inGranola()||editor.inDrumatic()||editor.inSeance()?0:audio.stats.usbClock.load()?int(audio.stats.usbBpm.load()+.5f):0;
      // Animation and angiogenesis run on the UI thread; the audio only sees networks.
      static auto lastTick=now;float dt=std::chrono::duration<float>(now-lastTick).count();lastTick=now;
      // (In the TRACKER only the network changed: the pattern need not go to the audio again.)
      if(editor.lifebloodTick(std::min(dt,.1f))){if(trackerNet)trackerNetworkDue=true;else syncNeeded=true;}
    }
    if((syncNeeded||granolaNetworkDue||trackerNetworkDue)&&networkShown&&editor.lifeblood){
      granolaNetworkDue=false;
      auto&s=*editor.lifeblood;const int tempo=(trackerNet||editor.inParliament()||editor.inVault()||editor.inFireflies())&&editor.lbClockBpm>0?editor.lbClockBpm:s.tempo;
      // (In the TRACKER the pattern still has to reach the tracker's audio below.)
      if(effects.submit(s.network,tempo,s.mix,editor.lbBypass,editor.device,s.master,s.fadeIn,s.fadeOut)){effects.activate(true);trackerNetworkDue=false;if(!trackerNet&&!editor.inParliament())syncNeeded=false;}
    }
    if(syncNeeded&&editor.inFx()&&editor.fxRack){
      if(effects.submit(*editor.fxRack,editor.device)){effects.activate(true);syncNeeded=false;}
    }
    // The audio swapped the queued pattern in at its bar: the editor takes it.
    if(editor.queuedPattern>=0&&editor.queueSubmitted&&audio.stats.patternGeneration.load(std::memory_order_acquire)==editor.queuedGeneration){
      int slot=editor.queuedPattern;editor.adoptQueuedPattern();
      editor.say("PATTERN "+std::to_string(slot+1)+" PLAYING");noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(1200);
      uiDirty=syncNeeded=true;
    }
    if(syncNeeded&&editor.inTracker()&&editor.queuedPattern>=0&&!editor.queueSubmitted){
      auto queued=*editor.queuedProject;if(editor.externalBpm>0)queued.bpm=uint16_t(editor.externalBpm);
      editor.queueSubmitted=audio.submit(queued,true,-1,nullptr,&editor.device,false,
        PatternSync{editor.queuedGeneration,true,false,editor.sessionDefaults.quantize});
    }
    // (PARLIAMENT hosts the TRACKER: its project still goes to the tracker's audio, which PARLIAMENT plays)
    if(!syncNeeded&&(editor.inTracker()||editor.inParliament())&&audio.stale())syncNeeded=true;   // (MORPHINE's waves are read)
    if(syncNeeded&&(editor.inTracker()||editor.inParliament())&&(editor.queuedPattern<0||editor.queueSubmitted)){
      if(!trackerNet&&!editor.inParliament())effects.activate(false);
      auto preview=editor.previewProject();auto event=editor.previewStep();
      if(audio.submit(preview,editor.playing,editor.auditionSerial!=auditionSeen?editor.track:-1,
          editor.auditionSerial!=auditionSeen?&event:nullptr,&editor.device,!editor.editing,
          PatternSync{editor.patternGeneration,false,editor.queuedPattern>=0,editor.sessionDefaults.quantize})){
        syncNeeded=false;auditionSeen=editor.auditionSerial;
      }
    }
    if(homeBefore&&editor.atHome()&&!savePending)restEngines();
    if(savePending && now>=saveAt) {
      bool saved=saveSlot<0?(err=SessionsFull,false):savingStudio?studioSave(saveSlot,err):savingLifeblood?saveLifeblood(*editor.lifeblood,lifebloodPath(lifebloodBankRoot,saveSlot),err):savingFx?saveFxRack(*editor.fxRack,fxSessionPath(fxBankRoot,saveSlot),err,editor.fxBank.get()):trackerSave(saveSlot,err);
      if(saved) {
        editor.dirty=false;if(savingStudio){}else if(savingLifeblood){editor.lbActiveSession=saveSlot;editor.lbSessionState=scanLifeblood(lifebloodBankRoot);}else if(savingFx){editor.fxActiveSession=saveSlot;editor.fxSessionState=scanFxSessions(fxBankRoot);}else {editor.activeSession=saveSlot;editor.sessionState=sessionBank.scan();}
        editor.status=savingStudio?"RECORDER SESSION "+std::to_string(saveSlot+1)+" SAVED":savingLifeblood?(editor.lifeblood->activeSnapshot>=0&&editor.page==Page::LifebloodSnapshots?"SNAPSHOT "+std::to_string(editor.lifeblood->activeSnapshot+1)+" STORED IN SESSION "+std::to_string(saveSlot+1):"LIFEBLOOD SESSION "+std::to_string(saveSlot+1)+" SAVED"):savingFx&&editor.page==Page::FxSnapshots&&editor.fxBank&&editor.fxBank->active>=0?"SNAPSHOT "+std::to_string(editor.fxBank->active+1)+" STORED IN SESSION "+std::to_string(saveSlot+1):savingPattern?"PATTERN "+std::to_string(editor.patternSlot+1)+" SAVED":"SESSION "+std::to_string(saveSlot+1)+" SAVED";
      } else editor.status="SAVE FAILED: "+err;
      editor.say(editor.status);
      savePending=false;savingPattern=false;savingFx=false;savingLifeblood=false;savingStudio=false;
      if(exitAfterSave){
        exitAfterSave=false;
        if(saved)editor.leaveAppliance();
        else {editor.exitStage=Editor::ExitStage::None;editor.say("SAVE FAILED - "+err);}
        syncNeeded=true;
      }
      noticeUntil=now+std::chrono::milliseconds(1400);uiDirty=true;
    }
#ifdef AMALTHEA_BRICK
    if(idle.dark)uiDirty=false;   // the panel is off: no frames are drawn until a button wakes it
    const bool canDraw=!idle.dark;
#else
    const bool canDraw=true;
#endif
    // The DJ filter locked to a part of an appliance that is no longer shown (another appliance, home): unlocked,
    // back on the whole output.
    if(brickPro()&&djFilter().locked()&&int(djLockHere(editor).target)!=djFilter().target.load()){djFilter().unlock();uiDirty=true;}
    if (canDraw && (uiDirty ||
        ((editor.inAppliance()||editor.inLifeblood()||editor.page==Page::Mixer || (editor.playing && editor.page==Page::Pattern)) && now - lastDraw >= std::chrono::milliseconds(33)))) {
      uiDirty = false;
      if(idle.dark)canvas.rect(0,0,canvas.w,canvas.h,0);   // (the Brick's panel is off: nothing to draw)
      else {
        drawUI(canvas, editor, audio.stats, help);
        if(brickPro())drawDjBadge(canvas,djFilter().value.load(std::memory_order_relaxed),djFilter().locked(),djLockName);
      }
#ifdef AMALTHEA_BRICK
      brick.present(canvas);
#else
      Canvas sim(w + 240, h);
      sim.rect(0, 0, sim.w, sim.h, 0x24322e);
      for (int y = 0; y < h; y++)
        std::copy_n(canvas.pixels.data() + y * w, w,
                    sim.pixels.data() + y * sim.w);
      for (auto b : buttons(w, h)) {
        sim.rect(b.x, b.y, b.w, b.h, 0x3e554b);
        sim.text(b.x + 5, b.y + 4, b.label, std::max(14, 20 * h / 768),
                 0xeaf1ed);
      }
      sim.text(w + 10, 610 * h / 768, "H HELP", 22, 0x82e6af);
      sim.text(w + 10, 655 * h / 768, "F1 BRICK", 20, 0xeaf1ed);
      sim.text(w + 10, 700 * h / 768, "F2 RG35XX", 20, 0xeaf1ed);
      SDL_UpdateTexture(texture, nullptr, sim.pixels.data(), sim.w * 4);
      SDL_RenderClear(renderer);
      SDL_RenderCopy(renderer, texture, nullptr, nullptr);
      SDL_RenderPresent(renderer);
#endif
      lastDraw = now;
    }
    if(editor.poweringOff && !shutdownLaunched && !savePending && now>=shutdownAt) {
      shutdownLaunched=true;
#ifdef AMALTHEA_BRICK
      sync();
      char off[]="/sbin/poweroff",again[]="/sbin/reboot";char *command=editor.rebooting?again:off;char *args[]={command,nullptr};
      int result=posix_spawn(&shutdownChild,command,nullptr,nullptr,args,environ);
      if(result) {
        editor.say(editor.rebooting?"REBOOT FAILED":"POWER OFF FAILED");editor.poweringOff=editor.powerPrompt=editor.rebooting=false;
        noticeUntil=now+std::chrono::seconds(3);uiDirty=true;
        shutdownLaunched=false;shutdownChild=-1;
      }
#else
      running=0; // The simulator closes itself; it never shuts down the laptop.
#endif
    }
#ifdef AMALTHEA_BRICK
    if(shutdownChild>0) {
      int status=0;
      if(waitpid(shutdownChild,&status,WNOHANG)==shutdownChild) {
        shutdownChild=-1;
        if(!WIFEXITED(status) || WEXITSTATUS(status)!=0) {
          editor.say(editor.rebooting?"REBOOT FAILED":"POWER OFF FAILED");
          editor.poweringOff=editor.powerPrompt=editor.rebooting=false;shutdownLaunched=false;noticeUntil=now+std::chrono::seconds(3);uiDirty=true;
        }
      }
    }
#endif
    std::this_thread::sleep_for(std::chrono::milliseconds(4));
  }
  stopProfiler();
  if(job.thread.joinable()){job.cancel=true;job.thread.join();}
  if(savePending) {
    bool saved=saveSlot<0?(err=SessionsFull,false):savingStudio?studioSave(saveSlot,err):savingLifeblood?saveLifeblood(*editor.lifeblood,lifebloodPath(lifebloodBankRoot,saveSlot),err):savingFx?saveFxRack(*editor.fxRack,fxSessionPath(fxBankRoot,saveSlot),err,editor.fxBank.get()):trackerSave(saveSlot,err);
    if(!saved)fprintf(stderr,"%s\n",err.c_str());
  }
#ifndef AMALTHEA_BRICK
  SDL_CloseAudioDevice(device);
  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
#endif
#ifdef AMALTHEA_BRICK
  fprintf(stderr,"maximum 256-frame render=%llu us\n",(unsigned long long)brick.maxRenderUs.load());
#endif
  fprintf(stderr, "audio blocks=%llu xruns=%llu steals=%llu\n",
          (unsigned long long)audio.stats.blocks.load(),
          (unsigned long long)audio.stats.overruns.load(),
          (unsigned long long)audio.stats.steals.load());
  fprintf(stderr,"note auditions=%llu last=%d\n",(unsigned long long)audio.stats.auditions.load(),audio.stats.auditionNote.load());
  for(int t=0;t<Tracks;t++) fprintf(stderr,"track %02d triggers=%llu\n",t+1,(unsigned long long)audio.stats.triggers[t].load());
  if(clockThread.joinable())clockThread.join();
  return 0;
}
