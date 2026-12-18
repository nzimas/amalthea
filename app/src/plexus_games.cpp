// PLEXUS's Games (docs/PLEXUS.md): the fifty that come with the pedal, as its guide lists them, and the recipes the X
// gestures draw from: families of Games, each with its own ranges, never values at random.
#include "plexus.hpp"
#include <algorithm>
#include <initializer_list>
namespace amalthea {
namespace {
using Fx = PlexusFx;
int stutter(const char *n) { for (int k = 1; k <= PlexusStutters; ++k) if (std::string(plexusStutterName(k)) == n) return k; return 0; }
int drift(const char *n) { for (int k = 1; k <= PlexusDrifts; ++k) if (std::string(plexusDriftName(k)) == n) return k; return 0; }
int wave(const char *n) { for (int k = 1; k <= 100; ++k) if (std::string(plexusWave(k).name) == n) return k; return 0; }
int speed(const char *n) { for (int k = 0; k < PlexusSpeeds; ++k) if (plexusSpeedName(k) == n) return k; return 10; }
int rabit(const char *n) { for (int k = 1; k <= PlexusRabits; ++k) if (std::string(plexusRabitName(k)) == n) return k; return 0; }
Fx pit(int p, const char *follow = "") { Fx f; f.pitch = int8_t(p); f.follow = uint8_t(*follow ? stutter(follow) : 0); return f; }
Fx rev(int how, const char *follow = "", int p = 0) { Fx f = pit(p, follow); f.reverse = uint8_t(how); return f; }
Fx stt(const char *s, const char *follow = "", const char *dft = "", int p = 0) { Fx f = pit(p, follow); f.stutter = uint8_t(stutter(s)); if (*dft) f.drift = uint8_t(drift(dft)); return f; }
Fx lfo(const char *w, const char *spd, int depth, int length = 16, int start = 1, Fx f = Fx()) {
  f.wave = uint8_t(wave(w)); f.speed = uint8_t(speed(spd)); f.depth = uint8_t(depth); f.length = uint8_t(length); f.start = uint8_t(start - 1); return f;
}
Fx red(Fx f, int r) { f.redux = uint8_t(r - 1); return f; }
Fx gli(Fx f, int g) { f.glide = uint8_t(g); return f; }

constexpr int FxPlaces[6] = {PsReadFx, PsUndo, PsReset, PsMutrig, PsInsert, PsOverdub};   // TSW1 .. 4, FSW2, FSW4
void put(PlexusGame &g, int sw, int func, int when = PwNow, bool sustain = false) { auto &s = g.sw[size_t(sw)]; s.func = uint8_t(func); s.when = uint8_t(when); s.sustain = sustain; s.fx = Fx(); }
void putFx(PlexusGame &g, int sw, const Fx &f, int when = PwNow, bool sustain = false) { put(g, sw, PfReadFx, when, sustain); g.sw[size_t(sw)].fx = f; }
PlexusGame labels(const char *name, int when, bool sustain, bool other) {   // Games 1 .. 9
  PlexusGame g; g.name = name;
  auto w = [&](int f) { return plexusFuncAllows(f, when) ? when : int(PwNow); };
  put(g, PsMultiply, other ? PfStack : PfMultiply, w(PfMultiply), sustain);
  put(g, PsInsert, other ? PfInstut : PfInsert, w(PfInsert), sustain);
  put(g, PsReplace, other ? PfSubstitute : PfReplace, w(PfReplace), sustain);
  put(g, PsOverdub, PfOverdub, w(PfOverdub), sustain);
  put(g, PsRecord, PfRecord);
  putFx(g, PsReadFx, other ? rev(1, "1") : pit(12, "2"), when == PwNow ? PwNow : when, sustain);
  put(g, PsUndo, PfUndo); put(g, PsReset, PfReset);
  put(g, PsMutrig, other ? PfPause : PfMutrig, other ? int(PwNow) : w(PfMutrig), sustain);
  return g;
}
PlexusGame heads(const char *name, std::initializer_list<Fx> six, int when, bool sustain, int mix = 10, int feedback = 0) {   // Games 10 .. 41
  PlexusGame g; g.name = name;
  put(g, PsMultiply, PfMultiply, PwBar); put(g, PsReplace, PfOverdub); put(g, PsRecord, PfRecord);
  int k = 0;
  for (const auto &f : six) if (k < 6) putFx(g, FxPlaces[k++], f, when, sustain);
  g.p.mix = uint8_t(mix); g.p.feedback = uint8_t(feedback);
  return g;
}
PlexusGame delay(const char *name, std::initializer_list<Fx> six, int lpf, int hpf) { auto g = heads(name, six, PwNow, false, 10, 10); g.p.lpf = uint8_t(lpf); g.p.hpf = uint8_t(hpf); return g; }

std::array<PlexusGame, PlexusFactoryGames> factory() {
  std::array<PlexusGame, PlexusFactoryGames> g;
  int n = 0;
  auto add = [&](PlexusGame q) { g[size_t(n++)] = std::move(q); };
  add(labels("BASIC", PwNow, false, false));
  add(labels("BASIC II", PwNow, false, true));
  add(labels("ON THE BAR", PwBar, false, false));
  add(labels("ON THE BAR II", PwBar, false, true));
  add(labels("ON THE GRID", PwQuant, false, false));
  add(labels("ON THE GRID II", PwQuant, false, true));
  add(labels("HELD", PwNow, true, false));
  add(labels("HELD ON THE GRID", PwQuant, true, false));
  { auto q = labels("MIXED", PwNow, false, false);
    put(q, PsMultiply, PfMultiply, PwBar); put(q, PsInsert, PfInsert, PwQuant, true); put(q, PsReplace, PfReplace, PwNow, true);
    put(q, PsOverdub, PfOverdub, PwQuant); putFx(q, PsReadFx, stt("8"), PwQuant, true); put(q, PsMutrig, PfMutrig, PwQuant, true); add(q); }
  // 10 .. 21: always on, the FX head alone
  add(heads("OCTAVE UP", {pit(12, "1"), pit(12, "2"), pit(12, "4"), pit(12, "8"), pit(12, "16"), pit(12)}, PwBar, false));
  add(heads("OCTAVE DOWN", {pit(-12, "1"), pit(-12, "2"), pit(-12, "4"), pit(-12, "8"), pit(-12, "16"), pit(-12)}, PwBar, false));
  add(heads("REVERSE", {rev(1, "1"), rev(1, "2"), rev(1, "4"), rev(1, "8"), rev(1, "16"), rev(1)}, PwBar, false));
  { auto q = heads("STUTTER, TWO CLOCKS", {stt("4"), stt("8"), stt("16"), stt("4"), stt("8"), stt("16")}, PwQuant, true);
    for (int k = 3; k < 6; ++k) q.sw[size_t(FxPlaces[k])].when = PwNow; add(q); }
  add(heads("STUTTER, FOLLOWED", {stt("8", "2"), stt("8", "4"), stt("16", "4"), stt("16", "8"), stt("4q", "2"), stt("4t", "2")}, PwBar, false));
  add(heads("KEEP THE ONE", {stt("1s", "2"), stt("1s", "1"), stt("1q", "2"), stt("1q", "1"), stt("1t", "2"), stt("1o", "1")}, PwBar, false));
  add(heads("DRIFT BACK", {stt("2", "", "B"), stt("4", "", "B"), stt("8", "", "B"), stt("16", "", "B"), stt("4t", "", "B"), stt("4q", "", "B")}, PwBar, false));
  add(heads("DRIFT BY TWO", {stt("2", "", "2"), stt("4", "", "2"), stt("8", "", "2"), stt("16", "", "2"), stt("32", "", "2"), stt("64", "", "2")}, PwBar, false));
  add(heads("DRIFT X", {stt("4", "", "X"), stt("8", "", "X"), stt("16", "", "X"), stt("4", "", "BX"), stt("8", "", "BX"), stt("16", "", "BX")}, PwBar, false));
  add(heads("DRIFT Y", {stt("4", "", "Y"), stt("8", "", "Y"), stt("16", "", "Y"), stt("4", "", "BY"), stt("8", "", "BY"), stt("16", "", "BY")}, PwBar, false));
  add(heads("FORWARD", {stt("16", "", "16"), stt("16", "", "4"), stt("8", "", "3"), stt("32", "", "8"), stt("4", "", "W"), stt("8", "", "Z")}, PwBar, false));
  add(heads("BACKWARD", {stt("16", "", "B16"), stt("16", "", "B4"), stt("8", "", "B3"), stt("32", "", "B8"), stt("4", "", "BW"), stt("8", "", "BZ")}, PwBar, false));
  // 22 .. 25: both heads
  add(heads("FIFTH, DRIFTING", {stt("4", "", "W", 7), stt("8", "", "W", 7), stt("16", "", "W", 7), stt("32", "", "W", 7), stt("2", "", "W", 7), stt("4t", "", "W", 7)}, PwBar, false, 5));
  add(heads("FIFTH, BACKWARDS", {stt("4", "", "BW", 7), stt("8", "", "BW", 7), stt("16", "", "BW", 7), stt("32", "", "BW", 7), stt("2", "", "BW", 7), stt("4t", "", "BW", 7)}, PwBar, false, 5));
  add(heads("FIFTH, SLIPPING", {stt("16", "", "B", 7), stt("16", "", "B2", 7), stt("16", "", "B3", 7), stt("16", "", "B4", 7), stt("16", "", "BX", 7), stt("16", "", "BY", 7)}, PwBar, false, 5));
  add(heads("FIFTH BELOW", {stt("16", "", "2", -7), stt("16", "", "4", -7), stt("16", "", "W", -7), stt("16", "", "B2", -7), stt("16", "", "X", -7), stt("16", "", "Y", -7)}, PwBar, false, 5));
  // 26 .. 35: held, and recorded
  add(heads("PITCHES", {pit(12), pit(7), pit(5), pit(-5), pit(-12), pit(-24)}, PwNow, true, 10, 10));
  add(heads("PITCHES ON THE GRID", {pit(12), pit(7), pit(5), pit(-5), pit(-12), pit(-24)}, PwQuant, true, 10, 10));
  { auto q = heads("INTO THE PAST", {lfo("Sine", "0.5 Hz", 1), rev(2), rev(2, "", 12), rev(2, "", -12), rev(2, "", 7), rev(2, "", -5)}, PwNow, true, 10, 10);
    q.sw[PsReadFx].when = PwBar; q.sw[PsReadFx].sustain = false; add(q); }
  add(heads("STUTTER, TUNED", {stt("8"), stt("8", "", "", 12), stt("16", "", "", 7), stt("16", "", "", -12), stt("32", "", "", 12), stt("4", "", "", -5)}, PwNow, true, 10, 10));
  add(heads("STUTTER, TUNED, GRID", {stt("8"), stt("8", "", "", 12), stt("16", "", "", 7), stt("16", "", "", -12), stt("32", "", "", 12), stt("4", "", "", -5)}, PwQuant, true, 10, 10));
  add(heads("STUTTER ON THE GRID", {stt("4"), stt("8"), stt("16"), stt("32"), stt("4t"), stt("4q")}, PwQuant, true, 10, 10));
  add(heads("NOTES", {stt("E2"), stt("G2"), stt("A2"), stt("B2"), stt("D3"), stt("E3")}, PwNow, true, 10, 10));
  add(heads("NOTES ON THE GRID", {stt("E2"), stt("G2"), stt("A2"), stt("B2"), stt("D3"), stt("E3")}, PwQuant, true, 10, 10));
  add(heads("A HANDFUL", {gli(pit(-25), 45), gli(rev(1), 35), red(Fx(), 12), stt("32"), pit(12), stt("16", "", "B2")}, PwNow, true, 10, 10));
  add(heads("ANOTHER HANDFUL", {red(pit(-12), 24), gli(pit(12), 30), stt("64", "", "16"), rev(1, "4"), stt("B1"), lfo("Squa", "/8", 12)}, PwNow, true, 10, 10));
  // 36 .. 40: delays (DECAY below full, OVERDUB on)
  add(delay("TAPE DELAY", {lfo("Sin3", "1 Hz", 1), lfo("-Sn5", "0.5 Hz", 1), lfo("-Sn9", "2 Hz", 1), lfo("Sine", "6 Hz", 1), lfo("-Sn4", "0.3 Hz", 2), lfo("-Sn7", "3 Hz", 1)}, 4, 3));
  add(delay("SHIMMER", {stt("16", "", "B", 12), stt("16", "", "B2", 7), stt("8", "", "B", 12), stt("16", "", "2", -12), stt("32", "", "B4", 12), stt("16", "", "B3", 19)}, 3, 5));
  add(delay("DRIFTING DELAY", {stt("8", "", "B2"), stt("8", "", "2"), stt("16", "", "B4"), stt("16", "", "4"), stt("4", "", "BX"), stt("4", "", "X")}, 2, 2));
  add(delay("BACK AND UP", {rev(2), rev(2, "", 12), rev(2, "", -12), rev(2, "", 7), rev(2, "", -5), rev(2, "", 5)}, 2, 2));
  { auto q = delay("FLANGER DELAY", {lfo("Sine", "0.2 Hz", 1), lfo("Sine", "0.5 Hz", 1), lfo("Sin2", "0.3 Hz", 1), lfo("Sin4", "1 Hz", 1), lfo("Sine", "0.1 Hz", 1), lfo("Sin1", "2 Hz", 1)}, 1, 1); q.p.mix = 5; add(q); }
  // 41 .. 44: the special modes
  { auto q = labels("SWELL 1", PwNow, false, false); q.p.exp = PeSwell1; add(q); }
  { auto q = labels("SWELL 2", PwNow, false, false); q.p.exp = PeSwell2; add(q); }
  for (int k = 0; k < 2; ++k) {
    auto q = labels(k ? "FORCE DRY, GRID" : "FORCE DRY", k ? PwQuant : PwNow, true, false); q.p.forceDry = true; q.p.feedback = 10;
    put(q, PsMultiply, PfMultiply, PwBar); put(q, PsOverdub, PfOverdub); putFx(q, PsReadFx, stt(k ? "16" : "8"), k ? PwQuant : PwNow, true); put(q, PsMutrig, PfMute, PwNow, true); add(q);
  }
  // 45 .. 50: after the guests' names; the first five live on the LFOs
  add(heads("LFO MELODIES", {lfo("Tria", "/4", 7), lfo("Tri4", "/8", 12, 10), lfo("saW3", "/8", 5), lfo("Xaw4", "/8", 7, 12), lfo("Tri2", "/6", 12), lfo("Saw5", "/8", 7, 14)}, PwBar, false));
  add(heads("LFO AND STUTTER", {lfo("Tria", "/16", 12, 16, 1, stt("4", "2")), lfo("-sW4", "/16", 7, 11, 1, stt("8", "4")), lfo("Xtr1", "/16", 12, 16, 3, stt("1s", "2")), lfo("-Xw6", "/8", 7, 7), lfo("Saw8", "/16", 12, 13, 1, stt("2", "1")), lfo("Xaw6", "/12", 5)}, PwBar, false));
  add(heads("LFO IN PIECES", {lfo("Xtr4", "/16", 24), lfo("Xtr8", "/16", 12), lfo("-XS7", "/8", 19, 15), lfo("Xtr6", "/32", 12, 9), lfo("-XS3", "/16", 24, 13), lfo("Xtr9", "/8", 7)}, PwQuant, true, 10, 10));
  add(heads("LFO CHORDS", {lfo("Tria", "/64", 7), lfo("Squa", "/32", 12), lfo("Tri1", "/48", 12), lfo("Xaw2", "/64", 7), lfo("saW5", "/32", 19), lfo("-Xaw", "/48", 12)}, PwBar, false, 6));
  add(heads("LFO AS A VOICE", {lfo("Tria", "E2", 12), lfo("Squa", "A2", 7), lfo("Sine", "D3", 5), lfo("saW6", "E3", 12), lfo("Xtr2", "B2", 24), lfo("Step", "G2", 12)}, PwNow, true, 10, 10));
  { auto q = labels("CUTS", PwQuant, false, false);
    put(q, PsMultiply, PfMultiply, PwRound); put(q, PsInsert, PfInstut, PwQuant, true); put(q, PsReplace, PfSubstitute, PwQuant, true); put(q, PsOverdub, PfRevins, PwQuant, true);
    putFx(q, PsReadFx, stt("16"), PwQuant, true); put(q, PsMutrig, PfTrig, PwQuant, true); q.p.quantDiv = 7; add(q); }
  for (auto &q : g) plexusCheck(q);
  return g;
}

// ---- the recipes. Each writes a whole Game; what a Game needs to be played at all (RECORD, and UNDO or a way to layer)
// is always on it.
struct Draw {
  uint32_t &seed;
  int upTo(int n) { return n > 0 ? int((plexusNext(seed) >> 8) % uint32_t(n)) : 0; }
  int range(int lo, int hi) { return lo + upTo(hi - lo + 1); }
  bool chance(int percent) { return upTo(100) < percent; }
  template <class T> T pick(std::initializer_list<T> l) { return *(l.begin() + upTo(int(l.size()))); }
};
struct Recipe { const char *name; uint8_t kind; };
enum { RkFunctions, RkHeads, RkHeld, RkDelay, RkLfo, RkCuts };
const Recipe Recipes[PlexusRecipes] = {
  {"LAYERS", RkFunctions}, {"LONG FORM", RkFunctions}, {"GRID", RkFunctions}, {"HANDS ON", RkFunctions}, {"BLIND CUTS", RkFunctions},
  {"OCTAVES", RkHeads}, {"MIRRORS", RkHeads}, {"KEEP THE ONE", RkHeads}, {"SLOW DRIFT", RkHeads}, {"BACKWARD DRIFT", RkHeads}, {"HARMONY", RkHeads},
  {"TURNTABLE", RkHeld}, {"NOTES", RkHeld}, {"STUTTERS", RkHeld}, {"CRUSHED", RkHeld}, {"MEMORY", RkHeld}, {"BROKEN GRID", RkHeld},
  {"TAPE", RkDelay}, {"SHIMMER", RkDelay}, {"DRIFTING DELAY", RkDelay}, {"REVERSE DELAY", RkDelay}, {"FLANGER", RkDelay}, {"DARK DUB", RkDelay},
  {"ARPEGGIOS", RkLfo}, {"STOP AND GO", RkLfo}, {"WOBBLE", RkLfo}, {"OSCILLATOR", RkLfo}, {"CUT AND PITCH", RkLfo},
  {"CUT UP", RkCuts}, {"REVINS", RkCuts},
};
const char *pickName(Draw &d, std::initializer_list<const char *> l) { return d.pick(l); }
// One ReadFX of a recipe.
Fx recipeFx(int r, Draw &d) {
  Fx f;
  switch (r) {
  case 0: case 2: f = d.chance(50) ? pit(d.pick({12, -12, 7, -5}), pickName(d, {"1", "2", "4"})) : stt(pickName(d, {"4", "8", "16"})); break;
  case 1: f = d.chance(50) ? rev(1, pickName(d, {"1", "2"})) : pit(d.pick({-12, 12, -24}), "1"); break;
  case 3: f = d.chance(50) ? gli(pit(d.pick({-25, -12, 12})), d.range(15, 50)) : stt(pickName(d, {"8", "16", "32"})); break;
  case 4: f = stt(pickName(d, {"4", "8", "16", "4t"})); break;
  case 5: f = pit(d.pick({12, 12, -12, -12, 24, -24, 7, -5}), pickName(d, {"1", "2", "4", "8", "16"})); break;
  case 6: f = rev(1, pickName(d, {"1", "2", "4", "8", "16"}), d.chance(25) ? d.pick({12, -12}) : 0); break;
  case 7: f = stt(pickName(d, {"1s", "1q", "1o", "1t", "2s", "2q"}), pickName(d, {"1", "2"}), "", d.chance(20) ? d.pick({12, -12}) : 0); break;
  case 8: f = stt(pickName(d, {"4", "8", "16", "32"}), "", pickName(d, {"16", "8", "6", "4", "3", "2", "W", "X"})); break;
  case 9: f = stt(pickName(d, {"4", "8", "16", "4t", "4q"}), "", pickName(d, {"B", "B2", "B3", "B4", "BW", "BX", "BY"})); break;
  case 10: f = stt(pickName(d, {"8", "16", "16", "32"}), "", pickName(d, {"W", "X", "Y", "B", "B2", "BW"}), d.pick({7, 7, -5, 5, 12, -12, -7, 3, 4})); break;
  case 11: f = d.chance(30) ? gli(pit(-25), d.range(20, 70)) : d.chance(50) ? gli(rev(1), d.range(15, 55)) : gli(pit(d.pick({12, -12, 7, -24})), d.range(10, 50)); break;
  case 12: f.stutter = uint8_t(PlexusFractions + 1 + d.pick({0, 3, 5, 7, 10, 12, 15, 17, 19, 22, 24, 27, 29, 31, 34, 36})); if (d.chance(25)) f.drift = uint8_t(drift(pickName(d, {"16", "8", "B16"}))); break;
  case 13: f = stt(pickName(d, {"4", "8", "16", "32", "64", "4t", "4o", "4q"}), "", d.chance(25) ? pickName(d, {"2", "B2", "4"}) : ""); break;
  case 14: f = red(d.chance(50) ? stt(pickName(d, {"8", "16", "32"})) : pit(d.pick({0, -12, 12, -24})), d.pick({6, 10, 16, 24, 40, 64})); break;
  case 15: f = d.chance(60) ? rev(2, "", d.pick({0, 0, 12, -12, 7, -5})) : Fx(); if (!f.reverse) f.habit = uint8_t(d.range(1, 6)); break;
  case 16: f = stt(pickName(d, {"8", "16", "4s", "4o", "4q"}), "", "", d.pick({0, 12, -12, 7, -5})); if (d.chance(30)) f.reverse = 1; if (d.chance(20)) f.rabit = uint8_t(rabit(pickName(d, {"1/8", "1/16", "3/16"}))); break;
  case 17: f = lfo(pickName(d, {"Sine", "Sin2", "Sin3", "-Sn4", "-Sn5", "-Sn9"}), pickName(d, {"0.2 Hz", "0.3 Hz", "0.5 Hz", "1 Hz", "2 Hz", "6 Hz"}), 1); f.savarts = int8_t(d.range(-3, 3)); break;
  case 18: f = stt(pickName(d, {"8", "16", "16", "32"}), "", pickName(d, {"B", "B2", "B3", "B4"}), d.pick({12, 12, 7, 19, 24, -12})); break;
  case 19: f = stt(pickName(d, {"4", "8", "16"}), "", pickName(d, {"2", "B2", "4", "B4", "X", "BX"})); break;
  case 20: f = rev(d.chance(40) ? 1 : 2, "", d.pick({0, 0, 12, -12, 7, 5})); break;
  case 21: f = lfo(pickName(d, {"Sine", "Sin1", "Sin2", "Sin4"}), pickName(d, {"0.05 Hz", "0.1 Hz", "0.2 Hz", "0.3 Hz", "0.5 Hz"}), 1); break;
  case 22: f = d.chance(50) ? pit(d.pick({-12, -5}), pickName(d, {"4", "8"})) : lfo("Sin3", pickName(d, {"0.3 Hz", "0.5 Hz"}), 1); break;
  case 23: f = lfo(pickName(d, {"Tria", "Tri1", "Tri3", "Tri4", "saW", "saW1", "saW3", "Xaw", "Xaw1", "Xaw4", "Xaw6"}), pickName(d, {"/4", "/6", "/8", "/8", "/12", "/16"}), d.pick({5, 7, 7, 12, 12, 19}), d.pick({16, 16, 12, 10, 7, 5})); break;
  case 24: f = lfo(pickName(d, {"-saW", "-sW2", "-sW5", "-sW7", "-Saw", "-Sw3", "-Sw6", "-Xaw", "-Xw4", "Squa", "Step"}), pickName(d, {"/8", "/8", "/16"}), d.pick({7, 12, 12, 24}), d.range(8, 16)); break;
  case 25: f = lfo(pickName(d, {"Sine", "Sin1", "Sin3", "Sin4", "-Sn1", "-Sn6"}), pickName(d, {"/2", "/4", "/8", "/16"}), d.pick({2, 3, 5, 7, 12})); break;
  case 26: f = lfo(pickName(d, {"Tria", "Squa", "Sine", "saW2", "Xtr2", "Step"}), pickName(d, {"E1", "G1", "A1", "B1", "D2", "E2", "A2", "E3"}), d.pick({5, 7, 12, 24})); break;
  case 27: f = lfo(pickName(d, {"Tria", "Tri4", "Xtr1", "Xtr5", "Xtr8", "-sW4", "-XS2", "-XS6"}), pickName(d, {"/8", "/16", "/16", "/32"}), d.pick({7, 12, 12, 24}), d.range(5, 16), d.range(1, 8), stt(pickName(d, {"2", "4", "1s", "1q"}), pickName(d, {"1", "2", "4"}))); break;
  default: f = stt(pickName(d, {"8", "16", "32"}), "", "", d.pick({0, 0, 12, -12})); break;
  }
  return f;
}
int recipeWhen(int r, Draw &d) { const int k = Recipes[r].kind; return k == RkHeld ? (r == 16 || d.chance(45) ? PwQuant : PwNow) : k == RkDelay ? int(PwNow) : k == RkCuts ? int(PwQuant) : d.chance(80) ? int(PwBar) : int(PwQuant); }
} // namespace

uint32_t plexusNext(uint32_t &s) { if (!s) s = 0x6d2b79f5u; s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
const PlexusGame &plexusFactory(int n) { static const auto g = factory(); return g[size_t(std::clamp(n, 1, PlexusFactoryGames) - 1)]; }
const char *plexusRecipeName(int r) { return r < 0 || r >= PlexusRecipes ? "" : Recipes[r].name; }

void plexusDrawGame(PlexusGame &g, int r, uint32_t seed) {
  Draw d{seed};
  for (int k = 0; k < 4; ++k) plexusNext(seed);
  r = std::clamp(r, 0, PlexusRecipes - 1);
  const int kind = Recipes[r].kind;
  g = PlexusGame();
  if (kind == RkFunctions || kind == RkCuts) {
    const int when = r == 0 || r == 3 ? int(PwNow) : r == 1 ? int(PwBar) : int(PwQuant);
    const bool held = r == 3 || r == 4 || kind == RkCuts;
    g = labels("", when, held, false);
    const int layer = d.pick({int(PfMultiply), int(PfMultiply), int(PfStack)});
    put(g, PsMultiply, layer, r == 1 || d.chance(50) ? PwBar : PwRound);
    put(g, PsInsert, d.pick({int(PfInsert), int(PfInstut)}), when, held);
    put(g, PsReplace, d.pick({int(PfReplace), int(PfSubstitute)}), when, held);
    put(g, PsOverdub, d.chance(r == 0 ? 25 : 8) ? PfHalfDub : PfOverdub, r == 1 ? int(PwBar) : int(PwNow), held && r != 4);
    if (r == 0) put(g, PsMutrig, d.pick({int(PfMutrig), int(PfPause), int(PfMute)}));
    if (r == 4) { g.p.forceDry = true; g.p.feedback = 10; put(g, PsMutrig, PfMute, PwNow, true); }
    if (r == 28) { put(g, PsOverdub, d.pick({int(PfRevins), int(PfSubstitute)}), PwQuant, true); put(g, PsInsert, PfInstut, PwQuant, true); put(g, PsMutrig, PfTrig, PwQuant, true); }
    if (r == 29) { put(g, PsInsert, PfRevins, PwQuant, true); put(g, PsMutrig, d.chance(50) ? PfTrig : PfMute, PwQuant, true); }
    put(g, PsRecord, PfRecord);
    putFx(g, PsReadFx, recipeFx(r, d), when, held);
    if (when == PwQuant) g.p.quantDiv = uint8_t(d.pick({3, 6, 6, 7, 2, 4}));   // 4 8 8 16 3 5
  } else {
    put(g, PsMultiply, PfMultiply, PwBar); put(g, PsReplace, PfOverdub); put(g, PsRecord, PfRecord);
    const int when = recipeWhen(r, d);
    const bool held = kind == RkHeld || (kind == RkLfo && d.chance(25));
    for (int k = 0; k < 6; ++k) {
      Fx f = recipeFx(r, d);
      for (int again = 0; again < 6; ++again) {         // (six different ones)
        bool same = plexusFxPlain(f);
        for (int j = 0; j < k; ++j) same |= g.sw[size_t(FxPlaces[j])].fx == f;
        if (!same) break;
        f = recipeFx(r, d);
      }
      putFx(g, FxPlaces[k], f, when, held);
    }
    if (kind == RkHeld || kind == RkDelay) g.p.feedback = 10;
    if (r == 10) { g.p.mix = uint8_t(d.range(4, 6)); g.p.feedback = 0; }
    if (r == 21) g.p.mix = 5;
    if (r == 26 || r == 23) g.p.mix = uint8_t(d.pick({10, 10, 7, 5}));
    if (kind == RkDelay) {
      g.p.lpf = uint8_t(r == 22 ? d.range(7, 9) : d.range(1, 6)); g.p.hpf = uint8_t(r == 22 ? d.range(2, 5) : d.range(1, 5));
    }
    if (when == PwQuant) g.p.quantDiv = uint8_t(d.pick({3, 6, 6, 7, 2, 4}));
  }
  g.p.scrollDiv = uint8_t(d.pick({0, 0, 1, 2, 3}));
  g.p.scrollQuant = uint8_t(d.pick({0, 1, 2}));
  g.name = Recipes[r].name; g.recipe = int16_t(r);
  plexusCheck(g);
}
void plexusDrawFx(PlexusFx &f, uint32_t seed, int recipe) {
  Draw d{seed};
  for (int k = 0; k < 4; ++k) plexusNext(seed);
  const PlexusFx was = f;
  for (int k = 0; k < 8; ++k) { f = recipeFx(recipe >= 0 && recipe < PlexusRecipes ? recipe : d.upTo(PlexusRecipes), d); if (!plexusFxPlain(f) && f != was) return; }
}
void plexusVaryGame(PlexusGame &g, uint32_t seed) {
  Draw d{seed};
  for (int k = 0; k < 4; ++k) plexusNext(seed);
  if (g.recipe < 0 || g.recipe >= PlexusRecipes) {      // a Game of the pedal's, or the player's: its ReadFX move a little
    bool any = false;
    for (auto &s : g.sw) if (s.func == PfReadFx && (d.chance(60) || !any)) {
      any = true;
      if (s.fx.stutter) s.fx.stutter = uint8_t(std::clamp(int(s.fx.stutter) + d.pick({-2, -1, 1, 2}), 1, PlexusStutters));
      else if (s.fx.wave) { s.fx.wave = uint8_t(std::clamp(int(s.fx.wave) + d.pick({-2, -1, 1, 2}), 1, 100)); s.fx.length = uint8_t(d.pick({16, 12, 10, 7})); }
      else if (s.fx.pitch) s.fx.pitch = int8_t(d.pick({12, -12, 7, -5, 5, -7}));
      else plexusDrawFx(s.fx, plexusNext(seed));
      if (s.fx.drift && d.chance(50)) s.fx.drift = uint8_t(std::clamp(int(s.fx.drift) + d.pick({-1, 1}), 1, PlexusDrifts));
    }
    if (!any) for (int sw : {PsMultiply, PsInsert, PsReplace}) if (d.chance(60)) plexusDrawSwitch(g, sw, plexusNext(seed));
    plexusCheck(g);
    return;
  }
  PlexusGame other;
  plexusDrawGame(other, g.recipe, plexusNext(seed));
  int moved = 0;
  for (int k = 0; k < PlexusSwitches; ++k) if (d.chance(45)) { g.sw[size_t(k)] = other.sw[size_t(k)]; ++moved; }
  if (!moved) g.sw[PsReadFx] = other.sw[PsReadFx];
  if (d.chance(40)) { g.p.lpf = other.p.lpf; g.p.hpf = other.p.hpf; }
  if (d.chance(30)) g.p.quantDiv = other.p.quantDiv;
  plexusCheck(g);
}
void plexusDrawSwitch(PlexusGame &g, int sw, uint32_t seed) {
  Draw d{seed};
  for (int k = 0; k < 4; ++k) plexusNext(seed);
  auto &s = g.sw[size_t(std::clamp(sw, 0, PlexusSwitches - 1))];
  if (s.func == PfReadFx) { plexusDrawFx(s.fx, plexusNext(seed), g.recipe >= 0 && Recipes[g.recipe].kind != RkFunctions && Recipes[g.recipe].kind != RkCuts ? int(g.recipe) : -1); return; }
  auto family = [&](std::initializer_list<int> l) { int f = s.func; for (int k = 0; k < 8 && f == s.func; ++k) f = d.pick(l); s.func = uint8_t(f); };
  switch (s.func) {
  case PfMultiply: case PfStack: family({PfMultiply, PfStack}); s.when = uint8_t(d.pick({int(PwBar), int(PwRound), int(PwQuant)})); break;
  case PfInsert: case PfInstut: case PfRevins: family({PfInsert, PfInstut, PfRevins}); s.when = uint8_t(d.pick({int(PwNow), int(PwBar), int(PwQuant)})); break;
  case PfReplace: case PfSubstitute: family({PfReplace, PfSubstitute}); s.when = uint8_t(d.pick({int(PwNow), int(PwQuant)})); break;
  case PfOverdub: case PfHalfDub: family({PfOverdub, PfHalfDub}); break;
  case PfMute: case PfPause: case PfMutrig: case PfTrig: family({PfMute, PfPause, PfMutrig, PfTrig}); s.when = uint8_t(d.pick({int(PwNow), int(PwQuant)})); break;
  default: s.func = PfReadFx; plexusDrawFx(s.fx, plexusNext(seed)); break;   // (UNDO, RESET, RECORD: the switch becomes a ReadFX... but RECORD)
  }
  if (sw == PsRecord) { s.func = PfRecord; s.when = PwNow; s.sustain = false; }
  plexusCheck(g);
}
} // namespace amalthea
