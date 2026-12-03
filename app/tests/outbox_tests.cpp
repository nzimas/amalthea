// OUTBOX 8 (docs/OUTBOX8.md): its setup protocol (checked against the bytes a real unit sent),
// the routing, the 44.1 -> 48 kHz bridge, LIFEBLOOD's lanes (drawn, saved, and summing to OUT)
// and GRANOLA's eight outputs.
#include "core.hpp"
#include "fx_audio.hpp"
#include "granola.hpp"
#include "granola_dsp.hpp"
#include "lifeblood.hpp"
#include "outbox.hpp"
#include <chrono>
#include "usb_audio_out.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>
using namespace amalthea;
static void check(bool b, const char *m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m); exit(1); } }
static const double Pi = 3.14159265358979323846;

struct Tones : FxTrackSource {
  long long frame = 0;
  void tracks(float (*lanes)[512], int frames) override {
    for (int k = 0; k < 6; ++k)
      for (int i = 0; i < frames; ++i) {
        float v = float(.04 * std::sin(2 * Pi * (200 + 130 * k) * double(frame + i) / 44100));
        lanes[k][i * 2] = v * (k % 2 ? .6f : 1.f); lanes[k][i * 2 + 1] = v * (k % 2 ? 1.f : .6f);
      }
    frame += frames;
  }
};

int main() {
  // ---- the destinations
  check(outboxDestinationName(0) == "OFF" && outboxDestinationName(3) == "3" && outboxDestinationName(12) == "7-8", "destination names");
  check(outboxDestinationMask(1) == 1 && outboxDestinationMask(8) == 0x80 && outboxDestinationMask(9) == 3 && outboxDestinationMask(12) == 0xc0, "destination masks");
  {
    float in[4] = {.5f, .5f, .2f, -.2f}, out[16] = {};
    outboxAdd(in, 2, 4, out);
    check(std::fabs(out[3] - .70710678f) < 1e-5f && std::fabs(out[8 + 3]) < 1e-6f, "a mono output keeps a centred source's level");
    outboxAdd(in, 2, 11, out);
    check(out[4] == .5f && out[5] == .5f && out[12] == .2f && out[13] == -.2f, "a pair takes left and right");
    outboxAdd(in, 2, 0, out);
    float sum = 0; for (float v : out) sum += std::fabs(v);
    check(std::fabs(sum - (.70710678f + 1.4f)) < 1e-4f, "OFF adds nothing");
  }
  // ---- the protocol: the handshake as the real unit received it (2026-12-02, OS 1.00E)
  {
    auto m = outboxMessage(6, {'B', 'O', 'N', 'J', 'O', 'U', 'R', 0});
    const std::vector<uint8_t> sent = {0xF0, 0x00, 0x20, 0x3C, 0x17, 0x00, 0x06, 0x00, 0x42, 0x4F, 0x4E, 0x4A, 0x4F, 0x55, 0x52, 0x00, 0x00, 0xF7};
    check(m == sent, "handshake bytes match what the Outbox answered");
    check(outboxMessage(4, {1}) == std::vector<uint8_t>({0xF0, 0, 0x20, 0x3C, 0x17, 0, 4, 0, 1, 0xF7}), "profile request bytes");
    std::vector<uint8_t> data;for (int i = 0; i < 300; ++i) data.push_back(uint8_t(i * 37));
    check(outboxUnpack(outboxPack(data)) == data, "7-bit packing round trip");
    std::string json = "{\"version\": \"1.00E\", \"release\": \"0018\", \"slots\":[1]}";
    std::vector<uint8_t> reply = {0xF0, 0, 0x20, 0x3C, 0x17, 0, 0x46, 0};
    auto packed = outboxPack(std::vector<uint8_t>(json.begin(), json.end()));
    reply.insert(reply.end(), packed.begin(), packed.end());reply.push_back(0xF7);
    int command = 0, status = -1;std::vector<uint8_t> payload;
    check(outboxReply(reply, command, status, payload) && command == 0x46 && status == 0, "a reply is recognised");
    std::string version;std::vector<int> slots;
    check(outboxParseHandshake(payload, version, slots) && version == "1.00E" && slots == std::vector<int>{1}, "handshake: OS and slots");
    // The unit's Computer/Host profile (the first 104 bytes of its reply): eight audio outputs, output k = channel k.
    std::vector<uint8_t> p(304, 0);
    const char *name = "Computer/Host";for (int i = 0; name[i]; ++i) p[size_t(1 + i)] = uint8_t(name[i]);
    p[37] = 8; p[38] = 0; p[39] = 8;
    for (int k = 0; k < 8; ++k) p[size_t(40 + k * 8)] = uint8_t(1u << k);
    OutboxProfile profile;
    check(outboxParseProfile(p, profile) && profile.name == "Computer/Host" && profile.audioOuts == 8, "profile parsed");
    check(outboxProfileProblem(profile).empty(), "the factory profile needs nothing");
    p[37] = 6;outboxParseProfile(p, profile);
    check(outboxProfileProblem(profile) == "OUT 7-8 ARE CV", "CV outputs are reported");
    p[37] = 8;p[40 + 2 * 8] = 1;outboxParseProfile(p, profile);
    check(outboxProfileProblem(profile) == "OUT 3 ROUTED ELSEWHERE", "a moved route is reported");
    std::vector<uint8_t> slotFirst(p);slotFirst.insert(slotFirst.begin(), 1);slotFirst[1 + 40 + 2 * 8] = 4;
    check(outboxParseProfile(slotFirst, profile) && outboxProfileProblem(profile).empty(), "a reply led by its slot number parses");
  }
  // ---- the bridge: 44.1 kHz blocks in, 48 kHz blocks out, the Outbox's clock 300 ppm off
  {
    DriftBridge b(8, 16384, 2048, 44100.0 / 48000, true);
    const double inRate = 44100, outRate = 48000 * (1 + 300e-6);
    std::vector<float> in(256 * 8), out(256 * 8);
    double tp = 0, tc = 0;long long produced = 0;uint64_t late = 0;
    double sumSq = 0, worstStep = 0, last = 0, prev = 0;long n = 0;double crossings = 0, lastSign = 0, measured = 0;
    while (tc < 120) {
      if (tp <= tc) {
        for (int i = 0; i < 256; ++i) for (int c = 0; c < 8; ++c) in[size_t(i * 8 + c)] = float(.5 * std::sin(2 * Pi * 1000 * double(produced + i) / inRate)) * (c == 3 ? 1.f : .5f);
        produced += 256;b.push(in.data(), 256);tp += 256 / inRate;
      } else {
        bool ok = b.pull(out.data(), 256);
        if (tc > 40) {
          if (!ok) late++;
          for (int i = 0; i < 256; ++i) {
            double v = out[size_t(i * 8 + 3)];
            sumSq += v * v;++n;
            if (n > 2) worstStep = std::max(worstStep, std::fabs(v - 2 * last + prev));
            prev = last;last = v;
            if (lastSign < 0 && v >= 0) crossings++;
            lastSign = v < 0 ? -1 : 1;
            check(std::fabs(out[size_t(i * 8 + 2)] * 2 - v) < 1e-4, "channels stay aligned");
          }
          measured += 256 / outRate;
        }
        tc += 256 / outRate;
      }
    }
    double hz = crossings / measured, amplitude = std::sqrt(2 * sumSq / double(n));
    fprintf(stderr, "bridge: %.2f Hz, amplitude %.4f, ratio %.6f, underruns %llu\n", hz, amplitude, b.ratio(), (unsigned long long)late);
    check(late == 0, "no underruns once locked");
    check(std::fabs(hz - 1000) < 1, "a 1 kHz tone stays 1 kHz at 48 kHz");
    check(std::fabs(amplitude - .5) < .005, "the sinc keeps the level");
    check(worstStep < .5 * std::pow(2 * Pi * 1000 / 48000, 2) * 1.2, "no clicks");
    check(std::fabs(b.ratio() / (44100.0 / 48000) * (1 + 300e-6) - 1) < 2e-5, "the ratio learns the Outbox's clock (a faster Outbox takes fewer input frames each)");
  }
  // ---- LIFEBLOOD's lanes: drawn into the mapped lanes, saved, and summing to OUT
  DeviceSettings device;
  for (uint32_t i = 1; i < 300; ++i) {
    uint32_t seed = i * 2654435761u;
    auto n = growLifeblood({CharacterAny, 6, PathAny, 6, 0x3f}, seed, device);
    const uint8_t mask = uint8_t(i % 63 + 1);
    lifebloodAssignLanes(n, seed, mask);
    for (int v = 0; v < LifebloodVertices; ++v) {
      if (!n.link[size_t(v)][LifebloodOut] || !n.live(v)) continue;
      int lane = n.laneOf(v);
      if (v >= LifebloodTrackBase) check(lane == v - LifebloodTrackBase, "a track passing straight keeps its own lane");
      else check(mask >> lane & 1, "a drawn lane is one that goes somewhere");
    }
    // A rewires (as LIFEBLOOD's editor does in GRANOLA): the new vessels drain only into lanes that go somewhere.
    rewireLifeblood(n, seed);lifebloodClearLanes(n);lifebloodAssignLanes(n, seed, mask);
    for (int v = 0; v < LifebloodTrackBase; ++v)
      if (v != LifebloodOut && n.link[size_t(v)][LifebloodOut] && n.live(v)) check(mask >> n.laneOf(v) & 1, "rewired: no lane drawn into an output set to OFF");
  }
  {
    LifebloodSession s;uint32_t seed = 5;
    s.network = growLifeblood({CharacterDrift, 6, PathAbstract, 6, 0x3f}, seed, device);
    lifebloodAssignLanes(s.network, seed, 0x3f);
    auto path = (std::filesystem::temp_directory_path() / "outbox-lanes.lifeblood").string();
    std::string error;LifebloodSession back;
    check(saveLifeblood(s, path, error) && loadLifeblood(back, path, error), "a session with lanes saves and loads");
    check(back.network.lane == s.network.lane, "lanes survive the file");
    std::filesystem::remove(path);
  }
  {
    AudioStats stats;FxAudio fx(stats);Tones tones;
    fx.setSource(&tones);fx.activate(true);
    uint32_t seed = 11;
    auto n = growLifeblood({CharacterSpace, 5, PathAbstract, 6, 0x3f}, seed, device);
    lifebloodAssignLanes(n, seed, 0x3f);n.generation = 1;
    check(fx.submit(n, 120, 70, false, device), "network submitted");
    float out[512], lanes[6][512];
    std::vector<float> mix, sum;
    for (int b = 0; b < 400; ++b) {
      check(fx.render(out, 256, lanes), "the network fills the lanes");
      if (b < 200) continue;
      for (int i = 0; i < 512; ++i) { mix.push_back(out[i]); float s = 0; for (auto &l : lanes) s += l[i]; sum.push_back(s); }
    }
    // The mix passes the output limiter's 64-frame look-ahead; the lanes do not.
    double worst = 1e9, energy = 0;for (float v : sum) energy += double(v) * v;
    for (int shift : {0, 64}) {
      double e = 0;
      for (size_t i = size_t(shift) * 2; i < mix.size(); ++i) e = std::max(e, double(std::fabs(mix[i] - sum[i - size_t(shift) * 2])));
      worst = std::min(worst, e);
    }
    fprintf(stderr, "lanes vs OUT: worst difference %.2e (rms %.3f)\n", worst, std::sqrt(energy / double(sum.size())));
    check(energy > 1e-3, "the lanes carry sound");
    check(worst < 1e-4, "the six lanes sum to the network's OUT");
  }
  // ---- GRANOLA's eight outputs
  {
    GranolaAudio a;a.activate(true);
    GranolaState st;st.track[0].playing = true;st.track[0].reverb = 0;st.track[0].delay = 0;
    std::vector<float> tone(44100 * 3 * 2);
    for (size_t i = 0; i < tone.size() / 2; ++i) tone[i * 2] = tone[i * 2 + 1] = float(.5 * std::sin(2 * Pi * 330 * double(i) / 44100));
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = granolaFromFrames(tone, 44100, "T");
    st.outbox = {3, 0, 0, 0, 0, 0, 0, 0, 12};   // track 1 on OUT 3, the MIX on 7-8
    a.submit(st, samples);
    std::vector<float> out(512), out8(256 * 8);std::array<double, 8> energy{};
    for (int b = 0; b < 400; ++b) {
      a.render(out.data(), 256, out8.data());
      for (int i = 0; i < 256; ++i) for (int c = 0; c < 8; ++c) { float v = out8[size_t(i * 8 + c)]; check(std::isfinite(v) && std::fabs(v) <= .98f, "outputs bounded"); energy[size_t(c)] += double(v) * v; }
    }
    check(energy[2] > 1 && energy[6] > 1 && energy[7] > 1, "track 1 on OUT 3 and the mix on 7-8");
    check(energy[0] == 0 && energy[1] == 0 && energy[3] == 0 && energy[5] == 0, "nothing else is sent");
    a.report(st);
    check(st.outboxMeter[2] > .01f && st.outboxMeter[0] == 0, "meters follow the outputs");
  }
  // ---- every output carries the master effects, its share of them set by the sends of the tracks there
  {
    GranolaAudio a;a.activate(true);
    GranolaState st;
    std::vector<float> tone(44100 * 3 * 2);
    for (size_t i = 0; i < tone.size() / 2; ++i) tone[i * 2] = tone[i * 2 + 1] = float(.5 * std::sin(2 * Pi * 330 * double(i) / 44100));
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = samples[1] = granolaFromFrames(tone, 44100, "T");
    st.track[0].playing = st.track[1].playing = true;
    st.track[0].reverb = .9f;st.track[0].delay = 0;   // track 1: a full REVERB send, on OUT 3
    st.track[1].reverb = 0;st.track[1].delay = 0;     // track 2: dry, on OUT 1-2
    st.track[2].playing = true;st.track[2].reverb = .3f;st.track[2].delay = 0;samples[2] = samples[0];   // track 3: a little, on OUT 5
    st.fx.reverbDecay = 90;
    st.outbox = granolaOutboxDefault();st.outbox[0] = 3;st.outbox[1] = 9;
    st.outbox[2] = 5;
    for (int k = 3; k < GranolaTracks; ++k) st.outbox[size_t(k)] = 0;
    check(st.outbox[GoDelay] == 0 && st.outbox[GoReverb] == 0 && st.outbox[GoMix] == 0, "no output is given to the returns");
    a.submit(st, samples);
    std::vector<float> out(512), out8(256 * 8);std::array<double, 8> on{}, tail{};
    for (int b = 0; b < 344; ++b) {   // two seconds playing
      a.render(out.data(), 256, out8.data());
      for (int i = 0; i < 256; ++i) for (int c = 0; c < 8; ++c) on[size_t(c)] += double(out8[size_t(i * 8 + c)]) * out8[size_t(i * 8 + c)];
    }
    st.playAll(false);a.submit(st, samples);
    for (int b = 0; b < 172; ++b) {   // one second stopped: from 0.4 s on, only effect tails are left
      a.render(out.data(), 256, out8.data());
      if (b < 69) continue;
      for (int i = 0; i < 256; ++i) for (int c = 0; c < 8; ++c) tail[size_t(c)] += double(out8[size_t(i * 8 + c)]) * out8[size_t(i * 8 + c)];
    }
    fprintf(stderr, "outputs' share of the effects: OUT 3 tail %.2f, OUT 5 tail %.2f, OUT 1 tail %.6f\n", tail[2], tail[4], tail[0]);
    check(tail[4] > .01 && tail[2] > tail[4] * 4, "OUT 5 has a smaller share: its track sends less");
    check(on[2] > 1 && on[0] > 1 && on[1] > 1, "both tracks reach their outputs");
    check(tail[2] > .05, "OUT 3 carries track 1's REVERB tail");
    check(tail[0] < 1e-4 && tail[1] < 1e-4, "OUT 1-2 has no tail: track 2 sends nothing");
    check(on[6] == 0 && on[7] == 0 && tail[6] == 0 && tail[7] == 0, "no output of its own for the returns");
  }
  // ---- six destinations, every send on: the cost of a block
  {
    GranolaAudio a;a.activate(true);
    GranolaState st;st.playAll(true);
    std::vector<float> tone(44100 * 3 * 2);
    for (size_t i = 0; i < tone.size() / 2; ++i) tone[i * 2] = tone[i * 2 + 1] = float(.5 * std::sin(2 * Pi * 220 * double(i) / 44100));
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
    for (auto &x : samples) x = granolaFromFrames(tone, 44100, "T");
    for (int k = 0; k < GranolaTracks; ++k) { st.track[size_t(k)].delay = .5f; st.track[size_t(k)].reverb = .5f; st.outbox[size_t(k)] = uint8_t(k + 1); }
    st.outbox[GoMix] = 12;
    a.submit(st, samples);
    std::vector<float> out(512), out8(256 * 8);
    for (int b = 0; b < 20; ++b) a.render(out.data(), 256, out8.data());
    auto t0 = std::chrono::steady_clock::now();
    const int blocks = 200;
    for (int b = 0; b < blocks; ++b) a.render(out.data(), 256, out8.data());
    const double us = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - t0).count() / blocks;
    fprintf(stderr, "six destinations sharing the effects: %.0f us a block (the block lasts 5805 us)\n", us);
    for (float v : out8) check(std::isfinite(v), "finite");
  }
  // ---- the OUTBOX tab: there only while an Outbox is connected; routing saved with the session
  {
    GranolaState g;
    check(granolaSettingsTabCount(g) == GtOutbox, "no OUTBOX tab without an Outbox");
    g.outboxPresent = true;
    check(granolaSettingsTabCount(g) == GranolaSettingsTabs && std::string(granolaSettingsTabName(GtOutbox)) == "OUTBOX", "the OUTBOX tab appears");
    check(granolaSettingsFields(GtOutbox) == 7 && std::string(granolaSettingsFieldName(GtOutbox, 6)) == "MIX", "six tracks and the MIX: no rows for the returns");
    check(granolaSettingsValue(g, GtOutbox, 0) == "1" && granolaSettingsValue(g, GtOutbox, 5) == "6" && granolaSettingsValue(g, GtOutbox, 6) == "OFF", "default routing");
    granolaSettingsStep(g, GtOutbox, 6, -1, false);
    check(g.outbox[GoMix] == 12, "LEFT from OFF wraps to 7-8");
    auto root = (std::filesystem::temp_directory_path() / "outbox-granola").string();
    std::filesystem::create_directories(root);
    g.outbox[2] = 10;std::string error;LifebloodSession net, netBack;GranolaState back;
    check(saveGranola(g, net, root, 0, error) && loadGranola(back, netBack, root, 0, error), "session round trip");
    check(back.outbox == g.outbox, "routing survives the session");
    std::filesystem::remove_all(root);
  }
  puts("outbox ok");
}
