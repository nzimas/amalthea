// SPDX-License-Identifier: GPL-3.0-or-later
// UNIVERSE's machine kept: blank, copied, stored (universe.hpp). A session is plain text, a fact a line, its word first;
// words not known are passed over. Written beside the old one and put in its place whole.
#include "universe.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
namespace amalthea {
int uniSettingFields(bool hosted, int *f) {
  int n = 0; f[n++] = UsfBuild; f[n++] = UsfLevel; if (!hosted) f[n++] = UsfMaster; f[n++] = UsfEvolve; f[n++] = UsfFade;
  if (hosted) { f[n++] = UsfPan; f[n++] = UsfDelay; f[n++] = UsfReverb; } else { f[n++] = UsfRoot; f[n++] = UsfScale; } return n;
}
const char *uniReverbName(int f) { static const char *const n[] = {"REVERB", "DECAY", "PREDELAY", "WIDTH", "LOW", "HIGH"}; return n[std::clamp(f, 0, UniReverbFields - 1)]; }
int &uniReverbField(UniReverb &r, int f) { int *const v[] = {&r.level, &r.decay, &r.predelay, &r.width, &r.low, &r.high}; return *v[std::clamp(f, 0, UniReverbFields - 1)]; }
void uniNumber(UniverseState &s) { for (auto &m : s.patch.mod) { s.nextUid = std::max(s.nextUid, m.uid + 1); } for (auto &m : s.patch.mod) if (!m.uid) m.uid = s.nextUid++; }
void uniBlank(UniverseState &s, uint32_t seed, UniLimits limits) {
  const uint64_t born = s.born; const uint32_t uid = s.nextUid; const auto speakers = s.speakers; s = UniverseState(); s.born = born; s.nextUid = uid; s.speakers = speakers; s.limits = limits; s.seed = seed ? seed : 1;
  s.root = int((seed * 2654435761u >> 8) % 12); static const int scales[] = {1, 2, 2, 3, 4, 2, 1, 5}; s.scale = scales[seed * 40503u >> 13 & 7];
  int r = -1; s.patch = uniDraw(r, s.seed, limits); uniNumber(s); ++s.revision;
}
void uniTake(UniverseState &s, const UniverseState &o) {
  s.patch = o.patch; s.seed = o.seed; s.level = o.level; s.fade = o.fade; s.pan = o.pan; s.delaySend = o.delaySend; s.reverbSend = o.reverbSend; s.reverb = o.reverb; s.root = o.root; s.scale = o.scale; s.playing = o.playing; s.building = o.building;
  s.selected = std::clamp(s.selected, 0, std::max(0, int(s.patch.mod.size()) - 1)); s.confirmRemove = false; uniNumber(s);
}
std::shared_ptr<const UniverseState> uniKeep(const UniverseState &s) { auto k = std::make_shared<UniverseState>(); uniTake(*k, s); return k; }

namespace {
constexpr const char *Magic = "AMALTHEA UNIVERSE 1";
void write(std::ostream &o, const UniverseState &s) {
  o << "patch " << s.patch.recipe << ' ' << s.patch.plan << ' ' << s.patch.evolve << "\nrecipe " << uniRecipeName(s.patch.recipe) << "\nstate " << s.seed << ' ' << s.level << ' ' << s.fade << ' ' << s.root << ' ' << s.scale << ' ' << int(s.playing) << ' ' << int(s.building) << "\nmix " << s.pan << ' ' << s.delaySend << ' ' << s.reverbSend << '\n';
  o << "reverb " << s.reverb.level << ' ' << s.reverb.decay << ' ' << s.reverb.predelay << ' ' << s.reverb.width << ' ' << s.reverb.low << ' ' << s.reverb.high << '\n';   // (build 238; older builds pass it over)
  for (auto &m : s.patch.mod) { o << "module " << m.kind << ' ' << int(m.row) << ' ' << m.uid << ' ' << m.seed << ' ' << int(m.part); for (float v : m.v) o << ' ' << v; o << '\n'; if (!m.source.empty()) o << "source " << m.source << '\n'; }
  for (auto &q : s.patch.cable) o << "cable " << int(q.from) << ' ' << int(q.out) << ' ' << int(q.to) << ' ' << int(q.in) << ' ' << q.depth << '\n';
  if (!s.patch.stick.empty()) o << "stick " << s.patch.stickTurn << '\n'; for (auto &t : s.patch.stick) o << "hold " << int(t.mod) << ' ' << int(t.knob) << ' ' << t.base << ' ' << t.depth << ' ' << t.last << '\n';   // (older builds pass these over)
}
float real(std::istream &l, float lo, float hi, float or_) { float v; return l >> v && std::isfinite(v) ? std::clamp(v, lo, hi) : or_; }
int whole(std::istream &l, long long lo, long long hi, long long or_) { long long v; return int(l >> v ? std::clamp(v, lo, hi) : or_); }
uint32_t number(std::istream &l, uint32_t or_) { uint32_t v; return l >> v ? v : or_; }
void readLine(const std::string &word, std::istream &l, UniverseState &s) {
  if (word == "patch") { s.patch.recipe = whole(l, 0, uniRecipes() - 1, 0); s.patch.plan = number(l, 1); s.patch.evolve = real(l, 0, 1, .5f); }
  else if (word == "recipe") { std::string n; std::getline(l, n); if (!n.empty() && n[0] == ' ') n.erase(0, 1); for (int k = 0; k < uniRecipes(); ++k) if (n == uniRecipeName(k)) s.patch.recipe = k; }   // (by its name: the list may have changed)
  else if (word == "state") { s.seed = number(l, 1); s.level = real(l, 0, 1, .8f); s.fade = real(l, 0, 60, 4); s.root = whole(l, 0, 11, 0); s.scale = whole(l, 0, 127, 2); s.playing = whole(l, 0, 1, 0); s.building = whole(l, 0, 1, 0); }
  else if (word == "mix") { s.pan = real(l, -1, 1, 0); s.delaySend = real(l, 0, 1, 0); s.reverbSend = real(l, 0, 1, 0); }
  else if (word == "reverb") { const UniReverb blank; s.reverb.level = whole(l, 0, 100, blank.level); s.reverb.decay = whole(l, 0, 100, blank.decay); s.reverb.predelay = whole(l, 0, 100, blank.predelay); s.reverb.width = whole(l, 0, 100, blank.width); s.reverb.low = whole(l, 0, 100, blank.low); s.reverb.high = whole(l, 0, 100, blank.high); }
  else if (word == "module" && s.patch.mod.size() < size_t(UniModulesMax)) { UniModule m; m.kind = int16_t(whole(l, 0, 9999, 0)); m.row = uint8_t(whole(l, 0, 1, 0)); m.uid = number(l, 0); m.seed = number(l, 1); m.part = int8_t(whole(l, -1, 100, -1)); for (float &v : m.v) v = real(l, 0, 1, .5f); s.patch.mod.push_back(m); }
  else if (word == "source" && !s.patch.mod.empty()) { auto &p = s.patch.mod.back().source; std::getline(l, p); if (!p.empty() && p[0] == ' ') p.erase(0, 1); }
  else if (word == "cable" && s.patch.cable.size() < size_t(UniCablesMax)) { UniCable q; q.from = int8_t(whole(l, -1, 127, -1)); q.out = int8_t(whole(l, 0, 127, 0)); q.to = int8_t(whole(l, -1, 127, -1)); q.in = int8_t(whole(l, 0, 127, 0)); q.depth = real(l, -4, 4, 1); s.patch.cable.push_back(q); }
  else if (word == "stick") s.patch.stickTurn = real(l, -1, 1, 0);
  else if (word == "hold" && s.patch.stick.size() < size_t(UniStickMost)) { UniStick t; t.mod = int8_t(whole(l, -1, 127, -1)); t.knob = int8_t(whole(l, -1, 127, -1)); t.base = real(l, -2, 3, .5f); t.depth = real(l, -1, 1, 0); t.last = real(l, 0, 1, .5f); s.patch.stick.push_back(t); }
}
} // namespace

std::string universeSessionPath(const std::string &root, int slot) { char b[32]; std::snprintf(b, sizeof b, "slot-%02d.universe", slot + 1); return (std::filesystem::path(root) / b).string(); }
bool saveUniverse(const UniverseState &s, const std::string &root, int slot, std::string &error) {
  if (slot < 0 || slot >= UniSessionSlots) { error = "INVALID SESSION SLOT"; return false; } std::error_code ec; std::filesystem::create_directories(root, ec); if (ec) { error = "CANNOT CREATE SESSION FOLDER"; return false; }
  const auto path = universeSessionPath(root, slot), temp = path + ".next"; bool ok;
  { std::ofstream f(temp, std::ios::trunc); f << Magic << '\n' << speakerSettingsLine(s.speakers) << '\n'; write(f, s); for (int k = 0; k < UniSnapshots; ++k) if (s.snap[size_t(k)]) { f << "snapshot " << k << '\n'; write(f, *s.snap[size_t(k)]); f << "done\n"; } f << "end\n"; f.flush(); ok = bool(f); }
  if (ok) { std::filesystem::rename(temp, path, ec); ok = !ec; } if (!ok) { std::filesystem::remove(temp, ec); error = "SAVE FAILED"; } return ok;
}
bool loadUniverse(UniverseState &s, const std::string &root, int slot, std::string &error) {
  if (slot < 0 || slot >= UniSessionSlots) { error = "INVALID SESSION SLOT"; return false; } std::ifstream f(universeSessionPath(root, slot)); if (!f) { error = "EMPTY SESSION SLOT"; return false; }
  std::string line; if (!std::getline(f, line) || line != Magic) { error = "DAMAGED SESSION"; return false; } UniverseState r; std::shared_ptr<UniverseState> shot; int at = -1; bool ended = false;
  while (std::getline(f, line)) {
    std::istringstream l(line); std::string word; l >> word; if (word == "end") { ended = true; break; }
    if (word == "speakers" && !shot) { std::string rest; std::getline(l, rest); speakerSettingsParse(rest, r.speakers); }
    else if (word == "snapshot") { shot = std::make_shared<UniverseState>(); at = whole(l, 0, 999, 999); }
    else if (word == "done") { if (shot) { uniCheck(shot->patch); if (at >= 0 && at < UniSnapshots) r.snap[size_t(at)] = shot; } shot.reset(); }
    else readLine(word, l, shot ? *shot : r);
  }
  if (!ended || r.patch.mod.empty()) { error = "DAMAGED SESSION"; return false; }
  uniCheck(r.patch); const uint32_t uid = s.nextUid; for (auto &m : r.patch.mod) m.uid = 0;   // (loaded: modules of their own)
  uniTake(s, r); s.nextUid = std::max(uid, s.nextUid); for (auto &m : s.patch.mod) m.uid = 0; uniNumber(s); s.snap = r.snap; s.speakers = r.speakers; s.playing = false; s.activeSnap = -1; s.selected = s.knob = 0; s.scroll = -1; ++s.revision; return true;
}
std::array<uint8_t, UniSessionSlots> scanUniverse(const std::string &root) { std::array<uint8_t, UniSessionSlots> o{}; std::error_code ec; for (int k = 0; k < UniSessionSlots; ++k) o[size_t(k)] = std::filesystem::exists(universeSessionPath(root, k), ec); return o; }
} // namespace amalthea
