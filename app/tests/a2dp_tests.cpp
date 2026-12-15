// A2DP source protocol tests: the Brick against a speaker played here (both ways round), RTP, SDP.
#include "a2dp.hpp"
#include "bluetooth.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <string>
#include <vector>
using namespace amalthea;
using namespace amalthea::a2dp;
static void check(bool b, const std::string &m) { if (!b) { std::fprintf(stderr, "FAIL: %s\n", m.c_str()); std::exit(1); } }
static bool has(const std::vector<uint8_t> &v, std::vector<uint8_t> what) {
  for (size_t i = 0; i + what.size() <= v.size(); ++i) if (std::equal(what.begin(), what.end(), v.begin() + long(i))) return true;
  return false;
}

// A speaker: three endpoints (an SBC sink in use, an AAC sink, a free SBC sink), answering as a sink does.
struct Speaker {
  std::deque<std::vector<uint8_t>> toBrick;
  uint8_t sbc0 = 0x2f, sbc1 = 0xff;int minB = 2, maxB = 53;   // its SBC information: 44.1 / 48 kHz, every mode; every block, band, allocation
  bool configured = false, opened = false, started = false;std::vector<uint8_t> config;uint8_t label = 0;
  void hear(const std::vector<uint8_t> &p) {
    const uint8_t lbl = p[0] >> 4, type = p[0] & 3, sig = p[1];
    if (type != Command) return;   // (its own commands' answers: not needed here)
    auto ok = [&](std::vector<uint8_t> payload) { std::vector<uint8_t> r{uint8_t(lbl << 4 | Accept), sig};r.insert(r.end(), payload.begin(), payload.end());toBrick.push_back(r); };
    switch (sig) {
    case Discover: ok({uint8_t(1 << 2 | 2), 0x08, uint8_t(2 << 2), 0x08, uint8_t(3 << 2), 0x08}); break;   // 1 in use, 2 and 3 free
    case GetCapabilities:
      if ((p[2] >> 2) == 2) ok({0x01, 0x00, 0x07, 0x08, 0x00, 0x02, 0x80, 0x01, 0x8c, 0x84, 0x00, 0x00});   // AAC
      else ok({0x01, 0x00, 0x07, 0x06, 0x00, 0x00, sbc0, sbc1, uint8_t(minB), uint8_t(maxB)});
      break;
    case SetConfiguration: configured = true; config.assign(p.begin() + 2, p.end()); ok({}); break;
    case Open: opened = configured; ok({}); break;
    case Start: started = opened; ok({}); break;
    default: break;
    }
  }
  void command(uint8_t sig, std::vector<uint8_t> payload) {
    label = uint8_t((label + 1) & 15);
    std::vector<uint8_t> c{uint8_t(label << 4 | Command), sig};c.insert(c.end(), payload.begin(), payload.end());toBrick.push_back(c);
  }
};
static void exchange(Source &s, Speaker &k, std::vector<std::vector<uint8_t>> &fromBrick) {
  for (int round = 0; round < 50; ++round) {
    bool any = false;
    while (!fromBrick.empty()) { auto p = fromBrick.front();fromBrick.erase(fromBrick.begin());k.hear(p);any = true; }
    while (!k.toBrick.empty()) { auto p = k.toBrick.front();k.toBrick.pop_front();s.receive(p.data(), p.size());any = true; }
    if (!any) return;
  }
}

int main() {
  // ---- the Brick asks: discover, the free SBC sink's capabilities, configure, open, the media channel, start
  {
    Source s;Speaker k;std::vector<std::vector<uint8_t>> out;s.send = [&](const std::vector<uint8_t> &p) { out.push_back(p); };
    s.start();exchange(s, k, out);
    check(s.state == Source::State::Open && s.remoteSeid == 3 && s.wantsTransport(), "the free SBC sink found (the one in use and the AAC one passed over), configured and opened");
    check(k.config.size() >= 12 && (k.config[0] >> 2) == 3 && (k.config[1] >> 2) == Source::LocalSeid && k.config[8] == (0x20 | 0x01) && k.config[9] == (0x10 | 0x04 | 0x01) && k.config[11] == 53,
          "SET CONFIGURATION: 44.1 kHz, joint stereo, 16 blocks, 8 subbands, loudness, bitpool up to 53");
    check(!s.streaming(), "not streaming before the media channel is open");
    s.transportReady();exchange(s, k, out);
    check(s.streaming() && k.started && s.sbc.bitpool() == 53, "the media channel open: START, streaming");
    s.transportLost();check(!s.streaming(), "the media channel lost: not streaming");
  }
  // ---- a speaker that takes less: stereo only, a smaller bitpool
  {
    Source s;Speaker k;k.sbc0 = 0x22;k.sbc1 = 0x16;k.minB = 2;k.maxB = 35;std::vector<std::vector<uint8_t>> out;s.send = [&](const std::vector<uint8_t> &p) { out.push_back(p); };
    s.start();exchange(s, k, out);
    check(s.state == Source::State::Open && s.sbc.mode == 0x02 && s.sbc.alloc == 0x02 && s.sbc.bitpool() == 35, "stereo, SNR and bitpool 35 when that is all it takes");
  }
  // ---- a speaker without 44.1 kHz: refused
  {
    Source s;Speaker k;k.sbc0 = 0x1f;std::vector<std::vector<uint8_t>> out;s.send = [&](const std::vector<uint8_t> &p) { out.push_back(p); };
    s.start();exchange(s, k, out);
    check(s.state == Source::State::Failed && !s.failure.empty(), "no 44.1 kHz: the Brick says so");
  }
  // ---- the speaker asks (it connected to the Brick): the Brick answers as a source endpoint
  {
    Source s;std::vector<std::vector<uint8_t>> seen;s.send = [&](const std::vector<uint8_t> &p) { seen.push_back(p); };
    const std::vector<uint8_t> disc{0x10, Discover};s.receive(disc.data(), disc.size());
    check(!seen.empty() && (seen[0][0] & 3) == Accept && (seen[0][2] >> 2) == Source::LocalSeid && (seen[0][3] >> 3 & 1) == 0, "DISCOVER: one audio source endpoint");
    const std::vector<uint8_t> caps{0x20, GetCapabilities, uint8_t(Source::LocalSeid << 2)};s.receive(caps.data(), caps.size());
    check(has(seen.back(), {0x07, 0x06, 0x00, 0x00}), "GET CAPABILITIES: SBC");
    const std::vector<uint8_t> set{0x30, SetConfiguration, uint8_t(Source::LocalSeid << 2), uint8_t(5 << 2), 0x01, 0x00, 0x07, 0x06, 0x00, 0x00, 0x21, 0x15, 2, 51};
    s.receive(set.data(), set.size());
    check((seen.back()[0] & 3) == Accept && s.state == Source::State::Configured && s.remoteSeid == 5 && s.sbc.maxBitpool == 51, "SET CONFIGURATION from the speaker: accepted");
    const std::vector<uint8_t> start0{0x90, Start, uint8_t(Source::LocalSeid << 2)};
    const std::vector<uint8_t> open{0x40, Open, uint8_t(Source::LocalSeid << 2)};s.receive(open.data(), open.size());
    check(s.state == Source::State::Open && !s.wantsTransport(), "OPEN: the speaker opens the media channel itself");
    {Source q=s;std::vector<std::vector<uint8_t>> qs;q.send=[&](const std::vector<uint8_t> &p){qs.push_back(p);};q.transportReady();
     check(q.state == Source::State::Starting && !qs.empty() && qs.back()[1] == Start, "the media channel open and no START from the speaker: the Brick starts it");
     const std::vector<uint8_t> acc{uint8_t((qs.back()[0] & 0xf0) | Accept), Start};q.receive(acc.data(), acc.size());check(q.streaming(), "and streams once the speaker accepts");
     Source r=s;r.send=[](const std::vector<uint8_t>&){};r.transportReady();r.receive(start0.data(), start0.size());
     check(r.streaming(), "both start it at once: it streams");}
    const std::vector<uint8_t> start{0x50, Start, uint8_t(Source::LocalSeid << 2)};s.receive(start.data(), start.size());
    check(!s.streaming(), "START before the media channel: waits");
    s.transportReady();check(s.streaming(), "and streams once it is open");
    const std::vector<uint8_t> sus{0x60, Suspend, uint8_t(Source::LocalSeid << 2)};s.receive(sus.data(), sus.size());
    check(!s.streaming() && s.state == Source::State::Open, "SUSPEND: quiet, still open");
    const std::vector<uint8_t> odd{0x70, Security, 0x04};s.receive(odd.data(), odd.size());
    check((seen.back()[0] & 3) == GeneralReject, "anything else: a general reject");
    const std::vector<uint8_t> setBad{0x80, SetConfiguration, uint8_t(Source::LocalSeid << 2), uint8_t(5 << 2), 0x07, 0x06, 0x00, 0x00, 0x11, 0x15, 2, 51};
    Source t;std::vector<std::vector<uint8_t>> tseen;t.send = [&](const std::vector<uint8_t> &p) { tseen.push_back(p); };t.receive(setBad.data(), setBad.size());
    check((tseen.back()[0] & 3) == Reject && t.state == Source::State::Idle, "48 kHz asked for: refused (the Brick plays 44.1 kHz)");
  }
  // ---- RTP
  {
    Rtp r;uint8_t frames[240];for (int i = 0; i < 240; ++i) frames[i] = uint8_t(i);uint8_t pkt[400];
    const size_t n = r.pack(pkt, frames, 2, 120, 128);
    check(n == 13 + 240 && pkt[0] == 0x80 && pkt[1] == 0x60 && pkt[3] == 1 && pkt[12] == 2 && pkt[13] == 0 && pkt[13 + 239] == 239, "RTP: the header, the frame count, the frames");
    r.pack(pkt, frames, 2, 120, 128);check(pkt[3] == 2 && pkt[7] == 0 && pkt[6] == 1, "the next: its sequence and timestamp (256 samples on)");
    check(framesPerPacket(895, 120) == 7 && framesPerPacket(672, 120) == 5 && framesPerPacket(100, 120) == 1, "as many frames as the MTU takes");
  }
  // ---- SDP: the one record, an A2DP source
  {
    const std::vector<uint8_t> q{0x06, 0x00, 0x01, 0x00, 0x0f, 0x35, 0x03, 0x19, 0x11, 0x0a, 0x02, 0x00, 0x35, 0x05, 0x0a, 0x00, 0x00, 0xff, 0xff, 0x00};
    auto a = sdpAnswer(q.data(), q.size());
    check(a.size() > 10 && a[0] == 0x07 && a[1] == 0 && a[2] == 1, "SERVICE SEARCH ATTRIBUTE: answered");
    check(has(a, {0x19, 0x11, 0x0a}) && has(a, {0x19, 0x01, 0x00, 0x09, 0x00, 0x19}) && has(a, {0x19, 0x11, 0x0d, 0x09, 0x01, 0x03}) && has(a, {'A', 'M', 'A', 'L', 'T', 'H', 'E', 'A'}),
          "the record: A2DP source, AVDTP on PSM 25, A2DP 1.3, its name");
    const std::vector<uint8_t> avrcp{0x06, 0x00, 0x02, 0x00, 0x0f, 0x35, 0x03, 0x19, 0x11, 0x0c, 0x02, 0x00, 0x35, 0x05, 0x0a, 0x00, 0x00, 0xff, 0xff, 0x00};
    auto b = sdpAnswer(avrcp.data(), avrcp.size());
    check(b.size() == 5 + 2 + 2 + 1 && b[7] == 0x35 && b[8] == 0x00, "a remote control looked for: no record");
    const std::vector<uint8_t> ss{0x02, 0x00, 0x03, 0x00, 0x08, 0x35, 0x03, 0x19, 0x01, 0x00, 0x00, 0x05, 0x00};
    auto c = sdpAnswer(ss.data(), ss.size());
    check(c[0] == 0x03 && c[6] == 1 && c[8] == 1 && c[9] == 0x00 && c[10] == 0x01, "SERVICE SEARCH by L2CAP: the record's handle");
    const std::vector<uint8_t> sa{0x04, 0x00, 0x04, 0x00, 0x0c, 0x00, 0x01, 0x00, 0x01, 0x01, 0x00, 0x35, 0x03, 0x09, 0x00, 0x04, 0x00};
    auto d = sdpAnswer(sa.data(), sa.size());
    check(d[0] == 0x05 && has(d, {0x09, 0x00, 0x04}) && !has(d, {0x09, 0x00, 0x01}), "SERVICE ATTRIBUTE: only what was asked (the protocol list)");
    check(sdpAnswer(q.data(), 3).empty() && sdpAnswer(sa.data(), 6)[0] == 0x01, "nonsense: nothing, or an error");
  }
  // ---- the Brick's volume on what goes to the speaker
  {
    check(BluetoothAudio::gainOf(0) == 1.f && BluetoothAudio::gainOf(38) == 0.f && BluetoothAudio::gainOf(63) == 0.f && BluetoothAudio::gainOf(-1) == 1.f,
          "raw 0 loudest; 38 and beyond (0 %) silent; no codec: untouched");
    check(std::fabs(BluetoothAudio::gainOf(10) - std::pow(10.f, -11.6f / 20)) < 1e-4f, "1.16 dB a step");
    BluetoothAudio a;a.take(true);std::vector<float> one(512, 1.f), out(512);
    a.volume(0);a.push(one.data(), 256);a.pop(out.data(), 256);check(out[510] == 1.f, "at full volume: as it is");
    a.volume(10);a.push(one.data(), 256);a.pop(out.data(), 256);
    check(out[0] > .9f && std::fabs(out[510] - BluetoothAudio::gainOf(10)) < 1e-4f && out[200] < out[100], "turned down: faded to the new level over a block");
    a.volume(63);a.push(one.data(), 256);a.push(one.data(), 256);a.pop(out.data(), 256);a.pop(out.data(), 256);check(out[0] == 0.f, "at 0 %: silent");
  }
  std::printf("a2dp ok\n");
  return 0;
}
