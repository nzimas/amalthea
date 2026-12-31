#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// CORPUS, GRANOLA's sixteenth SOURCE (docs/CORPUS.md): instruments bred out of the samples HARVESTER kept. corpus_dsp.hpp
// hears and makes; here is what goes round it:
//   CorpusWish      a creature asked for: a few numbers a session keeps. Its key names the creature for ever.
//   CorpusCreature  what came of it: one instrument, a note every six semitones, each an attack and an endless middle
//   CorpusStore     one quiet thread that reads the samples, keeps what it measured, breeds what is wanted and files it
//   CorpusVoices    plays a creature
// On the card, in AMALTHEA/CORPUS: MEASURED (what each sample is worth), CREATURES (those a saved session holds; never
// deleted here), PASSING (this run's others; emptied at the next start). Samples are only ever read.
#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {
struct CorpusWish {
  uint32_t seed = 0;        // 0: none asked for
  int16_t recipe = 0;
  uint8_t locks = 0;        // the parts (a bit each) inherited from `parent`
  bool curated = true;      // CURATION as it was at the draw
  uint8_t pick = 0;         // curated: which of the brood, the best first
  uint64_t parent = 0;      // a creature's key
  uint64_t key() const;     // 0: none asked for
  bool operator==(const CorpusWish &o) const { return seed == o.seed && recipe == o.recipe && locks == o.locks && curated == o.curated && pick == o.pick && parent == o.parent; }
};
constexpr int CorpusBrood = 3, CorpusRoles = 3;
int corpusRecipes();
const char *corpusRecipeName(int);
const char *corpusMethodName(int recipe);
bool corpusSameMethod(int recipe, int other);
int corpusRecipeStyle(int);                    // the kind of line it plays (granola_synth.h's)
int corpusRecipeOctave(int);                   // its register, octaves from C3
int corpusRecipeRoles(int);                    // the parts it has: 2 or 3
const char *corpusRoleName(int recipe, int role);
int corpusDrawRecipe(uint32_t seed, int like = -1);   // any (the four ways alike often), or of `like`'s way

struct CorpusZone { int note = 0;uint32_t frames = 0, loop = 0;std::vector<int16_t> pcm; };   // stereo; loop: where the endless part begins (== frames: it plays once)
struct CorpusParent { std::string file;int index = -1; };
struct CorpusCreature {
  static constexpr int Zones = 7;
  uint64_t key = 0;CorpusWish wish;
  int recipe = 0, middle = 60;bool sustains = false;float release = .3f, middleHz = 220;uint32_t seed = 1;
  std::array<CorpusParent, CorpusRoles> part;   // the parents by role
  std::vector<CorpusParent> pieces;
  std::array<CorpusZone, Zones> zone;           // the middle one first, then outwards
  std::atomic<int> ready{0};                    // how many of them can be played: those before it never change
  bool whole() const { return ready.load(std::memory_order_acquire) >= Zones; }
  std::string parent(int role) const;           // its name, for the screen
};

class CorpusStore {
public:
  static CorpusStore &get();
  void open(const std::string &folder, const std::string &samples);   // its thread begins (again with the same: nothing)
  void open();                                  // the card's, or AMALTHEA_CORPUS's and AMALTHEA_CORPUS_SAMPLES' (tests)
  void close();
  bool letGo();                                 // GRANOLA is left: true once its thread is over and nothing is kept (ask again; a creature begun is finished first)
  void want(int slot, const CorpusWish &);      // what a track waits for (its last wish counts)
  void rest(int slot);
  std::shared_ptr<const CorpusCreature> find(uint64_t key);   // if it is here now; never waits for the card
  bool keep(const std::vector<uint64_t> &keys);  // a session names them: into CREATURES. false: one could not be moved
  struct View { int files = 0, measured = 0;bool looked = false, breeding = false, barren = false;uint64_t key = 0;float progress = 0; };   // barren: nothing can come of what there is; key, progress: the creature on its way and how far it has come, 0 .. 1
  View view();
  bool lost();                                   // since last asked: a creature a session names could not be put on the card
private:
  CorpusStore();~CorpusStore();
  struct Impl;std::unique_ptr<Impl> impl;
};

class CorpusVoices {
public:
  static constexpr int Block = 32, Voices = 8;
  CorpusVoices(std::shared_ptr<const CorpusCreature>, int capacity);   // (allocates: not on the audio thread)
  bool note(int delay, int length, int note, int velocity);
  void release();
  int active() const;
  void block(float *stereo);                    // Block frames, interleaved, written
private:
  struct Voice { const CorpusZone *zone = nullptr;double at = 0, speed = 1;float gain = 0, level = 0, fall = 1, dark = 1, l = 0, r = 0;int left = 0, wait = 0;bool dying = false; };
  struct Waiting { int delay, length, note, velocity; };
  void start(const Waiting &, int offset);
  std::shared_ptr<const CorpusCreature> creature;
  std::array<Voice, Voices + 4> voice{};
  std::vector<Waiting> waiting;size_t capacity;
};
} // namespace amalthea
