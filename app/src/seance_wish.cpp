// SPDX-License-Identifier: GPL-3.0-or-later
// What the hand asks of the next piece (SeanceWish), which settings a form has any use for, and a piece drawn within it (docs/SEANCE.md).
#include "seance.hpp"
#include "granola.hpp"
#include "seance_electron.hpp"
#include "seance_score.hpp"
#include "seance_voice.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
using seance_make::Dice;
int seanceFormKind(int f) { return seanceFoundForm(f) ? FkFound : seancePulseForm(f) ? FkPulse : seanceStudyForm(f) ? seanceElectronicForm(f) ? FkElectronic : FkProcesses : f < SeanceTableForms ? FkGestures : f < SeanceElectronicForms ? FkProcesses : f < SeanceWrittenForms ? FkElectronic : FkWritten; }
const char *seanceFormKindName(int k) { static const char *const n[] = {"GESTURES", "PROCESSES", "ELECTRONIC", "PULSE", "WRITTEN", "FOUND"}; static_assert(sizeof n / sizeof *n == SeanceFormKinds, "a name a kind"); return n[std::clamp(k, 0, SeanceFormKinds - 1)]; }
namespace {
template <int N> bool in(const int (&v)[N], int f) { return std::find(v, v + N, f) != v + N; }
#include "seance_uses.inc"
constexpr int Any = SeanceWish::Any, None = SeanceWish::None;
bool plays(int choice) { return seance_make::hasKind(seanceEngineAt(choice, 1), 0xff); }
bool named(const SeanceWish &w) { return w.form != Any || w.kind != Any; }
int kindOf(const SeanceWish &w) { return w.form != Any ? seanceFormKind(w.form) : w.kind; }
bool among(const SeanceWish &w, int f) { return w.form != Any ? f == w.form : (seanceFormThere(f) || (w.kind == FkFound && seanceFoundForm(f))) && (w.kind == Any || seanceFormKind(f) == w.kind); }
int valueOf(const SeanceWish &w, int f) { return f == SnManner ? w.manner : f >= SnEngine1 && f <= SnEngine3 ? w.engine[size_t(f - SnEngine1)] : f >= SnSounds1 && f <= SnSounds4 ? w.sounds[size_t(f - SnSounds1)] : Any; }
bool setFits(int kind, int set) { return kind == FkElectronic ? seanceElectronic(set) : kind == FkPulse || kind == FkFound ? seanceNoted(set) : kind != FkWritten || seanceWrittenSet(set); }   // (a written piece has notes: its parts are for recordings that have them)
bool formFits(int form, int set) { return seanceStudyForm(form) ? !seanceElectronicForm(form) && seanceNoted(set) : setFits(seanceFormKind(form), set); }   // (a study has lines)
bool wishFits(const SeanceWish &w, int set) { return w.form != Any ? formFits(w.form, set) : setFits(w.kind == Any ? int(FkGestures) : w.kind, set); }
bool writtenSets() { for (int s = seanceFirstPack(); s < seanceAllSets(); ++s) if (seanceWrittenSet(s)) return true; return false; }
// a form can give what is asked: every row that is shown and set
bool gives(const SeanceWish &w, int form) {
  const int kind = seanceFormKind(form); for (int f = SnManner; f <= SnSounds4; ++f) {
    const int v = valueOf(w, f); if (v == Any || !seanceWishShown(w, f)) continue; if (!seanceFormUses(form, f)) return false;
    if (f >= SnSounds1) { if (v >= 0 && !formFits(form, v)) return false; if (kind == FkWritten && !named(w)) return false; }   // (a written piece is for its own instruments, unless one is asked for)
    else if (f >= SnEngine1) { if (v == None && f == SnEngine1 && kind != FkElectronic) return false; if (v >= 0 && !plays(v) && !seanceFormGestures(form)) return false; } } return true;
}
std::vector<int> pool(const SeanceWish &w, int kind) { std::vector<int> v; for (int f = 0; f < SeanceForms; ++f) if (among(w, f) && seanceFormKind(f) == kind && gives(w, f) && (!seanceFoundForm(f) || seanceFormThere(f))) v.push_back(f); return v; }
void sounds(SeancePlan &p, const SeanceWish &w, Dice &d) {
  const bool made = seanceElectronicForm(p.form); int many = int(p.sets.size()); std::array<int, SeanceMostSets> ask{}; for (int k = 0; k < SeanceMostSets; ++k) { const int v = w.sounds[size_t(k)]; ask[size_t(k)] = seanceWishShown(w, SnSounds1 + k) ? v : Any; if (ask[size_t(k)] == None) { many = std::min(many, k); break; } if (ask[size_t(k)] >= 0) many = std::max(many, k + 1); }
  std::vector<int> v(size_t(std::max(1, many)), -1); auto has = [&](int s) { return std::find(v.begin(), v.end(), s) != v.end(); }; for (int k = 0; k < many; ++k) if (const int s = ask[size_t(k)]; s >= 0 && !has(s)) v[size_t(k)] = s;
  for (size_t k = 0; k < v.size(); ++k) if (v[k] < 0 && k < p.sets.size() && !has(p.sets[k])) v[k] = p.sets[k];
  for (int s : p.sets) if (!has(s)) if (const auto q = std::find(v.begin(), v.end(), -1); q != v.end()) *q = s;
  for (auto &s : v) if (s < 0) { int one; do one = seanceFormKind(p.form) == FkWritten ? seanceFirstPack() + d.below(seanceAllSets() - seanceFirstPack()) : made ? seanceSets() + d.below(seanceFirstPack() - seanceSets()) : d.below(seanceSets()); while (has(one) || seanceHarpsichord(one) || !formFits(p.form, one)); s = one; }
  p.sets = v; if (seanceFormKind(p.form) != FkWritten) return; p.shared = v.size() > 1;
  // its own instruments give way, one after the other, until what is asked for is heard
  auto asked = [&](int s) { return std::find(ask.begin(), ask.end(), s) != ask.end(); }; auto heard = [&] { const auto picks = seancePicks(p, 0, 2); for (int s : p.sets) if (asked(s) && std::none_of(picks.begin(), picks.end(), [&](const SeancePick &k) { return k.set == s; })) return false; return true; };
  while (!heard()) { int k = int(p.sets.size()) - 1; while (k >= 0 && asked(p.sets[size_t(k)])) --k; if (k < 0) break; p.sets.erase(p.sets.begin() + k); }
}
void engines(SeancePlan &p, const SeanceWish &w, Dice &d) {
  std::array<int, SeanceMostEngines> ask{}; bool any = false, closed = false; int many = int(p.engines.size()); for (int k = 0; k < SeanceMostEngines; ++k) { const int v = w.engine[size_t(k)]; ask[size_t(k)] = closed || !seanceWishShown(w, SnEngine1 + k) || (v >= 0 && !seanceEngineThere(seanceEngineAt(v, 1))) ? Any : v; if (ask[size_t(k)] == Any) continue; any = true; if (ask[size_t(k)] == None) { closed = true; many = std::min(many, k); } else many = std::max(many, k + 1); }
  if (!any) return; std::vector<int> v(size_t(many), -1), wished; auto has = [&](int c) { return std::find(v.begin(), v.end(), c) != v.end(); }; for (int k = 0; k < many; ++k) if (const int c = ask[size_t(k)]; c >= 0 && !has(c)) { v[size_t(k)] = c; wished.push_back(c); }
  std::vector<SeanceEngine> e(static_cast<size_t>(many)); for (int k = 0; k < many; ++k) {
    auto &c = v[size_t(k)]; if (c >= 0) { e[size_t(k)] = seanceEngineAt(c, d.next() | 1u); continue; } if (k < int(p.engines.size()) && !has(seanceEngineChoice(p.engines[size_t(k)]))) { e[size_t(k)] = p.engines[size_t(k)]; c = seanceEngineChoice(e[size_t(k)]); continue; }
    int one; do one = d.below(seanceEngineChoices()); while (has(one) || !seanceEngineThere(seanceEngineAt(one, 1)) || !plays(one)); c = one; e[size_t(k)] = seanceEngineAt(one, d.next() | 1u); }
  p.engines = e;
  // each leads a section in which engines play, as far as there are such sections
  std::vector<int> order; for (int k = 0; k < many; ++k) order.push_back(k); d.shuffle(order); size_t at = 0; for (auto &s : p.sections) { s.lead = many ? d.below(many) : 0; const bool silent = s.part == KpSource || s.part == KpTalk || s.part == KpSignals; if (many && !silent && at < order.size()) s.lead = order[at++]; }
  if (p.voices.empty()) return;
  // .. and its tones and passages are theirs: before the others', or, where NONE ends the list, theirs alone
  std::vector<int> theirs; for (int c : closed ? v : wished) if (plays(c)) theirs.push_back(c); if (closed) { p.voices.clear(); for (size_t k = 0; !theirs.empty() && k < size_t(SeanceMostVoices); ++k) p.voices.push_back(seanceEngineAt(theirs[k % theirs.size()], d.next() | 1u)); return; }
  std::vector<SeanceEngine> now; for (int c : theirs) now.push_back(seanceEngineAt(c, d.next() | 1u)); for (const auto &q : p.voices) if (std::find(theirs.begin(), theirs.end(), seanceEngineChoice(q)) == theirs.end()) now.push_back(q); now.resize(std::min(now.size(), size_t(SeanceMostVoices))); for (size_t k = 0; k < std::min<size_t>(2, theirs.size()); ++k) if (4 + k < now.size()) now[4 + k] = seanceEngineAt(theirs[k], d.next() | 1u); p.voices = now;   // (the fifth and sixth are among a piece's own sounds)
}
}
bool seanceFormGestures(int f) { return f < SeanceWrittenForms && !in(NoGestures, f); }
bool seanceFormUses(int f, int field) {
  const int kind = seanceFormKind(f); switch (field) {
    case SnManner: return kind != FkWritten && !seanceStudyForm(f) && !in(NoManner, f);
    case SnEngine1: case SnEngine2: case SnEngine3: return kind != FkWritten && !seanceKeyedForm(f) && !in(NoEngines, f);
    case SnSounds1: case SnSounds2: case SnSounds3: case SnSounds4: return field - SnSounds1 < (seanceStudyForm(f) ? StudyUses[f - SeanceStudyForms].sounds : kind == FkWritten ? int(WrittenSounds[f - SeanceWrittenForms]) : SeanceMostSets);
    case SnRoot: return !seanceStudyForm(f) || StudyUses[f - SeanceStudyForms].root; case SnScale: return !seanceStudyForm(f) || StudyUses[f - SeanceStudyForms].scale; default: return true; }
}
// a row of the next piece's: there is a form it can be asked of, and no NONE before it
bool seanceWishShown(const SeanceWish &w, int f) {
  if (f == SnKind || f == SnForm) return true; for (int k = f - 1; k >= (f >= SnSounds1 ? int(SnSounds1) : int(SnEngine1)); --k) if (f != SnManner && valueOf(w, k) == None) return false;
  if (f >= SnSounds1 && kindOf(w) == FkWritten && !writtenSets()) return false; for (int q = 0; q < SeanceForms; ++q) if (among(w, q) && seanceFormUses(q, f)) return true; return false;
}
// The rows of a tab: only what does something. FORM and what follows it are the next piece's, the others go by the piece that is there
std::vector<int> seanceRows(const SeanceState &s, int tab, bool seated) {
  std::vector<int> v; if (tab < 0 || tab >= seanceTabs(seated)) return v; for (int f = SeanceTabFrom[tab]; f < SeanceTabFrom[tab + 1]; ++f) {
    if (seated && (f == SnRoot || f == SnScale || f == SnGoesOn)) continue; if (seanceWished(f) ? !seanceWishShown(s.wish, f) : !seanceFormUses(s.plan.form, f)) continue;
    if (f > SnFx && f < SnFx + 6 && s.fx.reverbLevel <= 0) continue; if (f > SnFx + 6 && f < SnFx + 10 && s.fx.delayLevel <= 0) continue; if (f > SnFx + 10 && f < SnInFile && !s.fx.compOn) continue; if (f == SnInFile && !seanceFxHeard(s.fx)) continue; v.push_back(f); }
  return v;
}
bool seanceWishStep(SeanceWish &w, int f, int dx, bool far) {
  const auto was = w; const int by = dx * (far ? 5 : 1); auto round = [&](int v, int n, int step) { const int all = n + 1; return ((v + 1 + step) % all + all) % all - 1; };   // (ANY lies between the last and the first)
  if (f == SnKind) { w.kind = round(w.kind, SeanceFormKinds, dx); if (w.form != Any && !(w.kind == Any || seanceFormKind(w.form) == w.kind)) w.form = Any; }
  else if (f == SnForm) { std::vector<int> v; for (int q = 0; q < SeanceForms; ++q) if ((seanceFormThere(q) || seanceFoundForm(q)) && (w.kind == Any || seanceFormKind(q) == w.kind)) v.push_back(q); const auto at = std::find(v.begin(), v.end(), w.form); int k = w.form == Any || at == v.end() ? -1 : int(at - v.begin()); k = far && k + by < -1 && k > -1 ? -1 : far && k + by >= int(v.size()) ? -1 : round(k, int(v.size()), by); w.form = k < 0 ? Any : v[size_t(k)]; }
  else if (f == SnManner) w.manner = round(w.manner, SeanceManners, dx);
  else if ((f >= SnEngine1 && f <= SnEngine3) || (f >= SnSounds1 && f <= SnSounds4)) {   // ANY, NONE where there may be none, then what there is
    const bool engine = f <= SnEngine3; const int k = f - (engine ? SnEngine1 : SnSounds1), kind = kindOf(w); std::vector<int> v{Any}; if (engine ? k || kind == FkElectronic : k > 0) v.push_back(None); auto taken = [&](int c) { for (int i = 0; i < (engine ? SeanceMostEngines : SeanceMostSets); ++i) if (i != k && (engine ? w.engine[size_t(i)] : w.sounds[size_t(i)]) == c) return true; return false; };
    if (engine) { bool gestures = false; for (int q = 0; q < SeanceForms; ++q) gestures |= among(w, q) && seanceFormGestures(q); for (int c = 0; c < seanceEngineChoices(); ++c) if (seanceEngineThere(seanceEngineAt(c, 1)) && !taken(c) && (gestures || plays(c))) v.push_back(c); } else for (int c = 0; c < seanceAllSets(); ++c) if (!taken(c) && wishFits(w, c)) v.push_back(c);
    int &x = engine ? w.engine[size_t(k)] : w.sounds[size_t(k)]; const auto at = std::find(v.begin(), v.end(), x); const int n = int(v.size()), i = at == v.end() ? 0 : int(at - v.begin()); x = v[size_t(((i + by) % n + n) % n)];
  }
  seanceWishAgree(w); return !(w == was);
}
// what another kind of form cannot give is ANY again
void seanceWishAgree(SeanceWish &w) {
  const int kind = kindOf(w); if (kind != FkElectronic && w.engine[0] == None) w.engine[0] = Any; if (kind != Any) for (auto &s : w.sounds) if (s >= 0 && !wishFits(w, s)) s = Any;
  bool gestures = false; for (int q = 0; q < SeanceForms; ++q) gestures |= among(w, q) && seanceFormGestures(q); if (!gestures) for (auto &e : w.engine) if (e >= 0 && !plays(e)) e = Any;
}
SeancePlan seanceWithin(const SeanceWish &w, uint32_t seed, const std::vector<int> &lately) {
  if (w == SeanceWish()) return seanceDraw(seed, -1, -1, lately); Dice d((seed ? seed : 1) ^ 0x57a9c3e5u);
  // the kinds as often as ever, as far as each can give what is asked. A written one where its instruments are, if there is such a one
  std::array<std::vector<int>, SeanceFormKinds> can; for (int k = 0; k < SeanceFormKinds; ++k) can[size_t(k)] = pool(w, k); const auto &written = can[FkWritten]; bool others = false; for (int k = 0; k < FkWritten; ++k) others |= !can[size_t(k)].empty(); SeancePlan p;
  const auto &found = can[FkFound]; const bool asked = w.form != Any ? seanceFoundForm(w.form) : w.kind == FkFound; if (asked && found.empty()) { bool some = false; for (int f = KfFound; f <= KfLastFound; ++f) some |= among(w, f) && seanceFormThere(f); if (!some) return p; }   // (what it needs is not there: nothing is drawn)
  if (asked) { std::vector<int> v = found; if (v.empty()) for (int f = KfFound; f <= KfLastFound; ++f) if (among(w, f) && seanceFormThere(f)) v.push_back(f); p = seanceDraw(d.next() | 1u, d.of(v), -1, lately); } else if (!found.empty() && ((!others && written.empty()) || d.chance(1.f / 9))) p = seanceDraw(d.next() | 1u, d.of(found), -1, lately);   // (as often as anywhere)
  if (p.sections.empty() && !written.empty() && (!others || (seanceAllSets() > seanceFirstPack() && d.chance(.25f)))) for (int tries = 0; tries < 60; ++tries) { p = seanceDraw(d.next() | 1u, d.of(written)); if (seanceWrittenThere(p)) break; }
  if (p.sections.empty()) { static constexpr float often[] = {.37f, .26f, .24f, .13f};   // (as anyForm() has them, seance_plan.cpp)
    auto one = [&](const std::vector<int> &v) { std::vector<int> old, study; for (int f : v) (seanceStudyForm(f) ? study : old).push_back(f); if (old.empty() || study.empty()) return d.of(v); const float share = seanceElectronicForm(v[0]) ? .3f : .45f; return d.of(d.chance(share) ? study : old); };
    float all = 0; for (int k = 0; k < FkWritten; ++k) if (!can[size_t(k)].empty()) all += often[k]; float x = d.u() * all; int kind = -1; for (int k = 0; k < FkWritten; ++k) if (!can[size_t(k)].empty()) { kind = k; if ((x -= often[k]) < 0) break; } p = seanceDraw(d.next() | 1u, kind < 0 ? w.form : one(can[size_t(kind)]), -1, lately); }   // (kind < 0: nothing can give all of it, so what comes is as near as may be)
  if (seanceWishShown(w, SnManner) && w.manner >= 0 && seanceFormKind(p.form) != FkWritten && !seanceStudyForm(p.form)) p.manner = w.manner;
  bool sound = false; for (int k = 0; k < SeanceMostSets; ++k) sound |= w.sounds[size_t(k)] != Any && seanceWishShown(w, SnSounds1 + k); if (sound && seanceFormUses(p.form, SnSounds1)) { sounds(p, w, d); if (!seanceFoundForm(p.form)) p.found.clear(); }   // (what is chosen by hand has no guest)
  if (seanceFormKind(p.form) != FkWritten && !seanceKeyedForm(p.form)) engines(p, w, d); return p;
}
} // namespace amalthea
