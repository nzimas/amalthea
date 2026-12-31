#pragma once
// ARSONIST's audio (docs/ARSONIST.md): the song's transport, the six band members and the mix.
//   RHYTHM / LEAD: one or two guitarists, each six strings of the DI pack (a new note on a string stops the last, as a
//     hand does), the picking humanised, palm mutes, bends, vibrato and legato faked; each guitarist through a RIG.
//   BASS: the same on a five-string bass pack.
//   DRUMS: a sample kit (CLOSE and ROOM stems per hit), hits chosen by strength without repeats, the hats choked.
//   OBRADOR / HIVE: the firmware's synths played live. ORCHESTRA: looped choir, strings, organ, brass.
// The tracks are mixed (level, pan, width, the sends), compressed, through the master DELAY and REVERB, limited.
#include "arsonist.hpp"
#include "arsonist_pack.hpp"
#include "fx_source.hpp"
#include <atomic>
#include <memory>
#include <string>
namespace amalthea {
class StudioRecorder;

// The packs, loaded once (they are mapped, not read): the guitar, the bass, the kits, the orchestra.
struct ArsonistPacks {
  std::shared_ptr<ArsPack> guitar, bass, choir, strings, organ, brass;
  std::array<std::shared_ptr<ArsPack>, ArsonistKits> kit{};
  std::string missing;   // the packs not found ("" all there)
  bool any() const { return guitar || bass || kit[0] || kit[1] || kit[2]; }
};
// Where the packs live: $ARSONIST_PACKS, else the card's AMALTHEA/ARSONIST.
std::string arsonistPackDir();
std::shared_ptr<ArsonistPacks> arsonistLoadPacks(const std::string &dir);

// The last callback's timings, in seconds (the tools'): all of it, the members' share (waiting for the last one
// included), and each member's own render time.
struct ArsonistProfile { double total = 0, tracks = 0; std::array<double, ArsonistTracks> track{}; uint64_t starved = 0;
                         std::array<uint64_t, ArsonistTracks> fired{}; };   // fired: the notes each member has been given so far   // starved: voice-chunks silent so far (their samples not yet read)
class ArsonistAudio : public FxTrackSource {
 public:
  ArsonistAudio();
  ~ArsonistAudio() override;
  // Main thread, with the audio thread kept out (audio_door.hpp): all it holds is let go; and made again, blank.
  void rest();
  void wake();
  void activate(bool);
  bool active() const { return enabled.load(std::memory_order_acquire); }
  void setPacks(std::shared_ptr<ArsonistPacks>);
  // UI thread: what to play. Whatever must be built (a rig whose pedals changed, a synth) is built here, off the
  // audio thread, and handed over with the state.
  void submit(const ArsonistState &);
  // What the audio is doing (the section, the step, meters, the strings sounding) into the state.
  void report(ArsonistState &);
  // Audio thread: the whole mix, stereo interleaved, limited. chans (SPEAKERS, else null): when a member plays off 1-2,
  // every channel as the members' OUTs place them (speakers.hpp), and true.
  bool render(float *out, int frames, float *chans = nullptr);
  // PARLIAMENT (build 159): the eight members' lanes, placed, before the master (which is the host's); their sends.
  void tracks(float (*lanes)[512], int frames) override;
  void sends(float *delay, float *reverb, int frames) override;
  void sendLevels(float *delay, float *reverb) override;
  void hold(uint32_t mask) override;
  void trim(const float *gain) override;
  int inputs() const override { return ArsonistTracks; }
  void setRecorder(StudioRecorder *);
  bool running() const;
  ArsonistProfile profile() const;   // the transport moving (audio thread's view)
  struct Impl;
 private:
  std::unique_ptr<Impl> impl;
  StudioRecorder *recorder = nullptr;   // (kept while it rests)
  std::atomic<bool> enabled{false};
};

// What the UI thread sends the audio (build 155). AUTOMATIC: the state, as it changes. MANUAL's song of snapshots:
// the row playing's sound at once (a cue, or stopped), then the next row's, waiting in the audio for the song to get
// there: each row plays its snapshot's members from its first note.
struct ArsonistFeed { uint64_t revision = ~0ull; int sentFor = -2, sentHeld = -2; uint32_t cue = ~0u; bool manual = false; };
void arsonistFeed(ArsonistAudio &, const ArsonistState &, ArsonistFeed &);
// Offline (tools/arsonist_render, tests): the song rendered start to end (or `seconds`), into stereo.
void arsonistRenderOffline(const ArsonistState &, std::shared_ptr<ArsonistPacks>, double seconds, std::vector<float> &stereo);
} // namespace amalthea
