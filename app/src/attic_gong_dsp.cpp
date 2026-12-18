// SPDX-License-Identifier: GPL-3.0-or-later
// GONG (docs/GONG.md): ATTIC's module of AudioThing's Gong Amp. A unit is a whole Gong Amp (attic_gong_core.cpp) on a
// channel pair, as CLONE's and XR's: unit k of the ones on takes the pair (2k, 2k + 1) mod C (one channel: lane 0
// alone, the left responses). Each unit its own WET, DRIVE, MODULATION, microphone levels, HOWL, CHAINS and TRIP; the
// responses (PITCH, DYNAMIC, PILLOW, which microphones, TAIL), DRY, SOFT CLIP and MIX are shared. A channel takes its dry
// once (DRY's law) and the wet of every unit on it, then the soft clip, then MIX. A channel no unit plays passes
// untouched.
// The responses come from the card (AMALTHEA/GONG, tools/gong_install.py) through the bank: asked for when the module
// is built, made on the bank's thread. Until every one the module needs is there, or when one is missing, the module
// passes its input untouched and the field says so (atticGongStatus); then it fades in over 10 ms. What chooses the
// responses and which units are on are the module's shape (atticSameProcessor): changed, a new module comes in its
// place, as a MORPH would bring it; modulation does not move them.
#include "attic_internal.hpp"
#include "attic_gong.hpp"
#include "studio.hpp"
#include <atomic>
#include <chrono>
#include <cstdlib>
#include <filesystem>
namespace amalthea {
namespace attic {
namespace {

enum GongParam { GActive, GWet, GDrive, GModulation, GMono, GStereo, GResonate, GHowl, GChain1, GChain2, GTrip, GTripSync, GTripSpeed,
                 GTripSpread, GPitch, GDynamic, GPillow, GMonoOn, GStereoOn, GResonateOn, GDry, GSoftClip, GTail, GMix };
constexpr int Units = 4;

thread_local bool quiet = false;   // (the draws' level checks: only responses already made, none asked for)

std::string gongFolder() {
  if (const char *e = std::getenv("GONG_RESPONSES")) return e;
  // The Brick's card is mounted on demand (as STUDIO and ARSONIST do): mounted here, on the bank's thread, if it is not yet.
  std::error_code ec;
  if (std::filesystem::exists("/dev/mmcblk1p1", ec)) {
    std::string status, root = studioCardRoot("", status);
    if (!root.empty()) return root + "/AMALTHEA/GONG";
  }
  return "/mnt/SDCARD/AMALTHEA/GONG";
}

uint64_t freshSeed() {   // (each Gong Amp its own drift, noise and loop start, as a new instance of the plug-in)
  static std::atomic<uint64_t> n{0};
  const uint64_t t = uint64_t(std::chrono::steady_clock::now().time_since_epoch().count());
  uint64_t x = t ^ (++n * 0x9e3779b97f4a7c15ull);
  x ^= x >> 31; x *= 0xbf58476d1ce4e5b9ull; x ^= x >> 29;
  return x & 0xffffffffffffull;
}

class GongModule final : public Module {
public:
  void prepare(double rate, int channels) override {
    fs = rate;
    C = std::clamp(channels, 1, MaxChannels);
  }
  void configure(const AtticProcessor &p) override {
    const auto &d = atticKind(AkGong);
    auto v = [&](int param, int u = 0) { return p.v[size_t(atticSlot(d, param, u))]; };
    count = 0;
    if (fs != GongRate) return;   // (the responses are 44.1 kHz: ATTIC's own rate)
    base.pitch = GongPitch(std::clamp(int(std::lround(v(GPitch))), 0, 2));
    base.pillow = v(GPillow) > 0.5f;
    base.dynamicHigh = std::lround(v(GDynamic)) >= 1;
    const int tail = int(std::clamp(v(GTail), 1.f, 64.f) * float(GongRate));
    const bool load = !quiet;
    int frames[GongMics] = {};
    for (int m = 0; m < GongMics; ++m) {
      want[m] = v(GMonoOn + m) > 0.5f;
      asset[m].reset();
      if (!want[m]) continue;
      frames[m] = std::min(tail, gongFileFrames(int(base.pitch), base.pillow, base.dynamicHigh, m));
      GongKey k;
      k.pitch = int(base.pitch); k.pillow = base.pillow; k.high = base.dynamicHigh; k.mic = m; k.frames = frames[m];
      asset[m] = gongAsset(k, load);
      if (!asset[m] || (quiet && asset[m]->state.load(std::memory_order_acquire) != GongAsset::Ready)) return;   // (untouched)
    }
    GongKey lk;
    lk.mic = GongMics; lk.frames = GongLoopFrames;
    loop = gongAsset(lk, load);
    const uint64_t seed = freshSeed();
    for (int u = 0; u < Units; ++u) {
      if (!(v(GActive, u) > 0)) continue;
      const int k = count++;
      Placed &x = unit[k];
      x.index = u;
      x.left = (2 * k) % C;
      x.right = (2 * k + 1) % C;
      x.lanes = C > 1 ? 2 : 1;
      GongPatch q = base;
      q.wet = v(GWet, u); q.drive = v(GDrive, u); q.modulation = v(GModulation, u);
      for (int m = 0; m < GongMics; ++m) { q.mic[m] = v(GMono + m, u); q.micEnabled[m] = want[m]; }
      q.howl = v(GHowl, u) > 0.5f; q.chain1 = v(GChain1, u) > 0.5f; q.chain2 = v(GChain2, u) > 0.5f;
      q.trip = v(GTrip, u) > 0.5f; q.tripSync = v(GTripSync, u) > 0.5f; q.tripSpeed = v(GTripSpeed, u); q.tripSpread = v(GTripSpread, u);
      x.dsp.prepare(x.lanes, seed + 7919 * uint64_t(u), q, frames, k);
    }
    dry.set(gongGain(std::clamp(v(GDry), 0.f, 1.f)), 0);
    ready = loopSet = false;
    presence = 0;
    mixWas = -1;
  }
  void block(ParamSource &P, Bus &io) override {
    if (count == 0 || io.n <= 0 || io.n > Block) return;   // (untouched)
    if (!ready) {   // every response there before any is heard
      for (int m = 0; m < GongMics; ++m)
        if (want[m] && (!asset[m] || asset[m]->state.load(std::memory_order_acquire) != GongAsset::Ready)) return;
      for (int k = 0; k < count; ++k)
        for (int m = 0; m < GongMics; ++m) if (want[m]) unit[k].dsp.attach(m, asset[m]->response.get());
      ready = true;
    }
    if (!loopSet && loop && loop->state.load(std::memory_order_acquire) == GongAsset::Ready) {
      for (int k = 0; k < count; ++k) unit[k].dsp.setLoop(&loop->loop);
      loopSet = true;
    }
    const auto &def = atticKind(AkGong);
    auto slot = [&](int p, int u = 0) { return atticSlot(def, p, u); };
    const int n = io.n;
    float x[MaxChannels][Block], acc[MaxChannels][Block];
    bool played[MaxChannels] = {};
    for (int c = 0; c < C; ++c) { std::copy(io.ch[c], io.ch[c] + n, x[c]); std::fill(acc[c], acc[c] + n, 0.f); }
    const double bpm = P.bpm > 0 ? double(P.bpm) : 120.0;
    for (int k = 0; k < count; ++k) {
      Placed &U = unit[k];
      const int u = U.index;
      auto value = [&](int p) { return std::clamp(P.value(slot(p, u), u), 0.f, 1.f); };
      GongPatch q = base;
      q.wet = value(GWet); q.drive = value(GDrive); q.modulation = value(GModulation);
      for (int m = 0; m < GongMics; ++m) { q.mic[m] = value(GMono + m); q.micEnabled[m] = want[m] && P.on(slot(GMonoOn + m), u); }
      q.howl = P.on(slot(GHowl, u), u); q.chain1 = P.on(slot(GChain1, u), u); q.chain2 = P.on(slot(GChain2, u), u);
      q.trip = P.on(slot(GTrip, u), u); q.tripSync = P.on(slot(GTripSync, u), u);
      q.tripSpeed = value(GTripSpeed); q.tripSpread = value(GTripSpread);
      U.dsp.set(q);
      float w[2][Block];
      const float *in[2] = {x[U.left], x[U.right]};
      float *out[2] = {w[0], w[1]};
      U.dsp.render(in, out, n, bpm);
      for (int i = 0; i < n; ++i) acc[U.left][i] += w[0][i];
      if (U.lanes > 1) for (int i = 0; i < n; ++i) acc[U.right][i] += w[1][i];
      played[U.left] = true;
      if (U.lanes > 1) played[U.right] = true;
    }
    // each channel: its dry once (DRY's law), the units' wet, the soft clip; faded in at first; ATTIC's MIX after
    dry.set(gongGain(std::clamp(P.value(slot(GDry), 0), 0.f, 1.f)));
    const bool clip = P.on(slot(GSoftClip), 0);
    const float mix = std::clamp(P.value(slot(GMix), 0), 0.f, 1.f), mix0 = mixWas < 0 ? mix : mixWas;
    mixWas = mix;
    for (int i = 0; i < n; ++i) {
      const float g = dry.next();
      presence = std::min(1.f, presence + 1.f / 441.f);
      const float m = mix0 + (mix - mix0) * float(i + 1) / float(n), keep = presence * m;
      for (int c = 0; c < C; ++c) {
        if (!played[c]) continue;
        float y = std::fma(g, x[c][i], acc[c][i]);
        if (clip) y = gongSoft(y);
        io.ch[c][i] = x[c][i] + keep * (y - x[c][i]);
      }
    }
  }

private:
  struct Ramp {   // (DRY's: the AU's 441 samples)
    float current = 0.f, target = 0.f, step = 0.f;
    int left = 0;
    void set(float value, int frames = 441) {
      if (frames == 0) { current = target = value; left = 0; return; }
      if (value == target) return;
      target = value; left = frames; step = (target - current) / float(frames);
    }
    float next() { if (left > 0) current = --left ? current + step : target; return current; }
  };
  struct Placed {
    GongUnit dsp;
    int index = 0, left = 0, right = 1, lanes = 2;
  };
  double fs = GongRate;
  int C = 2, count = 0;
  GongPatch base;
  bool want[GongMics] = {};
  std::shared_ptr<GongAsset> asset[GongMics], loop;
  Placed unit[Units];
  Ramp dry;
  bool ready = false, loopSet = false;
  float presence = 0, mixWas = -1;
};
} // namespace

std::unique_ptr<Module> makeGong() {
  static const bool set = (gongSetFolder(gongFolder), true);
  (void)set;
  return std::make_unique<GongModule>();
}
} // namespace attic

void atticGongQuiet(bool on) { attic::quiet = on; }
const char *atticGongStatus() {
  switch (attic::gongBankState()) {
    case 1: return "LOADING GONG";
    case 2: return "NO GONG FILES";
    default: return nullptr;
  }
}
} // namespace amalthea
