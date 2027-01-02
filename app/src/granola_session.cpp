// GRANOLA's session files (granola.hpp). Plain text, one fact a line, written to a temporary file
// and renamed into place, so a session on the card is always whole.
#include "granola.hpp"
#include "vault.hpp"
#include <utility>
#include "lifeblood.hpp"
#include "speakers.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
namespace amalthea {
namespace {
// 6: MANGLER (each sound's mangle and its design; a track's MODE). 5: the SYNTH source and the TEMPO. 4: four LFOs and the MOD MATRIX. 3: the filter replaces BRIGHT. 2: PITCH. Older files load
// (their two LFOs become matrix routes, BRIGHT is dropped, PITCH centred).
constexpr const char *Magic = "AMALTHEA GRANOLA 6", *MagicV5 = "AMALTHEA GRANOLA 5", *MagicV4 = "AMALTHEA GRANOLA 4", *MagicV3 = "AMALTHEA GRANOLA 3", *MagicV2 = "AMALTHEA GRANOLA 2", *MagicV1 = "AMALTHEA GRANOLA 1";
void writeSound(std::ostream &o, const GranolaSound &s) {
  for (float v : s.value) o << v << ' ';
  o << s.tune << ' ' << s.fine << ' ' << s.pan << ' ' << s.width << ' ' << s.ring << ' ' << s.filter << ' ' << s.cutoff << ' ' << s.resonance << ' ' << s.delay << ' ' << s.reverb;
  for (auto &l : s.lfo) o << ' ' << int(l.shape) << ' ' << l.rate << ' ' << l.phase;
  for (auto &row : s.mod) for (auto a : row) o << ' ' << int(a);
  o << ' ' << s.mangleSeed;
  for (float v : s.mangle) o << ' ' << v;
  o << ' ' << int(s.lfoOff);   // (build 115: older builds stop before it)
  o << ' ' << s.ballsySeed;for (float v : s.balls) o << ' ' << v;   // BALLSY (build 118: older builds stop before it)
  o << ' ' << s.fugitiveSeed;for (auto &h : s.fugHead) for (float v : h) o << ' ' << v;for (float v : s.fugSubject) o << ' ' << v;   // FUGITIVE (build 125)
  o << " stick " << s.stickTurn;for (auto a : s.stick) o << ' ' << int(a);   // the right stick (build 200: older builds stop before it)
  o << " pace 1";   // FUGITIVE's SPEED and RESOLUTION as steps of 8 and 6 (build 292; before it 9 and 5)
  o << " bricks " << s.brickSeed;for (float v : s.brick) o << ' ' << v;   // BRICKLAYER (build 292: older builds stop before it)
  o << ' ' << int(s.brickCount);for (int k = 0; k < s.brickCount; ++k) o << ' ' << int(s.brickNote[size_t(k)].step) << ' ' << int(s.brickNote[size_t(k)].octave);
}
bool readSound(std::istream &in, GranolaSound &s, int values, bool filter, bool matrix, bool mangle) {
  GranolaSound r;
  for (int k = 0; k < values; ++k) { auto &v = r.value[size_t(k)]; in >> v; v = std::clamp(v, 0.f, 1.f); }
  in >> r.tune >> r.fine >> r.pan >> r.width >> r.ring;
  if (filter) in >> r.filter >> r.cutoff >> r.resonance; else { float bright = 0; in >> bright; }
  in >> r.delay >> r.reverb;
  if (matrix) {
    for (auto &l : r.lfo) { int shape = 0; in >> shape >> l.rate >> l.phase; l.shape = uint8_t(std::clamp(shape, 0, GranolaLfoShapes - 1)); }
    for (auto &row : r.mod) for (auto &a : row) { int v = 0; in >> v; a = int8_t(std::clamp(v, -100, 100)); }
  } else {   // two LFOs, each with its own target and depth: they become LFO 1 and 2 and a route each
    for (int k = 0; k < 2; ++k) {
      int shape = 0, target = 0; float depth = 0; auto &l = r.lfo[size_t(k)];
      in >> shape >> target >> l.rate >> depth >> l.phase;
      l.shape = uint8_t(std::clamp(shape, 0, GranolaLfoShapes - 1));
      const int dest = granolaDestOfParam(target);
      if (dest >= 0) r.mod[size_t(dest)][size_t(k)] = int8_t(std::clamp(int(std::lround(depth * 100)), -100, 100));
    }
  }
  for (auto &l : r.lfo) { l.rate = std::clamp(l.rate, GranolaRateMin, GranolaRateMax); l.phase = std::clamp(l.phase, 0.f, 1.f); }
  if (mangle) { in >> r.mangleSeed; for (auto &v : r.mangle) { in >> v; v = std::clamp(v, 0.f, 1.f); } }
  if (!in) return false;
  if (mangle) { int off = 0; if (in >> off) r.lfoOff = off != 0; else in.clear(); }   // (before build 115: on)
  if (mangle) {   // BALLSY (before build 118: its defaults)
    uint32_t seed = 0; std::array<float, BallsyParams> b{};bool whole = bool(in >> seed);
    for (auto &v : b) if (whole && !(in >> v)) whole = false;
    if (whole) { r.ballsySeed = seed; for (size_t k = 0; k < b.size(); ++k) r.balls[k] = std::clamp(b[k], 0.f, 1.f); }
    // FUGITIVE (before build 125: its defaults)
    uint32_t fseed = 0;std::array<std::array<float, FugitiveHeadParams>, FugitiveHeads> heads{};std::array<float, FugitiveSubjectParams> subject{};
    bool fwhole = whole && bool(in >> fseed);
    for (auto &h : heads) for (auto &v : h) if (fwhole && !(in >> v)) fwhole = false;
    for (auto &v : subject) if (fwhole && !(in >> v)) fwhole = false;
    if (fwhole) {
      r.fugitiveSeed = fseed;
      for (size_t h = 0; h < heads.size(); ++h) for (size_t k = 0; k < heads[h].size(); ++k) r.fugHead[h][k] = std::clamp(heads[h][k], 0.f, 1.f);
      for (size_t k = 0; k < subject.size(); ++k) r.fugSubject[k] = std::clamp(subject[k], 0.f, 1.f);
    }
    // the right stick (before build 200: none)
    std::string word;float turn = 0;std::array<int8_t, GranolaDests> stick{};
    bool swhole = fwhole && bool(in >> word) && word == "stick" && bool(in >> turn);
    for (auto &a : stick) { int v = 0; if (swhole && !(in >> v)) swhole = false; a = int8_t(std::clamp(v, -100, 100)); }
    if (swhole && std::isfinite(turn)) { r.stick = stick; r.stickTurn = std::clamp(turn, -1.f, 1.f); }
    if (fwhole && !(swhole && in >> word && word == "pace")) {   // (before build 292) SPEED to the nearest half or double, RESOLUTION as it was
      constexpr int speed[9] = {3, 3, 4, 4, 5, 6, 6, 7, 7};   // x1/4, x1/3, x1/2, x2/3, x1, x1.5, x2, x3, x4
      for (auto &h : r.fugHead) { auto &v = h[size_t(FgSpeed - FgDirection)]; v = granolaFugitiveValue(speed[granolaFugitiveStep(v, 9)], FugitiveSpeeds); }
      auto &v = r.fugSubject[size_t(FgRate - FgHead)]; v = granolaFugitiveValue(granolaFugitiveStep(v, 5), FugitiveRates);
    } else if (fwhole) {   // BRICKLAYER (before build 292: its defaults)
      int pace = 0, count = 0;uint32_t bseed = 0;std::array<float, BricksParams> brick{};std::array<BrickNote, BricksMax> notes{};
      bool bwhole = bool(in >> pace >> word) && word == "bricks" && bool(in >> bseed);
      for (auto &v : brick) if (bwhole && !(in >> v)) bwhole = false;
      bwhole = bwhole && bool(in >> count) && count >= 0 && count <= BricksMax;
      for (int k = 0; bwhole && k < count; ++k) {
        int step = 0, octave = 0;
        if (!(in >> step >> octave)) bwhole = false;
        notes[size_t(k)] = {int8_t(std::clamp(step, 0, 11)), int8_t(std::clamp(octave, -4, 5))};
      }
      if (bwhole) { r.brickSeed = bseed; r.brickNote = notes; r.brickCount = uint8_t(count); for (size_t k = 0; k < brick.size(); ++k) r.brick[k] = std::clamp(brick[k], 0.f, 1.f); }
    }
    in.clear();
  }
  r.tune = std::clamp(r.tune, -24, 24); r.fine = std::clamp(r.fine, -50, 50);
  r.pan = std::clamp(r.pan, -1.f, 1.f);
  r.filter = std::clamp(r.filter, 0, GranolaFilterModes - 1);
  for (float *v : {&r.width, &r.ring, &r.cutoff, &r.resonance, &r.delay, &r.reverb}) *v = std::clamp(*v, 0.f, 1.f);
  s = r;
  return true;
}
void writeSynth(std::ostream &o, const GranolaSynth &y) {
  const auto &l = y.line;
  o << y.recipe << ' ' << y.seed << ' ' << y.lineSeed;
  for (auto v : y.value) o << ' ' << v;
  for (int v : {int(l.pitch), int(l.rhythm), int(l.density), int(l.complexity), int(l.range), int(l.leap), int(l.form), int(l.swing), int(l.accent), int(l.legato), int(l.bars), int(l.octave)}) o << ' ' << v;
  o << ' ' << y.engine;   // the ENGINE last (older builds pass it over: HYBRID)
  if (y.engine == GeVault) granolaWriteTone(o, y);   // (VAULT's: the machine, the recipe, what is not as at rest)
  if (y.engine == GeMetalbox) for (auto v : y.more) o << ' ' << v;   // and the rest of METALBOX's values
  if (y.engine == GeCorpus) o << ' ' << y.wish.seed << ' ' << y.wish.recipe << ' ' << int(y.wish.locks) << ' ' << int(y.wish.curated) << ' ' << int(y.wish.pick) << ' ' << y.wish.parent << ' ' << int(y.partLocks) << ' ' << int(y.curate);   // CORPUS: which creature (its sound is a file on the card), the locks, CURATION
}
bool readSynth(std::istream &l, GranolaSynth &out) {
  GranolaSynth y; l >> y.recipe >> y.seed >> y.lineSeed;
  for (auto &v : y.value) l >> v;
  int f[12] = {};
  for (int &v : f) l >> v;
  if (!l) return false;
  int engine = GeHybrid; if (l >> engine) y.engine = engine == GeVault ? int(GeVault) : std::clamp(engine, 0, GranolaSynthEngines - 1);   // (before build 109: HYBRID)
  if (y.engine == GeMetalbox) for (auto &v : y.more) { int x = 0;if (l >> x) v = int16_t(std::clamp(x, 0, 100)); }
  if (y.engine == GeCorpus) {
    int recipe = 0, locks = 0, curated = 1, pick = 0, held = 0, on = 1;
    if (!(l >> y.wish.seed >> recipe >> locks >> curated >> pick >> y.wish.parent >> held >> on)) return false;
    y.wish.recipe = int16_t(std::clamp(recipe, 0, corpusRecipes() - 1));y.wish.locks = uint8_t(locks & 7);y.wish.curated = curated == 1;y.wish.pick = uint8_t(std::clamp(pick, 0, CorpusBrood - 1));y.partLocks = uint8_t(held & 7);y.curate = on == 1;
  }
  auto &d = y.line;
  d.pitch = uint8_t(std::clamp(f[0], 0, GranolaPitchEngines - 1)); d.rhythm = uint8_t(std::clamp(f[1], 0, GranolaRhythmEngines - 1));
  uint8_t *pc[] = {&d.density, &d.complexity, &d.range, &d.leap, &d.form, &d.swing, &d.accent, &d.legato};
  for (int k = 0; k < 8; ++k) *pc[k] = uint8_t(std::clamp(f[2 + k], 0, 100));
  d.bars = uint8_t(std::clamp(f[10], 1, 4)); d.octave = int8_t(std::clamp(f[11], -2, 2));
  if (y.engine == GeVault) { if (!granolaReadTone(l, y)) y = GranolaSynth(); }   // (a machine this build has not: the track without it)
  else y.recipe = std::clamp(y.recipe, 0, granolaSynthRecipes(y.engine) - 1);
  out = y;
  return true;
}
void writeFx(std::ostream &o, const GranolaFx &x) {
  o << x.delayTime << ' ' << x.delayFeedback << ' ' << std::min(100, x.delayTone * 2) << ' ' << x.delayLevel << ' ' << x.reverbDecay << ' ' << x.reverbPredelay
    << ' ' << x.reverbWidth << ' ' << x.reverbLow << ' ' << x.reverbHigh << ' ' << x.reverbLevel
    << ' ' << x.compThreshold << ' ' << x.compRatio << ' ' << x.compAttack << ' ' << x.compRelease
    << ' ' << x.delayTone   // (build 115: TONE both ways; older builds read the darkening alone, third)
    << ' ' << int(x.compOn) << ' ' << x.compMakeup;   // (build 274: the COMPRESSOR's ON / OFF and MAKEUP)
}
void readFx(std::istream &l, GranolaFx &x) {
  l >> x.delayTime >> x.delayFeedback >> x.delayTone >> x.delayLevel >> x.reverbDecay >> x.reverbPredelay >> x.reverbWidth >> x.reverbLow >> x.reverbHigh >> x.reverbLevel;
  // The COMPRESSOR came later: a session without it keeps the ones of then, and it was always on.
  x.setComp({100, 13, 43, 44, 0}); x.compOn = true;
  int c[4];if (l >> c[0] >> c[1] >> c[2] >> c[3]) { x.compThreshold = c[0]; x.compRatio = c[1]; x.compAttack = c[2]; x.compRelease = c[3]; }
  // TONE: before build 115 a darkening alone (100 flat), here the dark half of the new one.
  int tone = 0;if (l >> tone) x.delayTone = tone; else x.delayTone = std::clamp(x.delayTone, 0, 100) / 2;
  int on = 0, makeup = 0;if (l >> on >> makeup) { x.compOn = on == 1; x.compMakeup = std::clamp(makeup, 0, 100); }
  for (int *v : {&x.delayTime, &x.delayFeedback, &x.delayTone, &x.delayLevel, &x.reverbDecay, &x.reverbPredelay, &x.reverbWidth, &x.reverbLow, &x.reverbHigh, &x.reverbLevel,
                 &x.compThreshold, &x.compRatio, &x.compAttack, &x.compRelease}) *v = std::clamp(*v, 0, 100);
}
// LILLIPUT's patch: every channel (its parameters, then its motion), every slot, the output, the recipe and SPACE.
void writeLil(std::ostream &o, const lil_patch_t &p) {
  for (const auto &c : p.ch) {
    for (int v : {int(c.src), int(c.gain), int(c.noise), int(c.ntype), int(c.tube), int(c.tmode), int(c.opamp), int(c.fold), int(c.over), int(c.lim), int(c.ftype),
                  int(c.high), int(c.low), int(c.mtype), int(c.mgain), int(c.mfreq), int(c.level), int(c.pan), int(c.send1), int(c.send2), int(c.mute), int(c.mainmix)}) o << ' ' << v;
    for (const auto &f : c.mod.lfo) o << ' ' << int(f.shape) << ' ' << int(f.rate) << ' ' << int(f.mode) << ' ' << int(f.fade);
    for (const auto &m : c.mod.s) o << ' ' << int(m.src) << ' ' << int(m.dst) << ' ' << int(m.amt);
  }
  for (const auto &sl : p.slot) for (int v : {int(sl.fx), int(sl.p1), int(sl.p2), int(sl.pres), int(sl.lofi), int(sl.bypass), int(sl.in), int(sl.out)}) o << ' ' << v;
  o << ' ' << p.out.ret1 << ' ' << p.out.ret2 << ' ' << p.out.level << ' ' << p.family << ' ' << p.space;
}
bool readLil(std::istream &l, lil_patch_t &out) {
  lil_patch_t p{};
  auto i16 = [&](int16_t &v) { int x = 0; l >> x; v = int16_t(std::clamp(x, -32768, 32767)); };
  auto u8 = [&](uint8_t &v) { int x = 0; l >> x; v = uint8_t(std::clamp(x, 0, 255)); };
  for (auto &c : p.ch) {
    for (int16_t *v : {&c.src, &c.gain, &c.noise, &c.ntype, &c.tube, &c.tmode, &c.opamp, &c.fold, &c.over, &c.lim, &c.ftype, &c.high, &c.low, &c.mtype, &c.mgain, &c.mfreq, &c.level, &c.pan, &c.send1, &c.send2}) i16(*v);
    u8(c.mute); u8(c.mainmix);
    for (auto &f : c.mod.lfo) { u8(f.shape); u8(f.rate); u8(f.mode); u8(f.fade); }
    for (auto &m : c.mod.s) { u8(m.src); u8(m.dst); int x = 0; l >> x; m.amt = int8_t(std::clamp(x, -100, 100)); }
  }
  for (auto &sl : p.slot) { i16(sl.fx); i16(sl.p1); i16(sl.p2); i16(sl.pres); u8(sl.lofi); u8(sl.bypass); u8(sl.in); u8(sl.out); }
  i16(p.out.ret1); i16(p.out.ret2); i16(p.out.level); i16(p.family); i16(p.space);
  if (!l) return false;
  lil_check(&p);
  out = p;
  return true;
}
// WEASEL's patch: how many parameters, each; the pin matrix's size, each pin; the recipe and SPACE. (A later build's
// extra parameters or pins are passed over; missing ones keep their defaults.)
void writeWsl(std::ostream &o, const wsl_patch_t &p) {
  o << ' ' << WSL_NPARAM;
  for (int v : p.v) o << ' ' << v;
  o << ' ' << WSL_NSRC << ' ' << WSL_NDST;
  for (const auto &row : p.pin) for (int x : row) o << ' ' << x;
  o << ' ' << p.family << ' ' << p.space;
}
bool readWsl(std::istream &l, wsl_patch_t &out) {
  wsl_patch_t p{};
  wsl_plain(&p);
  int n = 0, ns = 0, nd = 0;
  l >> n;
  if (!l || n < 0 || n > 4096) return false;
  for (int k = 0; k < n; ++k) { int x = 0; l >> x; if (k < WSL_NPARAM) p.v[k] = int16_t(std::clamp(x, -32768, 32767)); }
  l >> ns >> nd;
  if (!l || ns < 0 || nd < 0 || ns > 256 || nd > 256) return false;
  for (int a = 0; a < ns; ++a) for (int b = 0; b < nd; ++b) { int x = 0; l >> x; if (a < WSL_NSRC && b < WSL_NDST) p.pin[a][b] = int8_t(std::clamp(x, -100, 100)); }
  int fam = 0, space = 0;
  l >> fam >> space;
  if (!l) return false;
  p.family = int16_t(std::clamp(fam, 0, wsl_families() - 1)); p.space = int16_t(std::clamp(space, 0, 1000));
  wsl_check(&p);
  out = p;
  return true;
}
// HOLOS's patch: the layout, recipe and space; how many units, each its kind, sub, sub2, seed and values; how many
// macros, each its knob and window. (A later build's extra units, values or macros are passed over.)
void writeHol(std::ostream &o, const HolosPatch &p) {
  o << ' ' << p.layout << ' ' << p.recipe << ' ' << p.space << ' ' << HolosUnits;
  for (const auto &m : p.unit) { o << ' ' << m.kind << ' ' << m.sub << ' ' << m.sub2 << ' ' << m.seed << ' ' << HolosValues; for (int v : m.v) o << ' ' << v; }
  o << ' ' << HolosMacros;
  for (const auto &r : p.macro) o << ' ' << int(r.unit) << ' ' << int(r.param) << ' ' << r.lo << ' ' << r.hi;
}
// ATOMSMASH: its recipe, its MAKE options, GlitchScaper's 38 values (build 179)
void writeAtom(std::ostream &o, const AtomPatch &p) {
  o << ' ' << p.recipe;
  for (auto v : p.option) o << ' ' << int(v);
  for (auto v : p.v) o << ' ' << int(v);
}
void writeTesty(std::ostream &o, const GranolaTrackState &t) {   // the inputs, the recipe, how many values, the values
  const auto precision = o.precision(9);
  o << ' ' << int(t.tstA) << ' ' << int(t.tstB) << ' ' << t.tst.recipe << ' ' << int(TestyValues);
  for (auto v : t.tst.v) o << ' ' << v;
  o.precision(precision);
}
bool readTesty(std::istream &l, GranolaTrackState &t, int track) {
  int a = 0, b = 0, r = -1, n = 0;
  if (!(l >> a >> b >> r >> n) || n < 1 || n > 256) return false;
  TestyPatch p;testyDefaults(p);
  for (int i = 0; i < n; ++i) { float v = 0;if (!(l >> v)) return false;if (i < TestyValues) p.v[size_t(i)] = v; }
  p.recipe = int16_t(r >= 0 && r < testyRecipes() ? r : -1);
  testyCheck(p);
  auto input = [&](int v) { return uint8_t(v < 0 || v >= GranolaTestyInputs || v == TinTrack + track ? TinOff : v); };
  t.tst = p; t.tstA = input(a); t.tstB = input(b);
  return true;
}
void writeCircuits(std::ostream &o, const GranolaTrackState &t) {   // likewise
  const auto precision = o.precision(9);
  o << ' ' << int(t.crcA) << ' ' << int(t.crcB) << ' ' << t.crc.recipe << ' ' << int(CircuitsValues);
  for (auto v : t.crc.v) o << ' ' << v;
  o.precision(precision);
}
void writeGarden(std::ostream &o, const GranolaTrackState &t) {   // likewise
  const auto precision = o.precision(9);
  o << ' ' << int(t.gdnIn) << ' ' << t.gdn.recipe << ' ' << int(GardenValues);
  for (auto v : t.gdn.v) o << ' ' << v;
  o.precision(precision);
}
void writeAudrey(std::ostream &o, const GranolaTrackState &t) {   // likewise
  const auto precision = o.precision(9);
  o << ' ' << int(t.audIn) << ' ' << t.aud.recipe << ' ' << int(AudreyValues);
  for (auto v : t.aud.v) o << ' ' << v;
  o.precision(precision);
}
void writeLyra(std::ostream &o, const GranolaTrackState &t) {   // likewise
  const auto precision = o.precision(9);
  o << ' ' << int(t.lyrIn) << ' ' << t.lyr.recipe << ' ' << int(LyraValues);
  for (auto v : t.lyr.v) o << ' ' << v;
  o.precision(precision);
}
void writeHumus(std::ostream &o, const GranolaTrackState &t) {   // likewise (its two inputs)
  const auto precision = o.precision(9);
  o << ' ' << int(t.humA) << ' ' << int(t.humB) << ' ' << t.hum.recipe << ' ' << int(HumusValues);
  for (auto v : t.hum.v) o << ' ' << v;
  o.precision(precision);
}
// KNOSSOS: the recipe, the values, the cables, the sequencers and BUFFER
void writeKnossos(std::ostream &o, const GranolaTrackState &t) {
  const auto precision = o.precision(9);
  const auto &p = t.kno;
  o << ' ' << p.recipe << ' ' << int(KnossosValues);for (auto v : p.v) o << ' ' << v;
  o << ' ' << int(KnossosIns);for (auto c : p.cable) o << ' ' << int(c);
  for (const auto *q : {&p.seq, &p.buffer.seq}) for (int s = 0; s < KnossosSeqs; ++s) { o << ' ' << int(q->bits[size_t(s)]) << ' ' << int(q->turned[size_t(s)]);for (auto c : q->cv[size_t(s)]) o << ' ' << c; }
  o << ' ' << int(p.buffer.used);for (auto v : p.buffer.set) o << ' ' << int(v);
  o.precision(precision);
}
bool readKnossos(std::istream &l, GranolaTrackState &t) {
  int r = -1, n = 0;
  if (!(l >> r >> n) || n < 1 || n > 512) return false;
  KnossosPatch p;knossosDefaults(p);
  for (int i = 0; i < n; ++i) { float v = 0;if (!(l >> v)) return false;if (i < KnossosValues) p.v[size_t(i)] = v; }
  if (!(l >> n) || n < 1 || n > 64) return false;
  for (int i = 0; i < n; ++i) { int c = -1;if (!(l >> c)) return false;if (i < KnossosIns) p.cable[size_t(i)] = int8_t(c < -1 || c >= KnossosOuts ? -1 : c); }
  for (auto *q : {&p.seq, &p.buffer.seq}) for (int s = 0; s < KnossosSeqs; ++s) {
    int bits = 0, turned = 0;if (!(l >> bits >> turned)) return false;
    q->bits[size_t(s)] = uint8_t(bits);q->turned[size_t(s)] = uint8_t(turned);for (auto &c : q->cv[size_t(s)]) if (!(l >> c)) return false;
  }
  int used = 0;if (!(l >> used)) return false;p.buffer.used = used;
  for (auto &v : p.buffer.set) { int x = 0;if (!(l >> x)) return false;v = uint8_t(x); }
  p.recipe = int16_t(r >= 0 && r < knossosRecipes() ? r : -1);
  knossosCheck(p);p.stamp = knossosStamp();
  t.kno = p;
  return true;
}
bool readHumus(std::istream &l, GranolaTrackState &t, int track) {
  int a = 0, b = 0, r = -1, n = 0;
  if (!(l >> a >> b >> r >> n) || n < 1 || n > 512) return false;
  HumusPatch p;humusDefaults(p);
  for (int i = 0; i < n; ++i) { float v = 0;if (!(l >> v)) return false;if (i < HumusValues) p.v[size_t(i)] = v; }
  p.recipe = int16_t(r >= 0 && r < humusRecipes() ? r : -1);
  humusCheck(p);
  auto input = [&](int x) { return uint8_t(x < TinTrack || x >= GranolaTestyInputs || x == TinTrack + track ? TinOff : x); };
  t.hum = p; t.humA = input(a); t.humB = input(b);
  return true;
}
bool readLyra(std::istream &l, GranolaTrackState &t, int track) {
  int a = 0, r = -1, n = 0;
  if (!(l >> a >> r >> n) || n < 1 || n > 512) return false;
  LyraPatch p;lyraDefaults(p);
  for (int i = 0; i < n; ++i) { float v = 0;if (!(l >> v)) return false;if (i < LyraValues) p.v[size_t(i)] = v; }
  p.recipe = int16_t(r >= 0 && r < lyraRecipes() ? r : -1);
  lyraCheck(p);
  t.lyr = p; t.lyrIn = uint8_t(a < 0 || a >= GranolaTestyInputs || a == TinTrack + track ? TinOff : a);
  return true;
}
bool readAudrey(std::istream &l, GranolaTrackState &t, int track) {
  int a = 0, r = -1, n = 0;
  if (!(l >> a >> r >> n) || n < 1 || n > 256) return false;
  AudreyPatch p;audreyDefaults(p);
  for (int i = 0; i < n; ++i) { float v = 0;if (!(l >> v)) return false;if (i < AudreyValues) p.v[size_t(i)] = v; }
  p.recipe = int16_t(r >= 0 && r < audreyRecipes() ? r : -1);
  audreyCheck(p);
  t.aud = p; t.audIn = uint8_t(a < 0 || a >= GranolaTestyInputs || a == TinTrack + track ? TinOff : a);
  return true;
}
bool readGarden(std::istream &l, GranolaTrackState &t, int track) {
  int a = 0, r = -1, n = 0;
  if (!(l >> a >> r >> n) || n < 1 || n > 256) return false;
  GardenPatch p;gardenDefaults(p);
  for (int i = 0; i < n; ++i) { float v = 0;if (!(l >> v)) return false;if (i < GardenValues) p.v[size_t(i)] = v; }
  p.recipe = int16_t(r >= 0 && r < gardenRecipes() ? r : -1);
  gardenCheck(p);
  t.gdn = p; t.gdnIn = uint8_t(a < 0 || a >= GranolaTestyInputs || a == TinTrack + track ? TinOff : a);
  return true;
}
bool readCircuits(std::istream &l, GranolaTrackState &t, int track) {
  int a = 0, b = 0, r = -1, n = 0;
  if (!(l >> a >> b >> r >> n) || n < 1 || n > 256) return false;
  CircuitsPatch p;circuitsDefaults(p);
  for (int i = 0; i < n; ++i) { float v = 0;if (!(l >> v)) return false;if (i < CircuitsValues) p.v[size_t(i)] = v; }
  p.recipe = int16_t(r >= 0 && r < circuitsRecipes() ? r : -1);
  circuitsCheck(p);
  auto input = [&](int v) { return uint8_t(v < 0 || v >= GranolaTestyInputs || v == TinTrack + track ? TinOff : v); };
  t.crc = p; t.crcA = input(a); t.crcB = input(b);
  return true;
}
void writeChown(std::ostream &o, const ChownPatch &p) {   // the recipe, every value, the eight LFOs (value shape hz lo hi)
  const auto precision = o.precision(9);
  o << ' ' << p.recipe;
  for (auto v : p.v) o << ' ' << v;
  for (const auto &l : p.lfo) o << ' ' << int(l.value) << ' ' << int(l.shape) << ' ' << l.hz << ' ' << l.lo << ' ' << l.hi;
  o.precision(precision);
}
bool readChown(std::istream &l, ChownPatch &out) {
  ChownPatch p;int r = -1;
  if (!(l >> r)) return false;
  p.recipe = int16_t(r >= 0 && r < chownRecipes() ? r : -1);
  for (auto &v : p.v) if (!(l >> v) || !std::isfinite(v)) return false;
  for (auto &f : p.lfo) {
    int value = -1, shape = 0;float hz = 1, lo = 0, hi = 1;
    if (!(l >> value >> shape >> hz >> lo >> hi)) return false;
    f.value = int8_t(std::clamp(value, -1, ChownValues - 1)); f.shape = uint8_t(std::clamp(shape, 0, ChownLfoShapes - 1));
    f.hz = std::isfinite(hz) ? hz : 1.f; f.lo = std::isfinite(lo) ? lo : 0.f; f.hi = std::isfinite(hi) ? hi : 1.f;
  }
  chownCheck(p);
  chownSingle(p);   // (a session from before CHOWN played one channel: its CH1 alone)
  out = p;
  return true;
}
bool readAtom(std::istream &l, AtomPatch &out) {
  AtomPatch p;int r = -1;
  if (!(l >> r)) return false;
  p.recipe = int16_t(r >= 0 && r < atomFactoryCount() ? r : -1);   // (the factory channel: its family)
  for (auto &v : p.option) { int x = 0; if (!(l >> x)) return false; v = uint8_t(std::clamp(x, 0, 2)); }
  for (auto &v : p.v) { int x = 0; if (!(l >> x)) return false; v = uint8_t(std::clamp(x, 0, 127)); }
  atomCheck(p);
  out = p;
  return true;
}
bool readHol(std::istream &l, HolosPatch &out) {
  HolosPatch p{};
  int layout = 0, recipe = 0, space = 0, units = 0;
  l >> layout >> recipe >> space >> units;
  if (!l || units < 0 || units > 256) return false;
  p.layout = int16_t(layout); p.recipe = int16_t(recipe); p.space = int16_t(space);
  for (int u = 0; u < units; ++u) {
    int kind = 0, sub = 0, sub2 = 0, nv = 0;uint32_t seed = 0;
    l >> kind >> sub >> sub2 >> seed >> nv;
    if (!l || nv < 0 || nv > 256) return false;
    HolosModule m;m.kind = int16_t(kind); m.sub = int16_t(sub); m.sub2 = int16_t(sub2); m.seed = seed;
    for (int k = 0; k < nv; ++k) { int x = 0; l >> x; if (k < HolosValues) m.v[size_t(k)] = int16_t(std::clamp(x, -32768, 32767)); }
    if (u < HolosUnits) p.unit[size_t(u)] = m;
  }
  int macros = 0;l >> macros;
  if (!l || macros < 0 || macros > 256) return false;
  for (int i = 0; i < macros; ++i) {
    int unit = -1, param = 0, lo = 0, hi = 0;l >> unit >> param >> lo >> hi;
    if (i < HolosMacros) p.macro[size_t(i)] = HolosRoute{int8_t(std::clamp(unit, -1, 127)), int8_t(std::clamp(param, 0, 127)), int16_t(std::clamp(lo, 0, HolosPMax)), int16_t(std::clamp(hi, 0, HolosPMax))};
  }
  if (!l) return false;
  holosCheck(p);
  out = p;
  return true;
}
void readLocks(std::istream &l, GranolaTrackState &t) { t.locks.clear(); for (int k; l >> k;) if (granolaLockable(k) && !t.locked(k)) granolaToggleLock(t, k); }   // (one this build does not know is left out)
std::string restOf(std::istream &l) { std::string path; std::getline(l, path); if (!path.empty() && path[0] == ' ') path.erase(0, 1); return path; }
std::string sampleName(const std::string &path) { auto name = std::filesystem::path(path).stem().string(); for (auto &c : name) c = char(std::toupper((unsigned char)c)); return name; }
} // namespace

namespace {
void takeSnapshot(GranolaSnapshot &n, const GranolaState &g, const LifebloodSession *network) {
  n.track = g.track;
  n.play = true;
  for (auto &t : n.track) { t.steps.clear(); t.stepTicks = 0; t.peaks.clear(); t.seconds = 0; t.synthSerial = 0; t.heard = 0; t.heardRecipe = 0; t.parents = {}; }
  n.whole = true;
  n.root = g.root; n.scale = g.scale; n.keySet = g.keySet; n.tempo = g.tempo; n.fx = g.fx; n.lifeblood = g.lifeblood;
  n.tracks = g.tracks;
  n.network = network ? std::make_shared<const LifebloodState>(lifebloodState(*network)) : nullptr;
}
// play: a recalled snapshot starts and stops the tracks as they were (PERF's return leaves PLAY as the performer left it).
void applySnapshot(GranolaState &g, const GranolaSnapshot &n, LifebloodSession *network, bool play = false) {
  if (!n.whole) {   // an older session's: the sounds only
    for (int k = 0; k < GranolaTracks; ++k) static_cast<GranolaSound &>(g.track[size_t(k)]) = n.track[size_t(k)];
  } else {
    const bool key = n.root != g.root || n.scale != g.scale;
    for (int k = 0; k < GranolaTracks; ++k) {
      auto &t = g.track[size_t(k)];const auto &s = n.track[size_t(k)];
      // A SYNTH renders again when its sound, its line or the key changed (a track turning SYNTH renders anyway).
      const bool render = s.synth && (key || s.syn != t.syn || !t.synth);
      // A SAMPLE track loads its sample when it differs (a track turning SAMPLE loads it anyway).
      const bool load = !s.synth && !t.synth && s.path != t.path;
      static_cast<GranolaSound &>(t) = s;
      t.path = s.path; t.name = s.name; t.synth = s.synth; t.mangler = s.mangler; t.ballsy = s.ballsy; t.fugitive = s.fugitive; t.bricks = s.bricks; t.octave = s.octave; t.minLoop = s.minLoop;
      if (play && n.play) t.playing = s.playing;
      t.syn = s.syn; t.synAside = s.synAside; t.synthKind = s.synthKind; t.mute = s.mute; t.solo = s.solo; t.fadeIn = s.fadeIn; t.fadeOut = s.fadeOut; t.out = s.out; t.locks = s.locks;
      // LILLIPUT: a patch that differs is new (the audio plays into it again)
      if (s.lilliput && (!t.lilliput || std::memcmp(&s.lil, &t.lil, sizeof s.lil))) ++t.lilTrim;
      t.lilliput = s.lilliput; t.lil = s.lil; t.lilSeed = s.lilSeed;
      // WEASEL: likewise
      if (s.weasel && (!t.weasel || std::memcmp(&s.wsl, &t.wsl, sizeof s.wsl))) ++t.wslTrim;
      t.weasel = s.weasel; t.wsl = s.wsl; t.wslSeed = s.wslSeed;
      // HOLOS: a patch that differs is new (its level found again; another structure, another rack)
      if (s.holos && (!t.holos || std::memcmp(&s.hol, &t.hol, sizeof s.hol))) ++t.holTrim;
      if (!holosSameStructure(s.hol, t.hol)) ++t.holBuild;
      t.holos = s.holos; t.hol = s.hol; t.holSeed = s.holSeed;
      t.atom = s.atom; t.atm = s.atm; t.atmSeed = s.atmSeed;   // ATOMSMASH (its voice reads the patch as it is)
      t.chown = s.chown; t.chw = s.chw; t.chwSeed = s.chwSeed;   // CHOWN (likewise)
      t.testy = s.testy; t.tst = s.tst; t.tstSeed = s.tstSeed; t.tstA = s.tstA; t.tstB = s.tstB;   // TESTY, its inputs too
      t.circuits = s.circuits; t.crc = s.crc; t.crcSeed = s.crcSeed; t.crcA = s.crcA; t.crcB = s.crcB;   // CIRCUITS (likewise)
      t.garden = s.garden; t.gdn = s.gdn; t.gdnSeed = s.gdnSeed; t.gdnIn = s.gdnIn;   // GARDEN (likewise)
      t.audrey = s.audrey; t.aud = s.aud; t.audSeed = s.audSeed; t.audIn = s.audIn;   // AUDREY (likewise)
      t.thrifty = s.thrifty; t.thr = s.thr; t.thrSeed = s.thrSeed;   // THRIFTY
      t.luna = s.luna; t.lun = s.lun; t.lunSeed = s.lunSeed;   // LUNA
      t.knossos = s.knossos; t.kno = s.kno; t.kno.stamp = knossosStamp(); t.knoSeed = s.knoSeed;   // KNOSSOS (its sequencers as the snapshot caught them: a new stamp, so the voice takes them up)
      t.lyra = s.lyra; t.lyr = s.lyr; t.lyrSeed = s.lyrSeed; t.lyrIn = s.lyrIn;   // LYRA (likewise)
      t.humus = s.humus; t.hum = s.hum; t.humSeed = s.humSeed; t.humA = s.humA; t.humB = s.humB; t.path2 = s.path2;   // HUMUS (its loops stay as they are)
      if (render) ++t.synthSerial;
      if (load) ++g.reload[size_t(k)];
    }
    g.root = n.root; g.scale = n.scale; g.keySet = n.keySet; g.fx = n.fx;
    if (n.tempo > 0) g.tempo = n.tempo; g.lifeblood = n.lifeblood;
    if (network && n.network) lifebloodApply(*network, *n.network);
  }
  // The tracks shown as they were (an older snapshot: every track with a sound, and those shown now)
  granolaShowTracks(g, n.tracks > 0 ? n.tracks : std::max(g.tracks, [&] { int last = 0; for (int k = 0; k < GranolaTracks; ++k) if (g.track[size_t(k)].filled()) last = k + 1; return last; }()));
}
} // namespace

bool granolaAddTrack(GranolaState &g) {
  if (g.tracks >= GranolaTracks) return false;
  const int k = g.tracks++;
  g.track[size_t(k)].playing = false;
  g.selected = k; g.plus = false;
  ++g.revision;
  return true;
}
void granolaShowTracks(GranolaState &g, int tracks) {
  if (tracks <= 0) for (int k = 0; k < GranolaTracks; ++k) if (g.track[size_t(k)].filled()) tracks = k + 1;
  g.tracks = std::clamp(tracks, 1, GranolaTracks); g.plus = false;
  if (g.selected >= g.tracks) g.selected = g.tracks - 1;
  for (int k = g.tracks; k < GranolaTracks; ++k) g.track[size_t(k)].playing = false;
}

void granolaStoreSnapshot(GranolaState &g, int slot, const LifebloodSession *network) {
  if (slot < 0 || slot >= GranolaSnapshots) return;
  takeSnapshot(g.snapshots[size_t(slot)], g, network);
  g.stored[size_t(slot)] = true;++g.snapshotEdits;
}

void granolaPerfStart(GranolaState &g, const LifebloodSession *network) {
  if (g.perf) return;
  takeSnapshot(g.perfBase, g, network);
  g.perfSnapshot = g.activeSnapshot;g.perf = true;
}
void granolaPerfEnd(GranolaState &g, LifebloodSession *network) {
  if (!g.perf) return;
  applySnapshot(g, g.perfBase, network);   // (the playheads go on where they are: no jump)
  g.activeSnapshot = g.perfSnapshot;
  granolaPerfDrop(g);
  ++g.revision;
}
void granolaPerfDrop(GranolaState &g) { g.perf = false;g.perfBase = GranolaSnapshot{};g.perfSnapshot = -1; }
void granolaPerfUndone(GranolaState &copy, LifebloodSession *network) {
  if (!copy.perf) return;
  applySnapshot(copy, copy.perfBase, network);
  copy.activeSnapshot = copy.perfSnapshot;
  granolaPerfDrop(copy);
}

void granolaRecallSnapshot(GranolaState &g, int slot, LifebloodSession *network) {
  if (slot < 0 || slot >= GranolaSnapshots || !g.stored[size_t(slot)]) return;
  applySnapshot(g, std::as_const(g.snapshots)[size_t(slot)], network, true);
  for (auto &h : g.heads) ++h;
  g.activeSnapshot = slot;
  ++g.revision;
}

namespace {
struct GranolaUndo {
  GranolaSnapshot whole;
  int activeSnapshot = -1;
};
} // namespace
std::shared_ptr<const void> granolaUndoTake(const GranolaState &g, const std::shared_ptr<const void> &) {
  auto u = std::make_shared<GranolaUndo>();
  takeSnapshot(u->whole, g, nullptr);
  u->activeSnapshot = g.activeSnapshot;
  return u;
}
void granolaUndoPut(GranolaState &g, const void *taken, bool play) {
  const auto &u = *static_cast<const GranolaUndo *>(taken);
  applySnapshot(g, u.whole, nullptr, play);
  g.activeSnapshot = u.activeSnapshot;   // (the snapshots stored stay: never in the history)
  ++g.revision;
}

std::string granolaSessionPath(const std::string &root, int slot) { char b[32]; std::snprintf(b, sizeof b, "/slot-%02d.granola", slot + 1); return root + b; }
std::string granolaNetworkPath(const std::string &root, int slot) { char b[32]; std::snprintf(b, sizeof b, "/slot-%02d.lifeblood", slot + 1); return root + b; }

bool saveGranola(const GranolaState &g, const LifebloodSession &network, const std::string &root, int slot, std::string &error) {
  std::error_code ec;
  std::filesystem::create_directories(root, ec);
  if (!saveLifeblood(network, granolaNetworkPath(root, slot), error)) return false;
  const auto path = granolaSessionPath(root, slot), next = path + ".next";
  {
    std::ofstream o(next, std::ios::trunc);
    o.precision(7);
    o << Magic << '\n' << "key " << g.root << ' ' << g.scale << ' ' << int(g.keySet) << '\n' << "lifeblood " << int(g.lifeblood) << '\n';
    o << speakerSettingsLine(g.speakers) << '\n';   // SPEAKERS (build 189; older builds pass the line over)
    o << "atomtempo " << g.tempo << '\n';   // ATOMSMASH's TEMPO (build 179; older builds pass the line over)
    o << "fx ";writeFx(o, g.fx);o << '\n';
    o << "tracks " << g.tracks << '\n';   // the tracks shown (build 217; older builds pass the line over)
    for (int t = 0; t < GranolaTracks; ++t) {
      o << "track " << t << ' ';writeSound(o, g.track[size_t(t)]);o << '\n';
      const auto &tr = g.track[size_t(t)];
      if (tr.syn.seed) { o << "synth " << t << ' ' << int(tr.synth) << ' ';writeSynth(o, tr.syn);o << '\n'; }   // the SYNTH (kept while the track plays its sample, for a return to it)
      if (tr.synthKind > 1) o << "synthwas " << t << ' ' << vaultMachineName(tr.synthKind - 2) << '\n';   // the SYNTH's ENGINE behind METALBOX (build 269; older builds pass the line over)
      for (const auto &y : tr.synAside) if (y.seed) { o << "synthaside " << t << ' ';writeSynth(o, y);o << '\n'; }   // the SYNTH's patch, METALBOX's and VAULT's machines' while another of them plays (build 238; older builds pass the line over)
      if (tr.mangler) o << "mode " << t << " 1\n";
      if (tr.ballsy) o << "ballsy " << t << " 1\n";
      if (tr.fugitive) o << "fugitive " << t << " 1\n";   // (build 125; older builds pass the line over)
      if (tr.bricks) o << "bricklayer " << t << " 1\n";   // (build 292; likewise)
      if (tr.lilSeed) { o << "lilliput " << t << ' ' << int(tr.lilliput) << ' ' << tr.lilSeed;writeLil(o, tr.lil);o << '\n'; }   // LILLIPUT (kept while the track plays another SOURCE; build 121)   // a SYNTH track's MODE (older builds pass the line over)
      if (tr.wslSeed) { o << "weasel " << t << ' ' << int(tr.weasel) << ' ' << tr.wslSeed;writeWsl(o, tr.wsl);o << '\n'; }   // WEASEL (likewise; build 124)
      if (tr.holSeed) { o << "holos " << t << ' ' << int(tr.holos) << ' ' << tr.holSeed;writeHol(o, tr.hol);o << '\n'; }   // HOLOS (likewise; build 127)
      if (tr.atmSeed) { o << "atomsmash " << t << ' ' << int(tr.atom) << ' ' << tr.atmSeed;writeAtom(o, tr.atm);o << '\n'; }   // ATOMSMASH (likewise; build 179)
      if (tr.chwSeed) { o << "chown " << t << ' ' << int(tr.chown) << ' ' << tr.chwSeed;writeChown(o, tr.chw);o << '\n'; }   // CHOWN (likewise; build 189)
      if (tr.tstSeed) { o << "testy " << t << ' ' << int(tr.testy) << ' ' << tr.tstSeed;writeTesty(o, tr);o << '\n'; }   // TESTY (likewise; build 195)
      if (tr.crcSeed) { o << "circuits " << t << ' ' << int(tr.circuits) << ' ' << tr.crcSeed;writeCircuits(o, tr);o << '\n'; }   // CIRCUITS (likewise; build 197)
      if (tr.gdnSeed) { o << "garden " << t << ' ' << int(tr.garden) << ' ' << tr.gdnSeed;writeGarden(o, tr);o << '\n'; }   // GARDEN (likewise; build 206)
      if (tr.audSeed) { o << "audrey " << t << ' ' << int(tr.audrey) << ' ' << tr.audSeed;writeAudrey(o, tr);o << '\n'; }   // AUDREY (likewise; build 207)
      if (tr.thrSeed) { o << "thrifty " << t << ' ' << int(tr.thrifty) << ' ' << tr.thrSeed;thriftyWrite(o, tr.thr);o << '\n'; }   // THRIFTY (likewise; after build 295)
      if (tr.lunSeed && tr.lun) { o << "luna " << t << ' ' << int(tr.luna) << ' ' << tr.lunSeed;granolaWriteLuna(o, tr);o << '\n'; }   // LUNA (likewise; after build 294)
      if (tr.knoSeed) { o << "knossos " << t << ' ' << int(tr.knossos) << ' ' << tr.knoSeed;writeKnossos(o, tr);o << '\n'; }   // KNOSSOS (likewise; build 234)
      if (tr.lyrSeed) { o << "lyra " << t << ' ' << int(tr.lyra) << ' ' << tr.lyrSeed;writeLyra(o, tr);o << '\n'; }   // LYRA (likewise; build 215)
      if (tr.humSeed) { o << "humus " << t << ' ' << int(tr.humus) << ' ' << tr.humSeed;writeHumus(o, tr);o << '\n'; }   // HUMUS (likewise; build 218)
      if (!tr.path2.empty()) o << "sample2 " << t << ' ' << tr.path2 << '\n';   // (HUMUS's SAMPLE 2; older builds pass the line over)
      if (tr.octave) o << "octave " << t << ' ' << tr.octave << '\n';   // (older builds pass the line over)
      if (tr.minLoop != GranolaMinLoopDefault) o << "minloop " << t << ' ' << tr.minLoop << '\n';   // MANGLER's MIN LOOP (older builds pass the line over)
      if (tr.fadeIn || tr.fadeOut) o << "fade " << t << ' ' << tr.fadeIn << ' ' << tr.fadeOut << '\n';   // FADE IN / OUT (older builds pass the line over)
      if (tr.mute || tr.solo) o << "mix " << t << ' ' << int(tr.mute) << ' ' << int(tr.solo) << '\n';   // (older builds pass the line over)   // MANGLER (kept while the track plays a SYNTH)
      if (tr.out) o << "out " << t << ' ' << int(tr.out) << '\n';   // OUT (build 189; older builds pass the line over)
      if (!tr.locks.empty()) { o << "locks " << t;for (int k : tr.locks) o << ' ' << k;o << '\n'; }   // LOCKS (build 288; older builds pass the line over)
      o << "sample " << t << ' ' << tr.path << '\n';
    }
    for (int k = 0; k < GranolaSnapshots; ++k) {
      if (!g.stored[size_t(k)]) continue;
      const auto &n = g.snapshots[size_t(k)];
      for (int t = 0; t < GranolaTracks; ++t) { o << "snapshot " << k << ' ' << t << ' '; writeSound(o, n.track[size_t(t)]); o << '\n'; }
      if (!n.whole) continue;
      // Build 111: the rest of the machine (older builds pass these lines over and keep the sounds).
      o << "snapkey " << k << ' ' << n.root << ' ' << n.scale << ' ' << int(n.keySet) << ' ' << int(n.lifeblood) << '\n';
      o << "snapfx " << k << ' ';writeFx(o, n.fx);o << '\n';
      o << "snapout " << k;for (const auto &tr : n.track) o << ' ' << int(tr.out);o << '\n';   // (build 189)
      if (n.tempo > 0) o << "snaptempo " << k << ' ' << n.tempo << '\n';   // (build 179)
      if (n.tracks > 0) o << "snaptracks " << k << ' ' << n.tracks << '\n';   // (build 217)
      for (int t = 0; t < GranolaTracks; ++t) {
        const auto &tr = n.track[size_t(t)];
        o << "snaptrack " << k << ' ' << t << ' ' << int(tr.synth) << ' ' << int(tr.mangler) << ' ' << tr.octave << ' ' << tr.minLoop << ' ' << int(tr.mute) << ' ' << int(tr.solo) << ' ' << tr.fadeIn << ' ' << tr.fadeOut << ' ' << int(tr.ballsy) << ' ' << int(tr.fugitive) << ' ' << int(tr.bricks) << '\n';   // (the fades: build 112; BALLSY: 118; FUGITIVE: 125; BRICKLAYER: 292)
        if (tr.syn.seed) { o << "snapsynth " << k << ' ' << t << ' ';writeSynth(o, tr.syn);o << '\n'; }
        if (tr.synthKind > 1) o << "snapsynthwas " << k << ' ' << t << ' ' << vaultMachineName(tr.synthKind - 2) << '\n';
        for (const auto &y : tr.synAside) if (y.seed) { o << "snapsynthaside " << k << ' ' << t << ' ';writeSynth(o, y);o << '\n'; }
        if (tr.lilSeed) { o << "snaplilliput " << k << ' ' << t << ' ' << int(tr.lilliput) << ' ' << tr.lilSeed;writeLil(o, tr.lil);o << '\n'; }
        if (tr.wslSeed) { o << "snapweasel " << k << ' ' << t << ' ' << int(tr.weasel) << ' ' << tr.wslSeed;writeWsl(o, tr.wsl);o << '\n'; }
        if (tr.holSeed) { o << "snapholos " << k << ' ' << t << ' ' << int(tr.holos) << ' ' << tr.holSeed;writeHol(o, tr.hol);o << '\n'; }
        if (tr.atmSeed) { o << "snapatomsmash " << k << ' ' << t << ' ' << int(tr.atom) << ' ' << tr.atmSeed;writeAtom(o, tr.atm);o << '\n'; }
        if (tr.chwSeed) { o << "snapchown " << k << ' ' << t << ' ' << int(tr.chown) << ' ' << tr.chwSeed;writeChown(o, tr.chw);o << '\n'; }
        if (tr.tstSeed) { o << "snaptesty " << k << ' ' << t << ' ' << int(tr.testy) << ' ' << tr.tstSeed;writeTesty(o, tr);o << '\n'; }
        if (tr.crcSeed) { o << "snapcircuits " << k << ' ' << t << ' ' << int(tr.circuits) << ' ' << tr.crcSeed;writeCircuits(o, tr);o << '\n'; }
        if (tr.gdnSeed) { o << "snapgarden " << k << ' ' << t << ' ' << int(tr.garden) << ' ' << tr.gdnSeed;writeGarden(o, tr);o << '\n'; }
        if (tr.audSeed) { o << "snapaudrey " << k << ' ' << t << ' ' << int(tr.audrey) << ' ' << tr.audSeed;writeAudrey(o, tr);o << '\n'; }
        if (tr.thrSeed) { o << "snapthrifty " << k << ' ' << t << ' ' << int(tr.thrifty) << ' ' << tr.thrSeed;thriftyWrite(o, tr.thr);o << '\n'; }
        if (tr.lunSeed && tr.lun) { o << "snapluna " << k << ' ' << t << ' ' << int(tr.luna) << ' ' << tr.lunSeed;granolaWriteLuna(o, tr);o << '\n'; }
        if (tr.knoSeed) { o << "snapknossos " << k << ' ' << t << ' ' << int(tr.knossos) << ' ' << tr.knoSeed;writeKnossos(o, tr);o << '\n'; }
        if (tr.lyrSeed) { o << "snaplyra " << k << ' ' << t << ' ' << int(tr.lyra) << ' ' << tr.lyrSeed;writeLyra(o, tr);o << '\n'; }
        if (tr.humSeed) { o << "snaphumus " << k << ' ' << t << ' ' << int(tr.humus) << ' ' << tr.humSeed;writeHumus(o, tr);o << '\n'; }
        if (!tr.path2.empty()) o << "snapsample2 " << k << ' ' << t << ' ' << tr.path2 << '\n';
        if (!tr.locks.empty()) { o << "snaplocks " << k << ' ' << t;for (int j : tr.locks) o << ' ' << j;o << '\n'; }
        o << "snapsample " << k << ' ' << t << ' ' << tr.path << '\n';
      }
      o << "snapplay " << k;for (const auto &tr : n.track) o << ' ' << int(tr.playing);o << '\n';   // (build 131)
      if (n.network) o << "snapnet " << k << ' ' << lifebloodStateText(*n.network) << '\n';
    }
    o << "end\n";
    o.flush();
    if (!o) { error = "CANNOT WRITE THE SESSION"; return false; }
  }
  std::filesystem::rename(next, path, ec);
  if (ec) { error = "CANNOT WRITE THE SESSION"; return false; }
  CorpusStore::get().keep(granolaCorpusKeys(g));   // CORPUS: the creatures it names, out of this run's into those that stay
  return true;
}

bool loadGranola(GranolaState &g, LifebloodSession &network, const std::string &root, int slot, std::string &error) {
  std::ifstream in(granolaSessionPath(root, slot));
  if (!in) { error = "EMPTY SESSION SLOT"; return false; }
  std::string line;
  if (!std::getline(in, line) || (line != Magic && line != MagicV5 && line != MagicV4 && line != MagicV3 && line != MagicV2 && line != MagicV1)) { error = "DAMAGED SESSION"; return false; }
  const int values = line == MagicV1 ? GLevel + 1 : GranolaParams;
  const bool filter = line != MagicV2 && line != MagicV1, matrix = filter && line != MagicV3, mangle = line == Magic;
  GranolaState r;bool ended = false;int shownTracks = 0;   // (0: saved before build 217)
  auto snapOf = [&](int k) -> GranolaSnapshot & {   // (PLAY: a snapplay line, from build 131, gives it)
    const bool fresh = !r.snapshots.has(size_t(k));
    auto &n = r.snapshots[size_t(k)];
    if (fresh) n.play = false;
    return n;
  };
  while (std::getline(in, line)) {
    std::istringstream l(line);std::string word;l >> word;
    if (word == "end") { ended = true; break; }
    if (word == "key") { int set = 0; l >> r.root >> r.scale >> set; r.root = ((r.root % 12) + 12) % 12; r.scale = std::clamp(r.scale, 0, Scales - 1); r.keySet = set; }
    else if (word == "lifeblood") { int on = 0; l >> on; r.lifeblood = on; }
    else if (word == "outbox") {}   // (the OUTBOX tab's routing, before build 189: SPEAKERS and each track's OUT now)
    else if (word == "speakers") speakerSettingsParse(restOf(l), r.speakers);
    else if (word == "out") { int t = -1, v = 0; l >> t >> v; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].out = uint8_t(std::clamp(v, 0, TrackOutValues - 1)); }
    else if (word == "tempo") {}   // (build 95's, for the SYNTH: each recipe has its own now)
    else if (word == "atomtempo") { int v = 120; if (l >> v) r.tempo = std::clamp(v, GranolaTempoMin, GranolaTempoMax); }
    else if (word == "atomsmash") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      if (!readAtom(l, tr.atm)) { error = "DAMAGED SESSION"; return false; }
      tr.atmSeed = seed; tr.atom = on && seed;
    }
    else if (word == "chown") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      if (!readChown(l, tr.chw)) { error = "DAMAGED SESSION"; return false; }
      tr.chwSeed = seed; tr.chown = on && seed;
    }
    else if (word == "testy") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      if (!readTesty(l, tr, t)) { error = "DAMAGED SESSION"; return false; }
      tr.tstSeed = seed; tr.testy = on && seed;
    }
    else if (word == "humus") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      if (!readHumus(l, tr, t)) { error = "DAMAGED SESSION"; return false; }
      tr.humSeed = seed; tr.humus = on && seed;
    }
    else if (word == "locks") { int t = -1; l >> t; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } readLocks(l, r.track[size_t(t)]); }
    else if (word == "sample2") { int t = -1; l >> t; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].path2 = restOf(l); }
    else if (word == "thrifty") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks || !thriftyRead(l, r.track[size_t(t)].thr)) { error = "DAMAGED SESSION"; return false; }
      r.track[size_t(t)].thrSeed = seed; r.track[size_t(t)].thrifty = on && seed;
    }
    else if (word == "luna") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      const bool there = granolaReadLuna(l, tr);   // (unreadable: the track loads without it)
      tr.lunSeed = there ? seed : 0; tr.luna = there && on && seed;
    }
    else if (word == "knossos") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      if (!readKnossos(l, tr)) { error = "DAMAGED SESSION"; return false; }
      tr.knoSeed = seed; tr.knossos = on && seed;
    }
    else if (word == "lyra") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      if (!readLyra(l, tr, t)) { error = "DAMAGED SESSION"; return false; }
      tr.lyrSeed = seed; tr.lyra = on && seed;
    }
    else if (word == "audrey") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      if (!readAudrey(l, tr, t)) { error = "DAMAGED SESSION"; return false; }
      tr.audSeed = seed; tr.audrey = on && seed;
    }
    else if (word == "garden") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      if (!readGarden(l, tr, t)) { error = "DAMAGED SESSION"; return false; }
      tr.gdnSeed = seed; tr.garden = on && seed;
    }
    else if (word == "circuits") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      if (!readCircuits(l, tr, t)) { error = "DAMAGED SESSION"; return false; }
      tr.crcSeed = seed; tr.circuits = on && seed;
    }
    else if (word == "mangler") { int m = GranolaMinLoopDefault; if (l >> m) for (auto &tk : r.track) tk.minLoop = std::clamp(m, 0, GranolaMinLoopSteps - 1); }   // builds 106-107: one for the session
    else if (word == "tracks") { int v = 0; l >> v; shownTracks = std::clamp(v, 1, GranolaTracks); }
    else if (word == "octave") { int t = -1, v = 0; l >> t >> v; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].octave = std::clamp(v, -GranolaOctaves, GranolaOctaves); }
    else if (word == "minloop") { int t = -1, m = GranolaMinLoopDefault; l >> t >> m; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].minLoop = std::clamp(m, 0, GranolaMinLoopSteps - 1); }
    else if (word == "fade") { int t = -1, i = 0, f = 0; l >> t >> i >> f; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].fadeIn = std::clamp(i, 0, GranolaFadeSteps - 1); r.track[size_t(t)].fadeOut = std::clamp(f, 0, GranolaFadeSteps - 1); }
    else if (word == "mix") { int t = -1, m = 0, s = 0; l >> t >> m >> s; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].mute = m == 1; r.track[size_t(t)].solo = s == 1; }
    else if (word == "fugitive") { int t = -1, m = 0; l >> t >> m; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].fugitive = m == 1; }
    else if (word == "bricklayer") { int t = -1, m = 0; l >> t >> m; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].bricks = m == 1; }
    else if (word == "ballsy") { int t = -1, m = 0; l >> t >> m; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].ballsy = m == 1; }
    else if (word == "mode") { int t = -1, m = 0; l >> t >> m; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].mangler = m == 1; }   // (build 95's session tempo: each SYNTH recipe has its own now)
    else if (word == "synth") {
      int t = -1, on = 0; GranolaSynth y; l >> t >> on;
      if (t < 0 || t >= GranolaTracks || !readSynth(l, y)) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)]; tr.syn = y; tr.synth = on && y.seed;
    }
    else if (word == "synthwas") { int t = -1; std::string n; l >> t >> std::ws; std::getline(l, n); const int m = vaultMachineOf(n); if (t >= 0 && t < GranolaTracks) r.track[size_t(t)].synthKind = m < 0 ? 0 : 2 + m; }
    else if (word == "synthaside") {
      int t = -1; GranolaSynth y; l >> t;
      if (t < 0 || t >= GranolaTracks || !readSynth(l, y)) { error = "DAMAGED SESSION"; return false; }
      if (y.seed) r.track[size_t(t)].setAside(y);
    }
    else if (word == "lilliput") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      if (!readLil(l, tr.lil)) { error = "DAMAGED SESSION"; return false; }
      tr.lilSeed = seed; tr.lilliput = on && seed;
    }
    else if (word == "weasel") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      if (!readWsl(l, tr.wsl)) { error = "DAMAGED SESSION"; return false; }
      tr.wslSeed = seed; tr.weasel = on && seed;
    }
    else if (word == "holos") {
      int t = -1, on = 0; uint32_t seed = 0; l >> t >> on >> seed;
      if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)];
      if (!readHol(l, tr.hol)) { error = "DAMAGED SESSION"; return false; }
      tr.holSeed = seed; tr.holos = on && seed;
    }
    else if (word == "fx") readFx(l, r.fx);
    else if (word == "track") { int t = -1; l >> t; if (t < 0 || t >= GranolaTracks || !readSound(l, r.track[size_t(t)], values, filter, matrix, mangle)) { error = "DAMAGED SESSION"; return false; } }
    else if (word == "sample") { int t = -1; l >> t; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &tr = r.track[size_t(t)]; tr.path = restOf(l);
      if (tr.synth) tr.name = granolaSynthRecipeName(tr.syn);
      else if (!tr.path.empty()) tr.name = sampleName(tr.path); }
    else if (word == "snapshot") { int k = -1, t = -1; l >> k >> t;
      if (k < 0 || k >= GranolaSnapshots || t < 0 || t >= GranolaTracks || !readSound(l, snapOf(k).track[size_t(t)], values, filter, matrix, mangle)) { error = "DAMAGED SESSION"; return false; }
      r.stored[size_t(k)] = true; }
    else if (word.rfind("snap", 0) == 0) {   // build 111: a snapshot's whole machine
      int k = -1; l >> k;
      if (k < 0 || k >= GranolaSnapshots) { error = "DAMAGED SESSION"; return false; }
      auto &n = snapOf(k);
      auto track = [&]() -> GranolaTrackState * { int t = -1; l >> t; return t < 0 || t >= GranolaTracks ? nullptr : &n.track[size_t(t)]; };
      if (word == "snapkey") { int set = 0, on = 0; l >> n.root >> n.scale >> set >> on; n.root = ((n.root % 12) + 12) % 12; n.scale = std::clamp(n.scale, 0, Scales - 1); n.keySet = set; n.lifeblood = on; n.whole = true; }
      else if (word == "snapplay") { for (auto &tr : n.track) { int on = 0; if (l >> on) tr.playing = on == 1; } n.play = true; }
      else if (word == "snapfx") readFx(l, n.fx);
      else if (word == "snapoutbox") {}   // (before build 189)
      else if (word == "snapout") { for (auto &tr : n.track) { int v = 0; if (l >> v) tr.out = uint8_t(std::clamp(v, 0, TrackOutValues - 1)); } }
      else if (word == "snaptrack") { auto *tr = track(); int sy = 0, mg = 0, oc = 0, ml = GranolaMinLoopDefault, mu = 0, so = 0; l >> sy >> mg >> oc >> ml >> mu >> so;
        if (!tr || !l) { error = "DAMAGED SESSION"; return false; }
        tr->synth = sy == 1; tr->mangler = mg == 1; tr->octave = std::clamp(oc, -GranolaOctaves, GranolaOctaves); tr->minLoop = std::clamp(ml, 0, GranolaMinLoopSteps - 1); tr->mute = mu == 1; tr->solo = so == 1;
        int fi = 0, fo = 0; if (l >> fi >> fo) { tr->fadeIn = std::clamp(fi, 0, GranolaFadeSteps - 1); tr->fadeOut = std::clamp(fo, 0, GranolaFadeSteps - 1); }
        int b = 0; if (l >> b) tr->ballsy = b == 1;
        int f = 0; if (l >> f) tr->fugitive = f == 1;
        int br = 0; if (l >> br) tr->bricks = br == 1; }
      else if (word == "snaplilliput") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !readLil(l, tr->lil)) { error = "DAMAGED SESSION"; return false; }
        tr->lilSeed = seed; tr->lilliput = on && seed; }
      else if (word == "snapweasel") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !readWsl(l, tr->wsl)) { error = "DAMAGED SESSION"; return false; }
        tr->wslSeed = seed; tr->weasel = on && seed; }
      else if (word == "snaptracks") { int v = 0; if (l >> v) n.tracks = std::clamp(v, 1, GranolaTracks); }
      else if (word == "snaptempo") { int v = 0; if (l >> v) n.tempo = std::clamp(v, GranolaTempoMin, GranolaTempoMax); }
      else if (word == "snapatomsmash") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !readAtom(l, tr->atm)) { error = "DAMAGED SESSION"; return false; }
        tr->atmSeed = seed; tr->atom = on && seed; }
      else if (word == "snapchown") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !readChown(l, tr->chw)) { error = "DAMAGED SESSION"; return false; }
        tr->chwSeed = seed; tr->chown = on && seed; }
      else if (word == "snaptesty") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !readTesty(l, *tr, int(tr - n.track.data()))) { error = "DAMAGED SESSION"; return false; }
        tr->tstSeed = seed; tr->testy = on && seed; }
      else if (word == "snaphumus") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !readHumus(l, *tr, int(tr - n.track.data()))) { error = "DAMAGED SESSION"; return false; }
        tr->humSeed = seed; tr->humus = on && seed; }
      else if (word == "snaplocks") { auto *tr = track(); if (!tr) { error = "DAMAGED SESSION"; return false; } readLocks(l, *tr); }
      else if (word == "snapsample2") { auto *tr = track(); if (!tr) { error = "DAMAGED SESSION"; return false; } tr->path2 = restOf(l); }
      else if (word == "snapthrifty") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !thriftyRead(l, tr->thr)) { error = "DAMAGED SESSION"; return false; }
        tr->thrSeed = seed; tr->thrifty = on && seed; }
      else if (word == "snapluna") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr) { error = "DAMAGED SESSION"; return false; }
        const bool there = granolaReadLuna(l, *tr); tr->lunSeed = there ? seed : 0; tr->luna = there && on && seed; }
      else if (word == "snapknossos") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !readKnossos(l, *tr)) { error = "DAMAGED SESSION"; return false; }
        tr->knoSeed = seed; tr->knossos = on && seed; }
      else if (word == "snaplyra") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !readLyra(l, *tr, int(tr - n.track.data()))) { error = "DAMAGED SESSION"; return false; }
        tr->lyrSeed = seed; tr->lyra = on && seed; }
      else if (word == "snapaudrey") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !readAudrey(l, *tr, int(tr - n.track.data()))) { error = "DAMAGED SESSION"; return false; }
        tr->audSeed = seed; tr->audrey = on && seed; }
      else if (word == "snapgarden") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !readGarden(l, *tr, int(tr - n.track.data()))) { error = "DAMAGED SESSION"; return false; }
        tr->gdnSeed = seed; tr->garden = on && seed; }
      else if (word == "snapcircuits") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !readCircuits(l, *tr, int(tr - n.track.data()))) { error = "DAMAGED SESSION"; return false; }
        tr->crcSeed = seed; tr->circuits = on && seed; }
      else if (word == "snapholos") { auto *tr = track(); int on = 0; uint32_t seed = 0; l >> on >> seed;
        if (!tr || !readHol(l, tr->hol)) { error = "DAMAGED SESSION"; return false; }
        tr->holSeed = seed; tr->holos = on && seed; }
      else if (word == "snapsynth") { auto *tr = track(); if (!tr || !readSynth(l, tr->syn)) { error = "DAMAGED SESSION"; return false; } }
      else if (word == "snapsynthwas") { auto *tr = track(); std::string n; std::getline(l >> std::ws, n); const int m = vaultMachineOf(n); if (tr) tr->synthKind = m < 0 ? 0 : 2 + m; }
      else if (word == "snapsynthaside") { auto *tr = track(); GranolaSynth y; if (!tr || !readSynth(l, y)) { error = "DAMAGED SESSION"; return false; } if (y.seed) tr->setAside(y); }
      else if (word == "snapsample") { auto *tr = track(); if (!tr) { error = "DAMAGED SESSION"; return false; } tr->path = restOf(l); }
      else if (word == "snapnet") { std::string text; l >> text; LifebloodState st; if (!lifebloodStateFromText(text, st)) { error = "DAMAGED SESSION"; return false; } n.network = std::make_shared<const LifebloodState>(std::move(st)); }
    }
  }
  if (!ended) { error = "DAMAGED SESSION"; return false; }
  for (int k = 0; k < GranolaSnapshots; ++k) if (r.snapshots.has(size_t(k))) for (auto &tr : r.snapshots[size_t(k)].track) {
    if (tr.thrifty) { tr.synth = tr.lilliput = tr.weasel = tr.holos = tr.atom = tr.chown = tr.testy = tr.circuits = tr.garden = tr.audrey = tr.lyra = tr.humus = tr.knossos = tr.luna = false; tr.name = granolaThriftyName(tr); continue; }
    if (tr.luna) { tr.synth = tr.lilliput = tr.weasel = tr.holos = tr.atom = tr.chown = tr.testy = tr.circuits = tr.garden = tr.audrey = tr.lyra = tr.humus = tr.knossos = false; tr.name = granolaLunaName(tr); continue; }
    tr.knossos = tr.knossos && !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy && !tr.circuits && !tr.garden && !tr.audrey && !tr.lyra && !tr.humus;
    tr.humus = tr.humus && !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy && !tr.circuits && !tr.garden && !tr.audrey && !tr.lyra;
    tr.lyra = tr.lyra && !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy && !tr.circuits && !tr.garden && !tr.audrey;
    tr.audrey = tr.audrey && !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy && !tr.circuits && !tr.garden;
    tr.garden = tr.garden && !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy && !tr.circuits;
    tr.circuits = tr.circuits && !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy;
    tr.testy = tr.testy && !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown;
    tr.chown = tr.chown && !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom;
    tr.atom = tr.atom && !tr.lilliput && !tr.weasel && !tr.holos;
    tr.holos = tr.holos && !tr.lilliput && !tr.weasel;
    tr.weasel = tr.weasel && !tr.lilliput;
    tr.synth = tr.synth && tr.syn.seed && !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy && !tr.circuits && !tr.garden && !tr.audrey && !tr.lyra && !tr.humus && !tr.knossos;
    tr.name = tr.knossos ? granolaKnossosName(tr) : tr.humus ? granolaHumusName(tr) : tr.lyra ? granolaLyraName(tr) : tr.audrey ? granolaAudreyName(tr) : tr.garden ? granolaGardenName(tr) : tr.circuits ? granolaCircuitsName(tr) : tr.testy ? granolaTestyName(tr) : tr.chown ? granolaChownName(tr) : tr.atom ? granolaAtomName(tr) : tr.holos ? holosRecipeName(tr.hol.recipe) : tr.weasel ? wsl_family_name(tr.wsl.family) : tr.lilliput ? lil_family_name(tr.lil.family) : tr.synth ? granolaSynthRecipeName(tr.syn) : tr.path.empty() ? std::string() : sampleName(tr.path);
  }
  // MUTE and SOLO (the MIXER's, up to build 196) have no control any more: what they silenced is heard.
  for (int k = 0; k < GranolaSnapshots; ++k) if (r.snapshots.has(size_t(k))) for (auto &tr : r.snapshots[size_t(k)].track) tr.mute = tr.solo = false;
  for (auto &tr : r.track) tr.mute = tr.solo = false;
  for (auto &tr : r.track) if (tr.thrifty) { tr.synth = tr.lilliput = tr.weasel = tr.holos = tr.atom = tr.chown = tr.testy = tr.circuits = tr.garden = tr.audrey = tr.lyra = tr.humus = tr.knossos = tr.luna = false; tr.name = granolaThriftyName(tr); }
  for (auto &tr : r.track) if (tr.luna) { tr.synth = tr.lilliput = tr.weasel = tr.holos = tr.atom = tr.chown = tr.testy = tr.circuits = tr.garden = tr.audrey = tr.lyra = tr.humus = tr.knossos = false; tr.name = granolaLunaName(tr); }
  for (auto &tr : r.track) if (tr.lilliput) { tr.synth = false; tr.weasel = false; tr.atom = false; tr.chown = false; tr.name = lil_family_name(tr.lil.family); }
  for (auto &tr : r.track) if (tr.weasel) { tr.synth = false; tr.holos = false; tr.atom = false; tr.chown = false; tr.name = wsl_family_name(tr.wsl.family); }
  for (auto &tr : r.track) if (tr.holos) { tr.synth = false; tr.atom = false; tr.chown = false; tr.name = holosRecipeName(tr.hol.recipe); }
  for (auto &tr : r.track) if (tr.atom) { tr.synth = false; tr.chown = false; tr.name = granolaAtomName(tr); }
  for (auto &tr : r.track) if (tr.testy) { tr.testy = !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown; if (tr.testy) { tr.synth = false; tr.name = granolaTestyName(tr); } }
  for (auto &tr : r.track) if (tr.garden) { tr.garden = !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy && !tr.circuits; if (tr.garden) { tr.synth = false; tr.name = granolaGardenName(tr); } }
  for (auto &tr : r.track) if (tr.humus) { tr.humus = !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy && !tr.circuits && !tr.garden && !tr.audrey && !tr.lyra; if (tr.humus) { tr.synth = false; tr.name = granolaHumusName(tr); } }
  for (auto &tr : r.track) if (tr.knossos) { tr.knossos = !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy && !tr.circuits && !tr.garden && !tr.audrey && !tr.lyra && !tr.humus; if (tr.knossos) { tr.synth = false; tr.name = granolaKnossosName(tr); } }
  for (auto &tr : r.track) if (tr.lyra) { tr.lyra = !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy && !tr.circuits && !tr.garden && !tr.audrey; if (tr.lyra) { tr.synth = false; tr.name = granolaLyraName(tr); } }
  for (auto &tr : r.track) if (tr.audrey) { tr.audrey = !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy && !tr.circuits && !tr.garden; if (tr.audrey) { tr.synth = false; tr.name = granolaAudreyName(tr); } }
  for (auto &tr : r.track) if (tr.circuits) { tr.circuits = !tr.lilliput && !tr.weasel && !tr.holos && !tr.atom && !tr.chown && !tr.testy; if (tr.circuits) { tr.synth = false; tr.name = granolaCircuitsName(tr); } }
  for (auto &tr : r.track) if (tr.chown) { tr.synth = false; tr.name = granolaChownName(tr); }
  LifebloodSession net;
  if (std::filesystem::exists(granolaNetworkPath(root, slot)) && !loadLifeblood(net, granolaNetworkPath(root, slot), error)) return false;
  // What the session holds replaces the work; the screens' places and the shelves stay.
  std::array<bool, GranolaTracks> playing{};for (int k = 0; k < GranolaTracks; ++k) playing[size_t(k)] = g.track[size_t(k)].playing;
  std::array<uint32_t, GranolaTracks> trim{}, wtrim{}, htrim{};std::array<uint64_t, GranolaTracks> hbuild{};
  for (int k = 0; k < GranolaTracks; ++k) { trim[size_t(k)] = g.track[size_t(k)].lilTrim; wtrim[size_t(k)] = g.track[size_t(k)].wslTrim; htrim[size_t(k)] = g.track[size_t(k)].holTrim; hbuild[size_t(k)] = g.track[size_t(k)].holBuild; }
  g.track = r.track;
  for (int k = 0; k < GranolaTracks; ++k) g.track[size_t(k)].playing = playing[size_t(k)];   // loading never starts or stops a track
  for (int k = 0; k < GranolaTracks; ++k) { g.track[size_t(k)].lilTrim = trim[size_t(k)] + 1; g.track[size_t(k)].wslTrim = wtrim[size_t(k)] + 1; g.track[size_t(k)].holTrim = htrim[size_t(k)] + 1; g.track[size_t(k)].holBuild = hbuild[size_t(k)] + 1; }   // (a LILLIPUT or WEASEL loaded is played into anew)
  for (auto &t : g.track) { t.peaks.clear(); t.seconds = 0; }
  g.root = r.root; g.scale = r.scale; g.keySet = r.keySet; g.tempo = r.tempo; g.lifeblood = r.lifeblood; g.fx = r.fx; g.speakers = r.speakers;
  g.snapshots = r.snapshots; g.stored = r.stored; g.activeSnapshot = -1;
  granolaShowTracks(g, shownTracks);
  network = net;
  return true;
}

std::array<uint8_t, GranolaSessionSlots> scanGranola(const std::string &root) {
  std::array<uint8_t, GranolaSessionSlots> state{};
  for (int k = 0; k < GranolaSessionSlots; ++k) {
    std::ifstream in(granolaSessionPath(root, k));
    if (!in) continue;
    std::string line;
    state[size_t(k)] = std::getline(in, line) && (line == Magic || line == MagicV5 || line == MagicV4 || line == MagicV3 || line == MagicV2 || line == MagicV1) ? 1 : 2;
  }
  return state;
}
} // namespace amalthea
