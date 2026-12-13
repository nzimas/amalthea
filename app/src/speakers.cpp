// SPEAKERS (speakers.hpp, docs/SPEAKERS.md): the outputs, their channels, the tab, and the tracks spread over them.
#include "speakers.hpp"
#include <algorithm>
#include <cmath>
#include <sstream>
namespace amalthea {

uint32_t speakerChannelColour(int channel) {
  // 1 green, 2 red, 3 blue, 4 yellow (as ATTIC first showed them), then eight more as far apart as they go
  static const uint32_t col[SpeakerChannels] = {0x3ad65a, 0xe84848, 0x4a7dff, 0xf2d23a, 0x3ae0e0, 0xe04ad0, 0xff9a30, 0xf0f0f0,
                                                0x9a6bff, 0x9ad14f, 0xff7fa8, 0x2fa890, 0xc8a070, 0x7fc0ff, 0xff5a2a, 0xa8a8a8};
  return channel >= 1 && channel <= SpeakerChannels ? col[channel - 1] : 0x4a4a4a;
}

// ---------------------------------------------------------------- a track's OUT
std::string trackOutName(int out) {
  out = std::clamp(out, 0, TrackOutValues - 1);
  if (out < TrackOutPairs) return std::to_string(2 * out + 1) + "-" + std::to_string(2 * out + 2);
  return std::to_string(out - TrackOutPairs + 1);
}
uint16_t trackOutMask(int out) {
  out = std::clamp(out, 0, TrackOutValues - 1);
  return uint16_t((1u << trackOutLeft(out)) | (1u << trackOutRight(out)));
}
int trackOutStep(int out, int d, uint16_t present) {
  out = std::clamp(out, 0, TrackOutValues - 1);
  for (int k = 1; k <= TrackOutValues; ++k) {
    const int v = ((out + d * k) % TrackOutValues + TrackOutValues) % TrackOutValues;
    const uint16_t m = trackOutMask(v);
    if (v == 0 || (m & present) == m) return v;
  }
  return 0;
}

// ---------------------------------------------------------------- the settings
int SpeakerSettings::find(const std::string &key) const {
  for (const auto &s : set) if (s.first == key) return s.second;
  return -1;
}
void SpeakerSettings::assign(const std::string &key, int channel) {
  channel = std::clamp(channel, 0, SpeakerChannels);
  for (auto &s : set) if (s.first == key) { s.second = uint8_t(channel); return; }
  set.emplace_back(key, uint8_t(channel));
}
std::string speakerSettingsLine(const SpeakerSettings &s) {
  std::ostringstream o;
  o << "speakers " << s.align;
  for (const auto &p : s.set) { std::string k = p.first; std::replace(k.begin(), k.end(), ' ', '_'); o << ' ' << k << ' ' << int(p.second); }
  return o.str();
}
bool speakerSettingsParse(const std::string &rest, SpeakerSettings &s) {
  std::istringstream in(rest);
  SpeakerSettings r;
  if (!(in >> r.align)) return false;
  r.align = r.align ? std::clamp(r.align, SpeakerAlignMin, SpeakerAlignMax) : 0;
  std::string key;int channel = 0;
  while (in >> key >> channel) { std::replace(key.begin(), key.end(), '_', ' '); r.assign(key, channel); }
  s = r;
  return true;
}

// ---------------------------------------------------------------- the map
SpeakerMap speakerResolve(const SpeakerSettings &s, const SpeakerPresence &p) {
  SpeakerMap m;
  auto add = [&](const std::string &key, const std::string &device, const std::string &side, int kind, int index) {
    SpeakerOutput o;o.key = key;o.device = device;o.side = side;o.kind = kind;o.index = index;
    const int c = s.find(key);
    o.set = c >= 0;o.channel = o.set ? c : -1;
    m.outputs.push_back(o);
  };
  add("BRICK L", "BRICK", "L", SkBrick, 0);
  add("BRICK R", "BRICK", "R", SkBrick, 1);
  if (p.outbox) for (int k = 0; k < 8; ++k) add("OUTBOX " + std::to_string(k + 1), "OUTBOX 8", std::to_string(k + 1), SkOutbox, k);
  int speakers = 0;
  for (int k = 0; k < SpeakerBluetooth; ++k) {
    if (p.btAddress[size_t(k)].empty()) continue;
    ++speakers;m.bluetooth = true;
    const std::string &name = p.btName[size_t(k)].empty() ? p.btAddress[size_t(k)] : p.btName[size_t(k)];
    add("BT " + p.btAddress[size_t(k)] + " L", name, "L", SkBluetooth, 2 * k);
    add("BT " + p.btAddress[size_t(k)] + " R", name, "R", SkBluetooth, 2 * k + 1);
  }
  // The defaults: BRICK 1 and 2; a lone speaker 1 and 2 too; the rest the next channels, in turn.
  const bool lone = !p.outbox && speakers == 1;
  int next = 3;
  for (const auto &o : m.outputs) if (o.set) next = std::max(next, o.channel + 1);
  for (auto &o : m.outputs) {
    if (o.set) continue;
    if (o.kind == SkBrick) o.channel = o.index + 1;
    else if (o.kind == SkBluetooth && lone) o.channel = o.index % 2 + 1;
    else if (o.kind == SkOutbox && !(p.outboxSpeakers >> o.index & 1)) o.channel = 0;
    else o.channel = next <= SpeakerChannels ? next++ : 0;
  }
  m.present = 0;
  for (const auto &o : m.outputs) if (o.channel > 0) m.present |= uint16_t(1u << (o.channel - 1));
  m.alignSet = s.align;m.align = m.bluetooth ? s.align : 0;
  if (!m.align) {
    uint16_t bt = 0, brick = 0;
    for (const auto &o : m.outputs) {
      if (o.channel <= 0) continue;
      if (o.kind == SkBluetooth) bt |= uint16_t(1u << (o.channel - 1));
      if (o.kind == SkBrick) brick |= uint16_t(1u << (o.channel - 1));
    }
    m.brickQuiet = brick && (brick & bt) != 0;
  }
  return m;
}

// ---------------------------------------------------------------- the tab
int speakerFields(const SpeakerMap &m) { return int(m.outputs.size()) + 1; }
void speakerStep(SpeakerSettings &s, const SpeakerMap &m, int field, int d) {
  if (field < 0) return;
  if (field >= int(m.outputs.size())) {   // ALIGN: OFF, 50 .. 500 ms (on: from 200)
    if (!s.align) s.align = d > 0 ? SpeakerAlignDefault : 0;
    else { const int a = s.align + d * SpeakerAlignStep; s.align = a < SpeakerAlignMin ? 0 : std::min(a, SpeakerAlignMax); }
    return;
  }
  const auto &o = m.outputs[size_t(field)];
  // Every output keeps the channel it plays now (so the defaults stay put once one of them is set by hand).
  for (const auto &x : m.outputs) if (!x.set) s.assign(x.key, x.channel);
  s.assign(o.key, std::clamp(o.channel + d, 0, SpeakerChannels));
}

// ---------------------------------------------------------------- the audio thread
namespace {
struct Published {
  std::array<SpeakerRoute, 2> slot{};
  std::atomic<int> at{0};
  std::atomic<uint32_t> busy{0};
};
Published &published() { static Published p; return p; }
} // namespace
SpeakerRoute speakerRoute(const SpeakerMap &m) {
  SpeakerRoute r;
  r.outbox.fill(-1);r.bt.fill(-1);r.brick.fill(-1);
  for (const auto &o : m.outputs) {
    const int8_t c = int8_t(o.channel - 1);
    if (o.kind == SkBrick) r.brick[size_t(o.index)] = c;
    else if (o.kind == SkOutbox) r.outbox[size_t(o.index)] = c;
    else r.bt[size_t(o.index)] = c;
  }
  r.present = m.present;r.alignFrames = m.align * 441 / 10;r.brickQuiet = m.brickQuiet;
  return r;
}
// One writer (the main loop), one reader (the audio thread): the reader takes the slot last published; the writer
// writes the other one. (Published at most a few times a second; a block reads it once.)
void speakerPublish(const SpeakerRoute &r) {
  auto &p = published();
  const int next = 1 - p.at.load(std::memory_order_relaxed);
  while (p.busy.load(std::memory_order_acquire) & (1u << next)) {}
  p.slot[size_t(next)] = r;
  p.at.store(next, std::memory_order_release);
}
SpeakerRoute speakerNow() {
  auto &p = published();
  for (;;) {
    const int at = p.at.load(std::memory_order_acquire);
    p.busy.fetch_or(1u << at, std::memory_order_acq_rel);
    if (p.at.load(std::memory_order_acquire) != at) { p.busy.fetch_and(~(1u << at), std::memory_order_release); continue; }
    SpeakerRoute r = p.slot[size_t(at)];
    p.busy.fetch_and(~(1u << at), std::memory_order_release);
    return r;
  }
}
uint16_t speakerPresent() { auto &p = published(); return p.slot[size_t(p.at.load(std::memory_order_acquire))].present; }
std::array<std::atomic<float>, SpeakerOutputs> &speakerMeters() { static std::array<std::atomic<float>, SpeakerOutputs> m{}; return m; }

bool SpeakerTracks::spreads(const uint8_t *out, int tracks, uint16_t present) {
  for (int k = 0; k < tracks; ++k) if (trackOutHeard(out[k], present)) return true;
  return false;
}
float SpeakerTracks::sent(const float *lane, int frames, float send) {
  if (send <= 0) return 0;
  float s = 0;
  for (int f = 0; f < frames * 2; ++f) s += std::fabs(lane[f]);
  return s / float(std::max(1, frames * 2)) * send;
}
void SpeakerTracks::mix(const Block &b, float *chans, uint16_t present) {
  const int n = b.frames, T = std::min(b.tracks, MaxTracks);
  std::fill(chans, chans + n * SpeakerChannels, 0.f);
  const float block = float(n) / 44100.f;
  const float delayKeep = std::exp(-block / std::max(.05f, b.delayTail)), reverbKeep = std::exp(-block / std::max(.05f, b.reverbTail));
  float delayAll = 0, reverbAll = 0;
  for (int k = 0; k < T; ++k) {
    auto &dh = delayHeld[size_t(k)], &rh = reverbHeld[size_t(k)];
    dh = std::max(b.delaySent ? b.delaySent[k] : 0.f, dh * delayKeep);rh = std::max(b.reverbSent ? b.reverbSent[k] : 0.f, rh * reverbKeep);
    delayAll += dh;reverbAll += rh;
  }
  for (int k = 0; k < T; ++k) {
    const size_t i = size_t(k);
    const float dTo = delayAll > 1e-9f ? delayHeld[i] / delayAll : 0, rTo = reverbAll > 1e-9f ? reverbHeld[i] / reverbAll : 0;
    const float dFrom = delayShare[i], rFrom = reverbShare[i];
    delayShare[i] = dTo;reverbShare[i] = rTo;
    const float *ln = b.lane[k];
    if (!ln) continue;
    const int out = trackOutHeard(b.out ? b.out[k] : 0, present);
    const int L = trackOutLeft(out), R = trackOutRight(out);
    for (int f = 0; f < n; ++f) {
      const float q = float(f + 1) / float(n), ds = dFrom + (dTo - dFrom) * q, rs = rFrom + (rTo - rFrom) * q;
      const float g = b.gain * (b.dry ? b.dry[f] : 1.f);
      float l = ln[f * 2] * g, r = ln[f * 2 + 1] * g;
      if (b.delay) { l += b.delay[f * 2] * ds;r += b.delay[f * 2 + 1] * ds; }
      if (b.reverb) { l += b.reverb[f * 2] * rs;r += b.reverb[f * 2 + 1] * rs; }
      float *d = chans + f * SpeakerChannels;
      if (L == R) d[L] += (l + r) * .70710678f;
      else { d[L] += l;d[R] += r; }
    }
  }
  for (int c = 0; c < SpeakerChannels; ++c) {
    if (!(present >> c & 1)) continue;
    float &gain = limit[size_t(c)];
    if (gain <= 0) gain = 1;
    for (int f = 0; f < n; ++f) {
      float &x = chans[f * SpeakerChannels + c];const float a = std::fabs(x);
      const float need = a * gain > .89f ? .89f / a : 1.f;
      if (need < gain) gain = need; else gain += (1 - gain) * .00012f;
      x = std::isfinite(x) ? std::clamp(x * gain, -.98f, .98f) : 0.f;
    }
  }
}
} // namespace amalthea
