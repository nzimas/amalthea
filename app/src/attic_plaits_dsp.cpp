// SPDX-License-Identifier: GPL-3.0-or-later
// PLAITS (docs/ATTIC.md): Mutable Instruments' Plaits 1.2 as an ATTIC source, a whole module a unit, each with a model of
// its own. The voice is the one TRACKER and GRANOLA's SYNTH play (third_party/vascular/plaits); here only what is around it:
//   DRONE (STRIKE off)  nothing patched into TRIGGER: the low pass gate open, the model sounding on.
//   STRIKE              TRIGGER fed every EVERY seconds, by CHANCE; DECAY and COLOUR set the low pass gate's ping.
// Nothing is patched into V/OCT or FM, and FM's attenuverter stays shut: no envelope slides a pitch.
// Plaits runs at its own 48 kHz in its own 12-sample blocks. At 44.1 kHz mi_resampler.hpp brings it over; at any other
// rate its blocks are played as they are and the pitch and the times corrected.
// Units are placed on the channels as GEN's: unit k of A owns channel c when k mod C == c mod A, SPREAD to the others.
#include "attic_internal.hpp"
#include "core.hpp"
#include "mi_resampler.hpp"
#include "plaits/dsp/voice.h"
#include "vascular_stmlib/utils/random.h"
#include <array>
#include <cstring>
#include <memory>
#include <new>
namespace amalthea {
namespace attic {
namespace {
constexpr int PlaitsUnits = 8, PlaitsModels = 24;
constexpr int Native = int(plaits::kBlockSize);

// One Plaits: its voice and the memory its engines share (on zeroed memory, as the module's is).
struct Core {
  alignas(16) char shared[16384];
  plaits::Voice voice;
  Core() {
    std::memset(shared, 0, sizeof shared);
    std::memset(static_cast<void *>(&voice), 0, sizeof voice);
    new (&voice) plaits::Voice();
    vascular_stmlib::BufferAllocator a(shared, sizeof shared);
    voice.Init(&a);
  }
};
// Plaits' random numbers come from one state a thread: each unit has its own, put in while it renders.
struct RandomScope {
  uint32_t &mine, saved;
  explicit RandomScope(uint32_t &m) : mine(m), saved(vascular_stmlib::Random::state()) { vascular_stmlib::Random::Seed(mine); }
  ~RandomScope() { mine = vascular_stmlib::Random::state(); vascular_stmlib::Random::Seed(saved); }
};

struct Settings { float note = 48, harmonics = 0.5f, timbre = 0.5f, morph = 0.5f, decay = 0.5f, colour = 0.5f; };
void render(Core &core, const Settings &s, int model, bool strike, bool trigger, plaits::Voice::Frame *f) {
  plaits::Patch p{};
  plaits::Modulations m{};
  p.note = s.note;
  p.harmonics = s.harmonics; p.timbre = s.timbre; p.morph = s.morph;
  p.engine = model;
  p.decay = s.decay; p.lpg_colour = s.colour;
  if (strike && model == 7) p.timbre_modulation_amount = 0.6f - 0.45f * s.decay;   // (CHIPTUNE struck has an envelope of its own: this attenuverter is its decay, and without it it would sound on)
  m.trigger_patched = strike;
  m.trigger = trigger ? 1.f : 0.f;
  core.voice.Render(p, m, f, plaits::kBlockSize);
}

// The models are far apart in loudness: each one's OUT and AUX, sounding on and struck, heard once for a moment and
// brought to one level. A drone by its RMS; a strike by its loudest 40 ms, so a kick stands beside a string. Worked out
// when the first PLAITS is made, never on the audio thread.
struct Levels {
  float gain[PlaitsModels][2][2];   // model, struck, AUX
  Levels() {
    auto core = std::make_unique<Core>();
    uint32_t seed = 0x504c4149u;
    RandomScope scope(seed);
    constexpr int Window = 160, Windows = 4;   // (40 ms each)
    for (int model = 0; model < PlaitsModels; ++model)
      for (int struck = 0; struck < 2; ++struck) {
        double most[2] = {}, window[2] = {}, sum[2] = {};
        float peak[2] = {1e-6f, 1e-6f};
        const Settings s;
        plaits::Voice::Frame f[plaits::kBlockSize];
        for (int k = 0; k < 40; ++k) render(*core, s, model, struck != 0, false, f);   // (the gate low, what sounded before let go)
        for (int k = 0; k < Windows * Window; ++k) {
          render(*core, s, model, struck != 0, struck != 0 && k < 2 * Window, f);
          for (int i = 0; i < Native; ++i) {
            const float v[2] = {float(f[i].out) / 32768, float(f[i].aux) / 32768};
            for (int o = 0; o < 2; ++o) { const double q = double(v[o]) * v[o]; sum[o] += q; window[o] += q; peak[o] = std::max(peak[o], std::fabs(v[o])); }
          }
          if ((k + 1) % Window == 0) for (int o = 0; o < 2; ++o) { most[o] = std::max(most[o], window[o]); window[o] = 0; }
        }
        for (int o = 0; o < 2; ++o) {
          const float rms = float(std::sqrt((struck ? most[o] : sum[o] / Windows) / double(Window * Native)));
          const float want = struck ? 0.2f : 0.11f;
          gain[model][struck][o] = rms > 1e-3f ? std::clamp(std::min(want / rms, 0.8f / peak[o]), 0.1f, 5.f) : 1.f;
        }
      }
  }
};
const Levels &levels() { static const Levels l; return l; }

struct Unit {
  std::unique_ptr<Core> core;
  MiResampler<Native> resampler;
  float held[2][Native] = {};       // (other rates: a block of Plaits, handed out)
  int at = Native;
  bool live = false;
  float fade = 0, gain = -1, dc = 0;
  float wcur[MaxChannels] = {};
  int model = -1;                   // what sounds now, and whether it is struck: a change goes through silence
  bool strike = false;
  float swap = 0, aux = -1;
  float wait = 0, high = 0;         // seconds to the next strike; the trigger's left
  uint32_t random = 1, chance = 1;
};

class PlaitsModule final : public Module {
public:
  PlaitsModule() : table(levels()) { (void)MiKernel::get(); }
  void prepare(double rate, int channels) override {
    fs = float(rate);
    C = std::clamp(channels, 1, MaxChannels);
    resampled = std::fabs(rate - 44100) < 1;
    tune = resampled ? 0.f : 12.f * std::log2(plaits::kSampleRate / fs);
    step = float(Native) / (resampled ? plaits::kSampleRate : fs);
    mixPrev = -1;
    const auto &d = atticKind(AkPlaits);
    auto index = [&](const char *id) { return atticParamIndex(d, id); };
    pActive = index("active_"); pModel = index("model_"); pPitch = index("pitch_"); pHarmonics = index("harmonics_");
    pTimbre = index("timbre_"); pMorph = index("morph_"); pStrike = index("strike_"); pEvery = index("every_");
    pChance = index("chance_"); pDecay = index("decay_"); pColour = index("colour_"); pOutput = index("output_");
    pGain = index("gain_"); pSpread = index("spread_"); pTranspose = index("transpose"); pLevel = index("global_gain"); pMix = index("mix");
    for (auto &u : unit) {
      u = Unit{};
      u.core = std::make_unique<Core>();
      u.resampler.reset();
      u.random = chanceSeed() | 1u;
      u.chance = chanceSeed() | 1u;
    }
  }
  void block(ParamSource &P, Bus &io) override {
    const int n = io.n;
    const auto &def = atticKind(AkPlaits);
    float wet[MaxChannels][Block] = {};
    int order[PlaitsUnits], A = 0;
    float before[PlaitsUnits];
    for (int i = 0; i < PlaitsUnits; ++i) {
      Unit &u = unit[i];
      const bool on = P.on(atticSlot(def, pActive, i), i);
      before[i] = u.fade;
      if (!on && u.fade <= 0) { u.live = false; continue; }   // (idle: it costs nothing)
      if (on && !u.live) {   // switched on: its first strike soon, not all of them at once
        u.live = true; u.gain = u.aux = -1; u.dc = 0; u.swap = 0; u.model = -1; u.high = 0;
        u.wait = 0.01f + 0.4f * std::fmod(float(i) * 0.618034f, 1.f);
      }
      u.fade = std::clamp(u.fade + (on ? 50.f : -50.f) * float(n) / fs, 0.f, 1.f);   // (20 ms)
      order[A++] = i;
    }
    const float glide = 1.f / float(std::max(1, int(0.02f * fs)));
    for (int k = 0; k < A; ++k) {
      const int i = order[k];
      Unit &u = unit[i];
      auto val = [&](int param) { return P.value(atticSlot(def, param, i), i); };
      Settings s;
      s.note = std::clamp(keyNote(P, val(pPitch) + P.value(atticSlot(def, pTranspose), i)), 0.f, 120.f) + tune;
      s.harmonics = val(pHarmonics); s.timbre = val(pTimbre); s.morph = val(pMorph); s.decay = val(pDecay); s.colour = val(pColour);
      const int model = std::clamp(int(std::lround(val(pModel))), 0, PlaitsModels - 1);
      const bool strike = P.on(atticSlot(def, pStrike, i), i);
      const float every = std::max(0.1f, val(pEvery)), chance = val(pChance), aux = std::clamp(val(pOutput), 0.f, 1.f);
      if (u.aux < 0) u.aux = aux;
      u.wait = std::min(u.wait, every);
      auto native = [&](float *l, float *r) {   // one block of Plaits
        if (u.model != model || u.strike != strike) {   // another model, or another way to play it: down (4 ms), then in from nothing
          u.swap -= 1.f / 16;
          if (u.swap <= 0) { if (u.model >= 0) u.wait = 0; u.swap = 0; u.model = model; u.strike = strike; u.high = 0; }
        } else u.swap = std::min(1.f, u.swap + 1.f / 16);
        bool trigger = u.high > 0;
        u.high -= step;
        if (u.strike) {
          u.wait -= step;
          if (u.wait <= 0) {
            u.wait = std::max(0.05f, u.wait + every);
            u.chance = u.chance * 1664525u + 1013904223u;
            if (float(u.chance >> 8) / 16777216.f < chance) { trigger = false; u.high = std::min(0.5f * every, 0.05f + 1.5f * s.decay * s.decay); }   // (low for a block: always an edge)
          }
        }
        plaits::Voice::Frame f[plaits::kBlockSize];
        render(*u.core, s, u.model, u.strike, trigger, f);
        u.aux += (aux - u.aux) * 0.03f;
        const float *g = table.gain[u.model][u.strike];
        const float go = g[0] * (1 - u.aux) * u.swap / 32768, ga = g[1] * u.aux * u.swap / 32768;
        for (int j = 0; j < Native; ++j) { l[j] = float(f[j].out) * go + float(f[j].aux) * ga; r[j] = 0; }
      };
      float y[Block], none[Block];
      {
        RandomScope scope(u.random);
        if (resampled) u.resampler.process(y, none, n, native);
        else for (int j = 0; j < n; ++j) { if (u.at >= Native) { native(u.held[0], u.held[1]); u.at = 0; } y[j] = u.held[0][u.at++]; }
      }
      const float db = val(pGain), all = P.value(atticSlot(def, pLevel), i);
      const float to = db <= -40 + 0.01f || all <= -120 + 0.01f ? 0.f : dbToGain(db + all), from = u.gain < 0 ? to : u.gain;
      u.gain = to;
      for (int j = 0; j < n; ++j) {
        const float t = float(j + 1) / float(n), x = std::isfinite(y[j]) ? std::clamp(y[j], -4.f, 4.f) : 0.f;
        u.dc += (x - u.dc) * 0.0005f;   // (Plaits' own offset, and any other)
        y[j] = (x - u.dc) * (from + (to - from) * t) * (before[i] + (u.fade - before[i]) * t);
      }
      float w[MaxChannels];
      spreadTargets(k, A, C, std::clamp(val(pSpread), 0.f, 1.f), w);
      for (int c = 0; c < C; ++c) {
        const float slope = (w[c] - u.wcur[c]) * glide;
        float g = u.wcur[c];
        for (int j = 0; j < n; ++j) { g += slope; wet[c][j] += g * y[j]; }
        u.wcur[c] = g;
      }
    }
    // MIX: the shared dry / wet law
    float in[MaxChannels][Block];
    Bus dry = io;
    for (int c = 0; c < C; ++c) { std::copy(io.ch[c], io.ch[c] + n, in[c]); dry.ch[c] = in[c]; std::copy(wet[c], wet[c] + n, io.ch[c]); }
    const float m = P.value(atticSlot(def, pMix), 0);
    mixDryWet(dry, io, mixPrev < 0 ? m : mixPrev, m);
    mixPrev = m;
  }

private:
  const Levels &table;
  float fs = 44100, tune = 0, step = 0.00025f, mixPrev = -1;
  bool resampled = true;
  int C = 2;
  std::array<Unit, PlaitsUnits> unit;
  int pActive = 0, pModel = 0, pPitch = 0, pHarmonics = 0, pTimbre = 0, pMorph = 0, pStrike = 0, pEvery = 0, pChance = 0, pDecay = 0, pColour = 0,
      pOutput = 0, pGain = 0, pSpread = 0, pTranspose = 0, pLevel = 0, pMix = 0;
};
} // namespace
std::unique_ptr<Module> makePlaits() { return std::make_unique<PlaitsModule>(); }
} // namespace attic
} // namespace amalthea
