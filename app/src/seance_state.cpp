// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's session: what it holds and how it is kept (seance.hpp). Plain text, a fact a line, its word first; words not known are
// passed over, sets and engines are kept by name. Written beside the old one and put in its place whole.
#include "seance.hpp"
#include "lifeblood.hpp"
#include "core.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
namespace amalthea {
const char *seanceFieldName(int f) { static const char *n[] = {"KIND", "FORM", "MANNER", "ENGINE 1", "ENGINE 2", "ENGINE 3", "SOUNDS 1", "SOUNDS 2", "SOUNDS 3", "SOUNDS 4", "ROOM", "LEVEL", "ROOT", "SCALE", "CONTINUOUS",
  "REVERB", "DECAY", "PREDELAY", "WIDTH", "LOW", "HIGH", "DELAY", "TIME", "FEEDBACK", "TONE", "COMPRESSOR", "PROFILE", "THRESHOLD", "RATIO", "ATTACK", "RELEASE", "MAKEUP", "IN SAVED FILE"}; static_assert(sizeof n / sizeof *n == SeanceFields, "a name a field"); return n[std::clamp(f, 0, SeanceFields - 1)]; }
std::string seanceFieldText(const SeanceState &s, int f) {
  auto part = [](float v) { return std::to_string(int(std::lround(v * 100))) + "%"; };
  if (f == SnInFile) return s.fxInFile ? "ON" : "OFF"; if (f == SnGoesOn) return s.goesOn ? "ON" : "OFF"; if (f >= SnFx) { const auto q = seanceFxPlace(f); return granolaFxValue(s.fx, q.tab, q.field, ChSeance); }
  if (f == SnKind) return s.wish.kind < 0 ? "ANY" : seanceFormKindName(s.wish.kind); if (f == SnForm) return s.wish.form < 0 ? "ANY" : seanceFormName(s.wish.form); if (f == SnManner) return s.wish.manner < 0 ? "ANY" : seanceMannerName(s.wish.manner);
  if (f >= SnEngine1 && f <= SnSounds4) { const bool engine = f <= SnEngine3; const int v = engine ? s.wish.engine[size_t(f - SnEngine1)] : s.wish.sounds[size_t(f - SnSounds1)]; return v == SeanceWish::Any ? "ANY" : v == SeanceWish::None ? "NONE" : engine ? seanceEngineName(seanceEngineAt(v, 1)) : seanceSetName(v); }
  switch (f) {
    case SnLevel: return part(s.level); case SnRoot: return noteName(60 + s.root).substr(0, 2); case SnScale: return scaleName(s.scale); case SnRoom: return part(s.steer.room);
  } return {};
}
float seanceFieldBar(const SeanceState &s, int f) { if (f == SnInFile) return -1; if (f >= SnFx) { const auto q = seanceFxPlace(f); return granolaFxBar(s.fx, q.tab, q.field); } return f == SnLevel ? s.level : f == SnRoom ? s.steer.room : -1; }
std::vector<int> seancePlaces(uint16_t present) { std::vector<int> v; for (int k = 0; k < SpeakerChannels; k += 2) { const int here = present >> k & 3; if (here == 3) v.push_back(k / 2); else if (here) v.push_back(TrackOutPairs + k + (here == 2)); } if (v.empty()) v.push_back(0); return v; }
uint8_t seancePartOut(const SeanceState &s, int k, uint16_t present) { if (!s.dealt) return s.out[size_t(std::clamp(k, 0, SeanceOuts - 1))]; const auto v = seancePlaces(present); return uint8_t(v[(size_t(k) + s.deal) % v.size()]); }
std::array<uint8_t, SeanceLanes> seanceLaneOuts(const SeanceState &s, uint16_t present) { std::array<uint8_t, SeanceLanes> o{}; for (int k = 0; k < SeanceLanes; ++k) o[size_t(k)] = seancePartOut(s, s.dealt || k <= int(s.plan.engines.size()) ? k : 0, present); return o; }   // (by hand all of SOUNDS is in one place)
bool seanceNext(SeanceState &s) { if (!s.next || s.next->sections.empty()) return false; s.plan = *s.next; s.next.reset(); s.section = 0; ++s.revision; return true; }
SeancePlan seanceFresh(SeanceState &s, uint32_t seed, bool within) {
  std::vector<int> late; for (const auto &v : s.lately) late.insert(late.end(), v.begin(), v.end()); auto p = within ? seanceWithin(s.wish, seed, late) : seanceDraw(seed, -1, -1, late); std::vector<int> now; for (const auto *v : {&p.voices, &p.engines}) for (const auto &e : *v) now.push_back(seanceEngineChoice(e)); if (!now.empty()) { s.lately.push_back(now); if (s.lately.size() > 3) s.lately.erase(s.lately.begin()); } return p;
}
void seanceBlank(SeanceState &s, uint32_t seed) { const uint64_t born = s.born, rev = s.revision; const uint32_t skips = s.skips; const auto speakers = s.speakers; const auto lately = s.lately; s = SeanceState(); s.speakers = speakers; s.lately = lately; s.born = born; s.revision = rev + 1; s.skips = skips; uint32_t r = seed ? seed : 1; s.plan = seanceFresh(s, randomNext(r) | 1u); s.root = int(randomNext(r) % 12u); s.scale = int(randomNext(r) % uint32_t(Scales)); }
void seanceVary(SeancePlan &p, uint32_t seed) { uint32_t r = seed ? seed : 1; for (auto &e : p.engines) if (randomNext(r) % 2) e.seed = randomNext(r) | 1u; int done = 0; for (int k = 0; k < int(p.sections.size()); ++k) if (randomNext(r) % 5 < 2) { p.sections[size_t(k)].seed = randomNext(r) | 1u; ++done; } if (!done && !p.sections.empty()) p.sections[randomNext(r) % p.sections.size()].seed = randomNext(r) | 1u; if (p.form >= SeanceWrittenForms && !p.sections.empty()) p.sections[0].seed = randomNext(r) | 1u; for (auto &t : p.turns) if (randomNext(r) % 2) t.seed = randomNext(r) | 1u; for (auto &e : p.voices) if (randomNext(r) % 2) e.seed = randomNext(r) | 1u; }
void seanceTake(SeanceState &s, const SeanceState &o) { s.plan = o.plan; s.steer = o.steer; s.root = o.root; s.scale = o.scale; s.level = o.level; s.fx = o.fx; s.fxInFile = o.fxInFile; s.out = o.out; s.dealt = o.dealt; s.deal = o.deal; s.goesOn = o.goesOn; s.lifeblood = o.lifeblood; if (!(s.wish == o.wish)) s.next.reset(); s.wish = o.wish; s.playing = o.playing; s.section = std::clamp(o.section, 0, std::max(0, int(s.plan.sections.size()) - 1)); ++s.revision; }
std::shared_ptr<SeanceState> seanceStore(const SeanceState &s) { auto k = std::make_shared<SeanceState>(); seanceTake(*k, s); return k; }

namespace {
constexpr const char *Magic = "AMALTHEA SEANCE 1";
std::string rest(std::istream &l) { std::string n; std::getline(l, n); if (!n.empty() && n[0] == ' ') n.erase(0, 1); return n; }
float real(std::istream &l, float lo, float hi, float or_) { float v; return l >> v && std::isfinite(v) ? std::clamp(v, lo, hi) : or_; }
int whole(std::istream &l, long long lo, long long hi, long long or_) { long long v; return int(l >> v ? std::clamp(v, lo, hi) : or_); }
uint32_t seedOf(std::istream &l) { uint32_t v; return l >> v && v ? v : 1u; }
std::string engineWord(const SeanceEngine &e) { return seanceEngineName(e); }
void write(std::ostream &o, const SeanceState &s) {
  o.precision(9); o << "mode 0\nkey " << s.root << ' ' << s.scale << "\nlevel " << s.level << "\nsteer " << s.steer.length << ' ' << s.steer.density << ' ' << s.steer.distance << ' ' << s.steer.room << ' ' << s.steer.effects << "\ncomplexity " << s.steer.complexity << "\ncontinuous " << int(s.goesOn) << "\ncursor " << s.section << "\nplan " << s.plan.seed << ' ' << s.plan.form << "\nlifeblood " << int(s.lifeblood) << ' ' << int(s.bypass) << "\nouts"; for (int v : s.out) o << ' ' << v; o << "\ndealt " << int(s.dealt) << ' ' << s.deal << "\nmanner " << seanceMannerName(s.plan.manner) << "\ninfile " << int(s.fxInFile) << "\nfx"; for (int v : {s.fx.delayTime, s.fx.delayFeedback, s.fx.delayTone, s.fx.delayLevel, s.fx.reverbDecay, s.fx.reverbPredelay, s.fx.reverbWidth, s.fx.reverbLow, s.fx.reverbHigh, s.fx.reverbLevel, s.fx.compThreshold, s.fx.compRatio, s.fx.compAttack, s.fx.compRelease, int(s.fx.compOn), s.fx.compMakeup}) o << ' ' << v; o << '\n';
  for (const auto &t : s.plan.turns) o << "turn " << t.kind << ' ' << t.section << ' ' << t.at << ' ' << t.seed << '\n'; if (s.network) o << "network " << lifebloodStateText(*s.network) << '\n'; for (int k : s.plan.sets) o << "sounds " << seanceSetName(k) << '\n';
  const auto &a = s.wish; if (a.kind >= 0) o << "wish kind " << seanceFormKindName(a.kind) << '\n'; if (a.form >= 0) o << "wish form " << a.form << '\n'; if (a.manner >= 0) o << "wish manner " << seanceMannerName(a.manner) << '\n';   // (what is ANY is not written)
  for (int k = 0; k < SeanceMostEngines; ++k) if (const int v = a.engine[size_t(k)]; v != SeanceWish::Any) o << "wish engine " << k << ' ' << (v < 0 ? "NONE" : seanceEngineName(seanceEngineAt(v, 1))) << '\n';
  for (int k = 0; k < SeanceMostSets; ++k) if (const int v = a.sounds[size_t(k)]; v != SeanceWish::Any) o << "wish sounds " << k << ' ' << (v < 0 ? "NONE" : seanceSetName(v)) << '\n';
  for (const auto &e : s.plan.engines) o << "engine " << e.seed << ' ' << engineWord(e) << '\n';
  if (s.plan.shared) o << "shared 1\n";
  for (const auto &e : s.plan.voices) o << "voice " << e.seed << ' ' << engineWord(e) << '\n';
  for (const auto &f : s.plan.found) { o << "found " << f.id; for (const auto *t : {&f.slot, &f.title, &f.who}) { o << '|'; for (char c : *t) o << (c == '|' || static_cast<unsigned char>(c) < 32 ? ' ' : c); } o << '\n'; }   // (the sounds are in SEANCE's store)
  for (const auto &q : s.plan.sections) o << "section " << q.part << ' ' << q.join << ' ' << q.seconds << ' ' << q.near << ' ' << q.far << ' ' << q.from << ' ' << q.to << ' ' << q.dark << ' ' << q.light << ' ' << q.lead << ' ' << q.seed << '\n';
}
bool fact(const std::string &w, std::istream &l, SeanceState &s) {
  if (w == "mode") return true;   // (up to build 293 LIVE or RENDERED: there is one now, and the same piece. Written for builds that still look for it)
  if (w == "key") { s.root = whole(l, 0, 11, 0); s.scale = whole(l, 0, Scales - 1, 2); } else if (w == "level") s.level = real(l, 0, 1, .8f); else if (w == "steer") { for (int k = 0; k < 3; ++k) real(l, 0, 3, 0); s.steer.room = real(l, 0, 1, .35f); }   // (up to build 296 LENGTH, DENSITY, DISTANCE before ROOM, and EFFECTS after it: each piece has its own now. Written for builds that still look for them)
  else if (w == "cursor") s.section = whole(l, 0, 63, 0); else if (w == "plan") { s.plan.seed = seedOf(l); s.plan.form = whole(l, 0, SeanceForms - 1, 0); } else if (w == "sounds") { const auto n = rest(l); for (int k = 0; k < seanceAllSets(); ++k) if (n == seanceSetName(k) && int(s.plan.sets.size()) < SeanceMostSets && std::find(s.plan.sets.begin(), s.plan.sets.end(), k) == s.plan.sets.end()) s.plan.sets.push_back(k); } else if (w == "outs") { s.dealt = true; for (auto &v : s.out) { v = uint8_t(whole(l, 0, TrackOutValues - 1, 0)); s.dealt &= v == 0; } }   // (from before build 281: by hand only where a hand had been)
  else if (w == "dealt") { s.dealt = whole(l, 0, 1, 1); s.deal = uint32_t(whole(l, 0, 1 << 20, 0)); } else if (w == "complexity") return true; else if (w == "continuous") s.goesOn = whole(l, 0, 1, 0);
  else if (w == "manner") { const auto n = rest(l); for (int k = 0; k < SeanceManners; ++k) if (n == seanceMannerName(k)) s.plan.manner = k; }   // (none: from before build 279, as it was)
  else if (w == "turn") { SeanceTurn t; t.kind = whole(l, 0, SeanceTurnKinds - 1, 0); t.section = whole(l, 0, 31, 1); t.at = real(l, .1f, .9f, .5f); t.seed = seedOf(l); if (s.plan.turns.size() < 8) s.plan.turns.push_back(t); }
  else if (w == "wish") {   // (none: from before build 287, all ANY. A name that is not here any more: ANY)
    std::string of; l >> of; auto &a = s.wish; if (of == "form") a.form = whole(l, 0, SeanceForms - 1, -1); else if (of == "kind") { const auto n = rest(l); for (int k = 0; k < SeanceFormKinds; ++k) if (n == seanceFormKindName(k)) a.kind = k; } else if (of == "manner") { const auto n = rest(l); for (int k = 0; k < SeanceManners; ++k) if (n == seanceMannerName(k)) a.manner = k; }
    else if (of == "engine") { const int k = whole(l, 0, SeanceMostEngines - 1, 0); const auto n = rest(l); auto &v = a.engine[size_t(k)]; if (n == "NONE") v = SeanceWish::None; for (int c = 0; c < seanceEngineChoices(); ++c) if (const auto e = seanceEngineAt(c, 1); seanceEngineThere(e) && seanceEngineName(e) == n) v = c; }
    else if (of == "sounds") { const int k = whole(l, 0, SeanceMostSets - 1, 0); const auto n = rest(l); auto &v = a.sounds[size_t(k)]; if (n == "NONE") v = SeanceWish::None; for (int c = 0; c < seanceAllSets(); ++c) if (n == seanceSetName(c)) v = c; } }
  else if (w == "shared") s.plan.shared = whole(l, 0, 1, 0);
  else if (w == "infile") s.fxInFile = whole(l, 0, 1, 1);
  else if (w == "fx") { auto &x = s.fx; for (int *v : {&x.delayTime, &x.delayFeedback, &x.delayTone, &x.delayLevel, &x.reverbDecay, &x.reverbPredelay, &x.reverbWidth, &x.reverbLow, &x.reverbHigh, &x.reverbLevel, &x.compThreshold, &x.compRatio, &x.compAttack, &x.compRelease}) *v = whole(l, 0, 100, *v); x.compOn = whole(l, 0, 1, 0); x.compMakeup = whole(l, 0, 100, x.compMakeup); }
  else if (w == "lifeblood") { s.lifeblood = whole(l, 0, 1, 0); s.bypass = whole(l, 0, 1, 0); }
  else if (w == "network") { std::string t; l >> t; LifebloodState n; if (lifebloodStateFromText(t, n)) s.network = std::make_shared<const LifebloodState>(std::move(n)); }
  else if (w == "engine") { const uint32_t seed = seedOf(l); auto n = rest(l); if (n == "DRUMATIC") { n = "UNIVERSE"; for (const auto &e : s.plan.engines) if (e.kind == KkUniverse) return true; }   // (it took part up to build 276)
    if (int(s.plan.engines.size()) < SeanceMostEngines) for (int k = 0; k < seanceEngineChoices(); ++k) if (const auto e = seanceEngineAt(k, seed); seanceEngineName(e) == n) { s.plan.engines.push_back(e); break; } }
  else if (w == "voice") { const uint32_t seed = seedOf(l); const auto n = rest(l); if (int(s.plan.voices.size()) < SeanceMostVoices) for (int k = 0; k < seanceEngineChoices(); ++k) if (const auto e = seanceEngineAt(k, seed); e.kind == KkSynth && seanceEngineName(e) == n) { s.plan.voices.push_back(e); break; } }   // (none: from before build 287, as it was)
  else if (w == "found") { const auto t = rest(l); SeanceFoundRef f; size_t a = 0; for (auto *to : {&f.id, &f.slot, &f.title, &f.who}) { const size_t b = std::min(t.find('|', a), t.size()); *to = a <= t.size() ? t.substr(a, b - a) : ""; a = b + 1; } if (f.id.size() == 15 && f.id.compare(0, 3, "fs-") == 0 && s.plan.found.size() < 8) s.plan.found.push_back(f); }
  else if (w == "section") { SeanceSection q; q.part = whole(l, 0, SeanceParts - 1, 0); q.join = whole(l, 0, KjSilence, 0); q.seconds = real(l, 6, 200, 40); q.near = real(l, 0, 1, 0); q.far = real(l, 0, 1, 1); q.from = real(l, -40, 6, -6); q.to = real(l, -40, 6, -6); q.dark = real(l, 100, 20000, 4000); q.light = real(l, 100, 20000, 4000); q.lead = whole(l, 0, SeanceMostEngines - 1, 0); q.seed = seedOf(l); if (s.plan.sections.size() < 32) s.plan.sections.push_back(q); }
  else return false;
  return true;
}
std::string pathOf(const std::string &root, int slot) { char b[24]; std::snprintf(b, sizeof b, "/session-%02d.seance", slot + 1); return root + b; }
bool sound(const std::string &path) { std::ifstream f(path); std::string l, last; if (!std::getline(f, l) || l != Magic) return false; while (std::getline(f, l)) if (!l.empty()) last = l; return last == "end"; }
}
bool saveSeance(const SeanceState &s, const std::string &root, int slot, std::string &why) {
  if (slot < 0 || slot >= SeanceSessionSlots) { why = "NO SLOT"; return false; } std::error_code e; std::filesystem::create_directories(root, e); const auto path = pathOf(root, slot), part = path + ".new";
  { std::ofstream f(part); f << Magic << '\n' << speakerSettingsLine(s.speakers) << '\n'; write(f, s); for (int k = 0; k < SeanceSnapshots; ++k) if (s.snap[size_t(k)]) { f << "snapshot " << k << '\n'; write(f, *s.snap[size_t(k)]); } f << "end\n"; f.flush(); if (!f) { why = "NOT SAVED"; f.close(); std::filesystem::remove(part, e); return false; } }
  std::filesystem::rename(part, path, e); if (e) { why = "NOT SAVED"; return false; } return true;
}
bool saveSeanceNetwork(const LifebloodSession &n, const std::string &root, int slot, std::string &why) { std::error_code e; std::filesystem::create_directories(root, e); return saveLifeblood(n, std::filesystem::path(pathOf(root, slot)).replace_extension(".lifeblood").string(), why); }
bool loadSeanceNetwork(LifebloodSession &n, const std::string &root, int slot, std::string &why) {
  LifebloodSession r; std::error_code e; const auto path = std::filesystem::path(pathOf(root, slot)).replace_extension(".lifeblood").string(); if (std::filesystem::exists(path, e) && !loadLifeblood(r, path, why)) return false; n = std::move(r); return true;
}
bool loadSeance(SeanceState &s, const std::string &root, int slot, std::string &why) {
  const auto path = pathOf(root, slot); std::error_code e; if (!std::filesystem::exists(path, e)) { why = "EMPTY SESSION"; return false; } if (!sound(path)) { why = "DAMAGED SESSION"; return false; }
  std::ifstream f(path); std::string line; std::getline(f, line); SeanceState whole_; std::array<std::shared_ptr<SeanceState>, SeanceSnapshots> snaps{}; SeanceState *to = &whole_; bool lost = false;
  while (std::getline(f, line) && line != "end") { std::istringstream l(line); std::string w; l >> w; if (w == "snapshot") { const int k = whole(l, -1, SeanceSnapshots - 1, -1); lost = k < 0; if (!lost) { snaps[size_t(k)] = std::make_shared<SeanceState>(); to = snaps[size_t(k)].get(); } } else if (w == "speakers") speakerSettingsParse(rest(l), whole_.speakers); else if (!lost) fact(w, l, *to); }
  auto full = [](SeanceState &q) { if (q.plan.sets.empty()) q.plan.sets = {0}; if (q.plan.sections.empty()) { const auto sets = q.plan.sets; q.plan = seanceDraw(q.plan.seed, q.plan.form, sets[0]); q.plan.sets = sets; } if (q.plan.engines.empty() && q.plan.form < SeanceElectronicForms) q.plan.engines.push_back(seanceEngineAt(0, q.plan.seed)); q.section = std::clamp(q.section, 0, int(q.plan.sections.size()) - 1); q.playing = false; if (q.wish.form >= 0 && q.wish.kind >= 0 && seanceFormKind(q.wish.form) != q.wish.kind) q.wish.form = SeanceWish::Any; seanceWishAgree(q.wish); };
  full(whole_); seanceTake(s, whole_); s.speakers = whole_.speakers; s.playing = false; s.next.reset(); s.activeSnap = -1; for (int k = 0; k < SeanceSnapshots; ++k) { if (snaps[size_t(k)]) full(*snaps[size_t(k)]); s.snap[size_t(k)] = snaps[size_t(k)]; } return true;
}
std::array<uint8_t, SeanceSessionSlots> scanSeance(const std::string &root) { std::array<uint8_t, SeanceSessionSlots> a{}; std::error_code e; for (int k = 0; k < SeanceSessionSlots; ++k) { const auto p = pathOf(root, k); a[size_t(k)] = !std::filesystem::exists(p, e) ? 0 : sound(p) ? 1 : 2; } return a; }
} // namespace amalthea
