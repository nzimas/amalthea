// ORCHESTRA's sessions (docs/ORCHESTRA.md): AMALTHEA/ORCHESTRA/SESSIONS/slot-NN on the SD card, beside the loops they
// name (LOOPS), so a card carries both from one machine to another. orchestra.txt holds the loops' descriptions, the
// seats, the settings and the SNAPSHOTS; LIFEBLOOD's networks are files of their own, as in PARLIAMENT.
#include "orchestra.hpp"
#include "orchestra_loops.hpp"
#include "core.hpp"
#include "lifeblood.hpp"
#include "sessions.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <fcntl.h>
#include <unistd.h>
namespace amalthea {
namespace fs = std::filesystem;
namespace {
const char *Magic = "AMALTHEA-ORCHESTRA 1";
std::string sessionDir(const std::string &card, int slot) { char b[16];std::snprintf(b, sizeof b, "slot-%02d", slot + 1);return (fs::path(orchestraFolder(card)) / "SESSIONS" / b).string(); }
std::string file(const std::string &dir, const std::string &name) { return (fs::path(dir) / name).string(); }
std::string networkName(int k) { return "lifeblood-snapshot-" + std::to_string(k + 1) + ".amalthea"; }
void writeFx(std::ostream &o, const GranolaFx &x) {
  for (int v : {x.delayTime, x.delayFeedback, x.delayTone, x.delayLevel, x.reverbDecay, x.reverbPredelay, x.reverbWidth, x.reverbLow, x.reverbHigh, x.reverbLevel, x.compThreshold, x.compRatio, x.compAttack, x.compRelease, int(x.compOn), x.compMakeup}) o << ' ' << v;
}
void readFx(std::istream &l, GranolaFx &x) {
  for (int *v : {&x.delayTime, &x.delayFeedback, &x.delayTone, &x.delayLevel, &x.reverbDecay, &x.reverbPredelay, &x.reverbWidth, &x.reverbLow, &x.reverbHigh, &x.reverbLevel, &x.compThreshold, &x.compRatio, &x.compAttack, &x.compRelease}) { int n = *v;if (l >> n) *v = std::clamp(n, 0, 100); }
  int on = 0, makeup = 0;if (l >> on >> makeup) { x.compOn = on == 1;x.compMakeup = std::clamp(makeup, 0, 100); } else { x.compOn = true;x.compMakeup = 0; }   // (before build 274: always on)
}
int hundredths(float v) { return int(std::lround(v * 100)); }
void writeSeat(std::ostream &o, const OrchestraSeat &q) {
  o << ' ' << q.loop << ' ' << int(q.playing) << ' ' << hundredths(q.level) << ' ' << hundredths(q.pan) << ' ' << hundredths(q.delay) << ' ' << hundredths(q.reverb) << ' ' << int(q.out);
  const auto &p = q.play;   // (since build 255; a session without them plays its loops straight)
  o << " play " << int(p.direction) << ' ' << int(p.speed) << ' ' << int(p.stretch) << ' ' << int(p.fadeIn) << ' ' << int(p.fadeOut) << ' ' << int(p.wander) << ' ' << int(p.copies) << ' ' << int(p.glitch) << ' ' << int(p.intensity) << ' ' << int(p.complexity) << ' ' << p.seed;
  for (auto &m : p.w) for (uint8_t v : m) o << ' ' << int(v);
  for (auto &m : p.c) for (uint8_t v : m) o << ' ' << int(v);
  if (p.fit) o << " fit";
}
bool readSeat(std::istream &l, OrchestraSeat &q) {
  int playing = 0, level = 80, pan = 0, delay = 0, reverb = 0, out = 0;
  if (!(l >> q.loop >> playing >> level >> pan >> delay >> reverb >> out)) return false;
  q.playing = playing && q.loop;q.level = std::clamp(level, 0, 100) * .01f;q.pan = std::clamp(pan, -100, 100) * .01f;
  q.delay = std::clamp(delay, 0, 100) * .01f;q.reverb = std::clamp(reverb, 0, 100) * .01f;q.out = uint8_t(std::clamp(out, 0, TrackOutValues - 1));
  std::string word;
  if (l >> word && word == "play") {
    OrchestraPlay p;int x[10] = {};bool ok = true;for (int &v : x) ok = ok && l >> v;
    ok = ok && l >> p.seed;
    auto get = [&](uint8_t &v) { int n = 0;if ((ok = ok && l >> n)) v = uint8_t(std::clamp(n, 0, 255)); };
    for (auto &m : p.w) for (auto &v : m) get(v);
    for (auto &m : p.c) for (auto &v : m) get(v);
    if (ok) {
      uint8_t *to[] = {&p.direction, &p.speed, nullptr, &p.fadeIn, &p.fadeOut, &p.wander, &p.copies, nullptr, &p.intensity, &p.complexity};
      for (int k = 0; k < 10; ++k) if (to[k]) *to[k] = uint8_t(std::clamp(x[k], 0, 255));
      p.stretch = x[2] != 0;p.glitch = x[7] != 0;p.fit = l >> word && word == "fit";orchestraPlayCheck(p);q.play = p;
    }
  }
  return true;
}
void readKey(std::istream &l, int &tempo, int &root, int &scale, int &clarity, bool &lifeblood) {
  int lb = 0;l >> tempo >> root >> scale >> clarity >> lb;lifeblood = lb;
  tempo = std::clamp(tempo, ParliamentTempoMin, ParliamentTempoMax);root = ((root % 12) + 12) % 12;scale = std::clamp(scale, 0, Scales - 1);clarity = std::clamp(clarity, 0, 100);
}
} // namespace

std::array<uint8_t, OrchestraSessionSlots> scanOrchestra(const std::string &card) {
  std::array<uint8_t, OrchestraSessionSlots> state{};
  if (!card.empty()) for (int k = 0; k < OrchestraSessionSlots; ++k) {
    std::ifstream in(file(sessionDir(card, k), "orchestra.txt"));std::string line;
    if (in) state[size_t(k)] = std::getline(in, line) && line == Magic ? 1 : 2;
  }
  return state;
}

bool saveOrchestra(const Editor &e, const std::string &card, int slot, std::string &error) {
  if (!e.orchestra || slot < 0 || slot >= OrchestraSessionSlots) { error = "INVALID SESSION SLOT";return false; }
  if (card.empty()) { error = "NO SD CARD";return false; }
  const auto &s = *e.orchestra;
  std::set<uint64_t> named;
  for (auto &q : s.seat) if (q.loop) named.insert(q.loop);
  for (int k = 0; k < OrchestraSnapshots; ++k) if (s.stored[size_t(k)]) for (auto &q : s.snapshots[size_t(k)].seat) if (q.loop) named.insert(q.loop);
  for (uint64_t id : named) { auto l = s.library.find(id);if (l == s.library.end() || !l->second.onCard) { error = "LOOPS NOT ON THE CARD";return false; } }
  const auto dir = sessionDir(card, slot);std::error_code ec;fs::create_directories(dir, ec);
  if (ec) { error = "CANNOT CREATE SESSION FOLDER";return false; }
  if (e.orchestraLifeblood && !saveLifeblood(*e.orchestraLifeblood, file(dir, "lifeblood.amalthea"), error)) return false;
  for (int k = 0; k < OrchestraSnapshots; ++k) {
    const auto path = file(dir, networkName(k));
    if (s.stored[size_t(k)] && s.snapshots[size_t(k)].network) { LifebloodSession n;lifebloodApply(n, *s.snapshots[size_t(k)].network);if (!saveLifeblood(n, path, error)) return false; }
    else fs::remove(path, ec);
  }
  const auto path = file(dir, "orchestra.txt"), next = path + ".next";
  {
    std::ofstream o(next, std::ios::trunc);
    o << Magic << '\n' << "session " << s.tempo << ' ' << s.root << ' ' << s.scale << ' ' << s.clarity << ' ' << int(s.lifeblood) << '\n' << "bars " << s.bars << '\n' << "fx";
    writeFx(o, s.fx);o << '\n' << speakerSettingsLine(s.speakers) << '\n';
    for (uint64_t id : named) {
      const auto &l = s.library.at(id);
      o << "loop " << id << ' ' << l.bars << ' ' << l.tempo << ' ' << l.kind << ' ' << l.frames << ' ' << l.tail << ' ' << l.gain << ' ' << l.low << ' ' << l.mid << ' ' << l.all << ' ';
      for (uint8_t w : l.wave) { char b[3];std::snprintf(b, sizeof b, "%02x", w);o << b; }
      o << ' ' << l.name << '\n';
      if (l.steps != 16) o << "steps " << id << ' ' << l.steps << '\n';
    }
    for (auto &q : s.seat) { o << "seat";writeSeat(o, q);o << '\n'; }
    for (int k = 0; k < OrchestraSnapshots; ++k) {
      if (!s.stored[size_t(k)]) continue;
      const auto &n = s.snapshots[size_t(k)];
      o << "snapshot " << k << ' ' << n.tempo << ' ' << n.root << ' ' << n.scale << ' ' << n.clarity << ' ' << int(n.lifeblood) << '\n' << "snapfx " << k;writeFx(o, n.fx);o << '\n';
      for (auto &q : n.seat) { o << "snapseat " << k;writeSeat(o, q);o << '\n'; }
    }
    o << "end\n";o.flush();
    if (!o) { error = "SAVE FAILED";return false; }
  }
  { const int fd = ::open(next.c_str(), O_RDONLY | O_CLOEXEC);if (fd >= 0) { fsync(fd);::close(fd); } }
  fs::rename(next, path, ec);
  if (ec) { error = "SAVE FAILED";return false; }
  return true;
}

bool loadOrchestra(Editor &e, const std::string &card, int slot, std::string &error) {
  if (!e.orchestra || slot < 0 || slot >= OrchestraSessionSlots) { error = "INVALID SESSION SLOT";return false; }
  const auto dir = sessionDir(card, slot);
  std::ifstream in(file(dir, "orchestra.txt"));std::string line;
  if (!in) { error = "EMPTY SESSION SLOT";return false; }
  if (!std::getline(in, line) || line != Magic) { error = "DAMAGED SESSION";return false; }
  OrchestraState r;r.seat.clear();bool ended = false;
  while (std::getline(in, line)) {
    std::istringstream l(line);std::string word;l >> word;
    if (word == "end") { ended = true;break; }
    if (word == "session") readKey(l, r.tempo, r.root, r.scale, r.clarity, r.lifeblood);
    else if (word == "bars") l >> r.bars;
    else if (word == "fx") readFx(l, r.fx);
    else if (word == "speakers") { std::string rest;std::getline(l, rest);speakerSettingsParse(rest, r.speakers); }
    else if (word == "loop") {
      OrchestraLoop q;std::string wave;
      if (!(l >> q.id >> q.bars >> q.tempo >> q.kind >> q.frames >> q.tail >> q.gain >> q.low >> q.mid >> q.all >> wave) || !q.id) continue;
      std::getline(l, q.name);if (!q.name.empty() && q.name[0] == ' ') q.name.erase(0, 1);
      for (size_t k = 0; k < q.wave.size() && k * 2 + 1 < wave.size(); ++k) q.wave[k] = uint8_t(std::strtoul(wave.substr(k * 2, 2).c_str(), nullptr, 16));
      q.kind = std::clamp(q.kind, 0, ParliamentKinds - 1);q.bars = std::max(1, q.bars);
      int64_t folded = 0, start = 0;   // (a loop is kept only if its files are there, whole)
      if (q.frames > 0 && q.tail >= 0 && orchestraWavFrames(orchestraLoopPath(card, q.id, false), folded) && orchestraWavFrames(orchestraLoopPath(card, q.id, true), start) && folded == q.frames && start == q.frames + q.tail) { q.onCard = true;r.library[q.id] = q; }
    } else if (word == "steps") { uint64_t id = 0;int n = 0;if (l >> id >> n && n > 0) if (auto q = r.library.find(id); q != r.library.end()) q->second.steps = n;
    } else if (word == "seat") { OrchestraSeat q;if (readSeat(l, q) && r.seats() < OrchestraSeatsMax) r.seat.push_back(q); }
    else if (word == "snapshot" || word == "snapfx" || word == "snapseat") {
      int k = -1;l >> k;if (k < 0 || k >= OrchestraSnapshots) continue;
      auto &n = r.snapshots[size_t(k)];
      if (word == "snapshot") { readKey(l, n.tempo, n.root, n.scale, n.clarity, n.lifeblood);r.stored[size_t(k)] = true; }
      else if (word == "snapfx") readFx(l, n.fx);
      else { OrchestraSeat q;if (readSeat(l, q) && n.seat.size() < size_t(OrchestraSeatsMax)) n.seat.push_back(q); }
    }
  }
  if (!ended || r.seat.empty()) { error = "DAMAGED SESSION";return false; }
  auto whole = [&](std::vector<OrchestraSeat> &seats) { for (auto &q : seats) if (q.loop && !r.library.count(q.loop)) { q.loop = 0;q.playing = false; } };
  whole(r.seat);for (auto &q : r.seat) q.playing = false;   // (loading never starts a seat)
  for (int k = 0; k < OrchestraSnapshots; ++k) if (r.stored[size_t(k)]) { auto &n = r.snapshots[size_t(k)];whole(n.seat);if (n.seat.empty()) n.seat.resize(1); }
  LifebloodSession net;std::string why;bool network = false;
  if (e.orchestraLifeblood && fs::exists(file(dir, "lifeblood.amalthea"))) { if (!loadLifeblood(net, file(dir, "lifeblood.amalthea"), error)) return false;network = true; }
  for (int k = 0; k < OrchestraSnapshots; ++k) {
    LifebloodSession n;const auto path = file(dir, networkName(k));
    if (r.stored[size_t(k)] && fs::exists(path) && loadLifeblood(n, path, why)) r.snapshots[size_t(k)].network = std::make_shared<const LifebloodState>(lifebloodState(n));
  }
  if (network) {
    if (net.network.inputs != OrchestraLanes) { uint32_t seed = net.seed;lifebloodSetInputs(net.network, OrchestraLanes, 0xfff, seed);net.seed = seed; }
    *e.orchestraLifeblood = net;e.orchestraLifeblood->network.generation = ++e.lbGeneration;
    if (!e.orchestraLifeblood->network.live(e.lbVertex)) e.lbVertex = LifebloodOut;
  }
  // what the session holds replaces the work; the booth, the banks' views and the loops already recorded stay
  e.orchestraLeave();
  auto &s = *e.orchestra;
  for (auto &l : r.library) s.library[l.first] = l.second;
  for (auto &c : s.client) { c.on = false;c.seat = -1; }
  s.recorder = OrOff;s.recordSeat = -1;
  s.seat = r.seat;s.tempo = r.tempo;s.root = r.root;s.scale = r.scale;s.clarity = r.clarity;s.fx = r.fx;s.lifeblood = r.lifeblood;s.speakers = r.speakers;s.bars = std::max(1, r.bars);
  s.snapshots = r.snapshots;s.stored = r.stored;s.activeSnapshot = s.cuedSnapshot = -1;s.selected = 0;s.onBar = s.choosing = false;s.ask = 0;
  ++s.revision;++e.revision;orchestraSync(e);
  return true;
}

int orchestraTidy(const std::string &card, const std::vector<uint64_t> &keep) {
  if (card.empty()) return 0;
  std::error_code ec;std::set<uint64_t> named(keep.begin(), keep.end());
  const fs::path loops = fs::path(orchestraFolder(card)) / "LOOPS", sessions = fs::path(orchestraFolder(card)) / "SESSIONS";
  if (!fs::is_directory(loops, ec)) return 0;
  if (fs::exists(sessions, ec)) {
    fs::directory_iterator it(sessions, ec), end;
    if (ec) return 0;
    for (; it != end; it.increment(ec)) {
      if (ec) return 0;
      const auto path = it->path() / "orchestra.txt";
      if (!fs::exists(path, ec)) { if (ec || fs::exists(path.string() + ".next")) return 0;continue; }
      std::ifstream in(path);std::string line;bool ended = false;
      if (!in || !std::getline(in, line) || line != Magic) return 0;   // (one that cannot be read may name any of them)
      while (std::getline(in, line)) {
        if (line == "end") { ended = true;break; }
        if (line.rfind("loop ", 0) == 0) named.insert(std::strtoull(line.c_str() + 5, nullptr, 10));
      }
      if (!ended) return 0;
    }
    if (ec) return 0;
  }
  std::vector<fs::path> gone;
  fs::directory_iterator it(loops, ec), end;
  if (ec) return 0;
  for (; it != end; it.increment(ec)) {
    if (ec) return 0;
    const std::string name = it->path().filename().string();   // ORCHESTRA's own names only: 16 digits, then -start, .wav, .next
    if (name.size() < 20 || name.find_first_not_of("0123456789abcdef") != 16) continue;
    const std::string rest = name.substr(16);
    const bool speed = rest.size() >= 9 && (rest.compare(0, 2, "-s") == 0 || rest.compare(0, 2, "-r") == 0) && rest[2] >= '0' && rest[2] <= '9';   // (its loop at another SPEED)
    if (!speed && rest != ".wav" && rest != "-start.wav" && rest != ".wav.next" && rest != "-start.wav.next") continue;
    if (!named.count(std::strtoull(name.substr(0, 16).c_str(), nullptr, 16))) gone.push_back(it->path());
  }
  int n = 0;for (auto &p : gone) n += fs::remove(p, ec);
  return n;
}
} // namespace amalthea
