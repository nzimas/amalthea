// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's sessions (vault.hpp). Plain text, a fact a line, its word first; words not known are passed over, and a control is
// kept by its name, so that a machine may gain controls. Written beside the old one and put in its place whole.
#include "vault.hpp"
#include "lifeblood.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
namespace amalthea {
namespace {
constexpr const char *Magic = "AMALTHEA VAULT 1", *MidiMagic = "AMALTHEA VAULT MIDI 1";
float real(std::istream &l, float lo, float hi, float or_) { float v; return l >> v && std::isfinite(v) ? std::clamp(v, lo, hi) : or_; }
int whole(std::istream &l, long long lo, long long hi, long long or_) { long long v; return int(l >> v ? std::clamp(v, lo, hi) : or_); }
void write(std::ostream &o, const VaultState &s) {
  o << "machine " << vaultMachineName(s.patch.machine) << "\nrecipe " << vaultRecipeNameOf(s.patch.machine, s.patch.recipe) << "\nmade " << s.patch.made << "\nstate " << s.seed << ' ' << s.level << ' ' << s.root << ' ' << s.scale << ' ' << s.tempo << ' ' << int(s.playing) << "\nmix " << s.pan << ' ' << s.delaySend << ' ' << s.reverbSend << "\noctave " << s.octave << "\nlifeblood " << int(s.lifeblood) << ' ' << int(s.bypass) << '\n'; if (s.network) o << "network " << lifebloodStateText(*s.network) << '\n';
  o << "reverb " << s.reverb.level << ' ' << s.reverb.decay << ' ' << s.reverb.predelay << ' ' << s.reverb.width << ' ' << s.reverb.low << ' ' << s.reverb.high << "\nreverbmix " << s.reverb.mix << "\necho " << s.delay.mix << ' ' << s.delay.time << ' ' << s.delay.feedback << ' ' << s.delay.tone << '\n';
  const auto &q = s.seq; o << "seq " << int(q.on) << ' ' << int(q.want) << ' ' << int(q.scope) << ' ' << int(q.scale) << ' ' << int(q.root) << '\n';   // (a line and a rhythm by name: there may be more of them one day)
  o << "seqline " << vaultSeqLineName(q.line) << "\nseqrhythm " << vaultSeqRhythmName(q.rhythm) << "\nseqharmony " << vaultSeqHarmonyName(q.harmony) << '\n';
  o << "seqpitch " << int(q.change) << ' ' << int(q.octave) << ' ' << int(q.range) << ' ' << int(q.how) << ' ' << int(q.pitchVary) << ' ' << int(q.pitchEvery) << ' ' << q.pitchSeed << '\n';
  o << "seqsteps " << int(q.length) << ' ' << int(q.clock) << ' ' << int(q.density) << ' ' << int(q.swing) << ' ' << int(q.gate) << ' ' << int(q.accent) << ' ' << int(q.rhythmVary) << ' ' << int(q.rhythmEvery) << ' ' << q.rhythmSeed << "\nseqswell " << int(q.swell) << '\n';
  o << "seqmotion " << int(q.motion) << ' ' << int(q.targets) << ' ' << int(q.depth) << ' ' << int(q.pace) << ' ' << int(q.smooth) << ' ' << int(q.modVary) << ' ' << int(q.modEvery) << ' ' << q.modSeed << '\n';
  const auto &k = vaultMachine(s.patch.machine); for (int p = 0; p < k.params; ++p) if (k.spare && k.spare(s.patch.v.data(), p)) continue; else if (k.param[p].control == VcJack) o << "cable " << k.param[p].id << ' ' << vaultPlace(k.param[p], s.patch.v[size_t(p)]) << '\n'; else o << "set " << k.param[p].id << ' ' << s.patch.v[size_t(p)] << '\n';   // (a cable by its output's number: outputs may be added)
  for (int k = 0; k < VaultSounds; ++k) if (const auto &x = s.patch.sound[size_t(k)]) o << "mine " << k << ' ' << x->key << '\n';
  if (!s.patch.stick.empty()) o << "stick " << s.patch.stickTurn << '\n'; for (auto &t : s.patch.stick) o << "hold " << k.param[t.param].id << ' ' << t.base << ' ' << t.depth << ' ' << t.last << '\n';
}
// A sound of the player's: written once, under its key, however many patches have it: "taken KEY CELLS FRAMES SECONDS LEVELS PITCHES NAME"
void writeSounds(std::ostream &o, const VaultState &s) {
  std::map<uint64_t, std::shared_ptr<const VaultSound>> all; auto add = [&](const VaultPatch &p) { for (const auto &x : p.sound) if (x) all[x->key] = x; }; add(s.patch); for (const auto &k : s.snap) if (k) add(k->patch); static const char hex[] = "0123456789abcdef";
  for (const auto &[key, x] : all) { std::string a, b; a.reserve(x->level.size() * 2); b.reserve(x->pitch.size() * 4); for (uint8_t v : x->level) { a += hex[v >> 4]; a += hex[v & 15]; } for (int16_t v : x->pitch) for (int k = 12; k >= 0; k -= 4) b += hex[uint16_t(v) >> k & 15]; o << "taken " << key << ' ' << x->cells << ' ' << x->frames << ' ' << x->seconds << ' ' << a << ' ' << b << ' ' << x->name << '\n'; }
}
std::shared_ptr<const VaultSound> readSound(std::istream &l) {
  auto x = std::make_shared<VaultSound>(); std::string a, b; if (!(l >> x->key >> x->cells >> x->frames >> x->seconds >> a >> b) || x->cells < 1 || x->cells > 128 || x->frames < 1 || x->frames > 128 || !(x->seconds > 0 && x->seconds < 60)) return nullptr; const size_t n = size_t(x->cells * x->frames); if (a.size() != n * 2 || b.size() != n * 4) return nullptr;
  bool ok = true; auto digit = [&](char c) { if (c >= '0' && c <= '9') return c - '0'; if (c >= 'a' && c <= 'f') return c - 'a' + 10; ok = false; return 0; }; auto word = [&](const std::string &t, size_t at, int digits) { int v = 0; for (int k = 0; k < digits; ++k) v = v << 4 | digit(t[at + size_t(k)]); return v; };
  for (size_t k = 0; k < n; ++k) { x->level.push_back(uint8_t(word(a, k * 2, 2))); x->pitch.push_back(int16_t(uint16_t(word(b, k * 4, 4)))); } std::getline(l, x->name); if (!x->name.empty() && x->name[0] == ' ') x->name.erase(0, 1); return ok ? x : nullptr;
}
void writeMidi(std::ostream &o, const VaultMidi &m, int machine) {
  o << "midi " << int(m.channel) << ' ' << int(m.mpe) << ' ' << int(m.bend) << ' ' << int(m.mpeBend) << ' ' << int(m.pressure) << ' ' << int(m.touchCc) << ' ' << int(m.program) << ' ' << int(m.pickup) << '\n';
  const auto &k = vaultMachine(machine); for (int p = 0; p < k.params; ++p) if (!k.spare || m.cc[size_t(p)] >= 0 || k.param[p].cc >= 0) o << "cc " << k.param[p].id << ' ' << int(m.cc[size_t(p)]) << '\n';
}
void readMidi(const std::string &word, std::istream &l, VaultMidi &m, int machine) {
  if (word == "midi") { m.channel = uint8_t(whole(l, 0, 16, 0)); m.mpe = whole(l, 0, 1, 0); m.bend = uint8_t(whole(l, 0, 96, 2)); m.mpeBend = uint8_t(whole(l, 0, 96, 48)); m.pressure = uint8_t(whole(l, 0, VaultPressures - 1, 0)); m.touchCc = int8_t(whole(l, -1, 119, -1)); m.program = uint8_t(whole(l, 0, VaultPrograms - 1, 1)); m.pickup = whole(l, 0, 1, 0); }
  else if (word == "cc") { std::string id; l >> id; const int c = whole(l, -1, 119, -1), p = vaultParamOf(machine, id); if (p >= 0) { m.cc[size_t(p)] = -1; if (c < 0 || vaultCcFree(c)) vaultCcSet(m, machine, p, c); } }
}
std::string rest(std::istream &l) { std::string n; std::getline(l, n); if (!n.empty() && n[0] == ' ') n.erase(0, 1); return n; }
void readLine(const std::string &word, std::istream &l, VaultState &s) {
  const int m = s.patch.machine;
  if (word == "machine") { const int k = vaultMachineOf(rest(l)); s.patch.machine = k; if (k >= 0) { vaultRecall(s.patch, k, 0); if (const auto &q = vaultMachine(k); q.spare) for (int p = 0; p < q.params; ++p) s.patch.v[size_t(p)] = q.param[p].def; vaultCcDefaults(s.midi, k); } }
  else if (m < 0) return;
  else if (word == "recipe") { const int r = vaultRecipeOf(m, rest(l)); if (r >= 0) s.patch.recipe = r; }
  else if (word == "made") s.patch.made = uint32_t(whole(l, 0, 9999, 0));
  else if (word == "set") { std::string id; l >> id; const int p = vaultParamOf(m, id); if (p >= 0) s.patch.v[size_t(p)] = real(l, 0, 1, s.patch.v[size_t(p)]); }
  else if (word == "cable") { std::string id; l >> id; const int p = vaultParamOf(m, id); if (p >= 0 && vaultMachine(m).param[p].control == VcJack) { const auto &q = vaultMachine(m).param[p]; s.patch.v[size_t(p)] = vaultAt(q, whole(l, 0, q.steps - 1, 0)); } }
  else if (word == "state") { uint32_t n; s.seed = l >> n ? n : 1; s.level = real(l, 0, 1, .8f); s.root = whole(l, 0, 11, 0); s.scale = whole(l, -1, 127, -1); s.tempo = whole(l, 20, 300, 100); s.playing = whole(l, 0, 1, 0); }
  else if (word == "seq") { auto &q = s.seq; q.on = whole(l, 0, 1, 0); q.want = uint8_t(whole(l, 0, 255, 0)); q.scope = uint8_t(whole(l, 0, 255, 0)); q.scale = uint8_t(whole(l, 0, 255, 1)); q.root = uint8_t(whole(l, 0, 11, 0)); vaultSeqCheck(q, m); }
  else if (word == "seqline") { const auto n = rest(l); for (int k = 0; k < vaultSeqLines(); ++k) if (n == vaultSeqLineName(k) && vaultSeqLineScope(k) == s.seq.scope) s.seq.line = uint8_t(k); }
  else if (word == "seqrhythm") { const auto n = rest(l); for (int k = 0; k < vaultSeqRhythms(); ++k) if (n == vaultSeqRhythmName(k)) s.seq.rhythm = uint8_t(k); }
  else if (word == "seqharmony") { const auto n = rest(l); for (int k = 0; k < vaultSeqHarmonies(); ++k) if (n == vaultSeqHarmonyName(k)) s.seq.harmony = uint8_t(k); }
  else if (word == "seqswell") s.seq.swell = uint8_t(whole(l, 0, 1, 0));
  else if (word == "seqpitch" || word == "seqsteps" || word == "seqmotion") {
    auto &q = s.seq; auto b = [&](uint8_t &v) { v = uint8_t(whole(l, 0, 255, v)); }; uint32_t z; if (word == "seqpitch") { b(q.change); q.octave = int8_t(whole(l, -3, 3, 0)); for (auto *v : {&q.range, &q.how, &q.pitchVary, &q.pitchEvery}) b(*v); if (l >> z) q.pitchSeed = z; }
    else if (word == "seqsteps") { for (auto *v : {&q.length, &q.clock, &q.density, &q.swing, &q.gate, &q.accent, &q.rhythmVary, &q.rhythmEvery}) b(*v); if (l >> z) q.rhythmSeed = z; } else { for (auto *v : {&q.motion, &q.targets, &q.depth, &q.pace, &q.smooth, &q.modVary, &q.modEvery}) b(*v); if (l >> z) q.modSeed = z; } vaultSeqCheck(q, m);
  }
  else if (word == "stick") s.patch.stickTurn = real(l, -1, 1, 0);
  else if (word == "hold" && s.patch.stick.size() < size_t(VaultStickMost)) { std::string id; l >> id; VaultStick t; t.param = vaultParamOf(m, id); t.base = real(l, -2, 3, .5f); t.depth = real(l, -1, 1, 0); t.last = real(l, 0, 1, .5f); if (t.param >= 0) s.patch.stick.push_back(t); }
  else if (word == "octave") s.octave = whole(l, -VaultOctaves, VaultOctaves, 0);
  else if (word == "lifeblood") { s.lifeblood = whole(l, 0, 1, 0); s.bypass = whole(l, 0, 1, 0); }
  else if (word == "network") { std::string t; l >> t; LifebloodState n; if (lifebloodStateFromText(t, n)) s.network = std::make_shared<const LifebloodState>(std::move(n)); }
  else if (word == "mix") { s.pan = real(l, -1, 1, 0); s.delaySend = real(l, 0, 1, 0); s.reverbSend = real(l, 0, 1, 0); }
  else if (word == "reverb") { VaultReverb b; for (int f : {VrLevel, VrDecay, VrPredelay, VrWidth, VrLow, VrHigh}) vaultReverbField(s.reverb, f) = whole(l, 0, 100, vaultReverbField(b, f)); }
  else if (word == "reverbmix") s.reverb.mix = whole(l, 0, 100, 50);
  else if (word == "echo") { VaultDelay b; for (int f = 0; f < VaultDelayFields; ++f) vaultDelayField(s.delay, f) = whole(l, 0, 100, vaultDelayField(b, f)); }
}
bool put(const std::string &path, const std::string &text) {   // whole or not at all
  const auto temp = path + ".next"; bool ok; { std::ofstream f(temp, std::ios::trunc | std::ios::binary); f << text; f.flush(); ok = bool(f); }
  std::error_code ec; if (ok) { std::filesystem::rename(temp, path, ec); ok = !ec; } if (!ok) std::filesystem::remove(temp, ec); return ok;
}
} // namespace

std::string vaultSessionPath(const std::string &root, int slot) { char b[32]; std::snprintf(b, sizeof b, "slot-%02d.vault", slot + 1); return (std::filesystem::path(root) / b).string(); }
bool saveVault(const VaultState &s, const std::string &root, int slot, std::string &error) {
  if (slot < 0 || slot >= VaultSessionSlots) { error = "INVALID SESSION SLOT"; return false; } if (s.patch.machine < 0) { error = "NO SYNTHESIZER YET"; return false; }
  std::error_code ec; std::filesystem::create_directories(root, ec); if (ec) { error = "CANNOT CREATE SESSION FOLDER"; return false; }
  std::ostringstream f; f << Magic << '\n' << speakerSettingsLine(s.speakers) << '\n'; writeSounds(f, s); write(f, s); writeMidi(f, s.midi, s.patch.machine);
  for (int k = 0; k < VaultSnapshots; ++k) if (s.snap[size_t(k)]) { f << "snapshot " << k << '\n'; write(f, *s.snap[size_t(k)]); f << "done\n"; } f << "end\n";
  if (!put(vaultSessionPath(root, slot), f.str())) { error = "SAVE FAILED"; return false; } return true;
}
bool loadVault(VaultState &s, const std::string &root, int slot, std::string &error) {
  if (slot < 0 || slot >= VaultSessionSlots) { error = "INVALID SESSION SLOT"; return false; } std::ifstream f(vaultSessionPath(root, slot)); if (!f) { error = "EMPTY SESSION SLOT"; return false; }
  std::string line; if (!std::getline(f, line) || line != Magic) { error = "DAMAGED SESSION"; return false; } VaultState r; std::shared_ptr<VaultState> shot; int at = -1; bool ended = false; std::map<uint64_t, std::shared_ptr<const VaultSound>> taken;
  while (std::getline(f, line)) {
    std::istringstream l(line); std::string word; l >> word; if (word == "end") { ended = true; break; }
    if (word == "speakers" && !shot) speakerSettingsParse(rest(l), r.speakers);
    else if (word == "taken") { if (auto x = readSound(l)) taken[x->key] = x; }
    else if (word == "mine") { int k = -1; uint64_t key = 0; if (l >> k >> key && k >= 0 && k < VaultSounds) if (const auto x = taken.find(key); x != taken.end()) (shot ? *shot : r).patch.sound[size_t(k)] = x->second; }
    else if (word == "snapshot") { shot = std::make_shared<VaultState>(); at = whole(l, 0, 999, 999); }
    else if (word == "done") { if (shot && shot->patch.machine >= 0 && at >= 0 && at < VaultSnapshots) r.snap[size_t(at)] = shot; shot.reset(); }
    else if (shot) readLine(word, l, *shot);
    else if (word == "midi" || word == "cc") readMidi(word, l, r.midi, r.patch.machine);
    else readLine(word, l, r);
  }
  if (!ended) { error = "DAMAGED SESSION"; return false; } if (r.patch.machine < 0) { error = "SYNTHESIZER NOT IN THIS VAULT"; return false; }
  vaultTake(s, r); s.midi = r.midi; s.snap = r.snap; s.speakers = r.speakers; s.playing = false; s.activeSnap = -1; s.at = 0; s.shelf = s.patch.machine; ++s.revision; return true;
}
static std::string networkPath(const std::string &root, int slot) { return std::filesystem::path(vaultSessionPath(root, slot)).replace_extension(".lifeblood").string(); }
bool saveVaultNetwork(const LifebloodSession &n, const std::string &root, int slot, std::string &error) { std::error_code ec; std::filesystem::create_directories(root, ec); return saveLifeblood(n, networkPath(root, slot), error); }
bool loadVaultNetwork(LifebloodSession &n, const std::string &root, int slot, std::string &error) {
  LifebloodSession r; std::error_code ec; const auto path = networkPath(root, slot); if (std::filesystem::exists(path, ec) && !loadLifeblood(r, path, error)) return false;
  if (r.network.inputs) { uint32_t seed = r.seed; lifebloodSetInputs(r.network, 0, 0xffff, seed); r.seed = seed; } n = std::move(r); return true;
}
std::array<uint8_t, VaultSessionSlots> scanVault(const std::string &root) { std::array<uint8_t, VaultSessionSlots> o{}; std::error_code ec; for (int k = 0; k < VaultSessionSlots; ++k) o[size_t(k)] = std::filesystem::exists(vaultSessionPath(root, k), ec); return o; }

// The MIDI setups kept: one for every machine, each under its name.
bool saveVaultMidi(const VaultMidi &m, int machine, const std::string &path) {
  std::ostringstream o; o << MidiMagic << '\n'; { std::ifstream f(path); std::string line; bool other = false; if (f && std::getline(f, line) && line == MidiMagic) while (std::getline(f, line)) { if (line.rfind("machine ", 0) == 0) other = vaultMachineOf(line.substr(8)) != machine; if (other && line != "end") o << line << '\n'; } }
  o << "machine " << vaultMachineName(machine) << '\n'; writeMidi(o, m, machine); o << "end\n"; return put(path, o.str());
}
bool loadVaultMidi(VaultMidi &m, int machine, const std::string &path) {
  std::ifstream f(path); std::string line; if (!f || !std::getline(f, line) || line != MidiMagic) return false; VaultMidi r; vaultCcDefaults(r, machine); bool mine = false, found = false, ended = false;
  while (std::getline(f, line)) { if (line == "end") { ended = true; break; } std::istringstream l(line); std::string word; l >> word; if (word == "machine") { mine = vaultMachineOf(rest(l)) == machine; found |= mine; } else if (mine) readMidi(word, l, r, machine); }
  if (found && ended) m = r; return found && ended;
}
} // namespace amalthea
