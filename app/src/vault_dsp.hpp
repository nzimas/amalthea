#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's audio (docs/VAULT.md). A machine's ENGINE makes the sound, 32 frames at a time; VaultAudio is all around it:
// MIDI from Bluetooth and USB, placed in the block when it came (no jitter of a whole block), the key filter, the sequence
// (vault_seq.hpp) or the phrase PLAY is heard with, the controls on their way from the panel and from the CCs, the master DELAY and REVERB, the limiter.
#include "fx_source.hpp"
#include "midi_port.hpp"
#include "vault.hpp"
#include <array>
#include <atomic>
#include <memory>
#include <mutex>
namespace amalthea {
class StudioRecorder;
constexpr int VaultBlock = 32;
constexpr float VaultRate = 44100.f, VaultControlRate = VaultRate / VaultBlock;

// What a machine is played with. One thread (the audio's); nothing here allocates or waits.
struct VaultEngine {
  virtual ~VaultEngine() = default;
  virtual void set(int param, float v, bool now) = 0;          // a control, 0 .. 1 (now: no gliding there)
  virtual void on(int key, float note, float velocity) = 0;    // key: which note it is, for all that follows (channel * 128 + number)
  virtual void off(int key, float velocity) = 0;
  virtual void touch(int key, float pressure) = 0;             // polyphonic pressure (key -1: every note's)
  virtual void bend(int key, float semis) = 0;                 // likewise
  virtual void slide(int key, float v) { (void)key; (void)v; } // MPE's CC 74
  virtual void wheel(float v) = 0;                             // CC 1
  virtual void expression(float v) = 0;                        // CC 11 and CC 7 together
  virtual void sustain(bool) = 0;
  virtual void portamento(bool) = 0;                           // the pedals: CC 64, 65, 66
  virtual void sostenuto(bool) = 0;
  virtual void quiet() = 0;                                    // every voice ended at once (ALL SOUND OFF)
  virtual void letGo() = 0;                                    // every key up (ALL NOTES OFF)
  virtual void clear() = 0;                                    // as just switched on
  virtual void beat(double sixteenth, float bpm) { (void)sixteenth; (void)bpm; }   // before a block: where the music is, in sixteenths since PLAY (under 0: stopped), and its tempo
  virtual void voices(int most) { (void)most; }                // before it is played, never on the audio thread: a host with little room (GRANOLA's tracks); an engine whose cost goes by its voices keeps to about so many
  virtual void sound(int place, const VaultSound *s) { (void)place; (void)s; }   // a sound of the player's (null: none); the host keeps it until another has come
  virtual void key(int mask, int root) { (void)mask; (void)root; }   // the key the music is in, a bit a semitone from its root, for an engine that tunes by it
  virtual void settle() {}                                     // after clear(), never on the audio thread: what an engine takes its time over once its controls are set, done at once
  virtual bool render(float *l, float *r) = 0;                 // VaultBlock frames; false: silent
  virtual void view(VaultState::View &) const = 0;
};
std::unique_ptr<VaultEngine> vaultEngine(int machine);
std::unique_ptr<VaultEngine> vaultCs80Engine();
std::unique_ptr<VaultEngine> vaultArp2600Engine();
std::unique_ptr<VaultEngine> vaultBiofieldEngine();
std::unique_ptr<VaultEngine> vaultSynclavierEngine(int voices = 32);   // (fewer: a host with little room, ATTIC's SYNCLA; one note has all it needs whatever that is)

// The phrase a recipe is heard with: notes in a pattern of steps, sixteenths, round and round.
struct VaultPhraseNote { int16_t at, length; int8_t note; uint8_t velocity; uint8_t press; };   // (press: how hard it is leant on once down)
struct VaultPhrase { const VaultPhraseNote *note = nullptr; int notes = 0, length = 64; };
const VaultPhrase &vaultPhrase(int machine, int recipe);
const VaultPhrase &vaultCs80Phrase(int recipe);
const VaultPhrase &vaultArp2600Phrase(int recipe);
const VaultPhrase &vaultBiofieldPhrase(int recipe);
const VaultPhrase &vaultSynclavierPhrase(int recipe);

// Machines more, after the others. vault_more.cpp has none; an app may link another vaultMore() in that file's place.
struct VaultLook;
struct VaultMore {
  const VaultMachine &(*machine)(); std::unique_ptr<VaultEngine> (*engine)(); const VaultPhrase &(*phrase)(int recipe); const VaultLook *look;
  bool (*there)(); const std::vector<std::string> &(*faults)();   // it can sound; what is wrong in its recipes
};
const VaultMore *vaultMore(int k = 0);   // the k-th of them (null: no more)

// MIDI as a synthesizer of its own hears it: channels, RPN, NRPN (14 bits), MPE, the key filter. With every channel heard
// a channel's bend and pressure are its own notes' alone: a sequencer that gives each note a channel (OXI One MkII's CHANNEL
// MULTIPLEX) bends and leans on them one by one, with nothing to set.
class VaultEar {
 public:
  void setup(const VaultMidi &m, int scale, int root);          // (audio thread)
  void hear(const MidiEvent &, VaultEngine &);
  void reset() { heldFrom.fill(-1); count.fill(0); rpn.fill(0x3fff); nrpn.fill(0x3fff); bank.fill(0); range.fill(-1); byNrpn.fill(false); dataMsb.fill(0); bendOf.fill(0); newest = -1; volume = expression = 1; bendNow = touchNow = 0; }
  // the controls it moved, newest value each: what the host hands on to the engine's glide and to the panel
  struct Move { uint16_t param; float v; };
  std::array<Move, 64> moves{}; int moved = 0;
  int learned = -1, program = -1; uint32_t events = 0; int lastChannel = 0, lastNote = -1;
  float bendNow = 0, volume = 1, expression = 1; float touchNow = 0;
  std::array<float, VaultParamsMax> value{}, start{}; std::array<bool, VaultParamsMax> caught{};   // (PICKUP: where each control stands)
  int params = 0;
  int octave = 0;                                               // OCTAVE: a note's pitch, not which note it is
  float sounds(int note) const { int n = note + 12 * octave; while (n > 127) n -= 12; while (n < 0) n += 12; return float(n); }
  int keyed(int note) const;                                    // a note held to the key
 private:
  void control(int channel, int cc, int v, VaultEngine &);
  void data(int channel, int v14, VaultEngine &);
  void press(int channel, float v, VaultEngine &);
  void each(int channel, VaultEngine &, void (*)(VaultEngine &, int key, float), float);   // every key sounding on a channel (master: all)
  void move(int param, float v, bool take);
  VaultMidi m; int scale = -1, root = 0; std::array<int16_t, 128> who{};   // who[cc]: its control
  std::array<int16_t, 16 * 128> heldFrom{}; std::array<uint8_t, 16 * 128> count{};   // a key's note as it sounded, how many keys hold it there
  std::array<int, 16> rpn{}, nrpn{}, bank{}, range{}; std::array<bool, 16> byNrpn{}; std::array<uint8_t, 16> dataMsb{};   // (a channel each)
  std::array<float, 16> bendOf{}; int newest = -1; bool mpe = false;
 public:
  VaultEar() { reset(); who.fill(-1); }
};

class FxAudio;
class VaultAudio {
 public:
  VaultAudio();
  ~VaultAudio();
  // ---- main thread
  // Main thread, with the audio thread kept out (audio_door.hpp): all it holds is let go; and made again, blank.
  void rest();
  void wake();
  void activate(bool on) { enabled.store(on, std::memory_order_release); }
  bool active() const { return enabled.load(std::memory_order_acquire); }
  void restart();                                     // another machine, or the same just taken from the shelf: all silent
  // the panel as it stands, the MIDI, the sequence, the level; only what changed travels. scale, root: the key filter's (-1
  // OFF); keyScale, keyRoot: the sequence's where the filter is off (a seat: PARLIAMENT's; -1: its own)
  void submit(const VaultState &, int scale, int root, int keyScale = -1, int keyRoot = 0);
  void transport(bool playing) { playingWant.store(playing, std::memory_order_relaxed); }
  void setTempo(float bpm) { tempo.store(bpm, std::memory_order_relaxed); }
  void report(VaultState &);
  uint64_t notes() const;                             // every note its sequence or phrase has begun
  int64_t lastNote() const;                           // frames from PLAY (or the bar it came in on) to the last of them
  void setHosted(bool h) { hosted = h; }
  void setMidiPort(MidiPort *p) { port.store(p, std::memory_order_release); }
  void setRecorder(StudioRecorder *r) { recorder.store(r, std::memory_order_release); }
  void setLifeblood(FxAudio *);                       // standalone: the network it plays through (null: none), whose source is
  FxTrackSource *source();                            // the synthesizer alone, before REVERB
  // ---- audio thread
  void gate(bool open) { gateOpen.store(open, std::memory_order_relaxed); }
  void hear(const MidiEvent *, const int *at, int n);  // (seats: the rack's; frames from the block's start)
  bool render(float *out, int frames, float *chans = nullptr);
  float seatLevel() const { const float l = level.load(std::memory_order_relaxed); return l * l * 1.5625f; }
 private:
  struct Impl;
  std::unique_ptr<Impl> impl;
  std::atomic<bool> enabled{false}, gateOpen{true}, playingWant{false};
  std::atomic<float> level{.8f}, tempo{100};
  std::atomic<StudioRecorder *> recorder{nullptr};
  std::atomic<MidiPort *> port{nullptr};
  bool hosted = false;
};
// What has come in since the last block, from Bluetooth and USB, each with its place in this one.
struct VaultInbox { std::array<MidiEvent, 256> event{}; std::array<int, 256> at{}; int n = 0; void gather(MidiPort *, int frames); };

class VaultRackAudio : public FxTrackSource {         // PARLIAMENT's seats: each its own synthesizer, MIDI shared out by channel
 public:
  VaultRackAudio() { for (auto &u : rack) u.setHosted(true); for (auto &t : trims) t = 1; }
  VaultAudio &track(int t) { return rack[size_t(t)]; }
  void setMidiPort(MidiPort *p) { port.store(p, std::memory_order_release); }
  void rest() { for (auto &u : rack) u.rest(); gl = {}; gr = {}; lastLanes = nullptr; lastFrames = 0; }
  void wake() { for (auto &u : rack) u.wake(); }
  void activate(bool on) { for (auto &u : rack) u.activate(on); }
  void mix(int t, float pan, float delay, float reverb) { pans[size_t(t)].store(pan, std::memory_order_relaxed); delays[size_t(t)].store(delay, std::memory_order_relaxed); reverbs[size_t(t)].store(reverb, std::memory_order_relaxed); }
  void tracks(float (*lanes)[512], int frames) override;
  int inputs() const override { return VaultRackTracks; }
  uint32_t struck() const override { return hits; }
  void hold(uint32_t mask) override { for (int t = 0; t < VaultRackTracks; ++t) rack[size_t(t)].gate(!(mask >> t & 1)); }
  void trim(const float *g) override { for (int t = 0; t < VaultRackTracks; ++t) trims[size_t(t)] = g[t]; }
  void sends(float *delay, float *reverb, int frames) override;
  void sendLevels(float *delay, float *reverb) override { for (int t = 0; t < VaultRackTracks; ++t) { delay[t] = delays[size_t(t)].load(std::memory_order_relaxed); reverb[t] = reverbs[size_t(t)].load(std::memory_order_relaxed); } }
 private:
  std::array<VaultAudio, VaultRackTracks> rack;
  std::array<std::atomic<float>, VaultRackTracks> pans{}, delays{}, reverbs{};
  std::array<float, VaultRackTracks> trims{}, gl{}, gr{};
  std::atomic<MidiPort *> port{nullptr};
  VaultInbox inbox;
  float (*lastLanes)[512] = nullptr; int lastFrames = 0; uint32_t hits = 0;
};

// Sequencers and keyboards on the USB port, while the Brick hosts it: every MIDI device there is (a hub's too), read by a
// thread of its own into the port's `usb` ring. The port is made a host by whoever asks for it (OutboxOut::want).
class UsbMidi {
 public:
  explicit UsbMidi(MidiPort &);
  ~UsbMidi();
  void want(bool);
  std::string name() const;                           // the device there, "" none
 private:
  struct Impl;
  std::unique_ptr<Impl> impl;
};
// Bytes as they come off a wire, put together into messages (running status, real time in between, SysEx passed over).
struct MidiWire {
  uint8_t status = 0, data[2]{}; int have = 0; bool sysex = false;
  bool byte(uint8_t b, MidiEvent &out);               // true: `out` is whole
};

// Offline (tests, tools): notes played into a patch, stereo, interleaved.
struct VaultPlayed { double at, length; int note; float velocity; float press = 0; };
std::vector<float> vaultRenderOffline(const VaultPatch &, const std::vector<VaultPlayed> &, double seconds, double *cpu = nullptr);
} // namespace amalthea
