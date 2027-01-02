#pragma once
// HARVESTER's sources (docs/HARVESTER.md): where candidates are found and how a stretch of one is
// fetched and decoded. Every source answers the same two questions: what is there (search, cheap,
// metadata only) and give me about N seconds of it from somewhere inside (fetch).
#include "harvest_dsp.hpp"
#include "harvest_net.hpp"
#include "harvester.hpp"
#include <atomic>
#include <string>
#include <vector>
namespace amalthea::harvest {

enum class SourceKind : uint8_t { YouTube, Archive, Podcast, Radio, Commons, Station, Count };
const char *sourceName(SourceKind);

struct Candidate {
  SourceKind kind = SourceKind::YouTube;
  std::string id, title, channel, url, query;
  double seconds = 0;          // 0: unknown
  double bitrate = 0;          // kbit/s, when the directory says (radio)
  double score = 0;
  bool oneShot = false;        // looked for as a source of ONE-SHOTS (sound effects, not music)
  bool field = false;          // looked for as a recording of the world (rain, a hum, a weir), not as music
  bool aac = false;            // a station that sends AAC, not MP3
  double lean = 0;             // added to its rank (a station known for the CHARACTER asked for)
  std::string credit;          // whom to name for it, when they ask to be
};

// yt-dlp, run as a child process with its stdout read by the app.
struct YtDlp {
  std::string exe, home;       // home: HOME, TMPDIR (home/tmp), LD_LIBRARY_PATH (home/lib), cache
  int proxyPort = 0;           // the loopback proxy (its DNS is the app's)
  bool ready() const { return !exe.empty(); }
  // Runs yt-dlp with `args`; stdout goes to `out` until `limit` bytes, the program ends, `seconds`
  // pass or `cancel` is set. True when anything came out (a cut-short download is normal).
  bool run(const std::vector<std::string> &args, std::string &out, size_t limit, double seconds,
           const std::atomic<bool> *cancel, std::string &error) const;
};

struct SourceContext {
  Http *http = nullptr;
  const YtDlp *ytdlp = nullptr;
  const std::atomic<bool> *cancel = nullptr;
  Rng *rng = nullptr;
};

// ---- queries
std::string musicQuery(Character, Rng &);               // the desktop's QueryGenerator shapes
std::string voiceQuery(int topic, Rng &);              // a TOPIC's subjects in spoken forms
std::string archiveTerm(HarvestMode, int topic, Character, Rng &); // a short term for the Archive's index
std::string radioTag(int topic, Rng &);
std::string oneShotQuery(int kind, Rng &);
std::string fieldQuery(Character, Rng &);              // a CHARACTER's recorded sounds, as people title them
std::string passageQuery(Character, Rng &);            // recorded places and sounds of that CHARACTER (Commons' strength)

// ---- metadata filters and ranking (before a byte of audio is fetched)
bool musicPasses(const Candidate &);
bool voicePasses(const Candidate &);
double rankCandidate(const Candidate &, HarvestMode);

// ---- search: candidates for one query (empty on failure; `error` says why)
std::vector<Candidate> searchYouTube(const SourceContext &, HarvestMode, const std::vector<std::string> &queries, std::string &error);
std::vector<Candidate> searchArchive(const SourceContext &, HarvestMode, const std::string &term, std::string &error, bool oneShots = false, bool field = false);
// YouTube for recordings of the world: all of YouTube (rain, fire and hum are not in the music catalogue).
std::vector<Candidate> searchYouTubeField(const SourceContext &, const std::vector<std::string> &queries, std::string &error);
std::vector<Candidate> searchCommons(const SourceContext &, const std::string &query, bool oneShots, std::string &error);
// YouTube for ONE-SHOTS: all of YouTube (sound-effect uploads are not in the music catalogue).
std::vector<Candidate> searchYouTubeSounds(const SourceContext &, const std::vector<std::string> &queries, std::string &error);
std::vector<Candidate> searchPodcasts(const SourceContext &, const std::string &term, std::string &error);
std::vector<Candidate> searchRadio(const SourceContext &, const std::string &tag, std::string &error);

// ---- STATIONS (harvest_stations.cpp): chosen one by one for MUSIC, listened to live.
struct Station {
  const char *name, *title, *url;   // name: who runs it; title: this stream of theirs
  int kbps;
  bool aac, field;                  // field: the world, not music
  unsigned passed;                  // CHARACTERs it has passed (bits)
};
const std::vector<Station> &stations();
constexpr const char *StationAgent = "stream-client/1.0";   // stations are told nothing about the app
// Those that play music or, with `field`, the world (with some of Locus Sonus' open microphones).
std::vector<Candidate> searchStations(const SourceContext &, Character, bool field, std::string &error);
std::vector<Candidate> locusMicrophones(const std::string &json);   // the MP3 ones in its Icecast status
// A station's bytes, its titles taken out of them: every `interval` bytes of sound comes a block
// with what is playing. interval 0: sound alone.
struct IcyReader {
  size_t interval = 0;
  std::string audio;
  std::vector<std::string> titles;  // each once, in order
  void feed(const char *, size_t);
private:
  size_t sinceBlock = 0, blockLeft = 0;
  std::string block;
  void takeTitle();
};

// ---- fetch: about `seconds` of a candidate, from somewhere inside it. `offset` is where the PCM
// starts in the source (seconds), for the sidecar.
struct Fetched { Pcm pcm; double offset = 0; std::string url, author, license, playing; };   // playing: a station's titles
bool fetchCandidate(const SourceContext &, const Candidate &, HarvestMode, double seconds, Fetched &, std::string &error);

// ---- what anybody may use (SEANCE's found sounds, docs/SEANCE.md): the Internet Archive alone, and of it only what is in the
// public domain, under CC0 or under CC BY. HARVESTER itself does not use these.
struct FreeSound { std::string id, title, who, licence, url; };   // licence, url: addresses
bool freeLicence(const std::string &address);          // one of those three
bool freeForAll(const std::string &words);             // false: a title or a subject that has no place in a piece (cruelty, hatred, sex, preaching, selling, music)
std::string freeQuery(const std::string &kind, const std::string &term);   // kind: voice (term: a language, or a language and a subject), or anything else (a word for a place or a thing)
std::vector<FreeSound> readFree(const Json &answer, const std::string &kind);   // what may be used of a search's answer
std::vector<FreeSound> searchFree(const SourceContext &, const std::string &kind, const std::string &term, std::string &error);   // in no order
bool fetchFree(const SourceContext &, FreeSound &, const std::string &kind, double seconds, Fetched &, std::string &error);   // looks at its page again, and fills in who made it
} // namespace amalthea::harvest
