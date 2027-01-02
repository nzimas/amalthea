// SPDX-License-Identifier: GPL-3.0-or-later
// GRANOLA's LUNA source: the track's side of it, and its voice (granola_luna.hpp; docs/LUNA.md describes the instrument).
#include "granola_luna.hpp"
#include "vault_dsp.hpp"
#include <algorithm>
#include <cmath>
#include <istream>
#include <ostream>
#include <string>
namespace amalthea {
namespace {
// What the MOD MATRIX's first nine move: never a pitch.
constexpr int Macro[GranolaLunaDests] = {lnChannel(0, LcRelease), lnChannel(1, LcRelease), lnChannel(2, LcRelease), lnChannel(0, LcTilt), lnFx(0, LfCtl1), lnFx(0, LfCtl2), lnFx(1, LfCtl1), lnFx(1, LfCtl2), LnMix};
void take(GranolaTrackState &t, VaultPatch p) { t.lun = std::make_shared<const VaultPatch>(std::move(p)); t.name = granolaLunaName(t); }
VaultPatch copyOf(const GranolaTrackState &t) { if (t.lun) return *t.lun; VaultPatch p; vaultRecall(p, VmLuna, 0); return p; }
int familyOf(int recipe) { const auto &f = vaultFamilies(VmLuna); for (size_t k = 0; k < f.size(); ++k) if (std::find(f[k].recipe.begin(), f[k].recipe.end(), recipe) != f[k].recipe.end()) return int(k); return 0; }
}
bool granolaSameLuna(const GranolaTrackState &a, const GranolaTrackState &b) { if (a.lun == b.lun) return true; if (!a.lun || !b.lun) return false; return a.lun->recipe == b.lun->recipe && std::equal(a.lun->v.begin(), a.lun->v.begin() + LunaParams, b.lun->v.begin()); }
std::string granolaLunaName(const GranolaTrackState &t) { return t.lun ? std::string(vaultRecipeFamily(VmLuna, t.lun->recipe)) + " / " + vaultRecipeName(*t.lun) : "LUNA"; }
const char *granolaLunaMacroName(int m) { static const char *const n[GranolaLunaDests] = {"RELEASE 1", "RELEASE 2", "RELEASE 3", "TILT", "FX A CTL1", "FX A CTL2", "FX B CTL1", "FX B CTL2", "FX MIX"}; return m >= 0 && m < GranolaLunaDests ? n[m] : ""; }
int granolaLunaDestOfValue(int cell) { for (int c = 1; c < 3; ++c) if (cell == lnChannel(c, LcTilt)) cell = lnChannel(0, LcTilt); for (int m = 0; m < GranolaLunaDests; ++m) if (Macro[m] == cell) return GdPosition + m; return -1; }

// ---- the draws: a recipe, a little moved; a section of it; a variation inside it. (What an oscillator is tuned to, VOLUME and the sends are left alone by all of them)
void granolaLunaDraw(GranolaTrackState &t, int family, uint32_t seed) {
  if (!seed) seed = 1;
  const auto &f = vaultFamilies(VmLuna); const int many = int(f.size()); if (family < 0) family = int((uint64_t(seed) * 2654435761u >> 16) % uint64_t(many)); const auto &in = f[size_t(family % many)].recipe;
  size_t k = size_t((uint64_t(seed) * 40503u >> 7) % in.size()); if (t.lun && in.size() > 1 && in[k] == t.lun->recipe) k = (k + 1) % in.size();
  VaultPatch p; vaultDraw(p, VmLuna, in[k], seed); t.lunSeed = seed; take(t, std::move(p));
}
void granolaLunaStep(GranolaTrackState &t, int dir, uint32_t seed) { const int many = int(vaultFamilies(VmLuna).size()), f = familyOf(t.lun ? t.lun->recipe : 0); granolaLunaDraw(t, (f + dir + many) % many, seed); }
void granolaLunaPart(GranolaTrackState &t, int section, uint32_t seed) { auto p = copyOf(t); vaultDrawSection(p, section, seed); take(t, std::move(p)); }
void granolaLunaVary(GranolaTrackState &t, uint32_t seed) { auto p = copyOf(t); vaultVary(p, seed ? seed : 1); take(t, std::move(p)); }

// ---- the panel by hand
void granolaLunaTurn(GranolaTrackState &t, int cell, int d, int times) {
  if (cell < 0 || cell >= LunaParams) return; auto p = copyOf(t); const auto &q = vaultLuna().param[cell];
  for (int k = q.steps ? 1 : std::max(1, times); k > 0; --k) { float &v = p.v[size_t(cell)]; v = vaultStep(q, v, d, false); vaultMoved(p, cell); } take(t, std::move(p));
}
void granolaLunaPlug(GranolaTrackState &t, int jack, int out) {   // the output that is there already: out comes the cable
  if (!granolaLunaSocket(jack)) return; auto p = copyOf(t); const auto &q = vaultLuna().param[jack]; float &v = p.v[size_t(jack)]; const int to = std::clamp(out, -1, int(LunaOuts) - 1) + 1; v = vaultAt(q, vaultPlace(q, v) == to ? 0 : to); vaultMoved(p, jack); take(t, std::move(p));
}
void granolaLunaKeep(GranolaTrackState &t, const GranolaTrackState &was, const std::vector<int> &cells) {
  if (!t.lun || !was.lun || cells.empty()) return; auto p = *t.lun; for (int k : cells) if (k >= 0 && k < LunaParams) p.v[size_t(k)] = was.lun->v[size_t(k)]; t.lun = std::make_shared<const VaultPatch>(std::move(p));   // (not the name: another SOURCE may be playing)
}
bool granolaLunaSocket(int cell) { return cell >= 0 && cell < LunaParams && vaultLuna().param[cell].control == VcJack; }
int granolaLunaCells() { return LunaParams; }
int granolaLunaWithin(int cell, int d) { const auto &s = vaultLuna().section[vaultLuna().param[std::clamp(cell, 0, LunaParams - 1)].section]; return s.first + ((cell - s.first + d) % s.count + s.count) % s.count; }
int granolaLunaBeside(int cell, int dx, int dy) {   // the nearest control of another section that way; where there is none, the hand stays
  const auto &m = vaultLuna(); cell = std::clamp(cell, 0, LunaParams - 1); const auto a = lnSpot(cell); int best = cell; float near = 1e9f;
  for (int k = 0; k < LunaParams; ++k) { if (m.param[k].section == m.param[cell].section) continue; const auto b = lnSpot(k); const float x = b.x - a.x, y = b.y - a.y, along = dx ? x * float(dx) : y * float(dy), off = std::fabs(dx ? y : x); if (along < 20) continue; const float far = along + off * 1.8f; if (far < near) { near = far; best = k; } }
  return best;
}
int granolaLunaNearest(const GranolaTrackState &t, int jack) { const int had = t.lun ? lnPlug(t.lun->v.data(), jack) : -1; if (had >= 0) return had; const auto &m = vaultLuna(); const auto a = lnSpot(jack); int best = 0; float near = 1e9f; for (int o = 0; o < m.sources; ++o) { const float far = std::hypot(m.source[o].x - a.x, m.source[o].y - a.y); if (far < near) { near = far; best = o; } } return best; }
int granolaLunaCarry(int out, int dx, int dy) {   // a cable in hand goes to the next output that way, as in VAULT; past the last one to the left or right, round
  const auto &m = vaultLuna(); out = std::clamp(out, 0, m.sources - 1); const auto &o = m.source[out]; int best = -1; float near = 1e9f;
  for (int q = 0; q < m.sources; ++q) { const float x = m.source[q].x - o.x, y = m.source[q].y - o.y, along = dx ? x * float(dx) : y * float(dy), off = std::fabs(dx ? y : x); if (along < 4 || (dy && off > 420)) continue; const float far = along + off * (dx ? 1.6f : 2.2f); if (far < near) { near = far; best = q; } }
  if (best < 0 && dx) for (int q = 0; q < m.sources; ++q) { const float far = m.source[q].x * float(dx) + std::fabs(m.source[q].y - o.y) * .2f; if (far < near) { near = far; best = q; } }
  return best < 0 ? out : best;
}
std::string granolaLunaCellName(int cell) { return vaultLuna().param[std::clamp(cell, 0, LunaParams - 1)].name; }
std::string granolaLunaCellText(const GranolaTrackState &t, int cell) { return t.lun ? vaultValueText(*t.lun, std::clamp(cell, 0, LunaParams - 1)) : ""; }
float granolaLunaBar(const GranolaTrackState &t, int cell) { const auto &q = vaultLuna().param[std::clamp(cell, 0, LunaParams - 1)]; return !t.lun || q.steps ? -1.f : std::clamp(t.lun->v[size_t(cell)], 0.f, 1.f); }
std::string granolaLunaOutName(int out) { return vaultLuna().source[std::clamp(out, 0, vaultLuna().sources - 1)].name; }
std::string granolaLunaSectionName(int cell) { return vaultLuna().section[vaultLuna().param[std::clamp(cell, 0, LunaParams - 1)].section].name; }
int granolaLunaSection(int cell) { return vaultLuna().param[std::clamp(cell, 0, LunaParams - 1)].section; }

// ---- in a session: as a tone of the SYNTH is written, by names
void granolaWriteLuna(std::ostream &o, const GranolaTrackState &t) { GranolaSynth s; granolaSetTone(s, copyOf(t)); granolaWriteTone(o, s); }
bool granolaReadLuna(std::istream &l, GranolaTrackState &t) { GranolaSynth s; if (!granolaReadTone(l, s) || !s.tone || s.tone->machine != VmLuna) return false; t.lun = s.tone; return true; }

// ---------------------------------------------------------------- the voice
void GranolaLunaVoice::reset() { engine->clear(); sent.fill(-1); key.fill(Key{}); spare = 0; held = phrase = -1; playing = sounding = false; last = given = reach = -1; clock = 0; }
void GranolaLunaVoice::play(int recipe, int root, double from, double to) {   // what the finger does between two moments, in sixteenths
  const auto &p = vaultLunaPhrase(recipe); const int up = root > 6 ? root - 12 : root; if (!p.notes) return;
  if (recipe != phrase || from < last - 1e-6) { if (playing) engine->letGo(); key.fill(Key{}); held = -1; phrase = recipe; } last = from;   // (another recipe, or the clock begun again)
  if (p.note[0].length >= 48) { if (held < 0) { held = next; next = (next + 1) % 1024; engine->on(held, float(std::clamp(p.note[0].note + up, 21, 108)), 1); } return; }   // (it goes by itself)
  for (auto &k : key) if (k.id >= 0 && k.until < to) { engine->off(k.id, .5f); k.id = -1; }
  const double round = std::ceil(p.length / 16.) * 16, turn = std::floor(from / round);
  for (int c = 0; c < 2; ++c) for (int i = 0; i < p.notes; ++i) {
    const auto &n = p.note[i]; const double at = (turn + c) * round + n.at; if (at < from || at >= to) continue; Key *free = &key[0]; for (auto &k : key) if (k.id < 0) { free = &k; break; } if (free->id >= 0) engine->off(free->id, .5f);
    free->id = next; next = (next + 1) % 1024; free->until = at + n.length - .1; engine->on(free->id, float(std::clamp(n.note + up, 21, 108)), float(n.velocity) / 127);
  }
}
void GranolaLunaVoice::render(const GranolaLunaValues &v, int recipe, const GranolaLunaCtx &x, float *out, int n) {
  const bool fresh = sent[0] < 0; GranolaLunaValues now = v; const auto add = [&](int k, float by) { now[size_t(k)] = std::clamp(now[size_t(k)] + by, 0.f, 1.f); };
  for (int m = 0; m < GranolaLunaDests; ++m) if (x.macro[size_t(m)] != 0) { add(Macro[m], x.macro[size_t(m)]); if (Macro[m] == lnChannel(0, LcTilt)) { add(lnChannel(1, LcTilt), x.macro[size_t(m)]); add(lnChannel(2, LcTilt), x.macro[size_t(m)]); } }
  if (x.stick.on) { add(lnFx(0, LfCtl1), x.stick.x * .6f); add(lnFx(0, LfCtl2), x.stick.y * .6f); }
  for (int k = 0; k < LunaParams; ++k) if (now[size_t(k)] != sent[size_t(k)]) engine->set(k, now[size_t(k)], fresh);
  sent = now;
  if (x.running && !playing) { playing = true; phrase = held = -1; last = -1; } else if (!x.running && playing) { engine->letGo(); playing = false; key.fill(Key{}); held = -1; }
  // (GRANOLA's clock stands still while a track only fades out or rings: then it goes on by itself)
  const double rate = x.tempo / 15 / VaultRate, start = x.beat == given ? clock : x.beat * 4; given = x.beat; clock = start + n * rate;
  for (int i = 0; i < n; ++i) {
    if (!spare) { double at = start + i * rate; if (std::fabs(at - reach) < 1e-4) at = reach;   // (from where the last block ended, so that no note falls between two)
      reach = at + VaultBlock * rate; engine->beat(at, float(x.tempo)); if (playing) play(recipe, x.root, at, reach); sounding = engine->render(left, right); spare = VaultBlock; }
    const int k = VaultBlock - spare--; out[i * 2] = sounding && std::isfinite(left[k]) ? left[k] : 0; out[i * 2 + 1] = sounding && std::isfinite(right[k]) ? right[k] : 0;
  }
  ++serial;
}
LunaGlance GranolaLunaVoice::view() const { VaultState::View w; engine->view(w); LunaGlance g; g.serial = serial; for (int k = 0; k < 3; ++k) g.gate[size_t(k)] = w.voice[size_t(k)]; std::copy(w.form.begin(), w.form.end(), g.form.begin()); return g; }
} // namespace amalthea
