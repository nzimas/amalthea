#include "audio.hpp"
#include "fx_audio.hpp"
#include "lifeblood.hpp"
#include "usb_audio_out.hpp"
#include "core.hpp"
#include "sessions.hpp"
#include "ui.hpp"
#include "performance.hpp"
#include "studio.hpp"
#include "studio_recorder.hpp"
#include "bluetooth.hpp"
#include "wifi.hpp"
#include "updater.hpp"
#include "harvester.hpp"
#include "granola.hpp"
#include "granola_dsp.hpp"
#include "granola_ballsy.hpp"
#include "outbox.hpp"
#include "harvest_net.hpp"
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
struct AudioRouter {Audio&tracker;FxAudio&fx;StudioPlayer&player;GranolaAudio&granola;void render(float*out,int n){if(player.active())player.render(out,n);else if(granola.active())granola.render(out,n);else if(fx.active())fx.render(out,n);else tracker.render(out,n);}};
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
  // cool tone (they move between tracks); PERFORMANCE: F1 alone, bright yellow (it leaves the
  // mode); elsewhere (the other appliances, the appliance menu): off.
  enum class Keys { Off, Tracker, Performance };
  static void writeLed(const char*name,const char*value){FILE*f=fopen((std::string("/sys/class/led_anim/")+name).c_str(),"w");if(f){fputs(value,f);fclose(f);}}
  static void led(const char*key,const char*rgb){
    std::string k(key);
    if(!rgb){writeLed(("effect_"+k).c_str(),"0");return;}
    writeLed(("effect_rgb_hex_"+k).c_str(),rgb);writeLed(("effect_cycles_"+k).c_str(),"-1");writeLed(("effect_"+k).c_str(),"4");
  }
  Keys keys=Keys::Off;bool keysSet=false;
  void lightKeys(Keys k){
    if(keysSet&&k==keys)return;
    keys=k;keysSet=true;
    if(k==Keys::Performance){led("f1","FFFF00 ");led("f2",nullptr);}
    else if(k==Keys::Tracker){led("f1","1E4A6E ");led("f2","1E4A6E ");}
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
      float data[256 * 2], out8[256 * OutboxOutputs];
      int16_t pcmData[256 * 2];
      sched_param param{};
      param.sched_priority = 12;
      int rt = pthread_setschedparam(pthread_self(), SCHED_FIFO, &param);
      fprintf(stderr, "audio realtime scheduling: %s\n",
              rt ? "unavailable" : "enabled");
      while (audioRun) {
        bool fxMode=effects.active();
        auto renderStart=std::chrono::steady_clock::now();
        const bool outboxOn=outbox.present();bool routed=false;
        if(player&&player->active())player->render(data,256);else if(granola&&granola->active()){granola->render(data,256,outboxOn?out8:nullptr);routed=outboxOn;}else if(effects.active())effects.render(data,256);else audio.render(data,256);
        if(outboxOn){
          if(!routed){std::fill(out8,out8+256*OutboxOutputs,0.f);for(int i=0;i<256;i++){out8[i*OutboxOutputs]=data[i*2];out8[i*OutboxOutputs+1]=data[i*2+1];}}
          outbox.push(out8,256);
        }
        auto renderUs=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-renderStart).count();
        maxRenderUs.store(std::max(maxRenderUs.load(),uint64_t(renderUs)));
        if(fxMode)audio.stats.fxRenderMaxUs.store(std::max(audio.stats.fxRenderMaxUs.load(),uint64_t(renderUs)));
        // Stereo mix to USB (pre codec volume, like a line output). Never blocks.
        usbOut.push(data,256);
        // The Brick's codec plays its first channel on the jack's right side: the frames go
        // to it with left and right exchanged, so the jack matches the mix (and USB out).
        for (int i = 0; i < 256; i++) {
          pcmData[2 * i] = int16_t(data[2 * i + 1] * 32767);
          pcmData[2 * i + 1] = int16_t(data[2 * i] * 32767);
        }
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
  StudioRecorder recorder;StudioPlayer player;GranolaAudio granola;
  Audio audio(budget);FxAudio effects(audio.stats);AudioRouter router{audio,effects,player,granola};
  audio.setRecorder(&recorder);effects.setRecorder(&recorder);granola.setRecorder(&recorder);
  // Bluetooth MIDI: the radio's thread and the audio meet in the port.
  MidiPort midiPort;audio.setMidi(&midiPort);
  const auto bluetoothPath=(std::filesystem::path(projectPath).parent_path()/"bluetooth.amalthea").string();
  if(std::filesystem::exists(bluetoothPath)&&!loadBluetoothSettings(editor.bluetooth,bluetoothPath,err))std::fprintf(stderr,"%s\n",err.c_str());
  Bluetooth bluetooth(midiPort,"/mnt/UDISK/amalthea-linux/app/bluetooth");
  BluetoothSettings bluetoothApplied=editor.bluetooth,bluetoothSaved=editor.bluetooth;
  bluetooth.enable(editor.bluetooth.enabled);
  if(!editor.bluetooth.remembered.empty())bluetooth.remember(editor.bluetooth.remembered,editor.bluetooth.rememberedType);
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
  Updater updater("/mnt/UDISK/amalthea-linux/app/amalthea",AMALTHEA_BUILD,installedRoot,update::Base);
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
  Brick brick;brick.player=&player;brick.granola=&granola;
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
      {316, Action::Play}, {317, Action::PrevTrack}, {318, Action::NextTrack}};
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
  auto start=std::chrono::steady_clock::now(), lastDraw=start, saveAt=start, noticeUntil=start;
  SessionBank sessionBank(projectPath);
  const auto fxBankRoot=(std::filesystem::path(projectPath).parent_path()/"fx-session-slots").string();
  const auto lifebloodBankRoot=(std::filesystem::path(projectPath).parent_path()/"lifeblood-session-slots").string();
  // STUDIO: session files beside the other banks; takes on the SD card (a local folder off the Brick).
  const auto studioBankRoot=(std::filesystem::path(projectPath).parent_path()/"studio-session-slots").string();
  const auto studioLocalCard=(std::filesystem::path(projectPath).parent_path()/"studio-card").string();
  std::string studioCard;
  bool savingStudio=false;
  editor.sessionState=sessionBank.scan();
  int saveSlot=0;
  bool savingPattern=false,exitAfterSave=false,savingFx=false,savingLifeblood=false;
  bool granolaExitSave=false;   // GRANOLA: leave after saving (its file work is in granolaWork)
  SessionButton sessionButton;
  RandomizerButton randomizerButton;
  PerfButton perfButton;   // PERFORMANCE: B / A / Y tap or hold (lock)
  // GRANOLA's track page: A taps (new LFOs) or, held, clears them (PerfButton's lock).
  auto perfPage=[&]{return editor.page==Page::Performance||(editor.inGranola()&&editor.page==Page::GranolaTrack&&!editor.shift);};
  // GRANOLA: B held anywhere B means something (the track, its settings, the LFOs) turns PERF on and off.
  auto granolaPerfPage=[&]{return editor.inGranola()&&!editor.shift&&(editor.page==Page::GranolaTrack||editor.page==Page::GranolaSettings||editor.page==Page::GranolaLfo);};
  auto perfKey=[&](Action a){return (editor.page==Page::Performance&&(a==Action::TrackSettings||a==Action::ColumnSettings||a==Action::Master))||(perfPage()&&editor.page!=Page::Performance&&a==Action::ColumnSettings)||(granolaPerfPage()&&a==Action::TrackSettings);};
  auto perfOrGranola=[&]{return perfPage()||granolaPerfPage();};
  PowerButton powerButton;
  auto shutdownAt=start;
  bool shutdownLaunched=false;
#ifdef AMALTHEA_BRICK
  pid_t shutdownChild=-1;
#endif
  auto millis=[&]() { return uint64_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-start).count()); };
  int held = -1;
  bool triggers[2]{};
  auto repeat = start;
  auto bannerUntil = start, effectUntil = start, volumeUntil = start;
#ifdef AMALTHEA_BRICK
  editor.volume = std::max(0,brick.volumePercent());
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
      if(editor.exitSaveRequested&&editor.inGranola()){editor.exitSaveRequested=false;granolaExitSave=true;}
      if(editor.exitSaveRequested){editor.exitSaveRequested=false;exitAfterSave=savePending=true;savingFx=editor.inFx();savingLifeblood=editor.inLifeblood();savingStudio=editor.inStudio();
        saveSlot=savingStudio?(editor.studio&&editor.studio->activeSession>=0?editor.studio->activeSession:editor.studio?editor.studio->sessionSlot:0):savingLifeblood?(editor.lbActiveSession>=0?editor.lbActiveSession:editor.lbSessionSlot):savingFx?(editor.fxActiveSession>=0?editor.fxActiveSession:editor.fxSessionSlot):(editor.activeSession>=0?editor.activeSession:editor.sessionSlot);
        saveAt=std::chrono::steady_clock::now()+std::chrono::milliseconds(180);}
      syncNeeded=true;return;
    }
    if(savePending){if(a==Action::ShiftUp||a==Action::Shift2Up)editor.action(a);return;}
    // STUDIO bank: tap loads, hold saves the selected slot (the work is done below, with the files).
    if(editor.inStudio()&&(a==Action::Save||a==Action::Load||a==Action::SaveSession||a==Action::LoadSession||a==Action::SavePattern||a==Action::LoadPattern)){
      if(editor.page==Page::StudioSessions&&editor.studio)editor.studio->request=a==Action::Save||a==Action::SaveSession||a==Action::SavePattern?StudioState::SaveSession:StudioState::LoadSession;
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
    // Keyboard shortcuts resolve the current page; timed physical gestures carry
    // their bank identity from button-down, even if another control changes pages.
    // LIFEBLOOD banks: the editor handles snapshot gestures; session file work follows below.
    bool lifebloodBank=editor.inLifeblood()&&(a==Action::Save||a==Action::Load||a==Action::SavePattern||a==Action::LoadPattern||a==Action::SaveSession||a==Action::LoadSession);
    if(lifebloodBank&&(a==Action::Save||a==Action::Load)){
      bool snapshots=editor.page==Page::LifebloodSnapshots;
      a=a==Action::Save?(snapshots?Action::SavePattern:Action::SaveSession):(snapshots?Action::LoadPattern:Action::LoadSession);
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
    if (!lifebloodBank&&a == Action::SaveSession) {
      if(savePending)return;
      savingFx=editor.inFx();savingLifeblood=false;
      saveSlot=savingFx?editor.fxSessionSlot:savingPattern?std::max(0,editor.activeSession):editor.sessionSlot;
      editor.say(savingPattern?"SAVING PATTERN "+std::to_string(editor.patternSlot+1):"SAVING SESSION "+std::to_string(saveSlot+1));
      savePending=true;
      // Present the message before the atomic write, following the Bigorna-derived UI.
      saveAt=std::chrono::steady_clock::now()+std::chrono::milliseconds(180);
      noticeUntil=saveAt+std::chrono::seconds(2);
      return;
    }
    if (!lifebloodBank&&a == Action::LoadSession) {
      if(editor.inFx()){
        if(loadFxRack(*editor.fxRack,fxSessionPath(fxBankRoot,editor.fxSessionSlot),err)){
          editor.fxActiveSession=editor.fxSessionSlot;editor.say("FX RACK SESSION "+std::to_string(editor.fxSessionSlot+1)+" LOADED");
        }else editor.say(err);
        noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(1400);syncNeeded=true;return;
      }
      if (sessionBank.load(editor.sessionSlot,editor,err)) {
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
    if(editor.exitSaveRequested&&editor.inGranola()){editor.exitSaveRequested=false;granolaExitSave=true;}
    if(editor.exitSaveRequested){
      editor.exitSaveRequested=false;exitAfterSave=true;savePending=true;savingFx=editor.inFx();savingLifeblood=editor.inLifeblood();savingStudio=editor.inStudio();
      saveSlot=savingStudio?(editor.studio&&editor.studio->activeSession>=0?editor.studio->activeSession:editor.studio?editor.studio->sessionSlot:0):savingLifeblood?(editor.lbActiveSession>=0?editor.lbActiveSession:editor.lbSessionSlot):savingFx?(editor.fxActiveSession>=0?editor.fxActiveSession:editor.fxSessionSlot):(editor.activeSession>=0?editor.activeSession:editor.sessionSlot);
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
        if(loadLifeblood(*editor.lifeblood,lifebloodPath(lifebloodBankRoot,slot),err)){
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
      if(request==1){if(loadFxRack(*editor.fxRack,fxSessionPath(fxBankRoot,editor.fxSessionSlot),err)){editor.fxActiveSession=editor.fxSessionSlot;editor.say("FX RACK SESSION LOADED");}else editor.say(err);noticeUntil=std::chrono::steady_clock::now()+std::chrono::milliseconds(1400);}
      else {savingFx=savePending=true;saveSlot=editor.fxSessionSlot;editor.say("SAVING FX RACK SESSION "+std::to_string(saveSlot+1));saveAt=std::chrono::steady_clock::now()+std::chrono::milliseconds(180);noticeUntil=saveAt+std::chrono::seconds(2);}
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
  std::array<std::shared_ptr<GranolaInstrument>,GranolaTracks> granolaInstruments{};   // the SYNTH tracks' engines, played live by BALLSY
  std::shared_ptr<const GranolaSample> granolaPicked;   // the audition's sample (Enter keeps it)
  struct GranolaJob { std::thread thread; std::atomic<bool> done{false}; std::shared_ptr<GranolaSample> sample; std::string path,error; bool keep=false; int track=0; uint64_t reload=0; ~GranolaJob(){if(thread.joinable())thread.join();} };
  std::unique_ptr<GranolaJob> granolaJob;
  // SYNTH tracks: their line rendered by the hybrid on a thread, one track at a time, a moment after the last edit.
  struct GranolaSynthJob { std::thread thread; std::atomic<bool> done{false}; std::shared_ptr<GranolaSample> sample; std::shared_ptr<GranolaInstrument> instrument; std::vector<GranolaNote> steps; int ticks=0,track=0; uint64_t serial=0; ~GranolaSynthJob(){if(thread.joinable())thread.join();} };
  std::unique_ptr<GranolaSynthJob> granolaSynthJob;
  std::array<uint64_t,GranolaTracks> granolaSynthWanted{},granolaSynthDone{};std::array<bool,GranolaTracks> granolaWasSynth{},granolaWasLil{};
  std::array<std::chrono::steady_clock::time_point,GranolaTracks> granolaSynthAt{};
  // Loads waiting their turn, one at a time: a session brings up to six; a newer audition
  // replaces one still waiting.
  struct GranolaWant { std::string path; bool keep; int track; };
  std::deque<GranolaWant> granolaQueue;
  uint64_t granolaSeenRevision=~0ull,granolaSeenBrowse=0,granolaSeenAudition=0,granolaSeenLoad=0;
  bool granolaActive=false,granolaNetworkDue=false;std::array<uint64_t,GranolaTracks> granolaSeenHeads{},granolaSeenReload{};
  auto granolaAuditionAt=std::chrono::steady_clock::now();bool granolaAuditionDue=false;
  const auto granolaBankRoot=(std::filesystem::path(projectPath).parent_path()/"granola-session-slots").string();
  auto granolaScan=[&]{
    auto&g=*editor.granola;std::string status;g.shelves.clear();g.problem.clear();
    std::string card=studioCardRoot(studioLocalCard,status);
    if(card.empty()){g.problem="NO SD CARD";return;}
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
      if(!own.entries.empty())g.shelves.push_back(std::move(own));
      for(auto&[rel,shelf]:inner){std::sort(shelf.entries.begin(),shelf.entries.end(),byName);g.shelves.push_back(std::move(shelf));}
    };
    std::vector<fs::path> dirs;GranolaShelf loose;loose.name=loose.group="SAMPLES";
    for(fs::directory_iterator it(root,ec),end;it!=end&&!ec;it.increment(ec)){
      if(it->is_directory(ec))dirs.push_back(it->path());
      else if(it->is_regular_file(ec)&&wav(it->path()))loose.entries.push_back({it->path().string(),upper(it->path().stem().string())});
    }
    std::sort(dirs.begin(),dirs.end());
    for(auto&d:dirs)shelfOf(d,upper(d.filename().string()));
    std::sort(loose.entries.begin(),loose.entries.end(),[](const GranolaEntry&a,const GranolaEntry&b){return a.name<b.name;});
    if(!loose.entries.empty())g.shelves.push_back(std::move(loose));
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
      const auto&own=g.track[size_t(g.selected)].path;
      for(int s=0;s<int(g.shelves.size());++s)for(int k=0;k<int(g.shelves[size_t(s)].entries.size());++k)
        if(!own.empty()&&g.shelves[size_t(s)].entries[size_t(k)].path==own){g.shelf=s;g.entry=k;g.pickFolder=false;}
    }
    g.shelf=std::clamp(g.shelf,0,std::max(0,int(g.shelves.size())-1));
    g.entry=g.shelves.empty()?0:std::clamp(g.entry,0,std::max(0,int(g.shelves[size_t(g.shelf)].entries.size())-1));
  };
  auto granolaStartJob=[&](const std::string&path,bool keep,int track){
    granolaJob=std::make_unique<GranolaJob>();auto*job=granolaJob.get();job->path=path;job->keep=keep;job->track=track;job->reload=editor.granola->reload[size_t(track)];
    job->thread=std::thread([job]{job->sample=granolaLoad(job->path,job->error);job->done=true;});
  };
  auto granolaKeep=[&](std::shared_ptr<const GranolaSample> s,int track){
    auto&g=*editor.granola;auto&t=g.track[size_t(track)];
    if(t.synth){t.path=s->path;return;}   // (switched to SYNTH while it loaded: kept for SAMPLE)
    granolaSamples[size_t(track)]=s;t.path=s->path;t.name=s->name;t.seconds=s->seconds();t.peaks=s->peaks;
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
  auto granolaLoadSession=[&](int slot){
    auto&g=*editor.granola;std::string why;
    LifebloodSession network;
    if(!loadGranola(g,network,granolaBankRoot,slot,why)){tell(why);return;}
    granolaPerfDrop(g);   // (a session loaded is the new state: PERF ends with nothing to restore)
    {std::map<std::string,std::string> index;bool indexed=false;
     for(auto&tr:g.track)granolaFind(tr.path,index,indexed);
     for(int k=0;k<GranolaSnapshots;k++)if(g.stored[size_t(k)])for(auto&tr:g.snapshots[size_t(k)].track)granolaFind(tr.path,index,indexed);}
    // LIFEBLOOD: the session's network on the six tracks (a session without one starts it blank).
    if(network.network.inputs!=GranolaTracks){uint32_t seed=network.seed;lifebloodSetInputs(network.network,GranolaTracks,0x3f,seed);network.seed=seed;}
    network.network.generation=++editor.lbGeneration;
    *editor.granolaLifeblood=network;editor.lbBypass=false;
    granolaQueue.clear();granolaPicked.reset();granola.audition(nullptr);
    for(int t=0;t<GranolaTracks;t++){
      granolaSamples[size_t(t)].reset();g.heads[size_t(t)]++;
      auto&tr=g.track[size_t(t)];granolaWasSynth[size_t(t)]=tr.synth;granolaSynthWanted[size_t(t)]=granolaSynthDone[size_t(t)]=~0ull;
      tr.steps.clear();tr.stepTicks=0;
      granolaWasLil[size_t(t)]=tr.lilliput;
      if(!tr.synth&&!tr.lilliput&&!tr.path.empty())granolaWant(tr.path,true,t);
    }
    g.activeSession=slot;++g.revision;granolaNetworkDue=true;
    tell("GRANOLA SESSION "+std::to_string(slot+1)+" LOADED");
  };
  auto granolaWork=[&]{
    // GRANOLA offers the OUTBOX 8: the bottom port turns host once no computer is attached.
    outboxDevice.want(editor.inGranola()&&editor.granola);
    if(!editor.inGranola()||!editor.granola){
      if(granolaActive){
        granolaActive=false;granola.audition(nullptr);granolaPicked.reset();granolaQueue.clear();
        granola.setLifeblood(nullptr);effects.setSource(nullptr);effects.activate(false);granola.activate(false);
        GranolaState stopped;if(editor.granola){stopped=*editor.granola;stopped.playAll(false);}granola.submit(stopped,granolaSamples,granolaInstruments);
      }
      return;
    }
    auto&g=*editor.granola;
    if(granolaExitSave){
      granolaExitSave=false;std::string why;int slot=g.activeSession>=0?g.activeSession:g.sessionSlot;
      if(granolaSave(slot,why)){tell("GRANOLA SESSION "+std::to_string(slot+1)+" SAVED");editor.leaveAppliance();uiDirty=syncNeeded=true;return;}
      editor.exitStage=Editor::ExitStage::None;tell(why);
    }
    if(!granolaActive){granolaActive=true;granolaSeenRevision=~0ull;granolaSeenBrowse=g.browse;++g.browse;granolaSeenHeads.fill(~0ull);granolaSeenReload=g.reload;granola.activate(true);g.sessionState=scanGranola(granolaBankRoot);}
    // OUTBOX 8: the tab, the status and LIFEBLOOD's lanes follow the connection and the routing.
    {
      const bool present=outboxDevice.present();
      if(present!=g.outboxPresent){
        g.outboxPresent=present;tell(present?"OUTBOX 8 CONNECTED":"OUTBOX 8 DISCONNECTED",1400);
        if(!present&&g.settingsTab==GtOutbox){g.settingsTab=GtKey;g.settingsField=0;}
        uiDirty=true;
      }
      auto status=outboxDevice.status();if(status!=g.outboxStatus){g.outboxStatus=status;uiDirty=true;}
      uint8_t mask=0;std::array<std::string,6> names;
      for(int k=0;k<GranolaTracks;k++){if(g.outbox[size_t(k)])mask|=uint8_t(1u<<k);names[size_t(k)]=outboxDestinationName(g.outbox[size_t(k)]);}
      if(editor.lbLanes!=present||editor.lbLaneMask!=mask||editor.lbLaneNames!=names){editor.lbLanes=present;editor.lbLaneMask=mask;editor.lbLaneNames=names;uiDirty=true;}
    }
    // LIFEBLOOD (Y): a plug-in over the six tracks, no USB involved, until GRANOLA is left.
    if(g.lifeblood){effects.setSource(&granola);if(!effects.active())granolaNetworkDue=true;granola.setLifeblood(effects.active()?&effects:nullptr);}
    else{granola.setLifeblood(nullptr);if(effects.active())effects.activate(false);effects.setSource(nullptr);}
    if(g.browse!=granolaSeenBrowse){granolaSeenBrowse=g.browse;granolaScan();g.sessionState=scanGranola(granolaBankRoot);uiDirty=true;}
    if(g.sessionRequest){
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
        if(job->keep){auto&t=g.track[size_t(job->track)];t.peaks.clear();t.seconds=0;granolaSamples[size_t(job->track)].reset();++g.revision;}
        tell((job->keep?"TRACK "+std::to_string(job->track+1)+": ":std::string())+job->error,1800);
      }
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
    if(!granolaJob&&!granolaQueue.empty()){auto w=granolaQueue.front();granolaQueue.pop_front();granolaStartJob(w.path,w.keep,w.track);}
    // SOURCE: SAMPLE <-> SYNTH, and the SYNTH tracks' renders.
    for(int k=0;k<GranolaTracks;k++){
      auto&tr=g.track[size_t(k)];const size_t i=size_t(k);
      if(tr.synth!=granolaWasSynth[i]||tr.lilliput!=granolaWasLil[i]){   // (SOURCE: SAMPLE, SYNTH or LILLIPUT, which needs neither)
        granolaWasSynth[i]=tr.synth;granolaWasLil[i]=tr.lilliput;granolaSamples[i].reset();granolaInstruments[i].reset();tr.peaks.clear();tr.seconds=0;++g.revision;
        if(tr.synth)granolaSynthDone[i]=~0ull;else if(!tr.lilliput&&!tr.path.empty())granolaWant(tr.path,true,k);
      }
      if(tr.synth&&tr.synthSerial!=granolaSynthWanted[i]){granolaSynthWanted[i]=tr.synthSerial;granolaSynthAt[i]=now+std::chrono::milliseconds(160);}
    }
    if(granolaSynthJob&&granolaSynthJob->done){
      granolaSynthJob->thread.join();auto job=std::move(granolaSynthJob);auto&tr=g.track[size_t(job->track)];
      if(tr.synth&&job->sample){
        granolaSamples[size_t(job->track)]=job->sample;granolaInstruments[size_t(job->track)]=job->instrument;tr.seconds=job->sample->seconds();tr.peaks=job->sample->peaks;
        tr.steps=std::move(job->steps);tr.stepTicks=job->ticks;granolaSynthDone[size_t(job->track)]=job->serial;++g.revision;
      }
    }
    if(!granolaSynthJob)
      for(int k=0;k<GranolaTracks;k++){
        auto&tr=g.track[size_t(k)];const size_t i=size_t(k);
        if(!tr.synth||granolaSynthDone[i]==granolaSynthWanted[i]||now<granolaSynthAt[i])continue;
        granolaSynthJob=std::make_unique<GranolaSynthJob>();auto*job=granolaSynthJob.get();job->track=k;job->serial=granolaSynthWanted[i];
        job->thread=std::thread([job,syn=tr.syn,root=g.root,scale=g.scale]{float level=1;job->sample=granolaRenderSynth(syn,root,scale,job->steps,job->ticks,&level);if(job->sample)job->instrument=GranolaInstrument::make(syn,root,level);job->done=true;});
        break;
      }
    g.rendering=granolaSynthJob!=nullptr;
    g.loading=(granolaJob&&granolaJob->keep)||std::any_of(granolaQueue.begin(),granolaQueue.end(),[](const GranolaWant&w){return w.keep;});
    if(editor.page!=Page::GranolaPicker&&granola.auditioning()&&g.auditionPath.empty())granola.audition(nullptr);
    if(g.revision!=granolaSeenRevision||g.heads!=granolaSeenHeads){granolaSeenRevision=g.revision;granolaSeenHeads=g.heads;granola.submit(g,granolaSamples,granolaInstruments);}
    granola.report(g);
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
    if(!editor.studio||!editor.studio->request)return;
    auto&s=*editor.studio;int request=s.request;s.request=StudioState::None;std::string why;
    if(request==StudioState::Refresh)studioRefresh();
    else if(request==StudioState::LoadSession){
      if(player.active())player.stop();
      if(loadStudioSession(s,studioBankRoot,s.sessionSlot,why))tell("RECORDER SESSION "+std::to_string(s.sessionSlot+1)+" LOADED");else tell(why);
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
#endif
  while (running) {
    auto now = std::chrono::steady_clock::now();
#ifdef AMALTHEA_BRICK
    if(now>=batteryAt){pollBattery();batteryAt=now+std::chrono::seconds(20);}
#endif
    if(editor.inFx()){
      int count=audio.stats.usbChannels.load();if(count<1||count>6)count=6;
      if(count!=editor.fxVisibleChannels){editor.fxVisibleChannels=count;editor.fxChannel%=count;uiDirty=true;}
    }
    if(editor.splash&&now-start>=std::chrono::milliseconds(1400)){editor.splash=false;uiDirty=true;}
    // PERFORMANCE: the chain (with its LFOs) to the audio every 20 ms while the mode is on,
    // and once more as it is left (the chains ring out). F1 is lit while it leaves the mode.
    {
      const bool on=editor.page==Page::Performance&&editor.performance;
      static bool wasOn=false;static auto perfAt=now;static uint64_t perfSerial=0;
      if(on||wasOn){
        bool due=now>=perfAt||editor.performanceSerial!=perfSerial||on!=wasOn;
        if(due&&editor.performance){
          double dt=std::chrono::duration<double>(now-perfAt).count();if(!(dt>0&&dt<.25))dt=.02;
          auto frame=perfFrame(*editor.performance,on?dt:0);if(!on)frame.on=false;
          audio.perform(frame);perfAt=now+std::chrono::milliseconds(20);perfSerial=editor.performanceSerial;
        }
      }
#ifdef AMALTHEA_BRICK
      brick.lightKeys(on?Brick::Keys::Performance:
        !editor.splash&&editor.page!=Page::Appliances&&!editor.inAppliance()?Brick::Keys::Tracker:Brick::Keys::Off);
#endif
      wasOn=on;
    }
    if(auto gesture=powerButton.tick(millis());gesture!=Action::Reserved)apply(gesture);
    if(auto gesture=sessionButton.tick(millis());gesture!=Action::Reserved)apply(gesture);
    if(auto gesture=randomizerButton.tick(millis());gesture!=Action::Reserved)apply(gesture);
    if(perfButton.down&&!perfOrGranola())perfButton.down=false;
    if(auto gesture=perfButton.tick(millis());gesture!=Action::Reserved)apply(gesture);
    if(!editor.notice.empty() && now>=noticeUntil && !savePending) {editor.notice.clear();uiDirty=true;}
    if (editor.effectBanner && now >= effectUntil) { editor.effectBanner=false;uiDirty=true; }
    if (editor.volumeBanner && now >= volumeUntil) { editor.volumeBanner=false;uiDirty=true; }
    if (editor.trackBanner && now >= bannerUntil) {
      editor.trackBanner = false;
      uiDirty = true;
    }
    if (seconds > 0 && now - start > std::chrono::seconds(seconds))
      break;
#ifdef AMALTHEA_BRICK
    input_event ev{};
    while(read(brick.powerInput,&ev,sizeof ev)==sizeof ev) {
      if(ev.type==EV_KEY && ev.code==KEY_POWER) {
        if(ev.value==1)powerButton.press(millis());
        if(ev.value==0){auto gesture=powerButton.release(millis());if(gesture!=Action::Reserved)apply(gesture);}
      }
    }
    bool volumeKey=false;
    while(read(brick.volumeInput,&ev,sizeof ev)==sizeof ev)
      if(ev.type==EV_KEY && ev.value && (ev.code==KEY_VOLUMEUP || ev.code==KEY_VOLUMEDOWN))volumeKey=true;
    if(volumeKey || now>=volumePoll) {
      int actual=brick.volumePercent();
      if(volumeKey || (actual>=0 && actual!=editor.volume)) {
        if(actual>=0)editor.volume=actual;
        editor.volumeBanner=true;volumeUntil=now+std::chrono::milliseconds(1500);uiDirty=true;
      }
      volumePoll=now+std::chrono::milliseconds(80);
    }
    while (read(brick.input, &ev, sizeof ev) == sizeof ev) {
      if(ev.type==EV_KEY && physical.count(ev.code) && physical[ev.code]==Action::RandomizeColumn) {
        if(ev.value==1)randomizerButton.press(millis());
        if(ev.value==0){auto gesture=randomizerButton.release(millis());if(gesture!=Action::Reserved)apply(gesture);}
        continue;
      }
      if(ev.type==EV_KEY && (ev.value==0||ev.value==1) && physical.count(ev.code) && (perfKey(physical[ev.code])||(ev.value==0&&perfButton.down&&perfButton.code==ev.code))) {
        if(ev.value==1)perfButton.press(millis(),physical[ev.code],ev.code);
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
        if (physical.count(ev.code))
          apply(physical[ev.code]);
      }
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
      if(ev.type==SDL_WINDOWEVENT && ev.window.event==SDL_WINDOWEVENT_FOCUS_LOST){perfButton.down=false;sessionButton.down=false;powerButton.down=false;randomizerButton.down=false;}
      if (ev.type == SDL_MOUSEBUTTONUP) {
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
        else if((k==SDLK_a||k==SDLK_b||k==SDLK_y)&&perfKey(*key(k))){if(!ev.key.repeat)perfButton.press(millis(),*key(k),int(k));}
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
        } else if (auto a = key(k))
          apply(*a);
      }
      if (ev.type == SDL_MOUSEBUTTONDOWN) {
        int ww, hh;
        SDL_GetWindowSize(window, &ww, &hh);
        float sc = std::min(float(ww) / (w + 240), float(hh) / h);
        int mx = int((ev.button.x - (ww - (w + 240) * sc) / 2) / sc),
            my = int((ev.button.y - (hh - h * sc) / 2) / sc);
        for (auto b : buttons(w, h))
          if (mx >= b.x && mx < b.x + b.w && my >= b.y && my < b.y + b.h)
            {if(b.action==Action::Session)sessionButton.press(millis(),editor);else if(b.action==Action::RandomizeColumn)randomizerButton.press(millis());else if(perfKey(b.action))perfButton.press(millis(),b.action,-2);else apply(b.action);}
      }
    }
#endif
    studioWork();
    harvestWork();
    granolaWork();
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
      if(u.state==Editor::UpdateOffer::Downloading&&(editor.page==Page::Appliances||editor.page==Page::Device))uiDirty=true;
      // The new binary is in place: the supervisor starts it, blank and stopped (never --load).
      if(u.state==Editor::UpdateOffer::Restarting&&now>=updateRestartAt)running=0;
    }
    // ---- Bluetooth MIDI
    {
      auto &b=editor.bluetooth;
      if(b.enabled!=bluetoothApplied.enabled)bluetooth.enable(b.enabled);
      if(b.remembered!=bluetoothApplied.remembered&&!b.remembered.empty())bluetooth.remember(b.remembered,b.rememberedType);
      bluetoothApplied=b;
      if(b!=bluetoothSaved){if(!saveBluetoothSettings(b,bluetoothPath,err)){editor.say(err);noticeUntil=now+std::chrono::seconds(2);}bluetoothSaved=b;}
      if(editor.bluetoothCommand.serial!=bluetoothDone){
        bluetoothDone=editor.bluetoothCommand.serial;const auto &c=editor.bluetoothCommand;
        if(c.connect)bluetooth.connect(c.address,c.type);else bluetooth.disconnect(c.address);
      }
      bluetooth.scan(b.enabled&&editor.page==Page::Bluetooth);
      if(now>=bluetoothAt){
        bluetoothAt=now+std::chrono::milliseconds(100);
        auto st=bluetooth.status();
        if(st.serial!=bluetoothShown){
          bluetoothShown=st.serial;auto &v=editor.bluetoothView;
          v.power=BluetoothView::Power(int(st.power));v.failure=st.failure;v.devices.clear();
          for(auto &d:st.found)v.devices.push_back({d.name,d.address,d.addressType,d.connected,d.connecting,false});
          for(auto &l:st.links)if(!l.central)v.devices.push_back({l.name,l.address,1,true,false,true});
          if(editor.page==Page::Bluetooth||editor.page==Page::Device)uiDirty=true;
        }
      }
      // Incoming notes play the selected track; an incoming clock leads the tracker (tempo, start, stop).
      const bool tracker=!editor.inAppliance()&&editor.page!=Page::Appliances&&!editor.homeSettings;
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
    if(editor.inLifeblood()||(editor.inGranola()&&editor.granola&&editor.granola->lifeblood)){
      // FM1 inputs: a stereo firmware is one IN; separate tracks (6, or 3) are track inputs.
      // In GRANOLA the inputs are its six tracks.
      int usb=audio.stats.usbState.load(),channels=audio.stats.usbChannels.load();
      editor.lbInputs=editor.inGranola()?GranolaTracks:usb==4||(usb==1&&channels==1)?0:usb==1?std::min(channels,LifebloodTracks):-1;
      editor.lbHeard=audio.stats.lifebloodHeard.load();
      editor.lbClockBpm=editor.inGranola()?0:audio.stats.usbClock.load()?int(audio.stats.usbBpm.load()+.5f):0;
      // Animation and angiogenesis run on the UI thread; the audio only sees networks.
      static auto lastTick=now;float dt=std::chrono::duration<float>(now-lastTick).count();lastTick=now;
      if(editor.lifebloodTick(std::min(dt,.1f)))syncNeeded=true;
    }
    if((syncNeeded||granolaNetworkDue)&&(editor.inLifeblood()||(editor.inGranola()&&editor.granola&&editor.granola->lifeblood))&&editor.lifeblood){
      granolaNetworkDue=false;
      auto&s=*editor.lifeblood;
      if(effects.submit(s.network,s.tempo,s.mix,editor.lbBypass,editor.device,s.master)){effects.activate(true);syncNeeded=false;}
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
    if(syncNeeded&&!editor.inAppliance()&&editor.queuedPattern>=0&&!editor.queueSubmitted){
      auto queued=*editor.queuedProject;if(editor.externalBpm>0)queued.bpm=uint16_t(editor.externalBpm);
      editor.queueSubmitted=audio.submit(queued,true,-1,nullptr,&editor.device,false,
        PatternSync{editor.queuedGeneration,true,false,editor.sessionDefaults.quantize});
    }
    if(syncNeeded&&!editor.inAppliance()&&(editor.queuedPattern<0||editor.queueSubmitted)){
      effects.activate(false);
      auto preview=editor.previewProject();auto event=editor.previewStep();
      if(audio.submit(preview,editor.playing,editor.auditionSerial!=auditionSeen?editor.track:-1,
          editor.auditionSerial!=auditionSeen?&event:nullptr,&editor.device,!editor.editing,
          PatternSync{editor.patternGeneration,false,editor.queuedPattern>=0,editor.sessionDefaults.quantize})){
        syncNeeded=false;auditionSeen=editor.auditionSerial;
      }
    }
    if(savePending && now>=saveAt) {
      bool saved=savingStudio?studioSave(saveSlot,err):savingLifeblood?saveLifeblood(*editor.lifeblood,lifebloodPath(lifebloodBankRoot,saveSlot),err):savingFx?saveFxRack(*editor.fxRack,fxSessionPath(fxBankRoot,saveSlot),err):sessionBank.save(saveSlot,editor,err);
      if(saved) {
        editor.dirty=false;if(savingStudio){}else if(savingLifeblood){editor.lbActiveSession=saveSlot;editor.lbSessionState=scanLifeblood(lifebloodBankRoot);}else if(savingFx){editor.fxActiveSession=saveSlot;editor.fxSessionState=scanFxSessions(fxBankRoot);}else {editor.activeSession=saveSlot;editor.sessionState=sessionBank.scan();}
        editor.status=savingStudio?"RECORDER SESSION "+std::to_string(saveSlot+1)+" SAVED":savingLifeblood?(editor.lifeblood->activeSnapshot>=0&&editor.page==Page::LifebloodSnapshots?"SNAPSHOT "+std::to_string(editor.lifeblood->activeSnapshot+1)+" STORED IN SESSION "+std::to_string(saveSlot+1):"LIFEBLOOD SESSION "+std::to_string(saveSlot+1)+" SAVED"):savingPattern?"PATTERN "+std::to_string(editor.patternSlot+1)+" SAVED":"SESSION "+std::to_string(saveSlot+1)+" SAVED";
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
    if (uiDirty ||
        ((editor.inAppliance()||editor.page==Page::Mixer||editor.page==Page::Performance || (editor.playing && editor.page==Page::Pattern)) && now - lastDraw >= std::chrono::milliseconds(33))) {
      uiDirty = false;
      drawUI(canvas, editor, audio.stats, help);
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
      char command[]="/sbin/poweroff";char *args[]={command,nullptr};
      int result=posix_spawn(&shutdownChild,command,nullptr,nullptr,args,environ);
      if(result) {
        editor.poweringOff=editor.powerPrompt=false;
        editor.say("POWER OFF FAILED");noticeUntil=now+std::chrono::seconds(3);uiDirty=true;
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
          editor.poweringOff=editor.powerPrompt=false;shutdownLaunched=false;
          editor.say("POWER OFF FAILED");noticeUntil=now+std::chrono::seconds(3);uiDirty=true;
        }
      }
    }
#endif
    std::this_thread::sleep_for(std::chrono::milliseconds(4));
  }
  stopProfiler();
  if(job.thread.joinable()){job.cancel=true;job.thread.join();}
  if(savePending) {
    bool saved=savingStudio?studioSave(saveSlot,err):savingLifeblood?saveLifeblood(*editor.lifeblood,lifebloodPath(lifebloodBankRoot,saveSlot),err):savingFx?saveFxRack(*editor.fxRack,fxSessionPath(fxBankRoot,saveSlot),err):sessionBank.save(saveSlot,editor,err);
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
