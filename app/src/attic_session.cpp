// SPDX-License-Identifier: GPL-3.0-or-later
// ATTIC's session files (attic.hpp). Plain text, one fact a line, each led by its word, written to a temporary file and
// renamed into place, so a session on the card is always whole. A line a reader does not know is skipped (a newer
// build's); a value out of range is clamped. A processor's values are written by parameter id (and unit), so a kind
// that gains parameters later still reads its older sessions.
#include "attic.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
namespace amalthea {
namespace {
constexpr const char *Magic = "AMALTHEA ATTIC 1";

void writeStick(std::ostream &, const AtticPatch &);
// The machine (a session's, a snapshot's).
void writeBody(std::ostream &o, const AtticState &s) {
  o << "state " << s.recipe << ' ' << s.seed << ' ' << s.morph << ' ' << s.level << ' ' << int(s.playing) << '\n';
  if (s.randomMorph != 0) o << "morphrandom " << s.randomMorph << '\n';   // MORPH's RANDOMIZATION (build 191; older builds pass it over)
  if (s.pitchGlide) o << "morphglide 1\n";   // MORPH's PITCH GLIDE (build 192; not there: off)
  o << "gain " << s.patch.inputGain << ' ' << s.patch.outputGain << '\n';
  o << "level " << s.patch.level << '\n';   // (the draw's level check)
  o << "routing " << s.routing << ' ' << s.routeChannels << '\n';
  { const auto &v = s.reverb; o << "reverb " << v.decay << ' ' << v.predelay << ' ' << v.width << ' ' << v.low << ' ' << v.high << ' ' << v.level << '\n'; }
  if (s.pan != 0 || s.delaySend != 0 || s.reverbSend != 0) o << "mix " << s.pan << ' ' << s.delaySend << ' ' << s.reverbSend << '\n';   // (a PARLIAMENT seat's)
  for (size_t k = 0; k < s.patch.chain.size(); ++k) {
    const auto &p = s.patch.chain[k];
    const auto &d = atticKind(p.kind);
    o << "proc " << k << ' ' << p.kind << ' ' << int(p.bypass) << '\n';
    if (!p.source.empty()) o << "source " << k << ' ' << p.source << '\n';
    if (p.route != AtticProcessor{}.route) { o << "route " << k; for (auto r : p.route) o << ' ' << int(r); o << '\n'; }
    for (int i = 0; i < d.count; ++i) {
      const bool unit = d.params[i].flags & ApfUnit;
      o << "v " << k << ' ' << d.params[i].id;
      for (int u = 0; u < (unit ? d.units : 1); ++u) o << ' ' << p.v[size_t(atticSlot(d, i, u))];
      o << '\n';
    }
  }
  for (size_t k = 0; k < s.patch.mods.size(); ++k) {
    const auto &m = s.patch.mods[k];
    const auto &d = atticModKindDef(m.kind);
    o << "mod " << k << ' ' << m.kind << ' ' << m.id << '\n';
    if (!m.name.empty()) o << "modname " << k << ' ' << m.name << '\n';
    for (int i = 0; i < d.count; ++i) o << "mv " << k << ' ' << d.params[i].id << ' ' << m.v[size_t(atticSlot(d, i))] << '\n';
  }
  // a wire names its slot by the parameter's id and unit
  for (const auto &w : s.patch.wires) {
    const AtticKindDef *d = nullptr;
    if (w.toMod) { if (w.target >= 0 && size_t(w.target) < s.patch.mods.size()) d = &atticModKindDef(s.patch.mods[size_t(w.target)].kind); }
    else if (w.target >= 0 && size_t(w.target) < s.patch.chain.size()) d = &atticKind(s.patch.chain[size_t(w.target)].kind);
    if (!d) continue;
    int param = -1, unit = 0;
    for (int i = 0; i < d->count && param < 0; ++i)
      for (int u = 0; u < ((d->params[i].flags & ApfUnit) ? d->units : 1); ++u)
        if (atticSlot(*d, i, u) == w.slot) { param = i; unit = u; break; }
    if (param < 0) continue;
    o << "wire " << int(w.source) << ' ' << int(w.toMod) << ' ' << int(w.target) << ' ' << d->params[param].id << ' ' << unit << ' ' << w.scale << '\n';
  }
  writeStick(o, s.patch);
}

// A slot by its parameter's id and unit, as a wire names it.
bool slotName(const AtticKindDef &d, int slot, int &param, int &unit) {
  for (int i = 0; i < d.count; ++i)
    for (int u = 0; u < ((d.params[i].flags & ApfUnit) ? d.units : 1); ++u)
      if (atticSlot(d, i, u) == slot) { param = i; unit = u; return true; }
  return false;
}
// What the right stick moves (after build 196; older builds pass the lines over): where it is turned to, a line a value.
void writeStick(std::ostream &o, const AtticPatch &p) {
  if (p.stick.empty()) return;
  o << "stick " << p.stickTurn << '\n';
  for (const auto &t : p.stick) {
    if (t.target < 0 || size_t(t.target) >= p.chain.size()) continue;
    const auto &d = atticKind(p.chain[size_t(t.target)].kind);
    int param = 0, unit = 0;
    if (slotName(d, t.slot, param, unit)) o << "hold " << int(t.target) << ' ' << d.params[param].id << ' ' << unit << ' ' << t.base << ' ' << t.depth << ' ' << t.last << '\n';
  }
}

bool parseBody(std::istream &in, AtticState &s, const std::string &endWord, std::array<std::shared_ptr<const AtticState>, AtticSnapshots> *snaps) {
  s.routing = AtrFixed;   // (sessions before build 182: every channel on its own speaker)
  std::string line;
  s.patch = AtticPatch{};
  bool ended = false;
  while (std::getline(in, line)) {
    std::istringstream l(line);
    std::string word;
    l >> word;
    if (word == endWord) { ended = true; break; }
    if (word == "snap" && snaps) {
      int k = -1;
      l >> k;
      auto t = std::make_shared<AtticState>();
      if (!parseBody(in, *t, "snapend", nullptr)) return false;
      if (k >= 0 && k < AtticSnapshots) (*snaps)[size_t(k)] = t;
      continue;
    }
    if (word == "state") {
      int recipe = 0, playing = 0;
      l >> recipe >> s.seed >> s.morph >> s.level >> playing;
      s.recipe = std::clamp(recipe, 0, AtticRecipes - 1);
      s.morph = std::isfinite(s.morph) ? std::clamp(s.morph, 0.f, AtticMorphMax) : 1.f;
      s.level = std::isfinite(s.level) ? std::clamp(s.level, 0.f, 1.f) : 0.8f;
      s.playing = playing != 0;
    } else if (word == "morphrandom") {
      float v = 0;
      if (l >> v) s.randomMorph = std::isfinite(v) ? std::clamp(v, 0.f, AtticMorphMax) : 0.f;
    } else if (word == "morphglide") {
      int v = 0;
      if (l >> v) s.pitchGlide = v != 0;
    } else if (word == "gain") {
      l >> s.patch.inputGain >> s.patch.outputGain;
    } else if (word == "mix") {
      float a = 0, b = 0, c = 0;
      if (l >> a >> b >> c) { s.pan = std::isfinite(a) ? std::clamp(a, -1.f, 1.f) : 0.f; s.delaySend = std::isfinite(b) ? std::clamp(b, 0.f, 1.f) : 0.f; s.reverbSend = std::isfinite(c) ? std::clamp(c, 0.f, 1.f) : 0.f; }
    } else if (word == "mode") {
      std::string m;
      l >> m;
      (void)m;   // (build 170-171 MODE: one mode since 172)
    } else if (word == "level") {
      float v = 0;
      if (l >> v) s.patch.level = std::isfinite(v) ? std::clamp(v, -60.f, 40.f) : 0.f;
    } else if (word == "proc") {
      int k = -1, kind = 0, bypass = 0;
      l >> k >> kind >> bypass;
      if (k != int(s.patch.chain.size()) || k >= AtticChainMax || kind < 0 || kind >= AtticKinds) continue;
      s.patch.chain.push_back(atticDefaultProcessor(kind));
      s.patch.chain.back().bypass = bypass != 0;
    } else if (word == "routing") {
      int r = 0, c = 2;
      if (l >> r >> c) { s.routing = std::clamp(r, 0, AtticRoutings - 1); s.routeChannels = std::clamp(c, 1, 8); }
    } else if (word == "speakers") {
      std::string rest;std::getline(l, rest);speakerSettingsParse(rest, s.speakers);
    } else if (word == "reverb") {
      AtticReverb v;
      for (int f = 0; f < AtticReverbFields; ++f) { int x = 0; if (!(l >> x)) break; atticReverbField(v, f) = std::clamp(x, 0, 100); }
      s.reverb = v;
    } else if (word == "route") {
      int k = -1;
      l >> k;
      if (k < 0 || size_t(k) >= s.patch.chain.size()) continue;
      std::array<uint8_t, 8> r{};
      bool ok = true, seen[8] = {};
      for (auto &x : r) { int v = -1; if (!(l >> v) || v < 0 || v > 7 || seen[v]) { ok = false; break; } seen[v] = true; x = uint8_t(v); }
      if (ok) s.patch.chain[size_t(k)].route = r;
    } else if (word == "source") {
      int k = -1;
      l >> k;
      std::string rest;
      std::getline(l, rest);
      if (!rest.empty() && rest[0] == ' ') rest.erase(0, 1);
      if (k >= 0 && size_t(k) < s.patch.chain.size()) s.patch.chain[size_t(k)].source = rest;
    } else if (word == "v") {
      int k = -1;
      std::string id;
      l >> k >> id;
      if (k < 0 || size_t(k) >= s.patch.chain.size()) continue;
      auto &p = s.patch.chain[size_t(k)];
      const auto &d = atticKind(p.kind);
      const int i = atticParamIndex(d, id);
      if (i < 0) continue;
      const auto &def = d.params[i];
      for (int u = 0; u < ((def.flags & ApfUnit) ? d.units : 1); ++u) {
        float v;
        if (!(l >> v)) break;
        p.v[size_t(atticSlot(d, i, u))] = std::isfinite(v) ? std::clamp(v, def.min, def.max) : def.def;
      }
    } else if (word == "mod") {
      int k = -1, kind = 0, id = 0;
      l >> k >> kind >> id;
      if (k != int(s.patch.mods.size()) || k >= AtticModsMax || kind < 0 || kind >= AtticModKinds) continue;
      s.patch.mods.push_back(atticDefaultModulator(kind));
      s.patch.mods.back().id = id;
    } else if (word == "modname") {
      int k = -1;
      l >> k;
      std::string rest;
      std::getline(l, rest);
      if (!rest.empty() && rest[0] == ' ') rest.erase(0, 1);
      if (k >= 0 && size_t(k) < s.patch.mods.size()) s.patch.mods[size_t(k)].name = rest;
    } else if (word == "mv") {
      int k = -1;
      std::string id;
      float v = 0;
      l >> k >> id >> v;
      if (!l || k < 0 || size_t(k) >= s.patch.mods.size()) continue;
      auto &m = s.patch.mods[size_t(k)];
      const auto &d = atticModKindDef(m.kind);
      const int i = atticParamIndex(d, id);
      if (i >= 0) m.v[size_t(atticSlot(d, i))] = std::isfinite(v) ? std::clamp(v, d.params[i].min, d.params[i].max) : d.params[i].def;
    } else if (word == "stick") {
      float v = 0;
      if (l >> v) s.patch.stickTurn = std::isfinite(v) ? std::clamp(v, -1.f, 1.f) : 0.f;
    } else if (word == "hold") {   // (after the wires: a value one of them goes into is the modulator's)
      int target = -1, unit = 0;
      std::string id;
      AtticStickTarget t;
      l >> target >> id >> unit >> t.base >> t.depth >> t.last;
      if (!l || int(s.patch.stick.size()) >= AtticStickMost || target < 0 || size_t(target) >= s.patch.chain.size()) continue;
      const auto &d = atticKind(s.patch.chain[size_t(target)].kind);
      const int i = atticParamIndex(d, id);
      if (i < 0 || (d.params[i].flags & (ApfBool | ApfInt)) || ((d.params[i].flags & ApfUnit) && (unit < 0 || unit >= d.units))) continue;
      if (!std::isfinite(t.base) || !std::isfinite(t.depth) || !std::isfinite(t.last)) continue;
      t.target = int8_t(target); t.slot = int16_t(atticSlot(d, i, unit));
      t.depth = std::clamp(t.depth, -1.f, 1.f);
      bool taken = atticStickHolds(s.patch, target, t.slot);
      for (const auto &w : s.patch.wires) taken |= !w.toMod && w.target == target && w.slot == t.slot;
      if (!taken) s.patch.stick.push_back(t);
    } else if (word == "wire") {
      int source = -1, toMod = 0, target = -1, unit = 0;
      std::string id;
      float scale = 0;
      l >> source >> toMod >> target >> id >> unit >> scale;
      if (!l || int(s.patch.wires.size()) >= AtticWiresMax) continue;
      if (source < 0 || size_t(source) >= s.patch.mods.size()) continue;
      const AtticKindDef *d = nullptr;
      if (toMod) { if (target >= 0 && size_t(target) < s.patch.mods.size() && target != source) d = &atticModKindDef(s.patch.mods[size_t(target)].kind); }
      else if (target >= 0 && size_t(target) < s.patch.chain.size()) d = &atticKind(s.patch.chain[size_t(target)].kind);
      if (!d) continue;
      const int i = atticParamIndex(*d, id);
      if (i < 0 || ((d->params[i].flags & ApfUnit) && (unit < 0 || unit >= d->units))) continue;
      AtticWire w;
      w.source = int8_t(source); w.toMod = toMod != 0; w.target = int8_t(target);
      w.slot = int16_t(atticSlot(*d, i, unit));
      w.scale = std::isfinite(scale) ? std::clamp(scale, -2.f, 2.f) : 0.f;
      s.patch.wires.push_back(w);
    }
  }
  return ended;
}
} // namespace

std::string atticSessionPath(const std::string &root, int slot) { char b[32]; std::snprintf(b, sizeof b, "/slot-%02d.attic", slot + 1); return root + b; }

bool saveAttic(const AtticState &s, const std::string &root, int slot, std::string &error) {
  std::error_code ec;
  std::filesystem::create_directories(root, ec);
  const std::string path = atticSessionPath(root, slot), tmp = path + ".tmp";
  {
    std::ofstream o(tmp, std::ios::trunc);
    if (!o) { error = "CANNOT WRITE SESSION"; return false; }
    o.precision(9);   // (every float comes back exactly)
    o << Magic << '\n';
    o << speakerSettingsLine(s.speakers) << '\n';   // SPEAKERS (build 189; older builds pass the line over)
    writeBody(o, s);
    for (int k = 0; k < AtticSnapshots; ++k) {
      if (!s.snap[size_t(k)]) continue;
      o << "snap " << k << '\n';
      writeBody(o, *s.snap[size_t(k)]);
      o << "snapend\n";
    }
    o << "end\n";
    if (!o) { error = "CANNOT WRITE SESSION"; return false; }
  }
  std::filesystem::rename(tmp, path, ec);
  if (ec) { error = "CANNOT WRITE SESSION"; return false; }
  return true;
}

bool loadAttic(AtticState &out, const std::string &root, int slot, std::string &error) {
  std::ifstream in(atticSessionPath(root, slot));
  if (!in) { error = "EMPTY SESSION"; return false; }
  std::string line;
  if (!std::getline(in, line) || line != Magic) { error = "NOT AN ATTIC SESSION"; return false; }
  AtticState s;   // the editor's cursors and the main loop's fields are set by the caller
  if (!parseBody(in, s, "end", &s.snap)) { error = "SESSION IS DAMAGED"; return false; }
  out = s;
  return true;
}

std::array<uint8_t, AtticSessionSlots> scanAttic(const std::string &root) {
  std::array<uint8_t, AtticSessionSlots> state{};
  for (int k = 0; k < AtticSessionSlots; ++k) {
    std::error_code ec;
    if (std::filesystem::exists(atticSessionPath(root, k), ec)) state[size_t(k)] = 1;
  }
  return state;
}
} // namespace amalthea
