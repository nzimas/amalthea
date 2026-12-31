#pragma once
// SPEAKERS (build 189, docs/SPEAKERS.md): where the sound goes, the same in every appliance.
//
// The outputs: the Brick's own (BRICK: the jack, or its speaker when nothing is plugged in; always there), the
// OUTBOX 8's eight (while one streams) and each Bluetooth speaker's two (while it plays). Each output plays a
// CHANNEL, 1 .. 16, or none (OFF); several may play the same one. The session's SPEAKERS tab sets them; an output
// not set takes its default: BRICK 1 and 2, the rest the next channels in turn (the OUTBOX's outputs, then the
// speakers as they connected). A lone Bluetooth speaker (no OUTBOX, no other speaker) plays 1 and 2 by default,
// and the Brick goes quiet, as before.
//
// The appliances play onto channels: a track's OUT (1-2, 3-4 ... or one channel), ATTIC's units at random over
// every channel there is. A track whose channels no output plays falls back to 1-2.
//
// Bluetooth plays about 0.2 s late: ALIGN delays the wired outputs to meet it (off: they play at once, and the
// Brick goes quiet wherever a Bluetooth speaker plays its channels).
#include <array>
#include <atomic>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>
namespace amalthea {
struct Canvas;

constexpr int SpeakerChannels = 16;                      // channel numbers 1 .. 16
constexpr int SpeakerBluetooth = 2;                      // speakers (as bluetooth.hpp's BluetoothSpeakers)
constexpr int SpeakerOutputs = 2 + 8 + 2 * SpeakerBluetooth;   // BRICK L R, OUTBOX 1 .. 8, the speakers' L R
enum SpeakerKind : int { SkBrick, SkOutbox, SkBluetooth };
uint32_t speakerChannelColour(int channel);              // channel 1 .. 16 (0: OFF's grey)

// ---- a track's OUT (saved by number: append only): 0 .. 7 a pair (1-2 .. 15-16), 8 .. 23 one channel (1 .. 16)
constexpr int TrackOutPairs = 8, TrackOutValues = TrackOutPairs + SpeakerChannels;
std::string trackOutName(int out);                       // "1-2", "5"
uint16_t trackOutMask(int out);                          // its channels (bit 0: channel 1)
inline int trackOutLeft(int out) { return out < TrackOutPairs ? 2 * out : out - TrackOutPairs; }    // channel index
inline int trackOutRight(int out) { return out < TrackOutPairs ? 2 * out + 1 : out - TrackOutPairs; }
// Where it plays: itself when every channel of it is there (present), else 1-2.
inline int trackOutHeard(int out, uint16_t present) { const uint16_t m = trackOutMask(out); return (m & present) == m ? out : 0; }
// The next OUT (d: -1 / +1) among those every output plays (1-2 always offered), in the order 1-2, 3-4 .. 1, 2 ..
int trackOutStep(int out, int d, uint16_t present);

// ---- the session's SPEAKERS tab
constexpr int SpeakerAlignMin = 50, SpeakerAlignMax = 500, SpeakerAlignDefault = 200, SpeakerAlignStep = 10;   // ms
struct SpeakerSettings {
  // The outputs set (their keys: "BRICK L", "OUTBOX 3", "BT 41:42:DA:4C:90:EA R"), each to a channel (0: OFF).
  std::vector<std::pair<std::string, uint8_t>> set;
  int align = 0;   // ms the wired outputs wait for Bluetooth (0: ALIGN off)
  bool operator==(const SpeakerSettings &o) const { return set == o.set && align == o.align; }
  bool operator!=(const SpeakerSettings &o) const { return !(*this == o); }
  int find(const std::string &key) const;   // its channel, or -1 when it is not set
  void assign(const std::string &key, int channel);
};
// Sessions: one line ("speakers ALIGN N KEY CHANNEL .."; keys have their spaces as '_'), and back.
std::string speakerSettingsLine(const SpeakerSettings &);
bool speakerSettingsParse(const std::string &rest, SpeakerSettings &);   // the line's words after "speakers"

// What is there (the main loop finds it).
struct SpeakerPresence {
  bool outbox = false;
  uint8_t outboxSpeakers = 0xff;   // (the device's old OUTBOX tab: an output without a speaker defaults to OFF)
  std::array<std::string, SpeakerBluetooth> btAddress{}, btName{};   // reader k playing: its address (empty: none)
};
struct SpeakerOutput {
  std::string key;      // as SpeakerSettings keeps it
  std::string device;   // "BRICK", "OUTBOX 8", the speaker's name
  std::string side;     // "L", "R", "1" .. "8"
  int kind = SkBrick, index = 0;   // the output: BRICK 0 / 1, OUTBOX 0 .. 7, Bluetooth 2 * speaker + side
  int channel = 0;      // 1 .. 16, 0 OFF
  bool set = false;     // set in the tab (else its default)
};
struct SpeakerMap {
  std::vector<SpeakerOutput> outputs;   // the BRICK's two, the OUTBOX's eight, each speaker's two (those there)
  uint16_t present = 3;    // the channels some output plays (bit 0: channel 1)
  int align = 0;           // ms (0 when no Bluetooth speaker plays, or ALIGN is off)
  int alignSet = 0;        // ALIGN as the tab sets it
  bool brickQuiet = false; // the Brick's output quiet: a Bluetooth speaker plays its channels, not aligned
  bool bluetooth = false;  // a Bluetooth speaker plays
  std::string outboxStatus;   // the OUTBOX 8's ("OS 1.00E", or what its profile does to the outputs; the main loop's)
  int channels() const { return __builtin_popcount(present); }
};
SpeakerMap speakerResolve(const SpeakerSettings &, const SpeakerPresence &);

// ---- the tab (every appliance's SESSION SETTINGS): a field an output, then ALIGN
int speakerFields(const SpeakerMap &);
void speakerStep(SpeakerSettings &, const SpeakerMap &, int field, int d);
// Drawn from y = top down: a row a device, its outputs across (each its channel, in the channel's colour, its
// level under it), then ALIGN. refined: in the REFINED look (docs/LOOK.md). meter: each output's level (SpeakerOutputs, by kind and index: speakerMeterIndex).
inline int speakerMeterIndex(int kind, int index) { return kind == SkBrick ? index : kind == SkOutbox ? 2 + index : 10 + index; }
void drawSpeakersTab(Canvas &, const SpeakerMap &, int field, uint32_t accent, const float *meter, int top = 108, bool refined = false, bool align = true);   // align: false leaves ALIGN's row out
// A track's OUT as its row shows it, from (x, y), h tall: a swatch a channel in the channel's colour, its number on it
// (grey, and PLAYS ON 1-2 beside them, when no output plays them).
void drawTrackOut(Canvas &, int out, uint16_t present, int x, int y, int h);

// ---- the audio thread
// The route it plays (the main loop publishes it): for each output its channel's index (-1: none).
struct SpeakerRoute {
  std::array<int8_t, 2> brick{{0, 1}};
  std::array<int8_t, 8> outbox{{-1, -1, -1, -1, -1, -1, -1, -1}};
  std::array<int8_t, 2 * SpeakerBluetooth> bt{{0, 1, 0, 1}};
  uint16_t present = 3;
  int alignFrames = 0;
  bool brickQuiet = false;
};
SpeakerRoute speakerRoute(const SpeakerMap &);
void speakerPublish(const SpeakerRoute &);   // main loop
SpeakerRoute speakerNow();                   // audio thread (lock-free)
uint16_t speakerPresent();                   // the channels there are, as published
// Each output's level, from the audio thread (speakerMeterIndex order).
std::array<std::atomic<float>, SpeakerOutputs> &speakerMeters();

// An appliance's tracks spread over the channels (audio thread), as GRANOLA did for the OUTBOX 8: each track's lane
// on its OUT (a pair: left and right; one channel: (L + R) / sqrt 2), the master's gain on the dry mix (its
// compressor) sample by sample, and its share of the one master DELAY and REVERB return: the part its own sends
// feed, held as long as the effect's tail rings, so a track sending nothing carries no wet and the shares add up to
// the return. Each channel through its own limiter. frames <= 512.
class SpeakerTracks {
public:
  static constexpr int MaxTracks = 16;
  struct Block {
    int frames = 0, tracks = 0;
    const float *const *lane = nullptr;   // each track's lane (stereo, interleaved) as it goes into the mix
    float gain = 1;                       // the mix's gain on the lanes
    const float *dry = nullptr;           // per frame: the master's gain on the dry mix (null: 1)
    const float *delay = nullptr, *reverb = nullptr;   // the returns as added to the mix (stereo; null: none)
    const float *delaySent = nullptr, *reverbSent = nullptr;   // each track's send this block (any measure)
    const uint8_t *out = nullptr;         // each track's OUT
    float delayTail = 2, reverbTail = 4;  // seconds
  };
  // Whether any track plays off 1-2 (else the appliance's own stereo mix is all there is).
  static bool spreads(const uint8_t *out, int tracks, uint16_t present);
  // Into chans (frames x SpeakerChannels, interleaved), cleared first.
  void mix(const Block &, float *chans, uint16_t present);
  // Each track's send measured from its lane: its mean level times the send.
  static float sent(const float *lane, int frames, float send);
private:
  std::array<float, MaxTracks> delayHeld{}, reverbHeld{}, delayShare{}, reverbShare{};
  std::array<float, SpeakerChannels> limit{};
};
} // namespace amalthea
