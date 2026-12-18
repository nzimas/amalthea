#pragma once
// OUTBOX 8 (Elektron), the platform's multichannel output (docs/OUTBOX8.md).
//
// The Outbox 8 is a class-compliant USB audio interface when a host drives it (its LED blue):
// eight outputs, 48 kHz only, 32-bit, each output playing the USB channel of the same number
// under its "Computer/Host" profile. The Brick hosts it on the bottom port (the role FX RACK
// takes for the FM1). Every appliance renders at 44.1 kHz on the codec's clock; OutboxOut
// converts to 48 kHz on the Outbox's clock through a fill-controlled windowed-sinc bridge.
//
// Its setup is SysEx on its USB MIDI port (`F0 00 20 3C 17 00 cmd <7-bit packed> F7`, from
// Elektron's web app). Only the read-only HANDSHAKE and REQUEST_CONFIG are ever sent: the Brick
// learns the OS and whether the profile plays audio on every output, and never writes flash.
#include <array>
#include <atomic>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {

constexpr int OutboxOutputs = 8, OutboxRate = 48000;
// Where a stereo source goes: 0 OFF, 1..8 one output (left and right summed), 9..12 a pair
// (1-2, 3-4, 5-6, 7-8). Sessions store the number: append only.
constexpr int OutboxOff = 0, OutboxFirstPair = 9, OutboxDestinations = 13;
std::string outboxDestinationName(int dest);   // "OFF", "3", "7-8"
uint8_t outboxDestinationMask(int dest);        // the outputs it reaches (bit 0: OUT 1)
// Adds a stereo source (interleaved) into the eight outputs (out8, interleaved) at `dest`.
// A mono output takes (L + R) / sqrt 2, so a centred source keeps its level.
void outboxAdd(const float *stereo, int frames, int dest, float *out8);

// ---- the setup protocol (pure; tests)
std::vector<uint8_t> outboxPack(const std::vector<uint8_t> &);     // Elektron's 7-bit packing
std::vector<uint8_t> outboxUnpack(const std::vector<uint8_t> &);
std::vector<uint8_t> outboxMessage(uint8_t command, const std::vector<uint8_t> &payload);
// A reply: its command (the request's + 0x40), status (0 OK) and unpacked payload. False when
// the message is not the Outbox's.
bool outboxReply(const std::vector<uint8_t> &message, int &command, int &status, std::vector<uint8_t> &payload);
struct OutboxProfile {
  bool read = false;
  std::string name;
  int audioOuts = 8;                       // outputs playing audio (the rest, from OUT 8 down, are CV)
  uint8_t stereo = 0;                      // pairs joined as stereo (bit 0: 1-2)
  std::array<uint64_t, OutboxOutputs> route{};   // each output's USB channels (bit 0: channel 1)
  std::array<int, OutboxOutputs> volume{};       // 0 .. 16383, as the web app sets it
};
// HANDSHAKE reply: {"version": "1.00E", "release": "0018", "slots":[1]}
bool outboxParseHandshake(const std::vector<uint8_t> &payload, std::string &version, std::vector<int> &slots);
// REQUEST_CONFIG reply: the slot's profile record (the web app's storage container, version 0).
bool outboxParseProfile(const std::vector<uint8_t> &payload, OutboxProfile &);
// What would keep the Brick's channels from their outputs ("" when output k plays channel k).
std::string outboxProfileProblem(const OutboxProfile &);

// The capture channels in /proc/asound/cardN/stream0 (the most any of its settings has; 0: none).
int usbCaptureChannels(const std::string &stream);

enum class OutboxState { Absent, Streaming, Error };

class OutboxOut {
  struct Impl;
  std::unique_ptr<Impl> impl;

public:
  OutboxOut();
  ~OutboxOut();
  // Render thread: eight interleaved outputs at 44.1 kHz. Never blocks.
  void push(const float *out8, int frames);
  // An appliance that offers the Outbox (GRANOLA) asks for the bottom port as a host: with no
  // computer attached for three seconds, the port turns host and powers the Outbox. Leaving
  // returns it to device mode. (FX RACK and LIFEBLOOD take the host role themselves.)
  void want(bool);
  bool present() const;   // an Outbox 8 is open and streaming
  OutboxState state() const;
  // "OS 1.00E", or what the Outbox's profile does to the outputs ("OUT 7-8 ARE CV").
  std::string status() const;
  // The bottom port, as BrickUsbRole reports it: 1 computer attached, 2 settling, 3 host, 4 error.
  int port() const;
  // SETTINGS > USB is shown: the port keeps looking without its breaks, and what is plugged in is named.
  void look(bool);
  // What is on the port, whatever it is, while looked at: its name ("" none) and what it sends ("STEREO", "6 TRACKS").
  struct Found { std::string name, detail; };
  Found found() const;
};
} // namespace amalthea
