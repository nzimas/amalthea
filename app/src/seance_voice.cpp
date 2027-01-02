// SPDX-License-Identifier: GPL-3.0-or-later
// Notes and passages of the engines (seance_voice.hpp).
#include "seance_voice.hpp"
#include "granola.hpp"
#include "granola_ballsy.hpp"
#include "granola_vault.hpp"
#include "vault.hpp"
#include "vault_luna.hpp"
#include "vault_steam.hpp"
#include <algorithm>
#include <cmath>
#include <map>
#include <mutex>
#include <set>
namespace amalthea {
const char *seanceWord(const std::string &s) { static std::mutex m; static std::set<std::string> all; std::lock_guard<std::mutex> l(m); return all.insert(s).first->c_str(); }
namespace seance_make {
namespace {
constexpr int Sr = 44100;
struct Row { uint16_t recipe; uint8_t take; uint16_t name; uint8_t kinds, stays; uint16_t cost; };   // take: the how manieth sound of that recipe; name: its name's hash, so that a recipe is found again if it has moved
struct Table { const char *engine; const Row *row; int rows; };
#include "seance_voice.inc"
uint16_t hashOf(const std::string &s) { uint32_t h = 2166136261u; for (unsigned char c : s) h = (h ^ c) * 16777619u; return uint16_t(h ^ h >> 16); }
int machineOf(const SeanceEngine &e) { return e.kind != KkSynth ? -1 : e.engine == seanceLuna() ? int(VmLuna) : e.engine >= GranolaSynthChoices && e.engine < granolaEngines() ? granolaEngineMachine(e.engine) : -1; }
const std::map<std::string, Table> &tables() { static const std::map<std::string, Table> k = [] { std::map<std::string, Table> m; for (const auto &t : Heard) m[t.engine] = t; return m; }(); return k; }
// of an engine, the rows whose recipes there are, each with the recipe's number here (-1: gone)
struct Fit { std::vector<std::pair<Row, int>> row; };
const Fit &fitOf(const SeanceEngine &e) {
  static std::mutex m; static std::map<std::string, Fit> all; const std::string n = seanceEngineName(e); std::lock_guard<std::mutex> l(m); if (const auto f = all.find(n); f != all.end()) return f->second; Fit f; const auto t = tables().find(n);
  if (t != tables().end()) { const int v = machineOf(e); std::map<uint16_t, int> named; if (v >= 0) for (int r = vaultMachine(v).recipes - 1; r >= 0; --r) named[hashOf(vaultRecipeNameOf(v, r))] = r;
    for (int k = 0; k < t->second.rows; ++k) { const Row &r = t->second.row[k]; int at = r.recipe; if (v >= 0 && (at >= vaultMachine(v).recipes || hashOf(vaultRecipeNameOf(v, at)) != r.name)) { const auto q = named.find(r.name); if (q == named.end()) continue; at = q->second; } f.row.push_back({r, at}); } }
  return all[n] = std::move(f);
}
uint32_t seedOf(int recipe, int take) { return (uint32_t(recipe + 1) * 2654435761u + uint32_t(take) * 40503u) | 1u; }
}
// (LUNA plays gestures, as an engine of a piece; its notes and passages wait until tools/seance/make_voices.py has listened to it)
bool playsNotes(const SeanceEngine &e) { return e.kind == KkSynth && seanceEngineThere(e) && (e.engine != seanceLuna() || tables().count("LUNA")); }
int voiceRecipes(const SeanceEngine &e) { const int v = machineOf(e); return v >= 0 ? vaultMachine(v).recipes : e.engine >= granolaEngines() ? granolaSynthRecipes(GeMetalbox) : granolaSynthRecipes(granolaChoiceEngine(e.engine)); }
Voice voiceMade(const SeanceEngine &e, int recipe, uint32_t seed) {
  Voice o; if (e.kind != KkSynth || !seanceEngineThere(e)) return o; GranolaTrackState t; t.synth = true;
  if (e.engine == seanceLuna()) {   // only what keeps no time of its own; its sequences and clocks stay out of SEANCE (-1: any such recipe)
    VaultPatch p; if (!lunaStillDraw(p, recipe, seed)) return o; granolaTakeSynth(t, 2 + VmLuna); granolaSetTone(t.syn, std::move(p)); t.syn.seed = seed ? seed : 1;
    o.synth = std::make_shared<const GranolaSynth>(t.syn); o.engine = seanceWord(seanceEngineName(e)); o.recipe = seanceWord(granolaSynthRecipeName(t.syn)); o.stays = 1; return o;
  }
  if (e.engine == seanceSteam()) {   // likewise: what no oscillator keeps time in
    VaultPatch p; if (!steamStillDraw(p, recipe, seed)) return o; granolaTakeSynth(t, 2 + VmSteam); granolaSetTone(t.syn, std::move(p)); t.syn.seed = seed ? seed : 1;
    o.synth = std::make_shared<const GranolaSynth>(t.syn); o.engine = seanceWord(seanceEngineName(e)); o.recipe = seanceWord(granolaSynthRecipeName(t.syn)); o.stays = 1; return o;
  }
  if (e.engine >= granolaEngines()) granolaTakeSynth(t, 1); else { granolaTakeSynth(t, e.engine < GranolaSynthChoices ? 0 : 2 + machineOf(e)); if (e.engine < GranolaSynthChoices) t.syn.engine = granolaChoiceEngine(e.engine); }
  granolaDrawSynthSound(t.syn, recipe, seed); o.synth = std::make_shared<const GranolaSynth>(t.syn); o.engine = seanceWord(seanceEngineName(e)); o.recipe = seanceWord(granolaSynthRecipeName(t.syn)); o.stays = 1; return o;
}
bool hasKind(const SeanceEngine &e, int kinds) { if (!playsNotes(e)) return false; for (const auto &r : fitOf(e).row) if (r.first.kinds & kinds) return true; return false; }
Voice voiceOf(const SeanceEngine &e, int kinds) {
  if (!playsNotes(e)) return {}; const auto &all = fitOf(e).row; if (all.empty()) return {}; std::vector<int> v; for (const int want : {kinds, int(VkPitched), 0xff}) { for (int k = 0; k < int(all.size()); ++k) if (all[size_t(k)].first.kinds & want) v.push_back(k); if (!v.empty()) break; } if (v.empty()) return {};
  const auto &r = all[size_t(Dice(e.seed ^ 0x51c3u).of(v))]; auto o = voiceMade(e, r.second, seedOf(r.first.recipe, r.first.take)); o.kinds = r.first.kinds; o.stays = float(r.first.stays) * .1f; o.cost = float(r.first.cost) * .1f; return o;
}
std::vector<float> perform(const Voice &v, std::vector<VoiceNote> notes, float seconds) {   // an instrument of its own each time: nothing of what came before
  constexpr int B = 64; const int n = std::max(B, int(seconds * Sr)); std::vector<float> o(size_t(n) * 2, 0.f); if (!v) return o; std::stable_sort(notes.begin(), notes.end(), [](const VoiceNote &a, const VoiceNote &b) { return a.at < b.at; }); float up = 0, peak = 0; for (const auto &k : notes) up = std::max(up, k.at + k.held);
  auto live = GranolaInstrument::make(*v.synth, 0, 1); live->tempo(60); size_t q = 0; int hush = 0; bool let = false;
  for (int at = 0; at + B <= n; at += B) { for (; q < notes.size() && notes[q].at * Sr <= at; ++q) live->note(0, std::max(B, int(notes[q].held * Sr)), notes[q].key, int(std::clamp(notes[q].velocity, .05f, 1.f) * 120)); if (!let && at > up * Sr) { live->release(); let = true; }
    float *x = o.data() + at * 2, pk = 0; live->render(x, B); for (int i = 0; i < B * 2; ++i) { if (!std::isfinite(x[i])) x[i] = 0; pk = std::max(pk, std::fabs(x[i])); } peak = std::max(peak, pk); hush = pk < std::max(.0002f, peak * .001f) ? hush + B : 0; if (let && hush > Sr / 3) break; }
  return o;
}
namespace { std::shared_ptr<const SeanceSound> called(std::vector<float> &x, const Voice &v) { auto s = std::make_shared<SeanceSound>(*asSound(x, v.engine, v.recipe)); s->electronic = true; s->engine = v.engine; s->recipe = v.recipe; return s; } }
std::shared_ptr<const SeanceSound> voiceNote(const Voice &v, int key, float held, float seconds, float velocity) { auto x = perform(v, {{0, held, key, velocity}}, seconds); return called(x, v); }
std::shared_ptr<const SeanceSound> voicePassage(const SeanceEngine &e, uint32_t seed, float seconds, const Tuning &key) {
  Dice d(seed); for (int tries = 0; tries < 2; ++tries) {
    static const int kinds[] = {VkLong, VkLong, VkOdd, VkStruck, VkPitched, VkLow}; auto q = e; q.seed = d.next() | 1u; const int what = kinds[d.below(6)]; const auto v = voiceOf(q, what); if (!v) return nullptr;
    std::vector<int> keys; const float lo = what == VkLow ? d.ex(40, 80) : d.ex(50, 260), hi = lo * d.ex(2.2f, what == VkLow ? 4 : 9); for (float f : key.hz) if (f >= lo && f <= hi) keys.push_back(std::clamp(int(std::lround(69 + 12 * std::log2(f / 440))), 26, 98)); if (keys.empty()) keys.push_back(48);
    // never more at once than the slowest machine can be asked for: long notes come farther apart
    std::vector<VoiceNote> n; float x = 0, gap = d.ex(.12f, 3.2f), held = d.ex(.12f, 9); int at = d.below(int(keys.size())); const float most = std::clamp(45 / std::max(1.f, v.cost), 1.f, 5.f); auto least = [&] { return std::max(.06f, std::min(held + .4f, v.stays) / most); };
    while (x < seconds - 1 && n.size() < 300) { if (d.chance(.12f)) { gap = d.ex(.1f, 3.6f); held = d.ex(.1f, 9); if (d.chance(.4f)) x += d.u(.5f, 3); } at = std::clamp(at + int(std::lround(d.bell() * 1.6f)), 0, int(keys.size()) - 1); for (int k = d.chance(.25f) ? most > 2 ? 2 + d.below(2) : 1 : 1; k > 0; --k) n.push_back({x, std::min(held * d.u(.5f, 1.6f), std::max(.1f, seconds - x - .8f)), keys[size_t(std::clamp(at + (k - 1) * 2, 0, int(keys.size()) - 1))], d.u(.35f, .95f)}); x += std::clamp(d.gap(gap), least(), std::clamp(std::min(held, v.stays) * 1.5f + .6f, 1.f, 4.5f)); }
    auto s = perform(v, n, seconds); const auto t = measureTrait(s); if (t.peak < .003f || t.rms < .0006f || t.siren > .035f || t.silent > .4f) continue; return called(s, v); }
  return nullptr;
}
}
} // namespace amalthea
