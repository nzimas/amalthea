// SPDX-License-Identifier: GPL-3.0-or-later
// MORPHINE in TRACKER (tracker_morphine.hpp).
#include "tracker_morphine.hpp"
#include "morphine.hpp"
#include <algorithm>
#include <cmath>
#include <new>
extern "C" {
#include "eng.h"
}
namespace amalthea {
namespace {
constexpr int Pool = 72;       // the recipes seeds are shared among: later recipes must not move them
constexpr float Loud = 1.f;    // beside FM DRUM
uint32_t mixed(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
struct Cooked { std::array<int16_t, MorphineValues> v; uint32_t seed; bool tonal; };

// The last few sounds drawn: a draw is played to itself to be levelled, and a row's variation begins with the draw it varies.
const MorphinePatch &drawn(uint32_t seed) {
  struct Kept { MorphinePatch p; uint32_t seed = 0; bool there = false, levelled = false; };
  static thread_local std::array<Kept, 12> kept; static thread_local size_t next = 0;
  const bool ready = morphineReady();
  for (const auto &k : kept) if (k.there && k.seed == seed && k.levelled == ready) return k.p;
  auto &k = kept[next++ % kept.size()];
  k.there = true; k.seed = seed; k.levelled = ready;
  morphineDraw(k.p, seed, trackerMorphineRecipe(seed));
  if (morphineTonal(k.p)) {   // a line is played where TRACKER writes it: of NOTE, whole octaves stay
    k.p.v[MqNote] = int16_t(60 + 12 * int(std::lround((k.p.v[MqNote] - 60) / 12.))); k.p.v[MqTune] = 0;
    // and the second wave is a whole or a half multiple of the first (RATIO: 0.5 at 0, 1 at 10, 1.5 at 20, 2 at 25, 2.5 at 30 ..), so that
    // no note brings a third or a fourth of its own into another key. NOISE's stay as they are.
    auto &q = k.p.v[MqRatio1];
    if (morphineRecipeRole(k.p.recipe) != DrumNoise) q = int16_t(std::min(q < 23 ? (q + 5) / 10 * 10 : (q + 2) / 5 * 5, 105));
  }
  return k.p;
}
void cook(void *out, const int32_t *val) {
  MorphinePatch p = drawn(uint32_t(val[0]));
  if (val[1]) { const int16_t tune = p.v[MqTune], ratio = p.v[MqRatio1]; morphineVary(p, uint32_t(val[1]), 1); p.v[MqTune] = tune; p.v[MqRatio1] = ratio; }   // (never the pitch)
  auto &c = *new (out) Cooked{};
  std::copy_n(p.v.begin(), MorphineValues, c.v.begin()); c.seed = p.seed; c.tonal = morphineTonal(p);
}
void reset(void *data) { morphineNoteReset(data); }
void on(void *data, const void *patch, int32_t note16, int velocity) { const auto &c = *static_cast<const Cooked *>(patch); morphineNoteOn(data, c.v, c.seed, note16 >> 16, velocity); }
void off(void *data, const void *patch, int32_t) { if (static_cast<const Cooked *>(patch)->tonal) morphineNoteOff(data); }   // (a drum rings as long as it does)
int render(void *data, const void *, int32_t *l, int32_t *r) {
  float a[ENG_BLK], b[ENG_BLK]; const bool sounds = morphineNoteRender(data, a, b, ENG_BLK);
  for (int i = 0; i < ENG_BLK; ++i) { l[i] = int32_t(std::clamp(a[i] * Loud, -4.f, 4.f) * 32768); r[i] = int32_t(std::clamp(b[i] * Loud, -4.f, 4.f) * 32768); }
  return sounds;
}
static_assert(MorphineNoteBytes <= ENG_V_MAX && sizeof(Cooked) <= ENG_CK_MAX, "a voice of TRACKER's holds it");
} // namespace

int trackerMorphineRecipe(uint32_t seed) { return int(mixed(seed ^ 0x4d4f5250u) % uint32_t(Pool)); }
bool trackerMorphineStruck(uint32_t seed) { const int r = trackerMorphineRecipe(seed); return !morphineRecipeTonal(r) || morphineRecipeRole(r) == DrumNoise; }
bool trackerMorphineInUse(const Project &p, int auditionTrack, const Step *audition) {
  auto is = [&](int t, int slot) { if (slot >= Instruments) slot = p.tracks[size_t(t)].instrument; return slot < Instruments && trackPatch(p, t, slot).engine == MorphineEngine; };
  for (int t = 0; t < Tracks; ++t) {
    const auto &tr = p.tracks[size_t(t)];
    if (is(t, tr.instrument)) return true;
    for (int r = 0; r < columnLength(tr, 1); ++r) if (is(t, tr.steps[size_t(r)].instrument)) return true;
  }
  return audition && auditionTrack >= 0 && auditionTrack < Tracks && is(auditionTrack, audition->instrument);
}
} // namespace amalthea
extern "C" const eng_t ENG_MORPHINE = {"MORPHINE", "WAVETABLE DRUMS", 0, 1, 0, 0, nullptr, nullptr, nullptr, nullptr, uint16_t(amalthea::MorphineNoteBytes), sizeof(amalthea::Cooked), nullptr, amalthea::cook, amalthea::reset, amalthea::on, amalthea::off, amalthea::render};
extern "C" const char *amalthea_morphine_family(unsigned seed) { return amalthea::morphineThere() ? amalthea::morphineRecipeName(amalthea::trackerMorphineRecipe(seed)) : "NO WAVES"; }
