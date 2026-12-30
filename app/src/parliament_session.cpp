// PARLIAMENT's sessions (docs/PARLIAMENT.md): a folder a slot, parliament-session-slots/slot-NN/, holding
// parliament.txt (the seats, the session settings, the SNAPSHOTS' PARLIAMENT parts) and each appliance's own session
// as that appliance writes it (GRANOLA, DRUMATIC and ARSONIST in their own folders, the TRACKER's bank file, and
// LIFEBLOOD's network). Each appliance's session keeps its own snapshots, so a PARLIAMENT snapshot comes back whole.
#include "parliament.hpp"
#include "arsonist.hpp"
#include "attic.hpp"
#include "core.hpp"
#include "drumatic.hpp"
#include "lifeblood.hpp"
#include "plexus.hpp"
#include "universe.hpp"
#include "vault.hpp"
#include "fireflies.hpp"
#include "sessions.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
namespace amalthea {
namespace {
const char *Magic = "AMALTHEA-PARLIAMENT 1";
void writeFx(std::ostream &o, const GranolaFx &x) {
  for (int v : {x.delayTime, x.delayFeedback, x.delayTone, x.delayLevel, x.reverbDecay, x.reverbPredelay, x.reverbWidth, x.reverbLow, x.reverbHigh, x.reverbLevel,
                x.compThreshold, x.compRatio, x.compAttack, x.compRelease}) o << ' ' << v;
}
void readFx(std::istream &l, GranolaFx &x) {
  for (int *v : {&x.delayTime, &x.delayFeedback, &x.delayTone, &x.delayLevel, &x.reverbDecay, &x.reverbPredelay, &x.reverbWidth, &x.reverbLow, &x.reverbHigh, &x.reverbLevel,
                 &x.compThreshold, &x.compRatio, &x.compAttack, &x.compRelease}) { int n = *v;if (l >> n) *v = std::clamp(n, 0, 100); }
  x.compOn = true;x.compMakeup = 0;   // (before build 274: always on; since, a line of its own after this one says)
}
void writeComp(std::ostream &o, const GranolaFx &x) { o << ' ' << int(x.compOn) << ' ' << x.compMakeup; }
void readComp(std::istream &l, GranolaFx &x) { int on = 0, makeup = 0;if (l >> on >> makeup) { x.compOn = on == 1;x.compMakeup = std::clamp(makeup, 0, 100); } }
// The seats' OUTs (build 189): a line of their own, so older builds pass it over.
// (PARLIAMENT's eight, of a snapshot or of the state)
template <class Seats> void writeOuts(std::ostream &o, const Seats &seats) { for (int k = 0; k < ParliamentSeats; ++k) o << ' ' << int(seats[size_t(k)].out); }
template <class Seats> void readOuts(std::istream &l, Seats &seats) {
  for (int k = 0; k < ParliamentSeats; ++k) { auto &s = seats[size_t(k)];int v = 0; if (!(l >> v)) break; s.out = uint8_t(std::clamp(v, 0, TrackOutValues - 1)); }
}
template <class Seats> void writeSeats(std::ostream &o, const Seats &seats) {
  for (int k = 0; k < ParliamentSeats; ++k) { const auto &s = seats[size_t(k)];o << ' ' << s.kind << ' ' << s.index << ' ' << int(s.mute) << ' ' << int(s.solo) << ' ' << int(std::lround(s.level * 100)); }
}
template <class Seats> bool readSeats(std::istream &l, Seats &seats) {
  for (int k = 0; k < ParliamentSeats; ++k) {
    auto &s = seats[size_t(k)];
    int kind = 0, index = -1, mute = 0, solo = 0, level = 80;
    if (!(l >> kind >> index >> mute >> solo >> level)) return false;
    s = ParliamentSeat{};
    if (kind > PkEmpty && kind < ParliamentKinds && index >= 0 && index < parliamentCapacity(kind)) { s.kind = kind;s.index = index; }
    s.mute = s.solo = false;(void)mute;(void)solo;   // (older files: MUTE/SOLO no longer exists)
    s.level = std::clamp(level, 0, 100) * .01f;
  }
  // one track of an appliance in one seat only
  for (int a = 0; a < ParliamentSeats; ++a) for (int b = a + 1; b < ParliamentSeats; ++b)
    if (seats[size_t(b)].kind != PkEmpty && seats[size_t(b)].kind == seats[size_t(a)].kind && seats[size_t(b)].index == seats[size_t(a)].index) seats[size_t(b)] = ParliamentSeat{};
  return true;
}
std::string file(const std::string &dir, const char *name) { return (std::filesystem::path(dir) / name).string(); }
} // namespace

std::string parliamentSessionDir(const std::string &root, int slot) {
  char b[16];std::snprintf(b, sizeof b, "slot-%02d", slot + 1);
  return (std::filesystem::path(root) / b).string();
}

std::array<uint8_t, ParliamentSessionSlots> scanParliament(const std::string &root) {
  std::array<uint8_t, ParliamentSessionSlots> state{};
  for (int k = 0; k < ParliamentSessionSlots; ++k) {
    std::ifstream in(file(parliamentSessionDir(root, k), "parliament.txt"));
    if (!in) continue;
    std::string line;
    state[size_t(k)] = std::getline(in, line) && line == Magic ? 1 : 2;
  }
  return state;
}

bool saveParliament(const Editor &e, const std::string &root, int slot, std::string &error) {
  if (!e.parliament || slot < 0 || slot >= ParliamentSessionSlots) { error = "INVALID SESSION SLOT";return false; }
  const auto &p = *e.parliament;
  const auto dir = parliamentSessionDir(root, slot);
  std::error_code ec;std::filesystem::create_directories(dir, ec);
  if (ec) { error = "CANNOT CREATE SESSION FOLDER";return false; }
  // the appliances first (parliament.txt last: a session is whole once it is there)
  static const LifebloodSession none{};
  if (p.granola && !saveGranola(*p.granola, none, file(dir, "granola"), 0, error)) return false;
  if (p.drumatic && !saveDrumatic(*p.drumatic, none, file(dir, "drumatic"), 0, error)) return false;
  if (p.arsonist && !saveArsonist(*p.arsonist, file(dir, "arsonist"), 0, error)) return false;
  for (size_t t = 0; t < p.attic.size(); ++t)   // the ATTICs: attic/slot-0N.attic, each with its snapshots
    if (p.attic[t] && !p.attic[t]->patch.chain.empty() && !saveAttic(*p.attic[t], file(dir, "attic"), int(t), error)) return false;
  for (int t = 0; t < FirefliesRackTracks; ++t)   // the FIREFLIES seated: fireflies/slot-0N.fireflies, each with its snapshots
    if (p.fireflies[size_t(t)] && p.seatOf(PkFireflies, t) >= 0) { if (!saveFireflies(*p.fireflies[size_t(t)], file(dir, "fireflies"), t, error)) return false; }
    else std::filesystem::remove(firefliesSessionPath(file(dir, "fireflies"), t), ec);
  for (int t = 0; t < VaultRackTracks; ++t)   // the VAULTs seated: vault/slot-0N.vault, each with its snapshots and its MIDI
    if (p.vault[size_t(t)] && p.vault[size_t(t)]->patch.machine >= 0) { if (!saveVault(*p.vault[size_t(t)], file(dir, "vault"), t, error)) return false; }
    else std::filesystem::remove(vaultSessionPath(file(dir, "vault"), t), ec);
  for (int t = 0; t < UniRackTracks; ++t)   // the UNIVERSEs seated: universe/slot-0N.universe, each with its snapshots
    if (p.universe[size_t(t)] && !p.universe[size_t(t)]->patch.mod.empty()) { if (!saveUniverse(*p.universe[size_t(t)], file(dir, "universe"), t, error)) return false; }
    else std::filesystem::remove(universeSessionPath(file(dir, "universe"), t), ec);
  for (int t = 0; t < PlexusRackTracks; ++t)   // the PLEXUSes seated: plexus/slot-0N, each with its loops
    if (p.plexus[size_t(t)] && p.seatOf(PkPlexus, t) >= 0) { if (!savePlexus(*p.plexus[size_t(t)], file(dir, "plexus"), t, error)) return false; }
    else std::filesystem::remove_all(plexusSessionPath(file(dir, "plexus"), t), ec);
  if (!SessionBank(file(dir, "tracker.amalthea")).save(0, e, error)) return false;
  if (e.parliamentLifeblood && !saveLifeblood(*e.parliamentLifeblood, file(dir, "lifeblood.amalthea"), error)) return false;
  for (int k = 0; k < ParliamentSnapshots; ++k) {
    const auto path = file(dir, ("lifeblood-snapshot-" + std::to_string(k + 1) + ".amalthea").c_str());
    if (p.stored[size_t(k)] && p.snapshots[size_t(k)].network) {
      LifebloodSession s;lifebloodApply(s, *p.snapshots[size_t(k)].network);
      if (!saveLifeblood(s, path, error)) return false;
    } else std::filesystem::remove(path, ec);
  }
  const auto path = file(dir, "parliament.txt"), next = path + ".next";
  {
    std::ofstream o(next, std::ios::trunc);
    o << Magic << '\n';
    o << "session " << p.tempo << ' ' << p.root << ' ' << p.scale << ' ' << int(p.lifeblood) << '\n';
    o << "fx";writeFx(o, p.fx);o << '\n';
    o << "comp";writeComp(o, p.fx);o << '\n';   // the COMPRESSOR's ON / OFF and MAKEUP (build 274)
    o << "seats";writeSeats(o, p.seat);o << '\n';
    o << "outs";writeOuts(o, p.seat);o << '\n';
    o << speakerSettingsLine(p.speakers) << '\n';   // SPEAKERS (build 189)
    for (int k = 0; k < ParliamentSnapshots; ++k) {
      if (!p.stored[size_t(k)]) continue;
      const auto &n = p.snapshots[size_t(k)];
      o << "snapshot " << k << ' ' << n.tempo << ' ' << n.root << ' ' << n.scale << ' ' << int(n.lifeblood);writeFx(o, n.fx);writeSeats(o, n.seat);o << '\n';
      o << "snapcomp " << k;writeComp(o, n.fx);o << '\n';
      o << "snapouts " << k;writeOuts(o, n.seat);o << '\n';
    }
    o << "end\n";
    o.flush();
    if (!o) { error = "SAVE FAILED";return false; }
  }
  std::filesystem::rename(next, path, ec);
  if (ec) { error = "SAVE FAILED";return false; }
  return true;
}

bool loadParliament(Editor &e, const std::string &root, int slot, std::string &error) {
  if (!e.parliament || slot < 0 || slot >= ParliamentSessionSlots) { error = "INVALID SESSION SLOT";return false; }
  auto &p = *e.parliament;
  const auto dir = parliamentSessionDir(root, slot);
  std::ifstream in(file(dir, "parliament.txt"));
  if (!in) { error = "EMPTY SESSION SLOT";return false; }
  std::string line;
  if (!std::getline(in, line) || line != Magic) { error = "DAMAGED SESSION";return false; }
  ParliamentState r;bool ended = false, seats = false;
  while (std::getline(in, line)) {
    std::istringstream l(line);std::string word;l >> word;
    if (word == "end") { ended = true;break; }
    if (word == "session") {
      int lb = 0;l >> r.tempo >> r.root >> r.scale >> lb;r.lifeblood = lb;
      r.tempo = std::clamp(r.tempo, ParliamentTempoMin, ParliamentTempoMax);r.root = ((r.root % 12) + 12) % 12;r.scale = std::clamp(r.scale, 0, Scales - 1);
    } else if (word == "fx") readFx(l, r.fx);
    else if (word == "comp") readComp(l, r.fx);
    else if (word == "snapcomp") { int k = -1;l >> k;if (k >= 0 && k < ParliamentSnapshots) readComp(l, r.snapshots[size_t(k)].fx); }
    else if (word == "seats") seats = readSeats(l, r.seat);
    else if (word == "outs") readOuts(l, r.seat);
    else if (word == "speakers") { std::string rest;std::getline(l, rest);speakerSettingsParse(rest, r.speakers); }
    else if (word == "snapouts") { int k = -1;l >> k;if (k >= 0 && k < ParliamentSnapshots) readOuts(l, r.snapshots[size_t(k)].seat); }
    else if (word == "snapshot") {
      int k = -1, lb = 0;l >> k;
      if (k < 0 || k >= ParliamentSnapshots) continue;
      auto &n = r.snapshots[size_t(k)];
      l >> n.tempo >> n.root >> n.scale >> lb;n.lifeblood = lb;
      n.tempo = std::clamp(n.tempo, ParliamentTempoMin, ParliamentTempoMax);n.root = ((n.root % 12) + 12) % 12;n.scale = std::clamp(n.scale, 0, Scales - 1);
      readFx(l, n.fx);
      if (readSeats(l, n.seat)) r.stored[size_t(k)] = true;
    }
  }
  if (!ended || !seats) { error = "DAMAGED SESSION";return false; }
  // the appliances, each by its own loader (each into the state PARLIAMENT already hosts: its identity stays)
  auto ok = [&](const char *name) { return std::filesystem::exists(file(dir, name)); };
  LifebloodSession unused;
  if (ok("granola") && !loadGranola(*p.granola, unused, file(dir, "granola"), 0, error)) return false;
  if (ok("drumatic") && !loadDrumatic(*p.drumatic, unused, file(dir, "drumatic"), 0, error)) return false;
  if (ok("arsonist")) {
    ArsonistState loaded;
    if (!loadArsonist(loaded, file(dir, "arsonist"), 0, error)) return false;
    auto &a = *p.arsonist;
    loaded.sessionSlot = a.sessionSlot;loaded.sessionState = a.sessionState;loaded.born = a.born;loaded.packsMissing = a.packsMissing;loaded.missing = a.missing;
    loaded.playing = false;loaded.revision = a.revision + 1;loaded.cue = a.cue + 1;loaded.cueSection = 0;
    a = loaded;
  }
  for (size_t t = 0; t < p.attic.size(); ++t) {   // each ATTIC into the one hosted (its identity and CPU share stay)
    auto &a = p.attic[t];
    if (!a) continue;
    AtticState loaded;std::string why;
    if (!loadAttic(loaded, file(dir, "attic"), int(t), why)) loaded = AtticState{};   // (none saved: an empty ATTIC)
    loaded.born = a->born;loaded.budget = a->budget;loaded.revision = a->revision + 1;loaded.morphSerial = a->morphSerial;
    loaded.playing = false;loaded.selected = std::clamp(loaded.selected, 0, std::max(0, int(loaded.patch.chain.size()) - 1));
    *a = loaded;
  }
  for (int t = 0; t < UniRackTracks; ++t)
    if (auto &a = p.universe[size_t(t)]) { std::string why;const auto path = file(dir, "universe");if (!loadUniverse(*a, path, t, why)) { a->patch = UniPatch{};a->snap = {};a->playing = false;++a->revision; } }
  for (int t = 0; t < FirefliesRackTracks; ++t)
    if (auto &a = p.fireflies[size_t(t)]) { std::string why;if (!loadFireflies(*a, file(dir, "fireflies"), t, why)) { a->snap = {};a->playing = false;++a->revision; } }
  for (int t = 0; t < VaultRackTracks; ++t)
    if (auto &a = p.vault[size_t(t)]) { std::string why;if (!loadVault(*a, file(dir, "vault"), t, why)) { const uint64_t born = a->born, rev = a->revision;*a = VaultState{};a->born = born;a->revision = rev + 1; } }
  for (int t = 0; t < PlexusRackTracks; ++t)
    if (auto &a = p.plexus[size_t(t)]) { std::string why;plexusBlank(*a, 1);loadPlexus(*a, file(dir, "plexus"), t, why); }
  {
    SessionBank bank(file(dir, "tracker.amalthea"));
    if (std::filesystem::exists(bank.path(0)) && !bank.load(0, e, error)) return false;
  }
  if (e.parliamentLifeblood && ok("lifeblood.amalthea")) {
    LifebloodSession net;
    if (!loadLifeblood(net, file(dir, "lifeblood.amalthea"), error)) return false;
    if (net.network.inputs != ParliamentSeats) { uint32_t seed = net.seed;lifebloodSetInputs(net.network, ParliamentSeats, 0xff, seed);net.seed = seed; }
    *e.parliamentLifeblood = net;
    e.parliamentLifeblood->network.generation = ++e.lbGeneration;
  }
  for (int k = 0; k < ParliamentSnapshots; ++k) {
    const auto name = "lifeblood-snapshot-" + std::to_string(k + 1) + ".amalthea";
    LifebloodSession s;std::string why;
    if (r.stored[size_t(k)] && ok(name.c_str()) && loadLifeblood(s, file(dir, name.c_str()), why)) r.snapshots[size_t(k)].network = std::make_shared<const LifebloodState>(lifebloodState(s));
  }
  // what the session holds replaces the work; the cursors, the banks' views and the transport stay
  for (int k = 0; k < ParliamentSeats; ++k) {
    const auto &now = p.seat[size_t(k)];auto &to = r.seat[size_t(k)];
    to.playing = to.kind != PkEmpty && to.kind == now.kind && to.index == now.index && now.playing;   // loading never starts a seat
  }
  p.seat = r.seat;p.tempo = r.tempo;p.root = r.root;p.scale = r.scale;p.fx = r.fx;p.lifeblood = r.lifeblood;p.speakers = r.speakers;
  p.snapshots = r.snapshots;p.stored = r.stored;p.activeSnapshot = -1;
  p.focus = -1;p.choosing = p.emptyAsk = false;
  ++p.revision;++p.granola->revision;++p.drumatic->revision;++e.revision;
  return true;
}
} // namespace amalthea
