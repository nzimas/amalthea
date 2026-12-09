// SPDX-License-Identifier: GPL-3.0-or-later
// ARSONIST's VAP and FM kit (arsonist_synth.hpp). The engines are the TRACKER's (third_party/fugitive/eng_vap.c,
// src/engine_bigorna.c): cooked from a parameter set, played voice by voice through their eng_t.
#include "arsonist_synth.hpp"
#include "arsonist.hpp"
#include "arsonist_gen.hpp"
#include <algorithm>
#include <cmath>
#include <mutex>
#include <memory>
#include <new>
#include <string>
#include <vector>
extern "C" {
#include "eng.h"
extern const eng_t ENG_VAP, ENG_FMDRUM;
int amalthea_vap_bases(void);
void amalthea_vap_copy_bases(const void *ck, int32_t *out);
void amalthea_vap_modulate(void *ck, const int32_t *base, const float *off);
const char *amalthea_bigorna_drum_family(uint32_t seed);
}
namespace amalthea {
namespace {
// A block of engine memory, aligned as the engines' fixed-point state wants it.
struct Mem {
  void *p = nullptr;
  explicit Mem(size_t n) : p(::operator new(n, std::align_val_t(64))) { std::fill(static_cast<uint8_t *>(p), static_cast<uint8_t *>(p) + n, uint8_t(0)); }
  ~Mem() { ::operator delete(p, std::align_val_t(64)); }
  Mem(const Mem &) = delete;
  Mem &operator=(const Mem &) = delete;
};

// ------------------------------------------------------------------------------------------------ VAP's recipes
// VAP's parameters (eng_vap.c): the values in the original's units (Hz, seconds, semitones, cents, 0 .. 1, an enum's
// index), turned to its Q16.
enum { SH1, SH2, PW1, PW2, MIX, TUNE1, TUNE2, DET, FINE, RST1, RST2, TYPE, CUT, RES, ENVAMT, XA, XD, XS, XR, AA, AD, AS, AR,
       FA, FD, FS, FR, L1F, L1W, L1R, L1S, L2F, L2W, L2R, L2S, GMODE, GTIME, TRACK, MIXENV, VOL, SYNC, NOISE, SRC1, DEST1, AMT1 };
// Modulation slots: SRC 0 amp env, 1 filter env, 2 aux env, 3 LFO 1, 4 LFO 2; DEST 3 the cutoff (an amount 1: 10 kHz).
// LFO waveforms: 5 random sample and hold.
// Filter types: 0 LP MG24, 1 LP OB24, 2 LP OB12, 3 LP SV24, 4 LP SV12, 10 BP OB12. Glide: 1 OVERLAP, 2 LEGATO.
struct Set { uint8_t par; float v; };
struct Recipe { const char *name; int role; bool poly; std::vector<Set> set; };
const std::vector<Recipe> &recipes() {
  static const std::vector<Recipe> r = {
      {"ACID", AvBass, false, {{SH1, .5f}, {MIX, -1}, {TYPE, 0}, {CUT, 280}, {RES, 1.15f}, {ENVAMT, .25f}, {FA, 0}, {FD, .16f}, {FS, 0}, {FR, .08f},
                               {AA, 0}, {AD, .25f}, {AS, .85f}, {AR, .04f}, {GMODE, 2}, {GTIME, .07f}, {TRACK, .6f}}},
      {"SQUELCH", AvBass, false, {{SH1, 1}, {PW1, .2f}, {MIX, -1}, {TYPE, 3}, {CUT, 350}, {RES, 1.3f}, {ENVAMT, .3f}, {FD, .12f}, {FS, 0},
                                  {AD, .2f}, {AS, .7f}, {AR, .04f}, {GMODE, 2}, {GTIME, .05f}}},
      {"BEEF", AvBass, false, {{SH1, .5f}, {SH2, .5f}, {MIX, 0}, {DET, 14}, {TUNE2, -12}, {TYPE, 1}, {CUT, 520}, {RES, .35f}, {ENVAMT, .12f},
                               {FD, .35f}, {FS, .3f}, {AD, .4f}, {AS, .9f}, {AR, .08f}, {GMODE, 1}, {GTIME, .03f}}},
      {"REESE", AvBass, false, {{SH1, .5f}, {SH2, .5f}, {MIX, 0}, {DET, 28}, {TYPE, 1}, {CUT, 700}, {RES, .25f}, {ENVAMT, .05f}, {AS, 1},
                                {AR, .15f}, {GMODE, 2}, {GTIME, .05f}}},
      {"SUB PULSE", AvBass, false, {{SH1, 1}, {PW1, 0}, {SH2, 0}, {TUNE2, -12}, {MIX, .2f}, {TYPE, 2}, {CUT, 900}, {RES, .15f}, {ENVAMT, .2f},
                                    {FD, .1f}, {FS, 0}, {AD, .18f}, {AS, .5f}, {AR, .03f}}},
      {"GRIND", AvBass, false, {{SH1, 1}, {PW1, .35f}, {SH2, .5f}, {SYNC, 1}, {TUNE2, 7}, {MIX, .3f}, {NOISE, .08f}, {TYPE, 0}, {CUT, 600},
                                {RES, .6f}, {ENVAMT, .3f}, {FD, .15f}, {FS, 0}, {AD, .2f}, {AS, .7f}, {AR, .05f}}},
      {"TWIRL", AvArp, false, {{SH1, 1}, {PW1, .25f}, {SH2, .5f}, {TUNE2, 12}, {MIX, -.3f}, {TYPE, 4}, {CUT, 1600}, {RES, .6f}, {ENVAMT, .25f},
                               {FD, .14f}, {FS, 0}, {AD, .22f}, {AS, .25f}, {AR, .2f}}},
      {"GLASS", AvArp, false, {{SH1, 0}, {SH2, .25f}, {TUNE2, 19}, {MIX, -.2f}, {TYPE, 10}, {CUT, 2400}, {RES, .8f}, {ENVAMT, .15f}, {FD, .2f},
                               {FS, 0}, {AD, .3f}, {AS, .1f}, {AR, .35f}}},
      {"SPIRAL", AvArp, false, {{SH1, .5f}, {SH2, .5f}, {SYNC, 1}, {TUNE2, 9}, {MIX, .4f}, {TYPE, 1}, {CUT, 2000}, {RES, .5f}, {ENVAMT, .2f},
                                {FD, .25f}, {FS, 0}, {AD, .2f}, {AS, .3f}, {AR, .25f}}},
      {"BLIP", AvArp, false, {{SH1, 1}, {PW1, 0}, {MIX, -1}, {TYPE, 3}, {CUT, 1200}, {RES, .9f}, {ENVAMT, .35f}, {FD, .06f}, {FS, 0}, {AD, .1f},
                              {AS, 0}, {AR, .08f}}},
      {"SEQ LEAD", AvLead, false, {{SH1, .5f}, {SH2, .5f}, {DET, 10}, {MIX, 0}, {TYPE, 1}, {CUT, 2600}, {RES, .4f}, {ENVAMT, .15f}, {FD, .5f},
                                   {FS, .4f}, {AA, .01f}, {AD, .6f}, {AS, .8f}, {AR, .2f}, {GMODE, 2}, {GTIME, .09f}}},
      {"TEAR", AvLead, false, {{SH1, 1}, {PW1, .1f}, {SH2, .5f}, {SYNC, 1}, {TUNE2, 12}, {MIX, .5f}, {TYPE, 0}, {CUT, 3000}, {RES, .5f},
                               {ENVAMT, .2f}, {AS, .9f}, {AR, .15f}, {GMODE, 1}, {GTIME, .06f}}},
      {"VOID PAD", AvPad, true, {{SH1, .5f}, {SH2, .5f}, {DET, 25}, {MIX, 0}, {TYPE, 1}, {CUT, 800}, {RES, .2f}, {ENVAMT, .1f}, {FA, .8f},
                                 {FD, 1.5f}, {FS, .5f}, {AA, 1.2f}, {AD, 1}, {AS, .9f}, {AR, 1.6f}}},
      {"COLD SWEEP", AvPad, true, {{SH1, .5f}, {SH2, 1}, {PW2, .3f}, {DET, 12}, {TYPE, 3}, {CUT, 500}, {RES, .7f}, {ENVAMT, .25f}, {FA, 2},
                                   {FD, 2}, {FS, .3f}, {AA, .6f}, {AS, 1}, {AR, 1.2f}}},
      // (build 149) industrial's noises: short odd hits, not notes. STATIC: noise through a ringing band-pass; CLANK: a
      // hard-synced pair a fourth over two octaves apart, metal; ZAP: a resonant filter falling fast; BABBLE: the
      // cutoff stepped at random, a machine talking.
      {"STATIC", AvNoise, false, {{SH1, 0}, {MIX, -1}, {NOISE, 1}, {TYPE, 10}, {CUT, 1800}, {RES, 1.1f}, {ENVAMT, .2f}, {FD, .05f}, {FS, 0},
                                  {AA, 0}, {AD, .07f}, {AS, 0}, {AR, .05f}, {TRACK, 1}}},
      {"CLANK", AvNoise, false, {{SH1, 1}, {PW1, .1f}, {SH2, 1}, {PW2, .3f}, {SYNC, 1}, {TUNE2, 31}, {MIX, .6f}, {TYPE, 10}, {CUT, 2200},
                                 {RES, .9f}, {ENVAMT, .3f}, {FD, .08f}, {FS, 0}, {AD, .12f}, {AS, 0}, {AR, .1f}, {TRACK, 1}}},
      {"ZAP", AvNoise, false, {{SH1, .5f}, {SH2, 1}, {TUNE2, 7}, {MIX, 0}, {TYPE, 3}, {CUT, 150}, {RES, 1.4f}, {ENVAMT, .5f}, {FA, 0},
                               {FD, .09f}, {FS, 0}, {AA, 0}, {AD, .14f}, {AS, 0}, {AR, .06f}, {TRACK, .5f}}},
      {"BABBLE", AvNoise, false, {{SH1, 1}, {PW1, .3f}, {SH2, .5f}, {TUNE2, 12}, {MIX, 0}, {TYPE, 10}, {CUT, 900}, {RES, 1.2f}, {ENVAMT, 0},
                                  {L1F, 16}, {L1W, 5}, {SRC1, 3}, {DEST1, 3}, {AMT1, .25f}, {AA, .005f}, {AD, .3f}, {AS, .4f}, {AR, .1f}}},
  };
  return r;
}
const Recipe &recipe(int k) { const auto &r = recipes(); return r[size_t(std::clamp(k, 0, int(r.size()) - 1))]; }
void initOnce(const eng_t &e) {
  static std::once_flag vap, fm;
  std::call_once(&e == &ENG_VAP ? vap : fm, [&e] { if (e.init) e.init(); });
}
float out(int32_t v) { const float a = float(v) / 32768.f; return std::isfinite(a) ? std::clamp(a, -4.f, 4.f) : 0.f; }
} // namespace

int arsVapRecipes() { return int(recipes().size()); }
const char *arsVapRecipeName(int k) { return recipe(k).name; }
int arsVapRecipeRole(int k) { return recipe(k).role; }

// ------------------------------------------------------------------------------------------------ VAP played
struct ArsVap {
  const eng_t *e = &ENG_VAP;
  Mem ck{ENG_VAP.ck_size};
  struct Voice { std::unique_ptr<Mem> data; bool active = false, held = false; int note = -1, age = 0; };
  std::vector<Voice> voices;
  bool poly = false;
  uint64_t heldMask[2] = {0, 0};   // (mono) every note the engine holds in its stack: all of them let go on STOP
  int age = 0;
  int32_t clock = 0;
  struct Event { int32_t at; int note, velocity; bool on; };
  std::vector<Event> queue;   // sorted by time (offs before ons at the same frame)
  // LFOS (build 163): the cooked base values, and the offsets on them now
  int32_t base[32] = {};
  float off[ArsVapDests] = {};
  bool bases = false;
};

ArsVap *arsVapNew(int k, uint32_t seed) {
  initOnce(ENG_VAP);
  auto *v = new ArsVap;
  const Recipe &r = recipe(k);
  int32_t val[ENG_NPAR] = {};
  for (int i = 0; i < ENG_VAP.npar; ++i) val[i] = ENG_VAP.par[i].def;
  for (const Set &s : r.set) val[s.par] = int32_t(std::lround(double(s.v) * 65536.0));
  // The seed: a little of the recipe moved (the cutoff and the decays), so two VAPs of one recipe differ.
  uint32_t h = seed ? seed : 1;
  auto rnd = [&] { h ^= h << 13; h ^= h >> 17; h ^= h << 5; return float(h & 0xffff) / 65536.f; };
  val[CUT] = int32_t(double(val[CUT]) * (0.8 + 0.4 * rnd()));
  val[FD] = int32_t(double(val[FD]) * (0.8 + 0.4 * rnd()));
  for (int i = 0; i < ENG_VAP.npar; ++i) val[i] = std::clamp(val[i], ENG_VAP.par[i].lo, ENG_VAP.par[i].hi);
  ENG_VAP.cook(v->ck.p, val);
  if (amalthea_vap_bases() <= int(sizeof v->base / sizeof *v->base)) { amalthea_vap_copy_bases(v->ck.p, v->base); v->bases = true; }
  v->poly = r.poly;
  v->voices.resize(r.poly ? 4 : 1);
  for (auto &x : v->voices) { x.data = std::make_unique<Mem>(ENG_VAP.v_size); ENG_VAP.reset(x.data->p); }
  v->queue.reserve(256);
  return v;
}
void arsVapFree(ArsVap *v) { delete v; }
void arsVapModulate(ArsVap *v, const float *off) {
  if (!v->bases || std::equal(off, off + ArsVapDests, v->off)) return;
  std::copy(off, off + ArsVapDests, v->off);
  amalthea_vap_modulate(v->ck.p, v->base, off);
}
int32_t arsVapClock(const ArsVap *v) { return v->clock; }
bool arsVapNote(ArsVap *v, int32_t start, int32_t length, int note, int velocity) {
  if (v->queue.size() + 2 > v->queue.capacity()) return false;   // (never grows on the audio thread)
  auto put = [&](ArsVap::Event x) {
    auto at = v->queue.end();
    while (at != v->queue.begin() && ((at - 1)->at > x.at || ((at - 1)->at == x.at && (at - 1)->on && !x.on))) --at;
    v->queue.insert(at, x);
  };
  put({start, note, velocity, true});
  put({start + std::max<int32_t>(32, length), note, velocity, false});
  return true;
}
void arsVapRelease(ArsVap *v) {
  v->queue.clear();
  if (!v->poly) {   // the mono voice glides between overlapping notes and keeps them stacked: let go of every one, or
                    // it falls back to an earlier note and holds it for ever
    auto &x = v->voices[0];
    for (int n = 0; n < 128; ++n) if (v->heldMask[n >> 6] >> (n & 63) & 1) v->e->off(x.data->p, v->ck.p, n << 16);
    v->heldMask[0] = v->heldMask[1] = 0;x.held = false;
    return;
  }
  for (auto &x : v->voices) if (x.held) { v->e->off(x.data->p, v->ck.p, x.note << 16); x.held = false; }
}
void arsVapBlock(ArsVap *v, float *stereo) {
  const eng_t *e = v->e;
  std::fill(stereo, stereo + ENG_BLK * 2, 0.f);
  size_t used = 0;
  while (used < v->queue.size() && v->queue[used].at < v->clock + ENG_BLK) {
    const auto &n = v->queue[used++];
    if (!v->poly) {   // one voice, its note stack: a note before the last let go glides (LEGATO)
      auto &x = v->voices[0];
      const int k = std::clamp(n.note, 0, 127);
      if (n.on) { e->on(x.data->p, v->ck.p, n.note << 16, n.velocity); x.active = x.held = true; x.note = n.note; v->heldMask[k >> 6] |= uint64_t(1) << (k & 63); }
      else { e->off(x.data->p, v->ck.p, n.note << 16); v->heldMask[k >> 6] &= ~(uint64_t(1) << (k & 63)); }
      continue;
    }
    if (n.on) {
      auto free = std::find_if(v->voices.begin(), v->voices.end(), [](const ArsVap::Voice &x) { return !x.active; });
      auto &x = free != v->voices.end() ? *free : *std::min_element(v->voices.begin(), v->voices.end(), [](const ArsVap::Voice &a, const ArsVap::Voice &b) { return a.age < b.age; });
      e->reset(x.data->p);e->on(x.data->p, v->ck.p, n.note << 16, n.velocity);
      x.active = x.held = true;x.note = n.note;x.age = ++v->age;
    } else
      for (auto &x : v->voices) if (x.held && x.note == n.note) { e->off(x.data->p, v->ck.p, n.note << 16); x.held = false; break; }
  }
  v->queue.erase(v->queue.begin(), v->queue.begin() + long(used));
  int32_t l[ENG_BLK], r[ENG_BLK];
  for (auto &x : v->voices) {
    if (!x.active) continue;
    std::fill(l, l + ENG_BLK, 0);std::fill(r, r + ENG_BLK, 0);
    if (!e->render(x.data->p, v->ck.p, l, r)) { x.active = false; x.held = false; }
    for (int i = 0; i < ENG_BLK; ++i) { const float a = out(l[i]); stereo[i * 2] += a; stereo[i * 2 + 1] += e->stereo ? out(r[i]) : a; }
  }
  v->clock += ENG_BLK;
}

// ------------------------------------------------------------------------------------------------ the FM kit
struct ArsFmKit {
  static constexpr int Sounds = 7, Voices = Sounds;
  std::unique_ptr<Mem> ck[Sounds];
  struct Voice { std::unique_ptr<Mem> data; bool active = false; int sound = -1, age = 0; int32_t off = 0; bool held = false; };
  Voice voice[Voices];
  int age = 0;
  int32_t clock = 0;
  struct Hit { int32_t at; int sound, velocity; };
  std::vector<Hit> queue;
};
namespace {
int soundOf(int piece) {
  switch (piece) {
    case AdKick: return 0;
    case AdSnare: return 1;
    case AdHatClosed: case AdHatPedal: return 2;
    case AdHatOpen: return 3;
    case AdTom1: case AdTom2: case AdTom3: case AdTom4: return 5;
    case AdRim: return 6;
    default: return 4;   // the cymbals
  }
}
} // namespace
ArsFmKit *arsFmKitNew(uint32_t seed) {
  initOnce(ENG_FMDRUM);
  auto *k = new ArsFmKit;
  // Each sound: one of its families, the first seed from the kit's that draws it (as the TRACKER finds them).
  static const char *const Families[ArsFmKit::Sounds][4] = {
      {"CRUSH KICK", "DRIVEN KICK", "TIGHT KICK", "IMPACT"}, {"CLAP", "DIRTY SNARE", "FM SNARE", "SLAM"}, {"METAL HAT", "METAL HAT", "METAL HAT", "METAL HAT"},
      {"OPEN HAT", "OPEN HAT", "RATTLE", "OPEN HAT"}, {"CLANG", "STATIC BURST", "CYMBAL", "SCREECH"}, {"TOM", "TOM", "COMB HIT", "TOM"}, {"STAMP", "RIM", "CRUNCH", "FM PERC"}};
  uint32_t h = seed ? seed : 1;
  auto next = [&] { h ^= h << 13; h ^= h >> 17; h ^= h << 5; return h ? h : 1u; };
  for (int s = 0; s < ArsFmKit::Sounds; ++s) {
    const std::string want = Families[s][next() % 4];
    uint32_t pick = next();
    for (int tries = 0; tries < 3000; ++tries) { const uint32_t c = next(); if (want == amalthea_bigorna_drum_family(c)) { pick = c; break; } }
    int32_t val[ENG_NPAR] = {};val[0] = int32_t(pick);
    k->ck[s] = std::make_unique<Mem>(ENG_FMDRUM.ck_size);
    ENG_FMDRUM.cook(k->ck[s]->p, val);
  }
  for (auto &v : k->voice) { v.data = std::make_unique<Mem>(ENG_FMDRUM.v_size); ENG_FMDRUM.reset(v.data->p); }
  k->queue.reserve(128);
  return k;
}
void arsFmKitFree(ArsFmKit *k) { delete k; }
int32_t arsFmKitClock(const ArsFmKit *k) { return k->clock; }
void arsFmKitHit(ArsFmKit *k, int piece, int32_t start, int velocity) {
  if (k->queue.size() >= k->queue.capacity()) return;
  auto at = k->queue.end();
  while (at != k->queue.begin() && (at - 1)->at > start) --at;
  k->queue.insert(at, {start, soundOf(piece), velocity});
}
void arsFmKitBlock(ArsFmKit *k, float *stereo) {
  const eng_t &e = ENG_FMDRUM;
  std::fill(stereo, stereo + ENG_BLK * 2, 0.f);
  size_t used = 0;
  while (used < k->queue.size() && k->queue[used].at < k->clock + ENG_BLK) {
    const auto &h = k->queue[used++];
    if (h.sound == 2) for (auto &v : k->voice) if (v.active && v.sound == 3) v.active = false;   // (the closed hat chokes the open)
    auto *v = &k->voice[h.sound];   // one voice a sound, as a drum machine: a hit retriggers it
    e.reset(v->data->p);e.on(v->data->p, k->ck[h.sound]->p, 60 << 16, h.velocity);
    v->active = v->held = true;v->sound = h.sound;v->age = ++k->age;v->off = k->clock + int32_t(44100 * 0.4);
  }
  k->queue.erase(k->queue.begin(), k->queue.begin() + long(used));
  int32_t l[ENG_BLK], r[ENG_BLK];
  for (auto &v : k->voice) {
    if (!v.active) continue;
    if (v.held && k->clock >= v.off) { e.off(v.data->p, k->ck[v.sound]->p, 60 << 16); v.held = false; }
    std::fill(l, l + ENG_BLK, 0);std::fill(r, r + ENG_BLK, 0);
    if (!e.render(v.data->p, k->ck[v.sound]->p, l, r)) v.active = false;
    float peak = 0;
    for (int i = 0; i < ENG_BLK; ++i) { const float a = out(l[i]); peak = std::fmax(peak, std::fabs(a)); stereo[i * 2] += a; stereo[i * 2 + 1] += a; }
    if (!v.held && peak < 1e-4f) v.active = false;   // (released and below -80 dB: done)
  }
  k->clock += ENG_BLK;
}
} // namespace amalthea
