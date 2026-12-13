// SPEAKERS (docs/SPEAKERS.md): the outputs' channels (defaults, the tab, saved), a track's OUT, and the tracks
// spread over the channels with their share of the master effects.
#include "core.hpp"
#include "granola.hpp"
#include "granola_dsp.hpp"
#include "speakers.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <unistd.h>
#include <vector>
using namespace amalthea;
static void check(bool b, const std::string &m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m.c_str()); exit(1); } }
static const double Pi = 3.14159265358979323846;

static int channelOf(const SpeakerMap &m, const std::string &key) {
  for (const auto &o : m.outputs) if (o.key == key) return o.channel;
  return -1;
}

int main() {
  // ---- a track's OUT
  {
    check(trackOutName(0) == "1-2" && trackOutName(1) == "3-4" && trackOutName(7) == "15-16", "pairs by name");
    check(trackOutName(8) == "1" && trackOutName(8 + 15) == "16", "single channels by name");
    check(trackOutMask(0) == 3 && trackOutMask(1) == 0xc && trackOutMask(8 + 4) == 0x10, "masks");
    check(trackOutHeard(1, 0x3) == 0 && trackOutHeard(1, 0xf) == 1, "a pair no output plays falls back to 1-2");
    check(trackOutStep(0, 1, 0x3) != 1, "3-4 is not offered when nothing plays it");
    const int next = trackOutStep(0, 1, 0xf);
    check(next == 1, "RIGHT from 1-2: 3-4, when channels 3 and 4 are there");
    int o = 0;for (int k = 0; k < 40; ++k) { o = trackOutStep(o, 1, 0xf); check(trackOutHeard(o, 0xf) == o, "every step is heard"); }
    check(trackOutStep(trackOutStep(0, -1, 0x3), 1, 0x3) == 0, "LEFT, then RIGHT: back on 1-2");
  }
  // ---- the session line
  {
    SpeakerSettings s;s.align = 230;s.assign("BRICK L", 3);s.assign("BRICK R", 7);s.assign("BT 41:42:DA:4C:90:EA L", 0);
    SpeakerSettings back;
    const auto line = speakerSettingsLine(s);
    check(line.rfind("speakers ", 0) == 0, "the line names itself");
    check(speakerSettingsParse(line.substr(9), back) && back == s, "the line round trips (keys with spaces, OFF, ALIGN)");
    check(back.find("BRICK R") == 7 && back.find("OUTBOX 1") == -1, "find");
  }
  // ---- the defaults
  {
    SpeakerSettings none;SpeakerPresence there;
    auto m = speakerResolve(none, there);
    check(m.outputs.size() == 2 && channelOf(m, "BRICK L") == 1 && channelOf(m, "BRICK R") == 2 && m.present == 3, "the BRICK alone: 1 and 2");
    there.outbox = true;m = speakerResolve(none, there);
    check(m.outputs.size() == 10 && channelOf(m, "OUTBOX 1") == 3 && channelOf(m, "OUTBOX 8") == 10 && m.present == 0x3ff, "an OUTBOX 8: 3 .. 10");
    there.outbox = false;there.btAddress[0] = "41:42:DA:4C:90:EA";there.btName[0] = "TRIBIT";m = speakerResolve(none, there);
    check(channelOf(m, "BT 41:42:DA:4C:90:EA L") == 1 && channelOf(m, "BT 41:42:DA:4C:90:EA R") == 2 && m.brickQuiet, "a lone speaker mirrors 1-2, the Brick quiet");
    SpeakerSettings aligned;aligned.align = 200;m = speakerResolve(aligned, there);
    check(!m.brickQuiet && m.align == 200, "ALIGN: the Brick plays with it, late");
    there.btAddress[1] = "11:22:33:44:55:66";there.btName[1] = "SOUNDCORE";m = speakerResolve(none, there);
    check(channelOf(m, "BT 41:42:DA:4C:90:EA L") == 3 && channelOf(m, "BT 11:22:33:44:55:66 R") == 6 && !m.brickQuiet, "two speakers: new channels each");
    there.outbox = true;m = speakerResolve(none, there);
    check(channelOf(m, "OUTBOX 8") == 10 && channelOf(m, "BT 41:42:DA:4C:90:EA L") == 11 && channelOf(m, "BT 11:22:33:44:55:66 R") == 14, "the OUTBOX first, then the speakers");
    SpeakerSettings mine;mine.assign("BRICK L", 3);mine.assign("BRICK R", 7);there = SpeakerPresence{};m = speakerResolve(mine, there);
    check(channelOf(m, "BRICK L") == 3 && channelOf(m, "BRICK R") == 7 && m.present == (0x4 | 0x40), "the BRICK on 3 and 7, as set");
    there.outbox = true;m = speakerResolve(mine, there);
    check(channelOf(m, "OUTBOX 1") == 8, "new outputs take the channels after those set");
  }
  // ---- the tab: a step freezes the defaults, so nothing else moves
  {
    SpeakerSettings s;SpeakerPresence there;there.outbox = true;
    auto m = speakerResolve(s, there);
    check(speakerFields(m) == 11, "ten outputs and ALIGN");
    speakerStep(s, m, 1, +1);m = speakerResolve(s, there);
    check(channelOf(m, "BRICK R") == 3 && channelOf(m, "OUTBOX 1") == 3 && channelOf(m, "OUTBOX 2") == 4, "BRICK R to 3; the OUTBOX stays where it was");
    speakerStep(s, m, 10, +1);check(s.align == SpeakerAlignDefault, "ALIGN on at its default");
  }
  // ---- GRANOLA: a track on 3-4 with its REVERB tail, one dry on 1-2
  {
    SpeakerRoute r;r.present = 0xf;speakerPublish(r);
    GranolaAudio a;a.activate(true);
    GranolaState st;
    std::vector<float> tone(44100 * 3 * 2);
    for (size_t i = 0; i < tone.size() / 2; ++i) tone[i * 2] = tone[i * 2 + 1] = float(.5 * std::sin(2 * Pi * 330 * double(i) / 44100));
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = samples[1] = granolaFromFrames(tone, 44100, "T");
    st.track[0].playing = st.track[1].playing = true;
    st.track[0].reverb = .9f;st.track[0].delay = 0;st.track[0].out = 1;   // 3-4, a full REVERB send
    st.track[1].reverb = 0;st.track[1].delay = 0;st.track[1].out = 0;     // 1-2, dry
    st.fx.reverbDecay = 90;
    a.submit(st, samples);
    std::vector<float> out(512), chans(256 * SpeakerChannels);std::array<double, SpeakerChannels> on{}, tail{};
    bool spread = false;
    for (int b = 0; b < 344; ++b) {
      spread = a.render(out.data(), 256, chans.data());
      for (int i = 0; i < 256; ++i) for (int c = 0; c < SpeakerChannels; ++c) { const double v = chans[size_t(i * SpeakerChannels + c)];on[size_t(c)] += v * v; check(std::isfinite(v) && std::fabs(v) <= .98, "bounded"); }
    }
    check(spread, "spread: a track plays off 1-2");
    st.playAll(false);a.submit(st, samples);
    for (int b = 0; b < 172; ++b) {
      a.render(out.data(), 256, chans.data());
      if (b < 69) continue;
      for (int i = 0; i < 256; ++i) for (int c = 0; c < SpeakerChannels; ++c) { const double v = chans[size_t(i * SpeakerChannels + c)];tail[size_t(c)] += v * v; }
    }
    fprintf(stderr, "GRANOLA spread: 3-4 tail %.3f, 1-2 tail %.6f\n", tail[2] + tail[3], tail[0] + tail[1]);
    check(on[0] > 1 && on[1] > 1 && on[2] > 1 && on[3] > 1, "both tracks reach their channels");
    check(on[4] == 0 && on[15] == 0, "nothing on the channels no track plays");
    check(tail[2] > .05 && tail[3] > .05, "3-4 carries track 1's REVERB tail");
    check(tail[0] < 1e-4 && tail[1] < 1e-4, "1-2 has no tail: track 2 sends nothing");
    // a track on 5-6 when nothing plays them: it falls back to 1-2, and nothing spreads
    st.track[0].out = 2;st.track[0].playing = true;st.track[1].playing = false;a.submit(st, samples);
    for (int b = 0; b < 4; ++b) spread = a.render(out.data(), 256, chans.data());
    check(!spread, "5-6 is not there: the stereo mix is all");
    speakerPublish(SpeakerRoute{});
  }
  // ---- a GRANOLA session keeps SPEAKERS and the OUTs
  {
    const auto root = (std::filesystem::temp_directory_path() / ("speakers-" + std::to_string(::getpid()))).string();
    std::filesystem::create_directories(root);std::string error;
    GranolaState g;g.speakers.assign("BRICK L", 5);g.speakers.align = 120;g.track[3].out = 8 + 6;
    LifebloodSession net, netBack;GranolaState back;
    check(saveGranola(g, net, root, 0, error) && loadGranola(back, netBack, root, 0, error), "GRANOLA: session round trip");
    check(back.speakers == g.speakers && back.track[3].out == 8 + 6, "GRANOLA: SPEAKERS and OUT survive the session");
    std::filesystem::remove_all(root);
  }
  puts("speakers ok");
}
