#pragma once
// CORPUS (docs/research/CORPUS.md): new instruments bred out of HARVESTER's samples. This is the part that hears and
// makes: it measures a recording, takes parents apart, and renders notes of a creature. All of it works off the audio
// thread. No screen, no session, no card: files come in as float stereo at 44.1 kHz.
//   GRAFT  the attack of one, the body of another (one note sieved out of it), the noise of a third: one envelope over
//          the three, one filter that closes with it
//   BODY   the resonances of one, tuned to the note, set going by another recording
//   GESTURE  one recording's loudness and brightness, never its sound, lead pieces of others joined with care
//   SPLICE   rough cuts between recordings, on purpose
#include "harvest_dsp.hpp"
#include <array>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>
namespace amalthea::corpus {
constexpr int Rate = 44100;
struct Stereo {
  std::vector<float> l, r;
  size_t size() const { return l.size(); }
  void resize(size_t n) { l.resize(n); r.resize(n); }
};
constexpr int ColourBands = 24;
using Colour = std::array<float, ColourBands>;   // dB in each band about their mean: tone colour without level
float colourDistance(const Colour &, const Colour &);   // dB, RMS over the bands

// ---- what a recording is worth
struct Hit { float at = 0, rise = 0, level = 0; };        // seconds; dB from the 60 ms before it to its first 40 ms; dB
struct Held {                                              // a stretch where something sounds steadily
  float at = 0, seconds = 0, hz = 0;                       // hz: its strongest note
  float confidence = 0;                                    // share of its energy that belongs to that note, 0 .. 1
  float steady = 0;                                        // how evenly that note is there throughout, 0 .. 1
  int partials = 0;float slope = 0;                        // its overtones: how many, how steeply they fall (dB an octave)
  float level = 0;Colour colour{};
};
struct Air { float at = 0, seconds = 0, noise = 0, level = 0;Colour colour{}; };   // noise: 0 .. 1
// A piece between two changes. `first` and `last`: the sound at its edges, in dB, level included, for judging a join.
struct Unit { float at = 0, seconds = 0, level = 0, bright = 0, noise = 0, hz = 0, confidence = 0;Colour colour{}, first{}, last{}; };   // bright: octaves over 1 kHz
struct Material {
  std::string name;
  float seconds = 0;
  std::vector<Hit> hits;
  std::vector<Held> held;
  std::vector<Air> air;
  std::vector<Unit> units;
  Colour colour{};
};
Material measure(const Stereo &, const std::string &name);
struct Note { float hz = 0, confidence = 0;int partials = 0;float slope = 0; };   // slope: dB an octave
Note noteOf(const std::vector<float> &mono, size_t from, size_t frames, float low = 50, float high = 1000);

// ---- recipes
enum Method : uint8_t { Graft, Body, Gesture, Splice, Methods };
const char *methodName(int method);
struct Recipe {
  const char *name;
  Method method;
  bool sustains;
  float attack, decay, sustain, release;   // the one envelope: seconds, seconds, 0 .. 1, seconds
  float hit, body, air;                    // GRAFT: levels of the three; BODY: strike, rub, the bare exciter
  float hitSeconds;
  float open, close;                       // the filter, in multiples of the note: at the top of the envelope, at its foot
  float leak;                              // GRAFT: what the sieve lets through beside the note
  float ring, damp;                        // BODY: seconds the note rings (-60 dB); how much sooner its overtones die
  float pull;                              // BODY: overtones drawn to whole multiples, 0 .. 1
  float low, high;                         // register, Hz, of its middle note
  float piece = 0;int pieces = 0;          // GESTURE: the longest phrase, seconds; SPLICE: how long a cut is, and how many
};
const std::vector<Recipe> &recipes();

// ---- a creature
struct Part { int file = -1, index = -1; };                // the file, and which hit / held / air of it
enum Role : uint8_t { Attack, Main, Noise, Roles };       // what may be locked, or bred alone. GESTURE: who leads, home, the pieces; SPLICE: the first cut, home, the cuts
const char *roleName(int method, int role);
struct Creature {
  int recipe = 0;
  Part a, b, c;                                            // attack, exciter or leader (its unit); body; air
  std::vector<Part> pieces;                                // GESTURE, SPLICE: the units, in order
  uint32_t seed = 1;
  float middle = 220;                                      // Hz: the note it is most itself at
};
struct Collection { std::vector<Material> files; };
// A creature for this recipe. `locked` (a bit per Role): those parts stay as they are in `out`. false: nothing will do.
bool choose(const Collection &, int recipe, uint32_t seed, Creature &out, int locked = 0);
bool breed(const Collection &, Creature &, int role, uint32_t seed);   // one role drawn again, the rest inherited
// `frames` of a file from `from` on (both at 44.1 kHz; silence outside it).
using Loader = std::function<Stereo(int file, long from, long frames)>;

// The parents taken apart, ready to give any note.
struct Mode { float ratio = 1, gain = 0, ring = 1, pan = 0; };
struct Voice {
  Recipe recipe{};
  uint32_t seed = 1;
  float bodyHz = 0, middle = 220;
  Stereo hit, body, air;                                   // body and air run on for ever: read round, joined
  std::vector<Mode> modes;
  struct Piece { Stereo sound;float hz = 0;long start = 0, frames = 0;bool attack = false; };   // sound: 60 ms more at both ends
  std::vector<Piece> pieces;long phrase = 0;               // GESTURE, SPLICE
  std::vector<float> loud, bright;                         // GESTURE: its leader, a value every 10 ms (0 .. 1; octaves from its middle)
};
Voice prepare(const Collection &, const Creature &, const Loader &);
Stereo render(const Voice &, float hz, float seconds, float velocity = 1, int roles = 7);   // held for `seconds`, then its release

// ---- CURATION
struct Verdict {
  float cents = 0, confidence = 0, clicks = 0, quiet = 0, rise = 0, novelty = 0, score = 0;
  Colour colour{};
  const char *refused = nullptr;                           // nullptr: good
};
Verdict judge(const Voice &, const Stereo &note, float hz, const std::vector<Colour> &parents);
Colour colourOf(const std::vector<float> &mono, size_t from, size_t frames);
std::vector<float> mono(const Stereo &);
} // namespace amalthea::corpus
