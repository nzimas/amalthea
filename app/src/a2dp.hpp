#pragma once
// A2DP source, the protocol only (no radio): AVDTP signalling (the Brick asks a speaker or headphones for an SBC sink
// and configures, opens and starts it; or answers one that connects to the Brick and does the asking itself), the RTP
// media packets, and the one SDP record a sink may look for (an A2DP source). The radio is in bluetooth.cpp; tested
// against a sink played in tests/a2dp_tests.cpp.
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>
namespace amalthea::a2dp {

constexpr uint16_t PsmAvdtp = 0x0019, PsmSdp = 0x0001;
enum Signal : uint8_t { Discover = 1, GetCapabilities, SetConfiguration, GetConfiguration, Reconfigure, Open, Start, Close, Suspend, Abort, Security,
                        GetAllCapabilities, DelayReport };
enum Message : uint8_t { Command = 0, GeneralReject = 1, Accept = 2, Reject = 3 };

// SBC as configured: one bit of each field (the A2DP codec information element's encoding).
struct SbcChoice {
  uint8_t rate = 0x20;      // 0x20 44.1 kHz, 0x10 48 kHz
  uint8_t mode = 0x01;      // 0x01 joint stereo, 0x02 stereo
  uint8_t blocks = 0x10;    // 16
  uint8_t subbands = 0x04;  // 8
  uint8_t alloc = 0x01;     // 0x01 loudness, 0x02 SNR
  int minBitpool = 2, maxBitpool = 53;
  int bitpool() const { return maxBitpool < 53 ? maxBitpool : 53; }
};

class Source {
public:
  enum class State { Idle, Discovering, Asking, Configuring, Configured, Opening, Open, Starting, Streaming, Failed };
  std::function<void(const std::vector<uint8_t> &)> send;   // a signalling packet out
  void start();                                // INT: find the sink's SBC endpoint, configure, open, start
  void receive(const uint8_t *, size_t);       // a signalling packet in
  void transportReady();                       // the media channel is open (the Brick opened it, or the sink did)
  void transportLost();
  bool wantsTransport() const { return state == State::Open && !transport && opener; }   // the Brick opens the media channel now
  bool streaming() const { return state == State::Streaming && transport; }
  State state = State::Idle;
  std::string failure;
  SbcChoice sbc;
  uint8_t remoteSeid = 0;
  static constexpr uint8_t LocalSeid = 1;
private:
  bool transport = false, opener = false, startWanted = false;
  uint8_t label = 0;
  std::vector<uint8_t> candidates;   // the sink endpoints still to ask
  void command(uint8_t signal, std::vector<uint8_t> payload);
  void reply(uint8_t lbl, uint8_t signal, uint8_t type, std::vector<uint8_t> payload = {});
  void fail(const std::string &why) { state = State::Failed; failure = why; }
  void askNext();
  std::vector<uint8_t> capabilities(bool configured) const;
};
// Choose SBC from a sink's codec information (4 bytes): 44.1 kHz (A2DP's mandatory rate), joint stereo or stereo,
// 16 blocks, 8 subbands, loudness or SNR, the bitpool in its range. False if it cannot take that.
bool chooseSbc(const uint8_t *info, SbcChoice &);

// RTP: a media packet of `count` SBC frames (the 12-byte header, the payload header, the frames).
class Rtp {
public:
  size_t pack(uint8_t *out, const uint8_t *frames, int count, int frameBytes, int samplesPerFrame);
  uint16_t sequence = 1;
  uint32_t time = 0;
};
int framesPerPacket(int mtu, int frameBytes);   // as many as the channel's MTU takes (1 .. 15)

// SDP: the answer to one request (ServiceSearch, ServiceAttribute, ServiceSearchAttribute) about the one record the
// Brick serves: an A2DP source named `name`. Empty for nonsense.
std::vector<uint8_t> sdpAnswer(const uint8_t *request, size_t n, const std::string &name = "AMALTHEA");

const char *stateName(Source::State);

} // namespace amalthea::a2dp
