// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' session: what it holds, and how it is kept (fireflies.hpp). Files are plain text, a fact a line, its word
// first; words not known are passed over, and recipes and voices are kept by name. Written beside the old one and put in
// its place whole.
#include "fireflies.hpp"
#include "habits.hpp"
#include "core.hpp"
#include "fireflies_group.hpp"
#include "fireflies_sound.hpp"
#include "lifeblood.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
namespace amalthea {
const char *firefliesFxName(int f) { static const char *const n[] = {"LEVEL", "MIX", "DECAY", "PREDELAY", "WIDTH", "LOW", "HIGH", "MIX", "TIME", "FEEDBACK", "TONE"}; return n[std::clamp(f, 0, FirefliesFxFields - 1)]; }
int &firefliesFxField(FirefliesReverb &r, FirefliesDelay &d, int f) { int *const v[] = {&r.level, &r.mix, &r.decay, &r.predelay, &r.width, &r.low, &r.high, &d.mix, &d.time, &d.feedback, &d.tone}; return *v[std::clamp(f, 0, FirefliesFxFields - 1)]; }
std::string firefliesFxText(const FirefliesReverb &r, const FirefliesDelay &d, int f) {
  FirefliesReverb q = r; FirefliesDelay e = d; const int v = firefliesFxField(q, e, f); char b[24];
  if (f == FirefliesReverbFields + 1) { const double t = .02 * std::pow(100., v / 100.); std::snprintf(b, sizeof b, t < 1 ? "%.0f ms" : "%.2f s", t < 1 ? t * 1000 : t); return b; }
  if (f == FirefliesReverbFields + 3) return v < 50 ? "DARK " + std::to_string((50 - v) * 2) : v > 50 ? "BRIGHT " + std::to_string((v - 50) * 2) : "FLAT";
  return std::to_string(v) + "%";
}
std::string firefliesChordsText(int k) { static const char *const n[] = {"I", "II", "III", "IV", "V", "VI", "VII"}; const auto &c = pulseChords(k); std::string o; for (int i = 0; i < c.many; ++i) { if (i) o += "  "; o += n[((c.root[i] % 7) + 7) % 7]; } return o; }
const char *firefliesStageName(const PulseStages &s, int f) { const bool comb = s.filter >= PfCombPlus; return f == PsFilter ? "FILTER" : f == PsCutoff ? comb ? "BRIGHT" : "CUTOFF" : f == PsReso ? comb ? "RING" : "RESONANCE" : f == PsSweep ? comb ? "INTERVAL" : "SWEEP" : f == PsDrive ? "DRIVE" : f == PsAmount ? "AMOUNT" : f == PsBits ? "BITS" : f == PsRate ? "RATE" : "CHORUS"; }
std::string firefliesStageText(const PulseStages &s, int f) {
  char b[24]; const bool comb = s.filter >= PfCombPlus; auto part = [&](float v) { std::snprintf(b, sizeof b, "%d%%", int(std::lround(v * 100))); }; auto hz = [&](float v) { std::snprintf(b, sizeof b, v < 1000 ? "%.0f Hz" : v < 10000 ? "%.1f kHz" : "%.0f kHz", double(v < 1000 ? v : v / 1000)); };
  if (f == PsFilter) return pulseFilterName(s.filter); if (f == PsDrive) return std::string(pulseDriveName(s.drive)) + (s.drive && s.after ? ", AFTER FILTER" : ""); if (((f == PsCutoff || f == PsReso || f == PsSweep) && !s.filter) || (f == PsAmount && !s.drive)) return "-";
  if (f == PsCutoff && !comb) hz(pulseCutoffHz(s.cutoff)); else if (f == PsCutoff) part(s.cutoff); else if (f == PsReso) part(s.reso); else if (f == PsSweep && comb) std::snprintf(b, sizeof b, "%+d", pulseCombSteps(s.sweep)); else if (f == PsSweep) std::snprintf(b, sizeof b, "%+d%%", int(std::lround(s.sweep * 100))); else if (f == PsAmount) part(s.amount);
  else if (f == PsBits) { if (s.bits <= 0) return "OFF"; std::snprintf(b, sizeof b, "%.1f", double(pulseBits(s.bits))); } else if (f == PsRate) { if (s.rate <= 0) return "OFF"; hz(pulseRateHz(s.rate)); } else { if (s.chorus <= 0) return "OFF"; part(s.chorus); } return b;
}
std::string firefliesRoundText(float v) { if (v <= 0) return "HALT"; char b[16]; std::snprintf(b, sizeof b, v < .1f ? "%.0f s" : "%.2f s", double(1 / v)); return b; }
int firefliesSettingFields(int tab, bool hosted, bool clock, int *f) {
  int n = 0; auto put = [&](std::initializer_list<int> v) { for (int k : v) f[n++] = k; };
  if (tab == PtabPulse) put({PsVoice, PsNote, PsSpeed, PsTone, PsLength, PsPulseLevel, PsPulsePan, PsPulseDelay, PsPulseReverb});
  else if (tab == PtabStages) put({PsFilter, PsCutoff, PsReso, PsSweep, PsDrive, PsAmount, PsBits, PsRate, PsChorus});
  else if (tab == PtabPlay) { if (hosted) put({PsLevel, PsPan, PsDelay, PsReverb, PsClock, PsRound}); else if (clock) put({PsLevel, PsClock, PsTempo, PsRound, PsRoot, PsScale, PsEcho, PsVerb, PsMidi}); else put({PsLevel, PsClock, PsRound, PsRoot, PsScale, PsEcho, PsVerb, PsMidi}); }
  else if (tab == PtabGroup) put({PsStand, PsNet, PsBreath, PsBars, PsChords, PsGrowth, PsHabit, PsSwell}); else if (tab == PtabSound) put({PsObject, PsShape, PsColour, PsMemory, PsShare, PsThird, PsAir, PsBloom});
  return n;
}
void firefliesBlank(FirefliesState &s, uint32_t seed, bool hosted) {
  const uint64_t born = s.born, rev = s.revision; const auto speakers = s.speakers; s = FirefliesState(); s.born = born; s.revision = rev + 1; s.speakers = speakers; s.seed = seed ? seed : 1; s.scatterSeed = s.seed;
  uint32_t r = s.seed; s.tempo = std::clamp(blankTempo(r), 20, 300); s.root = int(randomNext(r) % 12u); s.scale = int(randomNext(r) % uint32_t(Scales)); s.clock = hosted; if (hosted) { int recipe = -1; s.patch = firefliesDraw(recipe, s.seed); return; }
  s.patch = firefliesByHand(s.seed, scaleMask(s.scale), s.root); s.reverb.level = 60; s.delay.mix = 35;   // (the masters stand ready; nothing is heard of them until a pulse's send is raised)
}
void firefliesTake(FirefliesState &s, const FirefliesState &o) {
  s.patch = o.patch; s.seed = o.seed; s.clock = o.clock; s.tempo = o.tempo; s.root = o.root; s.scale = o.scale; s.level = o.level; s.pan = o.pan; s.delaySend = o.delaySend; s.reverbSend = o.reverbSend; s.reverb = o.reverb; s.delay = o.delay; s.midiOut = o.midiOut; s.playing = o.playing; s.frozen = o.frozen; s.loop = o.loop; ++s.freezes; s.lifeblood = o.lifeblood;
  s.selected = std::clamp(s.selected, 0, s.patch.bodies - 1);
}
std::shared_ptr<FirefliesState> firefliesKeep(const FirefliesState &s) { auto k = std::make_shared<FirefliesState>(); firefliesTake(*k, s); return k; }

namespace {
constexpr const char *Magic = "AMALTHEA FIREFLIES 1";
float real(std::istream &l, float lo, float hi, float or_) { float v; return l >> v && std::isfinite(v) ? std::clamp(v, lo, hi) : or_; }
int whole(std::istream &l, long long lo, long long hi, long long or_) { long long v; return int(l >> v ? std::clamp(v, lo, hi) : or_); }
uint32_t seedOf(std::istream &l) { uint32_t v; return l >> v && v ? v : 1u; }
std::string rest(std::istream &l) { std::string n; std::getline(l, n); if (!n.empty() && n[0] == ' ') n.erase(0, 1); return n; }
void write(std::ostream &o, const FirefliesState &s) {
  const auto &p = s.patch; o.precision(9);
  o << "recipe " << firefliesRecipeName(p.recipe) << "\nstate " << s.seed << ' ' << int(s.playing) << ' ' << int(s.clock) << ' ' << s.tempo << ' ' << s.root << ' ' << s.scale << ' ' << s.level << ' ' << int(s.midiOut) << "\nmix " << s.pan << ' ' << s.delaySend << ' ' << s.reverbSend << '\n';
  o << "group " << p.seed << ' ' << p.bodies << ' ' << p.net << ' ' << p.agreement << ' ' << p.pull << ' ' << p.breath << ' ' << p.bars << ' ' << p.speed << ' ' << p.beats << "\nsound " << p.colour << ' ' << p.open << ' ' << p.bloom << ' ' << p.chords << "\ninstrument " << pulseObjectName(p.object) << ' ' << p.stands << ' ' << p.shape << ' ' << p.memory << ' ' << p.share << ' ' << p.third << ' ' << p.air << '\n'; if (p.hand) o << "hand 1\n"; o << "alive " << p.growth << ' ' << p.habit << ' ' << p.swell << '\n';
  for (int b = 0; b < p.bodies; ++b) { const auto &q = p.body[size_t(b)]; o << "pulse " << b << ' ' << pulseTimbre(q.voice).name << ' ' << q.seed << ' ' << int(q.note) << ' ' << q.drift << ' ' << q.tone << ' ' << q.length << ' ' << q.level << ' ' << q.pan << ' ' << int(q.out) << ' ' << q.delay << ' ' << q.reverb << ' ' << int(q.own) << '\n'; if (const auto &k = q.stages; !(k == PulseStages{})) o << "stages " << b << ' ' << int(k.filter) << ' ' << k.cutoff << ' ' << k.reso << ' ' << k.sweep << ' ' << k.fall << ' ' << int(k.drive) << ' ' << k.amount << ' ' << int(k.after) << ' ' << k.bits << ' ' << k.rate << ' ' << k.chorus << '\n'; }
  if (s.frozen && s.loop && s.loop->many) { const auto &l = *s.loop; o << "loop " << l.length << ' ' << l.rate << ' ' << int(l.mask) << '\n'; for (int k = 0; k < l.many; ++k) { const auto &e = l.event[size_t(k)]; o << "strike " << e.at << ' ' << int(e.body) << ' ' << int(e.chord) << ' ' << int(e.move) << ' ' << int(e.with) << ' ' << int(e.apart) << ' ' << e.agree << ' ' << e.soft << ' ' << e.whole << ' ' << e.struck; for (float f : e.phase) o << ' ' << f; o << ' ' << int(e.up) << ' ' << int(e.tone) << '\n'; } }
  FirefliesReverb r = s.reverb; FirefliesDelay d = s.delay; o << "fx"; for (int f = 0; f < FirefliesFxFields; ++f) o << ' ' << firefliesFxField(r, d, f); o << "\nlifeblood " << int(s.lifeblood) << ' ' << int(s.bypass) << '\n'; if (s.network) o << "network " << lifebloodStateText(*s.network) << '\n';
}
void readLine(const std::string &word, std::istream &l, FirefliesState &s) {
  auto &p = s.patch;
  if (word == "recipe") { const auto n = rest(l); for (int k = 0; k < firefliesRecipes(); ++k) if (n == firefliesRecipeName(k)) p.recipe = k; }
  else if (word == "state") { s.seed = seedOf(l); s.playing = whole(l, 0, 1, 0); s.clock = whole(l, 0, 1, 0); s.tempo = whole(l, 20, 300, 100); s.root = whole(l, 0, 11, 0); s.scale = whole(l, 0, Scales - 1, 0); s.level = real(l, 0, 1, .8f); s.midiOut = whole(l, 0, 1, 0); }
  else if (word == "mix") { s.pan = real(l, -1, 1, 0); s.delaySend = real(l, 0, 1, 0); s.reverbSend = real(l, 0, 1, 0); }
  else if (word == "group") { p.seed = seedOf(l); p.bodies = whole(l, FirefliesLeast, FirefliesMost, 5); p.net = whole(l, 0, PulseNets - 1, 0); p.agreement = whole(l, 0, PulseAgreements - 1, 0); p.pull = real(l, -1, 1, 0); p.breath = real(l, 0, 1, 1); p.bars = whole(l, 0, PulseBarsMany - 1, 3); p.speed = real(l, 0, 4, 1); p.beats = whole(l, 0, PulseBeats - 1, 3); }
  else if (word == "sound") { p.colour = real(l, -1, 1, 0); p.open = real(l, 0, 1, .35f); p.bloom = real(l, 0, 1, .8f); p.chords = whole(l, 0, PulseChordSets - 1, 0); }
  else if (word == "instrument") { std::string v; l >> v; for (int k = 0; k < PulseObjects; ++k) if (v == pulseObjectName(k)) p.object = k; p.stands = whole(l, 1, PulseStands, 1); p.shape = real(l, 0, 1, .6f); p.memory = real(l, 0, .9f, .3f); p.share = real(l, 0, 1, .5f); p.third = real(l, 0, 1, .4f); p.air = real(l, 0, 1, .3f); }
  else if (word == "alive") { p.growth = whole(l, 0, Growths - 1, 0); p.habit = real(l, 0, 1, 0); p.swell = real(l, 0, 1, 0); }
  else if (word == "hand") p.hand = whole(l, 0, 1, 0);
  else if (word == "pulse") {
    const int b = whole(l, -1, FirefliesMost, -1); std::string v; l >> v; if (b < 0 || b >= FirefliesMost) return; auto &q = p.body[size_t(b)]; const int t = pulseTimbreOf(v.c_str()); q.voice = int16_t(t < 0 ? 0 : t);
    q.seed = seedOf(l); q.note = int8_t(whole(l, 20, 108, 48)); q.drift = real(l, PulseHalt, 1, 0); q.tone = real(l, -1, 1, 0); q.length = real(l, 0, 1, .5f); q.level = real(l, 0, 1, .8f); q.pan = real(l, -1, 1, 0); q.out = uint8_t(whole(l, 0, TrackOutValues - 1, 0)); q.delay = real(l, 0, 1, 1); q.reverb = real(l, 0, 1, 1); q.own = whole(l, 0, 1, 0);   // (none written: a session up to build 264, whole)
  }
  else if (word == "loop") { auto k = std::make_shared<PulseLoop>(); k->length = double(real(l, .1f, 64, 4)); k->rate = real(l, .001f, 1, 1); k->mask = uint8_t(whole(l, 0, 255, 255)); k->id = pulseLoopId(); s.loop = k; s.frozen = true; }
  else if (word == "strike" && s.loop) { auto k = std::const_pointer_cast<PulseLoop>(s.loop); if (k->many >= PulseLoopMost) return; PulseEvent e; double at; if (!(l >> at) || !(at >= 0) || at >= k->length || (k->many && at < k->event[size_t(k->many - 1)].at)) return; e.at = at; e.body = uint8_t(whole(l, 0, FirefliesMost - 1, 0)); e.chord = uint8_t(whole(l, 0, 7, 0)); e.move = int8_t(whole(l, -1, 3, -1)); e.with = whole(l, 0, 1, 0); e.apart = whole(l, 0, 1, 0); e.agree = real(l, 0, 1, 0); e.soft = real(l, 0, 1, 0); e.whole = real(l, 0, 1, 0); e.struck = real(l, 0, 1, 1); for (float &f : e.phase) f = real(l, 0, .999999f, 0); e.up = int8_t(whole(l, -1, 3, 0)); e.tone = int8_t(whole(l, -1, 6, -1)); k->event[size_t(k->many++)] = e; }
  else if (word == "stages") { const int b = whole(l, -1, FirefliesMost, -1); if (b < 0 || b >= FirefliesMost) return; PulseStages k; k.filter = uint8_t(whole(l, 0, PulseFilters - 1, 0)); k.cutoff = real(l, 0, 1, .75f); k.reso = real(l, 0, 1, .2f); k.sweep = real(l, -1, 1, 0); k.fall = real(l, .02f, 30, .3f); k.drive = uint8_t(whole(l, 0, PulseDrives - 1, 0)); k.amount = real(l, 0, 1, .4f); k.after = whole(l, 0, 1, 0); k.bits = real(l, 0, 1, 0); k.rate = real(l, 0, 1, 0); k.chorus = real(l, 0, 1, 0); p.body[size_t(b)].stages = k; }
  else if (word == "fx") { FirefliesReverb r; FirefliesDelay d; for (int f = 0; f < FirefliesFxFields; ++f) firefliesFxField(s.reverb, s.delay, f) = whole(l, 0, 100, firefliesFxField(r, d, f)); }
  else if (word == "lifeblood") { s.lifeblood = whole(l, 0, 1, 0); s.bypass = whole(l, 0, 1, 0); }
  else if (word == "network") { std::string t; l >> t; LifebloodState n; if (lifebloodStateFromText(t, n)) s.network = std::make_shared<const LifebloodState>(std::move(n)); }
}
bool put(const std::string &path, const std::string &text) {   // whole or not at all
  const auto temp = path + ".next"; bool ok; { std::ofstream f(temp, std::ios::trunc | std::ios::binary); f << text; f.flush(); ok = bool(f); }
  std::error_code ec; if (ok) { std::filesystem::rename(temp, path, ec); ok = !ec; } if (!ok) std::filesystem::remove(temp, ec); return ok;
}
std::string networkPath(const std::string &root, int slot) { return std::filesystem::path(firefliesSessionPath(root, slot)).replace_extension(".lifeblood").string(); }
} // namespace
std::string firefliesSessionPath(const std::string &root, int slot) { char b[32]; std::snprintf(b, sizeof b, "slot-%02d.fireflies", slot + 1); return (std::filesystem::path(root) / b).string(); }
bool saveFireflies(const FirefliesState &s, const std::string &root, int slot, std::string &error) {
  if (slot < 0 || slot >= FirefliesSessionSlots) { error = "INVALID SESSION SLOT"; return false; }
  std::error_code ec; std::filesystem::create_directories(root, ec); if (ec) { error = "CANNOT CREATE SESSION FOLDER"; return false; }
  std::ostringstream f; f << Magic << '\n' << speakerSettingsLine(s.speakers) << '\n'; write(f, s);
  for (int k = 0; k < FirefliesSnapshots; ++k) if (s.snap[size_t(k)]) { f << "snapshot " << k << '\n'; write(f, *s.snap[size_t(k)]); f << "done\n"; } f << "end\n";
  if (!put(firefliesSessionPath(root, slot), f.str())) { error = "SAVE FAILED"; return false; } return true;
}
bool loadFireflies(FirefliesState &s, const std::string &root, int slot, std::string &error) {
  if (slot < 0 || slot >= FirefliesSessionSlots) { error = "INVALID SESSION SLOT"; return false; } std::ifstream f(firefliesSessionPath(root, slot)); if (!f) { error = "EMPTY SESSION SLOT"; return false; }
  std::string line; if (!std::getline(f, line) || line != Magic) { error = "DAMAGED SESSION"; return false; } FirefliesState r; std::shared_ptr<FirefliesState> shot; int at = -1; bool ended = false, any = false;
  while (std::getline(f, line)) {
    std::istringstream l(line); std::string word; l >> word; if (word == "end") { ended = true; break; }
    if (word == "speakers" && !shot) speakerSettingsParse(rest(l), r.speakers);
    else if (word == "snapshot") { shot = std::make_shared<FirefliesState>(); at = whole(l, 0, 999, 999); }
    else if (word == "done") { if (shot && at >= 0 && at < FirefliesSnapshots) { firefliesCheck(shot->patch); r.snap[size_t(at)] = shot; } shot.reset(); }
    else { any |= !shot && word == "group"; readLine(word, l, shot ? *shot : r); }
  }
  if (!ended || !any) { error = "DAMAGED SESSION"; return false; } firefliesCheck(r.patch);
  firefliesTake(s, r); s.snap = r.snap; s.speakers = r.speakers; s.playing = false; s.activeSnap = -1; s.selected = 0; ++s.revision; return true;
}
bool saveFirefliesNetwork(const LifebloodSession &n, const std::string &root, int slot, std::string &error) { std::error_code ec; std::filesystem::create_directories(root, ec); return saveLifeblood(n, networkPath(root, slot), error); }
bool loadFirefliesNetwork(LifebloodSession &n, const std::string &root, int slot, std::string &error) {
  LifebloodSession r; std::error_code ec; const auto path = networkPath(root, slot); if (std::filesystem::exists(path, ec) && !loadLifeblood(r, path, error)) return false;
  n = std::move(r); return true;   // (its inputs follow the pulses: Editor::firefliesInputs)
}
std::array<uint8_t, FirefliesSessionSlots> scanFireflies(const std::string &root) { std::array<uint8_t, FirefliesSessionSlots> o{}; std::error_code ec; for (int k = 0; k < FirefliesSessionSlots; ++k) o[size_t(k)] = std::filesystem::exists(firefliesSessionPath(root, k), ec); return o; }
} // namespace amalthea
