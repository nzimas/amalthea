// A2DP source, the protocol (a2dp.hpp): AVDTP 1.3 signalling, RTP, an SDP record.
#include "a2dp.hpp"
#include <algorithm>
#include <cstring>
namespace amalthea::a2dp {

const char *stateName(Source::State s) {
  switch (s) {
  case Source::State::Idle: return "IDLE"; case Source::State::Discovering: return "DISCOVERING"; case Source::State::Asking: return "ASKING";
  case Source::State::Configuring: return "CONFIGURING"; case Source::State::Configured: return "CONFIGURED"; case Source::State::Opening: return "OPENING";
  case Source::State::Open: return "OPEN"; case Source::State::Starting: return "STARTING"; case Source::State::Streaming: return "STREAMING";
  case Source::State::Failed: return "FAILED";
  }
  return "?";
}

bool chooseSbc(const uint8_t *info, SbcChoice &c) {
  if (!(info[0] & 0x20)) return false;   // 44.1 kHz (every sink must take it)
  c.rate = 0x20;
  c.mode = info[0] & 0x01 ? 0x01 : info[0] & 0x02 ? 0x02 : 0;
  c.blocks = info[1] & 0x10 ? 0x10 : 0;
  c.subbands = info[1] & 0x04 ? 0x04 : 0;
  c.alloc = info[1] & 0x01 ? 0x01 : info[1] & 0x02 ? 0x02 : 0;
  if (!c.mode || !c.blocks || !c.subbands || !c.alloc) return false;
  const int lo = std::max<int>(2, info[2]), hi = std::min<int>(250, info[3]);
  if (hi < lo) return false;
  c.minBitpool = lo; c.maxBitpool = std::min(hi, 53);
  if (c.maxBitpool < lo) c.maxBitpool = lo;
  return true;
}

void Source::command(uint8_t signal, std::vector<uint8_t> payload) {
  label = uint8_t((label + 1) & 15);
  std::vector<uint8_t> p{uint8_t(label << 4 | Command), signal};
  p.insert(p.end(), payload.begin(), payload.end());
  if (send) send(p);
}
void Source::reply(uint8_t lbl, uint8_t signal, uint8_t type, std::vector<uint8_t> payload) {
  std::vector<uint8_t> p{uint8_t(lbl << 4 | type), signal};
  p.insert(p.end(), payload.begin(), payload.end());
  if (send) send(p);
}
// The Brick's endpoint's capabilities: media transport and SBC (what it can encode: 44.1 kHz, joint stereo or stereo,
// 16 blocks, 8 subbands, either allocation); configured, the choice.
std::vector<uint8_t> Source::capabilities(bool configured) const {
  if (configured) return {0x01, 0x00, 0x07, 0x06, 0x00, 0x00, uint8_t(sbc.rate | sbc.mode), uint8_t(sbc.blocks | sbc.subbands | sbc.alloc), uint8_t(sbc.minBitpool), uint8_t(sbc.maxBitpool)};
  return {0x01, 0x00, 0x07, 0x06, 0x00, 0x00, 0x23, 0x17, 2, 53};
}

void Source::start() {
  state = State::Discovering; failure.clear(); transport = false; opener = true; startWanted = false; candidates.clear(); remoteSeid = 0;
  command(Discover, {});
}
void Source::askNext() {
  if (candidates.empty()) { fail("NO SBC SINK"); return; }
  remoteSeid = candidates.front(); candidates.erase(candidates.begin());
  state = State::Asking;
  command(GetCapabilities, {uint8_t(remoteSeid << 2)});
}
void Source::transportReady() {
  transport = true;
  if (state == State::Open && startWanted) { state = State::Streaming; startWanted = false; }   // the speaker started it already
  // the Brick starts it, whoever connected: a speaker that connected to the Brick may wait for the source (one
  // SoundMate pair opened its media channel and stayed silent for ever)
  else if (state == State::Open) { state = State::Starting; command(Start, {uint8_t(remoteSeid << 2)}); }
}
void Source::transportLost() { transport = false; if (state == State::Streaming || state == State::Starting) state = State::Open; }

void Source::receive(const uint8_t *p, size_t n) {
  if (n < 2) return;
  const uint8_t lbl = p[0] >> 4, type = p[0] & 3, packet = p[0] >> 2 & 3, signal = p[1] & 0x3f;
  if (packet != 0) return;   // (fragmented packets: none of these messages needs them)
  const uint8_t *d = p + 2;const size_t len = n - 2;
  if (type == Command) {   // the sink asks
    switch (signal) {
    case Discover: reply(lbl, signal, Accept, {uint8_t(LocalSeid << 2 | (state >= State::Configured && state != State::Failed ? 2 : 0)), 0x00}); return;   // an audio source
    case GetCapabilities: case GetAllCapabilities:
      if (len < 1 || (d[0] >> 2) != LocalSeid) { reply(lbl, signal, Reject, {0x12}); return; }   // BAD_ACP_SEID
      reply(lbl, signal, Accept, capabilities(false)); return;
    case SetConfiguration: {
      if (len < 2 || (d[0] >> 2) != LocalSeid) { reply(lbl, signal, Reject, {0x00, 0x12}); return; }
      // the categories: find the codec's
      bool ok = false;SbcChoice c;
      for (size_t at = 2; at + 2 <= len;) {
        const uint8_t cat = d[at], l = d[at + 1];
        if (at + 2 + l > len) break;
        if (cat == 0x07 && l >= 6 && (d[at + 2] >> 4) == 0 && d[at + 3] == 0) {
          const uint8_t *info = d + at + 4;
          c.rate = info[0] & 0xf0; c.mode = info[0] & 0x0f; c.blocks = info[1] & 0xf0; c.subbands = info[1] & 0x0c; c.alloc = info[1] & 0x03;
          c.minBitpool = info[2]; c.maxBitpool = info[3];
          ok = c.rate == 0x20 && (c.mode == 0x01 || c.mode == 0x02) && c.blocks == 0x10 && c.subbands == 0x04 && (c.alloc == 1 || c.alloc == 2) && c.minBitpool <= c.maxBitpool && c.maxBitpool >= 2;
        }
        at += 2 + l;
      }
      if (!ok) { reply(lbl, signal, Reject, {0x07, 0x29}); return; }   // (codec) UNSUPPORTED_CONFIGURATION
      c.minBitpool = std::max(2, c.minBitpool); c.maxBitpool = std::clamp(c.maxBitpool, c.minBitpool, 250);
      sbc = c; remoteSeid = uint8_t(d[1] >> 2); state = State::Configured; opener = false; failure.clear();
      reply(lbl, signal, Accept); return;
    }
    case GetConfiguration: reply(lbl, signal, Accept, capabilities(true)); return;
    case Open: if (state == State::Configured) { state = State::Open; reply(lbl, signal, Accept); } else reply(lbl, signal, Reject, {0x31}); return;   // BAD_STATE
    case Start:
      if (state == State::Open || state == State::Starting || state == State::Streaming) { reply(lbl, signal, Accept, {}); if (transport) state = State::Streaming; else startWanted = true; }
      else reply(lbl, signal, Reject, {uint8_t(LocalSeid << 2), 0x31});
      return;
    case Suspend: reply(lbl, signal, Accept); if (state == State::Streaming || state == State::Starting) state = State::Open; startWanted = false; return;
    case Close: case Abort: reply(lbl, signal, Accept); state = State::Idle; transport = false; return;
    case DelayReport: reply(lbl, signal, Accept); return;
    default: reply(lbl, signal, GeneralReject); return;
    }
  }
  if (type == GeneralReject || type == Reject) {
    if (signal == GetCapabilities && state == State::Asking) { askNext(); return; }
    if (signal == Start && state == State::Starting) { state = State::Open; return; }   // (it may start later)
    if (signal == Start && state == State::Streaming) return;   // (the speaker started it meanwhile)
    fail("THE SPEAKER REFUSED");
    return;
  }
  // an answer to the Brick's command
  switch (signal) {
  case Discover:
    if (state != State::Discovering) return;
    for (size_t at = 0; at + 2 <= len; at += 2) {
      const uint8_t seid = d[at] >> 2;const bool used = d[at] >> 1 & 1;const uint8_t media = d[at + 1] >> 4;const bool sink = d[at + 1] >> 3 & 1;
      if (sink && media == 0 && !used) candidates.push_back(seid);
    }
    if (candidates.empty()) { fail("NO AUDIO SINK"); return; }
    askNext();
    return;
  case GetCapabilities: case GetAllCapabilities: {
    if (state != State::Asking) return;
    SbcChoice c;bool ok = false;
    for (size_t at = 0; at + 2 <= len;) {
      const uint8_t cat = d[at], l = d[at + 1];
      if (at + 2 + l > len) break;
      if (cat == 0x07 && l >= 6 && (d[at + 2] >> 4) == 0 && d[at + 3] == 0) ok = chooseSbc(d + at + 4, c);
      at += 2 + l;
    }
    if (!ok) { askNext(); return; }
    sbc = c; state = State::Configuring;
    command(SetConfiguration, {uint8_t(remoteSeid << 2), uint8_t(LocalSeid << 2), 0x01, 0x00, 0x07, 0x06, 0x00, 0x00, uint8_t(c.rate | c.mode),
                               uint8_t(c.blocks | c.subbands | c.alloc), uint8_t(c.minBitpool), uint8_t(c.maxBitpool)});
    return;
  }
  case SetConfiguration: if (state == State::Configuring) { state = State::Opening; command(Open, {uint8_t(remoteSeid << 2)}); } return;
  case Open: if (state == State::Opening) state = State::Open; return;   // the caller opens the media channel (wantsTransport)
  case Start: if (state == State::Starting) state = State::Streaming; return;
  case Suspend: if (state == State::Streaming) state = State::Open; return;
  case Close: case Abort: state = State::Idle; transport = false; return;
  default: return;
  }
}

size_t Rtp::pack(uint8_t *out, const uint8_t *frames, int count, int frameBytes, int samplesPerFrame) {
  out[0] = 0x80; out[1] = 0x60;   // RTP 2, payload type 96
  out[2] = uint8_t(sequence >> 8); out[3] = uint8_t(sequence);
  out[4] = uint8_t(time >> 24); out[5] = uint8_t(time >> 16); out[6] = uint8_t(time >> 8); out[7] = uint8_t(time);
  out[8] = 0; out[9] = 0; out[10] = 0; out[11] = 1;   // SSRC 1
  out[12] = uint8_t(count & 15);                       // the SBC payload header: how many frames
  std::memcpy(out + 13, frames, size_t(count * frameBytes));
  ++sequence; time += uint32_t(count * samplesPerFrame);
  return size_t(13 + count * frameBytes);
}
int framesPerPacket(int mtu, int frameBytes) { return std::clamp((mtu - 13) / std::max(1, frameBytes), 1, 15); }

// ---------------------------------------------------------------- SDP
namespace {
constexpr uint32_t Handle = 0x00010001;
struct Out {
  std::vector<uint8_t> b;
  void u8(uint8_t v) { b.push_back(v); }
  void u16(uint16_t v) { b.push_back(uint8_t(v >> 8)); b.push_back(uint8_t(v)); }
  void u32(uint32_t v) { u16(uint16_t(v >> 16)); u16(uint16_t(v)); }
  void uuid(uint16_t v) { u8(0x19); u16(v); }
  void uint16el(uint16_t v) { u8(0x09); u16(v); }
  void seq(const Out &inner) { u8(0x35); u8(uint8_t(inner.b.size())); b.insert(b.end(), inner.b.begin(), inner.b.end()); }
};
// The record: each attribute's id and its value, in order.
std::vector<std::pair<uint16_t, std::vector<uint8_t>>> record(const std::string &name) {
  std::vector<std::pair<uint16_t, std::vector<uint8_t>>> r;
  { Out o; o.u8(0x0a); o.u32(Handle); r.push_back({0x0000, o.b}); }
  { Out in; in.uuid(0x110a); Out o; o.seq(in); r.push_back({0x0001, o.b}); }
  { Out l2; l2.uuid(0x0100); l2.uint16el(PsmAvdtp); Out av; av.uuid(0x0019); av.uint16el(0x0103); Out in; in.seq(l2); in.seq(av); Out o; o.seq(in); r.push_back({0x0004, o.b}); }
  { Out in; in.uuid(0x1002); Out o; o.seq(in); r.push_back({0x0005, o.b}); }
  { Out p; p.uuid(0x110d); p.uint16el(0x0103); Out in; in.seq(p); Out o; o.seq(in); r.push_back({0x0009, o.b}); }
  { Out o; const size_t n = std::min<size_t>(name.size(), 32); o.u8(0x25); o.u8(uint8_t(n)); o.b.insert(o.b.end(), name.begin(), name.begin() + long(n)); r.push_back({0x0100, o.b}); }
  { Out o; o.uint16el(0x0001); r.push_back({0x0311, o.b}); }   // SupportedFeatures: a player
  return r;
}
// A data element at p: its header length and its value's length (false: not one).
bool element(const uint8_t *p, size_t n, size_t &head, size_t &size) {
  if (!n) return false;
  const uint8_t type = p[0] >> 3, idx = p[0] & 7;
  if (type == 0) { head = 1; size = 0; return true; }
  if (idx <= 4) { head = 1; size = size_t(1) << idx; return n >= head + size; }
  if (idx == 5) { if (n < 2) return false; head = 2; size = p[1]; }
  else if (idx == 6) { if (n < 3) return false; head = 3; size = size_t(p[1] << 8 | p[2]); }
  else { if (n < 5) return false; head = 5; size = size_t(uint32_t(p[1]) << 24 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 8 | p[4]); }
  return n >= head + size;
}
// A sequence at p: each element inside it, handed over; false if broken. `used`: the bytes it took.
template <class F> bool each(const uint8_t *p, size_t n, size_t &used, F f) {
  size_t head, size;
  if (!element(p, n, head, size) || (p[0] >> 3) != 6) return false;
  used = head + size;
  for (size_t at = head; at < head + size;) {
    size_t h, s;if (!element(p + at, head + size - at, h, s)) return false;
    f(p + at, h, s);
    at += h + s;
  }
  return true;
}
bool matches(const uint8_t *pattern, size_t n, size_t &used) {
  static const uint16_t ours[] = {0x110a, 0x0100, 0x0019, 0x1002, 0x110d};
  bool all = true, any = false;
  if (!each(pattern, n, used, [&](const uint8_t *e, size_t h, size_t s) {
        uint32_t v = 0;
        if ((e[0] >> 3) != 3) { all = false; return; }
        if (s == 2) v = uint32_t(e[h] << 8 | e[h + 1]);
        else if (s == 4) v = uint32_t(e[h]) << 24 | uint32_t(e[h + 1]) << 16 | uint32_t(e[h + 2]) << 8 | e[h + 3];
        else if (s == 16) v = uint32_t(e[h]) << 24 | uint32_t(e[h + 1]) << 16 | uint32_t(e[h + 2]) << 8 | e[h + 3];   // the base UUID's 32 bits
        any = true;
        if (std::find(std::begin(ours), std::end(ours), v) == std::end(ours)) all = false;
      })) return false;
  return all && any;
}
bool attributes(const uint8_t *list, size_t n, size_t &used, const std::string &name, Out &chosen) {
  const auto r = record(name);
  std::vector<bool> want(r.size(), false);
  if (!each(list, n, used, [&](const uint8_t *e, size_t h, size_t s) {
        uint16_t lo = 0, hi = 0;
        if (s == 2) lo = hi = uint16_t(e[h] << 8 | e[h + 1]);
        else if (s == 4) { lo = uint16_t(e[h] << 8 | e[h + 1]); hi = uint16_t(e[h + 2] << 8 | e[h + 3]); }
        else return;
        for (size_t k = 0; k < r.size(); ++k) if (r[k].first >= lo && r[k].first <= hi) want[k] = true;
      })) return false;
  Out in;
  for (size_t k = 0; k < r.size(); ++k) if (want[k]) { in.uint16el(r[k].first); in.b.insert(in.b.end(), r[k].second.begin(), r[k].second.end()); }
  chosen.seq(in);
  return true;
}
std::vector<uint8_t> pdu(uint8_t id, uint16_t transaction, const Out &params) {
  Out o; o.u8(id); o.u16(transaction); o.u16(uint16_t(params.b.size())); o.b.insert(o.b.end(), params.b.begin(), params.b.end());
  return o.b;
}
std::vector<uint8_t> error(uint16_t transaction, uint16_t code) { Out p; p.u16(code); return pdu(0x01, transaction, p); }
} // namespace

std::vector<uint8_t> sdpAnswer(const uint8_t *q, size_t n, const std::string &name) {
  if (n < 5) return {};
  const uint8_t id = q[0];const uint16_t transaction = uint16_t(q[1] << 8 | q[2]), plen = uint16_t(q[3] << 8 | q[4]);
  if (size_t(plen) + 5 > n) return error(transaction, 0x0004);   // invalid PDU size
  const uint8_t *p = q + 5;size_t left = plen, used = 0;
  if (id == 0x02) {   // ServiceSearch
    const bool hit = matches(p, left, used);
    if (!used) return error(transaction, 0x0003);
    Out o; o.u16(hit ? 1 : 0); o.u16(hit ? 1 : 0); if (hit) o.u32(Handle); o.u8(0);
    return pdu(0x03, transaction, o);
  }
  if (id == 0x04) {   // ServiceAttribute
    if (left < 6) return error(transaction, 0x0003);
    const uint32_t handle = uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3];
    if (handle != Handle) return error(transaction, 0x0002);   // invalid record handle
    Out list;if (!attributes(p + 6, left - 6, used, name, list)) return error(transaction, 0x0003);
    Out o; o.u16(uint16_t(list.b.size())); o.b.insert(o.b.end(), list.b.begin(), list.b.end()); o.u8(0);
    return pdu(0x05, transaction, o);
  }
  if (id == 0x06) {   // ServiceSearchAttribute
    bool hit = matches(p, left, used);
    if (!used) return error(transaction, 0x0003);
    p += used; left -= used;
    if (left < 2) return error(transaction, 0x0003);
    p += 2; left -= 2;
    Out lists, all;
    if (hit) { size_t u = 0;if (!attributes(p, left, u, name, lists)) return error(transaction, 0x0003); }
    all.seq(lists);
    Out o; o.u16(uint16_t(all.b.size())); o.b.insert(o.b.end(), all.b.begin(), all.b.end()); o.u8(0);
    return pdu(0x07, transaction, o);
  }
  return error(transaction, 0x0003);   // invalid request syntax
}

} // namespace amalthea::a2dp
