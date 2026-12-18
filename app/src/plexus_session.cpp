// PLEXUS's sessions (docs/PLEXUS.md): a folder a slot, slot-NN, with session.plexus (plain text, a fact a line, a word
// first; words not known are passed over) and its loops, loop-K.wav, 16-bit stereo. The loops are written first and the
// text last, whole, in place of the old one: a session is there once its text is. Loops no line names are then removed.
#include "plexus.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
namespace amalthea {
namespace {
constexpr const char *Magic = "AMALTHEA PLEXUS 1";
std::string in(const std::string &dir, const std::string &name) { return (std::filesystem::path(dir) / name).string(); }
int whole(std::istream &l, int lo, int hi, int or_) { long v; if (!(l >> v)) return or_; return int(std::clamp<long>(v, lo, hi)); }
float real(std::istream &l, float lo, float hi, float or_) { float v; if (!(l >> v) || !std::isfinite(v)) return or_; return std::clamp(v, lo, hi); }

void writeGame(std::ostream &o, const PlexusGame &g) {
  o << "name " << g.name << "\nrecipe " << g.recipe << '\n';
  for (int k = 0; k < PlexusSwitches; ++k) {
    const auto &s = g.sw[size_t(k)];
    o << "switch " << k << ' ' << int(s.func) << ' ' << int(s.when) << ' ' << int(s.sustain);
    for (int p = 0; p < PlexusFxParams; ++p) o << ' ' << plexusFxGet(s.fx, p);
    o << '\n';
  }
  o << "params"; for (int p = 0; p < PlexusParamCount; ++p) o << ' ' << plexusParamGet(g.p, p); o << '\n';
}
bool readGame(const std::string &word, std::istream &l, PlexusGame &g) {
  if (word == "name") { std::getline(l, g.name); if (!g.name.empty() && g.name[0] == ' ') g.name.erase(0, 1); if (g.name.size() > 40) g.name.resize(40); }
  else if (word == "recipe") g.recipe = int16_t(whole(l, -1, PlexusRecipes - 1, -1));
  else if (word == "switch") {
    const int k = whole(l, -1, 99, -1);
    if (k < 0 || k >= PlexusSwitches) return true;
    auto &s = g.sw[size_t(k)];
    s = PlexusSwitch();
    s.func = uint8_t(whole(l, 0, PlexusFuncs - 1, 0)); s.when = uint8_t(whole(l, 0, PlexusWhens - 1, 0)); s.sustain = whole(l, 0, 1, 0);
    for (int p = 0; p < PlexusFxParams; ++p) plexusFxSet(s.fx, p, whole(l, -1000, 1000, plexusFxRest(p)));
  } else if (word == "params") { for (int p = 0; p < PlexusParamCount; ++p) plexusParamSet(g.p, p, whole(l, 0, 1000, plexusParamGet(g.p, p))); }
  else return false;
  return true;
}
void writeScene(std::ostream &o, const PlexusScene &s, int loop) {
  writeGame(o, s.game);
  o << "game " << s.gameNumber << "\nknobs " << s.knob[0] << ' ' << s.knob[1] << ' ' << s.knob[2] << '\n'
    << "input " << s.input.mask << ' ' << s.input.gain << ' ' << int(s.input.mono) << '\n'
    << "mix " << s.level << ' ' << s.pan << ' ' << s.delaySend << ' ' << s.reverbSend << ' ' << int(s.out[0]) << ' ' << int(s.out[1]) << '\n'
    << "state " << int(s.playing) << ' ' << int(s.overdub) << ' ' << int(s.muted) << ' ' << s.fxOn << ' ' << int(s.fxTop) << "\nauto " << int(s.autoOn) << ' ' << s.autoPace << "\nlayerpan " << s.layerPan << "\nresample " << int(s.resample) << '\n';
  if (loop >= 0) o << "loop " << loop << '\n';
}
bool readScene(const std::string &word, std::istream &l, PlexusScene &s, int &loop) {
  if (readGame(word, l, s.game)) return true;
  if (word == "game") s.gameNumber = whole(l, 0, PlexusGames, 1);
  else if (word == "knobs") for (auto &k : s.knob) k = real(l, 0, 1, k);
  else if (word == "input") { s.input.mask = uint16_t(whole(l, 0, 0xffff, 0xffff)); s.input.gain = real(l, 0, 2, 1); s.input.mono = whole(l, 0, 1, 0); }
  else if (word == "mix") {
    s.level = real(l, 0, 1, .8f); s.pan = real(l, -1, 1, 0); s.delaySend = real(l, 0, 1, 0); s.reverbSend = real(l, 0, 1, 0);
    for (auto &o : s.out) o = uint8_t(whole(l, 0, TrackOutValues - 1, 0));
  } else if (word == "state") {
    s.playing = whole(l, 0, 1, 0); s.overdub = whole(l, 0, 1, 0); s.muted = whole(l, 0, 1, 0);
    s.fxOn = uint16_t(whole(l, 0, (1 << PlexusSwitches) - 1, 0)); s.fxTop = int8_t(whole(l, -1, PlexusSwitches - 1, -1));
  } else if (word == "auto") { s.autoOn = whole(l, 0, 1, 0); s.autoPace = real(l, 0, 1, .5f); }
  else if (word == "resample") s.resample = whole(l, 0, 1, 0);
  else if (word == "layerpan") s.layerPan = real(l, -1, 1, 0);
  else if (word == "loop") loop = whole(l, 0, 999, -1);
  else return false;
  return true;
}
std::string loopFile(int k) { return "loop-" + std::to_string(k) + ".wav"; }
bool writeLoop(const std::string &path, const PlexusLoop &p) {
  std::ofstream f(path, std::ios::binary | std::ios::trunc);
  const uint32_t bytes = uint32_t(p.audio.size() * 2);
  auto u32 = [&](uint32_t v) { const char b[4] = {char(v), char(v >> 8), char(v >> 16), char(v >> 24)}; f.write(b, 4); };
  auto u16 = [&](uint32_t v) { const char b[2] = {char(v), char(v >> 8)}; f.write(b, 2); };
  f.write("RIFF", 4); u32(36 + bytes); f.write("WAVEfmt ", 8); u32(16); u16(1); u16(2); u32(PlexusRate); u32(PlexusRate * 4); u16(4); u16(16); f.write("data", 4); u32(bytes);
  f.write(reinterpret_cast<const char *>(p.audio.data()), std::streamsize(bytes));   // (both machines are little-endian)
  f.flush();
  return bool(f);
}
bool readLoop(const std::string &path, PlexusLoop &p) {
  std::ifstream f(path, std::ios::binary);
  char h[44];
  if (!f.read(h, 44) || std::memcmp(h, "RIFF", 4) || std::memcmp(h + 8, "WAVEfmt ", 8) || std::memcmp(h + 36, "data", 4)) return false;
  auto u32 = [&](int at) { return uint32_t(uint8_t(h[at])) | uint32_t(uint8_t(h[at + 1])) << 8 | uint32_t(uint8_t(h[at + 2])) << 16 | uint32_t(uint8_t(h[at + 3])) << 24; };
  const size_t frames = std::min<size_t>(u32(40) / 4, size_t(PlexusMaxFrames));
  if (uint8_t(h[22]) != 2 || uint8_t(h[34]) != 16 || !frames) return false;
  p.audio.resize(frames * 2);
  f.read(reinterpret_cast<char *>(p.audio.data()), std::streamsize(frames * 4));
  const size_t got = size_t(std::max<std::streamsize>(0, f.gcount())) / 4;
  p.audio.resize(got * 2);
  return got > 0;
}
} // namespace

bool plexusRoomFor(int64_t unwritten) {
  std::ifstream f("/proc/meminfo"); std::string word; long long kb = 0;
  while (f >> word) if (word == "MemAvailable:" && f >> kb) return kb * 1024 - unwritten > (int64_t(64) << 20);
  return true;
}

uint64_t plexusNewId();
std::string plexusSessionPath(const std::string &root, int slot) { char b[16]; std::snprintf(b, sizeof b, "slot-%02d", slot + 1); return in(root, b); }

bool savePlexus(const PlexusState &s, const std::string &root, int slot, std::string &error) {
  if (slot < 0 || slot >= PlexusSessionSlots) { error = "INVALID SESSION SLOT"; return false; }
  const auto dir = plexusSessionPath(root, slot);
  std::error_code ec; std::filesystem::create_directories(dir, ec);
  if (ec) { error = "CANNOT CREATE SESSION FOLDER"; return false; }
  // the loops under numbers the session there now does not use: it stays whole until the new text takes its place
  std::set<std::string> old; int next = 0;
  for (std::filesystem::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) {
    const auto name = it->path().filename().string(); int k = 0;
    if (std::sscanf(name.c_str(), "loop-%d.wav", &k) == 1) { old.insert(name); next = std::max(next, k + 1); }
  }
  if (next > 500) next = 0;
  while (old.count(loopFile(next))) ++next;
  std::map<const PlexusLoop *, int> number;
  auto keep = [&](const std::shared_ptr<const PlexusLoop> &l) {
    if (!l || l->audio.empty()) return -1;
    auto it = number.find(l.get());
    if (it != number.end()) return it->second;
    while (old.count(loopFile(next))) ++next;
    if (!writeLoop(in(dir, loopFile(next)), *l)) { error = "SAVE FAILED"; return -2; }
    return number[l.get()] = next++;
  };
  std::ostringstream o;
  o << Magic << '\n' << "seed " << s.seed << '\n' << speakerSettingsLine(s.speakers) << '\n';
  for (int k = 0; k < int(s.user.size()); ++k) if (s.user[size_t(k)]) { o << "user " << k << '\n'; writeGame(o, *s.user[size_t(k)]); o << "done\n"; }
  bool ok = true;
  auto scene = [&](const PlexusScene &n) { const int k = keep(n.loop); if (k == -2) { ok = false; return; } writeScene(o, n, k); o << "done\n"; };
  o << "now\n"; scene(plexusAutoScene(s));
  for (int k = 0; k < PlexusSnapshots && ok; ++k) if (s.stored[size_t(k)]) { o << "snapshot " << k << '\n'; scene(s.snapshots[size_t(k)]); }
  for (const auto &n : number) o << "loopinfo " << n.second << ' ' << n.first->bar << ' ' << n.first->trig << ' ' << n.first->name << '\n';
  o << "end\n";
  auto drop = [&] { for (const auto &n : number) std::filesystem::remove(in(dir, loopFile(n.second)), ec); };
  const auto path = in(dir, "session.plexus"), temp = path + ".next";
  if (ok) {
    std::ofstream f(temp, std::ios::trunc);
    f << o.str(); f.flush(); ok = bool(f);
  }
  if (ok) { std::filesystem::rename(temp, path, ec); ok = !ec; }
  if (!ok) { drop(); std::filesystem::remove(temp, ec); error = "SAVE FAILED"; return false; }
  for (const auto &name : old) std::filesystem::remove(in(dir, name), ec);
  return true;
}

bool loadPlexus(PlexusState &s, const std::string &root, int slot, std::string &error) {
  if (slot < 0 || slot >= PlexusSessionSlots) { error = "INVALID SESSION SLOT"; return false; }
  const auto dir = plexusSessionPath(root, slot);
  std::ifstream f(in(dir, "session.plexus"));
  if (!f) { error = "EMPTY SESSION SLOT"; return false; }
  std::string line;
  if (!std::getline(f, line) || line != Magic) { error = "DAMAGED SESSION"; return false; }
  PlexusState r;
  std::map<int, std::shared_ptr<PlexusLoop>> loops;
  std::map<int, int> sceneLoop;                         // a scene (-1: now), its loop's number
  enum { Top, User, Scene } where = Top;
  PlexusGame game; PlexusScene scene; int which = -1, loop = -1; bool ended = false;
  while (std::getline(f, line)) {
    std::istringstream l(line); std::string word; l >> word;
    if (where != Top) {
      if (word == "done") {
        if (where == User) { plexusCheck(game); if (which >= 0 && which < int(r.user.size())) r.user[size_t(which)] = std::make_shared<PlexusGame>(game); }
        else {
          plexusCheck(scene.game);
          if (which < 0) r.now = scene; else if (which < PlexusSnapshots) { r.snapshots[size_t(which)] = scene; r.stored[size_t(which)] = true; }
          if (loop >= 0) sceneLoop[which] = loop;
        }
        where = Top; continue;
      }
      if (where == User) readGame(word, l, game); else readScene(word, l, scene, loop);
      continue;
    }
    if (word == "end") { ended = true; break; }
    if (word == "seed") r.seed = uint32_t(whole(l, 1, 0x7fffffff, 1));
    else if (word == "speakers") { std::string rest; std::getline(l, rest); speakerSettingsParse(rest, r.speakers); }
    else if (word == "user") { where = User; game = PlexusGame(); which = whole(l, 0, 999, 999); }
    else if (word == "now" || word == "snapshot") { where = Scene; scene = PlexusScene(); loop = -1; which = word == "now" ? -1 : whole(l, 0, 999, 999); }
    else if (word == "loopinfo") {
      const int k = whole(l, -1, 999, -1); long long bar = 0, trig = 0; l >> bar >> trig;
      auto p = std::make_shared<PlexusLoop>();
      if (k < 0 || !readLoop(in(dir, loopFile(k)), *p)) continue;
      std::getline(l, p->name); if (!p->name.empty() && p->name[0] == ' ') p->name.erase(0, 1);
      p->bar = bar > 0 && bar <= 4ll * PlexusMaxFrames ? bar : p->frames(); p->trig = std::clamp<int64_t>(trig, 0, p->frames() - 1);
      p->id = plexusNewId();
      loops[k] = p;
    }
  }
  if (!ended) { error = "DAMAGED SESSION"; return false; }
  for (const auto &n : sceneLoop) {
    auto it = loops.find(n.second);
    if (it == loops.end()) continue;
    if (n.first < 0) r.now.loop = it->second; else if (n.first < PlexusSnapshots) r.snapshots[size_t(n.first)].loop = it->second;
  }
  r.now.playing = false;                                // (loading never starts anything)
  s.now = r.now; s.user = r.user; s.seed = r.seed; s.snapshots = r.snapshots; s.stored = r.stored; s.speakers = r.speakers;
  s.activeSnap = -1; s.turnGame = 0; s.gameChanged = s.saving = s.preview = s.grab = false;
  ++s.decayMoves; ++s.gameSerial; ++s.revision;
  // the machine as it was, its loop read into the memory
  const auto sc = std::make_shared<PlexusScene>(s.now);
  PlexusCommand c; c.kind = PcScene; c.scene = sc; c.loop = sc->loop;
  s.commands.push_back(std::move(c));
  s.now.loop = nullptr;
  return true;
}
std::array<uint8_t, PlexusSessionSlots> scanPlexus(const std::string &root) {
  std::array<uint8_t, PlexusSessionSlots> st{};
  for (int k = 0; k < PlexusSessionSlots; ++k) {
    std::ifstream f(in(plexusSessionPath(root, k), "session.plexus")); std::string line;
    if (f) st[size_t(k)] = std::getline(f, line) && line == Magic ? 1 : 2;
  }
  return st;
}
} // namespace amalthea
