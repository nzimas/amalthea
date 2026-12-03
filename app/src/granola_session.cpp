// GRANOLA's session files (granola.hpp). Plain text, one fact a line, written to a temporary file
// and renamed into place, so a session on the card is always whole.
#include "granola.hpp"
#include "lifeblood.hpp"
#include "outbox.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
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
  r.tune = std::clamp(r.tune, -24, 24); r.fine = std::clamp(r.fine, -50, 50);
  r.pan = std::clamp(r.pan, -1.f, 1.f);
  r.filter = std::clamp(r.filter, 0, GranolaFilterModes - 1);
  for (float *v : {&r.width, &r.ring, &r.cutoff, &r.resonance, &r.delay, &r.reverb}) *v = std::clamp(*v, 0.f, 1.f);
  s = r;
  return true;
}
} // namespace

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
    o << "outbox";for (auto d : g.outbox) o << ' ' << int(d);o << '\n';
    const auto &x = g.fx;
    o << "fx " << x.delayTime << ' ' << x.delayFeedback << ' ' << x.delayTone << ' ' << x.delayLevel << ' ' << x.reverbDecay << ' ' << x.reverbPredelay
      << ' ' << x.reverbWidth << ' ' << x.reverbLow << ' ' << x.reverbHigh << ' ' << x.reverbLevel
      << ' ' << x.compThreshold << ' ' << x.compRatio << ' ' << x.compAttack << ' ' << x.compRelease << '\n';
    for (int t = 0; t < GranolaTracks; ++t) {
      o << "track " << t << ' ';writeSound(o, g.track[size_t(t)]);o << '\n';
      const auto &tr = g.track[size_t(t)];
      if (tr.syn.seed) {   // the SYNTH (kept while the track plays its sample, for a return to it)
        const auto &y = tr.syn;const auto &l = y.line;
        o << "synth " << t << ' ' << int(tr.synth) << ' ' << y.recipe << ' ' << y.seed << ' ' << y.lineSeed;
        for (auto v : y.value) o << ' ' << v;
        for (int v : {int(l.pitch), int(l.rhythm), int(l.density), int(l.complexity), int(l.range), int(l.leap), int(l.form), int(l.swing), int(l.accent), int(l.legato), int(l.bars), int(l.octave)}) o << ' ' << v;
        o << '\n';
      }
      if (tr.mangler) o << "mode " << t << " 1\n";
      if (tr.minLoop != GranolaMinLoopDefault) o << "minloop " << t << ' ' << tr.minLoop << '\n';   // MANGLER's MIN LOOP (older builds pass the line over)
      if (tr.mute || tr.solo) o << "mix " << t << ' ' << int(tr.mute) << ' ' << int(tr.solo) << '\n';   // (older builds pass the line over)   // MANGLER (kept while the track plays a SYNTH)
      o << "sample " << t << ' ' << tr.path << '\n';
    }
    for (int k = 0; k < GranolaSnapshots; ++k) {
      if (!g.stored[size_t(k)]) continue;
      for (int t = 0; t < GranolaTracks; ++t) { o << "snapshot " << k << ' ' << t << ' '; writeSound(o, g.snapshots[size_t(k)][size_t(t)]); o << '\n'; }
    }
    o << "end\n";
    o.flush();
    if (!o) { error = "CANNOT WRITE THE SESSION"; return false; }
  }
  std::filesystem::rename(next, path, ec);
  if (ec) { error = "CANNOT WRITE THE SESSION"; return false; }
  return true;
}

bool loadGranola(GranolaState &g, LifebloodSession &network, const std::string &root, int slot, std::string &error) {
  std::ifstream in(granolaSessionPath(root, slot));
  if (!in) { error = "EMPTY SESSION SLOT"; return false; }
  std::string line;
  if (!std::getline(in, line) || (line != Magic && line != MagicV5 && line != MagicV4 && line != MagicV3 && line != MagicV2 && line != MagicV1)) { error = "DAMAGED SESSION"; return false; }
  const int values = line == MagicV1 ? GLevel + 1 : GranolaParams;
  const bool filter = line != MagicV2 && line != MagicV1, matrix = filter && line != MagicV3, mangle = line == Magic;
  GranolaState r;bool ended = false;
  while (std::getline(in, line)) {
    std::istringstream l(line);std::string word;l >> word;
    if (word == "end") { ended = true; break; }
    if (word == "key") { int set = 0; l >> r.root >> r.scale >> set; r.root = ((r.root % 12) + 12) % 12; r.scale = std::clamp(r.scale, 0, Scales - 1); r.keySet = set; }
    else if (word == "lifeblood") { int on = 0; l >> on; r.lifeblood = on; }
    else if (word == "outbox") { for (auto &d : r.outbox) { int v = 0; if (l >> v) d = uint8_t(std::clamp(v, 0, OutboxDestinations - 1)); } }
    else if (word == "tempo") {}
    else if (word == "mangler") { int m = GranolaMinLoopDefault; if (l >> m) for (auto &tk : r.track) tk.minLoop = std::clamp(m, 0, GranolaMinLoopSteps - 1); }   // builds 106-107: one for the session
    else if (word == "minloop") { int t = -1, m = GranolaMinLoopDefault; l >> t >> m; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].minLoop = std::clamp(m, 0, GranolaMinLoopSteps - 1); }
    else if (word == "mix") { int t = -1, m = 0, s = 0; l >> t >> m >> s; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].mute = m == 1; r.track[size_t(t)].solo = s == 1; }
    else if (word == "mode") { int t = -1, m = 0; l >> t >> m; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; } r.track[size_t(t)].mangler = m == 1; }   // (build 95's session tempo: each SYNTH recipe has its own now)
    else if (word == "synth") {
      int t = -1, on = 0; GranolaSynth y; l >> t >> on >> y.recipe >> y.seed >> y.lineSeed;
      for (auto &v : y.value) l >> v;
      int f[12] = {};
      for (int &v : f) l >> v;
      if (!l || t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      auto &d = y.line;
      d.pitch = uint8_t(std::clamp(f[0], 0, GranolaPitchEngines - 1)); d.rhythm = uint8_t(std::clamp(f[1], 0, GranolaRhythmEngines - 1));
      uint8_t *pc[] = {&d.density, &d.complexity, &d.range, &d.leap, &d.form, &d.swing, &d.accent, &d.legato};
      for (int k = 0; k < 8; ++k) *pc[k] = uint8_t(std::clamp(f[2 + k], 0, 100));
      d.bars = uint8_t(std::clamp(f[10], 1, 4)); d.octave = int8_t(std::clamp(f[11], -2, 2));
      y.recipe = std::clamp(y.recipe, 0, granolaSynthRecipes() - 1);
      auto &tr = r.track[size_t(t)]; tr.syn = y; tr.synth = on && y.seed;
    }
    else if (word == "fx") { auto &x = r.fx; l >> x.delayTime >> x.delayFeedback >> x.delayTone >> x.delayLevel >> x.reverbDecay >> x.reverbPredelay >> x.reverbWidth >> x.reverbLow >> x.reverbHigh >> x.reverbLevel;
      // The COMPRESSOR came later: a session without it keeps the defaults.
      int c[4];if (l >> c[0] >> c[1] >> c[2] >> c[3]) { x.compThreshold = c[0]; x.compRatio = c[1]; x.compAttack = c[2]; x.compRelease = c[3]; }
      for (int *v : {&x.delayTime, &x.delayFeedback, &x.delayTone, &x.delayLevel, &x.reverbDecay, &x.reverbPredelay, &x.reverbWidth, &x.reverbLow, &x.reverbHigh, &x.reverbLevel,
                     &x.compThreshold, &x.compRatio, &x.compAttack, &x.compRelease}) *v = std::clamp(*v, 0, 100); }
    else if (word == "track") { int t = -1; l >> t; if (t < 0 || t >= GranolaTracks || !readSound(l, r.track[size_t(t)], values, filter, matrix, mangle)) { error = "DAMAGED SESSION"; return false; } }
    else if (word == "sample") { int t = -1; l >> t; if (t < 0 || t >= GranolaTracks) { error = "DAMAGED SESSION"; return false; }
      std::string path; std::getline(l, path); if (!path.empty() && path[0] == ' ') path.erase(0, 1);
      auto &tr = r.track[size_t(t)]; tr.path = path;
      if (tr.synth) tr.name = granolaSynthRecipeName(tr.syn.recipe);
      else if (!path.empty()) { auto name = std::filesystem::path(path).stem().string(); for (auto &c : name) c = char(std::toupper((unsigned char)c)); tr.name = name; } }
    else if (word == "snapshot") { int k = -1, t = -1; l >> k >> t;
      if (k < 0 || k >= GranolaSnapshots || t < 0 || t >= GranolaTracks || !readSound(l, r.snapshots[size_t(k)][size_t(t)], values, filter, matrix, mangle)) { error = "DAMAGED SESSION"; return false; }
      r.stored[size_t(k)] = true; }
  }
  if (!ended) { error = "DAMAGED SESSION"; return false; }
  LifebloodSession net;
  if (std::filesystem::exists(granolaNetworkPath(root, slot)) && !loadLifeblood(net, granolaNetworkPath(root, slot), error)) return false;
  // What the session holds replaces the work; the screens' places and the shelves stay.
  std::array<bool, GranolaTracks> playing{};for (int k = 0; k < GranolaTracks; ++k) playing[size_t(k)] = g.track[size_t(k)].playing;
  g.track = r.track;
  for (int k = 0; k < GranolaTracks; ++k) g.track[size_t(k)].playing = playing[size_t(k)];   // loading never starts or stops a track
  for (auto &t : g.track) { t.peaks.clear(); t.seconds = 0; }
  g.root = r.root; g.scale = r.scale; g.keySet = r.keySet; g.lifeblood = r.lifeblood; g.fx = r.fx; g.outbox = r.outbox;
  g.snapshots = r.snapshots; g.stored = r.stored; g.activeSnapshot = -1;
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
