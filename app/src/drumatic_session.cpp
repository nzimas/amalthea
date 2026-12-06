// DRUMATIC's session files (drumatic.hpp). Plain text, one fact a line, written to a temporary file and renamed into
// place, so a session on the card is always whole. LIFEBLOOD's network goes beside it in its own format.
#include "drumatic.hpp"
#include "core.hpp"
#include "lifeblood.hpp"
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
namespace amalthea {
namespace {
constexpr const char *Magic = "AMALTHEA DRUMATIC 1";
void writeFx(std::ostream &o, const GranolaFx &x) {
  for (int v : {x.delayTime, x.delayFeedback, x.delayTone, x.delayLevel, x.reverbDecay, x.reverbPredelay, x.reverbWidth, x.reverbLow, x.reverbHigh, x.reverbLevel,
                x.compThreshold, x.compRatio, x.compAttack, x.compRelease}) o << ' ' << v;
}
bool readFx(std::istream &l, GranolaFx &x) {
  GranolaFx r;
  for (int *v : {&r.delayTime, &r.delayFeedback, &r.delayTone, &r.delayLevel, &r.reverbDecay, &r.reverbPredelay, &r.reverbWidth, &r.reverbLow, &r.reverbHigh, &r.reverbLevel,
                 &r.compThreshold, &r.compRatio, &r.compAttack, &r.compRelease}) { l >> *v; *v = std::clamp(*v, 0, 100); }
  if (!l) return false;
  x = r;
  return true;
}
// A row's mix and LFOs: LEVEL, TUNE, PAN, WIDTH, the filter, the sends, MUTE, SOLO, the LFOs off, the seed; then
// the four LFOs (shape, rate, phase) and the MOD MATRIX.
void writeMix(std::ostream &o, const DrumaticRow &r) {
  o << ' ' << r.value[GLevel] << ' ' << r.tune << ' ' << r.pan << ' ' << r.width << ' ' << r.filter << ' ' << r.cutoff << ' ' << r.resonance << ' ' << r.delay << ' ' << r.reverb
    << ' ' << int(r.mute) << ' ' << int(r.solo) << ' ' << int(r.lfoOff) << ' ' << r.seed;
  for (const auto &l : r.lfo) o << ' ' << int(l.shape) << ' ' << l.rate << ' ' << l.phase;
  for (const auto &row : r.mod) for (auto a : row) o << ' ' << int(a);
  o << ' ' << r.clock << ' ' << r.direction << ' ' << r.swing;   // RHYTHM
  for (auto dv : r.lfoDiv) o << ' ' << int(dv);                  // the LFOs' divisions (from build 130)
}
bool readMix(std::istream &l, DrumaticRow &r) {
  int mute = 0, solo = 0, off = 0;
  l >> r.value[GLevel] >> r.tune >> r.pan >> r.width >> r.filter >> r.cutoff >> r.resonance >> r.delay >> r.reverb >> mute >> solo >> off >> r.seed;
  for (auto &f : r.lfo) { int shape = 0; l >> shape >> f.rate >> f.phase; f.shape = uint8_t(std::clamp(shape, 0, GranolaLfoShapes - 1)); f.rate = std::clamp(f.rate, GranolaRateMin, GranolaRateMax); f.phase = std::clamp(f.phase, 0.f, 1.f); }
  for (auto &row : r.mod) for (auto &a : row) { int v = 0; l >> v; a = int8_t(std::clamp(v, -100, 100)); }
  l >> r.clock >> r.direction >> r.swing;
  if (!l) return false;
  { std::array<int, GranolaLfos> dv{};bool ok = true;for (auto &v : dv) if (!(l >> v)) ok = false;
    if (ok) for (int k = 0; k < GranolaLfos; ++k) r.lfoDiv[size_t(k)] = uint8_t(std::clamp(dv[size_t(k)], 0, HolosSyncDivisions - 1));
    else { l.clear(); drumaticSyncLfos(r); } }   // (build 129: from the rates)
  r.clock = std::clamp(r.clock, 0, DrumaticClocks - 1); r.direction = std::clamp(r.direction, 0, DrumaticDirections - 1); r.swing = std::clamp(r.swing, -1, 100);
  r.mute = mute == 1; r.solo = solo == 1; r.lfoOff = off == 1;
  r.tune = std::clamp(r.tune, -24, 24); r.pan = std::clamp(r.pan, -1.f, 1.f); r.filter = std::clamp(r.filter, 0, GranolaFilterModes - 1);
  for (float *v : {&r.value[GLevel], &r.width, &r.cutoff, &r.resonance, &r.delay, &r.reverb}) *v = std::clamp(*v, 0.f, 1.f);
  return true;
}
// The rack: family, layout, recipe and space; how many units, each its kind, sub, sub2, seed and values; the macros.
void writeHol(std::ostream &o, const HolosPatch &p) {
  o << ' ' << p.family << ' ' << p.layout << ' ' << p.recipe << ' ' << p.space << ' ' << HolosUnits;
  for (const auto &m : p.unit) { o << ' ' << m.kind << ' ' << m.sub << ' ' << m.sub2 << ' ' << m.seed << ' ' << HolosValues; for (int v : m.v) o << ' ' << v; }
  o << ' ' << HolosMacros;
  for (const auto &r : p.macro) o << ' ' << int(r.unit) << ' ' << int(r.param) << ' ' << r.lo << ' ' << r.hi;
}
bool readHol(std::istream &l, HolosPatch &out) {
  HolosPatch p{};
  int family = 0, layout = 0, recipe = 0, space = 0, units = 0;
  l >> family >> layout >> recipe >> space >> units;
  if (!l || units < 0 || units > 256) return false;
  p.family = int16_t(family); p.layout = int16_t(layout); p.recipe = int16_t(recipe); p.space = int16_t(space);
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
// BDSM's voice (from build 132): recipe, seed, how many controls and each, how many looped steps and each generation.
void writeBd(std::ostream &o, const BdsmPatch &p) {
  o << ' ' << p.recipe << ' ' << p.seed << ' ' << BdsmParams;
  for (int v : p.v) o << ' ' << v;
  o << ' ' << BdsmLoopMax;
  for (int g : p.gen) o << ' ' << g;
}
bool readBd(std::istream &l, BdsmPatch &out) {
  BdsmPatch p{};int recipe = 0, count = 0;
  l >> recipe >> p.seed >> count;
  if (!l || count < 0 || count > 256) return false;
  for (int k = 0; k < count; ++k) { int x = 0; l >> x; if (k < BdsmParams) p.v[size_t(k)] = int16_t(std::clamp(x, -32768, 32767)); }
  l >> count;
  if (!l || count < 0 || count > 256) return false;
  for (int k = 0; k < count; ++k) { int x = 0; l >> x; if (k < BdsmLoopMax) p.gen[size_t(k)] = uint8_t(x); }
  if (!l) return false;
  p.recipe = int16_t(recipe);
  bdsmCheck(p);
  out = p;
  return true;
}
// GLEETCH's part (from build 135): recipe, seed, how many controls, each, then each one's RANDOM range.
void writeGl(std::ostream &o, const GleetchPatch &p) {
  o << ' ' << p.recipe << ' ' << p.seed << ' ' << GleetchParams;
  for (int v : p.v) o << ' ' << v;
  for (int v : p.range) o << ' ' << v;
}
bool readGl(std::istream &l, GleetchPatch &out) {
  GleetchPatch p{};int recipe = 0, count = 0;
  l >> recipe >> p.seed >> count;
  if (!l || count < 0 || count > 256) return false;
  for (int k = 0; k < count; ++k) { int x = 0; l >> x; if (k < GleetchParams) p.v[size_t(k)] = int16_t(std::clamp(x, -32768, 32767)); }
  for (int k = 0; k < count; ++k) { int x = 0; l >> x; if (k < GleetchParams) p.range[size_t(k)] = int16_t(std::clamp(x, -32768, 32767)); }
  if (!l) return false;
  p.recipe = int16_t(recipe);
  gleetchCheck(p);
  out = p;
  return true;
}
} // namespace

std::string drumaticSessionPath(const std::string &root, int slot) { char b[32]; std::snprintf(b, sizeof b, "/slot-%02d.drumatic", slot + 1); return root + b; }
std::string drumaticNetworkPath(const std::string &root, int slot) { char b[32]; std::snprintf(b, sizeof b, "/slot-%02d.lifeblood", slot + 1); return root + b; }

bool saveDrumatic(const DrumaticState &g, const LifebloodSession &network, const std::string &root, int slot, std::string &error) {
  std::error_code ec;
  std::filesystem::create_directories(root, ec);
  if (!saveLifeblood(network, drumaticNetworkPath(root, slot), error)) return false;
  const auto path = drumaticSessionPath(root, slot), next = path + ".next";
  {
    std::ofstream o(next, std::ios::trunc);
    o.precision(7);
    o << Magic << '\n';
    o << "clock " << g.tempo << ' ' << g.swing << ' ' << g.root << ' ' << g.scale << ' ' << int(g.lifeblood) << '\n';
    o << "fx";writeFx(o, g.fx);o << '\n';
    o << "engine " << g.engine << '\n';
    for (int k = 0; k < DrumaticRows; ++k) {
      const auto &r = g.row[size_t(k)];
      o << "row " << k;writeMix(o, r);o << '\n';
      o << "rack " << k;writeHol(o, r.hol);o << '\n';
      o << "bdsm " << k;writeBd(o, r.bd);o << '\n';
      if (r.gl.seed) { o << "gleetch " << k;writeGl(o, r.gl);o << '\n'; }
    }
    for (int s = 0; s < DrumaticSnapshots; ++s) {
      if (!g.stored[size_t(s)]) continue;
      const auto &n = g.snapshots[size_t(s)];
      o << "snapclock " << s << ' ' << n.tempo << ' ' << n.swing << ' ' << n.root << ' ' << n.scale << ' ' << int(n.lifeblood) << '\n';
      o << "snapfx " << s;writeFx(o, n.fx);o << '\n';
      for (int k = 0; k < DrumaticRows; ++k) {
        o << "snaprow " << s << ' ' << k;writeMix(o, n.row[size_t(k)]);o << '\n';
        o << "snaprack " << s << ' ' << k;writeHol(o, n.row[size_t(k)].hol);o << '\n';
        o << "snapbdsm " << s << ' ' << k;writeBd(o, n.row[size_t(k)].bd);o << '\n';
        if (n.row[size_t(k)].gl.seed) { o << "snapgleetch " << s << ' ' << k;writeGl(o, n.row[size_t(k)].gl);o << '\n'; }
      }
      o << "snapengine " << s << ' ' << n.engine << '\n';
      o << "snapplay " << s;for (int k = 0; k < DrumaticRows; ++k) o << ' ' << int(n.row[size_t(k)].playing);o << '\n';   // (build 131)
      if (n.network) o << "snapnet " << s << ' ' << lifebloodStateText(*n.network) << '\n';
    }
    o << "end\n";
    o.flush();
    if (!o) { error = "CANNOT WRITE THE SESSION"; return false; }
  }
  std::filesystem::rename(next, path, ec);
  if (ec) { error = "CANNOT WRITE THE SESSION"; return false; }
  return true;
}

bool loadDrumatic(DrumaticState &g, LifebloodSession &network, const std::string &root, int slot, std::string &error) {
  std::ifstream in(drumaticSessionPath(root, slot));
  if (!in) { error = "EMPTY SESSION SLOT"; return false; }
  std::string line;
  if (!std::getline(in, line) || line != Magic) { error = "DAMAGED SESSION"; return false; }
  DrumaticState r;bool ended = false;
  for (auto &n : r.snapshots) n.play = false;   // (a snapplay line, from build 131, gives it)
  auto damaged = [&] { error = "DAMAGED SESSION"; return false; };
  while (std::getline(in, line)) {
    std::istringstream l(line);std::string word;l >> word;
    if (word == "end") { ended = true; break; }
    if (word == "clock") { int on = 0; l >> r.tempo >> r.swing >> r.root >> r.scale >> on; r.lifeblood = on == 1; }
    else if (word == "engine") { l >> r.engine; r.engine = std::clamp(r.engine, 0, DrumaticEngines - 1); }
    else if (word == "gleetch") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readGl(l, r.row[size_t(k)].gl)) return damaged(); }
    else if (word == "bdsm") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readBd(l, r.row[size_t(k)].bd)) return damaged(); }
    else if (word == "fx") { if (!readFx(l, r.fx)) return damaged(); }
    else if (word == "row" || word == "rack") {
      int k = -1; l >> k;
      if (k < 0 || k >= DrumaticRows) return damaged();
      auto &row = r.row[size_t(k)];
      if (word == "row" ? !readMix(l, row) : !readHol(l, row.hol)) return damaged();
    }
    else if (word.rfind("snap", 0) == 0) {
      int s = -1; l >> s;
      if (s < 0 || s >= DrumaticSnapshots) return damaged();
      auto &n = r.snapshots[size_t(s)];
      r.stored[size_t(s)] = true;
      if (word == "snapclock") { int on = 0; l >> n.tempo >> n.swing >> n.root >> n.scale >> on; n.lifeblood = on == 1; }
      else if (word == "snapengine") { l >> n.engine; n.engine = std::clamp(n.engine, 0, DrumaticEngines - 1); }
      else if (word == "snapgleetch") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readGl(l, n.row[size_t(k)].gl)) return damaged(); }
      else if (word == "snapbdsm") { int k = -1; l >> k; if (k < 0 || k >= DrumaticRows || !readBd(l, n.row[size_t(k)].bd)) return damaged(); }
      else if (word == "snapplay") { for (auto &row : n.row) { int on = 0; if (!(l >> on)) return damaged(); row.playing = on == 1; } n.play = true; }
      else if (word == "snapfx") { if (!readFx(l, n.fx)) return damaged(); }
      else if (word == "snaprow" || word == "snaprack") {
        int k = -1; l >> k;
        if (k < 0 || k >= DrumaticRows) return damaged();
        auto &row = n.row[size_t(k)];
        if (word == "snaprow" ? !readMix(l, row) : !readHol(l, row.hol)) return damaged();
      }
      else if (word == "snapnet") { std::string text; l >> text; LifebloodState st; if (!lifebloodStateFromText(text, st)) return damaged(); n.network = std::make_shared<const LifebloodState>(std::move(st)); }
    }
  }
  if (!ended) return damaged();
  auto tidy = [](int &tempo, int &swing, int &root, int &scale) {
    tempo = std::clamp(tempo, DrumaticTempoMin, DrumaticTempoMax); swing = std::clamp(swing, 0, 100);
    root = ((root % 12) + 12) % 12; scale = std::clamp(scale, 0, Scales - 1);
  };
  tidy(r.tempo, r.swing, r.root, r.scale);
  for (auto &n : r.snapshots) { tidy(n.tempo, n.swing, n.root, n.scale); for (int k = 0; k < DrumaticRows; ++k) { holosFixRows(n.row[size_t(k)].hol, k); n.row[size_t(k)].name = holosNameOf(n.row[size_t(k)].hol); } }
  LifebloodSession net;
  if (std::filesystem::exists(drumaticNetworkPath(root, slot)) && !loadLifeblood(net, drumaticNetworkPath(root, slot), error)) return false;
  // What the session holds replaces the work; loading never starts or stops a row.
  for (int k = 0; k < DrumaticRows; ++k) {
    auto &d = g.row[size_t(k)];const auto &s = r.row[size_t(k)];
    const bool playing = d.playing;const uint32_t trim = d.trim, trigger = d.bdTrigger;const uint64_t build = d.build;
    d = s;
    holosFixRows(d.hol, k);
    d.name = holosNameOf(d.hol);
    d.playing = playing; d.trim = trim + 1; d.build = build + 1; d.bdTrigger = trigger;
  }
  g.engine = r.engine;
  g.tempo = r.tempo; g.swing = r.swing; g.root = r.root; g.scale = r.scale; g.fx = r.fx; g.lifeblood = r.lifeblood;
  g.snapshots = r.snapshots; g.stored = r.stored; g.activeSnapshot = -1;
  g.kit = true;
  network = net;
  ++g.revision;
  return true;
}

std::array<uint8_t, DrumaticSessionSlots> scanDrumatic(const std::string &root) {
  std::array<uint8_t, DrumaticSessionSlots> state{};
  for (int k = 0; k < DrumaticSessionSlots; ++k) {
    std::ifstream in(drumaticSessionPath(root, k));
    if (!in) continue;
    std::string line;
    state[size_t(k)] = std::getline(in, line) && line == Magic ? 1 : 2;
  }
  return state;
}
} // namespace amalthea
