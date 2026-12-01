// HARVESTER's keys (docs/HARVESTER.md). The editor only moves the cursor and files requests; the
// main loop owns the engine, the card and the player.
//   HARVEST  arrows choose a sample; ENTER keeps it (again: gives it back), or harvests when there
//            is nothing yet; PLAY auditions; X replaces the chosen one, hold X harvests anew;
//            Y opens SETTINGS; bottom-middle opens the LIBRARY.
//   SETTINGS up / down a row, left / right its value.
//   LIBRARY  arrows choose; PLAY auditions; F1 / F2 change shelf; X deletes (YES / NO).
//   SOURCES  (Shift + bottom-middle, from any page) arrows choose; ENTER switches a source on or off.
//   MUSIC's TYPE is PASSAGES or ONE-SHOTS (then KIND instead of CHARACTER); each keeps its own MIN / MAX.
//   A, B and HOME go back to HARVEST.
#include "core.hpp"
#include "harvester.hpp"
#include <algorithm>
#include <cstdio>
#include <cmath>
namespace amalthea {
namespace {
using harvest::Character;
using harvest::VoiceLength;
enum class Field { Mode, Character, Topic, Length, Pulse, Surprise, Variety, Count, Min, Max, Type, Kind };
std::vector<Field> fields(const HarvestSettings &s) {
  if (s.mode == HarvestMode::Music && s.type == MusicType::OneShots)
    return {Field::Mode, Field::Type, Field::Kind, Field::Min, Field::Max, Field::Surprise, Field::Variety, Field::Count};
  if (s.mode == HarvestMode::Music) return {Field::Mode, Field::Type, Field::Character, Field::Min, Field::Max, Field::Pulse, Field::Surprise, Field::Variety, Field::Count};
  return {Field::Mode, Field::Topic, Field::Length, Field::Surprise, Field::Count};
}
template <class E> E cycle(E v, int count, int step) { return E((int(v) + step + count) % count); }
// MIN and MAX move along MusicLengthSteps; each pushes the other so MIN never passes MAX.
double lengthStep(double v, int step) {
  int i = 0;
  while (i + 1 < harvest::MusicLengthStepCount && harvest::MusicLengthSteps[i] < v - 1e-6) ++i;
  return harvest::MusicLengthSteps[std::clamp(i + step, 0, harvest::MusicLengthStepCount - 1)];
}
double nudge(double v, int step) { return std::clamp(std::round((v + 0.05 * step) * 20) / 20, 0.0, 1.0); }
} // namespace

// The rows the SETTINGS page shows, in order (harvest_ui.cpp draws them).
int harvestSettingsRows(const HarvestSettings &s) { return int(fields(s).size()); }
int harvestSettingsField(const HarvestSettings &s, int row) { auto f = fields(s); return row >= 0 && row < int(f.size()) ? int(f[size_t(row)]) : 0; }

void Editor::openHarvest() {
  if (!harvest) harvest = std::make_shared<HarvestState>();
  page = Page::HarvestGrid;
  harvest->request = HarvestState::Open;
}

void Editor::harvestAction(Action a) {
  if (!harvest) harvest = std::make_shared<HarvestState>();
  auto &h = *harvest;
  auto &s = h.settings;
  if (a == Action::ShiftDown || a == Action::ShiftUp) { shift = a == Action::ShiftDown; return; }
  if (a == Action::Shift2Down || a == Action::Shift2Up) { shift2 = a == Action::Shift2Down; return; }
  auto toGrid = [&] { page = Page::HarvestGrid; h.confirmDelete = false; if (h.playingEntry >= 0) h.request = HarvestState::StopAudition; };
  // Every change shows itself large, as everywhere else on the device: the name above, the value below.
  auto say = [&](const std::string &name, const std::string &value) { notice = name; noticeDetail = value; noticeMs = 1000; noticeDetailSerial = ++noticeSerial; };
  auto secondsText = [](double v) { char b[16]; std::snprintf(b, sizeof b, "%g S", v); return std::string(b); };
  auto percent = [](double v) { return std::to_string(int(std::lround(v * 100))) + "%"; };
  if (a == Action::Home) { toGrid(); return; }
  // ---- SOURCES
  if (a == Action::Session) { if (page == Page::HarvestSources) toGrid(); else { toGrid(); page = Page::HarvestSources; } return; }
  if (page == Page::HarvestSources) {
    if (a == Action::Cancel || a == Action::ColumnSettings || a == Action::TrackSettings || a == Action::Patterns) { toGrid(); return; }
    // Five switches: YOUTUBE, ARCHIVE, COMMONS above; PODCASTS, RADIO below.
    int &item = h.sourceItem;
    const int n = HarvestSettings::Sources;
    if (a == Action::Left) item = (item + n - 1) % n;
    if (a == Action::Right) item = (item + 1) % n;
    if (a == Action::Up || a == Action::Down) item = item < 3 ? std::min(item, 1) + 3 : item - 3;
    if (a == Action::Enter || a == Action::Play) { s.sources[size_t(item)] = !s.sources[size_t(item)]; say(harvestSourceName(item), s.sources[size_t(item)] ? "ON" : "OFF"); }
    return;
  }
  // ---- LIBRARY
  if (page == Page::HarvestLibrary) {
    const int n = int(h.library.size());
    if (h.confirmDelete) {
      if (a == Action::Left || a == Action::Right || a == Action::Up || a == Action::Down) h.deleteYes = !h.deleteYes;
      else if (a == Action::Enter) { if (h.deleteYes) h.request = HarvestState::Delete; h.confirmDelete = false; }
      else if (a == Action::Cancel || a == Action::ColumnSettings || a == Action::TrackSettings) h.confirmDelete = false;
      return;
    }
    if (a == Action::Patterns || a == Action::Cancel || a == Action::ColumnSettings || a == Action::TrackSettings) { toGrid(); return; }
    if (a == Action::PrevTrack || a == Action::NextTrack) { h.shelf ^= 1; h.libraryItem = 0; h.request = HarvestState::Library; return; }
    if (n) {
      int item = h.libraryItem;
      if (a == Action::Left) item = std::max(0, item - 1);
      if (a == Action::Right) item = std::min(n - 1, item + 1);
      if (a == Action::Up) item = item >= 4 ? item - 4 : item;
      if (a == Action::Down) item = item + 4 < n ? item + 4 : item;
      if (item != h.libraryItem) { h.libraryItem = item; if (h.playingEntry >= 0) h.request = HarvestState::Audition; return; }
      if (a == Action::Play || a == Action::Enter) { h.request = h.playingEntry == h.libraryItem ? HarvestState::StopAudition : HarvestState::Audition; return; }
      if (a == Action::RandomizerOptions || a == Action::RandomizeColumn) { h.confirmDelete = true; h.deleteYes = false; return; }
    }
    return;
  }
  // ---- SETTINGS
  if (page == Page::HarvestSettings) {
    if (a == Action::Master || a == Action::Cancel || a == Action::ColumnSettings || a == Action::TrackSettings) { page = Page::HarvestGrid; return; }
    const auto rows = fields(s);
    h.settingsField = std::clamp(h.settingsField, 0, int(rows.size()) - 1);
    if (a == Action::Up) { h.settingsField = (h.settingsField + int(rows.size()) - 1) % int(rows.size()); return; }
    if (a == Action::Down) { h.settingsField = (h.settingsField + 1) % int(rows.size()); return; }
    if (a == Action::Enter && rows[size_t(h.settingsField)] == Field::Count) { page = Page::HarvestGrid; h.request = HarvestState::Harvest; return; }
    if (a != Action::Left && a != Action::Right && a != Action::Enter) return;
    const int step = a == Action::Left ? -1 : 1;
    const Field field = rows[size_t(h.settingsField)];
    switch (field) {
    case Field::Mode: s.mode = s.mode == HarvestMode::Music ? HarvestMode::Voices : HarvestMode::Music; h.settingsField = 0; break;
    case Field::Character: s.music.character = cycle(s.music.character, int(Character::Count), step); break;
    case Field::Topic: s.topic = (s.topic + step + HarvestTopics) % HarvestTopics; break;
    case Field::Length: s.voiceLength = cycle(s.voiceLength, int(VoiceLength::Count), step); break;
    case Field::Type: s.type = s.type == MusicType::Passages ? MusicType::OneShots : MusicType::Passages; break;
    case Field::Kind: s.kind = (s.kind + step + HarvestKinds) % HarvestKinds; break;
    case Field::Min: case Field::Max: {
      // Each TYPE keeps its own range; MIN never passes MAX.
      const bool shots = s.type == MusicType::OneShots;
      double &lo = shots ? s.shotMin : s.music.minSeconds, &hi = shots ? s.shotMax : s.music.maxSeconds;
      if (field == Field::Min) { lo = lengthStep(lo, step); hi = std::max(hi, lo); }
      else { hi = lengthStep(hi, step); lo = std::min(lo, hi); }
      break;
    }
    case Field::Pulse: s.music.pulse = nudge(s.music.pulse, step); break;
    case Field::Surprise: if (s.mode == HarvestMode::Music) s.music.surprise = nudge(s.music.surprise, step); else s.voiceSurprise = nudge(s.voiceSurprise, step); break;
    case Field::Variety: s.music.variety = nudge(s.music.variety, step); break;
    case Field::Count: {
      int i = 0; while (i < 2 && HarvestCounts[i] != s.count) ++i;
      s.count = HarvestCounts[(i + step + 3) % 3];
      break;
    }
    }
    const bool shots = s.type == MusicType::OneShots;
    switch (field) {
    case Field::Mode: say("MODE", s.mode == HarvestMode::Music ? "MUSIC" : "VOICES"); break;
    case Field::Type: say("TYPE", shots ? "ONE-SHOTS" : "PASSAGES"); break;
    case Field::Character: say("CHARACTER", harvest::characterName(s.music.character)); break;
    case Field::Kind: say("KIND", harvestKindName(s.kind)); break;
    case Field::Topic: say("TOPIC", harvestTopicName(s.topic)); break;
    case Field::Length: say("LENGTH", harvest::voiceLengthName(s.voiceLength)); break;
    case Field::Min: say("MINIMUM DURATION", secondsText(shots ? s.shotMin : s.music.minSeconds)); break;
    case Field::Max: say("MAXIMUM DURATION", secondsText(shots ? s.shotMax : s.music.maxSeconds)); break;
    case Field::Pulse: say("PULSE", percent(s.music.pulse)); break;
    case Field::Surprise: say("SURPRISE", percent(s.mode == HarvestMode::Music ? s.music.surprise : s.voiceSurprise)); break;
    case Field::Variety: say("VARIETY", percent(s.music.variety)); break;
    case Field::Count: say("COUNT", std::to_string(s.count)); break;
    }
    return;
  }
  // ---- HARVEST
  const int n = int(h.tiles.size());
  if (a == Action::Master) { page = Page::HarvestSettings; h.settingsField = 0; return; }
  if (a == Action::Patterns) { page = Page::HarvestLibrary; h.shelf = s.mode == HarvestMode::Voices; h.libraryItem = 0; h.confirmDelete = false; h.request = HarvestState::Library; return; }
  if (a == Action::RandomizeColumn) { h.request = HarvestState::Harvest; return; }   // hold X: a whole new harvest
  if (!n) {
    if (a == Action::Enter || a == Action::RandomizerOptions) h.request = HarvestState::Harvest;
    return;
  }
  const int columns = n <= 4 ? 2 : 4;
  int item = std::clamp(h.selected, 0, n - 1);
  if (a == Action::Left) item = item % columns ? item - 1 : item;
  if (a == Action::Right) item = item % columns < columns - 1 && item + 1 < n ? item + 1 : item;
  if (a == Action::Up) item = item >= columns ? item - columns : item;
  if (a == Action::Down) item = item + columns < n ? item + columns : item;
  if (item != h.selected) { h.selected = item; if (h.playingTile >= 0) h.request = HarvestState::Audition; return; }
  const auto &tile = h.tiles[size_t(item)];
  if (a == Action::Play) { h.request = h.playingTile == item ? HarvestState::StopAudition : HarvestState::Audition; return; }
  if (a == Action::Enter) {
    if (tile.state == HarvestTile::Ready) h.request = HarvestState::Keep;
    else if (!h.running) h.request = HarvestState::Harvest;
    return;
  }
  if (a == Action::RandomizerOptions) { if (!(tile.state == HarvestTile::Ready && tile.sample.kept)) h.request = HarvestState::Replace; return; }
}
} // namespace amalthea
