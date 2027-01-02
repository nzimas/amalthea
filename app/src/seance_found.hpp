#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's found sounds (docs/SEANCE.md): places, things, and voices that read aloud, from the Internet Archive, each with who made it and
// under which licence. What is worth having is cut out with HARVESTER's analysis and kept on the card, in a store of SEANCE's own. Pieces
// are made from the store alone: seance_harvest.hpp fills it.
#include "harvest_dsp.hpp"
#include "seance.hpp"
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <vector>
namespace amalthea::seance_make {
struct Slot { const char *name, *kind; float seconds; const char *terms; bool must = true; };   // what a form asks for. kind: voice, place, shot, or one of HARVESTER's characters; terms: any of these, '|' between them
struct Span { float from = 0, to = 0; };
struct Found;
struct Speech {   // what can be heard in a voice. env: how loud, 200 a second, 0 .. 1
  std::vector<Span> vowels, hisses; std::vector<float> vowelHz, beats, endHz, midHz, loud, bright, env;   // endHz, midHz, loud, bright: a phrase each
  float at(float seconds) const { const int k = int(seconds * 200); return k < 0 || k >= int(env.size()) ? 0.f : env[size_t(k)]; }
};
struct Found {
  std::string id, slot, kind, term, title, who, licence, url, source;   // id: its files' name; source: the Archive's; slot: what a piece has it for
  std::vector<Span> phrases, words; std::vector<float> onsets; float length = 0; long long bytes = 0;
  std::shared_ptr<const SeanceSound> sound; std::shared_ptr<const Speech> speech;   // sound: only while a section is composed
  float seconds() const { return sound ? float(sound->frames) / 44100 : length; }
};
Speech listen(const Found &);
struct Cue { double at; Span q; };   // these words, at that time
std::shared_ptr<const SeanceSound> openedBy(const SeanceSound &place, const Speech &, const std::vector<Cue> &, float seconds, float close, float closeLast, bool inside, uint32_t seed);   // heard only while something is said; inside: only where nothing is
enum Mangling : int { MgSpliced, MgStutter, MgScatter, MgTurned, MgWorn, MgEchoes, MgLoop, Manglings };   // GRANOLA's MANGLER
const char *manglingName(int);
std::shared_ptr<const SeanceSound> mangled(const SeanceSound &, int kind, uint32_t seed, float seconds, int scale, const std::vector<Span> &spans = {}, float least = .06f);
bool cutFound(const harvest::Pcm &, const std::string &kind, double seconds, harvest::Rng &, Found &, std::vector<int16_t> &stereo, std::string &why);   // the best of it: its length, phrases, words and onsets; false, and why: nothing of it will do
bool foundFits(const Slot &, const Found &);
std::string foundLicence(const std::string &address);   // as it is called
std::string foundCredit(const Found &);                 // one line

// ---- the store. Its own folder, its own files: nothing else on the card is looked at, moved or removed
class FoundStore {
public:
  static constexpr long long MostBytes = 500ll << 20, LeastFree = 1ll << 30; static constexpr int MostSounds = 90;   // LeastFree: what stays free on the card, whatever the store would like
  using List = std::vector<std::shared_ptr<const Found>>;
  void place(const std::string &folder); std::string place() const;   // "": no card. Nothing is read yet
  void read();                                            // what is there (not on the main thread)
  bool known() const;                                     // it has been read
  std::shared_ptr<const List> list() const; uint64_t serial() const;   // serial: it changed
  std::shared_ptr<const Found> named(const std::string &id) const;
  std::shared_ptr<const SeanceSound> load(const std::string &id, const std::string &slot);   // for a piece: read, and noted as played
  bool keep(Found &, const std::vector<int16_t> &stereo, std::string &why);   // its id is made here
  bool room(const std::set<std::string> &spare);          // makes room for one more, by what was played longest ago and is in no piece. False: there is none to be had
  void hold(const std::string &id);                       // it is in a piece of this session, saved or not: it stays
  bool fresh(const std::string &id) const;                // no piece has had it yet
  bool had(const std::string &source) const;              // the Archive's: it has been taken once
  // for each slot one of its own, those played longest ago first; empty: one that must be there is not
  std::vector<std::shared_ptr<const Found>> choose(const std::vector<Slot> &, uint32_t seed) const;   // null: one that need not be there
private:
  mutable std::mutex m; std::string folder; uint64_t count = 1; bool seen = false; std::shared_ptr<const List> all = std::make_shared<const List>(); std::map<std::string, int> played; int plays = 0; std::set<std::string> taken, held;
};
FoundStore &foundStore();
std::set<std::string> foundIn(const std::vector<std::string> &roots);   // the sounds that saved sessions name (they are only read)

// ---- who asks for what (seance_studies.inc, seance_more.cpp)
std::vector<Slot> foundSlots(int form);   // none: not one of those forms
const std::vector<Slot> &foundGuests();   // what other forms may have a guest from
int foundForms();                         // how many of the forms can be made of what is there
}
