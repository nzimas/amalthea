// PLEXUS's state (docs/PLEXUS.md): the Games, the panel's geography, what a snapshot holds and what the audio is sent.
#include "plexus.hpp"
#include "core.hpp"
#include <algorithm>
#include <cmath>
#include <set>
namespace amalthea {

const PlexusGame &plexusGameAt(const PlexusState &s, int n) {
  n = std::clamp(n, 1, PlexusGames);
  if (n <= PlexusFactoryGames) return plexusFactory(n);
  const auto &u = s.user[size_t(n - PlexusFactoryGames - 1)];
  return u ? *u : plexusFactory(1);
}
void plexusTakeGame(PlexusState &s, int n) {
  s.now.gameNumber = std::clamp(n, 1, PlexusGames);
  s.now.game = plexusGameAt(s, s.now.gameNumber);
  s.turnGame = 0; s.gameChanged = false;
  ++s.gameSerial; ++s.revision;
}
void plexusSend(PlexusState &s, int kind, int a, std::shared_ptr<const PlexusLoop> loop) {
  if (s.commands.size() > 200) return;                  // (nothing is listening)
  PlexusCommand c; c.kind = uint8_t(kind); c.a = int16_t(a); c.loop = std::move(loop);
  s.commands.push_back(std::move(c));
}
void plexusBlank(PlexusState &s, uint32_t seed) {
  PlexusState n;
  n.born = s.born; n.revision = s.revision + 1; n.moves = s.moves; n.decayMoves = s.decayMoves + 1; n.gameSerial = s.gameSerial + 1;
  n.seed = seed ? seed : 1;
  n.now.playing = false;
  n.now.game = plexusFactory(1);
  s = std::move(n);
  plexusSend(s, PcReset); plexusSend(s, PcPlay, 0);
}
std::string plexusPanText(float p) { const int q = int(std::lround(p * 100)); return q == 0 ? "C" : (q < 0 ? "L " : "R ") + std::to_string(std::abs(q)); }
PlexusSetup plexusSetup(const PlexusState &s) {
  PlexusSetup p;
  p.sw = s.now.game.sw; p.p = s.now.game.p; p.knob = s.now.knob;
  p.knob[PkPedal] = std::max(p.knob[PkPedal], std::clamp(s.stick, 0.f, 1.f));
  p.layerPan = s.now.layerPan; p.resample = s.now.resample;
  p.decayMoves = s.decayMoves; p.gameSerial = s.gameSerial;
  p.preview = s.preview ? s.editSwitch : -1;
  return p;
}

// ---- snapshots: the whole machine, its loop too
std::shared_ptr<const PlexusLoop> plexusKept(const PlexusState &s, uint64_t id) {
  if (!id) return nullptr;
  for (int k = 0; k < PlexusSnapshots; ++k) if (s.stored[size_t(k)] && s.snapshots[size_t(k)].loop && s.snapshots[size_t(k)].loop->id == id) return s.snapshots[size_t(k)].loop;
  return nullptr;
}
size_t plexusSnapshotBytes(const PlexusState &s) {
  std::set<const PlexusLoop *> seen; size_t n = 0;
  for (int k = 0; k < PlexusSnapshots; ++k) if (s.stored[size_t(k)])
    if (const auto &l = s.snapshots[size_t(k)].loop; l && seen.insert(l.get()).second) n += l->audio.size() * sizeof(int16_t);
  return n;
}
bool plexusStore(PlexusState &s, int slot, std::shared_ptr<const PlexusLoop> loop) {
  if (slot < 0 || slot >= PlexusSnapshots) return false;
  if (loop && !plexusKept(s, loop->id) && plexusSnapshotBytes(s) + loop->audio.size() * sizeof(int16_t) > PlexusSnapshotRoom) return false;
  auto &n = s.snapshots[size_t(slot)];
  n = plexusAutoScene(s);
  n.loop = std::move(loop);
  n.overdub = s.report.overdub; n.muted = s.report.muted;
  n.fxOn = s.report.fxOn; n.fxTop = int8_t(s.report.fxSwitch);
  s.stored[size_t(slot)] = true; s.activeSnap = slot; ++s.snapshotEdits;
  return true;
}
bool plexusRecall(PlexusState &s, int slot, bool onBar) {
  if (slot < 0 || slot >= PlexusSnapshots || !s.stored[size_t(slot)]) return false;
  const auto scene = std::make_shared<PlexusScene>(std::as_const(s.snapshots)[size_t(slot)]);
  s.now = *scene; s.now.loop = nullptr;
  s.self = PlexusAuto(); s.self.rng = s.seed ^ uint32_t(s.revision + 1) * 0x9e3779b9u; if (!s.self.rng) s.self.rng = 1; s.self.rest = 2;   // (AUTO is in it, on or off: it starts listening again)
  s.self.layers = scene->loop ? 2 : 0; s.self.baseUndo = 1 << 20;
  s.turnGame = 0; s.gameChanged = s.saving = s.preview = false; s.activeSnap = slot;
  PlexusCommand c; c.kind = PcScene; c.a = onBar; c.scene = scene; c.loop = scene->loop;
  s.commands.push_back(std::move(c));
  ++s.decayMoves; ++s.revision;
  return true;
}

// ---- the panel
namespace {
// Where each control sits (the pedal's own places, in the screen's pixels: plexus_ui.cpp draws them there).
struct Place { int16_t x, y, row; };
constexpr Place Places[PlexusSpots] = {
  {72, 118, 1}, {952, 118, 1},                          // GAME, SCROLL
  {196, 216, 2}, {828, 216, 2},                         // GAME EDIT, FX EDIT
  {96, 328, 3}, {928, 328, 3},                          // DRY / LOOP, DECAY
  {64, 488, 4}, {180, 488, 4}, {844, 488, 4}, {960, 488, 4},   // READ FX, UNDO, RESET, MUTRIG
  {346, 488, 4}, {512, 488, 4}, {678, 488, 4},          // PAN, RESAMPLE, AUTO
  {270, 590, 5}, {660, 590, 5},                         // INSERT, OVERDUB
  {60, 694, 6}, {400, 694, 6}, {740, 694, 6},           // MULTIPLY, REPLACE, RECORD
  {330, 24, 0}, {694, 24, 0}};                          // AUDIO IN, EXP IN
constexpr int Rows = 7;
} // namespace
int plexusSpotSwitch(int spot) {
  switch (spot) {
    case SpReadFx: return PsReadFx; case SpUndo: return PsUndo; case SpReset: return PsReset; case SpMutrig: return PsMutrig;
    case SpInsert: return PsInsert; case SpOverdub: return PsOverdub; case SpMultiply: return PsMultiply; case SpReplace: return PsReplace; case SpRecord: return PsRecord;
    default: return -1;
  }
}
int plexusSwitchSpot(int sw) { for (int k = 0; k < PlexusSpots; ++k) if (plexusSpotSwitch(k) == sw) return k; return SpRecord; }
int plexusSpotMove(int spot, int dx, int dy) {
  spot = std::clamp(spot, 0, PlexusSpots - 1);
  const auto &from = Places[spot];
  int best = spot, least = 1 << 30;
  if (dx) {                                             // along the row, round its ends
    for (int k = 0; k < PlexusSpots; ++k) if (k != spot && Places[k].row == from.row) {
      const int d = ((Places[k].x - from.x) * dx + 2048) % 2048;
      if (d < least) { least = d; best = k; }
    }
    return best;
  }
  const int row = (from.row + (dy > 0 ? 1 : Rows - 1)) % Rows;   // the nearest above or below
  for (int k = 0; k < PlexusSpots; ++k) if (Places[k].row == row) { const int d = std::abs(Places[k].x - from.x); if (d < least) { least = d; best = k; } }
  return best;
}
const char *plexusSpotName(int spot) {
  static const char *const n[PlexusSpots] = {"GAME", "SCROLL", "GAME EDIT", "FX EDIT", "DRY / LOOP", "DECAY", "READ FX", "UNDO", "RESET", "MUTRIG", "PAN", "RESAMPLE", "AUTO", "INSERT", "OVERDUB", "MULTIPLY", "REPLACE", "RECORD", "INPUT", "PEDAL"};
  return n[std::clamp(spot, 0, PlexusSpots - 1)];
}
void plexusSpotPlace(int spot, int &x, int &y) { spot = std::clamp(spot, 0, PlexusSpots - 1); x = Places[spot].x; y = Places[spot].y; }
int plexusSettingFields(bool hosted, int *f) {
  int n = 0;
  f[n++] = PlfLevel; f[n++] = PlfPan;
  f[n++] = PlfPace;
  if (hosted) { f[n++] = PlfDelay; f[n++] = PlfReverb; } else { f[n++] = PlfLoopOut; f[n++] = PlfDryOut; }
  return n;
}
} // namespace amalthea
