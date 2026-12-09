// SPDX-License-Identifier: GPL-3.0-only
// GRANOLA's FIBER, ANIMA, RUSSOLO and OBRADOR (docs/GRANOLA.md): the TRACKER's engines, their families the
// recipes, rendering the line offline into the buffer the grains read -- as a tracker track plays them.
//   FIBER, OBRADOR: a fresh voice at each note (eight at most ring at once, the oldest giving way), released when
//          the note ends.
//   ANIMA, RUSSOLO: one voice, struck by the first note and retriggered by every later one (a native voice
//          is one instrument, never stacked), released when the note sounding last ends.
#include "granola_synth.h"
#include "native_engines.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <new>
#include <vector>
extern "C" {
#include "eng.h"
extern const eng_t ENG_FIBER, ENG_ANIMA, ENG_RUSSOLO, ENG_OBRADOR;
void amalthea_obrador_modulate(void *ck, const void *base, const float *off);
int amalthea_obrador_family_index(uint32_t);
const char *amalthea_obrador_family_name(int);
void amalthea_patch(int, uint32_t, int32_t *);
int amalthea_native_family_index(int, unsigned);
int granola_fiber_kinds(void);
const char *granola_fiber_kind_name(int);
void granola_fiber_cook(void *, int, uint32_t);
}

namespace {
struct Family { int index, style, octave; };
// FIBER's families: the tonal ones (the drum kit -- kicks, snares, hats, cymbals, toms, hand drums -- plays
// no line). The index is FK_* (third_party/fiber/fiber_rows.h).
const Family fiberFamilies[] = {
  {0, GsyBass, -1},  {1, GsyKeys, 0},    {2, GsyMetal, 0},   {3, GsyTexture, 0}, {4, GsyDrone, -1},  {5, GsyTexture, -1},
  {6, GsyBass, -1},  {7, GsyPad, 0},     {8, GsyLead, 0},    {9, GsyPluck, 0},   {10, GsyPad, 0},    {11, GsyDrone, 0},
  {12, GsyPad, 0},   {13, GsyBell, 1},   {14, GsyPad, 0},    {15, GsyPluck, 0},  {24, GsyMetal, 0},  {25, GsyTexture, 0},
  {26, GsyPad, 0},   {27, GsyPad, -1},   {28, GsyKeys, 0},   {29, GsyBass, -1},  {30, GsyKeys, 0},   {31, GsyPad, 0},
  {32, GsyKeys, 0},  {33, GsyKeys, 0},   {34, GsyLead, 0},   {35, GsyPad, 0},    {36, GsyDrone, 0},  {37, GsyTexture, 1},
  {38, GsyDrone, -1},{39, GsyMetal, -1}, {40, GsyTexture, 0},{41, GsyTexture, 0},{42, GsyPad, 0},    {43, GsyTexture, 1},
  {44, GsyDrone, 0}, {45, GsyDrone, -1}, {46, GsyTexture, 0},{47, GsyTexture, 0},{48, GsyDrone, 0},  {49, GsyMetal, 0},
  {50, GsyBell, 1},  {51, GsyLead, 0},   {53, GsyPluck, 0},  {54, GsyTexture, 0},{55, GsyLead, 0},   {56, GsyDrone, 0},
  {57, GsyBell, 1},  {58, GsyDrone, 0},  {59, GsyBass, -1},  {60, GsyBass, -1},  {61, GsyBass, -1},  {62, GsyBass, -1},
  {63, GsyBass, -1}, {64, GsyBass, -1},  {65, GsyLead, 0},   {66, GsyKeys, 0},   {67, GsyLead, 0},   {68, GsyKeys, 0},
  {69, GsyLead, 0},  {70, GsyKeys, 0},   {71, GsyBass, -1},  {72, GsyLead, 0},   {73, GsyBass, -1},  {74, GsyBass, -1},
  {75, GsyPluck, 0}, {76, GsyPad, 0},    {77, GsyPad, 0},    {78, GsyPad, 0},    {79, GsyPad, 1},    {80, GsyKeys, 0},
  {81, GsyKeys, 0},  {82, GsyKeys, 0},   {83, GsyDrone, 0},  {84, GsyDrone, 0},  {85, GsyPad, 0},    {86, GsyTexture, 0},
  {87, GsyTexture, 0},{88, GsyPad, 0},   {89, GsyPad, 0},    {90, GsyDrone, -1}, {91, GsyDrone, 0},  {92, GsyPad, 0},
  {111, GsyMetal, 0},{112, GsyMetal, 0}, {113, GsyMetal, 0},
};
// ANIMA's families the TRACKER draws (VOYAGE, LILT, GOLDEN and ORGAN it never does: nor does GRANOLA).
const char *const animaNames[] = {"HAZE","VOYAGE","GLASS","LILT","TOOL","OSTINATO","BELLS","GOLDEN","BREATH","GRIT","SWARM","TIDE","CHOIR","SHARDS","BOWL","DUST",
                                  "MACHINE","PLUCK","REED","FOG","ORGAN","BITS","DRIFT","MURMUR","HOWL","SCRAPYARD","WIRE","ICE","EMBER","SPECTRAL","FRACTURE","RADIO"};
const Family animaFamilies[] = {
  {0, GsyPad, 0},     {2, GsyBell, 1},    {4, GsyTexture, 0}, {5, GsyPluck, 0},   {6, GsyBell, 1},    {8, GsyTexture, 0},
  {9, GsyTexture, 0}, {10, GsyTexture, 0},{11, GsyDrone, 0},  {12, GsyPad, 0},    {13, GsyTexture, 0},{14, GsyBell, 0},
  {15, GsyTexture, 0},{16, GsyTexture, 0},{17, GsyPluck, 0},  {18, GsyLead, 0},   {19, GsyDrone, 0},  {21, GsyTexture, 0},
  {22, GsyDrone, 0},  {23, GsyDrone, 0},  {24, GsyDrone, 0},  {25, GsyMetal, 0},  {26, GsyMetal, 0},  {27, GsyBell, 1},
  {28, GsyDrone, 0},  {29, GsyPad, 0},    {30, GsyTexture, 0},{31, GsyTexture, 0},
};
// RUSSOLO's (MAJOR TRI and PENTATONIC it never draws).
const char *const russoloNames[] = {"SPARSE GLITCH","MICROGLITCH","SPACE PULSES","JUMP GLITCH","WANDERING WINDOW","WINDOW SPRAY","NOISE SAW","HARMONIC DRONE","QUAD BITBEND",
                                    "LATCHED NOISE","DUST","FM NOISE","NOISE GATES","SAW CLICKS","NOISE NOR","DUST BURST","HIGH NOISE","VINYL","BIT CHAOS","SPARSE BITS",
                                    "DUAL BITS","BIT FREEZE","BIT PING","BIT MIRROR","TRIPLE BITS","BIT SWEEP","TRIPLE B","RANDOM TRI","HARMONIC TRI","FAST TRI",
                                    "PHRYGIAN","RING MOD","NOISE SQUARE","MAJOR TRI","BERNOULLI","PENTATONIC","CASCADE","NOR SQUARE","TRI OR SAW","TRI NOR",
                                    "TRI XOR","XNOR SQUARE","NAND SQUARE","TWO SAWS","OR SQUARE"};
const Family russoloFamilies[] = {
  {0, GsyTexture, 0}, {1, GsyTexture, 0}, {2, GsyPluck, 0},   {3, GsyTexture, 0}, {4, GsyDrone, 0},   {5, GsyTexture, 0},
  {6, GsyLead, 0},    {7, GsyDrone, 0},   {8, GsyTexture, 0}, {9, GsyTexture, 0}, {10, GsyTexture, 0},{11, GsyTexture, 0},
  {12, GsyTexture, 0},{13, GsyPluck, 0},  {14, GsyTexture, 0},{15, GsyTexture, 0},{16, GsyTexture, 0},{17, GsyTexture, 0},
  {18, GsyTexture, 0},{19, GsyTexture, 0},{20, GsyLead, 0},   {21, GsyDrone, 0},  {22, GsyPluck, 0},  {23, GsyLead, 0},
  {24, GsyLead, 0},   {25, GsyTexture, 0},{26, GsyLead, 0},   {27, GsyTexture, 0},{28, GsyLead, 0},   {29, GsyLead, 0},
  {30, GsyLead, 0},   {31, GsyMetal, 0},  {32, GsyLead, 0},   {34, GsyTexture, 0},{36, GsyTexture, 0},{37, GsyLead, 0},
  {38, GsyLead, 0},   {39, GsyLead, 0},   {40, GsyLead, 0},   {41, GsyLead, 0},   {42, GsyLead, 0},   {43, GsyLead, 0},
  {44, GsyLead, 0},
};
// OBRADOR's, all of them (engine_obrador.c's OB_FAMILY).
const Family obradorFamilies[] = {
  {0, GsyPad, 0},  {1, GsyPad, 0},   {2, GsyPad, 0},    {3, GsyLead, 0},  {4, GsyPad, 0},     {5, GsyPad, 0},
  {6, GsyBass, -1},{7, GsyBass, -1}, {8, GsyLead, 0},   {9, GsyLead, 0},  {10, GsyTexture, 0},{11, GsyTexture, 0},
  {12, GsyMetal, 0},{13, GsyBell, 0},{14, GsyDrone, 0}, {15, GsyDrone, -1},{16, GsyKeys, 0},  {17, GsyKeys, 0},
  {18, GsyPad, 0}, {19, GsyDrone, 0},
};
template <size_t N> constexpr int count(const Family (&)[N]) { return int(N); }
struct Table { const Family *f; int n; };
Table table(int engine) {
  if (engine == GranolaEngineFiber) return {fiberFamilies, count(fiberFamilies)};
  if (engine == GranolaEngineAnima) return {animaFamilies, count(animaFamilies)};
  if (engine == GranolaEngineObrador) return {obradorFamilies, count(obradorFamilies)};
  return {russoloFamilies, count(russoloFamilies)};
}
const Family &family(int engine, int recipe) { const Table t = table(engine); return t.f[std::clamp(recipe, 0, t.n - 1)]; }

struct Aligned {   // engine storage, 16-byte aligned as the TRACKER's
  void *p;
  explicit Aligned(size_t bytes) : p(::operator new(bytes, std::align_val_t(16))) { std::memset(p, 0, bytes); }
  ~Aligned() { ::operator delete(p, std::align_val_t(16)); }
  Aligned(const Aligned &) = delete;
  Aligned &operator=(const Aligned &) = delete;
};
} // namespace

extern "C" int granola_engine_families(int engine) { return table(engine).n; }
extern "C" const char *granola_engine_family_name(int engine, int recipe) {
  const int i = family(engine, recipe).index;
  if (engine == GranolaEngineFiber) return granola_fiber_kind_name(i);
  if (engine == GranolaEngineObrador) return amalthea_obrador_family_name(i);
  return engine == GranolaEngineAnima ? animaNames[i] : russoloNames[i];
}
extern "C" int granola_engine_family_style(int engine, int recipe) { return family(engine, recipe).style; }
extern "C" int granola_engine_family_octave(int engine, int recipe) { return family(engine, recipe).octave; }

// Played live (BALLSY) and offline: the notes queued on the instrument's clock, played ENG_BLK frames at a time.
struct granola_engine {
  const eng_t *e = nullptr;
  std::unique_ptr<Aligned> cooked;
  std::unique_ptr<Aligned> base;   // OBRADOR: the patch as cooked, for granola_engine_modulate_obrador
  float off[GranolaObradorDests] = {};
  bool native = false;
  struct Voice { std::unique_ptr<Aligned> data; bool active = false, held = false; int32_t end = 0; int age = 0; };
  std::vector<Voice> voices;
  amalthea::NativeVoicePtr nativeVoice;
  int age = 0;
  int32_t clock = 0;
  struct Note { int32_t start, length; int note, velocity; };
  std::vector<Note> queue;size_t capacity = 64;
};
extern "C" granola_engine *granola_engine_new(int engine, int recipe, uint32_t seed, int capacity) {
  if (!seed) seed = 1;
  auto *g = new granola_engine;
  const Family &f = family(engine, recipe);
  const eng_t *e = engine == GranolaEngineFiber ? &ENG_FIBER : engine == GranolaEngineAnima ? &ENG_ANIMA : engine == GranolaEngineObrador ? &ENG_OBRADOR : &ENG_RUSSOLO;
  static std::once_flag initialized[4];
  std::call_once(initialized[std::clamp(engine - GranolaEngineFiber, 0, 3)], [e] { if (e->init) e->init(); });
  g->e = e;
  g->cooked = std::make_unique<Aligned>(ENG_CK_MAX);
  if (engine == GranolaEngineFiber) granola_fiber_cook(g->cooked->p, f.index, seed);
  else {
    // The family by name: the first seed from the drawn one that draws it (as the TRACKER would).
    const int which = engine == GranolaEngineAnima ? 6 : engine == GranolaEngineObrador ? 12 : 7;
    auto drawn = [&](uint32_t s) { return which == 12 ? amalthea_obrador_family_index(s) : amalthea_native_family_index(which, s); };
    uint32_t s = seed;
    for (int tries = 0; tries < 1 << 20 && drawn(s) != f.index; ++tries) s = s * 1664525u + 1013904223u;
    int32_t parameters[ENG_NPAR];
    amalthea_patch(which, s, parameters);
    e->cook(g->cooked->p, parameters);
  }
  if (engine == GranolaEngineObrador) { g->base = std::make_unique<Aligned>(ENG_CK_MAX); std::memcpy(g->base->p, g->cooked->p, ENG_CK_MAX); }
  g->native = engine == GranolaEngineAnima || engine == GranolaEngineRussolo;
  constexpr int Voices = 8;
  g->voices.resize(g->native ? 1 : Voices);
  for (auto &v : g->voices) v.data = std::make_unique<Aligned>(ENG_V_MAX);
  if (g->native) { g->nativeVoice = amalthea::makeNativeVoice(); amalthea::bindNativeVoice(g->voices[0].data->p, g->nativeVoice.get()); }
  g->capacity = size_t(std::max(1, capacity));
  g->queue.reserve(g->capacity);
  return g;
}
extern "C" void granola_engine_free(granola_engine *g) { delete g; }
extern "C" void granola_engine_modulate_obrador(granola_engine *g, const float *off) {
  if (!g->base || std::equal(off, off + GranolaObradorDests, g->off)) return;
  std::copy(off, off + GranolaObradorDests, g->off);
  amalthea_obrador_modulate(g->cooked->p, g->base->p, off);
}
extern "C" int32_t granola_engine_clock(const granola_engine *g) { return g->clock; }
extern "C" int granola_engine_note(granola_engine *g, int32_t start, int32_t length, int note, int velocity) {
  if (g->queue.size() >= g->capacity) return 0;
  auto at = g->queue.end();
  while (at != g->queue.begin() && (at - 1)->start > start) --at;
  g->queue.insert(at, {start, length, note, velocity});
  return 1;
}
extern "C" void granola_engine_release(granola_engine *g) { g->queue.clear(); for (auto &v : g->voices) if (v.held) v.end = std::min(v.end, g->clock); }
extern "C" int granola_engine_active(const granola_engine *g) { int n = 0; for (auto &v : g->voices) n += v.active; return n; }
// ENG_BLK frames, stereo interleaved, written
extern "C" void granola_engine_block(granola_engine *g, float *stereo) {
  const eng_t *e = g->e;
  const int32_t at = g->clock;
  std::fill(stereo, stereo + ENG_BLK * 2, 0.f);
  // Notes land on 32-frame boundaries (0.7 ms), as in the TRACKER.
  size_t used = 0;
  while (used < g->queue.size() && g->queue[used].start < at + ENG_BLK) {
    const auto &n = g->queue[used++];
    const int32_t end = n.start + std::max<int32_t>(1, n.length);
    auto *v = &g->voices[0];
    if (g->native) {
      if (v->active) amalthea::retriggerNativeVoice(v->data->p, n.note, n.velocity);
      else { e->reset(v->data->p); e->on(v->data->p, g->cooked->p, n.note * 65536, n.velocity); }
      v->end = std::max(v->held ? v->end : 0, end);
    } else {
      auto free = std::find_if(g->voices.begin(), g->voices.end(), [](const granola_engine::Voice &x) { return !x.active; });
      v = free != g->voices.end() ? &*free : &*std::min_element(g->voices.begin(), g->voices.end(), [](const granola_engine::Voice &a, const granola_engine::Voice &b) { return a.age < b.age; });
      e->reset(v->data->p);
      e->on(v->data->p, g->cooked->p, n.note * 65536, n.velocity);
      v->end = end;
    }
    v->active = v->held = true;
    v->age = ++g->age;
  }
  g->queue.erase(g->queue.begin(), g->queue.begin() + long(used));
  int32_t l[ENG_BLK], r[ENG_BLK];
  for (auto &v : g->voices) {
    if (!v.active) continue;
    if (v.held && at >= v.end) { e->off(v.data->p, g->cooked->p, 0); v.held = false; }
    std::fill(l, l + ENG_BLK, 0);
    std::fill(r, r + ENG_BLK, 0);
    if (!e->render(v.data->p, g->cooked->p, l, r)) v.active = false;
    if (!e->stereo) std::copy(l, l + ENG_BLK, r);
    for (int i = 0; i < ENG_BLK; ++i) {
      const float a = l[i] / 32768.f, b = r[i] / 32768.f;
      stereo[i * 2] += std::isfinite(a) ? std::clamp(a, -4.f, 4.f) : 0.f;
      stereo[i * 2 + 1] += std::isfinite(b) ? std::clamp(b, -4.f, 4.f) : 0.f;
    }
  }
  g->clock = at + ENG_BLK;
}
extern "C" void granola_engine_render(int engine, int recipe, uint32_t seed, const granola_synth_note *notes, int count, float *stereo, int frames) {
  if (frames <= 0) return;
  std::fill(stereo, stereo + size_t(frames) * 2, 0.f);
  std::unique_ptr<granola_engine, void (*)(granola_engine *)> g(granola_engine_new(engine, recipe, seed, count + 1), granola_engine_free);
  int next = 0;
  float b[ENG_BLK * 2];
  for (int at = 0; at < frames; at += ENG_BLK) {
    while (next < count && notes[next].start < at + ENG_BLK) { granola_engine_note(g.get(), notes[next].start, notes[next].length, notes[next].note, notes[next].velocity); ++next; }
    granola_engine_block(g.get(), b);
    const int n = std::min(ENG_BLK, frames - at);
    std::copy(b, b + n * 2, stereo + size_t(at) * 2);
  }
}
