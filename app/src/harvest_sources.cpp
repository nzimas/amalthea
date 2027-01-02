#include "harvest_sources.hpp"
#include "harvest_decode.hpp"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <cmath>
#include <csignal>
#include <cstring>
#include <fcntl.h>
#include <poll.h>
#include <regex>
#include <spawn.h>
#include <sys/wait.h>
#include <thread>
#include <unistd.h>
extern char **environ;
namespace amalthea {
const char *harvestTopicName(int topic) {
  static const char *names[HarvestTopics] = {"ANY", "POLITICS", "HISTORY", "GEOGRAPHY", "SCIENCE", "SPACE", "NATURE", "PHILOSOPHY",
                                             "RELIGION", "ART", "MUSIC", "LITERATURE", "WAR", "ECONOMY", "TECHNOLOGY", "MEDICINE"};
  return topic >= 0 && topic < HarvestTopics ? names[topic] : "ANY";
}
const char *harvestKindName(int kind) {
  static const char *names[HarvestKinds] = {"ANY", "PERCUSSIVE", "METAL", "GLASS", "WOOD", "MACHINES", "FOUND", "ELECTRONIC", "NOISE"};
  return kind >= 0 && kind < HarvestKinds ? names[kind] : "ANY";
}
} // namespace amalthea

namespace amalthea::harvest {
namespace {
std::string lower(std::string s) { for (auto &c : s) c = char(std::tolower(uint8_t(c))); return s; }
template <size_t N> const char *pick(const char *const (&pool)[N], Rng &rng) { return pool[size_t(rng.below(int(N)))]; }
bool containsAny(const std::string &hay, const std::vector<const char *> &terms) {
  for (auto *t : terms) if (hay.find(t) != std::string::npos) return true;
  return false;
}

// ---- MUSIC: the desktop's TermPools (Granola's port of them), plus a few words per CHARACTER so a
// search leans toward what is wanted without deciding it.
const char *const Genre[] = {"electroacoustic", "acousmatic", "musique concrete", "tape music", "spectral music", "ambient", "drone",
                             "experimental classical", "contemporary classical", "sound art", "soundscape composition", "abstract electronic",
                             "minimalism", "field recording composition", "microsound", "computer music", "electronic studies", "avant-garde composition", "dark ambient", "industrial", "soundscape", "twentieth century classical", "spectralism", "noise music"};
const char *const Instrumental[] = {"bowed metal", "prepared piano", "extended cello", "processed voice", "tape loops", "electronics", "string quartet",
                                    "resonant objects", "bowed cymbal", "glass harmonica", "modular synthesizer", "pipe organ", "double bass harmonics",
                                    "bass clarinet multiphonics", "waterphone", "singing bowls", "feedback system", "contact microphone",
                                    "prepared guitar", "ondes martenot", "shortwave radio"};
const char *const Descriptive[] = {"abstract", "sparse", "sustained", "textural", "sound mass", "cluster", "microscopic", "unstable", "evolving",
                                   "granular", "shimmering", "static", "resonant", "diffuse", "spectral", "hovering", "corroded", "subterranean", "glacial"};
const char *const Format[] = {"composition", "concert", "work", "piece", "album", "recording", "study", "etude"};
// Per CHARACTER: what to search for, so the sources are asked for the right kind of sound in the
// first place (the acoustic test then keeps only what really is). `music`: names of music in that
// character, for YouTube and the Archive's netlabels; `sounds`: recordings of the world that
// are that character, for Wikimedia Commons and the Archive's field recordings.
struct Vocabulary { std::vector<const char *> music, sounds, words; };
const Vocabulary &vocabulary(Character c) {
  static const Vocabulary v[] = {
      {},
      // DRONE
      {{"drone", "drone music", "long tones", "sustained tones", "dark ambient drone", "organ drone", "tanpura drone", "shruti box drone",
        "deep listening", "just intonation drone", "drone composition", "minimalist drone", "bowed drone", "harmonium drone", "tibetan singing bowl drone",
        "eleh", "phill niblock", "eliane radigue", "la monte young", "sine wave drone"},
       {"hum", "electrical hum", "transformer hum", "engine idle", "ventilation", "air conditioner", "refrigerator hum", "organ pipe", "drone",
        "turbine", "generator", "power line hum"},
       {"drone", "sustained", "long tones", "held"}},
      // TEXTURE
      // Synthesized and composed textures as much as found ones: the acousmatic tradition (GRM,
      // IRCAM, the Canadian and British schools), granular and computer music, modular synthesis.
      {{"acousmatic", "musique concrete", "electroacoustic", "electroacoustic texture", "acousmatic music", "GRM", "IRCAM electronics",
        "granular synthesis", "granular texture", "microsound", "sound mass", "spectral electronics", "tape music", "computer music",
        "modular synthesizer texture", "buchla", "synthesizer texture", "glitch texture", "clicks and cuts", "noise texture",
        "parmegiani de natura sonorum", "bernard parmegiani", "francois bayle", "luc ferrari", "xenakis persepolis", "xenakis bohor",
        "xenakis concret ph", "trevor wishart", "denis smalley", "francis dhomont", "horacio vaggione", "curtis roads", "natasha barrett",
        "robert normandeau", "gilles gobeil", "jonty harrison", "ake parmerud", "michel chion", "pierre henry", "francois-bernard mache",
        "beatriz ferreyra", "elsa justel", "hans tutschku", "jean-claude risset", "kaija saariaho electronics", "florian hecker",
        "kevin drumm", "tim hecker", "fennesz", "keith fullerton whitman", "thomas ankersmit", "stephan mathieu", "akira rabelais"},
       {"rain", "heavy rain", "crackling fire", "insects", "cicadas", "crowd murmur", "gravel", "bubbling water", "frying", "swarm of bees",
        "frogs", "rain on roof", "boiling water", "sizzling", "fizz", "applause", "pebbles", "crickets"},
       {"textural", "granular", "dense", "swarm"}},
      // NOISE
      {{"harsh noise wall", "noise music", "japanoise", "harsh noise", "power electronics", "feedback noise", "static noise", "noise wall",
        "shortwave static", "tape hiss", "industrial noise", "merzbow", "noise improvisation", "white noise composition"},
       {"wind", "strong wind", "waterfall", "radio static", "static", "jet engine", "white noise", "rushing water", "storm", "surf",
        "steam", "air hiss", "vacuum cleaner", "hair dryer"},
       {"noise", "harsh", "static", "hiss"}},
      // SPARSE
      {{"sparse", "lowercase music", "onkyo", "reductionism improvisation", "wandelweiser", "quiet improvisation", "sparse electroacoustic",
        "silence and sound", "sparse piano", "minimal improvisation", "sparse ambient", "isolated sounds", "morton feldman", "toshimaru nakamura"},
       {"water drops", "dripping water", "cave drips", "distant bells", "bird call", "night field recording", "footsteps", "woodpecker",
        "owl", "distant thunder", "foghorn", "single drops"},
       {"sparse", "silence", "isolated", "quiet"}},
      // PITCHED
      {{"solo cello", "solo piano", "solo flute", "solo violin", "harp", "vibraphone", "glass harmonica", "singing bowls", "chant",
        "solo clarinet", "lute", "celesta", "music box", "kalimba", "choir", "string quartet", "organ", "melodic ambient"},
       {"bells", "church bells", "singing", "organ", "flute", "whistle", "wind chimes", "tuning fork", "violin", "birdsong", "music box",
        "chimes"},
       {"melodic", "solo", "tonal", "melody"}}};
  return v[size_t(c) < 6 ? size_t(c) : 0];
}

// ---- VOICES: per TOPIC, subjects; then the spoken forms they are found in, and occasional eras,
// institutions and other languages, so a search reaches past the obvious.
const char *const Topics[HarvestTopics][16] = {
    {nullptr},
    {"parliament", "election night", "revolution", "the senate", "civil rights", "independence", "the united nations", "a general strike",
     "the cold war", "democracy", "a coup", "the labour movement", "suffrage", "a referendum", "an assassination", "the european union"},
    {"ancient rome", "the french revolution", "ancient egypt", "the silk road", "the industrial revolution", "the great depression",
     "the ottoman empire", "medieval europe", "the aztecs", "the black death", "the meiji restoration", "the moon landing",
     "the fall of the berlin wall", "the byzantine empire", "the mongol empire", "decolonisation"},
    {"the amazon", "the sahara", "antarctica", "the himalayas", "siberia", "the pacific islands", "the arctic", "the mississippi",
     "patagonia", "the mediterranean", "the steppe", "the nile", "volcanoes", "tectonic plates", "the monsoon", "the andes"},
    {"quantum mechanics", "relativity", "evolution", "the double helix", "chemistry", "particle physics", "the brain", "thermodynamics",
     "mathematics", "the origin of life", "genetics", "climate", "entropy", "the atom", "consciousness", "chaos theory"},
    {"the apollo programme", "black holes", "the big bang", "mars", "the voyager probes", "the hubble telescope", "sputnik", "jupiter",
     "the solar system", "dark matter", "exoplanets", "mission control", "the space shuttle", "astronauts", "the milky way", "cosmology"},
    {"birds", "whales", "the rainforest", "insects", "the deep sea", "wolves", "coral reefs", "mushrooms", "bees", "the savanna",
     "migration", "trees", "the ocean", "elephants", "wilderness", "extinction"},
    {"existentialism", "stoicism", "the meaning of life", "free will", "ethics", "socrates", "nietzsche", "wittgenstein", "metaphysics",
     "time", "the self", "truth", "language", "simone de beauvoir", "kant", "zen"},
    {"the gospels", "buddhism", "the quran", "mysticism", "a monastery", "hinduism", "the afterlife", "faith", "prayer", "pilgrimage",
     "the reformation", "sufism", "taoism", "judaism", "the soul", "ritual"},
    {"painting", "sculpture", "the bauhaus", "surrealism", "picasso", "abstract expressionism", "architecture", "photography", "dada",
     "the renaissance", "cinema", "fluxus", "the avant-garde", "modern art", "design", "performance art"},
    {"composers", "john cage", "jazz", "stockhausen", "the blues", "opera", "a conductor", "electronic music pioneers", "the symphony",
     "improvisation", "musique concrete", "folk song", "a recording studio", "rhythm", "harmony", "the orchestra"},
    {"poetry", "james joyce", "a novelist", "shakespeare", "borges", "virginia woolf", "the beat generation", "a poet", "samuel beckett",
     "kafka", "storytelling", "dostoevsky", "the epic", "the writer's craft", "tolkien", "translation"},
    {"world war one", "world war two", "the vietnam war", "the trenches", "d-day", "the blitz", "the resistance", "the front line",
     "the spanish civil war", "hiroshima", "a veteran", "the korean war", "napoleon", "the battle of britain", "the gulf war", "armistice"},
    {"inflation", "the stock market", "the great crash", "capitalism", "keynes", "money", "globalisation", "a recession", "trade",
     "the gold standard", "economics", "the factory", "wages", "markets", "debt", "the welfare state"},
    {"computers", "the internet", "artificial intelligence", "the telephone", "television", "robots", "the transistor", "alan turing",
     "nuclear power", "radio", "the printing press", "electricity", "cybernetics", "the silicon valley", "engineering", "the future"},
    {"surgery", "the plague", "vaccines", "the heart", "psychiatry", "penicillin", "a hospital", "anatomy", "the immune system",
     "epidemics", "the mind", "dreams", "sleep", "a doctor", "memory", "nursing"}};
const char *const SpokenForm[] = {"lecture", "speech", "interview", "oral history", "radio broadcast", "documentary", "debate", "archival recording",
                                  "address", "testimony", "conversation", "talk", "reading", "eyewitness account", "news report", "discussion"};
const char *const SpokenEra[] = {"1930s", "1940s", "1950s", "1960s", "1970s", "1980s", "rare", "historic", "vintage", "original recording",
                                 "BBC", "full", "archive", "public radio", "university", "museum"};
const char *const SpokenAbroad[] = {"discurso", "conférence", "vortrag", "intervista", "palestra", "toespraak", "entrevista", "wywiad",
                                    "föreläsning", "интервью", "講演", "演讲", "강연", "conferencia", "rozhovor", "haastattelu"};

// ONE-SHOTS: per KIND, the sounds to look for; sometimes with how they were made.
const char *const Kinds[HarvestKinds][12] = {
    {nullptr},
    {"impact", "knock", "thud", "strike", "slam", "hit", "stomp", "clap", "tom hit", "frame drum", "bass drum hit", "body percussion"},
    {"metal hit", "metal clang", "metal pipe", "sheet metal", "chain", "anvil", "gong", "cymbal", "bell", "metal scrape", "spring", "steel drum"},
    {"glass", "bottle", "glass break", "wine glass", "glass clink", "shatter", "glass bowl", "jar", "glass harmonica", "ceramic", "porcelain", "glass rub"},
    {"wood knock", "wood creak", "wooden stick", "log", "door knock", "plank", "branch snap", "wood block", "chair creak", "floorboard", "bamboo", "marimba"},
    {"machine", "motor", "engine", "industrial", "factory", "gears", "hydraulic", "typewriter", "printer", "servo", "compressor", "lift"},
    {"found sound", "household", "kitchen", "paper", "plastic", "stone", "water drop", "rattle", "coins", "keys", "zipper", "cardboard"},
    {"synth hit", "electronic blip", "glitch", "modular synthesizer", "oscillator", "feedback", "circuit bent", "laser", "bleep", "sine burst", "fm synthesis", "drum machine"},
    {"noise burst", "static", "crackle", "hiss", "radio static", "white noise", "distortion", "vinyl crackle", "interference", "fizz", "buzz", "shortwave"}};
const char *const Making[] = {"contact microphone", "hydrophone", "prepared", "bowed", "scraped", "dropped", "close-up", "field recording", "foley", "sound effect"};

// The filters (Granola's port of DiscoveryEngine): wrong repertoire, wrong shapes, wrong channels.
const std::vector<const char *> MusicNegative = {
    "official video", "music video", "lyric", "remix", "bootleg", "dj set", "mixtape", "beat tape", "type beat", "trap", "drill", "house mix",
    "techno set", "edm", "workout", "study beats", "lofi", "lo-fi hip hop", "podcast", "interview", "tutorial", "lesson", "how to",
    "masterclass", "reaction", "review", "asmr", "sleep music", "meditation music", "karaoke", "cover version", "live stream", "gameplay",
    "audiobook", "sermon", "news", "explained", "explainer", "documentary", "lecture", "seminar", "webinar", "keynote", "conference",
    "panel", "discussion", "conversation", "commentary", "narration", "narrated", "audio drama", "radio show", "talk show", "q&a", "vlog",
    "unboxing", "walkthrough", "guide", "tips", "tricks", "course", "training", "meditation", "hypnosis", "affirmation", "prayer",
    "devotional", "bible", "quran", "story time", "storytime", "bedtime story", "fairy tale", "poetry reading", "speech", "debate",
    "testimony", "briefing", "press", "report", "analysis", "mindset", "self help", "self-help", "productivity", "life hack", "motivational",
    "raspberry pi", "arduino", "linux", "ham radio", "circuit", "soldering", "teardown", "firmware", "sound effect", "sfx", "ringtone",
    "white noise", "brown noise", "pink noise", "rain sounds", "ocean sounds", "nature sounds", "8 hours", "10 hours", "1 hour",
    "compilation", "top 10", "top 20", "best of", "playlist", "megamix", "greatest hits", "tier list", "trailer", "backing track",
    "slowed", "reverb version", "sped up", "nightcore", "8d audio", "bass boosted"};
const std::vector<const char *> MusicPositive = {
    "electroacoustic", "acousmatic", "musique concrete", "concr\xc3\xa8te", "tape", "spectral", "drone", "ambient", "soundscape",
    "field recording", "improvisation", "extended technique", "prepared", "experimental", "avant-garde", "avant garde", "contemporary",
    "microtonal", "sound art", "installation", "study", "etude", "composition", "for orchestra", "quartet", "electronic music",
    "computer music", "granular", "texture", "resonance", "sonata", "nocturne", "prelude", "fugue", "cantata", "requiem", "chamber",
    "ensemble", "trio", "solo", "suite", "movement", "opus"};
const std::vector<const char *> VoiceNegative = {
    "asmr", "#shorts", "tts", "text to speech", "ai voice", "ai generated", "music video", "official video", "lyrics", "lyric video",
    "karaoke", "remix", "instrumental", "sleep", "hypnosis", "affirmation", "1 hour loop", "compilation", "reaction", "gameplay",
    "unboxing", "trailer", "song", "ft.", "feat.", "prank", "meme", "tiktok", "live stream", "livestream", "full movie", "audiobook full"};
const std::vector<const char *> VoicePositive = {
    "lecture", "speech", "interview", "oral history", "address", "debate", "documentary", "archival", "archive", "talk", "conversation",
    "testimony", "reading", "broadcast", "radio", "recording", "rare", "historic", "eyewitness", "memoir", "discussion", "1940", "1950",
    "1960", "1970", "bbc", "university"};
} // namespace

const char *sourceName(SourceKind k) {
  static const char *n[] = {"YOUTUBE", "ARCHIVE", "PODCAST", "RADIO", "COMMONS", "STATION"};
  return k < SourceKind::Count ? n[size_t(k)] : "?";
}

std::string musicQuery(Character c, Rng &rng) {
  auto g = [&] { return std::string(pick(Genre, rng)); };
  auto i = [&] { return std::string(pick(Instrumental, rng)); };
  auto d = [&] { return std::string(pick(Descriptive, rng)); };
  auto f = [&] { return std::string(pick(Format, rng)); };
  const auto &v = vocabulary(c);
  if (c == Character::Texture) {
    // Its own works, names and techniques only: a genre word ("ambient") brings back songs.
    static const char *with[] = {"", "", " acousmatic", " electroacoustic", " texture", " live"};
    return std::string(v.music[size_t(rng.below(int(v.music.size())))]) + with[rng.below(6)];
  }
  if (!v.music.empty()) {
    // A CHARACTER asks for it every time: its own names, sometimes widened by a genre or an
    // instrument, or one of its words in front of a genre.
    auto own = [&](const std::vector<const char *> &p) { return std::string(p[size_t(rng.below(int(p.size())))]); };
    switch (rng.below(5)) {
    case 0: case 1: return own(v.music);
    case 2: return own(v.music) + " " + f();
    case 3: return own(v.words) + " " + g();
    default: return own(v.words) + " " + i();
    }
  }
  switch (rng.below(7)) {
  case 0: return g();
  case 1: return g() + " " + f();
  case 2: return g() + " " + i();
  case 3: return d() + " " + i();
  case 4: return d() + " " + g();
  case 5: return i() + " " + f();
  default: return d() + " " + g() + " " + i();
  }
}

std::string voiceQuery(int topic, Rng &rng) {
  if (topic <= 0 || topic >= HarvestTopics) topic = 1 + rng.below(HarvestTopics - 1);
  const std::string subject = Topics[topic][rng.below(16)];
  const std::string form = pick(SpokenForm, rng);
  switch (rng.below(6)) {
  case 0: return subject + " " + form;
  case 1: return form + " on " + subject;
  case 2: return std::string(pick(SpokenEra, rng)) + " " + subject + " " + form;
  case 3: return subject + " " + pick(SpokenEra, rng);
  case 4: return std::string(pick(SpokenAbroad, rng)) + " " + subject;   // past the English-speaking web
  default: return subject + " " + form + " " + pick(SpokenEra, rng);
  }
}

std::string archiveTerm(HarvestMode mode, int topic, Character c, Rng &rng) {
  if (mode == HarvestMode::Music) {
    const auto &v = vocabulary(c);
    if (!v.music.empty()) {
      // The Archive's music and its field recordings, both asked in the CHARACTER's words.
      const auto &p = rng.below(2) ? v.music : v.sounds;
      return p[size_t(rng.below(int(p.size())))];
    }
    switch (rng.below(3)) {
    case 0: return pick(Genre, rng);
    case 1: return pick(Instrumental, rng);
    default: return pick(Descriptive, rng);
    }
  }
  if (topic <= 0 || topic >= HarvestTopics) topic = 1 + rng.below(HarvestTopics - 1);
  return Topics[topic][rng.below(16)];
}

std::string radioTag(int topic, Rng &rng) {
  static const char *general[] = {"talk", "news", "spoken word", "public radio", "talk & speech", "news talk", "culture", "information"};
  static const char *by[HarvestTopics] = {nullptr, "politics", "history", "culture", "science", "science", "nature", "philosophy",
                                          "religion", "culture", "culture", "literature", "history", "business", "technology", "health"};
  if (topic > 0 && topic < HarvestTopics && rng.uniform() < 0.5) return by[topic];
  return general[rng.below(8)];
}

std::string fieldQuery(Character c, Rng &rng) {
  const auto &v = vocabulary(c);
  if (v.sounds.empty()) return passageQuery(c, rng);
  static const char *as[] = {"field recording", "sound", "ambience", "recording", "close up", "sounds"};
  const std::string sound = v.sounds[size_t(rng.below(int(v.sounds.size())))];
  return rng.below(4) ? sound + " " + as[rng.below(6)] : sound;
}

std::string passageQuery(Character c, Rng &rng) {
  const auto &v = vocabulary(c);
  if (!v.sounds.empty()) return v.sounds[size_t(rng.below(int(v.sounds.size())))];
  static const char *places[] = {"field recording", "soundscape", "ambience", "drone", "industrial", "factory", "church bells", "harbour",
                                 "wind", "rain", "underwater", "train station", "machine room", "forest at night", "city", "cave",
                                 "electromagnetic", "organ", "choir", "bells", "radio", "shortwave", "insects", "storm"};
  return places[rng.below(int(sizeof places / sizeof places[0]))];
}

std::string oneShotQuery(int kind, Rng &rng) {
  if (kind <= 0 || kind >= HarvestKinds) kind = 1 + rng.below(HarvestKinds - 1);
  const std::string sound = Kinds[kind][rng.below(12)];
  return rng.uniform() < 0.3 ? std::string(pick(Making, rng)) + " " + sound : sound;
}

bool musicPasses(const Candidate &c) {
  if (c.kind == SourceKind::Station) return true;   // chosen by hand; its name says RADIO or FM
  if (c.field) {
    // A recording of the world: hours-long uploads are welcome (cut from inside); music, talk and
    // edited compilations are not.
    if (c.seconds > 0 && (c.seconds < 45 || c.seconds > 12 * 3600)) return false;
    static const std::vector<const char *> no = {"music", "song", "remix", "lofi", "lo-fi", "piano", "guitar", "beat", "asmr", "talk", "podcast",
                                                 "tutorial", "how to", "review", "reaction", "#shorts", "meme", "funny", "prank", "compilation",
                                                 "meditation", "hypnosis", "affirmation", "binaural beats", "frequency", "hz ", "solfeggio",
                                                 "interview", "speech", "lecture", "story", "reading", "sermon", "news", "episode", "trailer", "game"};
    return !containsAny(lower(c.title + " " + c.channel), no);
  }
  if (c.oneShot) {
    // Sound effects: no music, kits, loops or voices; anything up to an hour (cut from inside).
    if (c.seconds > 3600) return false;
    static const std::vector<const char *> no = {"kit", "beat", "trap", "loop", "remix", "vocal", "song", "music video", "lyrics", "midi",
                                                 "preset", "tutorial", "how to", "review", "asmr", "compilation", "meme", "funny", "prank", "1 hour", "10 hours",
                                                 "music", "dance", "album", "feat", "interview", "speech", "spoken", "lecture", "talk", "reflects",
                                                 "story", "poem", "reading", "sermon", "news", "podcast", "episode", "oral history", "wikipedia"};
    return !containsAny(lower(c.title + " " + c.channel), no);
  }
  if (c.seconds > 0 && (c.seconds < 45 || c.seconds > 2400)) return false;
  const std::string hay = lower(c.title + " " + c.channel), asked = lower(c.query);
  // A refusing word the search itself asked for does not count (NOISE asks for "white noise").
  for (auto *t : MusicNegative) if (hay.find(t) != std::string::npos && asked.find(t) == std::string::npos) return false;
  static const std::vector<std::regex> patterns = [] {
    std::vector<std::regex> r;
    for (const char *p : {R"(\bep\.?\s*\d+)", R"(\bepisode\s*\d+)", R"(\bpart\s*\d+\s*of\s*\d+)", R"((^|[^a-z0-9_])#\d{1,4}\b)",
                          R"(\bs\d+e\d+\b)", R"(\b\d{1,2}:\d{2}\b)", R"(\b(how|why|what|when|who)\s+(i|we|to|you|they)\b)",
                          R"(\b(dr|prof|professor|rev|sen|rep)\.?\s+[a-z])",
                          R"(\b(neuroscientist|psychologist|psychiatrist|nutritionist|therapist|author|ceo|founder|entrepreneur|investor|expert|coach|journalist)\b)",
                          R"(\b(change|fix|improve|boost|master|transform|heal|rewire|unlock)\s+your\b)"})
      r.emplace_back(p, std::regex::icase | std::regex::optimize);
    return r;
  }();
  for (auto &p : patterns) if (std::regex_search(hay, p)) return false;
  static const std::regex channel(R"(\b(podcast|radio|fm|tv|news|media|talks?|show|academy|university|college|institute|school|church|ministry|gaming|gamer|reacts?|reviews?)\b)",
                                  std::regex::icase | std::regex::optimize);
  if (!c.channel.empty() && std::regex_search(lower(c.channel), channel)) return false;
  return true;
}

bool voicePasses(const Candidate &c) {
  if (c.kind == SourceKind::Radio) return true;
  if (c.seconds > 0 && (c.seconds < 120 || c.seconds > 4 * 3600)) return false;
  const std::string hay = lower(c.title + " " + c.channel);
  return !containsAny(hay, VoiceNegative);
}

double rankCandidate(const Candidate &c, HarvestMode mode) {
  const std::string hay = lower(c.title + " " + c.channel);
  double score = 0;
  for (auto *t : mode == HarvestMode::Music ? MusicPositive : VoicePositive) if (hay.find(t) != std::string::npos) score += 1;
  // The query that found it is evidence too, lightly.
  size_t at = 0;
  const std::string q = lower(c.query);
  while (at < q.size()) {
    size_t e = q.find(' ', at); if (e == std::string::npos) e = q.size();
    const std::string w = q.substr(at, e - at);
    if (w.size() > 3 && hay.find(w) != std::string::npos) score += 0.35;
    at = e + 1;
  }
  if (c.seconds > 300) score += 0.8; else if (c.seconds > 120) score += 0.4;
  if (mode == HarvestMode::Music && c.seconds > 1800) score -= 0.3;
  return score + c.lean;
}

// ---- yt-dlp
namespace {
// yt-dlp is the heaviest thing HARVESTER runs (a whole Python); on the Brick one at a time, so the
// app's memory is never at risk. The other worker carries on with the other sources meanwhile.
#ifdef AMALTHEA_HARVEST_BRICK
constexpr int YtDlpAtOnce = 1;
#else
constexpr int YtDlpAtOnce = 2;
#endif
std::mutex ytLock;
std::condition_variable ytFree;
int ytRunning = 0;
} // namespace

bool YtDlp::run(const std::vector<std::string> &args, std::string &out, size_t limit, double seconds,
                const std::atomic<bool> *cancel, std::string &error) const {
  out.clear();
  if (exe.empty()) { error = "NO YT-DLP"; return false; }
  {
    std::unique_lock<std::mutex> l(ytLock);
    while (ytRunning >= YtDlpAtOnce) {
      if (cancel && cancel->load()) { error = "CANCELLED"; return false; }
      ytFree.wait_for(l, std::chrono::milliseconds(250));
    }
    ++ytRunning;
  }
  struct Slot { ~Slot() { { std::lock_guard<std::mutex> l(ytLock); --ytRunning; } ytFree.notify_one(); } } slot;
  int pipeFd[2];
  if (pipe(pipeFd)) { error = "NO PIPE"; return false; }
  fcntl(pipeFd[0], F_SETFD, FD_CLOEXEC);
  std::vector<std::string> argv{exe, "--ignore-config", "--no-update", "--no-warnings", "--no-progress", "--socket-timeout", "20",
                                "--cache-dir", home + "/cache"};
  if (proxyPort) { argv.push_back("--proxy"); argv.push_back("http://127.0.0.1:" + std::to_string(proxyPort)); }
  argv.insert(argv.end(), args.begin(), args.end());
  std::vector<char *> av;
  for (auto &a : argv) av.push_back(const_cast<char *>(a.c_str()));
  av.push_back(nullptr);
  // Its own world: HOME, a roomy TMPDIR (the one-file build unpacks itself there) and its libraries.
  std::vector<std::string> envs{"HOME=" + home, "TMPDIR=" + home + "/tmp", "LD_LIBRARY_PATH=" + home + "/lib", "PYTHONUTF8=1",
                                "LANG=C.UTF-8", "PATH=/usr/bin:/bin:/usr/sbin:/sbin"};
  std::vector<char *> ev;
  for (auto &e : envs) ev.push_back(const_cast<char *>(e.c_str()));
  ev.push_back(nullptr);
  const std::string errPath = home + "/tmp/stderr-" + std::to_string(uint64_t(std::hash<std::thread::id>{}(std::this_thread::get_id())) % 100000) + ".txt";
  posix_spawn_file_actions_t fa;
  posix_spawn_file_actions_init(&fa);
  posix_spawn_file_actions_addopen(&fa, 0, "/dev/null", O_RDONLY, 0);
  posix_spawn_file_actions_adddup2(&fa, pipeFd[1], 1);
  posix_spawn_file_actions_addopen(&fa, 2, errPath.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
  posix_spawn_file_actions_addclose(&fa, pipeFd[1]);
  posix_spawnattr_t at;
  posix_spawnattr_init(&at);
  sigset_t none, defaults;
  sigemptyset(&none);
  sigemptyset(&defaults); sigaddset(&defaults, SIGPIPE); sigaddset(&defaults, SIGTERM); sigaddset(&defaults, SIGINT);
  posix_spawnattr_setsigmask(&at, &none);
  posix_spawnattr_setsigdefault(&at, &defaults);
  posix_spawnattr_setflags(&at, POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF);
  pid_t pid = 0;
  const int spawned = posix_spawn(&pid, exe.c_str(), &fa, &at, av.data(), ev.data());
  posix_spawn_file_actions_destroy(&fa);
  posix_spawnattr_destroy(&at);
  close(pipeFd[1]);
  if (spawned) { close(pipeFd[0]); error = "YT-DLP WILL NOT START"; return false; }
#ifdef __linux__
  // Should memory run out, the kernel takes yt-dlp, never the app (its children inherit this).
  if (FILE *f = std::fopen(("/proc/" + std::to_string(pid) + "/oom_score_adj").c_str(), "w")) { std::fputs("1000", f); std::fclose(f); }
#endif
  const auto start = std::chrono::steady_clock::now();
  bool stopped = false, timedOut = false;
  char buf[65536];
  for (;;) {
    if (cancel && cancel->load()) { stopped = true; break; }
    if (std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count() > seconds) { timedOut = true; break; }
    pollfd p{pipeFd[0], POLLIN, 0};
    const int n = poll(&p, 1, 250);
    if (n < 0 && errno != EINTR) break;
    if (n <= 0) continue;
    const ssize_t r = read(pipeFd[0], buf, sizeof buf);
    if (r < 0 && (errno == EINTR || errno == EAGAIN)) continue;
    if (r <= 0) break;
    out.append(buf, size_t(r));
    if (out.size() >= limit) { stopped = true; break; }
  }
  // Closing the pipe ends a download (yt-dlp gets EPIPE and exits, cleaning up after itself);
  // TERM, then KILL, only if it lingers.
  close(pipeFd[0]);
  int status = 0;
  bool exited = false;
  for (int i = 0; i < 160; ++i) {
    if (waitpid(pid, &status, WNOHANG) == pid) { exited = true; break; }
    if (i == 40) kill(pid, SIGTERM);
    if (i == 120) kill(pid, SIGKILL);
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
  }
  if (!exited) waitpid(pid, &status, 0);
  if (out.empty()) {
    // The last line yt-dlp wrote to stderr says why.
    std::string text;
    if (FILE *f = std::fopen(errPath.c_str(), "r")) { char b[4096]; size_t n; while ((n = std::fread(b, 1, sizeof b, f)) > 0) text.append(b, n); std::fclose(f); }
    while (!text.empty() && (text.back() == '\n' || text.back() == '\r')) text.pop_back();
    const size_t nl = text.rfind('\n');
    error = timedOut ? "YT-DLP TOO SLOW" : cancel && cancel->load() ? "CANCELLED" : text.empty() ? "YT-DLP FAILED" : text.substr(nl == std::string::npos ? 0 : nl + 1);
    return false;
  }
  (void)stopped;
  return true;
}

// ---- search
std::vector<Candidate> searchYouTube(const SourceContext &cx, HarvestMode mode, const std::vector<std::string> &queries, std::string &error) {
  std::vector<Candidate> out;
  if (!cx.ytdlp || !cx.ytdlp->ready()) { error = "NO YT-DLP"; return out; }
  // One run for all the queries: yt-dlp's start-up is the expensive part on the Brick.
  std::vector<std::string> args{"--flat-playlist", "--playlist-end", "20", "--print", "%(id)s\t%(duration)s\t%(channel)s\t%(playlist_title)s\t%(title)s"};
  // All of YouTube, never YouTube Music: its "songs" catalogue answers "granular texture" with
  // ambient songs, and the owner chose to leave it out.
  (void)mode;
  for (auto &q : queries) args.push_back("ytsearch20:" + q);
  std::string text;
  if (!cx.ytdlp->run(args, text, 1 << 20, 120, cx.cancel, error)) return out;
  size_t at = 0;
  while (at < text.size()) {
    size_t e = text.find('\n', at); if (e == std::string::npos) e = text.size();
    std::string line = text.substr(at, e - at);
    at = e + 1;
    std::vector<std::string> f;
    size_t s = 0;
    for (int k = 0; k < 4; ++k) { size_t t = line.find('\t', s); if (t == std::string::npos) break; f.push_back(line.substr(s, t - s)); s = t + 1; }
    if (f.size() < 4) continue;
    Candidate c;
    c.kind = SourceKind::YouTube;
    c.id = f[0];
    c.seconds = f[1] == "NA" ? 0 : std::atof(f[1].c_str());
    c.channel = f[2] == "NA" ? "" : f[2];
    c.query = f[3] == "NA" ? "" : f[3];
    c.title = line.substr(s);
    if (c.id.size() != 11) continue;
    c.url = "https://www.youtube.com/watch?v=" + c.id;
    out.push_back(c);
  }
  if (out.empty()) error = "NOTHING FOUND";
  return out;
}

std::vector<Candidate> searchArchive(const SourceContext &cx, HarvestMode mode, const std::string &term, std::string &error, bool oneShots, bool field) {
  std::vector<Candidate> out;
  const std::string collections = mode == HarvestMode::Music ? "(netlabels OR opensource_audio OR 78rpm OR audio_music OR georgeblood)"
                                                             : "(oldtimeradio OR librivoxaudio OR radioprograms OR audio_podcast OR podcasts OR speeches)";
  const std::string q = field ? "(\"" + term + "\") AND mediatype:(audio) AND (collection:radio-aporee-maps OR subject:(\"field recording\" OR \"field recordings\" OR phonography OR soundscape))"
                      : oneShots ? "(\"" + term + "\") AND mediatype:(audio) AND subject:(\"sound effects\" OR \"sound effect\" OR sfx OR foley OR \"field recording\" OR \"found sound\")"
                                 : "(\"" + term + "\") AND mediatype:(audio) AND (collection:" + collections +
                                       (mode == HarvestMode::Music ? " OR subject:(\"field recording\" OR \"field recordings\" OR soundscape))" : ")");
  auto query = [&](int page, Json &j) {
    const std::string url = "https://archive.org/advancedsearch.php?q=" + urlEncode(q) + "&fl%5B%5D=identifier&fl%5B%5D=title&fl%5B%5D=creator&rows=50&page=" +
                            std::to_string(page) + "&output=json";
    std::string text;
    return cx.http->text(url, text, 2 << 20, error) && parseJson(text, j);
  };
  Json j;
  if (!query(1, j)) { if (error.empty()) error = "ARCHIVE FAILED"; return out; }
  const int found = int(j["response"]["numFound"].num());
  // A page at random from the first 20, so the same term surfaces different recordings.
  const int pages = std::min(20, (found + 49) / 50);
  if (pages > 1) { Json k; if (query(1 + cx.rng->below(pages), k)) j = k; }
  const Json &docs = j["response"]["docs"];
  for (size_t i = 0; i < docs.size(); ++i) {
    Candidate c;
    c.kind = SourceKind::Archive;
    c.id = docs[i]["identifier"].str();
    const Json &title = docs[i]["title"], &creator = docs[i]["creator"];
    c.title = title.type == Json::Array ? title[0].str() : title.str();
    c.channel = creator.type == Json::Array ? creator[0].str() : creator.str();
    c.query = term;
    c.oneShot = oneShots;
    c.field = field;
    if (!c.id.empty()) out.push_back(c);
  }
  if (out.empty()) error = "NOTHING FOUND";
  return out;
}

std::vector<Candidate> searchYouTubeField(const SourceContext &cx, const std::vector<std::string> &queries, std::string &error) {
  auto out = searchYouTube(cx, HarvestMode::Music, queries, error);
  for (auto &c : out) c.field = true;
  return out;
}

std::vector<Candidate> searchYouTubeSounds(const SourceContext &cx, const std::vector<std::string> &queries, std::string &error) {
  std::vector<std::string> q;
  for (auto &t : queries) q.push_back(t + " sound effect");
  auto out = searchYouTube(cx, HarvestMode::Music, q, error);
  for (auto &c : out) c.oneShot = true;
  return out;
}

std::vector<Candidate> searchCommons(const SourceContext &cx, const std::string &query, bool oneShots, std::string &error) {
  std::vector<Candidate> out;
  // Every word in the file's title: Commons' full-text search reads the description pages, and
  // "rain" there finds hour-long interviews that mention the weather.
  std::string words;
  for (size_t at = 0; at < query.size();) {
    size_t e = query.find(' ', at); if (e == std::string::npos) e = query.size();
    if (e > at) words += "intitle:" + query.substr(at, e - at) + " ";
    at = e + 1;
  }
  auto search = [&](int offset, Json &j) {
    std::string text;
    return cx.http->text("https://commons.wikimedia.org/w/api.php?action=query&format=json&list=search&srnamespace=6&srlimit=50&sroffset=" +
                             std::to_string(offset) + "&srsearch=" + urlEncode(words + "filetype:audio"), text, 2 << 20, error) && parseJson(text, j);
  };
  Json j;
  if (!search(0, j)) { if (error.empty()) error = "COMMONS FAILED"; return out; }
  // Somewhere in the first 500 results, so the same words find different recordings.
  const int total = int(j["query"]["searchinfo"]["totalhits"].num());
  if (total > 50) { Json k; if (search(50 * cx.rng->below(std::min(10, (total + 49) / 50)), k)) j = k; }
  const Json &r = j["query"]["search"];
  for (size_t i = 0; i < r.size(); ++i) {
    Candidate c;
    c.kind = SourceKind::Commons;
    c.id = r[i]["title"].str();
    c.title = c.id.rfind("File:", 0) == 0 ? c.id.substr(5) : c.id;
    c.query = query;
    c.oneShot = oneShots;
    c.field = !oneShots;   // recordings of the world
    if (!c.id.empty()) out.push_back(c);
  }
  if (out.empty()) error = "NOTHING FOUND";
  return out;
}

std::vector<Candidate> searchPodcasts(const SourceContext &cx, const std::string &term, std::string &error) {
  std::vector<Candidate> out;
  std::string text;
  Json j;
  if (!cx.http->text("https://itunes.apple.com/search?media=podcast&entity=podcast&limit=40&term=" + urlEncode(term), text, 2 << 20, error) ||
      !parseJson(text, j)) { if (error.empty()) error = "PODCASTS FAILED"; return out; }
  const Json &r = j["results"];
  for (size_t i = 0; i < r.size(); ++i) {
    Candidate c;
    c.kind = SourceKind::Podcast;
    c.url = r[i]["feedUrl"].str();
    c.title = r[i]["collectionName"].str();
    c.channel = r[i]["artistName"].str();
    c.id = c.url;
    c.query = term;
    if (!c.url.empty()) out.push_back(c);
  }
  if (out.empty()) error = "NOTHING FOUND";
  return out;
}

std::vector<Candidate> searchRadio(const SourceContext &cx, const std::string &tag, std::string &error) {
  std::vector<Candidate> out;
  std::string text;
  Json j;
  if (!cx.http->text("https://de1.api.radio-browser.info/json/stations/search?tag=" + urlEncode(tag) +
                         "&codec=MP3&hidebroken=true&order=random&limit=40", text, 2 << 20, error) || !parseJson(text, j)) {
    if (error.empty()) error = "RADIO FAILED";
    return out;
  }
  for (size_t i = 0; i < j.size(); ++i) {
    Candidate c;
    c.kind = SourceKind::Radio;
    c.url = j[i]["url_resolved"].str();
    if (c.url.empty()) c.url = j[i]["url"].str();
    c.title = j[i]["name"].str();
    c.channel = j[i]["country"].str();
    c.id = j[i]["stationuuid"].str();
    c.bitrate = j[i]["bitrate"].num();
    c.query = tag;
    if (!c.url.empty() && !c.id.empty()) out.push_back(c);
  }
  if (out.empty()) error = "NOTHING FOUND";
  return out;
}

// ---- fetch
namespace {
std::string encodePath(const std::string &name) {
  std::string out;
  size_t at = 0;
  while (at <= name.size()) {
    size_t e = name.find('/', at); if (e == std::string::npos) e = name.size();
    if (at) out += '/';
    out += urlEncode(name.substr(at, e - at));
    at = e + 1;
  }
  return out;
}
// A byte range of an MP3, decoded. `skip`: seconds dropped at the start (intros).
bool fetchMp3(const SourceContext &cx, const std::string &url, long long from, long long bytes, double seconds, double skip,
              Fetched &f, std::string &error) {
  std::string body;
  body.reserve(size_t(bytes));
  HttpReply reply;
  std::vector<std::string> headers;
  if (from > 0) headers.push_back("Range: bytes=" + std::to_string(from) + "-" + std::to_string(from + bytes - 1));
  const bool ok = cx.http->get(url, headers, [&](const char *p, size_t n) { body.append(p, n); return body.size() < size_t(bytes); }, reply);
  if (!ok && body.size() < 64000) { error = reply.error.empty() ? "FETCH FAILED" : reply.error; return false; }
  // A server that ignored the range sent the start: skip into it by time instead.
  if (from > 0 && reply.status == 200) skip += 30;
  f.url = url;
  return decodeMp3(body, skip, seconds, f.pcm, error, from > 0);
}
} // namespace

bool fetchCandidate(const SourceContext &cx, const Candidate &c, HarvestMode mode, double seconds, Fetched &f, std::string &error) {
  Rng &rng = *cx.rng;
  switch (c.kind) {
  case SourceKind::Commons: {
    // Every audio file on Commons has an MP3 transcode; its license and author come with it.
    std::string text;
    Json j;
    if (!cx.http->text("https://commons.wikimedia.org/w/api.php?action=query&format=json&prop=videoinfo&viprop=url|derivatives|extmetadata&"
                       "viextmetadatafilter=LicenseShortName|Artist&titles=" + urlEncode(c.id), text, 1 << 20, error) || !parseJson(text, j)) {
      if (error.empty()) error = "COMMONS FAILED";
      return false;
    }
    const Json &pages = j["query"]["pages"];
    if (!pages.size()) { error = "NO AUDIO"; return false; }
    const Json &info = pages.members[0].second["videoinfo"][0];
    std::string mp3;
    const Json &d = info["derivatives"];
    for (size_t i = 0; i < d.size(); ++i) if (d[i]["type"].str().rfind("audio/mpeg", 0) == 0) { mp3 = d[i]["src"].str(); break; }
    if (mp3.empty()) { error = "NO MP3"; return false; }
    f.license = info["extmetadata"]["LicenseShortName"]["value"].str();
    std::string artist = info["extmetadata"]["Artist"]["value"].str();
    // The artist field is HTML: keep the text.
    std::string plain; bool tag = false;
    for (char ch : artist) { if (ch == '<') tag = true; else if (ch == '>') tag = false; else if (!tag) plain += ch; }
    f.author = xmlUnescape(plain);
    std::string body;
    HttpReply reply;
    const bool ok = cx.http->get(mp3, {}, [&](const char *p, size_t n) { body.append(p, n); return body.size() < 6000000; }, reply);
    if (!ok && body.size() < 4000) { error = reply.error.empty() ? "FETCH FAILED" : reply.error; return false; }
    f.url = info["url"].str();
    f.offset = 0;
    if (!decodeMp3(body, 0, 600, f.pcm, error, false)) return false;
    // A long recording: one window from inside it.
    if (f.pcm.seconds() > seconds + 1) {
      const double from = rng.uniform() * (f.pcm.seconds() - seconds);
      const size_t a = size_t(from * f.pcm.rate) * 2, b = a + size_t(seconds * f.pcm.rate) * 2;
      f.pcm.data = std::vector<int16_t>(f.pcm.data.begin() + long(a), f.pcm.data.begin() + long(std::min(b, f.pcm.data.size())));
      f.offset = from;
    }
    return true;
  }
  case SourceKind::YouTube: {
    // The head of the audio stream (Opus), cut short by closing the pipe: MUSIC asks for the larger
    // stream, VOICES for the leanest one, which reaches several times further into a long talk.
    // ONE-SHOTS need far less: a minute of attacks.
    const size_t limit = c.oneShot ? 1500000 : mode == HarvestMode::Music ? 3500000 : 4500000;
    std::string bytes;
    if (!cx.ytdlp->run({"--no-playlist", "-f", mode == HarvestMode::Music ? "251/250/249" : "249/250/251", "-o", "-", c.url}, bytes, limit, 150, cx.cancel, error))
      return false;
    const double available = webmSeconds(bytes);
    if (available < 8) { error = "TOO SHORT"; return false; }
    // Somewhere inside: past an opening (applause, a host's introduction) when there is room.
    const double window = std::min(seconds, available);
    const double lead = std::min(available - window, mode == HarvestMode::Voices ? 25.0 : 4.0);
    const double from = lead + rng.uniform() * std::max(0.0, available - window - lead);
    f.offset = from;
    f.url = c.url;
    return decodeWebmOpus(bytes, from, window, f.pcm, error);
  }
  case SourceKind::Archive: {
    std::string text;
    Json j;
    if (!cx.http->text("https://archive.org/metadata/" + urlEncode(c.id), text, 4 << 20, error) || !parseJson(text, j)) { if (error.empty()) error = "ARCHIVE FAILED"; return false; }
    const std::string server = j["server"].str(), dir = j["dir"].str();
    struct File { std::string name; double length; long long size; };
    std::vector<File> files;
    const Json &list = j["files"];
    for (size_t i = 0; i < list.size(); ++i) {
      const std::string format = list[i]["format"].str(), name = list[i]["name"].str();
      if (format.find("MP3") == std::string::npos) continue;
      const double length = parseDuration(list[i]["length"].str());
      const long long size = (long long)list[i]["size"].num();
      if (c.oneShot ? (length < 0.2 || length > 3600 || size < 2000) : (length < (mode == HarvestMode::Music ? 45 : 90) || length > 4 * 3600 || size < 200000)) continue;
      files.push_back({name, length, size});
    }
    if (files.empty() || server.empty()) { error = "NO AUDIO"; return false; }
    const File &file = files[size_t(rng.below(int(files.size())))];
    const double rate = double(file.size) / file.length;              // bytes per second
    const double window = std::min(seconds, file.length);
    const long long want = (long long)(window * rate) + 32000;
    const double room = std::max(0.0, file.length - window);
    const double lead = c.oneShot ? 0.0 : std::min(room, mode == HarvestMode::Voices ? 20.0 : 3.0);
    const double at = lead + rng.uniform() * (room - lead);
    f.offset = at;
    // A short sound effect: the whole file, from its first byte (no range, no skipped frames).
    if (c.oneShot && file.length <= seconds) { f.offset = 0; return fetchMp3(cx, "https://" + server + dir + "/" + encodePath(file.name), 0, file.size + 1, file.length + 1, 0, f, error); }
    return fetchMp3(cx, "https://" + server + dir + "/" + encodePath(file.name), (long long)(at * rate), want, window, 0, f, error);
  }
  case SourceKind::Podcast: {
    std::string xml;
    if (!cx.http->text(c.url, xml, 6 << 20, error)) return false;
    auto episodes = parseFeed(xml);
    episodes.erase(std::remove_if(episodes.begin(), episodes.end(), [](const Episode &e) { return e.seconds > 0 && e.seconds < 240; }), episodes.end());
    if (episodes.empty()) { error = "NO EPISODES"; return false; }
    const Episode &e = episodes[size_t(rng.below(int(episodes.size())))];
    const double rate = e.bytes > 0 && e.seconds > 0 ? double(e.bytes) / e.seconds : 16000;
    const double window = seconds;
    const long long want = (long long)(window * rate) + 32000;
    long long from = 0;
    // Into the middle of the episode, past the opening and its advertisements.
    if (e.bytes > want * 3) from = (long long)((0.12 + 0.76 * rng.uniform()) * double(e.bytes - want));
    f.offset = from / rate;
    return fetchMp3(cx, e.url, from, want, window, from ? 0 : 60, f, error);
  }
  case SourceKind::Radio: {
    // Live: what is on air now. Streams deliver a burst, then real time; the wait is bounded.
    const double kbps = c.bitrate > 0 ? c.bitrate : 128;
    const long long want = (long long)(std::min(seconds, 40.0) * kbps * 125);
    Http &h = *cx.http;
    const int idle = h.idleSeconds;
    h.idleSeconds = 8;
    std::string body;
    HttpReply reply;
    const auto start = std::chrono::steady_clock::now();
    h.get(c.url, {}, [&](const char *p, size_t n) {
      body.append(p, n);
      return body.size() < size_t(want) && std::chrono::steady_clock::now() - start < std::chrono::seconds(32);
    }, reply);
    h.idleSeconds = idle;
    if (body.size() < 100000) { error = reply.error.empty() ? "STATION SILENT" : reply.error; return false; }
    f.url = c.url;
    f.offset = 0;
    return decodeMp3(body, 0, seconds, f.pcm, error);
  }
  case SourceKind::Station: {
    // Live too, for MUSIC: a burst, then real time. `seconds` of sound, waited for a little less long.
    const double kbps = c.bitrate > 0 ? c.bitrate : 128;
    const size_t want = size_t(seconds * kbps * 125);
    Http &h = *cx.http;
    const int idle = h.idleSeconds;
    const std::string agent = h.agent;
    h.idleSeconds = 8;
    h.agent = StationAgent;
    IcyReader icy;
    HttpReply reply;
    const auto start = std::chrono::steady_clock::now();
    const auto wait = std::chrono::duration<double>(std::max(10.0, seconds - 8));
    h.get(c.url, {"Icy-MetaData: 1"}, [&](const char *p, size_t n) {
      icy.interval = size_t(reply.titleEvery);
      icy.feed(p, n);
      return icy.audio.size() < want && std::chrono::steady_clock::now() - start < wait;
    }, reply);
    h.idleSeconds = idle;
    h.agent = agent;
    // Ten seconds of sound at least.
    if (icy.audio.size() < size_t(std::min(80000.0, kbps * 1250))) { error = reply.error.empty() ? "STATION SILENT" : reply.error; return false; }
    f.url = c.url;
    f.offset = 0;
    f.author = c.credit;
    for (auto &t : icy.titles) f.playing += (f.playing.empty() ? "" : " / ") + t;
    return c.aac ? decodeAac(icy.audio, 0, seconds, f.pcm, error) : decodeMp3(icy.audio, 0, seconds, f.pcm, error);
  }
  default: error = "?"; return false;
  }
}

// ---- what anybody may use
namespace {
std::string plainWords(const Json &j) {   // one line, whatever it was; at most 160 bytes, and no character cut in two
  std::string all; if (j.type == Json::Array) for (size_t i = 0; i < j.size(); ++i) all += (i ? " " : "") + j[i].str(); else all = j.str();
  std::string out; for (unsigned char c : all) { if (c < 32 || c == 127 || c == ' ') { if (!out.empty() && out.back() != ' ') out += ' '; } else out += char(c); }
  if (out.size() > 160) { size_t n = 160; while (n && (static_cast<unsigned char>(out[n]) & 0xc0) == 0x80) --n; out.resize(n); } while (!out.empty() && out.back() == ' ') out.pop_back(); return out;
}
bool freeEntry(const std::string &kind, const Json &d) {   // all that LibriVox's volunteers read they give to the public domain, whether its page says so or not
  if (kind == "voice") { const Json &c = d["collection"]; if (c.type == Json::Array) { for (size_t i = 0; i < c.size(); ++i) if (c[i].str() == "librivoxaudio") return true; } else if (c.str() == "librivoxaudio") return true; }
  return freeLicence(plainWords(d["licenseurl"]));
}
bool archiveId(const std::string &s) { if (s.empty() || s.size() > 120) return false; for (unsigned char c : s) if (!std::isalnum(c) && c != '_' && c != '.' && c != '-') return false; return true; }
}
bool freeLicence(const std::string &address) {
  std::string s; for (unsigned char c : address) s += char(std::tolower(c)); for (const char *p : {"https://", "http://"}) if (s.rfind(p, 0) == 0) { s = s.substr(std::string(p).size()); if (s.rfind("www.", 0) == 0) s = s.substr(4);
      for (const char *q : {"creativecommons.org/publicdomain/mark/", "creativecommons.org/publicdomain/zero/", "creativecommons.org/licenses/publicdomain"}) if (s.rfind(q, 0) == 0) return true;
      const std::string by = "creativecommons.org/licenses/by/"; return s.rfind(by, 0) == 0 && s.size() > by.size() && std::isdigit(static_cast<unsigned char>(s[by.size()])); }
  return false;
}
bool freeForAll(const std::string &words) {
  // '^': a word begins there; '$': it ends there
  static const char *const no[] = {"hitler", "nazi", "fascis", "jihad", "^isis$", "terror", "massacre", "genocid", "holocaust", "auschwitz", "murder", "suicid", "^rape", "porn", "erotic", "^sex", "nude", "kkk", "klan", "racis", "execution", "torture", "sermon", "preach", "^bible", "^biblia", "^bibel", "testament", "apost", "ap\xc3\xb3st", "evangel", "evang\xc3\xa9l", "epistle", "psalm", "catechis", "quran", "koran", "gospel", "crypto", "forex", "asmr", "hypnos", "conspirac", "vaccin", "test upload", "deleted", "remix", "album", "concert", "orchestra", "^band$", "^song$", "^songs$", "^music$", "^dj$"};
  std::string s; for (unsigned char c : words) s += char(c < 128 ? std::tolower(c) : c); auto letter = [&](size_t k) { const unsigned char c = static_cast<unsigned char>(s[k]); return std::isalnum(c) || c == '_' || c > 127; };
  for (const char *n : no) { std::string w = n; const bool first = w[0] == '^', last = w.back() == '$'; if (first) w.erase(0, 1); if (last) w.pop_back(); for (size_t k = s.find(w); k != std::string::npos; k = s.find(w, k + 1)) if (!(first && k && letter(k - 1)) && !(last && k + w.size() < s.size() && letter(k + w.size()))) return false; }
  return true;
}
std::string freeQuery(const std::string &kind, const std::string &term) {
  if (kind == "voice") {
    static const struct { const char *name, *codes; } tongues[] = {{"Italian", "ita"}, {"French", "fre OR fra"}, {"German", "ger OR deu"}, {"Spanish", "spa"}, {"Portuguese", "por"}, {"Russian", "rus"}, {"Polish", "pol"}, {"Dutch", "dut OR nld"}, {"Greek", "gre OR ell"}, {"Finnish", "fin"}, {"Japanese", "jpn"}, {"Chinese", "chi OR zho"}, {"Latin", "lat"}, {"Hebrew", "heb"}, {"Arabic", "ara"}, {"Hungarian", "hun"}, {"Esperanto", "epo"}, {"Ukrainian", "ukr"}, {"Swedish", "swe"}, {"Danish", "dan"}, {"Czech", "cze OR ces"}, {"English", "eng"}};
    const size_t at = term.find(' '); const std::string tongue = term.substr(0, at), about = at == std::string::npos ? "" : term.substr(at + 1); std::string q = tongue; for (const auto &t : tongues) if (tongue == t.name) q += std::string(" OR ") + t.codes;
    return "collection:librivoxaudio AND language:(" + q + ")" + (about.empty() ? "" : " AND subject:(\"" + about + "\")");
  }
  return "mediatype:audio AND (collection:radio-aporee-maps OR subject:(\"field recording\" OR \"field recordings\" OR soundscape)) AND (title:(\"" + term + "\") OR subject:(\"" + term + "\")) AND licenseurl:(*publicdomain* OR *\\/by\\/*)";
}
std::vector<FreeSound> readFree(const Json &answer, const std::string &kind) {
  std::vector<FreeSound> v; const Json &docs = answer["response"]["docs"];
  for (size_t i = 0; i < docs.size(); ++i) { const Json &d = docs[i]; FreeSound s; s.id = d["identifier"].str(); s.title = plainWords(d["title"]); s.who = plainWords(d["creator"]); s.licence = plainWords(d["licenseurl"]); if (archiveId(s.id) && freeEntry(kind, d) && freeForAll(s.title)) v.push_back(s); }
  return v;
}
std::vector<FreeSound> searchFree(const SourceContext &cx, const std::string &kind, const std::string &term, std::string &error) {
  auto ask = [&](int page, Json &j) { std::string text, url = "https://archive.org/advancedsearch.php?q=" + urlEncode(freeQuery(kind, term)); for (const char *f : {"identifier", "title", "creator", "licenseurl", "collection"}) url += std::string("&fl%5B%5D=") + f; return cx.http->text(url + "&rows=40&page=" + std::to_string(page) + "&output=json", text, 1 << 20, error) && parseJson(text, j); };
  Json j; if (!ask(1, j)) { if (error.empty()) error = "ARCHIVE FAILED"; return {}; } const int pages = std::min(15, (int(j["response"]["numFound"].num()) + 39) / 40); if (pages > 1) if (const int n = 1 + cx.rng->below(pages); n > 1) { Json k; if (ask(n, k)) j = k; }
  auto v = readFree(j, kind); for (size_t k = v.size(); k > 1; --k) std::swap(v[k - 1], v[size_t(cx.rng->below(int(k)))]); if (v.empty()) error = "NOTHING FOUND"; return v;
}
bool fetchFree(const SourceContext &cx, FreeSound &s, const std::string &kind, double seconds, Fetched &f, std::string &error) {
  if (!archiveId(s.id)) { error = "NO SUCH THING"; return false; } const bool voice = kind == "voice", shot = kind == "shot"; std::string text; Json j;
  if (!cx.http->text("https://archive.org/metadata/" + s.id, text, 6 << 20, error) || !parseJson(text, j)) { if (error.empty()) error = "ARCHIVE FAILED"; return false; }
  const Json &meta = j["metadata"]; if (!freeEntry(kind, meta) || !freeForAll(plainWords(meta["title"]))) { error = "NOT FREE"; return false; }
  const Json &subject = meta["subject"]; if (subject.type == Json::Array) { for (size_t i = 0; i < subject.size(); ++i) if (!freeForAll(subject[i].str())) { error = "NOT FOR THIS"; return false; } } else if (!freeForAll(subject.str())) { error = "NOT FOR THIS"; return false; }
  struct File { std::string name; double length; long long size; }; std::vector<File> files, better; const Json &list = j["files"];
  for (size_t i = 0; i < list.size(); ++i) { if (list[i]["format"].str().find("MP3") == std::string::npos || list[i]["private"].str() == "true" || list[i]["private"].boolean) continue; const double length = parseDuration(list[i]["length"].str()); const long long size = (long long)list[i]["size"].num(); if (length < (shot ? 1 : voice ? 90 : 12) || length > 4 * 3600 || size <= 8000) continue; files.push_back({list[i]["name"].str(), length, size}); if (double(size) / length > 12000) better.push_back(files.back()); }
  if (voice && !better.empty()) files = better; if (files.empty()) { error = "NO AUDIO"; return false; }   // (the same reading is there at 64 and at 128 kbit/s)
  const File &file = files[size_t(cx.rng->below(int(files.size())))]; const double rate = double(file.size) / file.length, window = std::min(file.length, seconds), room = std::max(0., file.length - window), lead = std::min(room, voice ? 45. : 2.);   // (a reading begins by saying who reads it, and what for)
  f.offset = lead + cx.rng->uniform() * (room - lead); const long long from = (long long)(f.offset * rate), bytes = std::min<long long>({6ll << 20, (long long)(window * rate) + 32000, std::max(1ll, file.size - from)}); if (!fetchMp3(cx, "https://archive.org/download/" + s.id + "/" + encodePath(file.name), from, bytes, window, 0, f, error)) return false;
  if (const auto t = plainWords(meta["title"]); !t.empty()) s.title = t; if (s.title.empty()) s.title = s.id; if (const auto w = plainWords(meta["creator"]); !w.empty()) s.who = w; if (s.who.empty()) s.who = "unknown"; if (const auto l = plainWords(meta["licenseurl"]); freeLicence(l)) s.licence = l; else s.licence = "http://creativecommons.org/publicdomain/mark/1.0/"; s.url = "https://archive.org/details/" + s.id; return true;
}
} // namespace amalthea::harvest
