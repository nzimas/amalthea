#pragma once
// HARVESTER, the fifth appliance (docs/HARVESTER.md): finds sound on the open internet, cuts the
// part worth having, and keeps what the player chooses in the card's sample archive.
//   MUSIC   YouTube (through yt-dlp from the card), the Internet Archive, Commons and chosen stations; regions are
//           analysed, gated and drawn as in the macOS Sample Harvester (harvest_dsp.hpp).
//   VOICES  spoken word on a TOPIC from YouTube, the Internet Archive, podcasts and live talk radio,
//           cut at pauses so no word is ever split.
// The archive (<card>/AMALTHEA/SAMPLES/MUSIC and VOICES) is the store other appliances' samplers
// read: harvestLibrary() lists it.
#include "harvest_dsp.hpp"
#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
namespace amalthea {

enum class HarvestMode : uint8_t { Music, Voices };
constexpr int HarvestTopics = 16;           // 0 is ANY
const char *harvestTopicName(int topic);
constexpr int HarvestCounts[] = {4, 8, 12};

struct HarvestSample {
  std::string path;                         // the WAV
  std::string label;                        // the CHARACTER or TOPIC it was harvested as
  std::string source, title, url;           // where it came from (the sidecar; never on screen)
  std::string author, license;              // when the source says (Wikimedia Commons)
  double seconds = 0;
  std::array<uint8_t, 48> peaks{};
  bool voice = false, kept = false;
  int number = 0;                           // the archive number (M0012, V0007), 0 when fresh
  std::string name() const;                 // "M0012 DRONE"
};
struct HarvestTile {
  enum State : uint8_t { Empty, Waiting, Searching, Fetching, Cutting, Ready, Failed } state = Empty;
  HarvestSample sample;
};

// MUSIC's TYPE: stretches cut from recordings, or single sounds (an attack and its decay).
enum class MusicType : uint8_t { Passages, OneShots };
// ONE-SHOTS' KIND: what the sound is made of or by.
constexpr int HarvestKinds = 9;           // 0 is ANY
const char *harvestKindName(int kind);

struct HarvestSettings {
  HarvestMode mode = HarvestMode::Music;
  MusicType type = MusicType::Passages;
  int kind = 0;
  harvest::MusicSettings music;             // minSeconds / maxSeconds: PASSAGES' range
  double shotMin = 0.25, shotMax = 4;       // ONE-SHOTS' range
  int topic = 0;
  harvest::VoiceLength voiceLength = harvest::VoiceLength::Sentence;
  int count = 8;
  // SOURCES (Shift + bottom-middle): where to look. COMMONS (Wikimedia Commons: recorded sounds,
  // keyless) serves MUSIC only, STATIONS MUSIC's PASSAGES only; PODCASTS and RADIO VOICES only.
  enum Source : int { YouTube, Archive, Commons, Stations, Podcasts, Radio, Sources };
  std::array<bool, Sources> sources{true, true, true, true, true, true};
  bool anySource() const {
    return sources[YouTube] || sources[Archive] ||
           (mode == HarvestMode::Music ? sources[Commons] || (sources[Stations] && type == MusicType::Passages) : sources[Podcasts] || sources[Radio]);
  }
};
const char *harvestSourceName(int source);

// What the screens and the main loop share (the main loop owns the engine and the files).
struct HarvestState {
  HarvestSettings settings;
  int settingsField = 0;
  int sourceItem = 0;                       // the SOURCES page's cursor
  std::vector<HarvestTile> tiles;           // the current harvest, as the main loop last copied it
  int selected = 0;
  bool running = false;
  // LIBRARY: two shelves, MUSIC and VOICES.
  int shelf = 0, libraryItem = 0;
  std::vector<HarvestSample> library;
  bool confirmDelete = false, deleteYes = false;
  // Why nothing can be harvested ("NO SD CARD", "NO WI-FI", "USB DRIVE IS ON"); empty when ready.
  std::string problem;
  bool youtube = false;                     // yt-dlp is on the card
  // The audition: which tile (or library entry) plays, and where.
  int playingTile = -1, playingEntry = -1;
  double playPosition = 0, playLength = 0;
  enum Request : int { None, Harvest, Replace, Keep, Audition, StopAudition, Library, Delete, Open, Leave };
  Request request = None;
};

// ---- the archive
std::string harvestFreshFolder(const std::string &cardRoot);       // <card>/AMALTHEA/HARVESTER/FRESH
std::string harvestShelfFolder(const std::string &cardRoot, bool voices);   // <card>/AMALTHEA/SAMPLES/MUSIC|VOICES
// A kept sample lives in a folder named for the CHARACTER (MUSIC) or TOPIC (VOICES) it was harvested
// through: <shelf>/<LABEL>/M0012 LABEL.wav, its sidecar beside it. The folder's name for a label.
std::string harvestLabelFolder(const std::string &label);
// Samples kept before build 113 sit loose on their shelf: each goes into its label's folder (its
// sidecar with it; one put there by hand, with no archive number, stays). Returns how many moved.
int harvestSortArchive(const std::string &cardRoot);
// Every kept sample on a shelf (its folders included), newest first.
std::vector<HarvestSample> harvestLibrary(const std::string &cardRoot, bool voices);
bool readHarvestSidecar(const std::string &wav, HarvestSample &);

// ---- the engine
class Harvester {
public:
  struct Environment {
    std::string cardRoot;                   // where FRESH and the archive live
    std::string helperRoot;                 // where yt-dlp runs from (ext4 on the Brick)
    std::vector<std::string> dns;           // the Wi-Fi's DNS servers
    std::string ytDlp;                      // a yt-dlp to use as is (tests, the Mac); empty: from the card
    uint64_t entropy = 0;
  };
  Harvester();
  ~Harvester();
  // yt-dlp is installed from <card>/AMALTHEA/HARVESTER/yt-dlp when it is there (copied to the
  // helper root with the libraries it needs). True when YouTube can be searched.
  bool prepare(const Environment &, std::string &error);
  bool youtube() const;                     // yt-dlp is ready to use
  void start(const HarvestSettings &);      // clears FRESH and harvests settings.count tiles
  void replace(int tile, const HarvestSettings &);
  void cancel();                            // stops every worker (returns at once; they finish soon)
  bool busy() const;
  std::vector<HarvestTile> tiles() const;
  uint64_t serial() const { return changes.load(); }   // changes whenever a tile does
  // Move a fresh sample into the archive (or back out of it). The tile is updated.
  bool keep(int tile, std::string &error);
  bool unkeep(int tile, std::string &error);
  struct Impl;
private:
  std::shared_ptr<Impl> impl;
  std::atomic<uint64_t> changes{0};
};
} // namespace amalthea
