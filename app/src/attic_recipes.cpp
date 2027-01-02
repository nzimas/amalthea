// ATTIC's recipes: patches drawn in the ways Atelier's factory patches are made (docs/ATTIC.md, "What the factory
// patches show"; the patches were studied, none is copied). The idioms they share, and which the draws use:
//  - a gain parked at -120 dB and opened by a PEAK (inf_repeat, chance, repeats): notes, strikes, sequences;
//  - polyadic AGITATIONs on gains, pitches and timbres: each unit moves on its own (swarms);
//  - a fast AGITATION (20 .. 200 Hz, jitter) on a global gain: grit at control rate;
//  - GEN at a sub-audio RATIO with a narrow rectangle: impulse trains that strike COMBs (through GAIN's distance);
//  - modulators modulating modulators (a PEAK's time, delay or repeats wandering);
//  - GEN > GEN chains where later oscillators follow or duck what reaches them;
//  - TIME as a tape space after the sound, PITCH as a granular cloud, BAND as a spectral mask.
// FUNC + X is Atelier's own Randomize: every value moved by up to an amount in its normalised range (reflected at
// the ends), switches and bypass left alone.
#include "attic_recipes.hpp"
#include "attic.hpp"
#include "space/space_data.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>
#include <iterator>
#include <mutex>
#include <random>

namespace {
// Other Desert Cities' factory presets as HOLE settings (tools/hole_presets.py); HOLE's draws start from them.
struct HolePreset { int algorithm; float time[2]; int beats[2]; const char *values; };
const HolePreset holePresets[] = {
#include "attic_hole_presets.inc"
};
// Replicant 3's factory presets as CLONE settings (tools/clone_presets.py); CLONE's draws start from them.
struct ClonePreset { const char *name, *values; };
const ClonePreset clonePresets[] = {
#include "attic_clone_presets.inc"
};
// PhaseThree's factory presets as PHASE settings (tools/phase_presets.py); PHASE's draws start from them.
const ClonePreset phasePresets[] = {
#include "attic_phase_presets.inc"
};
// SpaceFields' factory presets as SPACE settings (tools/space_presets.py): their IR and what they set.
struct SpacePreset { const char *name, *ir, *values; };
const SpacePreset spacePresets[] = {
#include "attic_space_presets.inc"
};
// Gong Amp's factory presets as GONG settings (tools/gong_presets.py): GONG FACTORY draws one as it is.
struct GongPreset {
  const char *name;
  float drive, modulation, mic[3];
  bool micOn[3], trip, sync;
  float speed, spread, wet, dry;
  bool softClip;
  int pitch;
  bool pillow, high, chain1, chain2, howl;
};
const GongPreset gongPresets[] = {
#include "attic_gong_presets.inc"
};
using namespace amalthea;
// The recipe book: what it says is read by Draw::fromBook.
struct BookRecipe { const char *name; int family; const char *score; };
const BookRecipe recipeBook[] = {
#include "attic_recipe_book.inc"
};
static_assert(std::size(recipeBook) == size_t(AtticBookSize), "attic_recipe_book.inc and AtticBookSize");
} // namespace
namespace amalthea {
static void coverSpeakers(AtticPatch &p, int speakers, uint32_t seed, int only);
namespace {
std::function<std::string(uint32_t)> soundPicker;
std::function<std::vector<AtticSoundEntry>()> soundLister;
std::function<std::vector<AtticShelf>()> shelfLister;
std::function<std::shared_ptr<const AtticSample>(const std::string &)> soundLoader;
double drawRate = 44100;

struct Rng {
  std::mt19937 g;
  explicit Rng(uint32_t s) : g(s) {}
  float uni(float a, float b) { return std::uniform_real_distribution<float>(a, b)(g); }
  int pick(int n) { return std::uniform_int_distribution<int>(0, std::max(0, n - 1))(g); }
  int range(int a, int b) { return std::uniform_int_distribution<int>(a, std::max(a, b))(g); }
  bool chance(float p) { return uni(0, 1) < p; }
  float logUni(float a, float b) { return a * std::pow(b / a, uni(0, 1)); }
  uint32_t next() { return g(); }
};

int paramIdx(int kind, const char *id) { return atticParamIndex(atticKind(kind), id); }
int slotOf(int kind, const char *id, int unit = 0) {
  const int i = paramIdx(kind, id);
  return i < 0 ? -1 : atticSlot(atticKind(kind), i, unit);
}
void set(AtticProcessor &p, const char *id, float v, int unit = 0) {
  const int sl = slotOf(p.kind, id, unit);
  if (sl >= 0) {
    const auto &d = atticKind(p.kind).params[paramIdx(p.kind, id)];
    p.v[size_t(sl)] = std::clamp(v, d.min, d.max);
  }
}
float get(const AtticProcessor &p, const char *id, int unit = 0) {
  const int sl = slotOf(p.kind, id, unit);
  return sl < 0 ? 0.f : p.v[size_t(sl)];
}
void setMod(AtticModulator &m, const char *id, float v) {
  const auto &d = atticModKindDef(m.kind);
  const int i = atticParamIndex(d, id);
  if (i >= 0) m.v[size_t(atticSlot(d, i, 0))] = std::clamp(v, d.params[i].min, d.params[i].max);
}
int units(const AtticProcessor &p) {
  const auto &d = atticKind(p.kind);
  int n = 0;
  for (int u = 0; u < d.units; ++u) n += get(p, "active_", u) > 0;
  return n;
}

bool stickHolds(const AtticPatch &p, int proc, int slot) {
  for (const auto &t : p.stick) if (t.target == proc && t.slot == slot) return true;
  return false;
}
struct Draw {
  AtticPatch &p;
  Rng &r;
  int recipe;
  float root = 48;   // the patch's tonal centre (MIDI)

  int mod(int kind) {
    if (int(p.mods.size()) >= AtticModsMax) return -1;   // (full: what is set on it goes nowhere, and no wire leaves it)
    AtticModulator m = atticDefaultModulator(kind);
    m.id = int(p.mods.size()) + 1;
    p.mods.push_back(m);
    return int(p.mods.size()) - 1;
  }
  AtticModulator none{};
  AtticModulator &M(int i) { return i < 0 ? none : p.mods[size_t(i)]; }
  void wire(int m, int proc, int slot, float scale) {
    if (slot < 0 || m < 0 || int(p.wires.size()) >= AtticWiresMax || stickHolds(p, proc, slot)) return;   // (the right stick's are its own)
    AtticWire w;
    w.source = int8_t(m); w.target = int8_t(proc); w.slot = int16_t(slot); w.scale = std::clamp(scale, -2.f, 2.f);
    p.wires.push_back(w);
  }
  void wireMod(int m, int target, const char *id, float scale) {
    if (m < 0 || target < 0 || m == target || int(p.wires.size()) >= AtticWiresMax) return;
    const auto &d = atticModKindDef(M(target).kind);
    const int i = atticParamIndex(d, id);
    if (i < 0) return;
    AtticWire w;
    w.source = int8_t(m); w.target = int8_t(target); w.toMod = true; w.slot = int16_t(atticSlot(d, i, 0)); w.scale = scale;
    p.wires.push_back(w);
  }
  // every active unit's `id` wired from m (polyadic: each moves on its own)
  void wireUnits(int m, int proc, const char *id, float scale, float spreadScale = 0) {
    const auto &pr = p.chain[size_t(proc)];
    for (int u = 0; u < atticKind(pr.kind).units; ++u)
      if (get(pr, "active_", u) > 0) wire(m, proc, slotOf(pr.kind, id, u), scale + (spreadScale > 0 ? r.uni(-spreadScale, spreadScale) : 0));
  }
  // (the master REVERB is the owner's to add: nothing drawn sends to it, every source's SEND is 0)
  int add(AtticProcessor q) {
    p.chain.push_back(std::move(q));
    return int(p.chain.size()) - 1;
  }

  // ---- modulators ----
  int agitation(float fLo, float fHi, float periodic = -1) {
    const int m = mod(AmAgitation);
    auto &a = M(m);
    setMod(a, "freq", r.logUni(fLo, fHi));
    setMod(a, "ease", r.chance(0.6f) ? 0 : r.uni(-0.8f, 0.8f));
    setMod(a, "periodicity", periodic >= 0 ? periodic : (r.chance(0.3f) ? r.uni(0.6f, 1) : r.uni(0, 0.3f)));
    setMod(a, "slant", r.chance(0.5f) ? 0 : r.uni(-0.9f, 0.9f));
    setMod(a, "jitter", r.chance(0.5f) ? 0 : r.uni(0, 0.6f));
    return m;
  }
  int peak(float tLo, float tHi, float chance, int repeats, bool loop) {
    const int m = mod(AmPeak);
    auto &k = M(m);
    setMod(k, "inf_repeat", loop ? 1.f : 0.f);
    setMod(k, "time", r.logUni(tLo, tHi));
    setMod(k, "chance", chance);
    setMod(k, "repeats", float(repeats));
    setMod(k, "slant", r.uni(-1, -0.3f));          // a strike: fast up, long down
    setMod(k, "ease", r.uni(-0.9f, 0.2f));
    setMod(k, "amplitude", r.uni(0.7f, 1));
    return m;
  }
  int control(float amp, float smooth, float loop = 0) {
    const int m = mod(AmControl);
    setMod(M(m), "amp", amp);
    setMod(M(m), "smooth", smooth);
    setMod(M(m), "loop", loop);
    if (r.chance(0.4f)) setMod(M(m), "delay", r.uni(0.1f, 2));
    return m;
  }

  // ---- processors ----
  // freqs around the root in a few intervals (open fifths, octaves, a cluster now and then)
  // a note brought into [lo, hi] by octaves (a clamp would stack voices on one pitch)
  static float fold(float n, float lo, float hi) {
    if (hi - lo < 12) return std::clamp(n, lo, hi);
    while (n < lo) n += 12;
    while (n > hi) n -= 12;
    return n;
  }
  float note(float spreadSt) {
    static const float iv[] = {0, 7, 12, 19, 24, 5, 10, 3, 14, 17, 2};
    return root + iv[r.pick(r.chance(0.7f) ? 5 : 11)] + r.uni(-spreadSt, spreadSt);
  }
  AtticProcessor gen(int n, float lo, float hi, bool gated) {
    AtticProcessor g = atticDefaultProcessor(AkGen);
    for (int u = 0; u < 16; ++u) set(g, "active_", u < n ? 1.f : 0.f, u);
    const bool cluster = r.chance(0.35f);
    for (int u = 0; u < n; ++u) {
      set(g, "freq_", cluster ? r.uni(lo, hi) : fold(note(0.25f), lo, hi), u);
      set(g, "gain_", gated ? -120.f : r.uni(-18, -10), u);
      set(g, "spread_", r.uni(-0.5f, 0.5f), u);
    }
    // waveforms: one or two lead, the rest quiet or off
    const char *wg[] = {"gain_sine", "gain_triangle", "gain_rectangle", "gain_noise"};
    const int lead = r.pick(4);
    for (int w = 0; w < 4; ++w) set(g, wg[w], w == lead ? r.uni(-8, 0) : r.chance(0.4f) ? r.uni(-36, -10) : -120.f);
    set(g, "morph_sine", r.chance(0.5f) ? 0 : r.uni(0, 0.7f));
    set(g, "morph_triangle", r.uni(0, 1));
    set(g, "morph_rectangle", r.uni(0, 1));
    set(g, "morph_noise", r.uni(0, 1));
    set(g, "global_gain", r.uni(-16, -4));
    set(g, "global_spread", r.uni(0.2f, 1));
    set(g, "drywet", 1);
    return g;
  }
  AtticProcessor follower(int n, float lo, float hi) {   // a later GEN riding on what reaches it
    AtticProcessor g = gen(n, lo, hi, false);
    set(g, "envelope_follow", r.chance(0.5f) ? r.uni(0.4f, 1) : r.uni(-1, -0.4f));
    set(g, "bandwidth", r.logUni(0.05f, 4));
    set(g, "reactivity", r.logUni(0.01f, 0.5f));
    set(g, "drywet", r.uni(0.4f, 0.9f));
    return g;
  }
  AtticProcessor comb(int n, float lo, float hi) {
    AtticProcessor c = atticDefaultProcessor(AkComb);
    for (int u = 0; u < 16; ++u) set(c, "active_", u < n ? 1.f : 0.f, u);
    for (int u = 0; u < n; ++u) {
      set(c, "pitch_", fold(note(0.15f) + 12.f * float(r.pick(3)), lo, hi), u);
      set(c, "decay_", r.logUni(0.3f, 3), u);
      set(c, "gain_", r.uni(-6, 6), u);
    }
    set(c, "damping", r.uni(0, 0.7f));
    set(c, "inharmonicity", r.chance(0.5f) ? r.uni(0.1f, 0.6f) : 0);
    set(c, "position", r.chance(0.5f) ? r.uni(0.3f, 1) : 0);
    set(c, "predelay", r.chance(0.5f) ? r.uni(0.02f, 0.2f) : 0);
    set(c, "decay_scale", r.uni(0.5f, 1.5f));
    set(c, "spread", r.uni(0.2f, 0.6f));
    set(c, "drywet", r.uni(0.6f, 1));
    return c;
  }
  AtticProcessor gain(float g) {
    AtticProcessor k = atticDefaultProcessor(AkGain);
    set(k, "gain", g);
    set(k, "muffle", r.uni(0.2f, 1));
    set(k, "echo", r.uni(0, 0.8f));
    set(k, "trim", std::min(20.f, -g * r.uni(0.3f, 0.6f)));
    return k;
  }
  AtticProcessor time(int n, float mix) {
    AtticProcessor t = atticDefaultProcessor(AkTime);
    for (int u = 0; u < 32; ++u) set(t, "active_", u < n ? 1.f : 0.f, u);
    for (int u = 0; u < n; ++u) {
      set(t, "delay_", r.uni(0.05f, 1.5f), u);
      set(t, "cutoff_", r.uni(40, 110), u);
      set(t, "gain_", r.uni(-6, 0), u);
    }
    set(t, "delay_scale", r.logUni(0.1f, 1.2f));
    set(t, "feedback", r.uni(0.2f, n <= 4 ? 0.55f : n <= 8 ? 0.45f : 0.35f));   // (more taps, more loop gain)   // (the factory tapes: 0.3 .. 0.64, resonance 0.4 .. 0.9)
    set(t, "filter_resonance", r.logUni(0.1f, 1.2f));
    set(t, "rotate", r.chance(0.4f) ? r.uni(0.2f, 1) : 0);
    if (r.chance(0.3f)) { set(t, "transport_speed", r.uni(0.4f, 0.9f)); set(t, "crossfade_time", r.uni(0.005f, 0.1f)); }
    set(t, "spread", r.uni(0.2f, 0.7f));
    set(t, "mix", mix);
    return t;
  }
  // HOLE drawn as ODC's factory presets are set (their spread per algorithm was measured, none copied):
  // regen mostly 0.3 .. 0.75, the diffuser often off and else partly in.
  // HOLE from one of ODC's factory presets (of the algorithm asked, or any): its values, a little moved; its two
  // times at a tempo drawn for the patch (synced ones: note values, halved until under 2 s); then lines added from
  // those times (ratios), each its own level and spread.
  AtticProcessor holeFromPreset(int alg, float mix) {
    AtticProcessor q = atticDefaultProcessor(AkHole);
    const auto &D = atticKind(AkHole);
    std::vector<int> pool;
    for (int i = 0; i < int(std::size(holePresets)); ++i) if (alg < 0 || holePresets[i].algorithm == alg) pool.push_back(i);
    const HolePreset &h = holePresets[size_t(pool[size_t(r.pick(int(pool.size())))])];
    set(q, "algorithm", float(h.algorithm));
    const bool nudge = r.chance(0.6f);   // (else the preset as it is)
    for (const char *c = h.values; *c;) {
      const char *end = std::strchr(c, ';');
      std::string item(c, end ? size_t(end - c) : std::strlen(c));
      c = end ? end + 1 : c + item.size();
      const auto eq = item.find('=');
      if (eq == std::string::npos) continue;
      const std::string id = item.substr(0, eq);
      float v = 0; int u = 0;
      std::sscanf(item.c_str() + eq + 1, "%f %d", &v, &u);
      const int i = paramIdx(AkHole, id.c_str());
      if (i < 0) continue;
      const auto &pd = D.params[i];
      if (id == "quantize" || id == "taps_") { set(q, id.c_str(), v, u); continue; }
      if (nudge && !(pd.flags & ApfBool) && r.chance(0.5f)) v = std::clamp(v + r.uni(-0.06f, 0.06f), 0.f, 1.f);
      set(q, id.c_str(), atticFromNorm(pd, v), u);
    }
    const float bpm = r.uni(70, 140);
    float t[2];
    for (int k = 0; k < 2; ++k) {
      float sec = h.beats[k] ? h.time[k] * 60.f / bpm : h.time[k];
      while (sec > 2.f) sec *= 0.5f;
      t[k] = std::clamp(sec, 0.001f, 2.f);
    }
    // the lines: the preset's two, then more from their times (one to eight in all)
    static const int counts[] = {1, 2, 2, 2, 3, 4, 4, 5, 6, 8};
    const int n = counts[r.pick(int(std::size(counts)))];
    static const float ratios[] = {1, 0.5f, 2, 0.75f, 1.5f, 0.333f, 0.667f, 1.25f};
    for (int u = 0; u < D.units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u < 2) { set(q, "delay_", t[u], u); continue; }
      const int from = r.pick(2);
      set(q, "delay_", std::clamp(t[from] * ratios[r.pick(int(std::size(ratios)))], 0.001f, 2.f), u);
      set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.7f), u);
      set(q, "gain_", r.uni(-12, -2), u);
      set(q, "speed_", get(q, "speed_", from), u);
      set(q, "taps_", get(q, "taps_", from), u);
      for (int k = 1; k <= 16; ++k) { char id[8]; std::snprintf(id, sizeof id, "tap%d_", k); set(q, id, r.chance(0.5f) ? get(q, id, from) : r.uni(0, 1), u); }
    }
    if (n > 2) set(q, "gain_", r.uni(-6, 0), 1), set(q, "gain_", r.uni(-6, 0), 0);
    if (n > 4) set(q, "regen", std::min(get(q, "regen"), 0.7f));
    set(q, "mix", 0.5f * (get(q, "mix") + mix));
    return q;
  }
  // CLONE from one of Replicant's factory presets (its values, a little moved now and then), at a tempo of its own;
  // then repeaters added (ours: Replicant has one): each from the first, its slice, repeats, steps, pan and level
  // its own, so they answer one another across the field.
  AtticProcessor clone(int mode = -1) {
    AtticProcessor q = atticDefaultProcessor(AkClone);
    const auto &D = atticKind(AkClone);
    const ClonePreset &c = clonePresets[size_t(r.pick(int(std::size(clonePresets))))];
    const bool nudge = r.chance(0.5f);
    for (const char *s = c.values; *s;) {
      const char *end = std::strchr(s, ';');
      std::string item(s, end ? size_t(end - s) : std::strlen(s));
      s = end ? end + 1 : s + item.size();
      const auto eq = item.find('=');
      if (eq == std::string::npos) continue;
      const std::string id = item.substr(0, eq);
      const int i = paramIdx(AkClone, id.c_str());
      if (i < 0) continue;
      const auto &pd = D.params[i];
      float v = std::strtof(item.c_str() + eq + 1, nullptr);
      if (nudge && !(pd.flags & (ApfBool | ApfInt)) && id != "mode" && r.chance(0.4f))
        v = atticFromNorm(pd, std::clamp(atticToNorm(pd, v) + r.uni(-0.06f, 0.06f), 0.f, 1.f));
      set(q, id.c_str(), v);
    }
    set(q, "tempo", std::round(r.uni(72, 150)));
    if (mode >= 0) set(q, "mode", float(mode));
    static const int counts[] = {1, 1, 2, 2, 2, 3, 3, 4, 4, 6, 8};
    const int n = counts[r.pick(int(std::size(counts)))];
    for (int u = 0; u < D.units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u == 0) continue;
      for (int i = 0; i < D.count; ++i)   // (the first's settings, then its own)
        if ((D.params[i].flags & ApfUnit) && std::strcmp(D.params[i].id, "active_") != 0)
          q.v[size_t(atticSlot(D, i, u))] = q.v[size_t(atticSlot(D, i, 0))];
      set(q, "size_", std::clamp(get(q, "size_") + float(r.range(-2, 2)), 0.f, 6.f), u);
      if (r.chance(0.3f)) set(q, "size_mode_", float(r.chance(0.5f) ? r.range(0, 2) : r.range(2, 6)), u);
      set(q, "repeats_", float(r.range(0, 8)), u);
      set(q, "pan_", r.uni(-1, 1), u);
      if (r.chance(0.4f)) set(q, "pan_speed_", r.uni(-0.6f, 0.6f), u);
      set(q, "dir_random_", r.chance(0.5f) ? get(q, "dir_random_") : r.uni(0, 60), u);
      set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.6f), u);
      // its steps: the first's turned, thinned, or a pattern of its own (Euclidean now and then)
      const int dv = r.chance(0.6f) ? int(get(q, "divisions_")) : r.range(3, 16);
      set(q, "divisions_", float(dv), u);
      const int shape = r.pick(3), rot = r.range(1, std::max(1, dv - 1)), hits = r.range(1, std::max(1, dv / 2));
      for (int k = 0; k < 16; ++k) {
        char id[10]; std::snprintf(id, sizeof id, "step%d_", k + 1);
        char from[10]; std::snprintf(from, sizeof from, "step%d_", (k + rot) % dv + 1);
        float on = shape == 0 ? get(q, from) : shape == 1 ? float((k * hits) % dv < hits) : float(r.chance(0.3f));
        set(q, id, on, u);
      }
      set(q, "selected_", r.uni(40, 100), u);
      set(q, "seq_random_", r.chance(0.5f) ? get(q, "seq_random_") : r.uni(0, 25), u);
    }
    if (n > 1) for (int u = 0; u < n; ++u) set(q, "gain_", get(q, "gain_", u) - 1.5f * std::log2(float(n)) - r.uni(0, 3), u);
    return q;
  }
  // PHASE from one of PhaseThree's factory presets (most of the time) or drawn across its controls; then units added
  // (ours: PhaseThree is one): each from the first, its generators' rates and depths its own, so the sweeps drift
  // apart across the channels.
  // DIST: one to eight Biztortion chains. Several are mostly a multiband distortion (each unit a band of its own around
  // the patch's notes, so a modulator on their pitches sweeps the bands apart); one is a stereo Biztortion over the whole
  // sound or a wide band. The character drawn as Biztortion's modules are used: saturation, folding (the sine), the
  // asymmetric clip, or the slew limiter's smear.
  AtticProcessor dist() {
    AtticProcessor q = atticDefaultProcessor(AkDist);
    const auto &D = atticKind(AkDist);
    static const int counts[] = {1, 1, 2, 2, 3, 4, 4, 6, 8};
    const int n = counts[r.pick(int(std::size(counts)))];
    const bool bands = n > 1 && r.chance(0.7f);
    for (int u = 0; u < D.units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u >= n) continue;
      set(q, "pitch_", bands ? fold(note(0.3f) + 12.f * float(r.pick(3)), 36, 108) : r.uni(50, 90), u);
      set(q, "width_", bands ? r.uni(12, 48) : r.chance(0.6f) ? 120.f : r.uni(24, 96), u);
      set(q, "drive_", r.uni(8, 32), u);
      set(q, "gain_", r.uni(-4, 0) - (n > 1 ? 1.5f * std::log2(float(n)) : 0.f), u);
      set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.6f), u);
      set(q, "sine_freq_", r.logUni(0.5f, 24), u);
    }
    switch (r.pick(4)) {
      case 0: set(q, "tanh_amp", 100); set(q, "tanh_slope", r.uni(1, 4)); set(q, "sine_amp", 0); break;   // saturation
      case 1: set(q, "sine_amp", r.uni(40, 100)); set(q, "tanh_amp", r.uni(0, 60)); set(q, "tanh_slope", r.uni(1, 3)); break;   // folding
      case 2:   // the asymmetric clip
        set(q, "tanh_amp", 100); set(q, "tanh_slope", r.uni(2, 8));
        set(q, "symmetry", r.uni(40, 100) * (r.chance(0.5f) ? 1.f : -1.f)); set(q, "bias", r.uni(-0.5f, 0.5f));
        break;
      default:   // the slew limiter's smear
        set(q, "tanh_amp", 100); set(q, "tanh_slope", r.uni(1, 6)); set(q, "slew", 1);
        set(q, "slew_rise", r.uni(20, 80)); set(q, "slew_fall", r.uni(20, 80));
        if (r.chance(0.4f)) set(q, "sine_amp", r.uni(10, 40));
        break;
    }
    if (r.chance(0.45f)) { set(q, "peak", r.uni(4, 18)); set(q, "peak_q", r.logUni(0.7f, 6)); }
    set(q, "slope", float(r.pick(4)));
    set(q, "level", r.uni(-16, -8));
    set(q, "mix", r.uni(0.6f, 1));
    return q;
  }
  // CRUSH: one to eight crushers around one rate and depth (each a little apart, some far), CORROSION's or BITGLITTER's
  // or between them.
  AtticProcessor crush() {
    AtticProcessor q = atticDefaultProcessor(AkCrush);
    const auto &D = atticKind(AkCrush);
    static const int counts[] = {1, 1, 2, 2, 3, 4, 4, 6, 8};
    const int n = counts[r.pick(int(std::size(counts)))];
    const float rate = r.logUni(400, 9000), bits = r.uni(3, 9);
    for (int u = 0; u < D.units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u >= n) continue;
      set(q, "rate_", u == 0 || r.chance(0.4f) ? rate : rate * std::exp2(r.uni(-1.5f, 1.5f)), u);
      set(q, "bits_", u == 0 ? bits : bits + r.uni(-2, 2), u);
      set(q, "jitter_", r.chance(0.4f) ? r.uni(0.1f, 0.7f) : 0.f, u);
      set(q, "gain_", r.uni(-3, 0) - (n > 1 ? 1.5f * std::log2(float(n)) : 0.f), u);
      set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.6f), u);
    }
    const float drive = r.uni(0, 12);
    set(q, "drive", drive);
    set(q, "asymmetry", r.chance(0.3f) ? r.uni(-0.7f, 0.7f) : 0.f);
    set(q, "slew", r.chance(0.35f) ? r.uni(0.1f, 0.6f) : 0.f);
    set(q, "tone", r.chance(0.5f) ? r.logUni(1500, 9000) : 18000.f);
    set(q, "glitter", r.chance(0.3f) ? 0.f : r.chance(0.35f) ? 1.f : r.uni(0.2f, 0.8f));
    set(q, "level", r.uni(-6, -2) - drive);   // (the drive made up: CORROSION holds up to twice full scale)
    set(q, "mix", r.uni(0.6f, 1));
    return q;
  }
  // FILTER: one to eight resonant filters, their modes drawn as a family: low passes swept, a ringing band-pass bank
  // on the patch's notes (in a key their cutoffs snap into it), a mixed bank, or the phase family (notch, all pass,
  // peak) for slow combing.
  AtticProcessor filter() {
    AtticProcessor q = atticDefaultProcessor(AkFilter);
    static const int counts[] = {1, 2, 2, 3, 4, 4, 6, 8};
    const int n = counts[r.pick(int(std::size(counts)))];
    const int family = r.pick(4);
    for (int u = 0; u < atticKind(AkFilter).units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u >= n) continue;
      switch (family) {
        case 0: set(q, "mode_", 0, u); set(q, "res_", r.logUni(0.7f, 8), u); set(q, "pitch_", r.uni(48, 100), u); break;
        case 1: set(q, "mode_", 1, u); set(q, "res_", r.logUni(6, 32), u); set(q, "pitch_", fold(note(0.05f) + 12.f * float(r.pick(3)), 48, 108), u); break;
        case 2: set(q, "mode_", float(r.pick(6)), u); set(q, "res_", r.logUni(1, 16), u); set(q, "pitch_", fold(note(0.2f) + 12.f * float(r.pick(3)), 40, 110), u); break;
        default: set(q, "mode_", float(3 + r.pick(3)), u); set(q, "res_", r.logUni(0.7f, 4), u); set(q, "pitch_", r.uni(55, 105), u); break;
      }
      set(q, "gain_", r.uni(-3, 0) - (n > 1 ? 1.5f * std::log2(float(n)) : 0.f), u);
      set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.5f), u);
    }
    set(q, "drive", r.chance(0.35f) ? r.uni(3, 15) : 0.f);
    set(q, "level", family == 1 ? r.uni(0, 6) : r.uni(-4, 0));   // (a band-pass bank passes little: brought up)
    set(q, "mix", family == 3 ? r.uni(0.4f, 0.7f) : r.uni(0.7f, 1));
    return q;
  }
  // SHIFT: slow shifts that phase and beat against the dry, metallic shifts, or ring modulation on the patch's notes;
  // the feedback's spirals now and then.
  AtticProcessor shift() {
    AtticProcessor q = atticDefaultProcessor(AkShift);
    static const int counts[] = {1, 1, 2, 2, 3, 4, 6, 8};
    const int n = counts[r.pick(int(std::size(counts)))];
    const int flavour = r.pick(3);
    for (int u = 0; u < atticKind(AkShift).units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u >= n) continue;
      const float sign = r.chance(0.5f) ? 1.f : -1.f;
      if (flavour == 0) { set(q, "hz_", r.logUni(0.1f, 6), u); set(q, "side_", sign, u); }
      else if (flavour == 1) { set(q, "hz_", r.logUni(40, 900), u); set(q, "side_", r.chance(0.4f) ? 0.f : sign, u); }
      else { set(q, "hz_", std::clamp(440.f * std::exp2((fold(note(0.f), 36, 84) - 69) / 12), 0.1f, 2000.f), u); set(q, "side_", r.chance(0.7f) ? 0.f : sign * r.uni(0.3f, 1), u); }
      set(q, "gain_", r.uni(-3, 0) - (n > 1 ? 1.5f * std::log2(float(n)) : 0.f), u);
      set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.6f), u);
    }
    set(q, "diode", flavour == 2 && r.chance(0.5f) ? r.uni(0.4f, 1) : 0.f);
    if (r.chance(0.45f)) { set(q, "feedback", r.uni(0.2f, 0.75f)); set(q, "time", r.logUni(0.03f, 0.4f)); }
    set(q, "level", r.uni(-4, -1));
    set(q, "mix", flavour == 0 ? r.uni(0.4f, 0.6f) : r.uni(0.6f, 1));   // (slow shifts beat against the dry)
    return q;
  }
  // FREEZE: one to four held spectra, smeared seconds long or frozen, some moved by the key's intervals, drifting.
  AtticProcessor freeze() {
    AtticProcessor q = atticDefaultProcessor(AkFreeze);
    static const int counts[] = {1, 1, 2, 2, 3, 4};
    const int n = counts[r.pick(int(std::size(counts)))];
    static const float shifts[] = {0, 0, 0, 12, -12, 7, -5, 5, 19, -24};
    for (int u = 0; u < atticKind(AkFreeze).units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u >= n) continue;
      set(q, "smear_", r.logUni(0.5f, 20), u);
      set(q, "freeze_", r.chance(0.25f) ? 1.f : 0.f, u);
      set(q, "shift_", shifts[r.pick(int(std::size(shifts)))], u);
      set(q, "drift_", r.uni(0.02f, 0.4f), u);
      set(q, "gain_", r.uni(-3, 0) - (n > 1 ? 1.5f * std::log2(float(n)) : 0.f), u);
      set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.6f), u);
    }
    set(q, "low", r.logUni(30, 300));
    set(q, "high", r.logUni(3000, 16000));
    set(q, "level", r.uni(-4, 0));
    set(q, "mix", r.uni(0.5f, 1));
    return q;
  }
  // RINGS: one to six resonators on the patch's notes (a chord), modal (bells, bowls, harmonic bars) or strings, their
  // banks as fine as the CPU allows.
  AtticProcessor rings() {
    AtticProcessor q = atticDefaultProcessor(AkRings);
    static const int counts[] = {1, 2, 2, 3, 3, 4, 4, 6};
    const int n = counts[r.pick(int(std::size(counts)))];
    const bool string = r.chance(0.3f);
    for (int u = 0; u < atticKind(AkRings).units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u >= n) continue;
      set(q, "pitch_", fold(note(0.f) - 12.f * float(r.pick(2)), 30, 84), u);
      set(q, "damping_", r.uni(0.55f, 0.93f), u);
      set(q, "brightness_", r.uni(0.25f, 0.8f), u);
      set(q, "gain_", r.uni(-3, 0) - (n > 1 ? 1.5f * std::log2(float(n)) : 0.f), u);
      set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.5f), u);
    }
    set(q, "model", string ? 1.f : 0.f);
    set(q, "structure", string ? r.uni(0.15f, 0.45f) : r.chance(0.5f) ? r.uni(0.15f, 0.35f) : r.uni(0.35f, 0.9f));
    set(q, "position", r.uni(0.1f, 0.8f));
    static const float modes[] = {16, 24, 32, 32, 48};
    set(q, "modes", modes[r.pick(int(std::size(modes)))]);
    set(q, "input", r.uni(-12, 0));
    set(q, "level", r.uni(-10, -4));
    set(q, "mix", r.uni(0.5f, 1));
    return q;
  }
  // 914: the bank drawn as a shape: a contour over all fourteen bands, a few formants, a comb of every second or third
  // band, the bands shared out over the speakers, or a few of them narrow enough to ring. `closed`: every band shut,
  // for a PEAK to open.
  AtticProcessor bank(bool closed = false) {
    AtticProcessor q = atticDefaultProcessor(Ak914);
    const int N = Atti914Bands, shape = r.pick(5);
    const float turns = r.uni(0.4f, 1.6f), from = r.uni(0, 6.2831853f), deep = r.uni(5, 14);
    const int every = r.range(2, 3), first = r.pick(every);
    float peakAt[3];
    const int peaks = r.range(2, 3);
    for (float &x : peakAt) x = r.uni(0.5f, float(N) - 1.5f);
    for (int u = 0; u < N; ++u) {
      bool on = true;
      float g = r.uni(-9, 0);
      if (shape == 0) g = -deep * (0.5f + 0.5f * std::sin(from + 6.2831853f * turns * float(u) / float(N)));
      if (shape == 1) { float d = 99; for (int k = 0; k < peaks; ++k) d = std::min(d, std::fabs(float(u) - peakAt[k])); g = -5 * d * d; on = g > -26; }
      if (shape == 2) on = u % every == first;
      if (shape == 4) on = u > 0 && u < N - 1 && r.chance(0.55f);
      set(q, "active_", on ? 1.f : 0.f, u);
      set(q, "gain_", closed ? -40.f : g, u);
    }
    if (shape == 4 && units(q) < 3) for (int u : {3, 7, 10}) set(q, "active_", 1, u);
    set(q, "bandwidth", shape == 4 ? r.logUni(0.03f, 0.1f) : r.logUni(0.2f, 0.9f));
    set(q, "spread", shape == 3 ? 0.f : r.chance(0.5f) ? 1.f : r.uni(0, 0.8f));
    set(q, "transpose", r.chance(0.5f) ? 0.f : r.uni(-7, 7));
    set(q, "drive", r.chance(0.35f) ? r.uni(3, 18) : 0.f);
    set(q, "level", shape == 0 || shape == 3 ? r.uni(-2, 2) : r.uni(1, 6));   // (few bands pass little: brought up)
    set(q, "mix", r.uni(0.75f, 1));
    return q;
  }
  // VIBRA: one to six resonators on the patch's notes. Their models: one for all, a family (strings; struck metal; wood
  // and skin; blown), or each its own. Short and dry, or long and bright; a smear of DIFFUSION now and then.
  AtticProcessor vibra() {
    AtticProcessor q = atticDefaultProcessor(AkVibra);
    static const int counts[] = {1, 2, 2, 3, 3, 4, 4, 6};
    static const int family[4][4] = {{0, 1, 1, 0}, {2, 5, 7, 8}, {3, 6, 9, 6}, {4, 10, 5, 10}};
    const int n = counts[r.pick(int(std::size(counts)))];
    const int kinship = r.pick(3), one = r.pick(11), fam = r.pick(4);
    const bool dry = r.chance(0.35f);
    for (int u = 0; u < atticKind(AkVibra).units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u >= n) continue;
      set(q, "pitch_", fold(note(0.f) - 12.f * float(r.pick(2)), 30, 88), u);
      set(q, "model_", float(kinship == 0 ? one : kinship == 1 ? family[fam][r.pick(4)] : r.pick(11)), u);
      set(q, "decay_", dry ? r.logUni(0.15f, 0.9f) : r.logUni(1.2f, 12), u);
      set(q, "damping_", dry ? r.uni(0.3f, 0.8f) : r.uni(0.05f, 0.5f), u);
      set(q, "brightness_", r.uni(0.3f, 0.8f), u);
      set(q, "gain_", r.uni(-3, 0) - (n > 1 ? 1.5f * std::log2(float(n)) : 0.f), u);
      set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.5f), u);
    }
    set(q, "stiffness", r.chance(0.6f) ? r.uni(0, 0.3f) : r.uni(0.3f, 1));
    set(q, "position", r.uni(0.05f, 1));
    set(q, "bandwidth", r.logUni(6, 120));
    set(q, "diffusion", r.chance(0.45f) ? r.uni(0.2f, 0.85f) : 0.f);
    set(q, "input", r.uni(-6, 6));
    set(q, "level", r.uni(-9, -3));
    set(q, "mix", r.uni(0.6f, 1));
    return q;
  }
  // PLAITS: unit u of a module of about n drawn wholly at random: any of the 24 models, HARMONICS where that model
  // is in tune with itself, sounding on or struck. All the module's strikes together stay under about four a second.
  void plaitsUnit(AtticProcessor &q, int u, int n) {
    static const float harmonics[24][2] = {{0.1f, 0.7f}, {0.1f, 0.8f}, {0, 1}, {0, 1}, {0, 1}, {0, 1}, {0, 0.95f}, {0, 0.95f}, {0.5f, 0.5f}, {0.1f, 0.9f}, {0.1f, 0.9f}, {0.1f, 0.9f},
                                           {0, 0.8f}, {0, 1}, {0, 0.95f}, {0, 1}, {0, 0.25f}, {0, 1}, {0, 0.5f}, {0.1f, 0.6f}, {0.1f, 0.8f}, {0.1f, 0.7f}, {0.2f, 0.8f}, {0.1f, 0.8f}};
    static const float pair[] = {0.622f, 0.744f, 0.378f, 0.256f};   // (VA PAIR's second oscillator: a fifth, an octave, up or down)
    const int m = r.pick(24);
    const bool drum = m >= 21, body = m == 19 || m == 20, pad = m == 6 || (m >= 16 && m <= 18);
    const bool strike = drum || r.chance(body ? 0.75f : pad ? 0.4f : 0.5f);
    const float quick = 0.3f * float(std::max(1, n));
    set(q, "model_", float(m), u);
    set(q, "pitch_", std::round(m == 21 ? fold(note(0.f), 26, 43) : m == 22 ? fold(note(0.f), 38, 60) : fold(note(0.f) - 12.f * float(r.pick(2)), 30, 78)), u);
    set(q, "harmonics_", m == 8 ? (r.chance(0.6f) ? 0.5f + r.uni(-0.03f, 0.03f) : pair[r.pick(4)]) : r.uni(harmonics[m][0], harmonics[m][1]), u);
    set(q, "timbre_", r.uni(0.15f, 0.85f), u);
    set(q, "morph_", r.uni(0.15f, 0.85f), u);
    set(q, "strike_", strike ? 1.f : 0.f, u);
    set(q, "every_", r.logUni(quick, std::max(2.5f, quick)), u);
    set(q, "chance_", r.chance(0.6f) ? 1.f : r.uni(0.6f, 1), u);
    set(q, "decay_", r.uni(0.2f, 0.8f), u);
    set(q, "colour_", r.uni(0, 1), u);
    set(q, "output_", r.chance(0.45f) ? 0.f : r.chance(0.5f) ? 1.f : r.uni(0, 1), u);
    set(q, "gain_", r.uni(-8, -2) - (n > 1 ? 1.5f * std::log2(float(n)) : 0.f), u);
    set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.6f), u);
  }
  AtticProcessor plaits() {   // one to four Plaits, each its own
    AtticProcessor q = atticDefaultProcessor(AkPlaits);
    static const int counts[] = {1, 2, 2, 3, 3, 4};
    const int n = counts[r.pick(int(std::size(counts)))];
    for (int u = 0; u < atticKind(AkPlaits).units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u < n) plaitsUnit(q, u, n);
    }
    set(q, "global_gain", r.uni(-6, 0));
    return q;
  }
  // SYNCLA, GENDYN: unit u of a module of about n, an instrument with a patch of its own: any family, any patch of it, moved a little from
  // its recipe. Pads and drones are held down more often than struck, what dies away always struck. Strikes as PLAITS'.
  void vaultUnit(AtticProcessor &q, int u, int n) {
    using Families = std::vector<std::vector<int>>;
    static const auto sorted = [](int kind) {
      Families f;
      std::vector<std::string> names;
      for (int k = 0; k < atticVaultPatches(kind); ++k) {
        const std::string name = atticVaultFamily(kind, k);
        size_t at = 0;
        while (at < names.size() && names[at] != name) ++at;
        if (at == names.size()) { names.push_back(name); f.push_back({}); }
        f[at].push_back(k);
      }
      return f;
    };
    static const Families all[2] = {sorted(AkSyncla), sorted(AkGendyn)};
    const Families &families = all[q.kind == AkGendyn];
    int m = 0;
    for (int tries = 0; tries < 8; ++tries) {   // (no two units of a module the same patch)
      const auto &f = families[size_t(r.pick(int(families.size())))];
      m = f[size_t(r.pick(int(f.size())))];
      bool had = false;
      for (int k = 0; k < atticKind(q.kind).units; ++k) had |= k != u && atticUnitOn(q, k) && int(std::lround(get(q, "patch_", k))) == m;
      if (!had) break;
    }
    const std::string family = atticVaultFamily(q.kind, m);
    const bool holds = atticVaultHolds(q.kind, m), slow = atticVaultRise(q.kind, m) > 0.3f;
    const bool strike = !holds || r.chance(slow ? 0.15f : 0.5f);
    const float quick = 0.3f * float(std::max(1, n)), every = r.logUni(quick, std::max(slow ? 6.f : 3.f, quick));
    const bool low = family == "BASS" || family == "DRONES", high = family == "BELLS" || family == "CHIMES" || family == "GLASS";
    set(q, "patch_", float(m), u);
    set(q, "variant_", float(r.range(1, AtticVaultVariants)), u);
    set(q, "pitch_", std::round(low ? fold(note(0.f) - 12, 28, 48) : high ? fold(note(0.f), 48, 84) : fold(note(0.f) - 12.f * float(r.pick(2)), 34, 72)), u);
    if (q.kind == AkGendyn) {   // (torn now and then: most of them keep their note)
      set(q, "steps_", r.uni(0.3f, 0.75f), u);
      set(q, "tear_", r.chance(0.2f) ? r.uni(0.08f, 0.35f) : 0.f, u);
    } else set(q, "fm_", r.uni(0.25f, 0.75f), u);
    set(q, "decay_", r.uni(0.3f, 0.75f), u);
    set(q, "strike_", strike ? 1.f : 0.f, u);
    set(q, "every_", every, u);
    set(q, "chance_", r.chance(0.6f) ? 1.f : r.uni(0.6f, 1), u);
    set(q, "length_", std::max(0.05f, every * r.uni(holds ? 0.4f : 0.2f, 0.95f)), u);
    set(q, "gain_", r.uni(-7, -1) - (n > 1 ? 1.5f * std::log2(float(n)) : 0.f), u);
    set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.6f), u);
  }
  AtticProcessor instruments(int kind) {   // SYNCLA, GENDYN: two to six, each its own patch
    AtticProcessor q = atticDefaultProcessor(kind);
    static const int counts[] = {2, 2, 3, 3, 4, 4, 5, 6};
    const int n = counts[r.pick(int(std::size(counts)))];
    for (int u = 0; u < atticKind(kind).units; ++u) set(q, "active_", 0, u);
    for (int u = 0; u < n; ++u) { vaultUnit(q, u, n); set(q, "active_", 1, u); }
    set(q, "global_gain", r.uni(-6, 0));
    return q;
  }
  // WARPS: one to eight cross-modulators, each channel against another, around one region of Warps' algorithms.
  AtticProcessor warps() {
    AtticProcessor q = atticDefaultProcessor(AkWarps);
    static const int counts[] = {1, 2, 2, 3, 4, 4, 6, 8};
    const int n = counts[r.pick(int(std::size(counts)))];
    const float algo = r.uni(0, 1);
    for (int u = 0; u < atticKind(AkWarps).units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u >= n) continue;
      set(q, "algo_", std::clamp(algo + r.uni(-0.1f, 0.1f), 0.f, 1.f), u);
      set(q, "timbre_", r.uni(0.2f, 0.9f), u);
      set(q, "partner_", float(r.range(1, 7)), u);
      set(q, "gain_", r.uni(-3, 0) - (n > 1 ? 1.5f * std::log2(float(n)) : 0.f), u);
      set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.5f), u);
    }
    set(q, "drive", r.uni(0.4f, 0.9f));
    set(q, "level", r.uni(-6, -2));
    set(q, "mix", r.uni(0.6f, 1));
    return q;
  }
  // XR (AuDelay): a unit's character, from the plug-in's own presets and its map (~/tools/aud_re/REPORT.md). Now and
  // then a factory preset as it is; else one of five characters, each over its own part of the ranges.
  void xrUnit(AtticProcessor &q, int u, int character, float timeScale = 1) {
    // (the factory presets: TIME s, DENSITY, REGEN, LO-FI, MOD, PAN, MIX)
    static const float preset[11][7] = {
      {0.8f, .5f, .5f, .5f, .5f, .5f, .5f}, {0.4f, .5f, .75f, 1, .25f, .75f, .5f}, {1, 1, .95f, .25f, .75f, .25f, .5f},
      {0.2f, 0, .5f, .5f, 1, 1, .75f}, {8, .5f, .75f, .25f, .25f, .75f, .85f}, {0.25f, 1, .97f, .5f, .2f, .4f, .4f},
      {0.5f, 1, .9f, .3f, .6f, .4f, .4f}, {1.25f, .75f, .75f, .25f, .75f, 1, .67f}, {0.3f, .5f, 0, .75f, .75f, .25f, .5f},
      {2.25f, .75f, .67f, .4f, .6f, .33f, .75f}, {16, .75f, .75f, 0, 0, .75f, .75f}};
    float v[7];
    if (character < 0) { const auto &pr = preset[r.pick(11)]; std::copy(pr, pr + 7, v); }
    else switch (character) {
      case 0:   // SLAP: slap-back, one or two irregular streams, tape-ish (Long Pan Slap Back, Tapey Double Slap)
        v[0] = r.uni(0.2f, 0.45f); v[1] = r.chance(0.5f) ? 0.f : r.uni(0.25f, 0.5f); v[2] = r.uni(0, 0.55f);
        v[3] = r.uni(0.2f, 0.75f); v[4] = r.uni(0.3f, 1); v[5] = r.uni(0.4f, 1); v[6] = r.uni(0.55f, 0.8f); break;
      case 1:   // ECHO: the ambient delay, golden-ratio streams (Default, Golden Echo Waves, Cosmic Pan Sensation)
        v[0] = r.logUni(0.5f, 3); v[1] = r.uni(0.25f, 0.75f); v[2] = r.uni(0.4f, 0.8f);
        v[3] = r.uni(0.1f, 0.5f); v[4] = r.uni(0.2f, 0.75f); v[5] = r.uni(0.2f, 1); v[6] = r.uni(0.5f, 0.8f); break;
      case 2:   // CLOUD: the loops fed into each other, a grainy wash (Grainy Reverb, Big Lush Ambient, Dense Cloud)
        v[0] = r.logUni(0.22f, 1.5f); v[1] = r.uni(0.85f, 1); v[2] = r.uni(0.85f, 0.97f);
        v[3] = r.uni(0.15f, 0.5f); v[4] = r.uni(0.2f, 0.8f); v[5] = r.uni(0.2f, 0.5f); v[6] = r.uni(0.35f, 0.55f); break;
      case 3:   // LOOPER: whole phrases back after 0.618 T, then every T (8 Second Cosmic Looper, 16 s Chaos Machine)
        v[0] = r.logUni(4, 16); v[1] = r.uni(0.25f, 0.8f); v[2] = r.uni(0.6f, 0.85f);
        v[3] = r.uni(0, 0.3f); v[4] = r.uni(0, 0.3f); v[5] = r.uni(0.4f, 0.85f); v[6] = r.uni(0.7f, 0.9f); break;
      default:  // OIL CAN: the crushed band, clipped (Dirty Lo-Fi Oil Can Pan)
        v[0] = r.uni(0.3f, 0.7f); v[1] = r.uni(0.4f, 0.6f); v[2] = r.uni(0.6f, 0.8f);
        v[3] = r.uni(0.75f, 1); v[4] = r.uni(0.15f, 0.4f); v[5] = r.uni(0.55f, 0.9f); v[6] = r.uni(0.45f, 0.6f); break;
    }
    set(q, "active_", 1, u);
    set(q, "time_", std::clamp(v[0] * timeScale, 0.2f, 16.f), u);
    set(q, "density_", v[1], u); set(q, "regen_", v[2], u); set(q, "lofi_", v[3], u);
    set(q, "mod_", v[4], u); set(q, "pan_", v[5], u); set(q, "mix_", v[6], u);
  }
  // XR: one unit mostly, up to four (each on its pair of channels). Several units share a character, their times
  // apart by golden or plain ratios, or each draws its own.
  AtticProcessor xr(int units = -1, int character = -2) {
    AtticProcessor q = atticDefaultProcessor(AkXr);
    const int n = units > 0 ? units : r.chance(0.55f) ? 1 : r.chance(0.6f) ? 2 : r.range(3, 4);
    const int ch = character > -2 ? character : r.chance(0.2f) ? -1 : r.pick(5);
    static const float ratio[] = {1, 0.618034f, 1.618034f, 0.5f, 2, 0.75f, 1.5f};
    const bool same = r.chance(0.6f);
    for (int u = 0; u < 4; ++u) set(q, "active_", 0, u);
    for (int u = 0; u < n; ++u) xrUnit(q, u, same ? ch : (u ? r.pick(5) : ch), u && same ? ratio[r.pick(7)] : 1);
    if (same && n > 1 && ch >= 0) {   // (one character: their times still apart)
      const float t0 = get(q, "time_", 0);
      for (int u = 1; u < n; ++u) set(q, "time_", std::clamp(t0 * ratio[1 + r.pick(6)], 0.2f, 16.f), u);
    }
    set(q, "out", r.chance(0.7f) ? 0.f : r.uni(-4, 1));
    set(q, "mix", 1);
    return q;
  }
  // GONG: a gong's responses (one microphone mostly, two or three now and then; LOW, NORMAL or HIGH; HI or LO; PILLOW
  // now and then), one Gong Amp mostly, two on four or more channels now and then, each struck its own way.
  AtticProcessor gong() {
    AtticProcessor q = atticDefaultProcessor(AkGong);
    const float pick = r.uni(0, 1);
    set(q, "pitch", pick < 0.3f ? 0.f : pick < 0.75f ? 1.f : 2.f);
    set(q, "dynamic", r.chance(0.5f) ? 1.f : 0.f);
    set(q, "pillow", r.chance(0.2f) ? 1.f : 0.f);
    const int mics = r.chance(0.65f) ? 1 : r.chance(0.75f) ? 2 : 3, first = r.pick(3);
    for (int m = 0; m < 3; ++m) set(q, m == 0 ? "mono_on" : m == 1 ? "stereo_on" : "resonate_on", (m - first + 3) % 3 < mics ? 1.f : 0.f);
    if (get(q, "pitch") == 0 && get(q, "pillow") == 0) set(q, "tail", r.chance(0.5f) ? 64.f : r.uni(20, 40));   // (LOW rings up to 65 s)
    const int n = r.chance(0.8f) ? 1 : 2;
    for (int u = 0; u < 4; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      set(q, "wet_", r.uni(0.42f, 0.6f), u);
      set(q, "drive_", r.chance(0.4f) ? r.uni(0.2f, 0.9f) : 0.f, u);
      set(q, "modulation_", r.chance(0.5f) ? r.uni(0.2f, 1) : 0.f, u);
      for (const char *id : {"mono_", "stereo_", "resonate_"}) set(q, id, r.uni(0.5f, 1), u);
      set(q, "howl_", r.chance(0.35f) ? 1.f : 0.f, u);
      set(q, "chain1_", r.chance(0.25f) ? 1.f : 0.f, u);
      set(q, "chain2_", r.chance(0.3f) ? 1.f : 0.f, u);
      set(q, "trip_", r.chance(0.3f) ? 1.f : 0.f, u);
      set(q, "trip_sync_", r.chance(0.5f) ? 1.f : 0.f, u);
      set(q, "trip_speed_", r.uni(0.05f, 0.6f), u);
      set(q, "trip_spread_", r.uni(0.3f, 1), u);
    }
    set(q, "dry", r.chance(0.5f) ? 0.f : r.uni(0.3f, 0.5f));
    set(q, "soft_clip", 1);
    set(q, "mix", r.uni(0.75f, 1));
    return q;
  }
  // A factory preset of Gong Amp's, as it is (one Gong Amp, the whole response).
  AtticProcessor gongFactory(int which = -1) {
    const auto &g = gongPresets[which >= 0 ? which % int(std::size(gongPresets)) : r.pick(int(std::size(gongPresets)))];
    AtticProcessor q = atticDefaultProcessor(AkGong);
    set(q, "pitch", float(g.pitch)); set(q, "dynamic", g.high ? 1.f : 0.f); set(q, "pillow", g.pillow ? 1.f : 0.f);
    set(q, "mono_on", g.micOn[0] ? 1.f : 0.f); set(q, "stereo_on", g.micOn[1] ? 1.f : 0.f); set(q, "resonate_on", g.micOn[2] ? 1.f : 0.f);
    set(q, "dry", g.dry); set(q, "soft_clip", g.softClip ? 1.f : 0.f); set(q, "tail", 64); set(q, "mix", 1);
    for (int u = 0; u < 4; ++u) set(q, "active_", u == 0 ? 1.f : 0.f, u);
    set(q, "wet_", g.wet, 0); set(q, "drive_", g.drive, 0); set(q, "modulation_", g.modulation, 0);
    set(q, "mono_", g.mic[0], 0); set(q, "stereo_", g.mic[1], 0); set(q, "resonate_", g.mic[2], 0);
    set(q, "howl_", g.howl ? 1.f : 0.f, 0); set(q, "chain1_", g.chain1 ? 1.f : 0.f, 0); set(q, "chain2_", g.chain2 ? 1.f : 0.f, 0);
    set(q, "trip_", g.trip ? 1.f : 0.f, 0); set(q, "trip_sync_", g.sync ? 1.f : 0.f, 0);
    set(q, "trip_speed_", g.speed, 0); set(q, "trip_spread_", g.spread, 0);
    return q;
  }
  // MELT (GRM's Fusion): players over the memory of spectra, one figure a draw. ECHOES: bands at different delays; SWEEP:
  // tilted lines, the lows and the highs from different times; SMEAR: single pitches spread over time; CANON: the whole
  // band in a few places, fed back; SWARM: all of them, anyhow.
  AtticProcessor melt() {
    AtticProcessor q = atticDefaultProcessor(AkMelt);
    const int figure = r.pick(5);
    static const int counts[5][4] = {{3, 4, 5, 6}, {1, 2, 2, 3}, {3, 4, 6, 8}, {1, 2, 3, 4}, {4, 5, 6, 8}};
    const int n = counts[figure][r.pick(4)];
    static const float steps[] = {0.5f, 1, 1.5f, 2, 3, 4, 5, 6};
    const float beat = r.logUni(0.12f, 0.6f), side = r.chance(0.5f) ? 1.f : -1.f;
    for (int u = 0; u < atticKind(AkMelt).units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u >= n) continue;
      const int f = figure == 4 ? r.pick(4) : figure;
      const float place = (float(u) + r.uni(0.2f, 0.8f)) / float(n);   // (across the band, each its own part)
      float delay = u == 0 ? beat : beat * steps[r.pick(int(std::size(steps)))], angle = 0, length = 0.2f, freq = place, feedback = 0;
      switch (f) {
        case 0: length = r.uni(0.15f, 0.5f); freq = 0.05f + 0.8f * place; feedback = r.chance(0.5f) ? r.uni(0.1f, 0.6f) : 0.f; break;
        case 1: length = r.uni(0.5f, 1); freq = r.uni(0.3f, 0.6f); angle = side * r.logUni(2, 25); delay = r.uni(0.3f, 2); feedback = r.chance(0.4f) ? r.uni(0.1f, 0.5f) : 0.f; break;
        case 2: length = r.logUni(0.02f, 0.2f); freq = 0.06f + 0.5f * place; angle = (r.chance(0.5f) ? 1.f : -1.f) * r.uni(72, 89); delay = r.uni(0.4f, 2.5f); feedback = r.chance(0.6f) ? r.uni(0.2f, 0.8f) : 0.f; break;
        default: length = 1; freq = 0.5f; feedback = r.uni(0.2f, 0.75f) / std::sqrt(float(n)); break;
      }
      set(q, "delay_", std::clamp(delay, 0.03f, 6.f), u);
      set(q, "freq_", freq, u);
      set(q, "length_", length, u);
      set(q, "angle_", angle, u);
      set(q, "feedback_", feedback, u);
      set(q, "gain_", r.uni(-6, 0), u);
      set(q, "pan_", r.chance(0.4f) ? 0.f : r.uni(-0.8f, 0.8f), u);
      set(q, "width_", r.uni(0.2f, 1), u);
    }
    set(q, "smooth", r.chance(0.4f) ? 0.f : r.uni(0.1f, 1));
    static const float sizes[] = {1, 2, 2, 3, 3, 4, 4, 5, 6};   // (512 .. 16384; the longer, the more they smear)
    set(q, "size", sizes[r.pick(int(std::size(sizes)))]);
    set(q, "mix", r.uni(0.5f, 0.95f));
    return q;
  }
  // MINCE (GRM's Grinder): HOLD: both halves held long; VOICE: the pitches held under the sound's own movement; WASH: the
  // amplitudes held, the pitches free; GRIT: frames of a few samples; CROSS: another channel's (or sound's) pitches or shape.
  AtticProcessor mince(bool sound = false) {
    AtticProcessor q = atticDefaultProcessor(AkMince);
    static const int counts[] = {1, 1, 1, 2, 2, 3, 4};
    const int n = counts[r.pick(int(std::size(counts)))], figure = sound ? 4 : r.pick(5);
    for (int u = 0; u < atticKind(AkMince).units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u >= n) continue;
      float amp = 0, freq = 0;
      int size = r.range(7, 10);   // (512 .. 4096)
      switch (figure) {
        case 0: amp = r.uni(0.5f, 0.95f); freq = r.uni(0.5f, 0.95f); size = r.range(7, 11); break;
        case 1: amp = r.uni(0, 0.2f); freq = r.uni(0.6f, 0.97f); break;
        case 2: amp = r.uni(0.6f, 0.97f); freq = r.uni(0, 0.2f); break;
        case 3: amp = r.uni(0.1f, 0.9f); freq = r.uni(0.1f, 0.9f); size = r.range(0, 5); break;
        default: amp = r.uni(0, 0.5f); freq = r.uni(0, 0.5f); size = r.range(8, 10); break;
      }
      set(q, "amp_", amp, u);
      set(q, "freq_", freq, u);
      set(q, "size_", float(size), u);
      if (figure != 4) continue;
      set(q, "aux_", sound ? 1.f : 2.f, u);
      set(q, "next_", float(r.range(1, 7)), u);
      set(q, "balance_", r.chance(0.5f) ? r.uni(0, 0.2f) : r.uni(0.7f, 1), u);
      set(q, "depth_", r.uni(0.6f, 1), u);
    }
    q.source = soundPicker ? soundPicker(r.next()) : std::string();   // (a sound always at hand: AUX turned to SOUND finds it)
    if (sound) {
      const float from = r.uni(0, 0.7f);
      set(q, "loop", 1); set(q, "begin", from); set(q, "end", std::min(1.f, from + r.uni(0.1f, 0.5f)));
    }
    set(q, "mix", r.uni(0.7f, 1));
    return q;
  }
  AtticProcessor phase() {
    AtticProcessor q = atticDefaultProcessor(AkPhase);
    const auto &D = atticKind(AkPhase);
    if (r.chance(0.7f)) {
      const ClonePreset &c = phasePresets[size_t(r.pick(int(std::size(phasePresets))))];
      for (const char *s = c.values; *s;) {
        const char *end = std::strchr(s, ';');
        std::string item(s, end ? size_t(end - s) : std::strlen(s));
        s = end ? end + 1 : s + item.size();
        const auto eq = item.find('=');
        if (eq != std::string::npos) set(q, item.substr(0, eq).c_str(), std::strtof(item.c_str() + eq + 1, nullptr));
      }
      if (r.chance(0.5f)) {   // a little moved: the rates, depths and feedback
        for (const char *id : {"gen1_rate_", "gen2_rate_", "depth_a_", "depth_b_", "a_feedback", "b_feedback"})
          if (r.chance(0.5f)) set(q, id, get(q, id) + r.uni(-0.8f, 0.8f));
      }
    } else {
      set(q, "gen1_ctrl", 1);
      set(q, "gen1_rate_", r.uni(1, 6.5f)); set(q, "gen2_rate_", r.uni(1, 6.5f));
      set(q, "gen1_shape", float(r.chance(0.7f))); set(q, "gen2_shape", float(r.chance(0.7f)));
      set(q, "a_stages", float(r.pick(2))); set(q, "b_stages", float(r.pick(2)));
      set(q, "depth_a_", r.uni(3, 10)); set(q, "depth_b_", r.uni(3, 10));
      set(q, "a_feedback", r.uni(0, 9.5f)); set(q, "b_feedback", r.uni(0, 9.5f));
      set(q, "a_sweep", 1); set(q, "b_sweep", float(r.pick(2)));
      set(q, "b_input", float(r.pick(3))); set(q, "b_dir", float(r.pick(2)));
      set(q, "b_active", r.chance(0.85f) ? 1.f : 0.f);
    }
    static const int counts[] = {1, 1, 2, 2, 3, 4, 4, 6, 8};
    const int n = counts[r.pick(int(std::size(counts)))];
    for (int u = 0; u < D.units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      if (u == 0) continue;
      for (const char *id : {"gen1_rate_", "gen2_rate_", "depth_a_", "depth_b_"})
        set(q, id, r.chance(0.3f) ? get(q, id) : get(q, id) + r.uni(-2.5f, 2.5f), u);
      set(q, "gain_", r.uni(-4, 0), u);
      set(q, "spread_", r.chance(0.5f) ? 0.f : r.uni(0, 0.6f), u);
    }
    return q;
  }
  // SPACE from one of SpaceFields' factory presets (its IR with it), a little moved now and then. One unit, in stereo:
  // SpaceFields is one, and the heaviest module (owner: two channels at most).
  AtticProcessor spaceFields() {
    AtticProcessor q = atticDefaultProcessor(AkSpace);
    const SpacePreset &c = spacePresets[size_t(r.pick(int(std::size(spacePresets))))];
    for (const char *s = c.values; *s;) {
      const char *end = std::strchr(s, ';');
      std::string item(s, end ? size_t(end - s) : std::strlen(s));
      s = end ? end + 1 : s + item.size();
      const auto eq = item.find('=');
      if (eq != std::string::npos) set(q, item.substr(0, eq).c_str(), std::strtof(item.c_str() + eq + 1, nullptr));
    }
    set(q, "ir", float(std::max(0, sf::irIndex(c.ir))));
    if (r.chance(0.4f)) {   // a little moved: the heads' pitches and levels, the reverb's send and pre-delay
      for (const char *id : {"pitch1_", "pitch2_", "pitch3_", "level1", "level2", "level3", "reverb_mix_", "predelay"})
        if (r.chance(0.4f)) set(q, id, std::clamp(get(q, id) + r.uni(-0.06f, 0.06f), 0.f, 1.f));
    }
    set(q, "active_", 1.f);
    return q;
  }
  AtticProcessor hole(int alg, float mix) {
    if (r.chance(0.65f)) return holeFromPreset(alg, mix);
    AtticProcessor q = atticDefaultProcessor(AkHole);
    const auto &D = atticKind(AkHole);
    auto setN = [&](const char *id, float n, int u = 0) { const int i = paramIdx(AkHole, id); set(q, id, atticFromNorm(D.params[i], n), u); };
    static const int byPresets[] = {0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 4, 4, 5, 5, 5};
    if (alg < 0) alg = byPresets[r.pick(int(std::size(byPresets)))];
    set(q, "algorithm", float(alg));
    // Lines (ours: ODC had two): one to eight, each on the field by its own time and level, reaching its neighbours
    // by its own spread. Times either a rhythm (ratios of one time) or scattered free.
    static const int counts[] = {1, 2, 2, 3, 3, 4, 4, 4, 5, 6, 6, 8, 8};
    const int n = counts[r.pick(int(std::size(counts)))];
    const float t = r.logUni(0.06f, 1.2f);
    static const float ratios[] = {1, 1.5f, 0.75f, 1.333f, 0.667f, 2, 0.5f, 1.25f, 0.375f, 1.75f, 0.25f, 3};
    const bool rhythm = r.chance(0.5f);
    for (int u = 0; u < D.units; ++u) {
      set(q, "active_", u < n ? 1.f : 0.f, u);
      const float tu = u == 0 ? t : rhythm ? t * ratios[r.pick(int(std::size(ratios)))] : r.logUni(0.03f, 1.8f);
      set(q, "delay_", std::clamp(tu, 0.001f, 2.f), u);
      set(q, "gain_", n == 1 ? r.uni(-4, 0) : r.uni(-14, 0) - 1.5f * std::log2(float(n)), u);
      set(q, "spread_", r.chance(0.4f) ? 0.f : r.uni(0, 0.8f), u);
    }
    set(q, "regen", r.uni(0.1f, alg == 3 ? 0.45f : n > 4 ? 0.65f : 0.8f));
    set(q, "mix", mix);
    if (r.chance(0.4f)) { setN("diffuse_mix", r.uni(0.1f, 0.6f)); setN("diffuse_size", r.uni(0.3f, 1)); setN("diffusion", r.uni(0.5f, 1)); }
    if (r.chance(0.3f)) { setN("diffuse_rate", r.uni(0.02f, 0.3f)); setN("diffuse_depth", r.uni(0.2f, 0.8f)); }
    if (r.chance(0.2f)) set(q, "width", r.uni(0.5f, 1));
    auto cuts = [&] { setN("low_cut", r.uni(0, 0.45f)); setN("high_cut", r.uni(0.45f, 1)); };
    switch (alg) {
      case 0:   // DESERT SHORES: a stereo delay, saturated now and then
        cuts();
        if (r.chance(0.6f)) set(q, "saturation", r.uni(0.1f, 0.6f));
        if (r.chance(0.3f)) set(q, "spread", r.uni(-0.5f, 0.5f));
        if (r.chance(0.35f)) set(q, "crossfeed", r.uni(0.3f, 1));
        break;
      case 1:   // MECCA: reverse
        cuts();
        set(q, "smoothing", r.chance(0.5f) ? r.uni(0, 0.2f) : r.uni(0.3f, 1));
        set(q, "crossfeed", r.uni(0, 1));
        set(q, "reflect", r.chance(0.5f) ? 1.f : 0.f);
        break;
      case 2: {   // CACTUS: varispeed, speeds by octaves and fifths mostly
        static const float sp[] = {1, 1, 0.5f, 2, -1, 1.5f, 0.75f, -0.5f, 0.667f, -2};
        for (int u = 0; u < D.units; ++u) set(q, "speed_", r.chance(0.7f) ? sp[r.pick(10)] : r.uni(-2, 2), u);
        set(q, "color", r.uni(-0.6f, 0.5f));
        if (r.chance(0.3f)) set(q, "random", r.uni(0, 0.6f));
        set(q, "smoothing", r.uni(0, 0.5f));
        set(q, "crossfeed", r.uni(0, 1));
        set(q, "regen_pre", r.chance(0.6f) ? 1.f : 0.f);
        set(q, "quantize", float(r.pick(4)));
        break;
      }
      case 3:   // THERMAL: taps
        cuts();
        for (int u = 0; u < D.units; ++u) {
          set(q, "taps_", float(r.range(1, n > 4 ? 8 : 16)), u);
          for (int k = 1; k <= 16; ++k) { char id[8]; std::snprintf(id, sizeof id, "tap%d_", k); set(q, id, r.chance(0.2f) ? 0.f : r.uni(0.2f, 1), u); }
        }
        if (r.chance(0.3f)) set(q, "spread", r.uni(-0.5f, 0.5f));
        if (r.chance(0.4f)) set(q, "crossfeed", r.uni(0.1f, 0.9f));
        break;
      case 4: {   // MIRAGE: the rotating heads
        static const float sp[] = {1, 0.5f, -1, 2, -0.5f, 0};
        const float s0 = r.chance(0.6f) ? sp[r.pick(6)] : r.uni(-2, 2);
        for (int u = 0; u < D.units; ++u) set(q, "speed_", u == 0 || r.chance(0.5f) ? s0 : sp[r.pick(6)], u);
        setN("window", r.uni(0, 1));
        setN("heads", r.uni(0, 1));
        set(q, "color", r.uni(-0.4f, 0.5f));
        set(q, "repitch", r.chance(0.5f) ? 1.f : 0.f);
        set(q, "quantize", float(r.pick(4)));
        break;
      }
      default: {   // SKY VALLEY: grains, pitched mostly by octaves and fifths
        static const float pc[] = {0, 12, -12, 7, -5, -24, 0};
        set(q, "grain_pitch", pc[r.pick(7)]);
        if (r.chance(0.4f)) set(q, "pitch_random", r.uni(0, 0.4f));
        setN("grain_size", r.uni(0.1f, 1));
        setN("scatter", r.uni(0, 1));
        cuts();
        set(q, "regrain", r.chance(0.5f) ? 1.f : 0.f);
        set(q, "quantize", float(r.pick(4)));
        break;
      }
    }
    return q;
  }
  AtticProcessor pitch(int n, float mix) {
    AtticProcessor q = atticDefaultProcessor(AkPitch);
    static const float iv[] = {-12, -7, -5, 5, 7, 12, 19, -24, 24, 0.1f, -0.1f};
    for (int u = 0; u < 8; ++u) set(q, "active_", u < n ? 1.f : 0.f, u);
    for (int u = 0; u < n; ++u) {
      set(q, "pitch_", iv[r.pick(11)] + r.uni(-0.1f, 0.1f), u);
      set(q, "delay_", r.uni(0, 2.5f), u);
      set(q, "gain_", r.uni(-8, 0), u);
    }
    set(q, "window", r.logUni(0.02f, 0.4f));
    set(q, "detection", r.uni(0.2f, 1));
    set(q, "feedback", r.uni(0.1f, 0.45f));
    set(q, "rotate", r.chance(0.5f) ? r.uni(0.2f, 1) : 0);
    set(q, "spread", r.uni(0.2f, 0.8f));
    set(q, "mix", mix);
    return q;
  }
  AtticProcessor band(int n) {
    AtticProcessor b = atticDefaultProcessor(AkBand);
    for (int u = 0; u < 16; ++u) set(b, "active_", u < n ? 1.f : 0.f, u);
    for (int u = 0; u < n; ++u) {
      set(b, "pitch_", r.uni(50, 115), u);
      set(b, "width_", r.chance(0.2f) ? r.uni(-0.6f, -0.1f) : r.uni(0.4f, 0.95f), u);
      set(b, "gain_", r.uni(-6, 6), u);
    }
    set(b, "slope", r.uni(0, 12));
    set(b, "bump", r.uni(0, 1));
    set(b, "spread", r.uni(0.2f, 0.8f));
    set(b, "mix", 1);
    return b;
  }
  AtticProcessor play(int n) {
    AtticProcessor q = atticDefaultProcessor(AkPlay);
    q.source = soundPicker ? soundPicker(r.next()) : std::string();
    static const float iv[] = {0, 0, 7, -5, 12, -12, 5, 0.07f};
    for (int u = 0; u < 16; ++u) set(q, "active_", u < n ? 1.f : 0.f, u);
    for (int u = 0; u < n; ++u) {
      set(q, "start_", float(r.pick(20)) * 0.05f, u);
      set(q, "pitch_", iv[r.pick(8)], u);
      set(q, "gain_", r.uni(-9, -2), u);
    }
    set(q, "global_play", 1);
    set(q, "loop", 1);
    set(q, "rate", r.chance(0.2f) ? -r.uni(0.5f, 1) : r.uni(0.5f, 1));
    set(q, "region_position", r.uni(0.1f, 0.9f));
    set(q, "region_duration", r.logUni(0.02f, 0.5f));
    set(q, "envelope_fade", r.uni(0.1f, 0.6f));
    set(q, "envelope_slant", r.uni(-0.5f, 0.5f));
    set(q, "envelope_easing", r.uni(0, 0.5f));
    set(q, "spread", r.uni(0.2f, 0.8f));
    set(q, "mix", 1);
    return q;
  }

  // ---- the recipe book (attic_recipe_book.inc): a source played one way or another, and what it goes through ----
  // Notes never slide: what moves a pitch here moves it in steps, and what moves it in time shares one rate with what opens it.
  float grid = 0.15f;   // a step of the patch's time, seconds
  int mode = 0;         // its scale
  bool spare(int n) const { return int(p.mods.size()) + n <= AtticModsMax; }   // (that many modulators still to be had)
  void clock() {
    static const float cut[] = {2, 3, 4, 4, 4, 6};
    grid = std::clamp(60.f / r.uni(70, 150) / cut[r.pick(6)], 0.08f, 0.4f);
    mode = r.pick(9);
  }
  int degree(int k) const {   // the scale's degree k above the root, in semitones
    static const int size[9] = {5, 7, 7, 7, 5, 6, 8, 5, 4};
    static const int st[9][8] = {{0, 3, 5, 7, 10}, {0, 2, 3, 5, 7, 9, 10}, {0, 1, 3, 5, 7, 8, 10}, {0, 2, 4, 6, 7, 9, 11}, {0, 1, 5, 7, 8},
                                 {0, 2, 4, 6, 8, 10}, {0, 1, 3, 4, 6, 7, 9, 10}, {0, 2, 5, 7, 9}, {0, 5, 7, 10}};
    const int n = size[mode], octave = k >= 0 ? k / n : -((n - 1 - k) / n);
    return st[mode][k - octave * n] + 12 * octave;
  }
  static const char *pitchOf(int kind) { return kind == AkGen ? "freq_" : "pitch_"; }   // (a source's notes)
  std::vector<int> unitsOn(int i) const {
    std::vector<int> on;
    for (int u = 0; u < atticKind(p.chain[size_t(i)].kind).units; ++u) if (atticUnitOn(p.chain[size_t(i)], u)) on.push_back(u);
    return on;
  }
  // Any modulator, for a colour (never for a note): a DRIFT, an LFO, STEPS in time, CHAOS, or the patch's own loudness. -1: none left.
  int mover(float lo, float hi) {
    if (!spare(1)) return -1;
    const float x = r.uni(0, 1);
    if (x < 0.4f) return agitation(lo, hi);
    const int m = mod(x < 0.62f ? AmLfo : x < 0.8f ? AmSteps : x < 0.92f ? AmChaos : AmFollow);
    auto &a = M(m);
    switch (a.kind) {
      case AmLfo:
        setMod(a, "rate", r.logUni(lo, hi)); setMod(a, "wave", float(r.pick(5))); setMod(a, "phase", r.uni(0, 1));
        setMod(a, "spread", r.chance(0.5f) ? r.uni(0.2f, 1) : 0.f);
        break;
      case AmSteps:
        setMod(a, "rate", 1 / grid / float(1 << r.pick(3))); setMod(a, "count", float(r.range(3, 8))); setMod(a, "glide", r.chance(0.6f) ? 0.f : r.uni(0.1f, 0.6f));
        for (int k = 0; k < 8; ++k) setStep(a, k, r.uni(-1, 1));
        break;
      case AmChaos: setMod(a, "speed", r.logUni(std::max(0.05f, lo * 2), std::max(0.3f, hi * 2))); setMod(a, "chaos", r.uni(0, 1)); break;
      default: setMod(a, "amp", r.chance(0.3f) ? -r.uni(0.5f, 1) : r.uni(0.5f, 1)); setMod(a, "floor", r.uni(-54, -30)); setMod(a, "attack", r.logUni(0.003f, 0.1f)); setMod(a, "release", r.logUni(0.06f, 1)); break;
    }
    return m;
  }
  static void setStep(AtticModulator &m, int k, float v) { char id[8]; std::snprintf(id, sizeof id, "step_%d", k + 1); setMod(m, id, v); }
  void wireAll(int m, int i, const char *id, float depth) {   // (every unit's, or the one the module has)
    const int at = paramIdx(p.chain[size_t(i)].kind, id);
    if (m < 0 || at < 0) return;
    if (atticKind(p.chain[size_t(i)].kind).params[at].flags & ApfUnit) wireUnits(m, i, id, depth, 0.1f * std::fabs(depth));
    else wire(m, i, slotOf(p.chain[size_t(i)].kind, id), depth);
  }
  // A module's main value moved in steps, in time (a stage's !).
  void stepped(int i) {
    struct What { int kind; const char *id; float lo, hi; };
    static const What what[] = {
      {AkComb, "inharmonicity", 0.4f, 0.9f}, {AkBand, "transpose", 0.15f, 0.4f}, {AkPitch, "window", 0.3f, 0.7f}, {AkTime, "cutoff_", 0.25f, 0.6f}, {AkGain, "gain", 0.2f, 0.5f},
      {AkHole, "mix", 0.4f, 0.9f}, {AkClone, "selected_", 0.3f, 0.8f}, {AkPhase, "depth_a_", 0.4f, 0.9f}, {AkDist, "drive_", 0.4f, 0.9f}, {AkCrush, "rate_", 0.25f, 0.6f},
      {AkFilter, "pitch_", 0.2f, 0.5f}, {AkShift, "hz_", 0.12f, 0.4f}, {AkFreeze, "mix", 0.3f, 0.6f}, {AkRings, "brightness_", 0.4f, 0.8f}, {AkWarps, "algo_", 0.3f, 0.7f}, {AkXr, "mix_", 0.3f, 0.6f},
      {AkMelt, "freq_", 0.15f, 0.4f}, {AkMince, "freq_", 0.3f, 0.8f}, {AkVibra, "brightness_", 0.4f, 0.8f}, {Ak914, "transpose", 0.2f, 0.5f}, {AkGong, "drive_", 0.2f, 0.5f}};
    if (!spare(1)) return;
    for (const auto &w : what) {
      if (w.kind != p.chain[size_t(i)].kind) continue;
      const int m = mod(AmSteps);
      setMod(M(m), "rate", 1 / grid / float(1 + r.pick(2)));
      setMod(M(m), "count", float(r.range(3, 8)));
      const bool few = r.chance(0.5f);   // (a figure of a few values, or a scatter)
      for (int k = 0; k < 8; ++k) setStep(M(m), k, few ? float(r.range(-2, 2)) / 2 : r.uni(-1, 1));
      wireAll(m, i, w.id, r.uni(w.lo, w.hi));
      return;
    }
  }

  // ---- what a source is made of
  static bool oneOf(const char *name, std::initializer_list<const char *> list) { for (const char *x : list) if (std::strcmp(name, x) == 0) return true; return false; }
  static bool oneOf(int m, std::initializer_list<int> list) { for (int x : list) if (x == m) return true; return false; }
  // Unit u has what was asked: made of it, sounding on (`on`), and quick to speak (`quick`).
  static bool suits(const AtticProcessor &q, int u, const std::string &tag, bool on, bool quick) {
    if (q.kind == AkPlaits) {
      const int m = int(std::lround(get(q, "model_", u)));
      if (on && m >= 21) return false;
      if (tag == "metal") return oneOf(m, {2, 3, 4, 10, 20});
      if (tag == "bell") return oneOf(m, {2, 3, 4, 12, 20});
      if (tag == "drum") return m >= (on ? 19 : 20);
      if (tag == "noise") return oneOf(m, {16, 17, 18});
      if (tag == "voice") return oneOf(m, {11, 15});
      if (tag == "bass") return oneOf(m, {0, 1, 8, 9, 19});
      if (tag == "pluck") return oneOf(m, {2, 3, 4, 10, 19, 20});
      if (tag == "lead") return oneOf(m, {0, 1, 5, 8, 9, 13});
      if (tag == "pad") return oneOf(m, {5, 6, 12, 13, 14});
      if (tag == "chord") return oneOf(m, {6, 7, 14});
      if (tag == "torn") return oneOf(m, {5, 9, 16, 17, 18});
      return true;
    }
    const int m = int(std::lround(get(q, "patch_", u)));
    if (on && !atticVaultHolds(q.kind, m)) return false;
    if (quick && atticVaultRise(q.kind, m) > 0.15f) return false;
    if (tag.empty()) return true;
    const char *f = atticVaultFamily(q.kind, m);
    if (q.kind == AkSyncla) {
      if (tag == "metal") return oneOf(f, {"STRUCK METAL", "PLATES", "GONGS"});
      if (tag == "bell") return oneOf(f, {"BELLS", "CHIMES", "GLASS"});
      if (tag == "drum" || tag == "noise") return oneOf(f, {"STRUCK METAL", "PLATES"});
      if (tag == "voice") return oneOf(f, {"FRAMES", "LEADS"});
      if (tag == "bass") return oneOf(f, {"BASS"});
      if (tag == "pluck") return oneOf(f, {"KEYS", "GLASS", "STRUCK METAL"});
      if (tag == "lead") return oneOf(f, {"LEADS", "KEYS", "SEQUENCES"});
      if (tag == "pad") return oneOf(f, {"PADS", "FROZEN", "FRAMES"});
      if (tag == "chord") return oneOf(f, {"PADS", "KEYS"});
      return oneOf(f, {"FRAMES", "SEQUENCES", "PLATES"});
    }
    if (tag == "metal") return oneOf(f, {"PLATES", "BELLS"});
    if (tag == "bell") return oneOf(f, {"BELLS"});
    if (tag == "drum") return oneOf(f, {"PERCUSSION"});
    if (tag == "noise") return oneOf(f, {"TORN", "SWARMS", "PERCUSSION"});
    if (tag == "voice") return oneOf(f, {"VOICES"});
    if (tag == "bass") return oneOf(f, {"BASS"});
    if (tag == "pluck") return oneOf(f, {"PLUCKS", "KEYS"});
    if (tag == "lead") return oneOf(f, {"LEADS", "CHAINS", "OSTINATI"});
    if (tag == "pad") return oneOf(f, {"PADS", "DRONES"});
    if (tag == "chord") return oneOf(f, {"PADS", "KEYS"});
    return oneOf(f, {"TORN", "SWARMS"});
  }
  // GEN as a material: partials of a bell or a bar, noise and a low sine, a narrow wave, a stack of octaves and fifths ...
  AtticProcessor tones(const std::string &tag, int n) {
    const bool bell = tag == "bell", metal = tag == "metal", low = tag == "bass";
    if (bell || metal) n = std::max(n, r.range(5, 9));
    AtticProcessor g = gen(n, low ? 26 : 36, low ? 50 : 96, false);
    auto waves = [&](int lead, float other) {
      static const char *w[] = {"gain_sine", "gain_triangle", "gain_rectangle", "gain_noise"};
      for (int k = 0; k < 4; ++k) set(g, w[k], k == lead ? r.uni(-4, 0) : r.chance(other) ? r.uni(-30, -14) : -120.f);
    };
    if (bell || metal) {
      static const float partials[3][11] = {{0.56f, 0.563f, 0.92f, 0.927f, 1.19f, 1.7f, 2, 2.74f, 3, 3.76f, 4.07f},   // a bell's
                                            {1, 2.756f, 5.404f, 8.933f, 1.003f, 2.77f, 5.43f, 0.5f, 3.3f, 7.1f, 11},   // a bar's
                                            {1, 1.593f, 2.135f, 2.295f, 2.653f, 2.917f, 3.155f, 3.5f, 3.598f, 3.652f, 4.06f}};   // a skin's, or a plate's
      const int which = bell ? 0 : r.pick(3);
      const float base = fold(root + 12, 46, 67);
      for (int u = 0; u < n; ++u) {
        const float ratio = partials[which][u % 11];
        set(g, "freq_", base + 12 * std::log2(ratio) + r.uni(-0.05f, 0.05f), u);
        set(g, "gain_", r.uni(-11, -9) - 2.5f * std::max(0.f, ratio - 1), u);
      }
      waves(0, metal ? 0.3f : 0.1f);
      set(g, "morph_sine", r.chance(0.6f) ? 0.f : r.uni(0.1f, 0.4f));
    } else if (tag == "drum") {
      waves(3, 0);
      set(g, "gain_sine", r.uni(-8, 0));
      set(g, "morph_noise", r.uni(0, 0.8f));
      for (int u = 0; u < n; ++u) set(g, "freq_", u == 0 ? r.uni(32, 46) : r.uni(50, 110), u);
    } else if (tag == "noise") {
      waves(3, 0.2f);
      set(g, "morph_noise", r.uni(0, 1));
      for (int u = 0; u < n; ++u) set(g, "freq_", r.uni(44, 122), u);
    } else if (tag == "torn") { waves(0, 0.4f); set(g, "morph_sine", r.uni(0.5f, 1)); }
    else if (tag == "voice") { waves(2, 0.3f); set(g, "morph_rectangle", r.uni(0.6f, 0.95f)); }
    else if (tag == "bass" || tag == "lead" || tag == "pluck") waves(1 + r.pick(2), 0.4f);
    else if (tag == "pad" || tag == "chord") waves(r.pick(2), 0.4f);
    set(g, "global_gain", r.uni(-5, 0));
    return g;
  }

  // ---- how it is played
  // A unit that plays itself (PLAITS, SYNCLA, GENDYN): struck every `every` seconds.
  void struck(AtticProcessor &q, int u, float every, float chance) {
    set(q, "strike_", 1, u); set(q, "every_", every, u); set(q, "chance_", chance, u);
    if (atticIsVault(q.kind)) set(q, "length_", std::max(0.04f, every * r.uni(0.15f, 0.7f)), u);
    else set(q, "decay_", r.uni(0.15f, 0.65f), u);
  }
  // The units a modulator may open: they sound on, their keys down. What only ever dies away goes on striking, in time.
  std::vector<int> opened(int i) {
    auto &q = p.chain[size_t(i)];
    std::vector<int> out;
    for (int u : unitsOn(i)) {
      if (q.kind == AkPlaits || atticIsVault(q.kind)) {
        if (!suits(q, u, "", true, false)) { struck(q, u, grid * float(r.range(3, 8)), r.uni(0.6f, 1)); continue; }
        set(q, "strike_", 0, u);
      }
      out.push_back(u);
    }
    return out;
  }
  // Those units shut, and pk the one that opens them, each as loud beside the others as it was drawn.
  void gate(int i, int pk, const std::vector<int> &which) {
    auto &q = p.chain[size_t(i)];
    const auto &d = atticKind(q.kind).params[paramIdx(q.kind, "gain_")];
    float most = -200;
    for (int u : which) most = std::max(most, get(q, "gain_", u));
    setMod(M(pk), "amplitude", 1);   // (all the way: these gains are in dB, and seven tenths of the way up is a whisper)
    for (int u : which) {
      const float top = (q.kind == AkPlaits || atticIsVault(q.kind) ? 4.f : q.kind == AkPlay ? 2.f : -1.f) + std::max(-10.f, get(q, "gain_", u) - most) - 1.2f * std::log2(float(which.size()));
      wire(pk, i, slotOf(q.kind, "gain_", u), atticToNorm(d, top));
      set(q, "gain_", d.min, u);
    }
  }
  // A PEAK struck by `clock` where a row of `count` steps lets it: one shot a step, and some steps left out. Two modulators.
  int pattern(int clock, float rate, int count, float density, float time) {
    const int row = mod(AmSteps);
    setMod(M(row), "rate", rate); setMod(M(row), "count", float(count)); setMod(M(row), "polyadic", 1);
    const bool even = r.chance(0.5f);   // (spread as evenly as they go, or by chance)
    const int hits = std::clamp(int(std::lround(density * float(count))), 1, count), turn = r.pick(count);
    bool any = false;
    for (int k = 0; k < 8; ++k) {
      const bool on = even ? ((k + turn) * hits) % count < hits : r.chance(density);
      any = any || (on && k < count);
      setStep(M(row), k, on ? 0.5f : -1.f);
    }
    if (!any) setStep(M(row), 0, 0.5f);
    const int pk = peak(time, time, 1, r.chance(0.12f) ? r.range(2, 3) : 1, false);
    setMod(M(pk), "slant", r.uni(-1, -0.85f));
    setMod(M(pk), "ease", r.uni(-0.5f, 0.5f));
    wireMod(clock, pk, "trigger", 1);      // (half up, half down: an edge a step)
    wireMod(row, pk, "trigger", 1.5f);     // (on: a quarter and more, not enough by itself; off: enough to hold it down)
    return pk;
  }
  int ticks(float rate) { const int m = mod(AmLfo); setMod(M(m), "rate", rate); setMod(M(m), "wave", 2); return m; }
  void hits(int i) {
    auto &q = p.chain[size_t(i)];
    if (q.kind == AkPlaits || atticIsVault(q.kind)) { for (int u : unitsOn(i)) struck(q, u, r.logUni(0.4f, 2), r.uni(0.55f, 1)); return; }
    if (!spare(1)) return;
    const int pk = peak(0.03f, 0.9f, r.uni(0.5f, 0.95f), r.chance(0.7f) ? 1 : r.range(2, 3), true);
    setMod(M(pk), "delay", r.logUni(0.15f, 1.4f));
    gate(i, pk, unitsOn(i));
    if (spare(1)) wireMod(agitation(0.1f, 2), pk, "delay", r.uni(0.05f, 0.25f));
  }
  void beat(int i) {
    auto &q = p.chain[size_t(i)];
    const auto on = unitsOn(i);
    if (q.kind == AkPlaits || atticIsVault(q.kind)) {   // (each its own number of steps: they fall together and apart)
      static const int steps[] = {2, 3, 3, 4, 4, 5, 6, 7, 8};
      for (int u : on) struck(q, u, grid * float(std::max(steps[r.pick(9)], int(std::ceil(float(on.size()) / (7 * grid))))), r.chance(0.6f) ? 1.f : r.uni(0.7f, 1));
      return;
    }
    int rows = std::min(int(on.size()), r.range(1, 3));
    while (rows > 0 && !spare(1 + 2 * rows)) --rows;
    if (rows == 0) { hits(i); return; }
    const float rate = 1 / grid;
    const int clock = ticks(rate);
    for (int k = 0; k < rows; ++k) {
      std::vector<int> mine;
      for (size_t u = size_t(k); u < on.size(); u += size_t(rows)) mine.push_back(on[u]);
      gate(i, pattern(clock, rate, r.range(3, 8), r.uni(0.3f, 0.7f), grid * r.uni(0.6f, 3)), mine);
    }
  }
  // A figure of notes and a row of rests, of lengths of their own, so that it takes a while to come round. voices 2: two such, apart.
  void line(int i, int voices, const std::string &tag) {
    auto &q = p.chain[size_t(i)];
    const bool whole = q.kind == AkGen && (tag == "bell" || tag == "metal");   // (partials of one body: they move together)
    const auto on = opened(i);
    voices = whole ? 1 : std::min(voices, int(on.size()));
    while (voices > 1 && !spare(4 * voices)) --voices;
    if (voices < 1) return;   // (everything there strikes itself)
    if (!spare(4)) { if (spare(1)) gate(i, peak(0.08f, 0.6f, r.uni(0.5f, 0.9f), r.range(1, 3), true), on); return; }
    static const float ratio[] = {0.5f, 0.6666667f, 0.75f, 1.25f, 1.5f, 2};
    const char *pitch = pitchOf(q.kind);
    const auto &d = atticKind(q.kind).params[paramIdx(q.kind, pitch)];
    const float base = 1 / grid / (r.chance(0.35f) ? 2.f : 1.f);
    for (int v = 0; v < voices; ++v) {
      std::vector<int> mine;
      for (size_t u = size_t(v); u < on.size(); u += size_t(voices)) mine.push_back(on[u]);
      const float rate = std::clamp(v == 0 ? base : base * ratio[r.pick(6)], 0.6f, 12.f);
      if (!whole && q.kind != AkPlay)   // the voice's octave, and octaves and fifths on it
        for (size_t k = 0; k < mine.size(); ++k) {
          static const float stack[] = {0, 12, 7, -12, 19};
          const float n = fold(root + 12.f * float(v) + stack[k % 5], tag == "bass" ? 26.f : 36.f, tag == "bass" ? 50.f : 78.f);
          set(q, pitch, q.kind == AkGen ? n + r.uni(-0.06f, 0.06f) : std::round(n), mine[k]);
        }
      const int clock = ticks(rate), notes = mod(AmSteps), count = r.range(3, 8), span = r.range(3, tag == "bass" ? 5 : 9);
      float st[8], reach = 1;
      for (int k = 0, at = r.pick(3); k < 8; ++k) {
        st[k] = float(degree(at));
        if (q.kind == AkPlay) while (st[k] > 12) st[k] -= 12;
        reach = std::max(reach, std::fabs(st[k]));
        at = r.chance(0.3f) ? r.range(-1, span) : std::clamp(at + r.range(-2, 2), -2, span);
      }
      setMod(M(notes), "rate", rate); setMod(M(notes), "count", float(count)); setMod(M(notes), "polyadic", 1);
      for (int k = 0; k < 8; ++k) setStep(M(notes), k, st[k] / reach);
      for (int u : mine) wire(notes, i, slotOf(q.kind, pitch, u), 2 * reach / (d.max - d.min));   // (to the semitone)
      gate(i, pattern(clock, rate, r.range(3, 8), r.uni(0.5f, 0.95f), r.uni(0.5f, 1.8f) / rate), mine);
    }
  }
  void phrase(int i) {   // a run, then nothing
    if (!spare(1)) { hits(i); return; }
    const int pk = peak(0.8f, 3.5f, r.uni(0.92f, 1), r.range(4, 14), true);
    setMod(M(pk), "delay", r.uni(0, 1.2f));
    gate(i, pk, opened(i));
    if (spare(1)) { const int w = agitation(0.1f, 0.8f); wireMod(w, pk, "repeats", r.uni(0.3f, 0.9f)); wireMod(w, pk, "time", r.uni(0.05f, 0.25f)); }
    scattered(i, 0.03f, 0.15f);
  }
  void swell(int i) {   // it grows, and is cut
    if (!spare(1)) { hits(i); return; }
    const int pk = peak(0.35f, 2.4f, r.uni(0.92f, 1), 1, true);
    setMod(M(pk), "slant", r.uni(0.5f, 1)); setMod(M(pk), "ease", r.uni(-0.7f, 0.1f)); setMod(M(pk), "delay", r.uni(0.1f, 1.2f));
    gate(i, pk, opened(i));
    if (spare(1)) wireMod(agitation(0.1f, 0.8f), pk, "time", r.uni(0.05f, 0.25f));
  }
  void burst(int i) {   // ratchets
    if (!spare(1)) { hits(i); return; }
    const int pk = peak(0.12f, 0.8f, r.uni(0.75f, 1), r.range(4, 16), true);
    setMod(M(pk), "delay", r.uni(0.2f, 1.2f));
    gate(i, pk, opened(i));
    if (spare(1)) { const int w = agitation(0.2f, 2); wireMod(w, pk, "repeats", r.uni(0.3f, 1)); wireMod(w, pk, "delay", r.uni(0.03f, 0.15f)); }
    scattered(i, 0.03f, 0.12f);
  }
  void grain(int i) {   // short ones, many, each somewhere else
    if (!spare(1)) { hits(i); return; }
    const int pk = peak(0.012f, 0.1f, r.uni(0.1f, 0.45f), 1, true);
    setMod(M(pk), "slant", r.uni(-0.9f, 0.2f)); setMod(M(pk), "ease", r.uni(0, 0.6f));
    gate(i, pk, opened(i));
    if (spare(1)) { const int w = agitation(0.5f, 5); setMod(M(w), "jitter", 1); wireMod(w, pk, "delay", r.uni(0.04f, 0.15f)); }
    if (spare(1)) { const int w = agitation(0.05f, 0.4f); setMod(M(w), "ease", -0.98f); wireMod(w, pk, "chance", r.uni(0.3f, 0.7f)); }   // (thick and thin, a stretch at a time)
    scattered(i, 0.08f, 0.35f);
  }
  void chop(int i) {   // held, and cut in time
    const auto on = opened(i);
    if (on.empty()) return;
    if (!spare(3)) { if (spare(1)) gate(i, peak(0.1f, 0.5f, r.uni(0.6f, 0.9f), r.range(1, 4), true), on); return; }
    const float rate = 1 / grid;
    const int pk = pattern(ticks(rate), rate, r.range(5, 8), r.uni(0.4f, 0.8f), grid * r.uni(0.7f, 1.4f));
    setMod(M(pk), "slant", -0.95f); setMod(M(pk), "ease", r.uni(0.5f, 0.95f));   // (up at once, and up till it is over)
    gate(i, pk, on);
  }
  void held(int i) {
    const auto on = opened(i);
    if (!spare(1)) return;
    const int a = mover(0.05f, 1.5f);
    for (int u : on) wire(a, i, slotOf(p.chain[size_t(i)].kind, "gain_", u), r.uni(0.1f, 0.4f));
  }
  // The notes thrown about: held, then somewhere else at once (never a slide). PLAY: where it reads from.
  void scattered(int i, float lo, float hi) {
    if (!spare(1)) return;
    const int a = agitation(4, 16);
    setMod(M(a), "ease", -0.98f); setMod(M(a), "slant", 0); setMod(M(a), "jitter", r.uni(0.3f, 1));
    const int kind = p.chain[size_t(i)].kind;
    wireUnits(a, i, kind == AkPlay ? "start_" : pitchOf(kind), r.uni(lo, hi));
  }
  // The source's own colour, moving.
  void alive(int i) {
    const int kind = p.chain[size_t(i)].kind;
    if (kind == AkGen) {
      static const char *w[4][2] = {{"gain_sine", "morph_sine"}, {"gain_triangle", "morph_triangle"}, {"gain_rectangle", "morph_rectangle"}, {"gain_noise", "morph_noise"}};
      const int m = mover(0.05f, 3);
      for (const auto &x : w) if (get(p.chain[size_t(i)], x[0]) > -60) wireAll(m, i, x[1], r.uni(0.2f, 0.8f));
      return;
    }
    if (kind == AkPlay) {
      if (r.chance(0.6f)) wireAll(mover(0.05f, 2), i, "region_position", r.uni(0.1f, 0.5f));
      if (r.chance(0.3f)) wireAll(mover(0.05f, 1), i, "region_duration", r.uni(0.1f, 0.3f));
      return;
    }
    const char *first = kind == AkPlaits ? "timbre_" : kind == AkGendyn ? "steps_" : "fm_", *second = kind == AkPlaits ? "morph_" : kind == AkGendyn && r.chance(0.3f) ? "tear_" : "decay_";
    if (r.chance(0.8f)) wireAll(mover(0.05f, 3), i, first, r.uni(0.2f, 0.6f));
    if (r.chance(0.4f)) wireAll(mover(0.05f, 2), i, second, r.uni(0.1f, 0.35f));
  }
  // An instrument (-1: any of them), how it is played and what it is made of; added to the chain.
  int sound(int kind, const std::string &manner, const std::string &tag) {
    static const int any[] = {AkGen, AkGen, AkGen, AkPlaits, AkPlaits, AkPlaits, AkSyncla, AkSyncla, AkSyncla, AkGendyn, AkGendyn, AkGendyn, AkPlay, AkPlay};
    if (kind < 0) kind = any[r.pick(atticSoundsAvailable() ? 14 : 12)];
    const bool alone = manner == "hit" || manner == "beat", on = !alone, quick = on && manner != "swell" && manner != "phrase" && manner != "held";
    const bool few = kind == AkPlaits || atticIsVault(kind);   // (a unit: a whole instrument)
    const int n = manner == "line" ? r.range(1, few ? 2 : 3) : manner == "weave" ? r.range(2, few ? 3 : 4) : manner == "grain" ? (few ? r.range(3, 4) : r.range(6, 11))
                : manner == "beat" ? r.range(2, few ? 4 : 5) : manner == "held" ? (few ? r.range(2, 4) : r.range(3, 7)) : r.range(1, 4);
    AtticProcessor q = atticDefaultProcessor(kind);
    if (kind == AkGen) q = tones(tag, n);
    else if (kind == AkPlay) {
      q = play(std::min(n, 7));
      if (manner == "grain") set(q, "region_duration", r.logUni(0.01f, 0.1f));
    } else {
      for (int u = 0; u < atticKind(kind).units; ++u) set(q, "active_", 0, u);
      for (int u = 0; u < n; ++u) {
        for (int tries = 0; tries < 80; ++tries) {
          if (kind == AkPlaits) plaitsUnit(q, u, n); else vaultUnit(q, u, n);
          if (suits(q, u, tag, on, quick)) break;
        }
        const float note = get(q, "pitch_", u);   // (in the patch's scale)
        if (kind != AkPlaits || get(q, "model_", u) < 20.5f) set(q, "pitch_", fold(root + float(degree(r.range(-3, 8))), note - 6, note + 6.5f), u);
        set(q, "active_", 1, u);
      }
      set(q, "global_gain", r.uni(-4, 0));
      float most = -40;   // (the loudest as loud as what a modulator opens, the rest as far below it as they were drawn)
      for (int u = 0; u < n; ++u) most = std::max(most, get(q, "gain_", u));
      for (int u = 0; u < n; ++u) set(q, "gain_", get(q, "gain_", u) + 3 - most, u);
    }
    const int i = add(q);
    if (manner == "beat") beat(i);
    else if (manner == "line") line(i, 1, tag);
    else if (manner == "weave") line(i, 2, tag);
    else if (manner == "phrase") phrase(i);
    else if (manner == "swell") swell(i);
    else if (manner == "burst") burst(i);
    else if (manner == "grain") grain(i);
    else if (manner == "chop") chop(i);
    else if (manner == "held") held(i);
    else hits(i);
    alive(i);
    return i;
  }
  // Something for a module to work on, for the recipes that are one module's: any instrument, played, held only now and then.
  int played() {
    static const char *manners[] = {"hit", "hit", "beat", "beat", "line", "line", "weave", "phrase", "swell", "burst", "grain", "chop", "chop", "held"};
    clock();
    root = float(r.range(34, 60));
    return softer(sound(-1, manners[r.pick(14)], ""));
  }
  int softer(int i) { auto &q = p.chain[size_t(i)]; set(q, "global_gain", get(q, "global_gain") - (recipe == ArRings || recipe == ArRingsSample || recipe == ArVibra || recipe == ArVibraSample ? 8 : recipe == ArFreeze || recipe == ArFreezeSample || recipe == Ar914Chase ? 0 : 3)); return i; }   // (the older recipes' modules expect less, resonators least)

  // ---- what it goes through
  int effect(int kind, const std::string &way) {
    const auto is = [&](const char *w) { return way == w; };
    int i = -1;
    switch (kind) {
      case AkComb:
        i = add(comb(r.range(2, 6), is("low") ? 22 : 38, is("low") ? 50 : 94));
        if (is("short")) { auto &q = p.chain[size_t(i)]; set(q, "decay_scale", r.uni(0.08f, 0.3f)); set(q, "drywet", r.uni(0.5f, 0.85f)); }
        wireAll(mover(0.03f, 1), i, r.chance(0.5f) ? "inharmonicity" : "damping", r.uni(0.2f, 0.7f));
        break;
      case AkBand: i = add(band(r.range(2, 7))); wireAll(mover(0.05f, 2), i, "gain_", r.uni(0.2f, 0.6f)); break;
      case AkPitch: i = add(pitch(r.range(1, 4), r.uni(0.35f, 0.7f))); wireAll(mover(0.03f, 0.6f), i, "window", r.uni(0.1f, 0.4f)); break;
      case AkTime: {
        const bool close = is("short");
        const int n = close ? r.range(1, 3) : r.range(2, 6);
        AtticProcessor q = time(n, close ? r.uni(0.35f, 0.6f) : r.uni(0.25f, 0.5f));
        set(q, "delay_scale", 1);
        for (int u = 0; u < n; ++u) set(q, "delay_", close ? r.logUni(0.006f, 0.09f) : std::min(1.5f, grid * float(r.range(1, 9))), u);
        i = add(q);
        wireAll(mover(0.05f, 1), i, r.chance(0.5f) ? "cutoff_" : "gain_", r.uni(0.15f, 0.5f));
        break;
      }
      case AkGain: i = add(gain(r.uni(-24, -8))); wireAll(mover(0.05f, 0.8f), i, "muffle", r.uni(0.3f, 0.8f)); break;
      case AkHole: {
        static const char *algorithms[] = {"shores", "mecca", "cactus", "thermal", "mirage", "sky"};
        int alg = -1;
        for (int k = 0; k < 6; ++k) if (is(algorithms[k])) alg = k;
        i = add(hole(alg, r.uni(0.35f, 0.65f)));
        set(p.chain[size_t(i)], "regen", std::min(get(p.chain[size_t(i)], "regen"), 0.7f));
        if (r.chance(0.4f)) wireAll(mover(0.05f, 1), i, "gain_", r.uni(0.2f, 0.6f));
        break;
      }
      case AkClone: {
        i = add(clone());
        set(p.chain[size_t(i)], "tempo", std::round(std::clamp(60 / (grid * 4), 60.f, 200.f)));   // (a beat of four of the patch's steps)
        if (r.chance(0.5f)) wireAll(mover(0.05f, 1), i, r.chance(0.5f) ? "pan_" : "selected_", r.uni(0.2f, 0.6f));
        break;
      }
      case AkPhase: i = add(phase()); wireAll(mover(0.03f, 1), i, "depth_a_", r.uni(0.1f, 0.5f)); break;
      case AkDist: i = add(dist()); wireAll(mover(0.05f, 2), i, r.chance(0.5f) ? "drive_" : "pitch_", r.uni(0.05f, 0.25f)); break;
      case AkCrush: i = add(crush()); wireAll(mover(0.05f, 2), i, r.chance(0.6f) ? "rate_" : "bits_", r.uni(0.08f, 0.3f)); break;
      case AkFilter: i = add(filter()); wireAll(mover(0.05f, 2), i, "pitch_", r.uni(0.08f, 0.35f)); break;
      case AkShift: i = add(shift()); if (spare(1)) wireAll(agitation(0.02f, 0.5f), i, "hz_", r.uni(0.03f, 0.15f)); break;
      case AkFreeze: {   // (freeze.full: what is held; else what comes in stays in front of it)
        AtticProcessor q = freeze();
        if (!is("full")) { set(q, "mix", r.uni(0.25f, 0.55f)); for (int u = 0; u < atticKind(AkFreeze).units; ++u) set(q, "smear_", std::min(get(q, "smear_", u), r.logUni(0.3f, 4)), u); }
        i = add(q);
        if (spare(1)) wireUnits(peak(0.3f, 3, r.uni(0.4f, 0.9f), r.range(1, 3), true), i, "freeze_", 1);   // moments caught
        break;
      }
      case AkRings: {
        i = add(rings());
        auto &q = p.chain[size_t(i)];
        if (get(q, "modes") > 24) set(q, "modes", r.chance(0.5f) ? 16.f : 24.f);   // (room for the rest of the chain)
        if (is("short")) for (int u : unitsOn(i)) set(q, "damping_", r.uni(0.2f, 0.5f), u);
        wireAll(mover(0.05f, 2), i, "brightness_", r.uni(0.15f, 0.5f));
        break;
      }
      case AkWarps: i = add(warps()); wireAll(mover(0.05f, 2), i, r.chance(0.6f) ? "algo_" : "timbre_", r.uni(0.15f, 0.5f)); break;
      case AkXr: {
        static const char *characters[] = {"slap", "echo", "cloud", "looper", "oil"};
        int character = r.pick(2);
        for (int k = 0; k < 5; ++k) if (is(characters[k])) character = k;
        i = add(xr(1, character));
        if (r.chance(0.4f)) wireAll(mover(0.03f, 0.5f), i, "mix_", r.uni(0.1f, 0.3f));
        break;
      }
      case AkMelt: i = add(melt()); set(p.chain[size_t(i)], "mix", r.uni(0.35f, 0.75f)); wireAll(mover(0.03f, 1), i, "freq_", r.uni(0.05f, 0.3f)); break;
      case AkMince: i = add(mince()); set(p.chain[size_t(i)], "mix", r.uni(0.45f, 0.95f)); if (spare(3)) minceWork(i); break;
      case AkVibra:
        i = add(vibra());
        if (is("short")) for (int u : unitsOn(i)) set(p.chain[size_t(i)], "decay_", r.logUni(0.06f, 0.5f), u);
        wireAll(mover(0.05f, 2), i, "brightness_", r.uni(0.15f, 0.5f));
        break;
      case Ak914: i = add(bank()); wireAll(mover(0.05f, 3), i, "gain_", r.uni(0.15f, 0.5f)); break;
      case AkGong: i = add(gong()); if (spare(2)) gongWork(i); break;
      default: break;
    }
    return i;
  }
  int chase() {   // 914, its bands opened one after another
    AtticProcessor q = bank(true);
    set(q, "spread", 0); set(q, "mix", 1);
    const int b = add(q);
    if (spare(1)) wireUnits(peak(0.06f, 0.9f, r.uni(0.5f, 0.95f), r.range(1, 5), true), b, "gain_", r.uni(0.85f, 1));
    else for (int u : unitsOn(b)) set(p.chain[size_t(b)], "gain_", 0, u);
    return b;
  }
  int place() {   // a space at the end
    const float x = r.uni(0, 1);
    const int i = x < 0.3f ? effect(AkHole, "") : x < 0.48f ? effect(AkXr, r.chance(0.75f) ? "echo" : "slap") : x < 0.68f ? effect(AkTime, "")
                : x < 0.8f ? effect(AkMelt, "") : x < 0.9f ? effect(AkPitch, "") : effect(AkXr, "cloud");
    auto &q = p.chain[size_t(i)];
    if (q.kind == AkXr) set(q, "mix", r.uni(0.4f, 0.8f)); else set(q, "mix", std::min(get(q, "mix"), r.uni(0.25f, 0.5f)));
    return i;
  }
  static int stageKind(const std::string &name) {   // -1: none such. (`any`, `chase` and `room` are not modules)
    static const struct { const char *name; int kind; } of[] = {
      {"gen", AkGen}, {"plaits", AkPlaits}, {"syncla", AkSyncla}, {"gendyn", AkGendyn}, {"play", AkPlay}, {"comb", AkComb}, {"band", AkBand}, {"pitch", AkPitch}, {"time", AkTime},
      {"gain", AkGain}, {"hole", AkHole}, {"clone", AkClone}, {"phase", AkPhase}, {"dist", AkDist}, {"crush", AkCrush}, {"filter", AkFilter}, {"shift", AkShift}, {"freeze", AkFreeze},
      {"rings", AkRings}, {"warps", AkWarps}, {"xr", AkXr}, {"melt", AkMelt}, {"mince", AkMince}, {"vibra", AkVibra}, {"914", Ak914}, {"gong", AkGong}};
    for (const auto &x : of) if (name == x.name) return x.kind;
    return -1;
  }
  void stage(std::string word) {   // `gen.beat:metal`, `filter!`, `hole.sky`
    bool steps = false;
    if (!word.empty() && word.back() == '!') { steps = true; word.pop_back(); }
    std::string tag, way;
    if (const auto c = word.find(':'); c != std::string::npos) { tag = word.substr(c + 1); word.resize(c); }
    if (const auto d = word.find('.'); d != std::string::npos) { way = word.substr(d + 1); word.resize(d); }
    const int kind = stageKind(word);
    int i = -1;
    if (word == "any" || (kind >= 0 && atticIsSource(kind))) { sound(word == "any" ? -1 : kind, way.empty() ? "hit" : way, tag); return; }
    if (word == "room") place();
    else if (word == "chase") i = chase();
    else i = effect(kind, way);
    if (steps && i >= 0) stepped(i);
  }
  void fromBook(const char *score) {
    clock();
    root = float(r.range(34, 60));
    std::string word;
    for (const char *c = score;; ++c) {
      if (*c && *c != ' ') { word += *c; continue; }
      const bool maybe = !word.empty() && word[0] == '?';
      if (maybe) word.erase(0, 1);
      if (!word.empty() && !(maybe && r.chance(0.5f))) {
        std::vector<std::string> one(1);
        for (char x : word) { if (x == '|') one.emplace_back(); else one.back() += x; }
        stage(one[size_t(r.pick(int(one.size())))]);
      }
      word.clear();
      if (!*c) break;
    }
    p.outputGain = 0;
  }

  // ---- the recipes ----
  void swarm() {   // GEN alone, many oscillators, polyadic agitations everywhere
    root = r.uni(40, 76);
    const int n = r.range(5, 16);
    const int g = add(gen(n, 30, 110, false));
    const int a1 = agitation(0.05f, 6);
    wireUnits(a1, g, "gain_", r.uni(0.4f, 1), 0.2f);
    const int a2 = agitation(0.02f, 0.5f);
    wireUnits(a2, g, "freq_", r.uni(0.003f, 0.03f));
    if (r.chance(0.6f)) { const int a3 = agitation(0.05f, 1); wire(a3, g, slotOf(AkGen, "morph_triangle"), r.uni(0.3f, 1)); wire(a3, g, slotOf(AkGen, "morph_rectangle"), r.uni(0.3f, 1)); wire(a3, g, slotOf(AkGen, "gain_noise"), r.uni(0.2f, 0.8f)); }
    if (r.chance(0.5f)) { const int a4 = agitation(0.03f, 0.4f); wireUnits(a4, g, "spread_", r.uni(0.4f, 1)); }
    if (r.chance(0.35f)) { const int grit = agitation(20, 200, 0); setMod(M(grit), "jitter", r.uni(0.3f, 1)); wire(grit, g, slotOf(AkGen, "global_gain"), r.uni(0.3f, 1)); }
    if (r.chance(0.35f)) {   // pulsing swarm: peaks open every gain
      auto &G = p.chain[size_t(g)];
      for (int u = 0; u < n; ++u) set(G, "gain_", -120, u);
      const int pk = peak(0.05f, 1.5f, r.uni(0.3f, 1), r.range(1, 4), true);
      wireUnits(pk, g, "gain_", 1);
      const int wob = agitation(0.1f, 2);
      wireMod(wob, pk, "time", r.uni(0.2f, 0.7f));
    }
    p.outputGain = 0;
  }
  void cascade() {   // GEN > GEN (> GEN) following and ducking, then resonance or a mask
    root = r.uni(36, 64);
    const int n1 = r.range(2, 8);
    const int g1 = add(gen(n1, 30, 100, false));
    const int a = agitation(0.05f, 1.5f);
    wireUnits(a, g1, "gain_", r.uni(0.4f, 1));
    const int stages = r.range(1, 3);
    for (int s = 0; s < stages; ++s) {
      const int f = add(follower(r.range(2, 10), 40, 115));
      const int b = agitation(0.02f, 0.6f);
      wireUnits(b, f, "freq_", r.uni(0.005f, 0.03f));
      if (r.chance(0.5f)) wire(b, f, slotOf(AkGen, "envelope_follow"), r.uni(0.2f, 0.6f));
    }
    if (r.chance(0.6f)) {
      const int c = add(comb(r.range(3, 9), 30, 100));
      const int d = agitation(0.02f, 0.3f);
      wire(d, c, slotOf(AkComb, "damping"), r.uni(0.2f, 0.6f));
      wire(d, c, slotOf(AkComb, "inharmonicity"), r.uni(0.2f, 0.8f));
    } else mask(r.range(2, 6));
    p.outputGain = -3;
  }
  void strike() {   // an impulse train (or a gated GEN) at a distance, striking resonators
    root = r.uni(40, 80);
    AtticProcessor g = gen(r.range(1, 6), 24, 72, false);
    set(g, "ratio", r.logUni(0.05f, 0.4f));                      // sub-audio: pulses
    set(g, "gain_rectangle", r.uni(-6, 0));
    set(g, "morph_rectangle", r.uni(0.85f, 1));                  // narrow: clicks
    set(g, "gain_sine", -120); set(g, "gain_triangle", -120);
    set(g, "gain_noise", r.chance(0.4f) ? r.uni(-24, -10) : -120.f);
    const int gi = add(g);
    const int ag = agitation(0.05f, 1);
    wire(ag, gi, slotOf(AkGen, "ratio"), r.uni(0.05f, 0.25f));
    if (r.chance(0.5f)) { const int grit = agitation(20, 200, r.uni(0, 1)); setMod(M(grit), "jitter", 1); wire(grit, gi, slotOf(AkGen, "global_gain"), 1); }
    const int k = add(gain(r.uni(-40, -10)));
    const int dist = agitation(0.03f, 0.3f);
    wire(dist, k, slotOf(AkGain, "muffle"), r.uni(0.3f, 0.7f));
    wire(dist, k, slotOf(AkGain, "gain"), r.uni(-0.2f, 0.2f));
    const int c = add(comb(r.range(4, 9), 50, 110));
    const int warp = agitation(0.02f, 0.2f, 0);
    wire(warp, c, slotOf(AkComb, "inharmonicity"), r.uni(0.4f, 1));
    wire(warp, c, slotOf(AkComb, "decay_scale"), r.uni(0.05f, 0.2f));
    if (r.chance(0.4f)) add(comb(r.range(3, 9), 20, 45));
    if (r.chance(0.5f)) space(r.range(2, 5), r.uni(0.15f, 0.35f));
    p.outputGain = -3;
  }
  void cloud() {   // a few voices through granular pitch clouds and tape
    root = r.uni(48, 76);
    const int n = r.range(2, 5);
    const int g = add(gen(n, 40, 100, false));
    const int a = agitation(0.05f, 0.8f);
    wireUnits(a, g, "gain_", r.uni(0.3f, 0.8f));
    if (r.chance(0.5f)) {   // phrases: a peak opens the voices
      auto &G = p.chain[size_t(g)];
      for (int u = 0; u < n; ++u) set(G, "gain_", -120, u);
      const int pk = peak(1, 6, r.uni(0.5f, 1), 1, true);
      wireUnits(pk, g, "gain_", 1);
    }
    const int q = add(pitch(r.range(2, 4), r.uni(0.6f, 1)));
    const int w = agitation(0.03f, 0.3f);
    wire(w, q, slotOf(AkPitch, "window"), r.uni(0.1f, 0.4f));
    wireUnits(w, q, "delay_", r.uni(0.1f, 0.4f));
    space(r.range(2, 8), r.uni(0.2f, 0.5f));
    if (r.chance(0.4f)) mask(r.range(1, 4));
    p.outputGain = -3;
  }
  void sequence() {   // peaks with chance and repeats playing gated oscillators, a tape behind
    root = r.uni(44, 84);
    const int n = r.range(1, 6);
    AtticProcessor G = gen(n, 40, 110, true);
    set(G, "global_gain", r.uni(-8, 0));
    const int g = add(G);
    const int pk = peak(0.1f, 1.2f, r.uni(0.25f, 0.9f), r.range(1, 8), true);
    setMod(M(pk), "delay", r.chance(0.5f) ? r.uni(0, 0.5f) : 0);
    wireUnits(pk, g, "gain_", r.uni(0.8f, 1));
    if (r.chance(0.6f)) wireUnits(pk, g, "freq_", r.uni(-0.04f, 0.04f));   // chirps
    const int timbre = agitation(0.3f, 3);
    wire(timbre, g, slotOf(AkGen, "morph_rectangle"), r.uni(0.3f, 0.7f));
    wire(timbre, g, slotOf(AkGen, "morph_triangle"), r.uni(0.3f, 0.7f));
    const int wander = agitation(0.03f, 0.3f);
    wireMod(wander, pk, "time", r.uni(0.2f, 0.7f));
    if (r.chance(0.5f)) wireMod(wander, pk, "repeats", r.uni(0.3f, 1));
    if (r.chance(0.5f)) wireMod(wander, pk, "delay", r.uni(0.05f, 0.3f));
    space(r.range(2, 6), r.uni(0.2f, 0.4f));
    p.outputGain = 0;
  }
  void tape() {   // a sparse source in tape spaces (the rest is TIME's)
    root = r.uni(40, 80);
    AtticProcessor sound = play(r.range(1, 3));
    if (r.chance(0.5f) && !sound.source.empty()) add(sound);
    else {
      const int g = add(gen(r.range(1, 4), 40, 100, true));
      const int pk = peak(0.05f, 0.6f, r.uni(0.2f, 0.6f), r.range(1, 3), true);
      wireUnits(pk, g, "gain_", 1);
    }
    const int t = add(time(r.range(4, 16), r.uni(0.4f, 0.8f)));
    const int a = agitation(0.02f, 0.3f);
    wire(a, t, slotOf(AkTime, "delay_scale"), r.uni(0.02f, 0.1f));   // drifting tape: doppler
    if (r.chance(0.5f)) wire(a, t, slotOf(AkTime, "transport_speed"), r.uni(0.1f, 0.3f));
    if (r.chance(0.6f)) mask(r.range(2, 6));
    p.outputGain = -3;
  }
  void holeRecipe() {   // a sparse source, or a sound, through HOLE (and sometimes a mask after it)
    root = r.uni(40, 80);
    AtticProcessor sound = play(r.range(1, 3));
    if (r.chance(0.4f) && !sound.source.empty()) add(sound);
    else {
      const int g = add(gen(r.range(1, 4), 40, 100, true));
      const int pk = peak(0.05f, 0.8f, r.uni(0.2f, 0.7f), r.range(1, 4), true);
      wireUnits(pk, g, "gain_", 1);
      if (r.chance(0.5f)) { const int w = agitation(0.03f, 0.3f); wireMod(w, pk, "time", r.uni(0.2f, 0.6f)); }
    }
    const int dz = add(hole(-1, r.uni(0.4f, 0.8f)));
    if (r.chance(0.5f)) {   // tape drift (CACTUS: in its speeds, a time change would jump its play head)
      const int a = agitation(0.02f, 0.2f);
      wireUnits(a, dz, get(p.chain[size_t(dz)], "algorithm") == 2 ? "speed_" : "delay_", r.uni(0.01f, 0.05f));
    }
    if (r.chance(0.3f)) mask(r.range(2, 5));
    p.outputGain = -3;
  }
  // HOLE's own recipes (build 175): what goes in decides what the algorithms do with it.
  // the lines' drift: CACTUS and MIRAGE in their speeds (a time change jumps their heads), the rest in their times
  void holeDrift(int h, float lo, float hi) {
    const int a = agitation(0.01f, 0.25f);
    const int alg = int(get(p.chain[size_t(h)], "algorithm"));
    wireUnits(a, h, alg == 2 || alg == 4 ? "speed_" : "delay_", r.uni(lo, hi), hi * 0.5f);
  }
  void holeDrone() {   // a held chord or cluster into the pitched and smeared algorithms: SKY VALLEY, MIRAGE, MECCA, CACTUS
    root = r.uni(36, 64);
    const int g = add(gen(r.range(2, 7), 30, 90, false));
    const int a = agitation(0.02f, 0.4f);
    wireUnits(a, g, "gain_", r.uni(0.3f, 0.8f), 0.2f);
    if (r.chance(0.5f)) { const int b = agitation(0.01f, 0.1f); wireUnits(b, g, "freq_", r.uni(0.002f, 0.01f)); }
    static const int algs[] = {5, 5, 4, 4, 1, 2};
    const int h = add(hole(algs[r.pick(int(std::size(algs)))], r.uni(0.6f, 0.95f)));
    set(p.chain[size_t(h)], "regen", std::max(get(p.chain[size_t(h)], "regen"), r.uni(0.4f, 0.75f)));
    if (r.chance(0.7f)) holeDrift(h, 0.01f, 0.06f);
    if (r.chance(0.4f)) {   // the grains or heads breathing
      const int c = agitation(0.02f, 0.3f);
      const auto &q = p.chain[size_t(h)];
      const int alg = int(get(q, "algorithm"));
      if (alg == 5) wire(c, h, slotOf(AkHole, "scatter"), r.uni(0.2f, 0.7f));
      else if (alg == 4) wire(c, h, slotOf(AkHole, "window"), r.uni(0.2f, 0.7f));
      else wire(c, h, slotOf(AkHole, "diffuse_mix"), r.uni(0.2f, 0.6f));
    }
    if (r.chance(0.3f)) mask(r.range(2, 6));
    p.outputGain = -4;
  }
  void holeHits() {   // strikes (gated GEN or a struck COMB) into the rhythmic algorithms: THERMAL, SHORES, CACTUS
    root = r.uni(40, 84);
    const int g = add(gen(r.range(1, 4), 36, 96, true));
    const int pk = peak(0.01f, 0.25f, r.uni(0.3f, 0.9f), r.range(1, 3), true);
    wireUnits(pk, g, "gain_", 1);
    if (r.chance(0.5f)) { const int w = agitation(0.05f, 0.6f); wireMod(w, pk, "time", r.uni(0.2f, 0.7f)); }
    if (r.chance(0.4f)) add(comb(r.range(2, 6), 36, 90));
    static const int algs[] = {3, 3, 0, 0, 2, 1};
    const int h = add(hole(algs[r.pick(int(std::size(algs)))], r.uni(0.4f, 0.75f)));
    if (r.chance(0.5f)) {   // the lines in and out (polyadic: each its own)
      const int l = agitation(0.05f, 0.8f);
      wireUnits(l, h, "gain_", r.uni(0.3f, 0.8f), 0.2f);
    }
    if (r.chance(0.3f)) holeDrift(h, 0.005f, 0.03f);
    p.outputGain = -3;
  }
  void holePair() {   // one HOLE into another of a different algorithm
    root = r.uni(40, 80);
    if (r.chance(0.5f)) {
      const int g = add(gen(r.range(1, 4), 40, 100, true));
      const int pk = peak(0.03f, 0.6f, r.uni(0.2f, 0.7f), r.range(1, 4), true);
      wireUnits(pk, g, "gain_", 1);
    } else {
      const int g = add(gen(r.range(2, 5), 30, 96, false));
      const int a = agitation(0.05f, 1.5f);
      wireUnits(a, g, "gain_", r.uni(0.5f, 1), 0.2f);
    }
    const int a1 = r.pick(6);
    int a2 = r.pick(5); if (a2 >= a1) ++a2;
    const int h1 = add(hole(a1, r.uni(0.4f, 0.7f)));
    const int h2 = add(hole(a2, r.uni(0.3f, 0.6f)));
    for (int h : {h1, h2}) set(p.chain[size_t(h)], "regen", std::min(get(p.chain[size_t(h)], "regen"), 0.6f));
    if (r.chance(0.5f)) holeDrift(r.chance(0.5f) ? h1 : h2, 0.01f, 0.05f);
    p.outputGain = -4;
  }
  void holeSample() {   // a sound from the card, playheads over it, into HOLE (and a resonance or a mask now and then)
    root = r.uni(36, 72);
    const int q = add(play(r.range(1, 6)));
    if (r.chance(0.5f)) { const int a = agitation(0.03f, 0.4f); wireUnits(a, q, "start_", r.uni(0.02f, 0.15f)); }
    const int h = add(hole(-1, r.uni(0.4f, 0.85f)));
    if (r.chance(0.4f)) holeDrift(h, 0.01f, 0.05f);
    if (r.chance(0.25f)) add(comb(r.range(2, 6), 36, 90)); else if (r.chance(0.25f)) mask(r.range(2, 6));
    p.outputGain = -6;
  }
  // CLONE's recipes: Replicant wants rhythm and transients in; its repeaters cut and answer them.
  void cloneRecipe() {   // pulses, a struck resonance, or a moving chord into CLONE; a space after it now and then
    root = r.uni(36, 80);
    const int kind = r.pick(3);
    if (kind == 0) {
      const int g = add(gen(r.range(1, 4), 36, 96, true));
      const int pk = peak(0.01f, 0.3f, r.uni(0.3f, 0.9f), r.range(1, 3), true);
      wireUnits(pk, g, "gain_", 1);
      if (r.chance(0.4f)) add(comb(r.range(2, 6), 36, 90));
    } else if (kind == 1) {
      const int g = add(gen(r.range(2, 6), 30, 96, false));
      const int a = agitation(0.1f, 2.f);
      wireUnits(a, g, "gain_", r.uni(0.5f, 1), 0.2f);
      if (r.chance(0.5f)) { const int b = agitation(0.02f, 0.2f); wireUnits(b, g, "freq_", r.uni(0.003f, 0.02f)); }
    } else {
      AtticProcessor sound = play(r.range(1, 4));
      if (!sound.source.empty()) add(sound);
      else { const int g = add(gen(r.range(1, 3), 40, 100, true)); const int pk = peak(0.02f, 0.5f, r.uni(0.2f, 0.8f), 2, true); wireUnits(pk, g, "gain_", 1); }
    }
    const int c = add(clone());
    if (r.chance(0.4f)) { const int a = agitation(0.02f, 0.3f); wireUnits(a, c, "pan_", r.uni(0.1f, 0.5f), 0.2f); }
    if (r.chance(0.3f)) space(r.range(2, 6), r.uni(0.2f, 0.5f));
    p.outputGain = -3;
  }
  void cloneSample() {   // a sound from the card, its playheads moving, cut up by CLONE
    root = r.uni(36, 72);
    const int q = add(play(r.range(1, 4)));
    if (r.chance(0.5f)) { const int a = agitation(0.03f, 0.4f); wireUnits(a, q, "start_", r.uni(0.02f, 0.15f)); }
    add(clone());
    if (r.chance(0.3f)) add(comb(r.range(2, 6), 36, 90)); else if (r.chance(0.3f)) space(r.range(2, 6), r.uni(0.2f, 0.5f));
    p.outputGain = -6;
  }
  void clonePair() {   // two CLONEs, the second only what the first sends it (SEND) or ducking under it
    root = r.uni(40, 84);
    const int g = add(gen(r.range(1, 4), 36, 96, true));
    const int pk = peak(0.01f, 0.4f, r.uni(0.3f, 0.9f), r.range(1, 3), true);
    wireUnits(pk, g, "gain_", 1);
    const int a = add(clone());
    const int b = add(clone(r.chance(0.5f) ? 1 : 0));
    set(p.chain[size_t(b)], "tempo", get(p.chain[size_t(a)], "tempo"));   // (one tempo: their slices meet)
    p.outputGain = -4;
  }
  // PHASE's recipes: phasers want something rich and held (or a sound) to sweep through.
  void phaseRecipe() {   // a chord or cluster, noise-bright GEN, or pulses, through PHASE; a space after it now and then
    root = r.uni(30, 72);
    const int kind = r.pick(3);
    if (kind == 0) {
      const int g = add(gen(r.range(2, 7), 30, 90, false));
      if (r.chance(0.5f)) { const int a = agitation(0.02f, 0.4f); wireUnits(a, g, "gain_", r.uni(0.2f, 0.6f), 0.2f); }
    } else if (kind == 1) {
      const int g = add(gen(r.range(4, 10), 40, 110, false));
      const int a = agitation(0.05f, 1.f);
      wireUnits(a, g, "freq_", r.uni(0.005f, 0.03f));
    } else {
      const int g = add(gen(r.range(1, 4), 36, 96, true));
      const int pk = peak(0.02f, 0.5f, r.uni(0.3f, 0.9f), r.range(1, 4), true);
      wireUnits(pk, g, "gain_", 1);
      if (r.chance(0.5f)) add(comb(r.range(2, 6), 36, 90));
    }
    if (r.chance(0.2f)) bankWork(add(bank()));
    const int ph = add(phase());
    if (r.chance(0.35f)) { const int a = agitation(0.01f, 0.2f); wireUnits(a, ph, "depth_a_", r.uni(0.05f, 0.25f), 0.1f); }
    if (r.chance(0.3f)) space(r.range(2, 6), r.uni(0.2f, 0.5f));
    p.outputGain = -3;
  }
  void phaseSample() {   // a sound from the card through PHASE
    root = r.uni(36, 72);
    const int q = add(play(r.range(1, 6)));
    if (r.chance(0.5f)) { const int a = agitation(0.03f, 0.4f); wireUnits(a, q, "start_", r.uni(0.02f, 0.15f)); }
    add(phase());
    if (r.chance(0.3f)) space(r.range(2, 6), r.uni(0.2f, 0.5f));
    p.outputGain = -6;
  }
  // SPACE's recipes: SpaceFields records what it hears and plays it back through its heads into the reverb: phrases,
  // pulses and held chords give it something to catch.
  // DIST's and CRUSH's recipes: something rich to break (a chord, a bright cluster, struck pulses), or a sound.
  int brokenSource() {
    if (r.chance(0.75f)) return played();
    root = r.uni(30, 72);
    const int kind = r.pick(3);
    if (kind == 0) {
      const int g = add(gen(r.range(2, 6), 30, 84, false));
      if (r.chance(0.5f)) { const int a = agitation(0.02f, 0.4f); wireUnits(a, g, "gain_", r.uni(0.2f, 0.6f), 0.2f); }
      return g;
    }
    if (kind == 1) {
      const int g = add(gen(r.range(3, 8), 36, 100, false));
      const int a = agitation(0.05f, 1.f);
      wireUnits(a, g, "freq_", r.uni(0.005f, 0.03f));
      return g;
    }
    const int g = add(gen(r.range(1, 4), 30, 90, true));
    const int pk = peak(0.03f, 0.6f, r.uni(0.3f, 0.9f), r.range(1, 4), true);
    wireUnits(pk, g, "gain_", 1);
    return g;
  }
  void distRecipe() {   // through DIST, its bands moving apart; a space after it now and then
    brokenSource();
    if (r.chance(0.25f)) add(comb(r.range(2, 6), 36, 90)); else if (r.chance(0.2f)) bankWork(add(bank()));   // (a 914 into a distortion)
    const int d = add(dist());
    if (r.chance(0.6f)) { const int a = agitation(0.02f, 0.5f); wireUnits(a, d, "pitch_", r.uni(0.02f, 0.08f), 0.03f); }
    if (r.chance(0.4f)) { const int a = agitation(0.05f, 1.f); wireUnits(a, d, "drive_", r.uni(0.1f, 0.3f), 0.1f); }
    if (r.chance(0.35f)) space(r.range(2, 6), r.uni(0.2f, 0.5f));
    p.outputGain = -4;
  }
  void distSample() {   // a sound from the card through DIST
    root = r.uni(36, 72);
    const int q = add(play(r.range(1, 6)));
    if (r.chance(0.5f)) { const int a = agitation(0.03f, 0.4f); wireUnits(a, q, "start_", r.uni(0.02f, 0.15f)); }
    const int d = add(dist());
    if (r.chance(0.5f)) { const int a = agitation(0.02f, 0.5f); wireUnits(a, d, "pitch_", r.uni(0.02f, 0.08f), 0.03f); }
    if (r.chance(0.3f)) space(r.range(2, 6), r.uni(0.2f, 0.5f));
    p.outputGain = -6;
  }
  void crushRecipe() {   // through CRUSH, its rates and depths moving each its own way
    brokenSource();
    if (r.chance(0.25f)) add(comb(r.range(2, 6), 36, 90)); else if (r.chance(0.15f)) bankWork(add(bank()));
    const int c = add(crush());
    if (r.chance(0.6f)) { const int a = agitation(0.03f, 0.8f); wireUnits(a, c, "rate_", r.uni(0.05f, 0.25f), 0.05f); }
    if (r.chance(0.35f)) { const int a = agitation(0.05f, 1.5f); wireUnits(a, c, "bits_", r.uni(0.05f, 0.2f), 0.05f); }
    if (r.chance(0.35f)) space(r.range(2, 6), r.uni(0.2f, 0.5f));
    p.outputGain = -4;
  }
  void crushSample() {   // a sound from the card through CRUSH
    root = r.uni(36, 72);
    const int q = add(play(r.range(1, 6)));
    if (r.chance(0.5f)) { const int a = agitation(0.03f, 0.4f); wireUnits(a, q, "start_", r.uni(0.02f, 0.15f)); }
    const int c = add(crush());
    if (r.chance(0.5f)) { const int a = agitation(0.03f, 0.8f); wireUnits(a, c, "rate_", r.uni(0.05f, 0.25f), 0.05f); }
    if (r.chance(0.3f)) space(r.range(2, 6), r.uni(0.2f, 0.5f));
    p.outputGain = -6;
  }
  // The six after DIST and CRUSH: FILTER, SHIFT, FREEZE, RINGS, WARPS, XR, each with something to work on.
  int strikes() {   // struck noise-bright pulses: resonators' and freezes' food
    if (r.chance(0.6f)) {   // (or anything else struck)
      static const char *made[] = {"metal", "drum", "pluck", "bell", "noise"};
      clock();
      root = float(r.range(34, 60));
      const char *manner = r.chance(0.5f) ? "hit" : r.chance(0.7f) ? "beat" : "burst";
      const int kind = r.pick(4);
      return softer(sound(kind == 0 ? AkGen : kind == 1 ? AkPlaits : kind == 2 ? AkSyncla : AkGendyn, manner, made[r.pick(5)]));
    }
    root = r.uni(36, 72);
    const int g = add(gen(r.range(1, 4), 40, 100, true));
    set(p.chain[size_t(g)], "gain_noise", r.uni(-8, 0));
    const int pk = peak(0.005f, 0.25f, r.uni(0.3f, 0.9f), r.range(1, 4), true);
    wireUnits(pk, g, "gain_", 1);
    return g;
  }
  int sampleSource() {
    if (r.chance(0.6f)) {   // (played, rather than left to run)
      static const char *manners[] = {"hit", "beat", "line", "phrase", "swell", "grain", "chop"};
      clock();
      root = float(r.range(36, 60));
      return softer(sound(AkPlay, manners[r.pick(7)], ""));
    }
    root = r.uni(36, 72);
    const int q = add(play(r.range(1, 6)));
    if (r.chance(0.5f)) { const int a = agitation(0.03f, 0.4f); wireUnits(a, q, "start_", r.uni(0.02f, 0.15f)); }
    return q;
  }
  void tail(float chance) { if (r.chance(chance)) space(r.range(2, 6), r.uni(0.2f, 0.5f)); }
  void filterWork(int f) {
    if (r.chance(0.7f)) { const int a = agitation(0.02f, 0.4f); wireUnits(a, f, "pitch_", r.uni(0.05f, 0.2f), 0.05f); }
    if (r.chance(0.3f)) { const int a = agitation(0.05f, 1.f); wireUnits(a, f, "res_", r.uni(0.05f, 0.2f), 0.05f); }
  }
  void filterRecipe() { brokenSource(); filterWork(add(filter())); tail(0.35f); p.outputGain = -4; }
  void filterSample() { sampleSource(); filterWork(add(filter())); tail(0.3f); p.outputGain = -6; }
  void shiftWork(int s) {
    if (r.chance(0.6f)) { const int a = agitation(0.01f, 0.3f); wireUnits(a, s, "hz_", r.uni(0.03f, 0.15f), 0.03f); }
    if (r.chance(0.3f)) { const int a = agitation(0.02f, 0.5f); wireUnits(a, s, "side_", r.uni(0.1f, 0.4f), 0.1f); }
  }
  void shiftRecipe() { brokenSource(); shiftWork(add(shift())); tail(0.35f); p.outputGain = -4; }
  void shiftSample() { sampleSource(); shiftWork(add(shift())); tail(0.3f); p.outputGain = -6; }
  void freezeWork(int z) {
    if (r.chance(0.4f)) { const int pk = peak(0.5f, 6, r.uni(0.3f, 0.8f), r.range(1, 3), true); wireUnits(pk, z, "freeze_", 1); }   // moments caught
    if (r.chance(0.4f)) { const int a = agitation(0.01f, 0.2f); wireUnits(a, z, "smear_", r.uni(0.05f, 0.2f), 0.05f); }
  }
  void freezeRecipe() { if (r.chance(0.5f)) strikes(); else brokenSource(); freezeWork(add(freeze())); tail(0.3f); p.outputGain = -4; }
  void freezeSample() { sampleSource(); if (r.chance(0.2f)) bankWork(add(bank())); freezeWork(add(freeze())); tail(0.25f); p.outputGain = -6; }
  void ringsWork(int g) {
    if (r.chance(0.5f)) { const int a = agitation(0.01f, 0.3f); wireUnits(a, g, "brightness_", r.uni(0.1f, 0.3f), 0.05f); }
    if (r.chance(0.35f)) { const int a = agitation(0.01f, 0.2f); wireUnits(a, g, "damping_", r.uni(0.03f, 0.1f), 0.02f); }
  }
  void ringsRecipe() { if (r.chance(0.65f)) strikes(); else brokenSource(); ringsWork(add(rings())); tail(0.45f); p.outputGain = -4; }
  void ringsSample() { sampleSource(); ringsWork(add(rings())); tail(0.35f); p.outputGain = -6; }
  // 914: its bands rising and falling each its own way, the twelve sliding together, their width breathing.
  void bankWork(int b) {
    if (r.chance(0.75f)) { const int a = agitation(0.02f, 0.8f); wireUnits(a, b, "gain_", r.uni(0.15f, 0.45f) * (r.chance(0.5f) ? 1.f : -1.f), 0.15f); }
    if (r.chance(0.3f)) wire(agitation(0.01f, 0.2f), b, slotOf(Ak914, "transpose"), r.uni(0.03f, 0.15f));
    if (r.chance(0.25f)) wire(agitation(0.01f, 0.3f), b, slotOf(Ak914, "bandwidth"), r.uni(0.1f, 0.35f));
  }
  // A mask over what has played so far, in any recipe: BAND's, or now and then the 914.
  int mask(int n) {
    if (!r.chance(0.35f)) return add(band(n));
    const int b = add(bank());
    bankWork(b);
    return b;
  }
  // Food for a bank: noise over the whole range (GEN's, a few of them up the octaves), a little tone in it.
  int wideNoise() {
    root = r.uni(30, 60);
    const int n = r.range(3, 5);
    AtticProcessor g = gen(n, 30, 110, false);
    for (int u = 0; u < n; ++u) set(g, "freq_", 42 + 72 * float(u) / float(n - 1) + r.uni(-4, 4), u);
    for (const char *id : {"gain_sine", "gain_triangle", "gain_rectangle"}) set(g, id, -120);
    if (r.chance(0.4f)) set(g, "gain_rectangle", r.uni(-24, -12));
    set(g, "gain_noise", r.uni(-6, 0));
    set(g, "morph_noise", r.uni(0, 0.2f));
    const int i = add(g);
    if (r.chance(0.4f)) wireUnits(agitation(0.02f, 0.5f), i, "gain_", r.uni(0.2f, 0.5f), 0.1f);
    return i;
  }
  void bankRecipe() {
    const int kind = r.pick(3);
    if (kind == 0) wideNoise(); else if (kind == 1) brokenSource(); else strikes();
    bankWork(add(bank()));
    if (kind == 2 && r.chance(0.35f)) add(comb(r.range(2, 6), 36, 90));   // (shaped strikes into a resonance)
    tail(0.35f);
    p.outputGain = -4;
  }
  void bankSample() { sampleSource(); bankWork(add(bank())); tail(0.3f); p.outputGain = -6; }
  // 914 CHASE: the bank shut, a PEAK opening its bands each in its own time, shared out over the speakers.
  void bankChase() {
    if (r.chance(0.6f)) wideNoise(); else brokenSource();
    AtticProcessor q = bank(true);
    set(q, "spread", r.chance(0.6f) ? 0.f : r.uni(0, 0.5f));
    set(q, "mix", 1);
    const int b = add(q);
    const int pk = peak(0.08f, 1.5f, r.uni(0.4f, 0.9f), r.range(1, 5), true);
    wireUnits(pk, b, "gain_", r.uni(0.85f, 1));
    if (r.chance(0.5f)) wireMod(agitation(0.03f, 0.3f), pk, "time", r.uni(0.2f, 0.6f));
    if (r.chance(0.35f)) wire(agitation(0.01f, 0.2f), b, slotOf(Ak914, "transpose"), r.uni(0.05f, 0.2f));
    tail(0.45f);
    p.outputGain = -3;
  }
  // VIBRA: brightness and decay breathing, the strings' pickup travelling; now and then the units let through one by one.
  void vibraWork(int v) {
    if (r.chance(0.5f)) { const int a = agitation(0.01f, 0.3f); wireUnits(a, v, "brightness_", r.uni(0.1f, 0.3f), 0.05f); }
    if (r.chance(0.35f)) { const int a = agitation(0.01f, 0.2f); wireUnits(a, v, "decay_", r.uni(0.05f, 0.2f), 0.05f); }
    if (r.chance(0.3f)) {
      bool strings = false;
      const auto &q = p.chain[size_t(v)];
      for (int u = 0; u < atticKind(AkVibra).units; ++u) strings = strings || (get(q, "active_", u) > 0 && get(q, "model_", u) == 1);
      if (strings) wire(agitation(0.02f, 0.4f), v, slotOf(AkVibra, "position"), r.uni(0.1f, 0.4f));
    }
    if (r.chance(0.3f)) { const int pk = peak(0.1f, 1.5f, r.uni(0.4f, 0.9f), r.range(1, 4), true); wireUnits(pk, v, "gain_", r.uni(0.3f, 0.7f), 0.1f); }
  }
  void vibraRecipe() { if (r.chance(0.65f)) strikes(); else brokenSource(); if (r.chance(0.2f)) bankWork(add(bank())); vibraWork(add(vibra())); if (r.chance(0.1f)) gongWork(add(gong())); else tail(0.4f); p.outputGain = -4; }
  void vibraSample() { sampleSource(); vibraWork(add(vibra())); tail(0.3f); p.outputGain = -6; }
  // PLAITS: TIMBRE and MORPH breathing, a level coming and going; its notes and HARMONICS stay.
  void plaitsWork(int g) {
    if (r.chance(0.7f)) { const int a = agitation(0.02f, 0.4f); wireUnits(a, g, "timbre_", r.uni(0.1f, 0.35f), 0.05f); }
    if (r.chance(0.5f)) { const int a = agitation(0.02f, 0.4f); wireUnits(a, g, "morph_", r.uni(0.1f, 0.35f), 0.05f); }
    if (r.chance(0.35f)) { const int a = agitation(0.02f, 0.3f); wireUnits(a, g, "gain_", r.uni(0.1f, 0.3f), 0.05f); }
  }
  void plaitsRecipe() { root = float(r.range(36, 60)); plaitsWork(add(plaits())); tail(0.4f); p.outputGain = -4; }
  void plaitsChain() {   // through one module, then now and then a space
    root = float(r.range(36, 60));
    plaitsWork(add(plaits()));
    switch (r.pick(9)) {
      case 0: add(comb(r.range(2, 6), 36, 90)); break;
      case 1: filterWork(add(filter())); break;
      case 2: warpsWork(add(warps())); break;
      case 3: freezeWork(add(freeze())); break;
      case 4: vibraWork(add(vibra())); break;
      case 5: ringsWork(add(rings())); break;
      case 6: shiftWork(add(shift())); break;
      case 7: add(crush()); break;
      default: add(dist()); break;
    }
    tail(0.4f);
    p.outputGain = -4;
  }
  // SYNCLA, GENDYN: its FM, or its STEPS and now and then its TEAR, and its decays breathing, a level coming and going; its notes stay.
  void vaultWork(int g) {
    const bool walks = p.chain[size_t(g)].kind == AkGendyn;
    if (r.chance(0.7f)) { const int a = agitation(0.02f, 0.4f); wireUnits(a, g, walks ? "steps_" : "fm_", r.uni(0.15f, 0.45f), 0.05f); }
    if (walks && r.chance(0.25f)) { const int a = agitation(0.02f, 0.3f); wireUnits(a, g, "tear_", r.uni(0.05f, 0.25f), 0.05f); }
    if (r.chance(0.35f)) { const int a = agitation(0.02f, 0.3f); wireUnits(a, g, "decay_", r.uni(0.1f, 0.3f), 0.05f); }
    if (r.chance(0.35f)) { const int a = agitation(0.02f, 0.3f); wireUnits(a, g, "gain_", r.uni(0.1f, 0.3f), 0.05f); }
  }
  void vaultRecipe(int kind) { root = float(r.range(36, 60)); vaultWork(add(instruments(kind))); tail(0.4f); p.outputGain = -4; }
  void vaultChain(int kind) {   // through one module, then now and then a space
    root = float(r.range(36, 60));
    vaultWork(add(instruments(kind)));
    switch (r.pick(8)) {
      case 0: add(comb(r.range(2, 6), 36, 90)); break;
      case 1: filterWork(add(filter())); break;
      case 2: warpsWork(add(warps())); break;
      case 3: add(phase()); break;   // (never FREEZE: on eight channels it leaves room for one patch)
      case 4: vibraWork(add(vibra())); break;
      case 5: ringsWork(add(rings())); break;
      case 6: shiftWork(add(shift())); break;
      default: bankWork(add(bank())); break;
    }
    tail(0.4f);
    p.outputGain = -4;
  }
  void warpsWork(int w) {
    if (r.chance(0.6f)) { const int a = agitation(0.01f, 0.3f); wireUnits(a, w, "algo_", r.uni(0.1f, 0.3f), 0.05f); }
    if (r.chance(0.4f)) { const int a = agitation(0.02f, 0.6f); wireUnits(a, w, "timbre_", r.uni(0.1f, 0.3f), 0.05f); }
  }
  void warpsRecipe() {   // two materials across the channels to play against each other
    brokenSource();
    if (r.chance(0.25f)) add(gen(r.range(2, 6), 36, 96, false)); else if (r.chance(0.6f)) played(); else strikes();
    warpsWork(add(warps()));
    tail(0.3f);
    p.outputGain = -4;
  }
  void warpsSample() { sampleSource(); if (r.chance(0.2f)) add(gen(r.range(2, 5), 36, 96, false)); else if (r.chance(0.6f)) played(); warpsWork(add(warps())); tail(0.25f); p.outputGain = -6; }
  // XR: something to send into the long lines (phrases, struck pulses, a chord breathing, a sound), XR, and now and
  // then a slow hand on its TIME (the tape glides), its MIX or its PAN.
  void xrWork(int x) {
    if (r.chance(0.25f)) { const int a = agitation(0.005f, 0.05f); wireUnits(a, x, "time_", r.uni(0.01f, 0.05f), 0.01f); }
    if (r.chance(0.3f)) { const int a = agitation(0.01f, 0.2f); wireUnits(a, x, "mix_", r.uni(0.05f, 0.2f), 0.05f); }
    if (r.chance(0.25f)) { const int a = agitation(0.01f, 0.2f); wireUnits(a, x, "density_", r.uni(0.05f, 0.2f), 0.05f); }
  }
  void xrRecipe() {
    const int kind = r.pick(4);
    if (kind == 0) strikes();
    else if (kind == 1) brokenSource();
    else if (kind == 2) {   // a phrase: a few notes now and then, room for the loops to answer
      root = r.uni(40, 76);
      const int g = add(gen(r.range(1, 3), 40, 96, true));
      const int pk = peak(0.05f, 0.8f, r.uni(0.2f, 0.6f), r.range(1, 3), true);
      wireUnits(pk, g, "gain_", 1);
      const int a = agitation(0.05f, 0.6f);
      wireUnits(a, g, "freq_", r.uni(0.01f, 0.06f));
    } else {   // a chord breathing
      root = r.uni(36, 70);
      const int g = add(gen(r.range(2, 5), 30, 90, false));
      const int a = agitation(0.02f, 0.3f);
      wireUnits(a, g, "gain_", r.uni(0.3f, 0.7f), 0.2f);
    }
    if (r.chance(0.25f)) add(comb(r.range(2, 6), 36, 90)); else if (r.chance(0.15f)) add(pitch(r.range(2, 4), 0.5f));
    xrWork(add(xr()));
    if (r.chance(0.08f)) gongWork(add(gong()));   // (the lines into a gong)
    p.outputGain = -5;
  }
  void xrSample() { sampleSource(); if (r.chance(0.2f)) add(filter()); xrWork(add(xr())); p.outputGain = -6; }
  // GONG: struck things, a broken sound, or a phrase into the gong; DRIVE and WET breathing now and then.
  void gongWork(int g) {
    if (r.chance(0.3f)) { const int a = agitation(0.01f, 0.2f); wireUnits(a, g, "drive_", r.uni(0.05f, 0.2f), 0.05f); }
    if (r.chance(0.25f)) { const int a = agitation(0.01f, 0.2f); wireUnits(a, g, "wet_", r.uni(0.03f, 0.1f), 0.02f); }
  }
  void gongSource() {
    const int kind = r.pick(3);
    if (kind == 0) strikes();
    else if (kind == 1) brokenSource();
    else {   // a few notes now and then, room for the gong to answer
      root = r.uni(36, 72);
      const int g = add(gen(r.range(1, 3), 36, 90, true));
      const int pk = peak(0.05f, 0.8f, r.uni(0.2f, 0.6f), r.range(1, 3), true);
      wireUnits(pk, g, "gain_", 1);
    }
  }
  void gongRecipe() { gongSource(); gongWork(add(gong())); p.outputGain = -5; }
  void gongSample() { sampleSource(); gongWork(add(gong())); p.outputGain = -6; }
  void gongFactoryRecipe() { if (atticSoundsAvailable() && r.chance(0.3f)) sampleSource(); else gongSource(); add(gongFactory()); p.outputGain = -5; }
  // MELT: the lines moving over what was heard: their times, their places in the band, how steep they stand.
  void meltWork(int m) {
    if (r.chance(0.5f)) { const int a = agitation(0.01f, 0.3f); wireUnits(a, m, "delay_", r.uni(0.02f, 0.1f), 0.02f); }
    if (r.chance(0.4f)) { const int a = agitation(0.02f, 0.6f); wireUnits(a, m, "freq_", r.uni(0.05f, 0.25f), 0.05f); }
    if (r.chance(0.3f)) { const int a = agitation(0.01f, 0.2f); wireUnits(a, m, "angle_", r.uni(0.02f, 0.12f), 0.02f); }
  }
  void meltRecipe() { if (r.chance(0.5f)) strikes(); else brokenSource(); meltWork(add(melt())); tail(0.2f); p.outputGain = -4; }
  void meltSample() { sampleSource(); meltWork(add(melt())); tail(0.2f); p.outputGain = -6; }
  // MINCE: its two holds drifting; long ones let a new spectrum in now and then (SAMPLE).
  void minceWork(int m) {
    const auto &q = p.chain[size_t(m)];
    const bool held = get(q, "amp_") > 0.8f || get(q, "freq_") > 0.8f;
    if (r.chance(held ? 0.7f : 0.15f)) { const int pk = peak(0.2f, 4, r.uni(0.4f, 0.9f), r.range(1, 3), true); wireUnits(pk, m, "sample_", 1); }
    if (r.chance(0.5f)) { const int a = agitation(0.02f, 0.5f); wireUnits(a, m, "freq_", r.uni(0.05f, 0.25f), 0.05f); }
    if (r.chance(0.4f)) { const int a = agitation(0.02f, 0.5f); wireUnits(a, m, "amp_", r.uni(0.05f, 0.25f), 0.05f); }
  }
  void minceRecipe() {
    brokenSource();
    if (r.chance(0.35f)) played();
    const bool sound = r.chance(0.2f) && soundPicker && !soundPicker(0).empty();
    minceWork(add(mince(sound)));
    tail(0.3f);
    p.outputGain = -4;
  }
  void minceSample() { sampleSource(); minceWork(add(mince(r.chance(0.3f)))); tail(0.25f); p.outputGain = -6; }
  void spaceRecipe() {
    root = r.uni(30, 72);
    const int kind = r.pick(3);
    if (kind == 0) {   // pulses
      const int g = add(gen(r.range(1, 4), 36, 96, true));
      const int pk = peak(0.02f, 0.5f, r.uni(0.3f, 0.9f), r.range(1, 4), true);
      wireUnits(pk, g, "gain_", 1);
      if (r.chance(0.4f)) add(comb(r.range(2, 6), 36, 90));
    } else if (kind == 1) {   // a held chord, breathing
      const int g = add(gen(r.range(2, 6), 30, 90, false));
      const int a = agitation(0.02f, 0.4f);
      wireUnits(a, g, "gain_", r.uni(0.3f, 0.7f), 0.2f);
    } else {   // a cluster, drifting
      const int g = add(gen(r.range(4, 9), 40, 100, false));
      const int a = agitation(0.05f, 1.f);
      wireUnits(a, g, "freq_", r.uni(0.005f, 0.03f));
    }
    const int sp = add(spaceFields());
    if (r.chance(0.3f)) { const int a = agitation(0.01f, 0.15f); wireUnits(a, sp, "reverb_mix_", r.uni(0.05f, 0.2f), 0.1f); }
    p.outputGain = -4;
  }
  void spaceSample() {   // a sound from the card through SPACE
    root = r.uni(36, 72);
    const int q = add(play(r.range(1, 6)));
    if (r.chance(0.5f)) { const int a = agitation(0.03f, 0.4f); wireUnits(a, q, "start_", r.uni(0.02f, 0.15f)); }
    add(spaceFields());
    p.outputGain = -6;
  }
  // a tape space after the sound: TIME, or now and then HOLE
  // a space after the rest: HOLE, XR (AuDelay's long lines) or TIME
  int space(int n, float mix) {
    const float x = r.uni(0, 1);
    if (x >= 0.25f && x < 0.45f) { AtticProcessor q = xr(r.chance(0.7f) ? 1 : 2); set(q, "mix", std::clamp(mix * 1.6f, 0.3f, 1.f)); return add(q); }
    return add(x < 0.25f ? hole(-1, mix) : time(n, mix));
  }
  void resonantSample() {   // playheads over a sound, through resonators or a mask
    root = r.uni(36, 72);
    const int q = add(play(r.range(4, 14)));
    const int a = agitation(0.05f, 0.5f);
    wireUnits(a, q, "start_", r.uni(0.02f, 0.2f));
    wire(a, q, slotOf(AkPlay, "region_position"), r.uni(0.05f, 0.3f));
    if (r.chance(0.5f)) add(comb(r.range(3, 9), 30, 100)); else mask(r.range(3, 9));
    p.outputGain = -6;
  }
};

constexpr float RandomAmount = 0.15f;
bool atticLevel(AtticPatch &p, float *heard = nullptr);
// SPACE drawn by chance only where its engine fits the budget with room for a source (not a PARLIAMENT seat's 0.15).
bool spaceFits(const AtticBudget &b) { return atticSpaceAvailable() && b.cost >= 0.3f; }
// GONG likewise: one Gong Amp with one microphone takes about 0.33, more than a PARLIAMENT seat's whole share.
bool gongFits(const AtticBudget &b) { return b.cost >= 0.4f; }
static bool recipeFits(int k, const AtticBudget &b) {
  if (k == ArSpace || k == ArSpaceSample) return spaceFits(b);
  if (k == ArGong || k == ArGongSample || k == ArGongFactory) return gongFits(b);
  if (k >= ArBook && k < AtticRecipes && std::strstr(recipeBook[k - ArBook].score, "gong")) return gongFits(b);
  return true;
}
// Over budget: units switched off from the end of the costliest processor (never below one each) until it fits.
static int gongMics(const AtticProcessor &q) { return int(get(q, "mono_on") > 0) + int(get(q, "stereo_on") > 0) + int(get(q, "resonate_on") > 0); }
void fitBudget(AtticPatch &p, AtticBudget b = {}) {
  for (int guard = 0; guard < 256 && atticCost(p, b.channels) > b.cost; ++guard) {
    int worst = -1;
    float most = 0;
    for (int pass = 0; pass < 2 && worst < 0; ++pass)   // (SYNCLA, GENDYN: two patches at once as long as anything else can give)
    for (size_t i = 0; i < p.chain.size(); ++i) {
      if (!pass && atticIsVault(p.chain[i].kind) && units(p.chain[i]) <= 2) continue;
      if (p.chain[i].kind == AkGain || (units(p.chain[i]) <= 1 && !(p.chain[i].kind == AkGong && gongMics(p.chain[i]) > 1))) continue;
      AtticPatch one;
      one.chain.push_back(p.chain[i]);
      const float c = atticCost(one, b.channels);
      if (c > most) { most = c; worst = int(i); }
    }
    if (worst < 0) return;
    auto &q = p.chain[size_t(worst)];
    if (q.kind == Ak914 && get(q, "spread") > 0) { set(q, "spread", 0); continue; }   // (the bank shared out before its top bands go)
    if (q.kind == AkGong && units(q) <= 1) {   // (one Gong Amp left: its last microphone on goes, never the only one)
      for (const char *id : {"resonate_on", "stereo_on", "mono_on"}) if (get(q, id) > 0) { set(q, id, 0); break; }
      continue;
    }
    for (int u = atticKind(q.kind).units - 1; u >= 0; --u)
      if (get(q, "active_", u) > 0) { set(q, "active_", 0, u); break; }
  }
}
// How a source (GEN, PLAY, PLAITS, SYNCLA, GENDYN) after the start of the chain meets what reaches it, drawn (owner, build 174: a later GEN
// all wet silenced everything before it). LAYER: both heard; RIDE: the GEN's level follows what reaches it (or ducks
// under it), both heard; LEAD: mostly the new source, the chain still under it. Never all wet: nothing cut off.
void connectSources(AtticPatch &p, Rng &r, int only = -1) {
  for (size_t i = 1; i < p.chain.size(); ++i) {
    if (only >= 0 && int(i) != only) continue;
    auto &q = p.chain[i];
    if (!atticIsSource(q.kind)) continue;
    const char *wet = q.kind == AkGen ? "drywet" : "mix";
    const float w = r.chance(0.5f) ? r.uni(0.35f, 0.6f) : r.chance(0.6f) ? r.uni(0.4f, 0.7f) : r.uni(0.6f, 0.78f);
    if (q.kind == AkGen && w >= 0.4f && w < 0.7f && r.chance(0.6f)) {   // RIDE
      set(q, "envelope_follow", r.chance(0.7f) ? r.uni(0.4f, 1) : r.uni(-1, -0.4f));
      set(q, "bandwidth", r.logUni(0.05f, 4));
      set(q, "reactivity", r.logUni(0.01f, 0.5f));
    }
    set(q, wet, std::min(get(q, wet), w));
  }
}
void randomizeProcessor(AtticProcessor &q, Rng &r, float A) {
  const auto &d = atticKind(q.kind);
  for (int i = 0; i < d.count; ++i) {
    const auto &pd = d.params[i];
    if (std::strncmp(pd.id, "active_", 7) == 0 || std::strcmp(pd.id, "bypass") == 0) continue;
    if (std::strcmp(pd.id, "send") == 0) continue;   // (the master REVERB's: as the owner set it)
    if (q.kind == AkHole && std::strcmp(pd.id, "algorithm") == 0) continue;   // (a variation keeps HOLE's algorithm)
    if (q.kind == AkClone && (std::strcmp(pd.id, "tempo") == 0 || std::strcmp(pd.id, "mode") == 0)) continue;   // (and CLONE's tempo and mode)
    if ((q.kind == AkMelt || q.kind == AkMince) && (std::strcmp(pd.id, "size") == 0 || std::strcmp(pd.id, "size_") == 0 || std::strcmp(pd.id, "aux_") == 0
                                                    || std::strcmp(pd.id, "out") == 0 || (q.kind == AkMince && std::strstr(pd.id, "gain")))) continue;   // (their frames stay, a new size empties them; and ranges of 120 dB)
    if (q.kind == AkVibra && std::strcmp(pd.id, "model_") == 0) continue;   // (a variation keeps VIBRA's models)
    if (q.kind == AkPlaits && (std::strcmp(pd.id, "model_") == 0 || std::strcmp(pd.id, "harmonics_") == 0 || std::strcmp(pd.id, "transpose") == 0)) continue;   // (and PLAITS' models, with the chord, ratio or patch HARMONICS chose)
    if (atticIsVault(q.kind) && (std::strcmp(pd.id, "patch_") == 0 || std::strcmp(pd.id, "variant_") == 0 || std::strcmp(pd.id, "transpose") == 0)) continue;   // (and SYNCLA's and GENDYN's patches)
    if (q.kind == AkGong && (std::strcmp(pd.id, "pitch") == 0 || std::strcmp(pd.id, "dynamic") == 0 || std::strcmp(pd.id, "pillow") == 0
                             || std::strstr(pd.id, "_on") || std::strcmp(pd.id, "tail") == 0)) continue;   // (and GONG's responses: new ones are read from the card)
    if (q.kind == AkPlay && (std::strcmp(pd.id, "global_play") == 0 || std::strncmp(pd.id, "play_", 5) == 0)) continue;
    for (int u = 0; u < ((pd.flags & ApfUnit) ? d.units : 1); ++u) {
      const int sl = atticSlot(d, i, u);
      if (std::strcmp(pd.id, "every_") == 0) {   // (half as often, half as often again ...: units struck in time stay in time. Never a swarm of strikes)
        static const float by[] = {1, 1, 1, 0.5f, 0.75f, 1.5f, 2};
        const float was = q.v[size_t(sl)], now = was * by[r.pick(7)];
        if (now <= pd.max && now >= std::min(was, 0.3f * float(std::max(1, units(q))))) q.v[size_t(sl)] = now;
        continue;
      }
      if (atticIsSource(q.kind) && std::strcmp(pd.id, "gain_") == 0 && q.v[size_t(sl)] <= pd.min) continue;   // (shut until its modulator opens it: it stays shut)
      if (q.kind == AkGendyn && std::strcmp(pd.id, "tear_") == 0 && q.v[size_t(sl)] < 0.001f) continue;   // (GENDYN: what keeps its note keeps it)
      float n = atticToNorm(pd, q.v[size_t(sl)]) + r.uni(-A, A);
      if (n < 0) n = -n;
      if (n > 1) n = 2 - n;
      float v = atticFromNorm(pd, n);
      if (pd.flags & ApfBool) v = n >= 0.5f ? pd.max : pd.min;
      if ((q.kind == AkPlaits || atticIsVault(q.kind)) && std::strcmp(pd.id, "pitch_") == 0) v = std::round(v);
      q.v[size_t(sl)] = v;
    }
  }
}
void randomizeModulator(AtticModulator &m, Rng &r, float A) {
  const auto &d = atticModKindDef(m.kind);
  for (int i = 0; i < d.count; ++i) {
    const auto &pd = d.params[i];
    if (pd.flags & ApfBool) continue;   // (run, trigger, polyadic ... stay as drawn)
    const int sl = atticSlot(d, i, 0);
    float n = atticToNorm(pd, m.v[size_t(sl)]) + r.uni(-A, A);
    if (n < 0) n = -n;
    if (n > 1) n = 2 - n;
    m.v[size_t(sl)] = atticFromNorm(pd, n);
  }
}
// What keeps time and what keeps the notes, in a patch that has a figure: the wire of STEPS into a source's pitch, and the LFO and
// STEPS that strike a PEAK. A variation leaves their rates and depths alone, or they would fall apart and go out of tune.
bool tunes(const AtticPatch &p, const AtticWire &w) {
  if (w.toMod || w.source < 0 || size_t(w.source) >= p.mods.size() || w.target < 0 || size_t(w.target) >= p.chain.size() || p.mods[size_t(w.source)].kind != AmSteps) return false;
  const int kind = p.chain[size_t(w.target)].kind;
  if (!atticIsSource(kind)) return false;
  const int at = slotOf(kind, Draw::pitchOf(kind));
  return w.slot >= at && w.slot < at + atticKind(kind).units;
}
bool strikes(const AtticPatch &p, const AtticWire &w) {
  if (!w.toMod || w.source < 0 || size_t(w.source) >= p.mods.size() || w.target < 0 || size_t(w.target) >= p.mods.size() || p.mods[size_t(w.target)].kind != AmPeak) return false;
  return w.slot == atticSlot(atticModKindDef(AmPeak), atticParamIndex(atticModKindDef(AmPeak), "trigger"));
}
bool keepsTime(const AtticPatch &p, int m) {
  for (const auto &w : p.wires) if (w.source == m && (tunes(p, w) || strikes(p, w))) return true;
  return false;
}
void varyModulator(AtticPatch &p, int m, Rng &r, float A) {
  if (!keepsTime(p, m)) { randomizeModulator(p.mods[size_t(m)], r, A); return; }
  auto &q = p.mods[size_t(m)];
  if (q.kind != AmSteps) return;
  const auto &d = atticModKindDef(AmSteps);   // (the same steps, two of them in each other's place)
  const int first = atticSlot(d, atticParamIndex(d, "step_1")), count = std::clamp(int(std::lround(q.v[size_t(atticSlot(d, atticParamIndex(d, "count")))])), 2, 8);
  std::swap(q.v[size_t(first + r.pick(count))], q.v[size_t(first + r.pick(count))]);
}
void varyWires(AtticPatch &p, Rng &r) {   // depths too, in their own range (-2 .. 2 as 0 .. 1)
  for (auto &w : p.wires) {
    if (tunes(p, w) || strikes(p, w)) continue;
    float n = (w.scale + 2) / 4 + r.uni(-RandomAmount, RandomAmount) * 0.5f;
    if (n < 0) n = -n;
    if (n > 1) n = 2 - n;
    w.scale = n * 4 - 2;
  }
}
void drawRecipe(Draw &d) {
  if (d.recipe >= ArBook && d.recipe < AtticRecipes) { d.fromBook(recipeBook[d.recipe - ArBook].score); return; }
  switch (d.recipe) {
    case ArCascade: d.cascade(); break;
    case ArStrike: d.strike(); break;
    case ArCloud: d.cloud(); break;
    case ArSequence: d.sequence(); break;
    case ArTape: d.tape(); break;
    case ArResonantSample: d.resonantSample(); break;
    case ArHole: d.holeRecipe(); break;
    case ArHoleDrone: d.holeDrone(); break;
    case ArHoleHits: d.holeHits(); break;
    case ArHolePair: d.holePair(); break;
    case ArHoleSample: d.holeSample(); break;
    case ArClone: d.cloneRecipe(); break;
    case ArCloneSample: d.cloneSample(); break;
    case ArClonePair: d.clonePair(); break;
    case ArPhase: d.phaseRecipe(); break;
    case ArPhaseSample: d.phaseSample(); break;
    case ArSpace: d.spaceRecipe(); break;
    case ArSpaceSample: d.spaceSample(); break;
    case ArDist: d.distRecipe(); break;
    case ArDistSample: d.distSample(); break;
    case ArCrush: d.crushRecipe(); break;
    case ArCrushSample: d.crushSample(); break;
    case ArFilter: d.filterRecipe(); break;
    case ArFilterSample: d.filterSample(); break;
    case ArShift: d.shiftRecipe(); break;
    case ArShiftSample: d.shiftSample(); break;
    case ArFreeze: d.freezeRecipe(); break;
    case ArFreezeSample: d.freezeSample(); break;
    case ArRings: d.ringsRecipe(); break;
    case ArRingsSample: d.ringsSample(); break;
    case ArWarps: d.warpsRecipe(); break;
    case ArWarpsSample: d.warpsSample(); break;
    case ArXr: d.xrRecipe(); break;
    case ArXrSample: d.xrSample(); break;
    case ArMelt: d.meltRecipe(); break;
    case ArMeltSample: d.meltSample(); break;
    case ArMince: d.minceRecipe(); break;
    case ArMinceSample: d.minceSample(); break;
    case ArVibra: d.vibraRecipe(); break;
    case ArVibraSample: d.vibraSample(); break;
    case Ar914: d.bankRecipe(); break;
    case Ar914Sample: d.bankSample(); break;
    case Ar914Chase: d.bankChase(); break;
    case ArGong: d.gongRecipe(); break;
    case ArGongSample: d.gongSample(); break;
    case ArGongFactory: d.gongFactoryRecipe(); break;
    case ArPlaits: d.plaitsRecipe(); break;
    case ArPlaitsChain: d.plaitsChain(); break;
    case ArSyncla: d.vaultRecipe(AkSyncla); break;
    case ArSynclaChain: d.vaultChain(AkSyncla); break;
    case ArGendyn: d.vaultRecipe(AkGendyn); break;
    case ArGendynChain: d.vaultChain(AkGendyn); break;
    default: d.swarm(); break;
  }
}
// The level check (WEASEL's way): the draw heard for a moment, its output gain set toward -20 dB RMS (from -18 to
// +18 dB), its peak kept under 0 dB. False: silent or running away (draw again).
bool atticLevel(AtticPatch &p, float *heard) {
  float rms, peak;
  const float was = p.level;
  p.level = 0;
  float growth = 0;
  atticMeasure(p, rms, peak, 4, &growth);   // (measured with the output gain at 0 and no level)
  if (rms < -90 && peak > -50) {   // nothing in the last two seconds, but something before: a gap, unless it never comes back
    float top;
    atticMeasure(p, rms, top, 7, &growth);
    if (rms < 100) peak = std::max(peak, top);
  }
  if (rms > 100 || rms < -90 || peak > 40) { p.level = was; return false; }
  if (growth > 3 && rms > -60) {   // louder at the end: a loop running away, or only a strike that fell there. Two seconds more tell
    float later, top, more = 0;
    atticMeasure(p, later, top, 6, &more);
    if (later > 100 || top > 40 || (more > 3 && later > rms + 3)) { p.level = was; return false; }
    rms = std::max(rms, later); peak = std::max(peak, top);
  }
  const float sparse = std::clamp(peak - rms - 12, 0.f, 10.f);   // (strikes with room between them: raised by their peaks, a mean over the gaps says little)
  float g = std::clamp(-20.f - rms, -18.f, 12.f + sparse);
  if (peak + g > -1) g = std::max(-18.f, -1 - peak);
  p.level = g - p.outputGain;   // (the output gain stays the recipe's; the level makes up the rest)
  if (heard) *heard = std::max(rms, peak - 26) + g;
  return true;
}
constexpr float AudibleDb = -42;   // a new patch is at least this loud (the level aims at -20 dB RMS)
// A change made live (FUNC + X, X held) keeps the sound going: up to four candidates, the first that plays near the
// level (within 7 dB of -20 dB RMS) kept, else the loudest that settled, else the patch as it was.
// mustChange (a module the owner chose): never the patch as it was unless none of the candidates settles.
template <class Make> AtticPatch keepLoudness(const AtticPatch &was, Make make, bool mustChange = false) {
  AtticPatch best = was;
  float bestHeard = mustChange ? -1e30f : -1e9f;
  for (int t = 0; t < 4; ++t) {
    AtticPatch q = make(uint32_t(t));
    float heard = -1e9f;
    if (!atticLevel(q, &heard)) continue;
    if (heard >= -27) return q;
    if (heard > bestHeard) { bestHeard = heard; best = q; }
  }
  return best;
}
} // namespace

void atticSetSoundPicker(std::function<std::string(uint32_t)> f) { soundPicker = std::move(f); }
bool atticSoundsAvailable() { return soundPicker && !soundPicker(0).empty(); }
void atticSetSoundLister(std::function<std::vector<AtticSoundEntry>()> f) { soundLister = std::move(f); }
std::vector<AtticSoundEntry> atticSoundList() { return soundLister ? soundLister() : std::vector<AtticSoundEntry>{}; }
void atticSetShelfLister(std::function<std::vector<AtticShelf>()> f) { shelfLister = std::move(f); }
std::vector<AtticShelf> atticShelfList() { return shelfLister ? shelfLister() : std::vector<AtticShelf>{}; }
void atticSetSoundLoader(std::function<std::shared_ptr<const AtticSample>(const std::string &)> f) { soundLoader = std::move(f); }
void atticSetDrawRate(double r) { drawRate = r; }
namespace {
struct KeptSounds { std::vector<std::pair<std::string, std::shared_ptr<const AtticSample>>> kept;std::mutex lock; };   // (draws hear patches on a worker thread; engines are built on the main one)
KeptSounds &keptSounds() { static KeptSounds k;return k; }
}
void atticSoundsRest() { auto &k = keptSounds();std::lock_guard<std::mutex> hold(k.lock);k.kept.clear();k.kept.shrink_to_fit(); }
std::shared_ptr<const AtticSample> atticSound(const std::string &path) {
  auto &[kept, lock] = keptSounds();
  std::lock_guard<std::mutex> hold(lock);
  if (path.empty() || !soundLoader) return nullptr;
  for (auto &k : kept) if (k.first == path) return k.second;
  auto smp = soundLoader(path);
  if (!smp) return nullptr;
  kept.insert(kept.begin(), {path, smp});
  if (kept.size() > 8) kept.pop_back();
  return smp;
}

void atticMeasure(const AtticPatch &p, float &rmsDb, float &peakDb, double seconds, float *growthDb) {
  struct Quiet { Quiet() { atticGongQuiet(true); } ~Quiet() { atticGongQuiet(false); } } quiet;   // (GONG: no responses asked for here)
  AtticEngine e;
  e.prepare(drawRate, 2);
  AtticPatch q = p;
  q.outputGain = 0;
  q.level = 0;
  e.setPatch(q);
  for (const auto &x : q.chain) if (auto smp = atticSound(x.source)) e.setSample(x.source, smp);
  const int total = int(seconds * drawRate), from = std::max(0, total - int(2 * drawRate));
  float buf[2][256];
  double sq = 0, half[2] = {0, 0};
  float peak = 0;
  long long cnt = 0;
  const int mid = (from + total) / 2;
  for (int at = 0; at < total; at += 256) {
    const int n = std::min(256, total - at);
    std::fill(&buf[0][0], &buf[0][0] + 512, 0.f);
    float *io[2] = {buf[0], buf[1]};
    e.process(io, n);
    for (int c = 0; c < 2; ++c)
      for (int i = 0; i < n; ++i) {
        const float v = buf[c][i];
        if (!std::isfinite(v)) { rmsDb = peakDb = 200; return; }
        peak = std::max(peak, std::fabs(v));
        if (at + i >= from) { sq += double(v) * v; ++cnt; half[at + i >= mid] += double(v) * v; }
      }
  }
  rmsDb = float(10 * std::log10(sq / double(std::max<long long>(1, cnt)) + 1e-20));
  peakDb = float(20 * std::log10(peak + 1e-10f));
  if (growthDb) *growthDb = float(10 * std::log10((half[1] + 1e-20) / (half[0] + 1e-20)));
}

const char *atticRecipeName(int k) {
  if (k >= ArBook && k < AtticRecipes) return recipeBook[k - ArBook].name;
  static const char *n[] = {"SWARM", "CASCADE", "STRIKE", "CLOUD", "SEQUENCE", "TAPE", "RESONANT SAMPLE", "HOLE",
                            "HOLE DRONE", "HOLE HITS", "HOLE PAIR", "HOLE SAMPLE", "CLONE", "CLONE SAMPLE", "CLONE PAIR", "PHASE",
                            "PHASE SAMPLE", "SPACE", "SPACE SAMPLE", "DIST", "DIST SAMPLE", "CRUSH",
                            "CRUSH SAMPLE", "FILTER", "FILTER SAMPLE", "SHIFT", "SHIFT SAMPLE", "FREEZE", "FREEZE SAMPLE",
                            "RINGS", "RINGS SAMPLE", "WARPS", "WARPS SAMPLE", "XR", "XR SAMPLE", "MELT", "MELT SAMPLE", "MINCE", "MINCE SAMPLE", "VIBRA", "VIBRA SAMPLE", "914", "914 SAMPLE", "914 CHASE", "GONG", "GONG SAMPLE", "GONG FACTORY", "PLAITS", "PLAITS CHAIN", "SYNCLA", "SYNCLA CHAIN", "GENDYN", "GENDYN CHAIN"};
  return n[std::clamp(k, 0, int(ArBook) - 1)];
}
bool atticRecipeReady(int k) {
  if ((k == ArSpace || k == ArSpaceSample) && !atticSpaceAvailable()) return false;   // (SpaceFields' data: the owner's Brick only)
  if (k == ArResonantSample || k == ArHoleSample || k == ArCloneSample || k == ArPhaseSample || k == ArSpaceSample || k == ArDistSample || k == ArCrushSample
      || k == ArFilterSample || k == ArShiftSample || k == ArFreezeSample || k == ArRingsSample || k == ArWarpsSample || k == ArXrSample || k == ArMeltSample || k == ArMinceSample || k == ArVibraSample || k == Ar914Sample || k == ArGongSample) return soundPicker && !soundPicker(0).empty();   // (sounds on the card)
  if (k >= ArBook && k < AtticRecipes && std::strncmp(recipeBook[k - ArBook].score, "play", 4) == 0 && std::strncmp(recipeBook[k - ArBook].score, "plaits", 6) != 0) return atticSoundsAvailable();
  return k >= 0 && k < AtticRecipes;
}
int atticRecipeFamily(int k) {
  if (k >= ArBook && k < AtticRecipes) return recipeBook[k - ArBook].family;
  return k == ArSwarm || k == ArCascade || k == ArCloud || k == ArHoleDrone || k == ArPhase || k == ArSpace || k == ArSpaceSample ? AfDrones : AfStudies;
}
const char *atticFamilyName(int f) {
  static const char *n[] = {"STRUCK", "RHYTHM", "LINES", "BROKEN", "GESTURE", "VOICES", "METALS", "GRAINS", "SOUNDS", "DUETS", "STUDIES", "DRONES"};
  return n[std::clamp(f, 0, AtticFamilies - 1)];
}
bool atticRecipeReads(int k) {   // (the tests': every word of its score is one fromBook knows)
  if (k < ArBook || k >= AtticRecipes) return false;
  static const char *manners[] = {"hit", "beat", "line", "weave", "phrase", "swell", "burst", "grain", "chop", "held"};
  std::string word;
  bool first = true, ok = true;
  auto judge = [&] {
    if (word.empty()) return;
    if (word[0] == '?') { ok = ok && !first; word.erase(0, 1); }
    if (!word.empty() && word.back() == '!') word.pop_back();
    if (const auto c = word.find(':'); c != std::string::npos) word.resize(c);
    std::string way;
    if (const auto d = word.find('.'); d != std::string::npos) { way = word.substr(d + 1); word.resize(d); }
    const int kind = Draw::stageKind(word);
    const bool source = word == "any" || (kind >= 0 && atticIsSource(kind));
    ok = ok && (source || kind >= 0 || word == "room" || word == "chase") && (!first || source);
    if (source) { bool known = false; for (const char *m : manners) known = known || way == m; ok = ok && (known || way.empty()); }
    word.clear();
  };
  for (const char *c = recipeBook[k - ArBook].score;; ++c) {
    if (*c && *c != ' ' && *c != '|') { word += *c; continue; }
    judge();
    if (*c != '|') first = false;
    if (!*c) break;
  }
  return ok;
}
namespace {
// A recipe by chance: a family first (drones a few in a hundred), then one of its recipes. Not one of the last ones drawn, nor
// the last two families, as long as there is another.
int pickRecipe(Rng &r, const AtticBudget &b, const AtticPast &past) {
  static const float share[AtticFamilies] = {12, 15, 14, 11, 11, 6, 7, 7, 11, 11, 8, 4};
  for (int strict = 2; strict >= 0; --strict) {
    std::vector<int> of[AtticFamilies];
    for (int k = 0; k < AtticRecipes; ++k) {   // (SPACE and GONG only where they fit, never in a PARLIAMENT seat)
      if (!atticRecipeReady(k) || !recipeFits(k, b)) continue;
      if (strict > 0 && std::find(past.recipes.begin(), past.recipes.end(), k) != past.recipes.end()) continue;
      of[atticRecipeFamily(k)].push_back(k);
    }
    float weight[AtticFamilies], sum = 0;
    for (int f = 0; f < AtticFamilies; ++f) {
      bool late = false;
      for (size_t n = 0; n < 2 && n < past.recipes.size(); ++n) late = late || atticRecipeFamily(past.recipes[past.recipes.size() - 1 - n]) == f;
      weight[f] = of[f].empty() || (strict > 1 && late) ? 0.f : share[f];
      sum += weight[f];
    }
    if (sum <= 0) continue;
    float at = r.uni(0, sum);
    int last = -1;
    for (int f = 0; f < AtticFamilies; ++f) {
      if (weight[f] <= 0) continue;
      last = f;
      if ((at -= weight[f]) < 0) break;
    }
    return of[last][size_t(r.pick(int(of[last].size())))];
  }
  return ArStrike;
}
} // namespace

AtticPatch atticDrawPatch(int &recipe, uint32_t seed, AtticBudget b, const AtticPast &past) {
  Rng r(seed);
  const bool any = recipe < 0 || recipe >= AtticRecipes || !atticRecipeReady(recipe);
  // By chance: a few are drawn (not yet heard, so it costs nothing), and the one with the fewest of the modules there are now is taken.
  AtticPatch first;
  auto choose = [&] {
    int fewest = 1 << 20;
    for (int t = 0; t < (past.kinds.empty() ? 1 : 5) && fewest > 0; ++t) {
      const int k = pickRecipe(r, b, past);
      AtticPatch p;
      Draw d{p, r, k};
      drawRecipe(d);
      int same = 0;
      for (const auto &q : p.chain) same += int(std::count(past.kinds.begin(), past.kinds.end(), q.kind));
      if (same < fewest) { fewest = same; recipe = k; first = std::move(p); }
    }
  };
  if (any) choose();
  AtticPatch best, cheapest, quiet;float cheapestCost = 1e9f, quietAt = -1e9f;bool fits = false;
  int bestOf = recipe, cheapestOf = recipe, quietOf = recipe;
  for (int attempt = 0; attempt < 12; ++attempt) {   // within the CPU budget, and heard: not silent, not running away
    if (any && attempt > 0 && attempt % 4 == 0) choose();   // (this one will not: another)
    AtticPatch p;
    if (any && attempt % 4 == 0) p = std::move(first);
    else { Draw d{p, r, recipe}; drawRecipe(d); }
    connectSources(p, r);
    coverSpeakers(p, b.speakers, r.next(), -1);
    fitBudget(p, b);
    const float cost = atticCost(p, b.channels);
    if (cost > b.cost * 1.001f) {   // (a module that cannot be trimmed below the budget, a GONG in a seat: drawn again)
      if (cost < cheapestCost) { cheapestCost = cost;cheapest = p;cheapestOf = recipe; }
      continue;
    }
    float heard = -1e9f;
    if (atticLevel(p, &heard)) {
      if (heard >= AudibleDb) return p;
      if (heard > quietAt) { quietAt = heard;quiet = p;quietOf = recipe; }   // (hardly there, even at its loudest: drawn again)
      continue;
    }
    best = p;bestOf = recipe;fits = true;
  }
  if (quietAt > -1e8f) { recipe = quietOf; return quiet; }   // (the loudest there was)
  recipe = fits ? bestOf : cheapestOf;
  if (!fits) best = cheapest;
  // none settled: the last one with its loops halved (TIME, PITCH and GAIN feedback, COMB decays)
  for (auto &q : best.chain) {
    if (q.kind == AkTime || q.kind == AkPitch) set(q, "feedback", get(q, "feedback") * 0.5f);
    if (q.kind == AkComb) set(q, "decay_scale", get(q, "decay_scale") * 0.5f);
    if (q.kind == AkHole) set(q, "regen", get(q, "regen") * 0.5f);
    if (q.kind == AkMelt) for (int u = 0; u < atticKind(AkMelt).units; ++u) set(q, "feedback_", get(q, "feedback_", u) * 0.5f, u);
    if (q.kind == AkClone) set(q, "delay_feedback", get(q, "delay_feedback") * 0.5f);
    if (q.kind == AkPhase) { set(q, "a_feedback", get(q, "a_feedback") * 0.5f); set(q, "b_feedback", get(q, "b_feedback") * 0.5f); }
  }
  if (!atticLevel(best)) best.level = -12;
  return best;
}
static void threadUnit(AtticPatch &p, int index, int u, Rng &r, float chance = 0.85f);
AtticPatch atticVaryModulators(const AtticPatch &p, int recipe, uint32_t seed) {
  (void)recipe;
  if (p.mods.empty()) return p;
  return keepLoudness(p, [&](uint32_t t) {
    Rng r(seed + t * 0x9e3779b9u);
    AtticPatch q = p;
    for (size_t m = 0; m < q.mods.size(); ++m) varyModulator(q, int(m), r, RandomAmount);
    for (size_t i = 0; i < q.chain.size(); ++i)   // (units added since the draw: the threads reach them too)
      for (int u = 0; u < atticKind(q.chain[i].kind).units; ++u) if (atticUnitOn(q.chain[i], u)) threadUnit(q, int(i), u, r);
    varyWires(q, r);
    return q;
  });
}
AtticPatch atticVary(const AtticPatch &p, int recipe, uint32_t seed) {
  (void)recipe;
  return keepLoudness(p, [&](uint32_t t) {
    Rng r(seed + t * 0x9e3779b9u);
    AtticPatch q = p;
    for (auto &x : q.chain) randomizeProcessor(x, r, RandomAmount);
    for (size_t m = 0; m < q.mods.size(); ++m) varyModulator(q, int(m), r, RandomAmount);
    for (size_t i = 0; i < q.chain.size(); ++i)   // (units added since the draw: the threads reach them too)
      for (int u = 0; u < atticKind(q.chain[i].kind).units; ++u) if (atticUnitOn(q.chain[i], u)) threadUnit(q, int(i), u, r);
    varyWires(q, r);
    return q;
  });
}
static void unitOfSlot(const AtticKindDef &D, int slot, int &param, int &unit);
namespace {
void redrawProcessorOnce(AtticPatch &p, int recipe, int index, uint32_t seed, AtticBudget b, int newKind = -1) {
  if (index < 0 || size_t(index) >= p.chain.size()) return;
  Rng r(seed);
  const AtticProcessor was = p.chain[size_t(index)];
  if (newKind >= 0) p.chain[size_t(index)].kind = newKind;   // (a replacement: drawn below as one of its new kind)
  // draw a whole patch of the recipe and take a processor of the same kind from it if there is one; else draw one
  int k = recipe;
  AtticPatch donor;
  Draw dd{donor, r, k < 0 ? ArSwarm : k};
  drawRecipe(dd);
  const int kind = p.chain[size_t(index)].kind;
  int from = -1;
  for (size_t i = 0; i < donor.chain.size(); ++i) if (donor.chain[i].kind == kind) { from = int(i); break; }
  AtticPatch scratch;
  Draw d{scratch, r, k};
  AtticProcessor fresh;
  if (from >= 0) fresh = donor.chain[size_t(from)];
  else switch (kind) {
    case AkGen: fresh = d.gen(r.range(2, 10), 30, 110, false); break;
    case AkComb: fresh = d.comb(r.range(3, 9), 30, 100); break;
    case AkBand: fresh = d.band(r.range(2, 8)); break;
    case AkPitch: fresh = d.pitch(r.range(2, 4), 0.7f); break;
    case AkTime: fresh = d.time(r.range(2, 10), 0.4f); break;
    case AkHole: fresh = d.hole(-1, 0.4f); break;
    case AkClone: fresh = d.clone(); break;
    case AkPhase: fresh = d.phase(); break;
    case AkSpace: fresh = d.spaceFields(); break;
    case AkDist: fresh = d.dist(); break;
    case AkCrush: fresh = d.crush(); break;
    case AkFilter: fresh = d.filter(); break;
    case AkShift: fresh = d.shift(); break;
    case AkFreeze: fresh = d.freeze(); break;
    case AkRings: fresh = d.rings(); break;
    case AkWarps: fresh = d.warps(); break;
    case AkXr: fresh = d.xr(); break;
    case AkMelt: fresh = d.melt(); break;
    case AkMince: fresh = d.mince(atticSoundsAvailable() && r.chance(0.2f)); break;
    case AkVibra: fresh = d.vibra(); break;
    case Ak914: fresh = d.bank(); break;
    case AkGong: fresh = d.gong(); break;
    case AkPlaits: fresh = d.plaits(); break;
    case AkSyncla: case AkGendyn: fresh = d.instruments(kind); break;
    case AkPlay: fresh = d.play(r.range(2, 10)); break;
    default: fresh = d.gain(r.uni(-30, -6)); break;
  }
  if (kind == AkPlay && fresh.source.empty()) fresh.source = p.chain[size_t(index)].source;
  if (const int to = atticModuleSend(kind), of = atticModuleSend(was.kind); to >= 0)   // (a source drawn again keeps the SEND set on it; a new one has none)
    fresh.v[size_t(atticSlot(atticKind(kind), to))] = of >= 0 ? was.v[size_t(atticSlot(atticKind(was.kind), of))] : 0.f;
  p.chain[size_t(index)] = fresh;
  connectSources(p, r, index);   // (a source drawn after the start: it meets what reaches it)
  fitBudget(p, b);
  // what the right stick moves here: let go in another kind, and on the units now off
  {
    const auto &D = atticKind(kind);
    p.stick.erase(std::remove_if(p.stick.begin(), p.stick.end(), [&](const AtticStickTarget &t) {
      if (t.target != index) return false;
      if (was.kind != kind) return true;
      int pi, u; unitOfSlot(D, t.slot, pi, u);
      return pi >= 0 && !atticUnitOn(p.chain[size_t(index)], u);
    }), p.stick.end());
  }
  // its wires: the old ones go; the donor's into it come along, with the modulators they come from. A plain one is mapped onto one
  // of its kind here; what keeps time, or is moved by others, comes whole, with what moves it, in the place of one that moved only
  // this processor, or beside the rest.
  std::vector<char> fed(p.mods.size(), 0);   // (what moved it, at first hand or through another)
  for (bool more = true; more;) {
    more = false;
    for (const auto &w : p.wires)
      if (w.source >= 0 && size_t(w.source) < fed.size() && !fed[size_t(w.source)] && (w.toMod ? size_t(w.target) < fed.size() && fed[size_t(w.target)] : w.target == index)) { fed[size_t(w.source)] = 1; more = true; }
  }
  p.wires.erase(std::remove_if(p.wires.begin(), p.wires.end(), [&](const AtticWire &w) { return !w.toMod && w.target == index; }), p.wires.end());
  for (bool more = true; more;) {   // (but not what moves something else as well)
    more = false;
    for (const auto &w : p.wires)
      if (w.source >= 0 && size_t(w.source) < fed.size() && fed[size_t(w.source)] && !(w.toMod && size_t(w.target) < fed.size() && fed[size_t(w.target)])) { fed[size_t(w.source)] = 0; more = true; }
  }
  if (from >= 0) {
    std::vector<int> brought(donor.mods.size(), -2);   // (-2: not asked for yet; -1: no place for it)
    std::function<int(int)> bring = [&](int dm) {
      int &at = brought[size_t(dm)];
      if (at != -2) return at;
      at = -1;
      const auto &m = donor.mods[size_t(dm)];
      bool whole = keepsTime(donor, dm);
      for (const auto &w : donor.wires) whole = whole || (w.toMod && w.target == dm);
      if (!whole)
        for (size_t k = 0; k < p.mods.size(); ++k) if (p.mods[k].kind == m.kind && !(k < fed.size() && fed[k])) { at = int(k); if (r.chance(0.5f)) break; }
      if (at >= 0) return at;
      for (size_t k = 0; k < fed.size() && at < 0; ++k)
        if (fed[k]) {
          fed[k] = 0; at = int(k);
          const int id = p.mods[k].id;
          p.mods[k] = m; p.mods[k].id = id;
          p.wires.erase(std::remove_if(p.wires.begin(), p.wires.end(), [&](const AtticWire &w) { return w.source == int(k) || (w.toMod && w.target == int(k)); }), p.wires.end());
        }
      if (at < 0 && int(p.mods.size()) < AtticModsMax) {
        int id = 0;
        for (const auto &x : p.mods) id = std::max(id, x.id);
        p.mods.push_back(m); p.mods.back().id = id + 1; at = int(p.mods.size()) - 1;
      }
      if (at < 0) return at;
      const int here = at;
      for (const auto &w : donor.wires) {
        if (!w.toMod || w.target != dm) continue;
        const int src = bring(w.source);
        if (src < 0 || src == here || int(p.wires.size()) >= AtticWiresMax) continue;
        AtticWire x = w;
        x.source = int8_t(src); x.target = int8_t(here);
        p.wires.push_back(x);
      }
      return here;
    };
    for (const auto &w : donor.wires) {
      if (w.toMod || w.target != from || stickHolds(p, index, w.slot)) continue;
      const int src = bring(w.source);
      if (src < 0 || int(p.wires.size()) >= AtticWiresMax) continue;
      AtticWire x = w;
      x.source = int8_t(src);
      x.target = int8_t(index);
      p.wires.push_back(x);
    }
  }
  // a source drawn shut whose strikes found no place among the modulators: open, rather than never heard
  if (atticIsSource(kind)) {
    auto &q = p.chain[size_t(index)];
    const int gi = paramIdx(kind, "gain_");
    for (int u = 0; u < atticKind(kind).units; ++u) {
      const int sl = slotOf(kind, "gain_", u);
      if (!atticUnitOn(q, u) || gi < 0 || q.v[size_t(sl)] > atticKind(kind).params[gi].min || stickHolds(p, index, sl)) continue;
      bool moved = false;
      for (const auto &w : p.wires) moved = moved || (!w.toMod && w.target == index && w.slot == sl);
      if (!moved) set(q, "gain_", kind == AkGen ? -12.f : -6.f, u);
    }
  }
  if (b.speakers > 2) { coverSpeakers(p, b.speakers, r.next(), index); fitBudget(p, b); }   // (its wires in: the new units get theirs)
}
void redrawModulatorOnce(AtticPatch &p, int recipe, int index, uint32_t seed);
} // namespace
void atticRedrawProcessor(AtticPatch &p, int recipe, int index, uint32_t seed, AtticBudget b) {
  if (index < 0 || size_t(index) >= p.chain.size()) return;
  p = keepLoudness(p, [&](uint32_t t) { AtticPatch q = p; redrawProcessorOnce(q, recipe, index, seed + t * 0x9e3779b9u, b); return q; });
}
bool atticReplaceProcessor(AtticPatch &p, int recipe, int index, uint32_t seed, AtticBudget b, int kind) {
  if (index < 0 || size_t(index) >= p.chain.size()) return false;
  const int was = p.chain[size_t(index)].kind;
  std::vector<int> kinds;
  if (kind >= 0 && kind < AtticKinds) { if (kind != was) kinds.push_back(kind); }   // (the picker: the owner's choice)
  else {
    // AUTO: another kind in the same role: a source (GEN, PLAITS, SYNCLA, GENDYN, PLAY: PLAY only with sounds on the card) for a source, an
    // effect (COMB, BAND, PITCH, TIME, GAIN) for an effect
    const bool source = atticIsSource(was);
    if (source) { for (int k : {AkGen, AkPlay, AkPlaits, AkSyncla, AkGendyn}) if (k != was && (k != AkPlay || atticSoundsAvailable())) kinds.push_back(k); }
    else for (int k : {AkComb, AkBand, AkPitch, AkTime, AkGain, AkHole, AkClone, AkPhase, AkSpace, AkDist, AkCrush, AkFilter, AkShift, AkFreeze, AkRings, AkWarps, AkXr, AkMelt, AkMince, AkVibra, Ak914, AkGong})
      if (k != was && (k != AkSpace || spaceFits(b)) && (k != AkGong || gongFits(b))) kinds.push_back(k);
  }
  if (kinds.empty()) return false;
  Rng pick(seed ^ 0x51ed270bu);
  const int to = kinds[size_t(pick.range(0, int(kinds.size()) - 1))];
  auto make = [&](uint32_t t) {
    AtticPatch q = p;
    redrawProcessorOnce(q, recipe, index, seed + t * 0x9e3779b9u, b, to);
    return q;
  };
  AtticPatch q = keepLoudness(p, make, kind >= 0);
  if (kind >= 0 && q.chain[size_t(index)].kind == was) q = make(0);   // (the owner's choice stands, heard or not)
  p = std::move(q);
  return p.chain[size_t(index)].kind != was;
}
bool atticAddProcessor(AtticPatch &p, int recipe, int kind, uint32_t seed, AtticBudget b) {
  if (int(p.chain.size()) >= AtticManualMax || kind < 0 || kind >= AtticKinds) return false;
  const size_t n = p.chain.size();
  auto make = [&](uint32_t t) {
    AtticPatch q = p;
    AtticProcessor x;
    x.kind = kind;
    q.chain.push_back(x);
    redrawProcessorOnce(q, recipe, int(n), seed + t * 0x9e3779b9u, b, kind);
    return q;
  };
  AtticPatch q = keepLoudness(p, make, true);
  if (q.chain.size() == n) q = make(0);   // (nothing heard yet, an effect with no source before it: added all the same)
  p = std::move(q);
  return true;
}
// A slot's parameter and unit (-1, -1: none of this kind's unit values).
static void unitOfSlot(const AtticKindDef &D, int slot, int &param, int &unit) {
  param = unit = -1;
  for (int i = 0; i < D.count; ++i)
    if (D.params[i].flags & ApfUnit)
      for (int u = 0; u < D.units; ++u) if (atticSlot(D, i, u) == slot) { param = i; unit = u; return; }
}
// The threads into one unit's values: every modulator already moving that value on other units of the module moves
// it on unit u too (polyadic: its own depth, near theirs). With none on the module at all, now and then a thread from
// a modulator there is.
static void threadUnit(AtticPatch &p, int index, int u, Rng &r, float chance) {
  const auto &D = atticKind(p.chain[size_t(index)].kind);
  struct Group { int source, param; float sum; int n; bool has, exact; };
  std::vector<Group> gs;
  for (const auto &w : p.wires) {
    if (w.toMod || w.target != index) continue;
    int pi, wu; unitOfSlot(D, w.slot, pi, wu);
    if (pi < 0) continue;
    Group *g = nullptr;
    for (auto &x : gs) if (x.source == w.source && x.param == pi) g = &x;
    if (!g) { gs.push_back({w.source, pi, 0, 0, false, tunes(p, w)}); g = &gs.back(); }
    g->sum += w.scale; ++g->n;
    if (wu == u) g->has = true;
  }
  for (const auto &g : gs) {
    if (g.has || stickHolds(p, index, atticSlot(D, g.param, u)) || int(p.wires.size()) >= AtticWiresMax || (!g.exact && !r.chance(chance))) continue;
    const float m = g.sum / float(g.n);
    AtticWire w;
    w.source = int8_t(g.source); w.target = int8_t(index); w.slot = int16_t(atticSlot(D, g.param, u));
    w.scale = g.exact ? m : std::clamp(m + r.uni(-0.15f, 0.15f) * std::fabs(m), -2.f, 2.f);   // (a figure's notes: to the semitone)
    p.wires.push_back(w);
  }
  // none on its units: a modulator (one already on this module, else any) on the unit's level or place
  if (gs.empty() && !p.mods.empty() && int(p.wires.size()) < AtticWiresMax && r.chance(chance)) {
    std::vector<int> here;
    for (const auto &w : p.wires) if (!w.toMod && w.target == index) here.push_back(w.source);
    const int m = here.empty() ? r.pick(int(p.mods.size())) : here[size_t(r.pick(int(here.size())))];
    const auto fp = atticFieldParams(p.chain[size_t(index)].kind);
    const bool level = fp.y >= 0 && (fp.x < 0 || p.chain[size_t(index)].kind == AkPlaits || atticIsVault(p.chain[size_t(index)].kind) || r.chance(0.6f));   // (PLAITS, SYNCLA, GENDYN: never their notes)
    const int pi = level ? fp.y : fp.x;
    if (pi < 0 || stickHolds(p, index, atticSlot(D, pi, u))) return;
    AtticWire w;
    w.source = int8_t(m); w.target = int8_t(index); w.slot = int16_t(atticSlot(D, pi, u));
    w.scale = level ? r.uni(0.3f, 0.8f) : r.uni(0.01f, 0.08f) * (r.chance(0.3f) ? -1.f : 1.f);
    p.wires.push_back(w);
  }
}
// More than two speakers: units switched on until each speaker has one of its own (attic_recipes.hpp). Returns
// nothing; the caller fits the budget and settles the level.
static void coverSpeakers(AtticPatch &p, int speakers, uint32_t seed, int only) {
  const int C = std::clamp(speakers, 1, 8);
  if (C <= 2) return;   // (stereo: the draws as they always were)
  Rng r(seed ^ 0x6c8e9cf5u);
  for (size_t i = 0; i < p.chain.size(); ++i) {
    if (only >= 0 && int(i) != only) continue;
    auto &x = p.chain[i];
    if (x.kind == AkGain || x.kind == AkSpace) continue;   // (SPACE: two channels at most, owner)
    const auto &D = atticKind(x.kind);
    const auto fp = atticFieldParams(x.kind);
    if (D.units <= 1 || fp.active < 0) continue;
    const bool pairs = x.kind == AkClone || x.kind == AkPhase || x.kind == AkXr || x.kind == AkMelt || x.kind == AkMince || x.kind == AkGong;   // (a unit on a pair of channels)
    const int want = std::min(D.units, pairs ? (C + 1) / 2 : C);
    std::vector<int> on;
    for (int u = 0; u < D.units; ++u) if (atticUnitOn(x, u)) on.push_back(u);
    if (on.empty()) continue;
    const size_t had = on.size();
    for (int u = 0; u < D.units && int(on.size()) < want; ++u) {
      if (atticUnitOn(x, u)) continue;
      const int from = on[size_t(r.pick(int(had)))];   // (one of the units drawn lends its values)
      for (int k = 0; k < D.count; ++k)
        if (D.params[k].flags & ApfUnit) x.v[size_t(atticSlot(D, k, u))] = x.v[size_t(atticSlot(D, k, from))];
      x.v[size_t(atticSlot(D, fp.active, u))] = 1;
      if (x.kind == AkPlaits) {   // (a Plaits of its own, its model too, around the lender's note)
        AtticPatch scratch;
        Draw fresh{scratch, r, int(ArPlaits)};
        fresh.root = get(x, "pitch_", from);
        fresh.plaitsUnit(x, u, want);
      } else if (atticIsVault(x.kind)) {   // (likewise an instrument with its own patch)
        AtticPatch scratch;
        Draw fresh{scratch, r, int(ArSyncla)};
        fresh.root = get(x, "pitch_", from);
        fresh.vaultUnit(x, u, want);
      } else if (fp.x >= 0) {   // its place moved a little: a voice of its own, not a copy
        const auto &px = D.params[fp.x];
        const size_t sl = size_t(atticSlot(D, fp.x, u));
        x.v[sl] = atticFromNorm(px, std::clamp(atticToNorm(px, x.v[sl]) + r.uni(-0.08f, 0.08f), 0.f, 1.f));
      }
      on.push_back(u);
      threadUnit(p, int(i), u, r, 0.85f);
    }
  }
}
void atticCoverSpeakers(AtticPatch &p, int speakers, uint32_t seed, AtticBudget b, int only) {
  if (speakers <= 2) return;
  auto sourceUnits = [&] { int n = 0; for (const auto &q : p.chain) if (atticIsSource(q.kind)) n += units(q); return n; };
  const int before = sourceUnits();
  coverSpeakers(p, speakers, seed, only);
  b.speakers = speakers;
  fitBudget(p, b);
  const int after = sourceUnits();
  if (before > 0 && after > before) p.level -= 10.f * std::log10(float(after) / float(before));   // (more voices, as loud)
}
bool atticAddUnit(AtticPatch &p, int recipe, int index, uint32_t seed, AtticBudget b) {
  if (index < 0 || size_t(index) >= p.chain.size()) return false;
  const int kind = p.chain[size_t(index)].kind;
  const auto &D = atticKind(kind);
  const auto fp = atticFieldParams(kind);
  const int act = fp.active;
  if (D.units <= 0 || act < 0) return false;
  int u = -1;
  for (int k = 0; k < D.units; ++k) if (!atticUnitOn(p.chain[size_t(index)], k)) { u = k; break; }
  if (u < 0) return false;
  auto make = [&](uint32_t t) {
    AtticPatch q = p;
    Rng r(seed ^ (t * 0x85ebca6bu) ^ 0x2f6b1d3u);
    // a donor: this module drawn afresh in the recipe; one of its units on lends the new unit its values
    AtticPatch d = p;
    redrawProcessorOnce(d, recipe, index, seed + t * 0x9e3779b9u, AtticBudget{}, kind);
    const auto &f = d.chain[size_t(index)];
    std::vector<int> donors, mine;
    for (int k = 0; k < D.units; ++k) if (atticUnitOn(f, k)) donors.push_back(k);
    for (int k = 0; k < D.units; ++k) if (atticUnitOn(p.chain[size_t(index)], k)) mine.push_back(k);
    for (size_t i = donors.size(); i > 1; --i) std::swap(donors[i - 1], donors[size_t(r.pick(int(i)))]);
    auto &x = q.chain[size_t(index)];
    const int from = donors.empty() ? u : donors[0];
    for (int i = 0; i < D.count; ++i)
      if (D.params[i].flags & ApfUnit) x.v[size_t(atticSlot(D, i, u))] = f.v[size_t(atticSlot(D, i, from))];
    x.v[size_t(atticSlot(D, act, u))] = 1;
    // its place across the field: a donor's that stands clear of the units there, now and then anywhere
    if (fp.x >= 0) {
      const auto &px = D.params[fp.x];
      auto clear = [&](float &n) {   // (a stepped value, CLONE's SIZE: judged where it lands)
        n = atticToNorm(px, atticFromNorm(px, n));
        for (int k : mine) if (std::fabs(atticToNorm(px, x.v[size_t(atticSlot(D, fp.x, k))]) - n) < 0.04f) return false;
        return true;
      };
      float n = -1;
      if (!r.chance(0.3f))
        for (int k : donors) { float c = atticToNorm(px, f.v[size_t(atticSlot(D, fp.x, k))]); if (clear(c)) { n = c; break; } }
      for (int tries = 0; n < 0 && tries < 16; ++tries) { float c = r.uni(0.05f, 0.95f); if (clear(c) || tries == 15) n = c; }
      x.v[size_t(atticSlot(D, fp.x, u))] = atticFromNorm(px, n);
    }
    // its height: near the units already heard (a gated module's units wait, closed, for their strikes)
    if (fp.y >= 0 && !mine.empty()) {
      const auto &py = D.params[fp.y];
      const float ref = x.v[size_t(atticSlot(D, fp.y, mine[size_t(r.pick(int(mine.size())))]))];
      float v = ref;
      if (ref > py.min + 0.25f * (py.max - py.min) && ref > -60) {
        const float n = std::clamp(atticToNorm(py, ref) + r.uni(-0.12f, 0.1f), 0.05f, 1.f);
        v = atticFromNorm(py, n);
      }
      x.v[size_t(atticSlot(D, fp.y, u))] = v;
    }
    if (fp.spread >= 0) { const auto &ps = D.params[fp.spread]; x.v[size_t(atticSlot(D, fp.spread, u))] = atticFromNorm(ps, r.uni(0, 1)); }
    if (atticIsVault(kind)) {   // (a patch none of the units here has)
      auto had = [&] { for (int k : mine) if (std::lround(get(x, "patch_", k)) == std::lround(get(x, "patch_", u))) return true; return false; };
      if (had()) { AtticPatch scratch; Draw other{scratch, r, int(ArSyncla)}; other.root = get(f, "pitch_", from); set(x, "active_", 0, u); other.vaultUnit(x, u, int(mine.size()) + 1); set(x, "active_", 1, u); }
    }
    if (kind == AkPlaits || atticIsVault(kind)) {   // (the note drawn with its model or patch, moved by octaves and fifths till it stands clear; and strikes no closer for all the units there are now)
      const float drawn = atticIsVault(kind) ? std::round(get(f, "pitch_", from)) : get(f, "pitch_", from);
      float at = drawn, far = -1;
      for (float by : {0.f, 12.f, -12.f, 7.f, -5.f, 19.f, -17.f, 24.f, -24.f, 5.f, -7.f}) {
        const float c = drawn + by;
        if (by != 0 && (c < 26 || c > 84)) continue;
        float near = 1e9f;
        for (int k : mine) near = std::min(near, std::fabs(get(x, "pitch_", k) - c));
        if (near > far) { far = near; at = c; }
        if (near >= 4) { at = c; break; }
      }
      set(x, "pitch_", at, u);
      set(x, "every_", std::max(get(x, "every_", u), 0.3f * float(mine.size() + 1)), u);
    }
    threadUnit(q, index, u, r, 1);
    return q;
  };
  AtticPatch q = keepLoudness(p, make, true);
  if (!atticUnitOn(q.chain[size_t(index)], u)) q = make(0);   // (asked for: added, heard or not)
  (void)b;
  p = std::move(q);
  return true;
}
bool atticRemoveUnit(AtticPatch &p, int index, uint32_t seed) {
  if (index < 0 || size_t(index) >= p.chain.size()) return false;
  auto &x = p.chain[size_t(index)];
  const auto &D = atticKind(x.kind);
  const int act = atticFieldParams(x.kind).active;
  if (D.units <= 0 || act < 0) return false;
  std::vector<int> on;
  for (int k = 0; k < D.units; ++k) if (atticUnitOn(x, k)) on.push_back(k);
  if (on.size() <= 1) return false;
  Rng r(seed);
  const int u = on[size_t(r.pick(int(on.size())))];
  x.v[size_t(atticSlot(D, act, u))] = 0;
  // its wires go (a modulator on a switched-off unit moves nothing)
  std::vector<int> slots;
  for (int i = 0; i < D.count; ++i) if (D.params[i].flags & ApfUnit) slots.push_back(atticSlot(D, i, u));
  p.wires.erase(std::remove_if(p.wires.begin(), p.wires.end(), [&](const AtticWire &w) {
    return !w.toMod && w.target == index && std::find(slots.begin(), slots.end(), int(w.slot)) != slots.end(); }), p.wires.end());
  p.stick.erase(std::remove_if(p.stick.begin(), p.stick.end(), [&](const AtticStickTarget &t) {
    return t.target == index && std::find(slots.begin(), slots.end(), int(t.slot)) != slots.end(); }), p.stick.end());
  atticLevel(p);
  return true;
}
bool atticRemoveProcessor(AtticPatch &p, int index) {
  if (index < 0 || size_t(index) >= p.chain.size()) return false;   // (down to none: the + tile builds it again)
  p.chain.erase(p.chain.begin() + index);
  // its wires go; the ones into processors after it follow them down
  p.wires.erase(std::remove_if(p.wires.begin(), p.wires.end(), [&](const AtticWire &w) { return !w.toMod && w.target == index; }), p.wires.end());
  for (auto &w : p.wires) if (!w.toMod && w.target > index) --w.target;
  p.stick.erase(std::remove_if(p.stick.begin(), p.stick.end(), [&](const AtticStickTarget &t) { return t.target == index; }), p.stick.end());
  for (auto &t : p.stick) if (t.target > index) --t.target;
  atticLevel(p);
  return true;
}
namespace {
AtticModulator drawModulator(int kind, Rng &r, int recipe);
void drawThreads(AtticPatch &p, int m, Rng &r, int recipe, int target);
} // namespace
bool atticAddModulator(AtticPatch &p, int recipe, int kind, int target, uint32_t seed) {
  if (int(p.mods.size()) >= AtticModsMax || kind < 0 || kind >= AtticModKinds || p.chain.empty()) return false;
  const size_t n = p.mods.size();
  auto make = [&](uint32_t t) {
    AtticPatch q = p;
    Rng r(seed + t * 0x9e3779b9u);
    AtticModulator m = drawModulator(kind, r, recipe);
    int id = 0;
    for (const auto &x : q.mods) id = std::max(id, x.id);
    m.id = id + 1;
    q.mods.push_back(m);
    drawThreads(q, int(n), r, recipe, target);
    return q;
  };
  AtticPatch q = keepLoudness(p, make, true);
  if (q.mods.size() == n) { q = make(0); atticLevel(q); }   // (none settled: the owner's + stands all the same, as a module's)
  p = std::move(q);
  return p.mods.size() > n;
}
bool atticRemoveModulator(AtticPatch &p, int index) {
  if (index < 0 || size_t(index) >= p.mods.size()) return false;
  p.mods.erase(p.mods.begin() + index);
  // its wires go (from it, and into it from other modulators); the rest follow the numbers down
  p.wires.erase(std::remove_if(p.wires.begin(), p.wires.end(), [&](const AtticWire &w) { return w.source == index || (w.toMod && w.target == index); }), p.wires.end());
  for (auto &w : p.wires) { if (w.source > index) --w.source; if (w.toMod && w.target > index) --w.target; }
  atticLevel(p);
  return true;
}
void atticMoveProcessor(AtticPatch &p, int from, int to) {
  const int n = int(p.chain.size());
  if (from < 0 || to < 0 || from >= n || to >= n || from == to) return;
  std::swap(p.chain[size_t(from)], p.chain[size_t(to)]);
  for (auto &w : p.wires)
    if (!w.toMod) { if (w.target == from) w.target = int8_t(to); else if (w.target == to) w.target = int8_t(from); }
  for (auto &t : p.stick) { if (t.target == from) t.target = int8_t(to); else if (t.target == to) t.target = int8_t(from); }
}
AtticPatch atticDrawPatchKinds(int &recipe, uint32_t seed, const std::vector<int> &kinds, AtticBudget b) {
  if (kinds.empty()) return atticDrawPatch(recipe, seed, b);
  Rng r(seed);
  if (recipe < 0 || recipe >= AtticRecipes || !atticRecipeReady(recipe)) recipe = pickRecipe(r, b, {});
  AtticPatch best;
  float bestHeard = -1e30f;
  for (int attempt = 0; attempt < 4; ++attempt) {   // each processor as the recipe draws its kind, modulators with it
    AtticPatch p;
    for (int k : kinds) { AtticProcessor x; x.kind = k; p.chain.push_back(x); }
    for (size_t i = 0; i < p.chain.size(); ++i) redrawProcessorOnce(p, recipe, int(i), r.next(), b, kinds[i]);
    connectSources(p, r);
    fitBudget(p, b);
    float heard = -1e9f;
    if (!atticLevel(p, &heard)) { if (best.chain.empty()) { best = p; best.level = -12; } continue; }
    if (heard >= -27) return p;
    if (heard > bestHeard) { bestHeard = heard; best = p; }
  }
  return best;
}
void atticRedrawModulator(AtticPatch &p, int recipe, int index, uint32_t seed) {
  if (index < 0 || size_t(index) >= p.mods.size()) return;
  p = keepLoudness(p, [&](uint32_t t) { AtticPatch q = p; redrawModulatorOnce(q, recipe, index, seed + t * 0x9e3779b9u); return q; });
}
namespace {
// A modulator of `kind` as the recipes draw one (its values only).
AtticModulator drawModulator(int kind, Rng &r, int recipe) {
  AtticPatch scratch;
  Draw d{scratch, r, recipe};
  int fresh;
  switch (kind) {
    case AmPeak: fresh = d.peak(0.05f, 3, r.uni(0.3f, 1), r.range(1, 6), true); break;
    case AmControl: fresh = d.control(r.uni(-1, 1), r.logUni(0.05f, 4), r.chance(0.3f) ? r.uni(0.3f, 0.9f) : 0); break;
    // (Attic for iOS's own: drawn only when one is added by hand, or drawn anew; the recipes keep to Atelier's three)
    case AmLfo: {
      fresh = d.mod(AmLfo); auto &m = d.M(fresh);
      setMod(m, "rate", r.logUni(0.03f, r.chance(0.2f) ? 12.f : 2.f));
      setMod(m, "wave", float(r.range(0, 4)));
      setMod(m, "amp", r.uni(0.5f, 1));
      setMod(m, "phase", r.uni(0, 1));
      setMod(m, "spread", r.chance(0.5f) ? r.uni(0.2f, 1) : 0.f);
      break;
    }
    case AmFollow: {
      fresh = d.mod(AmFollow); auto &m = d.M(fresh);
      setMod(m, "amp", r.chance(0.3f) ? -r.uni(0.4f, 1) : r.uni(0.4f, 1));
      setMod(m, "floor", r.uni(-60, -30));
      setMod(m, "attack", r.logUni(0.003f, 0.2f));
      setMod(m, "release", r.logUni(0.05f, 1.5f));
      break;
    }
    case AmSteps: {
      fresh = d.mod(AmSteps); auto &m = d.M(fresh);
      setMod(m, "rate", r.logUni(0.2f, 8));
      setMod(m, "count", float(r.range(3, 8)));
      setMod(m, "glide", r.chance(0.5f) ? 0.f : r.uni(0.1f, 0.7f));
      setMod(m, "amp", r.uni(0.5f, 1));
      const bool levels = r.chance(0.4f);   // (now and then a few levels only: a figure rather than a scatter)
      for (int k = 1; k <= 8; ++k) {
        const std::string id = "step_" + std::to_string(k);
        setMod(m, id.c_str(), levels ? float(r.range(-2, 2)) / 2 : r.uni(-1, 1));
      }
      break;
    }
    case AmChaos: {
      fresh = d.mod(AmChaos); auto &m = d.M(fresh);
      setMod(m, "speed", r.logUni(0.05f, 3));
      setMod(m, "amp", r.uni(0.4f, 1));
      setMod(m, "chaos", r.uni(0, 1));
      break;
    }
    default: fresh = d.agitation(0.02f, r.chance(0.2f) ? 60.f : 3.f); break;
  }
  return scratch.mods[size_t(fresh)];
}
// Modulator m's threads drawn anew: its old wires into processors go; new ones into one processor (`target`, or any),
// one of the values that kind moves musically, on between one and all of its active units (a GAIN: its one value);
// sometimes a second value of the same processor too. Depths as the recipes give them.
// What the right stick moves is left alone: other units, another value, or another processor when all of this one is held.
struct ThreadTarget { const char *id; float lo, hi; bool peakGain; };
std::vector<ThreadTarget> threadTargets(const AtticProcessor &q) {
  std::vector<ThreadTarget> ts;
  switch (q.kind) {
    case AkGen: ts = {{"gain_", 0.4f, 1, true}, {"freq_", 0.003f, 0.03f, false}, {"spread_", 0.4f, 1, false}}; break;
    case AkComb: ts = {{"gain_", 0.3f, 0.9f, true}, {"pitch_", 0.01f, 0.06f, false}, {"decay_", 0.1f, 0.5f, false}}; break;
    case AkBand: ts = {{"gain_", 0.3f, 0.8f, true}, {"pitch_", 0.02f, 0.1f, false}, {"width_", 0.2f, 0.6f, false}}; break;
    case AkPitch: ts = {{"pitch_", 0.02f, 0.12f, false}, {"delay_", 0.05f, 0.3f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case AkTime: ts = {{"delay_", 0.1f, 0.4f, false}, {"gain_", 0.3f, 0.8f, true}, {"cutoff_", 0.1f, 0.4f, false}}; break;
    case AkHole:   // (CACTUS jumps its play head on any time change: its speeds move instead)
      ts = {{get(q, "algorithm") == 2 ? "speed_" : "delay_", 0.02f, 0.12f, false}, {"gain_", 0.3f, 0.8f, true}, {"spread_", 0.2f, 0.6f, false}};
      break;
    case AkPlay: ts = {{"start_", 0.02f, 0.2f, false}, {"gain_", 0.3f, 0.9f, true}, {"pitch_", 0.01f, 0.05f, false}}; break;
    case AkPhase: ts = {{"gen1_rate_", 0.05f, 0.2f, false}, {"depth_a_", 0.05f, 0.3f, false}, {"gain_", 0.2f, 0.6f, true}}; break;
    case AkClone: ts = {{"pan_", 0.1f, 0.5f, false}, {"gain_", 0.2f, 0.6f, true}, {"selected_", 0.1f, 0.4f, false}}; break;
    case AkDist: ts = {{"pitch_", 0.02f, 0.1f, false}, {"drive_", 0.1f, 0.4f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case AkCrush: ts = {{"rate_", 0.05f, 0.25f, false}, {"bits_", 0.05f, 0.25f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case AkFilter: ts = {{"pitch_", 0.05f, 0.2f, false}, {"res_", 0.05f, 0.2f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case AkShift: ts = {{"hz_", 0.03f, 0.15f, false}, {"side_", 0.1f, 0.4f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case AkFreeze: ts = {{"smear_", 0.05f, 0.2f, false}, {"shift_", 0.02f, 0.08f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case AkRings: ts = {{"brightness_", 0.1f, 0.3f, false}, {"damping_", 0.03f, 0.1f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case AkWarps: ts = {{"algo_", 0.1f, 0.3f, false}, {"timbre_", 0.1f, 0.3f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case AkXr: ts = {{"mix_", 0.1f, 0.3f, false}, {"density_", 0.05f, 0.2f, false}, {"pan_", 0.1f, 0.4f, false}}; break;
    case AkMelt: ts = {{"delay_", 0.02f, 0.12f, false}, {"freq_", 0.05f, 0.25f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case AkMince: ts = {{"freq_", 0.05f, 0.3f, false}, {"amp_", 0.05f, 0.3f, false}, {"depth_", 0.2f, 0.6f, false}}; break;
    case AkVibra: ts = {{"brightness_", 0.1f, 0.3f, false}, {"decay_", 0.05f, 0.2f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case Ak914: ts = {{"gain_", 0.2f, 0.6f, true}}; break;
    case AkPlaits: ts = {{"timbre_", 0.1f, 0.35f, false}, {"morph_", 0.1f, 0.35f, false}, {"decay_", 0.05f, 0.2f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case AkSyncla: ts = {{"fm_", 0.15f, 0.5f, false}, {"decay_", 0.1f, 0.3f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case AkGendyn: ts = {{"steps_", 0.15f, 0.5f, false}, {"tear_", 0.05f, 0.25f, false}, {"gain_", 0.3f, 0.8f, true}}; break;
    case AkGong: ts = {{"drive_", 0.05f, 0.25f, false}, {"wet_", 0.03f, 0.12f, false}, {"modulation_", 0.1f, 0.3f, false}}; break;
    case AkSpace: ts = {{"reverb_mix_", 0.05f, 0.2f, false}, {"gain_", 0.2f, 0.6f, true}, {"pitch1_", 0.01f, 0.05f, false}}; break;
    default: ts = {{"gain", 0.2f, 0.6f, true}, {"muffle", 0.3f, 0.9f, false}, {"echo", 0.2f, 0.6f, false}}; break;
  }
  return ts;
}
bool threadInto(AtticPatch &p, int m, Rng &r, int recipe, int proc) {   // false: nothing there to move
  const size_t before = p.wires.size();
  const auto &q = p.chain[size_t(proc)];
  const std::vector<ThreadTarget> ts = threadTargets(q);
  const bool peak = p.mods[size_t(m)].kind == AmPeak;
  Draw d{p, r, recipe};
  const int values = r.chance(0.3f) ? 2 : 1;
  std::vector<int> order(ts.size());
  for (size_t i = 0; i < order.size(); ++i) order[i] = int(i);
  if (peak) std::stable_partition(order.begin(), order.end(), [&](int i) { return ts[size_t(i)].peakGain; });   // (a strike moves loudness)
  else for (size_t i = order.size(); i > 1; --i) std::swap(order[i - 1], order[size_t(r.pick(int(i)))]);
  for (int v = 0, done = 0; done < values && v < int(order.size()); ++v) {
    const auto &t = ts[size_t(order[size_t(v)])];
    const float depth = (peak && t.peakGain) ? 1.f : r.uni(t.lo, t.hi) * (r.chance(0.25f) ? -1.f : 1.f);
    const int U = atticKind(q.kind).units;
    if (U <= 0) { if (!stickHolds(p, proc, slotOf(q.kind, t.id, 0))) { d.wire(m, proc, slotOf(q.kind, t.id, 0), depth); ++done; } continue; }
    std::vector<int> on;
    for (int u = 0; u < U; ++u) if (get(q, "active_", u) > 0 && !stickHolds(p, proc, slotOf(q.kind, t.id, u))) on.push_back(u);
    if (on.empty()) continue;
    ++done;
    for (size_t i = on.size(); i > 1; --i) std::swap(on[i - 1], on[size_t(r.pick(int(i)))]);
    const int k = r.range(1, int(on.size()));   // between one and every node on the field
    for (int i = 0; i < k; ++i) d.wire(m, proc, slotOf(q.kind, t.id, on[size_t(i)]), depth + (U > 1 ? r.uni(-0.15f, 0.15f) * std::fabs(depth) : 0.f));
  }
  return p.wires.size() > before;
}
void drawThreads(AtticPatch &p, int m, Rng &r, int recipe, int target = -1) {
  p.wires.erase(std::remove_if(p.wires.begin(), p.wires.end(), [&](const AtticWire &w) { return !w.toMod && w.source == m; }), p.wires.end());
  if (p.chain.empty()) return;
  const int n = int(p.chain.size()), proc = target >= 0 && target < n ? target : r.pick(n);
  if (threadInto(p, m, r, recipe, proc) || p.stick.empty()) return;
  for (int k = 1; k < n; ++k) if (threadInto(p, m, r, recipe, (proc + k) % n)) return;   // (the right stick holds all of that one)
}
// More the right stick may move, beside what modulators do (threadTargets): continuous values that change the colour and
// leave the level, the CPU and the loops' feedback alone.
std::vector<const char *> stickExtras(int kind) {
  switch (kind) {
    case AkGen: return {"morph_sine", "morph_triangle", "morph_rectangle", "morph_noise", "global_spread"};
    case AkComb: return {"damping", "inharmonicity", "position", "spread", "drywet"};
    case AkBand: return {"slope", "bump", "spread", "mix"};
    case AkPitch: return {"rotate", "spread", "window", "detection", "mix"};
    case AkTime: return {"rotate", "spread", "mix"};
    case AkPlay: return {"region_position", "region_duration", "envelope_slant", "spread"};
    case AkHole: return {"saturation", "color", "crossfeed", "low_cut", "high_cut", "mix"};
    case AkClone: return {"stutter_chance", "delay_chance", "redukt_chance", "ring_chance", "redukt_bits", "lp_freq"};
    case AkPhase: return {"gen2_rate_", "depth_b_", "spread_", "mod"};
    case AkDist: return {"width_", "spread_", "tanh_slope", "symmetry", "sine_amp", "mix"};
    case AkCrush: return {"jitter_", "spread_", "asymmetry", "slew", "tone", "glitter", "mix"};
    case AkFilter: return {"spread_", "transpose", "mix"};
    case AkShift: return {"spread_", "diode", "time", "mix"};
    case AkFreeze: return {"drift_", "spread_", "low", "high", "mix"};
    case AkRings: return {"spread_", "structure", "position", "mix"};
    case AkWarps: return {"spread_", "drive", "mix"};
    case AkXr: return {"lofi_", "mod_", "mix"};
    case AkMelt: return {"angle_", "length_", "pan_", "width_", "smooth", "mix"};
    case AkMince: return {"balance_", "mix"};
    case AkVibra: return {"damping_", "spread_", "stiffness", "position", "bandwidth", "mix"};
    case Ak914: return {"transpose", "bandwidth", "mix"};
    case AkPlaits: return {"colour_", "output_", "spread_", "mix"};
    case AkSyncla: return {"length_", "spread_", "mix"};
    case AkGendyn: return {"decay_", "length_", "spread_", "mix"};
    case AkGong: return {"mono_", "stereo_", "resonate_", "trip_speed_", "dry", "mix"};
    default: return {};
  }
}
void redrawModulatorOnce(AtticPatch &p, int recipe, int index, uint32_t seed) {
  if (index < 0 || size_t(index) >= p.mods.size()) return;
  Rng r(seed);
  const int id = p.mods[size_t(index)].id;
  p.mods[size_t(index)] = drawModulator(p.mods[size_t(index)].kind, r, recipe);
  p.mods[size_t(index)].id = id;
  drawThreads(p, index, r, recipe);   // (where it goes, drawn too: owner)
}
} // namespace

// ---- the right stick
bool atticStickHolds(const AtticPatch &p, int processor, int slot) { return stickHolds(p, processor, slot); }
void atticClearStick(AtticPatch &p) { p.stick.clear(); p.stickTurn = 0; }
int atticDrawStick(AtticPatch &p, uint32_t seed) {
  atticClearStick(p);
  Rng r(seed);
  struct Free { int proc, slot; float depth; };
  std::vector<Free> free;
  for (size_t k = 0; k < p.chain.size(); ++k) {
    const auto &q = p.chain[k];
    if (q.bypass) continue;
    const auto &D = atticKind(q.kind);
    int used[128];   // (only what its settings use: HOLE's algorithm, VIBRA's models)
    int uses = atticUnitParams(q.kind, used, &q);
    uses += atticGlobalParams(q.kind, used + uses, &q);
    auto offer = [&](const char *id, float lo, float hi) {
      const int i = paramIdx(q.kind, id);
      if (i < 0 || (D.params[i].flags & (ApfBool | ApfInt)) || std::find(used, used + uses, i) == used + uses) return;
      if (std::strncmp(id, "morph_", 6) == 0 && get(q, (std::string("gain_") + (id + 6)).c_str()) <= -100) return;   // (GEN: a wave that is not there)
      const bool unit = D.params[i].flags & ApfUnit;
      for (int u = 0; u < (unit ? D.units : 1); ++u) {
        if (unit && !atticUnitOn(q, u)) continue;
        const int slot = atticSlot(D, i, u);
        bool taken = false;   // (a modulator moves it: theirs)
        for (const auto &w : p.wires) taken |= !w.toMod && w.target == int(k) && w.slot == slot;
        for (const auto &f : free) taken |= f.proc == int(k) && f.slot == slot;
        if (!taken) free.push_back({int(k), slot, r.uni(lo, hi)});
      }
    };
    // what modulators move, further than they do (a hand turns it on purpose)
    for (const auto &t : threadTargets(q)) { if (t.peakGain) offer(t.id, 0.25f, 0.7f); else offer(t.id, std::min(0.4f, t.hi), std::min(0.6f, t.hi * 3)); }
    for (const char *id : stickExtras(q.kind)) offer(id, 0.25f, 0.6f);
  }
  for (size_t i = free.size(); i > 1; --i) std::swap(free[i - 1], free[size_t(r.pick(int(i)))]);
  const int n = std::min(int(free.size()), r.range(AtticStickLeast, AtticStickMost));
  int up = 0;
  for (int k = 0; k < n; ++k) {
    const auto &f = free[size_t(k)];
    const auto &q = p.chain[size_t(f.proc)];
    AtticStickTarget t;
    t.target = int8_t(f.proc); t.slot = int16_t(f.slot); t.last = q.v[size_t(f.slot)];
    t.depth = r.chance(0.5f) ? f.depth : -f.depth;
    up += t.depth > 0;
    p.stick.push_back(t);
  }
  if (n > 1 && (up == 0 || up == n)) { auto &t = p.stick[size_t(r.pick(n))]; t.depth = -t.depth; }   // (never all the same way)
  for (auto &t : p.stick) {
    const auto &D = atticKind(p.chain[size_t(t.target)].kind);
    for (int i = 0; i < D.count; ++i)
      for (int u = 0; u < ((D.params[i].flags & ApfUnit) ? D.units : 1); ++u) if (atticSlot(D, i, u) == t.slot) t.base = atticToNorm(D.params[i], t.last);
  }
  return n;
}
bool atticStickTo(AtticPatch &p, float turn) {
  turn = std::clamp(turn, -1.f, 1.f);
  if (p.stick.empty() || turn == p.stickTurn) return false;
  for (auto &t : p.stick) {
    if (t.target < 0 || size_t(t.target) >= p.chain.size()) continue;
    auto &q = p.chain[size_t(t.target)];
    const auto &D = atticKind(q.kind);
    const AtticParamDef *d = nullptr;
    for (int i = 0, s = 0; i < D.count && !d; ++i) { s += (D.params[i].flags & ApfUnit) ? D.units : 1; if (t.slot < s) d = &D.params[i]; }
    if (!d || t.slot < 0) continue;
    float &v = q.v[size_t(t.slot)];
    if (v != t.last) t.base = atticToNorm(*d, v) - p.stickTurn * t.depth;   // (edited or drawn since: on from there)
    v = atticFromNorm(*d, std::clamp(t.base + turn * t.depth, 0.f, 1.f));
    t.last = v;
  }
  p.stickTurn = turn;
  return true;
}

// The cost model, fitted to the Brick (attic_render cross-built with the app's flags, one core, noise in, 44.1 kHz;
// docs/ATTIC.md "CPU"): fractions of real time. GEN renders a unit once and spreads it; COMB, TIME, PLAY, BAND and
// PITCH run a unit on every channel.
// HOLE: the algorithm decides (THERMAL by its taps, MIRAGE by its heads), the diffuser when it is in, a line at a time;
// each line hears and plays to its own channels. Timed on the Mac against TIME (whose Brick cost is fitted) and scaled: the
// Brick runs these about ten times slower.
constexpr float PhaseUnitCost = 0.023f;   // (Mac: a whole PhaseThree a unit, 3.6 TIME units; TIME a unit 0.0064 on the Brick, stereo)
constexpr float CloneUnitCost = 0.016f;
// SPACE: one SpaceFields engine and its convolution reverb, on two channels whatever the bus. Timed on the Mac against
// TIME with the longest IR (Andromeda; the shortest IR costs 0.146): 28 TIME units, scaled as HOLE.
constexpr float SpaceCost = 0.18f;   // (on the audio thread about 0.01: SPACE runs on cores of its own, docs/SPACE.md)
// DIST and CRUSH: a unit runs on each channel it owns, so max(units, channels) unit-channels in all. Timed on the Mac
// against TIME (worst cases: DIST's 48 dB slopes, peak, sine and slew; CRUSH half way between its two crushers) and
// scaled by TIME's fitted Brick cost (0.0032 a tap a channel): DIST 2.9, CRUSH 2.0 TIME tap-channels.
constexpr float DistPairCost = 0.0094f, CrushPairCost = 0.0064f;
// (FILTER .. REVB, timed on the Mac against TIME's tap as DIST was, build 182: FILTER 2.6 TIME tap-channels a pair, SHIFT
// 2.7, FREEZE 9.2 a channel, RINGS 2.9 / 5.5 / 9.7 at 8 / 32 / 64 modes, its string 4.7, WARPS 6.5, REVB 22 in all;
// FREEZE's per-bin transcendentals given a margin on the Brick; XR a unit 13.4 with MOD, PAN, LO-FI and DENSITY up,
// given a margin for its six sines a sample)
constexpr float FilterPairCost = 0.0083f, ShiftPairCost = 0.0088f, FreezeChannelCost = 0.035f, RingsBaseCost = 0.0058f, RingsModeCost = 0.0004f,
                RingsStringCost = 0.0155f, WarpsPairCost = 0.021f, XrUnitCost = 0.05f;
// MELT and MINCE, timed on the Mac against TIME's tap and scaled, as DIST: MELT 0.027 .. 0.032 a pair at any SIZE, up to
// 0.005 a player over the whole band at 256, 0.003 at 1024 (most lines are shorter); MINCE 0.038 .. 0.045 a unit, half as
// much again with an AUX, and dearer in its three shortest frames (a frame a sample at 4).
constexpr float MeltPairCost = 0.03f, MeltPlayerCost = 0.003f, MinceUnitCost = 0.042f;
// VIBRA, a unit-channel, timed on the Mac against TIME's tap and scaled, as DIST: a body of four partials 0.0097, of six
// 0.0141, KARPLUS 0.0029, STRING 0.0044; up to 0.0017 more while its pitch and decay move; DIFFUSION 0.0016 a channel. The
// strings and DIFFUSION are given a margin (one long chain of sums, which the A53 cannot overlap as the Mac does).
constexpr float VibraBaseCost = 0.002f, VibraPartialCost = 0.0021f, VibraStringCost = 0.005f, VibraDiffusionCost = 0.0025f;
// 914, a band on a channel, timed on the Mac against TIME's tap and scaled, as DIST: 0.0015, and 0.0006 more with DRIVE;
// given a margin (one chain of sums a band, which the A53 cannot overlap as the Mac does).
constexpr float BankCellCost = 0.0018f, BankDriveCost = 0.0008f;
// GONG: an ESTIMATE from the arithmetic, not timed yet (FFT work weighed as BAND's, the rest as XR's). A lane: its input
// transforms (64 to 65536, the long ones a slice a sample) 0.038, drive, drift, delays and filters 0.025; each
// microphone on it: the products and inverse transforms 0.078, and 0.0008 for every 65536 samples of response past 3 s.
constexpr float GongLaneCost = 0.063f, GongMicCost = 0.078f, GongTailCost = 0.0008f;
// PLAITS: a whole Plaits and its resampler a unit. GRANOLA's and TRACKER's, timed on the Brick (docs/ENGINE-PORTS.md): twelve
// of the slowest family took 1.26 s for 3 s, 0.035 each with the instrument around it; every model at that cost.
constexpr float PlaitsUnitCost = 0.034f;
// SYNCLA: a Synclavier of twelve voices a unit, timed on the Mac beside PLAITS (0.0025 of a core there): 0.0034 for the middle one of
// its patches, 0.0056 for the dearest but one, struck close together with long decays. Scaled by PLAITS' cost on the Brick.
constexpr float SynclaUnitCost = 0.046f;
// GENDYN: two voices a unit, timed on the Mac beside SYNCLA, both struck close together with long notes: 0.0030 of a core for the middle
// one against 0.0038, 0.0037 for the dearest against 0.0046. SYNCLA's cost scaled by that, with a margin. (Three voices: 0.0041.)
constexpr float GendynUnitCost = 0.04f;
static float pairs(const AtticProcessor &q, float C) {
  float n = 0;
  for (int u = 0; u < atticKind(q.kind).units; ++u) n += atticUnitOn(q, u);
  return n > 0 ? std::max(n, C) : 0.f;
}
static float holeCost(const AtticProcessor &q, float C) {
  float n = 0, taps = 0;
  for (int u = 0; u < atticKind(AkHole).units; ++u) if (atticUnitOn(q, u)) { n += 1; taps += get(q, "taps_", u); }
  float c = 0.002f * C + 0.0004f * n * C + (get(q, "diffuse_mix") > 0 ? 0.004f * n : 0);   // (a line: its channels in and out)
  switch (std::clamp(int(std::lround(get(q, "algorithm"))), 0, 5)) {   // (the two-line figures, halved, a line)
    case 1: return c + 0.0051f * n;
    case 2: return c + 0.0064f * n;
    case 3: return c + 0.006f * n + 0.0015f * taps;
    case 4: return c + (0.0075f + 0.0015f * get(q, "heads")) * n;
    case 5: return c + 0.0047f * n;
    default: return c + 0.0063f * n;
  }
}
// CLONE: a repeater a unit (its playheads, its effects, its filters' coefficients recomputed while they sweep), the
// mode and one delay across the channels. Timed on the Mac against TIME and scaled as HOLE.
static float cloneCost(const AtticProcessor &q, float C) {
  float n = 0;
  for (int u = 0; u < atticKind(AkClone).units; ++u) n += atticUnitOn(q, u);
  return 0.004f + 0.003f * C + CloneUnitCost * n;
}
float atticCost(const AtticPatch &p, int channels) {
  const float C = float(channels);
  float c = 0.0012f * C;   // the engine: I/O gains, fades, bypass mixes
  for (const auto &q : p.chain) {
    const float n = float(std::max(1, units(q)));
    switch (q.kind) {
      case AkGen: c += 0.003f + 0.0007f * C + n * (0.007f + 0.0002f * C + (get(q, "envelope_follow") != 0 ? 0.003f : 0)); break;
      case AkComb: c += 0.0006f * C + n * C * 0.0066f; break;
      case AkTime: c += 0.0005f * C + n * C * (get(q, "transport_speed") < 1 || get(q, "crossfade_time") > 0 ? 0.0048f : 0.0032f); break;
      case AkGain: c += 0.0073f * C; break;
      case AkHole: c += holeCost(q, C); break;
      case AkClone: c += cloneCost(q, C); break;
      case AkPhase: { float n = 0; for (int u = 0; u < atticKind(AkPhase).units; ++u) n += atticUnitOn(q, u); c += 0.002f + PhaseUnitCost * n; break; }
      case AkSpace: c += atticUnitOn(q, 0) ? SpaceCost : 0.f; break;
      case AkDist: c += 0.001f * C + DistPairCost * pairs(q, C); break;
      case AkCrush: c += 0.001f * C + CrushPairCost * pairs(q, C); break;
      case AkFilter: c += 0.001f * C + FilterPairCost * pairs(q, C); break;
      case AkShift: c += 0.001f * C + ShiftPairCost * pairs(q, C); break;
      case AkFreeze: c += FreezeChannelCost * C + 0.001f * pairs(q, C); break;   // (one analysis and one resynthesis a channel)
      case AkRings: {
        const float m = get(q, "model") >= 0.5f ? RingsStringCost : RingsBaseCost + RingsModeCost * std::clamp(get(q, "modes"), 8.f, 64.f);
        c += 0.001f * C + m * pairs(q, C);
        break;
      }
      case AkWarps: c += 0.001f * C + WarpsPairCost * pairs(q, C); break;
      case AkGong: {   // (a unit: one Gong Amp, two lanes on a pair, one on a single channel)
        const float lanes = C > 1 ? 2.f : 1.f;
        const int pitch = int(std::lround(get(q, "pitch")));
        const bool pillow = get(q, "pillow") > 0, high = std::lround(get(q, "dynamic")) >= 1;
        const int tailFrames = int(std::clamp(get(q, "tail"), 1.f, 64.f) * 44100);
        float mics = 0;
        static const char *on[] = {"mono_on", "stereo_on", "resonate_on"};
        for (int m = 0; m < 3; ++m) {
          if (!(get(q, on[m]) > 0)) continue;
          const int frames = std::min(tailFrames, atticGongFrames(pitch, pillow, high, m));
          mics += GongMicCost + GongTailCost * float(std::max(0, (frames - 131072 + 65535) / 65536));
        }
        c += 0.001f * C + float(units(q)) * lanes * (GongLaneCost + mics);
        break;
      }
      case AkXr: { float n = 0; for (int u = 0; u < 4; ++u) n += atticUnitOn(q, u); c += 0.001f * C + XrUnitCost * n; break; }   // (a unit: one stereo AuDelay)
      case AkMelt: c += 0.001f * C + MeltPairCost * 0.5f * C + MeltPlayerCost * float(units(q)); break;
      case AkMince:
        c += 0.001f * C;
        for (int u = 0; u < atticKind(AkMince).units; ++u)
          if (atticUnitOn(q, u)) {
            const long size = std::lround(get(q, "size_", u));
            c += MinceUnitCost * (std::lround(get(q, "aux_", u)) > 0 ? 1.5f : 1.f) * (size <= 0 ? 3.f : size == 1 ? 1.7f : size == 2 ? 1.2f : 1.f);
          }
        break;
      case AkVibra: {   // (each unit by its model, on the channels it plays: as many as C over the units, one at least)
        const float per = std::max(1.f, C / n);
        c += 0.001f * C + (get(q, "diffusion") > 0 ? VibraDiffusionCost * C : 0.f);
        for (int u = 0; u < atticKind(AkVibra).units; ++u) {
          if (!atticUnitOn(q, u)) continue;
          const long m = std::lround(get(q, "model_", u));
          const float partials = m == 2 || m == 3 || m == 5 || m == 9 ? 4.f : 6.f;
          c += per * (VibraBaseCost + (m < 2 ? VibraStringCost : VibraPartialCost * partials));
        }
        break;
      }
      case Ak914:   // (SPREAD up at all: every open band on every channel)
        c += 0.0013f * C + (BankCellCost + (get(q, "drive") > 0 ? BankDriveCost : 0.f)) * (get(q, "spread") > 0 ? float(units(q)) * C : pairs(q, C));
        break;
      case AkPlaits: c += 0.002f + 0.0008f * C + n * (PlaitsUnitCost + 0.0002f * C); break;
      case AkSyncla: c += 0.002f + 0.0008f * C + n * (SynclaUnitCost + 0.0002f * C); break;
      case AkGendyn: c += 0.002f + 0.0008f * C + n * (GendynUnitCost + 0.0002f * C); break;
      case AkPlay: c += 0.005f + 0.0015f * C + n * (0.0074f + 0.002f * C); break;
      case AkBand: c += 0.0148f * C + n * 0.002f; break;   // (one FFT per channel serves every band)
      case AkPitch: c += 0.004f + 0.002f * C + n * (0.005f + 0.0054f * C); break;
    }
  }
  c += 0.0003f * float(p.wires.size());
  if (channels > 2) c *= 48000.f / 44100.f;   // (OUTBOX 8 runs at 48 kHz)
  return c * 1.1f;                            // headroom
}

// ---- ROUTING ----------------------------------------------------------------------------------------------------
const char *atticRoutingName(int routing) {
  static const char *n[] = {"FIXED", "NEAR", "ROTATE", "RANDOM"};
  return n[std::clamp(routing, 0, AtticRoutings - 1)];
}
void atticDrawRoute(AtticProcessor &q, int routing, int channels, uint32_t seed) {
  const int C = std::clamp(channels, 1, 8);
  std::array<uint8_t, 8> r{{0, 1, 2, 3, 4, 5, 6, 7}};
  Rng g(seed * 0x9e3779b1u + 0x7f4a7c15u);
  switch (routing) {
    case AtrNear:   // neighbours (round the ring) trade places, each pair one time in two; never one channel twice
      if (C > 1) {
        const int start = g.pick(C);   // (where the pairing starts round the ring)
        bool used[8] = {};
        for (int k = 0; k < C; ++k) {
          const int a = (start + k) % C, b = (a + 1) % C;
          if (used[a] || used[b] || a == b || (C == 2 && k > 0)) continue;
          if (g.chance(0.5f)) { std::swap(r[size_t(a)], r[size_t(b)]); used[a] = used[b] = true; }
        }
      }
      break;
    case AtrRotate:   // the ring turned by one to C - 1 speakers
      if (C > 1) { const int t = g.range(1, C - 1); for (int c = 0; c < C; ++c) r[size_t(c)] = uint8_t((c + t) % C); }
      break;
    case AtrRandom:
      for (int c = C - 1; c > 0; --c) std::swap(r[size_t(c)], r[size_t(g.range(0, c))]);
      break;
    default: break;
  }
  q.route = r;
}
void atticDrawRoutes(AtticPatch &p, int routing, int channels, uint32_t seed) {
  for (size_t k = 0; k < p.chain.size(); ++k) atticDrawRoute(p.chain[k], routing, channels, seed + uint32_t(k) * 0x85ebca6bu);
}
} // namespace amalthea

