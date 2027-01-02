// GRANOLA: the engine's quality claims (no clicks from the stereo placement, no aliasing when
// pitched up, a BODY that only rings in key), the key a recording suggests, the controls, LIFEBLOOD
// over the six tracks, and the screens (GRANOLA_SCREENSHOTS=<dir> writes them).
#include "core.hpp"
#include "effects.hpp"
#include "fx_audio.hpp"
#include "granola.hpp"
#include "granola_ballsy.hpp"
#include "granola_bricks.hpp"
#include "granola_fugitive.hpp"
#include "granola_dsp.hpp"
#include "granola_mangler.hpp"
#include "granola_synth.h"
#include "lifeblood.hpp"
#include "studio.hpp"
#include "studio_recorder.hpp"
#include "ui.hpp"
#include <unistd.h>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <set>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>
using namespace amalthea;
static void check(bool b, const char *m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m); exit(1); } }
static const double Pi = 3.14159265358979323846;

static std::vector<float> tone(double seconds, std::initializer_list<double> hz, double amp = .3) {
  size_t n = size_t(seconds * 44100);
  std::vector<float> v(n * 2);
  for (size_t i = 0; i < n; ++i) {
    double x = 0;
    for (double f : hz) x += std::sin(2 * Pi * f * double(i) / 44100);
    v[i * 2] = v[i * 2 + 1] = float(x * amp / double(hz.size()));
  }
  return v;
}
static double goertzel(const std::vector<float> &stereo, size_t from, double hz) {
  double k = 2 * std::cos(2 * Pi * hz / 44100), s1 = 0, s2 = 0;
  for (size_t i = from; i < stereo.size() / 2; ++i) { double s = (stereo[i * 2] + stereo[i * 2 + 1]) * .5 + k * s1 - s2; s2 = s1; s1 = s; }
  return std::sqrt(std::max(0.0, s1 * s1 + s2 * s2 - k * s1 * s2));
}
static void funcEnter(Editor &e) { e.action(Action::Shift2Down);e.action(Action::Enter);e.action(Action::Shift2Up); }
static std::vector<float> run(GranolaAudio &a, double seconds) {
  std::vector<float> out(size_t(seconds * 44100) * 2);
  for (size_t at = 0; at < out.size() / 2; at += 256) a.render(out.data() + at * 2, int(std::min<size_t>(256, out.size() / 2 - at)));
  return out;
}
static void liveFrom(std::array<float, GranolaAllParams> &live, const GranolaSound &s) { for (int p = 0; p < GranolaAllParams; ++p) live[size_t(p)] = s.at(p); }
// The strongest of `hz` in frames [from, to) of the left channel (a Goertzel over the window).
static double band(const std::vector<float> &stereo, size_t from, size_t to, double hz) {
  double k = 2 * std::cos(2 * Pi * hz / 44100), s1 = 0, s2 = 0;
  for (size_t i = from; i < to && i < stereo.size() / 2; ++i) { double s = stereo[i * 2] + k * s1 - s2; s2 = s1; s1 = s; }
  return std::sqrt(std::max(0.0, s1 * s1 + s2 * s2 - k * s1 * s2));
}
static bool holEq(const HolosPatch &a, const HolosPatch &b) {
  if (a.layout != b.layout || a.recipe != b.recipe || a.space != b.space) return false;
  for (int u = 0; u < HolosUnits; ++u) { const auto &x = a.unit[size_t(u)], &y = b.unit[size_t(u)];
    if (x.kind != y.kind || x.sub != y.sub || x.sub2 != y.sub2 || x.seed != y.seed || x.v != y.v) return false; }
  for (int m = 0; m < HolosMacros; ++m) { const auto &x = a.macro[size_t(m)], &y = b.macro[size_t(m)];
    if (x.unit != y.unit || x.param != y.param || x.lo != y.lo || x.hi != y.hi) return false; }
  return true;
}
static double rms(const std::vector<float> &v, size_t from = 0) { double s = 0; for (size_t i = from * 2; i < v.size(); ++i) s += double(v[i]) * v[i]; return std::sqrt(s / double(std::max<size_t>(1, v.size() - from * 2))); }

int main(int argc, char **argv) {
  // ---- loading
  {
    // A 48 kHz file is converted to 44.1 kHz and keeps its pitch.
    auto at48 = std::vector<float>(48000 * 2 * 2);
    for (size_t i = 0; i < at48.size() / 2; ++i) at48[i * 2] = at48[i * 2 + 1] = float(.5 * std::sin(2 * Pi * 1000 * double(i) / 48000));
    auto s48 = granolaFromFrames(at48, 48000, "48");
    check(std::abs(s48->frames - 88200) < 4, "48 kHz becomes 44.1 kHz");
    std::vector<float> back(size_t(s48->frames) * 2);
    for (size_t i = 0; i < back.size(); ++i) back[i] = s48->level[0][i] / 32768.f;
    check(goertzel(back, 1000, 1000) > 20 * goertzel(back, 1000, 1100), "the converted tone stays at 1 kHz");
  }
  // ---- the engine: a smooth sine through a busy, wide cloud never clicks
  {
    GranolaAudio a;a.activate(true);
    GranolaState st;st.playAll(true);
    auto s = granolaFromFrames(tone(3, {220}, .7), 44100, "SINE");
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = s;
    auto &t = st.track[0];
    t.value[GPosition] = .3f; t.value[GSize] = .5f; t.value[GDensity] = .8f; t.value[GSpray] = .3f; t.width = 1; t.reverb = 0;
    a.submit(st, samples);
    auto out = run(a, 3);
    double r = rms(out, 22050);
    check(r > .05, "the cloud sounds");
    float jump = 0, peak = 0;
    for (size_t i = 22050; i + 1 < out.size() / 2; ++i)
      for (int c = 0; c < 2; ++c) { jump = std::max(jump, std::fabs(out[(i + 1) * 2 + c] - out[i * 2 + c])); peak = std::max(peak, std::fabs(out[i * 2 + c])); }
    // A 220 Hz sine moves at most 2*pi*220/44100 ~ 0.031 of its amplitude per sample; a click is many times that.
    check(jump < .06f * std::max(.2f, peak) * 3, "no step larger than the sine's own slope allows");
    check(peak <= .98f, "the limiter holds the ceiling");
    // Pitched up two octaves, an 8 kHz tone would alias to ~12 kHz; band-limited, it is gone.
    GranolaAudio b;b.activate(true);
    auto hi = granolaFromFrames(tone(3, {8000}, .7), 44100, "HI");
    samples[0] = hi;
    st.track[0].tune = 24;
    b.submit(st, samples);
    auto up = run(b, 2);
    st.track[0].tune = 0;
    GranolaAudio c;c.activate(true);c.submit(st, samples);
    auto plain = run(c, 2);
    check(rms(plain, 22050) > .05, "the 8 kHz tone sounds at its own pitch");
    check(rms(up, 22050) < rms(plain, 22050) * .05, "two octaves up, nothing folds back");
    // Stopped: the cloud stops making grains and falls silent.
    st.playAll(false); c.submit(st, samples);
    auto after = run(c, 2);
    check(rms(after, 44100) < 1e-4, "STOP silences the cloud");
    // The REVERB send: the cloud's tail rings on after STOP.
    st.playAll(true); st.track[0].reverb = 1; st.fx.reverbDecay = 70;
    GranolaAudio rv;rv.activate(true);rv.submit(st, samples);run(rv, 2);
    st.playAll(false); rv.submit(st, samples);
    auto tail = run(rv, 1);
    check(rms(tail, 11025) > 1e-3, "the reverb rings on after STOP");
    // The DELAY send: an echo after the cloud stops.
    st.playAll(true); st.track[0].reverb = 0; st.track[0].delay = 1; st.fx.delayFeedback = 70;
    GranolaAudio d;d.activate(true);d.submit(st, samples);run(d, 2);
    st.playAll(false); d.submit(st, samples);
    auto echo = run(d, 1);
    check(rms(echo, 11025) > 1e-3, "the delay echoes after STOP");
    // The DELAY's TONE: DARK takes the highs off the echoes, BRIGHT the lows, FLAT neither; and the
    // repeats darken as they go round.
    {
      auto echoes = [](int tone, int feedback) {
        EffectBuses b;MasterSettings m;m.extra[8] = {{30, uint8_t(feedback), 100}};b.configureMaster(m);b.setDelayColor(tone);
        uint32_t r = 1;std::vector<float> out(30000);
        for (size_t i = 0; i < out.size(); ++i) {
          float x = 0;if (i < 1000) { r = r * 1664525u + 1013904223u;x = (int32_t(r) / 2147483648.f) * .5f; }
          float l = 0, rr = 0;b.delay(x, x, l, rr);out[i] = l + rr;
        }
        return out;
      };
      auto high = [](const std::vector<float> &v, size_t from, size_t to) { double d = 0, e = 0;for (size_t i = from + 1; i < to; ++i) { d += double(v[i] - v[i - 1]) * (v[i] - v[i - 1]);e += double(v[i]) * v[i]; } return e > 0 ? d / e : 0; };
      auto low = [](const std::vector<float> &v, size_t from, size_t to) { double m = 0, e = 0, s = 0;for (size_t i = from; i < to; ++i) { s += v[i];if (i >= from + 64) s -= v[i - 64];m += (s / 64) * (s / 64);e += double(v[i]) * v[i]; } return e > 0 ? m / e : 0; };
      const size_t len = size_t(44100 * .02 * std::pow(100.0, .3)), a = len, b = len + 1400;
      const auto flat = echoes(50, 0), dark = echoes(10, 0), bright = echoes(90, 0);
      double ef = 0;for (size_t i = a; i < b; ++i) ef += double(flat[i]) * flat[i];
      fprintf(stderr, "TONE: high flat %.3f dark %.3f bright %.3f; low flat %.4f dark %.4f bright %.4f\n", high(flat, a, b), high(dark, a, b), high(bright, a, b), low(flat, a, b), low(dark, a, b), low(bright, a, b));
      check(ef > 1 && high(flat, a, b) > 1.5, "FLAT: the echo as bright as the noise");
      check(high(dark, a, b) < high(flat, a, b) * .2, "DARK: the first echo already darker");
      check(low(bright, a, b) < low(flat, a, b) * .5 && high(bright, a, b) > high(flat, a, b), "BRIGHT: its lows thinned");
      const auto round = echoes(25, 60);
      check(high(round, 2 * len, 2 * len + 1400) < high(round, a, b) * .8, "each repeat darker than the one before");
      std::vector<float> loud(round.begin(), round.end());float peak = 0;for (float v : loud) peak = std::max(peak, std::fabs(v));
      const auto hot = echoes(100, 100);float hp = 0;for (float v : hot) hp = std::max(hp, std::fabs(v));
      check(std::isfinite(hp) && hp < 4, "BRIGHT at full FEEDBACK stays bounded");
    }
    // MUTE, and SOLO on another track: the cloud falls silent, without a click; unmuted it returns.
    st.playAll(true); st.track[0].delay = 0; samples[0] = s;   // the 220 Hz sine again
    GranolaAudio mu;mu.activate(true);mu.submit(st, samples);run(mu, 1);
    st.track[0].mute = true;mu.submit(st, samples);
    auto muted = run(mu, 1);
    check(rms(muted, 22050) < 1e-4, "MUTE silences the track");
    float step = 0;for (size_t i = 0; i + 1 < 2048; ++i) step = std::max(step, std::fabs(muted[(i + 1) * 2] - muted[i * 2]));
    check(step < .1f, "and fades it out, no click");
    st.track[0].mute = false;st.track[1].solo = true;mu.submit(st, samples);
    check(rms(run(mu, 1), 22050) < 1e-4, "another track's SOLO silences it too");
    st.track[1].solo = false;mu.submit(st, samples);
    check(rms(run(mu, 1), 22050) > .05, "and it comes back");
    // LFOS switched off: they stand still (none reported moving); on again, they run.
    {
      auto st2 = st;uint32_t seed = 5;granolaRandomizeLfos(st2.track[0], seed);
      GranolaAudio lf;lf.activate(true);lf.submit(st2, samples);run(lf, .5);lf.report(st2);
      float moving = 0;for (float v : st2.lfoNow[0]) moving += std::fabs(v);
      st2.track[0].lfoOff = true;lf.submit(st2, samples);run(lf, .5);lf.report(st2);
      float still = 0;for (float v : st2.lfoNow[0]) still += std::fabs(v);
      st2.track[0].lfoOff = false;lf.submit(st2, samples);run(lf, .5);lf.report(st2);
      float again = 0;for (float v : st2.lfoNow[0]) again += std::fabs(v);
      check(moving > 0 && still == 0 && again > 0, "LFOS OFF: they stop; on, they run again");
    }
    // FADE IN / OUT (2 s each): PLAY rises gradually, STOP falls gradually and the track runs until silent.
    {
      auto st2 = st;st2.track[1] = GranolaTrackState{};st2.playAll(false);st2.track[0].fadeIn = st2.track[0].fadeOut = 8;
      check(granolaFadeSeconds(8) == 2, "step 8 is two seconds");
      GranolaAudio fa;fa.activate(true);fa.submit(st2, samples);run(fa, .2);
      st2.track[0].playing = true;fa.submit(st2, samples);
      auto rise = run(fa, 2.5);
      auto window = [](const std::vector<float> &v, double from, double to) { std::vector<float> w(v.begin() + long(from * 44100) * 2, v.begin() + long(to * 44100) * 2); return rms(w); };
      const double early = window(rise, .2, .45), middle = window(rise, .9, 1.1), full = window(rise, 2.2, 2.5);
      fprintf(stderr, "FADE IN: %.4f, %.4f, %.4f\n", early, middle, full);
      check(early < full * .15 && middle > early * 2 && middle < full * .5 && full > .05, "FADE IN: the track rises over two seconds");
      st2.track[0].playing = false;fa.submit(st2, samples);
      auto fall = run(fa, 2.5);
      const double start = window(fall, 0, .25), half = window(fall, .9, 1.1), end = window(fall, 2.2, 2.5);
      fprintf(stderr, "FADE OUT: %.4f, %.4f, %.4f\n", start, half, end);
      check(start > full * .6 && half < start * .5 && half > end * 3 && end < 1e-4, "FADE OUT: it falls over two seconds, then is silent");
      float step = 0;for (size_t i = 0; i + 1 < rise.size() / 2; ++i) step = std::max(step, std::fabs(rise[(i + 1) * 2] - rise[i * 2]));
      check(step < .1f, "no click on the way up");
    }
  }
  // ---- the BODY rings in key: noise through it, energy on the strings' notes
  {
    GranolaAudio a;a.activate(true);
    std::vector<float> noise(44100 * 4 * 2);
    uint32_t s = 7;
    for (auto &v : noise) { s = s * 1664525u + 1013904223u; v = float(int32_t(s) >> 8) / 8388608.f * .5f; }
    GranolaState st;st.playAll(true);st.root = 0;st.scale = 2;   // C MINOR
    auto smp = granolaFromFrames(noise, 44100, "NOISE");
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = smp;
    st.track[0].value[GBody] = 1;st.track[0].ring = .8f;
    a.submit(st, samples);
    auto out = run(a, 4);
    auto notes = granolaBodyNotes(0, 2);
    check(notes[0] == 48 && notes[3] == 63, "C MINOR strings: C3 .. and the minor third Eb4");
    // Each string's note against the semitone above it (the strongest bin within +-1 Hz of each).
    auto band = [&](double hz) { double m = 0; for (double f = hz - 1; f <= hz + 1; f += .25) m = std::max(m, goertzel(out, 44100, f)); return m; };
    double on = 0, off = 0;
    for (int k = 0; k < 3; ++k) { double hz = 440 * std::pow(2.0, (notes[size_t(k)] - 69) / 12.0); on += band(hz); off += band(hz * 1.0594631); }
    if (getenv("GRANOLA_PROBE")) fprintf(stderr, "on %.1f off %.1f rms %.3f\n", on, off, rms(out, 44100));
    check(on > 3 * off, "the strings ring on their notes, not a semitone away");
    check(rms(out, 44100) < .9, "the strings stay bounded");
  }
  // ---- the controls
  {
    Editor e;e.page = Page::Appliances;
    for (int i = 0; i < 2; ++i) e.action(Action::Down);
    e.applianceItem = 3;e.action(Action::Right);e.action(Action::Right);
    check(e.applianceItem == 5, "GRANOLA is the sixth card");
    e.action(Action::Enter);
    check(e.inGranola() && e.page == Page::GranolaTrack && e.granola, "Enter opens GRANOLA on its track page");
    auto &g = *e.granola;
    // One track to begin with (build 217, as DRUMATIC's rows): F1 / F2 past it rest on the +, ENTER adds the next.
    check(g.tracks == 1 && g.selected == 0 && !g.plus, "a blank GRANOLA shows one track");
    e.action(Action::ShiftDown);e.action(Action::Play);e.action(Action::ShiftUp);
    check(g.track[0].playing && !g.track[1].playing, "SHIFT + PLAY starts only the tracks shown");
    e.action(Action::ShiftDown);e.action(Action::Play);e.action(Action::ShiftUp);check(!g.anyPlaying(), "and stops them");
    e.action(Action::NextTrack);check(g.plus && g.selected == 0, "F2 past the last track: the +");
    e.action(Action::Back);check(!g.plus && g.tracks == 1, "anything else leaves the +, no track added");
    e.action(Action::PrevTrack);check(g.plus, "F1 from the first track: round to the +");
    e.action(Action::Enter);check(g.tracks == 2 && g.selected == 1 && !g.plus && !g.track[1].filled(), "ENTER on the +: track 2, empty, selected");
    e.action(Action::Mixer);e.action(Action::NextTrack);check(!g.plus && g.selected == 0, "the MIXER: F2 goes round the tracks, no +");
    e.action(Action::Mixer);
    while (g.tracks < GranolaTracks) { for (int i = 0; i <= GranolaTracks && !g.plus; ++i) e.action(Action::NextTrack);check(g.plus, "F2 reaches the +");e.action(Action::Enter); }
    check(g.selected == GranolaTracks - 1, "up to six");
    e.action(Action::NextTrack);check(!g.plus && g.selected == 0, "at six: no +, F2 goes round");
    { // snapshots, undo and sessions hold the tracks shown; an older session shows every track with a sound
      GranolaState h;h.tracks = 3;h.track[2].path = "/card/x.wav";h.track[2].name = "X";
      granolaStoreSnapshot(h, 0, nullptr);auto undo = granolaUndoTake(h, nullptr);
      h.tracks = 5;h.selected = 4;h.track[4].playing = true;
      granolaRecallSnapshot(h, 0, nullptr);check(h.tracks == 3 && h.selected == 2 && !h.track[4].playing, "a snapshot recalls the tracks shown");
      h.tracks = 6;granolaUndoPut(h, undo.get(), false);check(h.tracks == 3, "undo too");
      auto dir = std::filesystem::temp_directory_path() / (std::string("granola-tracks-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
      std::string error;LifebloodSession net;h.tracks = 4;granolaStoreSnapshot(h, 1, nullptr);h.tracks = 2;
      check(saveGranola(h, net, dir.string(), 0, error), "a session saves");
      GranolaState back;LifebloodSession nb;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");
      check(back.tracks == 2 && back.snapshots[1].tracks == 4, "with its tracks shown, and its snapshots'");
      { // a session saved before build 217: no tracks line
        const auto path = granolaSessionPath(dir.string(), 0);std::ifstream in(path);std::string text, line;
        while (std::getline(in, line)) if (line.rfind("tracks ", 0) && line.rfind("snaptracks ", 0)) text += line + "\n";
        in.close();std::ofstream(path, std::ios::trunc) << text; }
      GranolaState old;check(loadGranola(old, nb, dir.string(), 0, error), "an older session loads");
      check(old.tracks == 3, "and shows every track with a sound");
      old.tracks = 1;granolaRecallSnapshot(old, 1, nullptr);check(old.tracks == 3, "as does its older snapshot");
      std::filesystem::remove_all(dir); }
    e.action(Action::Play);check(g.track[0].playing && !g.track[1].playing, "PLAY starts the current track only");
    e.action(Action::ShiftDown);e.action(Action::Play);e.action(Action::ShiftUp);check(!g.anyPlaying(), "SHIFT + PLAY stops every track when any plays");
    e.action(Action::ShiftDown);e.action(Action::Play);e.action(Action::ShiftUp);
    { bool all = true;for (auto &tk : g.track) all &= tk.playing;check(all, "and starts them all when none does"); }
    e.action(Action::Play);check(!g.track[0].playing && g.track[1].playing, "PLAY stops just this one");
    e.action(Action::Play);check(g.track[0].playing, "and starts it again");
    e.action(Action::Down);e.action(Action::Down);check(g.param == GSize, "DOWN chooses the next parameter");
    float before = g.track[0].value[GSize];
    e.action(Action::Right);check(g.track[0].value[GSize] > before, "RIGHT raises it");
    // BODY / TONE and LEVEL / PAN share a cell: SHIFT edits the second one. PITCH steps semitones.
    while (g.param != GSpray) e.action(Action::Down);
    { float spray = g.track[0].value[GSpray], width = g.track[0].width;
      e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);
      check(g.track[0].width > width && g.track[0].value[GSpray] == spray && e.notice == "WIDTH" && g.shown == GranolaWidthCell, "SHIFT on SPRAY widens the cloud"); }
    while (g.param != GBody) e.action(Action::Down);
    { float body = g.track[0].value[GBody], tone = g.track[0].value[GTone];
      e.action(Action::ShiftDown);e.action(Action::Left);e.action(Action::ShiftUp);
      check(g.track[0].value[GTone] < tone && g.track[0].value[GBody] == body && e.notice == "TONE", "SHIFT on BODY changes TONE");
      check(g.shown == GTone && g.shownSerial == e.noticeSerial, "its popup carries TONE's bar"); }
    e.action(Action::Down);check(g.param == GPitch, "PITCH follows BODY");
    e.action(Action::Right);e.action(Action::Right);check(granolaPitchSemitones(g.track[0].value[GPitch]) == 2 && e.noticeDetail == "+2 ST", "each click is a semitone");
    e.action(Action::ShiftDown);e.action(Action::Left);e.action(Action::ShiftUp);check(granolaPitchSemitones(g.track[0].value[GPitch]) == -10, "SHIFT: an octave");
    e.action(Action::Down);check(g.param == GLevel, "LEVEL is last");
    { float level = g.track[0].value[GLevel];
      e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);
      check(g.track[0].pan > 0 && g.track[0].value[GLevel] == level && e.notice == "PAN", "SHIFT on LEVEL pans"); }
    e.action(Action::Down);check(g.param == GPosition, "and wraps to POSITION");
    e.action(Action::NextTrack);check(g.selected == 1, "F2: the next track");
    e.action(Action::RandomizeColumn);check(g.track[1].value[GSize] != granolaParamDefault(GSize) || g.track[1].value[GDensity] != granolaParamDefault(GDensity), "X held draws a new cloud");
    // A: the LFO page. The die (UP from the first row, ENTER) rolls LFOs and routes.
    e.action(Action::ColumnSettings);check(e.page == Page::GranolaLfo && g.lfoTab == 0, "A opens the LFO page on LFOS");
    g.lfoRow = 0;e.action(Action::Up);check(g.lfoRow == -1, "UP from the first row reaches the die");
    e.action(Action::Enter);
    bool any = false;for (auto &l : g.track[1].lfo) any |= l.shape != GLfoOff;
    int routes = 0;for (auto &row : g.track[1].mod) for (int k = 0; k < GranolaLfos; ++k) if (row[size_t(k)]) { routes++; check(g.track[1].lfo[size_t(k)].shape != GLfoOff, "every route comes from a running LFO"); }
    check(any && routes >= 2, "the die draws LFOs and routes");
    e.action(Action::Down);e.action(Action::Right);check(g.track[1].lfo[0].shape != GLfoOff, "RIGHT changes LFO 1's SHAPE");
    e.action(Action::Down);{ float r = g.track[1].lfo[0].rate;e.action(Action::Right);check(g.track[1].lfo[0].rate > r || r >= GranolaRateMax, "and its RATE"); }
    e.action(Action::NextTrack);check(g.lfoTab == 1 && g.selected == 1, "F2 on the LFO page: the MATRIX, same track");
    g.lfoRow = GdCutoff;g.lfoColumn = 0;e.action(Action::Right);check(g.lfoColumn == 1, "RIGHT moves across the LFOs");
    { int before = g.track[1].mod[GdCutoff][1];e.action(Action::Enter);check(g.lfoEdit, "ENTER edits the cell");
      e.action(Action::Right);check(g.track[1].mod[GdCutoff][1] == std::min(100, before + 5), "RIGHT raises the amount by 5");
      e.action(Action::Enter);check(!g.lfoEdit, "ENTER again stops editing"); }
    { // X held on the LFO page: its own tab alone (the LFOs, or the matrix); the die both
      auto &t1 = g.track[1];auto same = [](const std::array<GranolaLfo, GranolaLfos> &a, const std::array<GranolaLfo, GranolaLfos> &b) {
        for (int k = 0; k < GranolaLfos; ++k) if (a[size_t(k)].shape != b[size_t(k)].shape || a[size_t(k)].rate != b[size_t(k)].rate || a[size_t(k)].phase != b[size_t(k)].phase) return false; return true; };
      const auto keepL = t1.lfo;const auto keepM = t1.mod;const int keepRow = g.lfoRow, keepTab = g.lfoTab;
      g.lfoEdit = false;g.lfoRow = 0;
      auto lfos = t1.lfo;auto mod = t1.mod;g.lfoTab = 1;e.action(Action::RandomizeColumn);
      check(same(t1.lfo, lfos) && t1.mod != mod && e.notice == "NEW MATRIX", "X held on the MATRIX: the matrix alone");
      lfos = t1.lfo;mod = t1.mod;g.lfoTab = 0;e.action(Action::RandomizeColumn);
      check(!same(t1.lfo, lfos) && t1.mod == mod && e.notice == "NEW LFOS", "X held on LFOS: the LFOs alone");
      bool alive = true;for (int d = 0; d < GranolaDests; ++d) for (int k = 0; k < GranolaLfos; ++k) if (t1.mod[size_t(d)][size_t(k)]) alive &= t1.lfo[size_t(k)].shape != GLfoOff;
      check(alive, "every routed LFO keeps running");
      lfos = t1.lfo;mod = t1.mod;g.lfoRow = -1;e.action(Action::Enter);check(!same(t1.lfo, lfos) && t1.mod != mod, "the die: both");
      t1.lfo = keepL; t1.mod = keepM; g.lfoRow = keepRow; g.lfoTab = keepTab; }
    e.action(Action::ColumnSettings);check(e.page == Page::GranolaTrack, "A returns to the track");
    { // A held: the LFOs off, kept; held again, on as they were; only the die replaces them
      const auto lfos = g.track[1].lfo;const auto mod = g.track[1].mod;
      e.action(Action::LockFxLfos);
      check(g.track[1].lfoOff && g.track[1].lfo[0].shape == lfos[0].shape && g.track[1].mod == mod && e.notice == "LFOS OFF", "A held switches the LFOs off, routes kept");
      check(!g.track[1].modulates(GdCutoff), "switched off, nothing is modulated");
      e.action(Action::ColumnSettings);e.action(Action::ColumnSettings);
      check(g.track[1].lfoOff && g.track[1].mod == mod, "the LFO page leaves them off");
      e.action(Action::LockFxLfos);
      bool same = g.track[1].mod == mod;for (int k = 0; k < GranolaLfos; ++k) same &= g.track[1].lfo[size_t(k)].shape == lfos[size_t(k)].shape && g.track[1].lfo[size_t(k)].rate == lfos[size_t(k)].rate;
      check(!g.track[1].lfoOff && same && e.notice == "LFOS ON" && g.track[1].modulates(GdCutoff), "held again: on, the same LFOs and routes");
      e.action(Action::LockFxLfos);e.action(Action::ColumnSettings);g.lfoRow = -1;e.action(Action::Enter);
      check(!g.track[1].lfoOff && g.track[1].hasLfos(), "the die: a new set, switched on");
      e.action(Action::ColumnSettings);
      GranolaSound bare;check(!bare.hasLfos(), "a fresh track has none");
      const int was = g.selected;g.selected = 4;g.track[4].lfo = {};g.track[4].mod = {};e.action(Action::LockFxLfos);
      check(!g.track[4].lfoOff && e.notice == "NO LFOS", "with none, A held says so");g.selected = was; }
    e.action(Action::TrackSettings);check(e.page == Page::GranolaSettings, "B: track settings");
    check(granolaSettingTab(g.setting) == TtSource, "it opens on the SOURCE tab");
    { const int track = g.selected;
      e.shift = true;e.action(Action::NextTrack);e.shift = false;
      check(granolaSettingTab(g.setting) == TtTone && g.setting == GsTune && g.selected == track, "SHIFT + F2: the TONE tab, on TUNE, the track kept");
      e.action(Action::Right);check(g.track[1].tune == 1, "TUNE in semitones");
      for (int i = 0; i < 6; ++i) e.action(Action::Down);
      check(granolaSettingTab(g.setting) == TtTone, "UP / DOWN stay in the tab");
      e.shift = true;e.action(Action::NextTrack);check(g.setting == GsLevel, "MIX: LEVEL first");
      e.action(Action::NextTrack);check(g.setting == GsFadeIn, "FADE: FADE IN first");
      e.action(Action::NextTrack);check(g.setting == GsSource, "round to SOURCE");
      e.action(Action::PrevTrack);e.shift = false;check(g.setting == GsFadeIn, "SHIFT + F1: back");
      e.action(Action::Right);e.action(Action::Right);check(g.track[1].fadeIn == 2 && e.noticeDetail == granolaFadeText(2), "FADE IN steps");
      e.action(Action::Down);check(g.setting == GsFadeOut, "then FADE OUT");
      e.shift = true;e.action(Action::Right);e.shift = false;check(g.track[1].fadeOut == 4, "SHIFT: four steps at once");
      e.action(Action::NextTrack);check(g.selected == (track + 1) % GranolaTracks, "F2 alone still chooses the track");
      e.action(Action::PrevTrack);g.track[1].fadeIn = g.track[1].fadeOut = 0;g.setting = GsTune; }
    e.action(Action::TrackSettings);check(e.page == Page::GranolaTrack, "B again returns");
    { // MIXER: FUNC + bottom-middle, a fader per track and nothing else
      SessionButton b;e.shift2 = true;b.press(0, e);check(b.release(10) == Action::Mixer, "FUNC + bottom-middle: the mixer");e.shift2 = false;
      const int was = g.selected;
      e.action(Action::Mixer);check(e.page == Page::GranolaMixer && g.selected == was, "the mixer opens on the track last shown");
      e.action(Action::Right);const int k = g.selected;check(k == (was + 1) % GranolaTracks, "RIGHT: the next strip, the selected track");
      auto &m = g.track[size_t(k)];m.value[GLevel] = .5f;const float lv = .5f;
      e.action(Action::Down);check(std::fabs(m.value[GLevel] - (lv - .01f)) < 1e-4f, "DOWN lowers its fader, no ENTER first");
      e.action(Action::ShiftDown);e.action(Action::Up);e.action(Action::ShiftUp);check(std::fabs(m.value[GLevel] - (lv + .09f)) < 1e-4f, "SHIFT + UP: ten steps");
      e.action(Action::Enter);e.action(Action::Up);check(std::fabs(m.value[GLevel] - (lv + .1f)) < 1e-4f && !m.mute && !m.solo, "ENTER does nothing: no edit, no MUTE, no SOLO");
      e.action(Action::Left);check(g.selected == was && std::fabs(m.value[GLevel] - (lv + .1f)) < 1e-4f, "LEFT: the strip before, the fader left alone");
      e.action(Action::Cancel);check(e.page == Page::GranolaTrack, "CANCEL leaves");
      e.action(Action::Mixer);e.action(Action::Back);check(e.page == Page::GranolaTrack, "BACK too");
      e.action(Action::Mixer);e.action(Action::Mixer);check(e.page == Page::GranolaTrack, "the gesture again returns to the track");
      e.page = Page::LifebloodField;e.action(Action::Mixer);check(e.page == Page::GranolaMixer, "the mixer opens from LIFEBLOOD too");
      e.action(Action::TrackSettings);check(e.page == Page::GranolaSettings, "B from the mixer: track settings");
      e.action(Action::TrackSettings);
      // the same LEVEL in TRACK SETTINGS, right above PAN, whatever the track plays
      e.page = Page::GranolaSettings;g.setting = GsLevel;auto &s = g.track[size_t(g.selected)];s.value[GLevel] = .5f;
      e.action(Action::Right);check(std::fabs(s.value[GLevel] - .51f) < 1e-4f && e.notice == "LEVEL", "TRACK SETTINGS: LEVEL moves the fader");
      e.action(Action::Down);check(g.setting == GsPan, "PAN right below it");e.page = Page::GranolaTrack;g.setting = GsTune;
      for (int source = 0; source < 8; ++source) {
        GranolaTrackState q;(source == 1 ? q.lilliput : source == 2 ? q.weasel : source == 3 ? q.holos : source == 4 ? q.atom : source == 5 ? q.chown : source == 6 ? q.testy : source == 7 ? q.circuits : q.synth) = source != 0;
        std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(q, TtMix, rows);
        check(n >= 2 && n <= 6 && rows[0] == GsLevel && rows[1] == GsPan, "MIX: LEVEL, then PAN, on every SOURCE"); }
      s.value[GLevel] = m.value[GLevel] = GranolaTrackState{}.value[GLevel];g.selected = was;
    }
    { // OCTAVE: SHIFT + UP / DOWN on the track page, the cell left where it was
      auto &k = g.track[size_t(g.selected)];const int param = g.param;
      e.action(Action::ShiftDown);e.action(Action::Up);
      check(k.octave == 1 && g.param == param && e.notice == "OCTAVE" && e.noticeDetail == "+1" && g.shown == GranolaOctaveCell && g.octaveMove == 1, "SHIFT + UP: an octave up, shown");
      for (int i = 0; i < 5; ++i) e.action(Action::Up);
      check(k.octave == GranolaOctaves && g.octaveMove == 0, "no further than +3");
      for (int i = 0; i < 4; ++i) e.action(Action::Down);
      check(k.octave == -1 && e.noticeDetail == "-1" && g.octaveMove == -1, "SHIFT + DOWN: down");
      e.action(Action::Up);e.action(Action::ShiftUp);check(k.octave == 0 && e.noticeDetail == "0", "back to where it was");
      e.action(Action::Down);check(g.param != param && k.octave == 0, "UP / DOWN alone still choose the cell");
      e.action(Action::Up); }
    // SNAPSHOTS: bottom-middle; hold stores, tap recalls.
    e.action(Action::Patterns);check(e.page == Page::GranolaSnapshots, "bottom-middle: the snapshots");
    e.action(Action::Right);e.action(Action::SavePattern);
    check(g.stored[1] && g.activeSnapshot == 1, "a hold stores snapshot 2");
    float kept = g.track[1].value[GSize];
    const int keptOctave = g.track[1].octave, keptRoot = g.root;const bool keptMute = g.track[1].mute;
    g.track[1].value[GSize] = kept > .5f ? .1f : .9f;g.track[1].octave = keptOctave == 2 ? 1 : 2;g.track[1].mute = !keptMute;g.root = (keptRoot + 5) % 12;
    const auto generation = e.granolaLifeblood->network.generation;
    e.action(Action::LoadPattern);check(g.track[1].value[GSize] == kept, "a tap brings it back");
    check(g.track[1].octave == keptOctave && g.track[1].mute == keptMute && g.root == keptRoot, "the whole machine: OCTAVE, MUTE, the key");
    check(e.granolaLifeblood->network.generation != generation, "and LIFEBLOOD's network is sent again");
    e.action(Action::Cancel);check(e.page == Page::GranolaTrack, "and back to the track");
    // SESSIONS: SHIFT + bottom-middle; ENTER opens the session's settings: KEY, DELAY, REVERB.
    e.action(Action::Session);check(e.page == Page::GranolaSessions, "SHIFT + bottom-middle: the sessions");
    e.action(Action::SaveSession);check(g.sessionRequest == 2, "a hold asks for a save");g.sessionRequest = 0;
    e.action(Action::Enter);check(e.page == Page::GranolaSessionSettings && g.settingsTab == GtKey, "ENTER: the session's settings, KEY first");
    const int root0 = g.root, scale0 = g.scale;   // (a blank session's key is drawn)
    e.action(Action::Right);check(g.root == (root0 + 1) % 12 && g.keySet, "ROOT steps");
    e.action(Action::Down);e.action(Action::Right);check(g.scale == std::min(scale0 + 1, Scales - 1) || g.scale == (scale0 + 1) % Scales, "SCALE steps");
    e.action(Action::NextTrack);check(g.settingsTab == GtDelay, "F2: DELAY");
    int time = g.fx.delayTime;e.action(Action::Right);check(g.fx.delayTime == time + 1, "TIME steps");
    e.action(Action::NextTrack);check(g.settingsTab == GtReverb, "F2: REVERB");
    e.action(Action::NextTrack);check(g.settingsTab == GtCompressor, "F2: COMP");
    e.action(Action::NextTrack);check(g.settingsTab == GtSpeakers, "F2: SPEAKERS (always: the BRICK is one)");
    e.action(Action::NextTrack);check(g.settingsTab == GtKey, "and back round to KEY");
    e.action(Action::Cancel);check(e.page == Page::GranolaTrack, "back to the track");
    // The sends in TRACK SETTINGS.
    e.action(Action::TrackSettings);g.setting = GsLevel;while (g.setting != GsReverb) e.action(Action::Down);
    float send = g.track[1].reverb;e.action(Action::Right);check(g.track[1].reverb > send, "the REVERB send");
    e.action(Action::TrackSettings);
    e.action(Action::Master);check(e.inLifeblood() && e.inGranola() && g.lifeblood, "Y: LIFEBLOOD over the tracks");
    check(e.lifeblood && e.lifeblood->network.inputs == GranolaTracks, "its inputs are the six tracks");
    e.action(Action::RandomizeColumn);   // LIFEBLOOD's own X: a network grows
    check(e.lifeblood->network.count() > 0, "LIFEBLOOD's controls take over");
    // LIFEBLOOD is a plug-in here: SHIFT + bottom-middle opens its settings (it has no sessions).
    e.action(Action::Session);check(e.page == Page::LifebloodSettings, "SHIFT + bottom-middle: LIFEBLOOD's settings");
    e.action(Action::Back);check(e.page == Page::LifebloodField, "BACK: the field");
    e.action(Action::Patterns);check(e.page == Page::LifebloodSnapshots, "bottom-middle: LIFEBLOOD's snapshots");
    e.action(Action::Back);
    e.action(Action::Back);check(e.page == Page::GranolaTrack, "BACK returns to the track");
    e.action(Action::Master);check(e.page == Page::LifebloodField, "Y: the field again");
    e.action(Action::NextTrack);check(e.page == Page::LifebloodField, "F2 on the field: still the field (the next vertex)");
    e.action(Action::PrevTrack);check(e.page == Page::GranolaTrack, "F1 on the field returns to the track (build 157)");
    // Leaving: the exit prompt, YES leaves without a save step; nothing is kept (entered again, it is blank).
    e.action(Action::Shift2Down);e.action(Action::ShiftDown);e.action(Action::ShiftUp);e.action(Action::Shift2Up);
    check(e.exitStage == Editor::ExitStage::Confirm, "FUNC then SHIFT asks to leave");
    e.action(Action::Right);e.action(Action::Enter);
    check(e.exitStage == Editor::ExitStage::Save, "YES asks whether to save");
    e.action(Action::Enter);   // NO
    check(e.page == Page::Appliances && !e.inGranola() && !e.granola, "NO leaves, nothing kept");
  }
  // ---- the SYNTH: VASCULAR's line, in the key; the hybrid; the render the grains read
  {
    // Every pitch engine with every rhythm engine: notes inside the line, in the scale, held, not silent.
    const uint16_t minor = scaleMask(2);
    for (int p = 0; p < GranolaPitchEngines; ++p)
      for (int r = 0; r < GranolaRhythmEngines; ++r)
        for (int bars = 1; bars <= 4; bars += 3) {
          GranolaLineDesign d;d.pitch = uint8_t(p);d.rhythm = uint8_t(r);d.bars = uint8_t(bars);d.complexity = 70;d.swing = 30;
          int ticks = 0;
          auto notes = granolaLine(d, uint32_t(7 + p * 31 + r * 7 + bars), minor, ticks);
          check(ticks == bars * GranolaTicksPerBar, "a line is its bars long");
          check(!notes.empty(), "every engine pair plays");
          int last = -1;
          for (auto &n : notes) {
            check(n.tick >= 0 && n.tick < ticks && n.tick > last, "notes in order, inside the line, one a tick");
            check(minor & (1 << (((n.semitones % 12) + 12) % 12)), "in the scale");
            check(n.duration >= 2 && n.velocity >= 20 && n.velocity <= 127, "held, and heard");
            last = n.tick;
          }
        }
    { GranolaLineDesign d = granolaDrawLine(5, GsyKeys);int a = 0, b = 0;auto x = granolaLine(d, 5, minor, a), y = granolaLine(d, 5, minor, b);
      bool same = x.size() == y.size();for (size_t i = 0; same && i < x.size(); ++i) same = x[i].tick == y[i].tick && x[i].semitones == y[i].semitones;
      check(same && a == b, "a line comes back the same from its seed"); }
    // Every recipe sounds, at both ends of BLEND (4-OP alone, HIVE alone), and never blows up.
    check(granolaSynthRecipes() >= 30, "a wide spread of recipes");
    for (int r = 0; r < granolaSynthRecipes(); ++r)
      for (int end = 0; end < 2; ++end) {
        GranolaSynth y;granolaDrawSynthSound(y, r, 100 + uint32_t(r));
        check(y.recipe == r && y.seed, "a recipe draws its own sound");
        auto v = y.value;v[GsyBlend] = int16_t(end ? 127 : 0);
        granola_synth_note n{0, 30000, 60, 100};std::vector<float> o(66150);
        granola_synth_render(y.recipe, y.seed, v.data(), &n, 1, o.data(), int(o.size()));
        double e2 = 0;bool finite = true;
        for (float x : o) { e2 += double(x) * x; finite &= std::isfinite(x) && std::fabs(x) < 8; }
        check(finite && e2 > 1e-3, end ? "HIVE alone sounds" : "4-OP alone sounds");
      }
    // The two halves are independent: HIVE's SPREAD changes nothing when BLEND is all 4-OP, and 4-OP's
    // FEEDBACK nothing when it is all HIVE.
    {
      GranolaSynth y;granolaDrawSynthSound(y, 0, 3);
      auto render = [&](std::array<int16_t, GranolaSynthValues> v) { granola_synth_note n{0, 20000, 60, 100};std::vector<float> o(30000);granola_synth_render(y.recipe, y.seed, v.data(), &n, 1, o.data(), 30000);return o; };
      auto a = y.value, b = y.value;a[GsyBlend] = b[GsyBlend] = 0;a[GsySpread] = 0;b[GsySpread] = 127;
      check(render(a) == render(b), "SPREAD belongs to HIVE alone");
      a = y.value;a[GsyBlend] = 127;b = a;a[GsyFeedback] = 0;b[GsyFeedback] = 127;
      check(render(a) == render(b), "FEEDBACK belongs to 4-OP alone");
      a[GsyCutoff] = 20;b = a;b[GsyCutoff] = 110;
      check(render(a) != render(b), "CUTOFF is the shared voice's");
    }
    // Sound and line go together: every recipe has a kind of line, its tempo in the kind's range; a drone
    // holds a note or so a bar, a metal line runs faster than a pad's.
    {
      int seen[GranolaSynthStyles] = {};
      for (int r = 0; r < granolaSynthRecipes(); ++r) {
        const int st = granola_synth_recipe_style(r);
        check(st >= 0 && st < GranolaSynthStyles, "a recipe has a kind of line");
        ++seen[st];
      }
      bool all = true;for (int k : seen) all = all && k > 0;
      check(all, "every kind of line has recipes");
      double drone = 0, metal = 0, droneNotes = 0;int n = 0;
      for (uint32_t seed = 1; seed <= 40; ++seed) {
        GranolaSynth d, m;
        granolaDrawSynthSound(d, 0, seed);while (granolaSynthStyle(d) != GsyDrone) granolaDrawSynthSound(d, (d.recipe + 1) % granolaSynthRecipes(), seed);
        granolaDrawSynthSound(m, 0, seed);while (granolaSynthStyle(m) != GsyMetal) granolaDrawSynthSound(m, (m.recipe + 1) % granolaSynthRecipes(), seed);
        granolaDrawSynthLine(d, seed * 7);granolaDrawSynthLine(m, seed * 7);
        drone += granolaSynthTempo(d);metal += granolaSynthTempo(m);
        check(granolaSynthTempo(d) >= 40 && granolaSynthTempo(d) <= 66 && granolaSynthTempo(m) >= 110 && granolaSynthTempo(m) <= 170, "each kind's tempo in its range");
        int ticks = 0;auto notes = granolaLine(d.line, d.lineSeed, scaleMask(0), ticks, GsyDrone);
        check(int(notes.size()) <= ticks / GranolaTicksPerBar, "a drone: a note or so a bar");
        droneNotes += double(notes.size());++n;
      }
      check(metal / n > drone / n + 50, "a metal line runs faster than a drone's");
      check(droneNotes > 0, "drones still sound");
      GranolaSynth y;granolaDrawSynthSound(y, 0, 5);granolaDrawSynthLine(y, 6);
      const int before = granolaSynthStyle(y);int steps = 0;
      while (granolaSynthStyle(y) == before && steps++ < 40) granolaStepSynthRecipe(y, 1);
      check(y.line == granolaDrawLine(6, granolaSynthStyle(y)), "another kind of recipe: a line of its kind");
    }
    // The render: the line's length at the recipe's tempo, its notes, a sample the grains can read.
    {
      GranolaSynth y;granolaDrawSynthSound(y, 1, 11);granolaDrawSynthLine(y, 12);y.line.bars = 2;
      std::vector<GranolaNote> steps;int ticks = 0;
      auto s = granolaRenderSynth(y, 9, 2, steps, ticks);
      check(s && ticks == 2 * GranolaTicksPerBar && !steps.empty(), "rendered, with its steps");
      const int bpm = granolaSynthTempo(y);
      check(std::abs(s->frames - int(std::lround(2 * 4 * 60.0 / bpm * 44100))) < 4, "two bars at the recipe's tempo");
      check(s->path.empty() && s->name == granolaSynthRecipeName(1) && s->peaks.size() == size_t(GranolaPeaks), "named for its recipe, a waveform for the screen");
      float peak = 0;for (float p : s->peaks) peak = std::max(peak, p);
      check(peak > .5f && peak < .95f, "brought up to a healthy level");
    }
    // The controls: SOURCE, the SYNTH row, SHIFT + X held.
    {
      Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
      e.action(Action::TrackSettings);check(g.setting == GsSource, "TRACK SETTINGS opens on SOURCE");
      const uint64_t before = t.synthSerial;
      e.action(Action::Right);check(t.synth && t.syn.seed && t.syn.lineSeed && t.synthSerial != before && t.name == granolaSynthRecipeName(t.syn.recipe), "SOURCE: SYNTH draws a sound and a line");
      e.action(Action::Down);check(g.setting == GsEngine && t.syn.engine == GeHybrid, "then ENGINE, the HYBRID unless chosen");
      e.action(Action::Down);check(g.setting == GsSample, "then the recipe");
      e.action(Action::Up);e.action(Action::Up);check(g.setting == GsSource, "both ways");e.action(Action::Down);e.action(Action::Down);
      const int recipe = t.syn.recipe;const auto drawn = t.syn;e.action(Action::Right);
      check(e.page == Page::GranolaSettings && t.syn.recipe == (recipe + 1) % granolaSynthRecipes(), "the SYNTH row steps through the recipes, no page of its own");
      check(granolaSynthStyle(t.syn) == granolaSynthStyle(drawn) ? t.syn.line == drawn.line : t.syn.line == granolaDrawLine(drawn.lineSeed, granolaSynthStyle(t.syn)), "a recipe of another kind: a line of its kind");
      const auto before2 = t.syn;e.action(Action::Enter);check(t.syn.recipe == before2.recipe && t.syn.seed != before2.seed && t.syn.lineSeed != before2.lineSeed, "ENTER: the recipe drawn again, a new line");
      const auto sound = t.syn;e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
      check(t.syn.seed != sound.seed && t.syn.lineSeed != sound.lineSeed, "SHIFT + X held: a new sound and a new line");
      e.action(Action::Back);
      const auto cloud = t.value;const auto syn = t.syn;e.action(Action::RandomizeColumn);
      check(t.value != cloud && t.syn == syn, "X held alone: a new cloud, the sound kept");
      // ENGINE: RINGS, a family of it drawn from the same seed; and back.
      e.action(Action::TrackSettings);g.setting = GsEngine;const uint64_t serial = t.synthSerial;e.action(Action::Right);
      check(t.syn.engine == GeRings && t.syn.recipe < granolaSynthRecipes(GeRings) && t.synthSerial != serial && t.name == granolaSynthRecipeName(t.syn) && e.notice == "RINGS", "ENGINE: RINGS, one of its families");
      e.action(Action::Down);const int fam = t.syn.recipe;e.action(Action::Right);check(t.syn.recipe == (fam + 1) % granolaSynthRecipes(GeRings), "the SYNTH row steps through RINGS' families");
      e.action(Action::Up);e.action(Action::Left);check(t.syn.engine == GeHybrid && t.name == granolaSynthRecipeName(t.syn), "and back to the HYBRID");
      e.action(Action::TrackSettings);
      const auto kept = t.syn;
      e.action(Action::TrackSettings);g.setting = GsSource;e.action(Action::Left);check(!t.synth && t.syn == kept, "back to SAMPLE: the SYNTH kept for later");
      e.action(Action::Enter);check(e.page == Page::GranolaTrack && !t.synth, "ENTER on SOURCE: back to the track, the choice as it was");
      { std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);bool engine = false;for (int i = 0; i < n; ++i) engine |= rows[size_t(i)] == GsEngine;
        check(!engine, "a SAMPLE track has no ENGINE"); }
    }
    // RINGS: every family plays a line (a note, then another while it rings), finite and stereo; its notes
    // where they are written; the sympathetic strings tuned to the key.
    {
      check(granolaSynthRecipes(GeRings) == granola_rings_families() && granolaSynthRecipes(GeRings) >= 20, "every RINGS family is a recipe");
      int seen[GranolaSynthStyles] = {};
      for (int f = 0; f < granolaSynthRecipes(GeRings); ++f) {
        GranolaSynth y;y.engine = GeRings;granolaDrawSynthSound(y, f, 300 + uint32_t(f));++seen[granolaSynthStyle(y)];
        granola_synth_note n[2] = {{0, 20000, 57, 100}, {22050, 20000, 64, 100}};std::vector<float> o(size_t(66150) * 2);
        granola_rings_render(f, y.seed, 9, n, 2, o.data(), 66150);
        double e2 = 0, diff = 0;bool finite = true;
        for (size_t i = 0; i < o.size(); i += 2) { e2 += double(o[i]) * o[i] + double(o[i + 1]) * o[i + 1]; diff += std::fabs(o[i] - o[i + 1]); finite &= std::isfinite(o[i]) && std::fabs(o[i]) < 8; }
        if (getenv("GRANOLA_VERBOSE")) printf("rings %-14s e %.2f\n", granola_rings_family_name(f), e2);
        check(finite && e2 > 1e-2, "a RINGS family sounds");
        check(diff > 1e-3, "in stereo (ODD and EVEN)");
      }
      check(seen[GsyPluck] && seen[GsyBell] && seen[GsyDrone] && seen[GsyPad], "RINGS' families play plucks, bells, drones and pads");
      { // DARK HARP struck on A3: its pitch, not the note beside it
        int harp = 0;while (std::string(granola_rings_family_name(harp)) != "DARK HARP") ++harp;
        granola_synth_note n{0, 30000, 57, 100};std::vector<float> o(size_t(44100) * 2);
        granola_rings_render(harp, 5, 9, &n, 1, o.data(), 44100);
        std::vector<float> left(o.size());for (size_t i = 0; i < o.size(); i += 2) left[i] = left[i + 1] = o[i] + o[i + 1];
        check(band(left, 2205, 22050, 220) > 4 * band(left, 2205, 22050, 233), "RINGS plays the note it is given"); }
      // The render: two bars at the recipe's tempo, named for its family, at a healthy level.
      GranolaSynth y;y.engine = GeRings;granolaDrawSynthSound(y, 7, 11);granolaDrawSynthLine(y, 12);y.line.bars = 2;
      std::vector<GranolaNote> steps;int ticks = 0;
      const auto t0 = std::chrono::steady_clock::now();
      auto s = granolaRenderSynth(y, 9, 2, steps, ticks);
      const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
      if (getenv("GRANOLA_VERBOSE")) printf("rings render: %.2f s of sound in %.0f ms\n", s->seconds(), ms);
      check(s && std::abs(s->frames - int(std::lround(2 * 4 * 60.0 / granolaSynthTempo(y) * 44100))) < 4, "RINGS: two bars at the recipe's tempo");
      check(s->name == granolaSynthRecipeName(y) && s->name == granola_rings_family_name(7), "named for its family");
      float peak = 0;for (float p : s->peaks) peak = std::max(peak, p);
      check(peak > .5f && peak < .95f, "brought up to a healthy level");
    }
  }
  // FIBER, ANIMA, RUSSOLO, OBRADOR: the TRACKER's engines, every family a recipe that plays a line, named for it;
  // the ENGINE row goes through all six.
  {
    {
      GranolaSynth y;std::vector<std::string> names;
      for (int i = 0; i < GranolaSynthEngines; ++i) { names.push_back(granolaSynthEngineName(y.engine));granolaSetSynthEngine(y, (y.engine + 1) % GranolaSynthEngines);
        check(y.recipe >= 0 && y.recipe < granolaSynthRecipes(y.engine), "ENGINE: a recipe of the engine"); }
      check(y.engine == GeHybrid && names == std::vector<std::string>{"HYBRID", "RINGS", "FIBER", "ANIMA", "RUSSOLO", "OBRADOR", "METALBOX", "PULL", "TURN", "CORPUS"}, "the engines in their order: HYBRID to METALBOX, then PULL and TURN, CORPUS");
    }
    check(granolaSynthRecipes(GeFiber) == 87 && granolaSynthRecipes(GeAnima) == 28 && granolaSynthRecipes(GeRussolo) == 43 && granolaSynthRecipes(GeObrador) == 20, "the families the TRACKER draws (FIBER's tonal ones)");
    for (int engine : {int(GeFiber), int(GeAnima), int(GeRussolo), int(GeObrador)}) {
      int seen[GranolaSynthStyles] = {};std::vector<std::string> names;
      for (int f = 0; f < granolaSynthRecipes(engine); ++f) {
        GranolaSynth y;y.engine = engine;granolaDrawSynthSound(y, f, 300 + uint32_t(f));++seen[granolaSynthStyle(y)];names.push_back(granolaSynthRecipeName(y));
        granola_synth_note n[3] = {{0, 20000, 57, 100}, {22050, 20000, 64, 100}, {44100, 8000, 60, 90}};std::vector<float> o(size_t(66150) * 2);
        granola_engine_render(engine, f, y.seed, n, 3, o.data(), 66150);
        double e2 = 0, late = 0;bool finite = true;
        for (size_t i = 0; i < o.size(); i += 2) { const double v = double(o[i]) * o[i] + double(o[i + 1]) * o[i + 1];e2 += v;if (i >= size_t(44100) * 2) late += v;finite &= std::isfinite(o[i]) && std::isfinite(o[i + 1]) && std::fabs(o[i]) <= 8; }
        if (getenv("GRANOLA_VERBOSE")) printf("%-7s %-16s e %.2f late %.2f\n", granolaSynthEngineName(engine), names.back().c_str(), e2, late);
        check(finite && e2 > 1e-2, "a family sounds");
        check(late > 1e-4, "and is played again by a later note");
      }
      std::sort(names.begin(), names.end());
      check(std::adjacent_find(names.begin(), names.end()) == names.end(), "each family once");
      check(seen[GsyTexture] + seen[GsyDrone] > 0 && seen[GsyLead] + seen[GsyPluck] + seen[GsyBell] + seen[GsyMetal] > 0, "families play held lines and struck ones");
    }
    { // the families the TRACKER never draws stay out; FIBER's drums too
      bool none = true;
      for (int f = 0; f < granolaSynthRecipes(GeAnima); ++f) for (const char *x : {"VOYAGE", "LILT", "GOLDEN", "ORGAN"}) none &= std::string(granola_engine_family_name(GeAnima, f)) != x;
      for (int f = 0; f < granolaSynthRecipes(GeRussolo); ++f) for (const char *x : {"MAJOR TRI", "PENTATONIC"}) none &= std::string(granola_engine_family_name(GeRussolo, f)) != x;
      for (int f = 0; f < granolaSynthRecipes(GeFiber); ++f) for (const char *x : {"KICK", "SNARE", "CLOSED HAT", "KICK 909", "CONGA", "CRASH"}) none &= std::string(granola_engine_family_name(GeFiber, f)) != x;
      check(none, "no retired family, no drum"); }
    { // FIBER's KEYS struck on A3: its pitch, not the note beside it
      int keys = 0;while (std::string(granola_engine_family_name(GeFiber, keys)) != "KEYS") ++keys;
      granola_synth_note n{0, 30000, 57, 100};std::vector<float> o(size_t(44100) * 2);
      granola_engine_render(GeFiber, keys, 5, &n, 1, o.data(), 44100);
      std::vector<float> mono(o.size());for (size_t i = 0; i < o.size(); i += 2) mono[i] = mono[i + 1] = o[i] + o[i + 1];
      check(band(mono, 2205, 22050, 220) > 4 * band(mono, 2205, 22050, 233), "FIBER plays the note it is given"); }
    { // OBRADOR's POLY KEYS struck on A3: its pitch
      int keys = 0;while (std::string(granola_engine_family_name(GeObrador, keys)) != "POLY KEYS") ++keys;
      granola_synth_note n{0, 30000, 57, 100};std::vector<float> o(size_t(44100) * 2);
      granola_engine_render(GeObrador, keys, 5, &n, 1, o.data(), 44100);
      std::vector<float> mono(o.size());for (size_t i = 0; i < o.size(); i += 2) mono[i] = mono[i + 1] = o[i] + o[i + 1];
      check(band(mono, 2205, 22050, 220) > 4 * band(mono, 2205, 22050, 233), "OBRADOR plays the note it is given"); }
    { // the same sound twice: a render is the seed's
      granola_synth_note n[2] = {{0, 20000, 57, 100}, {22050, 20000, 64, 100}};std::vector<float> a(size_t(44100) * 2), b(a.size());
      granola_engine_render(GeAnima, 3, 77, n, 2, a.data(), 44100);granola_engine_render(GeAnima, 3, 77, n, 2, b.data(), 44100);
      check(a == b, "an ANIMA render is its seed's, every time"); }
    for (int engine : {int(GeFiber), int(GeAnima), int(GeRussolo), int(GeObrador)}) { // two bars, named for the family, at a healthy level
      GranolaSynth y;y.engine = engine;granolaDrawSynthSound(y, 4, 11);granolaDrawSynthLine(y, 12);y.line.bars = 2;
      std::vector<GranolaNote> steps;int ticks = 0;
      const auto t0 = std::chrono::steady_clock::now();
      auto s = granolaRenderSynth(y, 9, 2, steps, ticks);
      const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
      if (getenv("GRANOLA_VERBOSE")) printf("%s render: %.2f s of sound in %.0f ms\n", granolaSynthEngineName(engine), s->seconds(), ms);
      check(s && std::abs(s->frames - int(std::lround(2 * 4 * 60.0 / granolaSynthTempo(y) * 44100))) < 4, "two bars at the recipe's tempo");
      check(s->name == granolaSynthRecipeName(y) && s->name == granola_engine_family_name(engine, 4), "named for its family");
      float peak = 0;for (float p : s->peaks) peak = std::max(peak, p);
      check(peak > .5f && peak < .95f, "brought up to a healthy level");
    }
  }
  // ---- MANGLER: the sample played, cut and broken; pitch only ever changes at once
  {
    auto sine = granolaFromFrames(tone(4, {220}, .7), 44100, "SINE");
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = sine;
    auto setup = [&](GranolaState &st) { st.playAll(false);st.track[0].playing = true;st.track[0].mangler = true;st.track[0].reverb = 0;st.track[0].mangleSeed = 1234; };
    // Plain: the loop is the sample, at its own pitch.
    { GranolaAudio a;a.activate(true);GranolaState st;setup(st);a.submit(st, samples);auto out = run(a, 1);
      check(rms(out, 4410) > .05, "MANGLER plays the sample");
      check(band(out, 4410, 44100, 220) > 20 * band(out, 4410, 44100, 330), "at its own pitch"); }
    // OCTAVE: the whole track an octave up, at once.
    { GranolaAudio a;a.activate(true);GranolaState st;setup(st);a.submit(st, samples);run(a, .3);st.track[0].octave = 1;a.submit(st, samples);auto out = run(a, .5);
      check(band(out, 441, 22050, 440) > 10 * band(out, 441, 22050, 220), "OCTAVE +1: an octave up within 10 ms"); }
    // Spliced, stuttered, turned, dropped and skipped, three voices: every jump is crossfaded, never a click.
    { GranolaAudio a;a.activate(true);GranolaState st;setup(st);auto &t = st.track[0];
      t.at(MgLength) = .55f;t.at(MgSplice) = .6f;t.at(MgGlitch) = 1;t.at(MgDirection) = 1;t.at(MgVoices) = 1;
      a.submit(st, samples);auto out = run(a, 3);
      float jump = 0, peak = 0;
      for (size_t i = 4410; i + 1 < out.size() / 2; ++i)
        for (int c = 0; c < 2; ++c) { jump = std::max(jump, std::fabs(out[(i + 1) * 2 + c] - out[i * 2 + c])); peak = std::max(peak, std::fabs(out[i * 2 + c])); }
      check(rms(out, 4410) > .03, "a broken loop still sounds");
      // Three voices of a sine, at most an octave and a half up: each moves at most 2*pi*f/44100 per sample.
      check(jump < .2f * std::max(.2f, peak), "no clicks from the glitches");
      GranolaState::Mangle m;GranolaState view;a.report(view);m = view.mangle[0];
      check(m.pieces == granolaManglePiecesFit(.6f, .55f, .05f, 4) && m.pieces == 9 && m.voices == 3, "the screen sees the pieces and the three voices"); }
    // PITCH moves at once: right after a change to +12 the octave is there and nothing in between.
    { GranolaAudio a;a.activate(true);GranolaState st;setup(st);a.submit(st, samples);auto before = run(a, .5);
      st.track[0].value[GPitch] = .5f + 12 * granolaPitchStep;a.submit(st, samples);auto after = run(a, .3);
      const size_t w0 = 441, w1 = 441 + 1764;   // 10 ms after the change, a 40 ms window
      check(band(after, w0, w1, 440) > 10 * band(after, w0, w1, 330), "PITCH: the octave at once, no slide through the notes between");
      check(band(after, w0, w1, 440) > 10 * band(after, w0, w1, 220), "and the old pitch gone");
      (void)before; }
    // A GLITCH octave is sudden too: across a long glitchy run, the between-notes stay quiet.
    { GranolaAudio a;a.activate(true);GranolaState st;setup(st);st.track[0].at(MgGlitch) = .8f;st.track[0].at(MgLength) = .7f;st.track[0].at(MgSplice) = .3f;
      a.submit(st, samples);auto out = run(a, 4);
      // The notes a glitch may jump to (the key's intervals: octaves, fifths), and quarter-tones between.
      double on = 0, between = 0;
      for (int k : {-12, -7, 0, 7, 12, 19, 24}) { on += band(out, 4410, out.size() / 2, 220 * std::pow(2, k / 12.0));
        between += band(out, 4410, out.size() / 2, 220 * std::pow(2, (k + 2.5) / 12.0)); }
      if (getenv("GRANOLA_VERBOSE")) printf("on %.1f between %.1f\n", on, between);
      check(on > 6 * between, "no glides: the energy sits on the notes, not between them"); }
    // CRUSH holds samples (a lower rate) and ECHO rings on after STOP.
    { GranolaAudio a;a.activate(true);GranolaState st;setup(st);st.track[0].at(MgCrush) = 1;a.submit(st, samples);auto out = run(a, 1);
      int held = 0, all = 0;for (size_t i = 4410; i + 1 < out.size() / 2; ++i, ++all) held += out[i * 2] == out[(i + 1) * 2];
      check(held > all / 2, "CRUSH: the rate falls"); }
    { GranolaAudio a;a.activate(true);GranolaState st;setup(st);st.track[0].at(MgEcho) = .8f;st.track[0].at(MgEchoTime) = .5f;
      a.submit(st, samples);auto on = run(a, 1);st.track[0].playing = false;a.submit(st, samples);auto tail = run(a, 1);
      check(rms(tail, 4410) > 1e-3, "ECHO rings on after STOP"); (void)on; }
    // MIN LOOP: nothing repeated is shorter, however short LENGTH and however much GLITCH.
    { auto shortest = [&](float minLoop, float length) {
        Mangler mg;mg.reset(sine.get());ManglerControls c;c.playing = true;c.glitch = 1;c.length = length;c.splice = .5f;c.seed = 99;c.minLoop = minLoop;
        std::vector<float> buf(512);GranolaState::Mangle v{};
        for (int b = 0; b < 44100 * 6 / 256; ++b) { std::fill(buf.begin(), buf.end(), 0.f);mg.render(buf.data(), 256, c);v = mg.view(); }
        return std::make_pair(mg.shortestLoop(), double(v.length) * 4 * 1000); };   // the loop in ms (the sine lasts 4 s)
      auto pieces = [&](float minLoop, float length, float splice) {
        Mangler mg;mg.reset(sine.get());ManglerControls c;c.playing = true;c.length = length;c.splice = splice;c.minLoop = minLoop;
        std::vector<float> buf(512);for (int b = 0; b < 40; ++b) mg.render(buf.data(), 256, c);
        return std::make_pair(mg.view().pieces, mg.shortestLoop()); };
      auto loose = shortest(.005f, .4f), firm = shortest(.1f, .4f), tiny = shortest(.1f, 0);
      if (getenv("GRANOLA_VERBOSE")) printf("shortest %.4f / %.4f, loop %.1f ms\n", loose.first, firm.first, tiny.second);
      check(loose.first < .02, "with MIN LOOP at 5 ms GLITCH makes micro loops");
      check(firm.first >= .1 - 1e-6, "at 100 ms none is shorter");
      check(tiny.first >= .1 - 1e-6 && tiny.second >= 99, "nor the loop, with LENGTH at its shortest");
      // SPLICE: a loop of about a second in 16 pieces; with MIN LOOP at 100 ms, fewer, none under 100 ms.
      auto cut = pieces(.1f, .65f, 1), loose16 = pieces(.005f, .65f, 1);
      const double loop = granolaMangleLoopSeconds(.65f, .1f, 4);
      if (getenv("GRANOLA_VERBOSE")) printf("loop %.3f s: %d pieces (%.3f s) / %d\n", loop, cut.first, cut.second, loose16.first);
      check(loose16.first == 16, "MIN LOOP at 5 ms: all sixteen pieces");
      check(cut.first == int(loop / .1) && cut.first < 16 && cut.second >= .1 - 1e-6, "at 100 ms: fewer pieces, none shorter");
      check(cut.first == granolaManglePiecesFit(1, .65f, .1f, 4), "and the screen counts the same"); }
    // The same design plays the same: a mangle comes back from its seed.
    { auto render = [&](uint32_t seed) { GranolaAudio a;a.activate(true);GranolaState st;setup(st);st.track[0].mangleSeed = seed;st.track[0].at(MgSplice) = .5f;st.track[0].at(MgGlitch) = .5f;
        a.submit(st, samples);return run(a, 1); };
      check(render(7) == render(7) && render(7) != render(8), "a mangle is its seed"); }
    // An LFO route reaches MANGLER's parameters through the first nine destinations.
    { GranolaAudio a;a.activate(true);GranolaState st;setup(st);st.track[0].lfo[0] = {GLfoSquare, 2, 0};st.track[0].mod[GdSize][0] = 100;st.track[0].at(MgLength) = .4f;   // SIZE's row: LENGTH
      a.submit(st, samples);run(a, .1);GranolaState v;a.report(v);
      check(std::fabs(v.live[0][MgLength] - st.track[0].at(MgLength)) > .2f && v.live[0][GSize] == st.track[0].value[GSize], "a route moves LENGTH on a MANGLER track, not SIZE"); }
    // The right stick reaches them the same way, LFOs switched off or not, gliding to where it is turned.
    { GranolaAudio a;a.activate(true);GranolaState st;setup(st);auto &t = st.track[0];t.at(MgLength) = .4f;t.stick[GdSize] = 100;t.stickTurn = .3f;t.lfoOff = true;
      a.submit(st, samples);run(a, .3);GranolaState v;a.report(v);
      check(std::fabs(v.live[0][MgLength] - .7f) < .02f, ("the right stick moves LENGTH: a third of a turn, a third of its travel (" + std::to_string(v.live[0][MgLength]) + ")").c_str());
      t.stickTurn = -.3f;a.submit(st, samples);run(a, .3);a.report(v);
      check(std::fabs(v.live[0][MgLength] - .1f) < .02f, "and the other way");
      t.stick = {};a.submit(st, samples);run(a, .3);a.report(v);
      check(std::fabs(v.live[0][MgLength] - .4f) < .02f, "let go: back where the track's own value is"); }
    // The picker: the folders (the groups as tabs), ENTER into one, its samples, BACK out again.
    { Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;
      g.shelves = {{"BALANCED", "MUSIC", {{"/m/a", "M0001 BALANCED"}}}, {"DRONE", "MUSIC", {{"/m/b", "M0002 DRONE"}, {"/m/c", "M0003 DRONE"}}},
                   {"POLITICS", "VOICES", {{"/v/d", "V0001 POLITICS"}}}, {"WEATHER", "VOICES", {{"/v/e", "V0002 WEATHER"}}}};
      const auto groups = granolaShelfGroups(g.shelves);
      check(groups.size() == 2 && groups[0].first == "MUSIC" && groups[1] == std::pair<std::string, int>{"VOICES", 2}, "the groups: MUSIC from 0, VOICES from 2");
      e.action(Action::TrackSettings);g.setting = GsSample;e.action(Action::Enter);
      check(e.page == Page::GranolaPicker && g.pickFolder, "SAMPLE: the picker opens on the folders (no sample yet)");
      g.shelf = 0;e.action(Action::Down);check(g.shelf == 1, "DOWN: the next folder");
      e.action(Action::Down);check(g.shelf == 1, "within the group");
      e.action(Action::Right);check(g.shelf == 2 && g.pickFolder, "RIGHT: the next group, its first folder");
      e.action(Action::Down);e.action(Action::Left);check(g.shelf == 0, "LEFT: back to MUSIC");
      e.action(Action::Down);e.action(Action::Enter);
      check(!g.pickFolder && g.shelf == 1 && g.entry == 0 && g.auditionPath == "/m/b", "ENTER opens the folder on its first sample, heard");
      e.action(Action::Down);check(g.entry == 1 && g.auditionPath == "/m/c", "DOWN: the next sample");
      e.action(Action::Right);check(g.shelf == 2 && g.entry == 0 && g.auditionPath == "/v/d", "RIGHT among samples: the next folder");
      e.action(Action::Cancel);check(e.page == Page::GranolaPicker && g.pickFolder && g.auditionPath.empty(), "BACK: the folders, silent");
      e.action(Action::Cancel);check(e.page == Page::GranolaSettings, "BACK again: TRACK SETTINGS");
      // The Brick has no CANCEL: L2 (BACK) goes up to the folders, then to the track.
      e.action(Action::Enter);e.action(Action::Enter);check(e.page == Page::GranolaPicker && !g.pickFolder && !g.auditionPath.empty(), "into a folder again, heard");
      e.action(Action::Back);check(e.page == Page::GranolaPicker && g.pickFolder && g.auditionPath.empty(), "L2: the folders, silent");
      e.action(Action::Back);check(e.page == Page::GranolaTrack, "L2 again: the track");
      e.action(Action::TrackSettings);g.setting = GsSample;
      g.track[0].path = "/m/c";e.action(Action::Enter);
      check(e.page == Page::GranolaPicker && !g.pickFolder && g.shelf == 1 && g.entry == 1, "with a sample: straight into its folder, on it");
      e.action(Action::Enter);check(g.loadPath == "/m/c" && e.page == Page::GranolaTrack, "ENTER keeps it"); }
    // The controls: MODE (a SAMPLE track only), the cells, SHIFT, X held.
    { Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
      e.action(Action::TrackSettings);e.action(Action::Down);e.action(Action::Down);check(g.setting == GsMode, "MODE follows SAMPLE");
      e.action(Action::Right);check(t.mangler && t.mangleSeed, "MODE: MANGLER, with a mangle drawn");
      e.action(Action::TrackSettings);check(g.param == MgPosition, "the cells are MANGLER's");
      e.action(Action::Down);e.action(Action::Down);check(g.param == MgLength, "LENGTH third");
      { float l = t.at(MgLength);e.action(Action::Right);check(std::fabs(t.at(MgLength) - (std::round(l * 64) + 1) / 64) < 1e-6f, "LENGTH moves a step a click"); }
      e.action(Action::Down);e.action(Action::Down);e.action(Action::Down);check(g.param == MgDirection, "DIRECTION opens the second row");
      { t.at(MgDirection) = 0;e.action(Action::Right);check(granolaMangleDirection(t.at(MgDirection)) == MdReverse && e.noticeDetail == "REVERSE", "DIRECTION steps"); }
      e.action(Action::Down);e.action(Action::Down);check(g.param == MgEcho, "ECHO");
      { float echo = t.at(MgEcho), time = t.at(MgEchoTime);e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);
        check(t.at(MgEcho) == echo && t.at(MgEchoTime) != time && e.notice == "ECHO TIME", "SHIFT on ECHO: ECHO TIME"); }
      e.action(Action::Down);check(g.param == GPitch, "PITCH");
      { t.at(MgVoices) = 0;e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);
        check(granolaMangleVoices(t.at(MgVoices)) == 2 && granolaPitchSemitones(t.value[GPitch]) == 0, "SHIFT on PITCH: VOICES"); }
      { auto m = t.mangle;const auto cloud = t.value;e.action(Action::RandomizeColumn);check(t.mangle != m && t.value == cloud && e.notice == "NEW MANGLE", "X held: a new mangle, the cloud untouched"); }
      e.action(Action::NextTrack);check(g.param == GPitch, "a GRAINS track keeps the cell");
      e.action(Action::PrevTrack);
      // MIN LOOP: a MANGLER track's own, in TRACK SETTINGS after MODE (RING, the cloud's, gives way).
      e.action(Action::TrackSettings);g.setting = GsMode;e.action(Action::Down);check(g.setting == GsMinLoop, "MIN LOOP follows MODE on a MANGLER track");
      { std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);bool ring = false;for (int i = 0; i < n; ++i) ring |= rows[size_t(i)] == GsRing;
        check(!ring && n == 17, "its RING gives way (OUT among the rows)"); }
      e.action(Action::Right);check(t.minLoop == GranolaMinLoopDefault + 1 && e.noticeDetail == "60 MS", "MIN LOOP steps");
      check(g.track[size_t((g.selected + 1) % GranolaTracks)].minLoop == GranolaMinLoopDefault, "the other tracks keep theirs");
      e.action(Action::ShiftDown);e.action(Action::Left);e.action(Action::Left);e.action(Action::ShiftUp);check(t.minLoop == 0 && e.noticeDetail == "5 MS", "SHIFT: four steps, down to 5 ms");
      { const double was = t.seconds;const float len = t.at(MgLength);t.seconds = 4;t.at(MgLength) = .65f;
        check(granolaParamValue(g, g.selected, MgSplice, 1) == "16 PIECES", "SPLICE shows sixteen pieces at 5 ms");
        t.minLoop = 9;check(granolaParamValue(g, g.selected, MgSplice, 1) == "11 PIECES", "and the pieces it plays at 100 ms");
        t.at(MgLength) = 0;check(granolaParamValue(g, g.selected, MgLength, 0) == "100 MS", "LENGTH shows MIN LOOP where it holds the loop");
        t.seconds = was;t.at(MgLength) = len;t.minLoop = GranolaMinLoopDefault; }
      e.action(Action::NextTrack);g.setting = GsMode;e.action(Action::Down);check(g.setting == GsSource, "a GRAINS track has no MIN LOOP: round the tab to SOURCE");
      e.action(Action::PrevTrack);e.action(Action::TrackSettings);
      e.action(Action::TrackSettings);g.setting = GsSource;e.action(Action::Right);check(t.synth && !t.mangling(), "a SYNTH track is never mangled");
      e.action(Action::Down);e.action(Action::Down);check(g.setting == GsSample, "ENGINE and the recipe");
      e.action(Action::Down);check(g.setting == GsMode, "and MODE: GRAINS, BALLSY, FUGITIVE or BRICKLAYER");
      { const bool was = t.ballsy;t.ballsy = false;t.fugitive = false;t.fugitiveSeed = 0;
        e.action(Action::Right);check(t.bouncing() && t.play() == PlayBallsy && e.noticeDetail == "BALLSY", "MODE: BALLSY");
        e.action(Action::Right);check(t.fleeing() && !t.ballsy && t.play() == PlayFugitive && e.noticeDetail == "FUGITIVE" && t.fugitiveSeed, "then FUGITIVE (drawn)");
        e.action(Action::Right);check(t.laying() && !t.fugitive && t.play() == PlayBricks && e.noticeDetail == "BRICKLAYER" && t.brickSeed && !t.brickCount, "then BRICKLAYER (empty, to be laid)");
        e.action(Action::Right);check(!t.bricks && !t.fugitive && !t.ballsy && t.play() == PlayGrains, "then GRAINS again");
        e.action(Action::Left);check(t.laying(), "LEFT: the other way round");
        e.action(Action::Left);check(t.fleeing() && !t.bricks, "to FUGITIVE");
        e.action(Action::Left);check(t.bouncing() && !t.fugitive, "to BALLSY");
        e.action(Action::Left);check(t.play() == PlayGrains, "and back");
        t.ballsy = was; }
      e.action(Action::Down);check(g.setting == GsSource, "the last of its tab");e.action(Action::Up);check(g.setting == GsMode, "both ways"); }
  }
  // ---- BALLSY: the box, the note FX, the SYNTH played live
  {
    BallsyControls k;k.scaleSize = 7;{ const int8_t major[7] = {0, 2, 4, 5, 7, 9, 11};for (int i = 0; i < 7; ++i) k.scale[size_t(i)] = major[i]; }
    k.lowest = 48;k.playing = true;k.chaos = .3f;k.balls = 4;k.sides = 5;k.range = 2;
    // The same design and controls: the same notes, frame for frame.
    { Ballsy a, b;a.reset(77);b.reset(77);std::vector<float> o(512);
      for (int i = 0; i < 2000; ++i) { a.render(o.data(), 256, k, nullptr);b.render(o.data(), 256, k, nullptr); }
      const auto &va = a.view(), &vb = b.view();bool same = va.noteAt == vb.noteAt;
      for (size_t i = 0; i < va.notes.size(); ++i) same &= va.notes[i].at == vb.notes[i].at && va.notes[i].degree == vb.notes[i].degree;
      for (int i = 0; i < 4; ++i) same &= va.x[size_t(i)] == vb.x[size_t(i)];
      check(same, "BALLSY: a design plays the same twice");
      int hits = 0;for (const auto &n : va.notes) if (n.at > 0) { ++hits;check(n.degree >= 0 && n.degree < va.segments && n.kind == GranolaState::Ballsy::Hit, "without FX every note is a wall's"); }
      check(hits >= 30, "the balls keep playing");
      for (int i = 0; i < 4; ++i) check(std::hypot(va.x[size_t(i)], va.y[size_t(i)]) < 1.01f, "and stay in the box");
      Ballsy c;c.reset(78);for (int i = 0; i < 2000; ++i) c.render(o.data(), 256, k, nullptr);
      check(c.view().notes[0].at != va.notes[0].at || c.view().x[0] != va.x[0], "another design, another run"); }
    // The walls: a whole number of the key's notes on each side; all of RANGE round a circle.
    { Ballsy a;std::vector<float> o(512);auto q = k;q.playing = false;
      q.sides = 4;a.render(o.data(), 256, q, nullptr);check(a.view().segments == 16, "a square over two octaves of a major key: four notes a side");
      q.sides = 9;a.render(o.data(), 256, q, nullptr);check(a.view().segments == 14, "the circle: fourteen");
      q.sides = 3;q.range = 1;a.render(o.data(), 256, q, nullptr);check(a.view().segments == 6, "a triangle over one: two a side"); }
    // The note FX, from one hit.
    { auto q = k;q.sides = 9;
      Ballsy a;a.reset(5);a.hit(q, 1000, 3, .8f, 0, 1);int count = 0;const auto &e0 = a.pending(count);
      check(count == 1 && e0[0].degree == 3 && e0[0].at == 1000 && e0[0].kind == GranolaState::Ballsy::Hit, "no FX: the wall's note alone");
      q.echo = .5f;q.echoStep = 5;q.tempo = 120;
      Ballsy b;b.reset(5);b.hit(q, 0, 3, .8f, 0, 1);const auto &e1 = b.pending(count);
      check(count == 4, "ECHO half way: three repeats");
      for (int i = 1; i < count; ++i) {
        check(e1[size_t(i)].kind == GranolaState::Ballsy::Echo && e1[size_t(i)].at == int64_t(i * .5 * GranolaRate), "each a beat later at 120 BPM");
        check(e1[size_t(i)].velocity < e1[size_t(i - 1)].velocity, "and softer");
      }
      bool walked = false;for (int i = 1; i < count; ++i) walked |= e1[size_t(i)].degree != 3;
      bool still = true;for (int s = 1; s < 64 && still; ++s) { Ballsy z;z.reset(uint32_t(s));z.hit(q, 0, 3, .8f, 0, 1);const auto &ez = z.pending(count);for (int i = 1; i < count; ++i) still &= ez[size_t(i)].degree == 3; }
      (void)walked;check(!still, "ECHO walks along the key (some designs)");
      q.echo = 0;q.harmony = 1;
      Ballsy h;h.reset(9);h.hit(q, 0, 4, .8f, 0, 1);const auto &e2 = h.pending(count);
      check(count == 3, "HARMONY full: a chord of three");
      for (int i = 1; i < count; ++i) { check(e2[size_t(i)].kind == GranolaState::Ballsy::Harmony && e2[size_t(i)].degree != 4, "the chord's notes, of the key");
        check(e2[size_t(i)].at >= int64_t(.018 * GranolaRate) && e2[size_t(i)].at <= int64_t(2 * .056 * GranolaRate), "strummed, not struck together"); }
      q.harmony = 0;q.scatter = 1;int moved = 0;
      for (int s = 1; s <= 40; ++s) { Ballsy z;z.reset(uint32_t(s));z.hit(q, 0, 0, .8f, 0, 1);const auto &ez = z.pending(count);
        check(count == 1 && ez[0].kind == GranolaState::Ballsy::Scattered, "SCATTER full: every note thrown");
        check(ez[0].degree >= -7 && ez[0].degree < 14 + 7, "and folded back by octaves");moved += ez[0].degree != 0; }
      check(moved == 40, "always somewhere else");
      q.scatter = 0;int soft = 0, hard = 0;
      for (int s = 1; s <= 20; ++s) { Ballsy z;z.reset(uint32_t(s));z.hit(q, 0, 0, .1f, 0, 1);z.hit(q, 0, 1, 1, 0, 1);const auto &ez = z.pending(count);
        for (int i = 0; i < count; ++i) (ez[size_t(i)].degree == 0 ? soft : hard) += ez[size_t(i)].velocity; }
      check(hard > soft * 2, "a hard hit is louder than a glancing one"); }
    // Each engine played live by the balls: notes reach it and it sounds, bounded; stopping lets it ring out.
    for (int engine = 0; engine < GranolaSynthEngines; ++engine) {
      if (engine == GeCorpus) continue;   // (tests/granola_corpus_tests.cpp: it needs samples)
      GranolaSynth syn;granolaSetSynthEngine(syn, engine);granolaDrawSynthSound(syn, 1, 40 + uint32_t(engine));
      std::vector<GranolaNote> steps;int ticks = 0;float level = 0;
      auto line = granolaRenderSynth(syn, 0, 0, steps, ticks, &level);
      check(line && level > 0 && std::isfinite(level), "the line's level for the live instrument");
      auto inst = GranolaInstrument::make(syn, 0, level);
      Ballsy a;a.reset(3);auto q = k;q.echo = .4f;q.harmony = .4f;q.balls = 3;
      std::vector<float> o(512);double sum = 0;float peak = 0;
      for (int i = 0; i < 44100 * 3 / 256; ++i) { std::fill(o.begin(), o.end(), 0.f);a.render(o.data(), 256, q, inst.get());for (float x : o) { sum += double(x) * x;peak = std::max(peak, std::fabs(x)); check(std::isfinite(x), "no NaN"); } }
      const double r = std::sqrt(sum / (44100.0 * 3 * 2));
      printf("BALLSY %s: %d notes, rms %.3f peak %.3f\n", granolaSynthEngineName(engine), a.notesPlayed(), r, peak);
      check(a.notesPlayed() > 10, "the balls play the engine");
      check(r > .01 && peak < 2.9f, "it sounds, under its ceiling");
      q.playing = false;int quietAt = -1;float tail = 0;
      for (int i = 0; i < 44100 * 30 / 256; ++i) { std::fill(o.begin(), o.end(), 0.f);a.render(o.data(), 256, q, inst.get());if (i > 44100 * 5 / 256) for (float x : o) tail = std::max(tail, std::fabs(x));if (quietAt < 0 && !inst->active()) quietAt = i * 256 / 441; }
      printf("  quiet after %d cs\n", quietAt);(void)tail;
      check(inst->active() == 0, "stopped, it rings out and falls quiet");
    }
    // Through GRANOLA's engine: a SYNTH track switched to BALLSY plays live, and reports its box.
    { GranolaAudio au;au.activate(true);GranolaState st;st.playAll(false);
      auto &t = st.track[0];t.synth = true;t.ballsy = true;t.ballsySeed = 12;granolaDrawSynthSound(t.syn, 2, 12);t.reverb = 0;t.playing = true;
      std::vector<GranolaNote> steps;int ticks = 0;float level = 0;
      std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = granolaRenderSynth(t.syn, st.root, st.scale, steps, ticks, &level);
      std::array<std::shared_ptr<GranolaInstrument>, GranolaTracks> inst{};inst[0] = GranolaInstrument::make(t.syn, st.root, level);
      au.submit(st, samples, inst);
      auto out = run(au, 3);
      au.report(st);
      int notes = 0;for (const auto &n : st.ballsy[0].notes) notes += n.at > 0;
      printf("BALLSY level %.3f, GRAINS level ", rms(out, 22050));
      check(rms(out, 22050) > .01 && notes > 5 && st.ballsy[0].running, "a BALLSY track plays its SYNTH and shows its box");
      t.ballsy = false;au.submit(st, samples, inst);auto grains = run(au, 2);printf("%.3f\n", rms(grains, 44100));check(rms(grains, 44100) > .01, "back to GRAINS: the cloud again"); }
  }
  // ---- FUGITIVE: the subject, the heads, the SYNTH played live
  {
    int8_t d[FugitiveSubjectMax];
    { const int n = granolaFugitiveSubject(0, 0, 0, 2, 7, d);const int8_t want[] = {0, 2, 4, 7, 9, 11, 14};
      check(n == 7 && std::equal(want, want + 7, d), "FUGITIVE: a triad up over two octaves, and the top"); }
    { const int n = granolaFugitiveSubject(0, 2, 0, 2, 7, d);check(n == 12 && d[6] == 14 && d[7] == 11 && d[11] == 2, "UP-DOWN: up, then down without its ends"); }
    { const int n = granolaFugitiveSubject(0, 4, 0, 2, 7, d);const int8_t want[] = {0, 14, 2, 11, 4, 9, 7};check(n == 7 && std::equal(want, want + 7, d), "CONVERGE: low, high, inwards"); }
    { const int n = granolaFugitiveSubject(0, 6, 4, 1, 7, d);bool pedal = n == 6;for (int i = 0; i < n; i += 2) pedal &= d[i] == 4;check(pedal, "PEDAL: the bottom between every other, from the root V"); }
    { const int n = granolaFugitiveSubject(2, 2, 0, 3, 7, d);check(n <= FugitiveSubjectMax && n == 30, "the longest subject fits"); }
    { const int n = granolaFugitiveSubject(7, 0, 0, 1, 5, d);check(n == 3 && d[0] == 0 && d[1] == 4 && d[2] == 5, "a POWER chord in a pentatonic key: its degrees, of the key"); }
    check(granolaCellParam(0, PlayFugitive) == FgHead && granolaCellParam(1, PlayFugitive) == FgDirection && granolaCellParam(9, PlayFugitive) == GLevel, "FUGITIVE's cells: HEAD, the head's, LEVEL");
    check(granolaShifted(FgDirection, true, PlayFugitive) == FgChord && granolaShifted(FgOrnament, true, PlayFugitive) == FgGate && granolaShifted(FgEcho, true, PlayFugitive) == FgEcho
          && granolaCellOf(FgEcho) == 8 && granolaShifted(GLevel, true, PlayFugitive) == GranolaPanCell, "SHIFT: the subject (ECHO has none, LEVEL its PAN)");
    check(granolaParamOfDest(GdPosition, PlayFugitive) == FgGate && granolaParamOfDest(GdTone, PlayFugitive) == FgDirection && granolaDestOfParam(FgTranspose) == GdHarmony
          && std::string(granolaDestName(GdScan, PlayFugitive)) == "RATCHET" && granolaLfoTarget(FgLoop) && !granolaLfoTarget(FgChord), "the matrix moves every head's");
    { GranolaSound s;bool same = true;for (auto &h : s.fugHead) same &= h == s.fugHead[0];
      check(same && s.fugSelected() == 0 && granolaFugitiveStep(s.at(FgSpeed), FugitiveSpeeds) == FugitiveUnison, "every head starts plain, in unison");
      s.at(FgHead) = granolaFugitiveValue(2, FugitiveHeads);s.at(FgSpeed) = 1;
      check(s.fugSelected() == 2 && s.fugHead[2][FgSpeed - FgDirection] == 1 && granolaFugitiveStep(s.fugHead[0][FgSpeed - FgDirection], FugitiveSpeeds) == FugitiveUnison, "HEAD: the cells reach the selected head's");
      check(granolaParamValue(FgTranspose, granolaFugitiveValue(11, FugitiveTransposes)) == "+5TH" && granolaParamValue(FgTranspose, granolaFugitiveValue(4, FugitiveTransposes)) == "-4TH"
            && granolaParamValue(FgSpeed, 1) == "x4" && granolaParamValue(FgRate, granolaFugitiveValue(4, FugitiveRates)) == "1/16 T" && granolaParamValue(FgSpeed, 0) == "x1/32" && granolaParamValue(FgRate, 0) == "1/4" && granolaShifted(FgSpeed, true, PlayFugitive) == FgRate, "its values as music reads them"); }
    { GranolaSound a, b;uint32_t sa = 99, sb = 99;granolaRandomizeFugitive(a, sa);granolaRandomizeFugitive(b, sb);
      check(a.fugHead == b.fugHead && a.fugSubject == b.fugSubject && a.fugitiveSeed == b.fugitiveSeed && a.fugitiveSeed, "a draw is the same for a seed");
      bool leader = true, heads = true;
      for (uint32_t k = 1; k < 200; ++k) { GranolaSound z;uint32_t sz = k;granolaRandomizeFugitive(z, sz);const auto c = granolaFugitiveControls(z.fugHead, z.fugSubject);
        leader &= c.head[0].speed == FugitiveUnison && c.head[0].transpose == 0 && c.head[0].octave == 0 && c.head[0].loop == 0;
        heads &= c.heads >= 2 && c.heads <= 4 && c.gate >= .34f && c.gate <= .91f; }
      check(leader, "the first head leads: the subject at its own pace");
      check(heads && granolaFugitiveSpeed(FugitiveUnison) == 1, "two to four heads, the gate in VASCULAR's range"); }
    FugitiveControls k;k.scaleSize = 7;{ const int8_t major[7] = {0, 2, 4, 5, 7, 9, 11};for (int i = 0; i < 7; ++i) k.scale[size_t(i)] = major[i]; }
    k.lowest = 48;k.tempo = 120;k.playing = true;
    { GranolaSound z;uint32_t sz = 1234;granolaRandomizeFugitive(z, sz);
      auto q = granolaFugitiveControls(z.fugHead, z.fugSubject);q.scale = k.scale;q.scaleSize = 7;q.lowest = 48;q.tempo = 120;q.playing = true;q.seed = z.fugitiveSeed;q.heads = 4;
      for (auto &h : q.head) { h.ratchet = .6f; h.echo = .6f; h.ornament = .6f; h.loop = .6f; }
      Fugitive a, b;std::vector<float> o(512);
      for (int i = 0; i < 44100 * 5 / 256; ++i) { a.render(o.data(), 256, q, nullptr);b.render(o.data(), 256, q, nullptr); }
      check(a.notesHeard() == b.notesHeard(), "FUGITIVE: the same fugue twice");
      uint32_t all = 0;bool inKey = true;
      for (int n = 0; n < 128; ++n) if (a.notesHeard()[size_t(n)]) { all += a.notesHeard()[size_t(n)];const int pc = ((n - 48) % 12 + 12) % 12;inKey &= pc == 0 || pc == 2 || pc == 4 || pc == 5 || pc == 7 || pc == 9 || pc == 11; }
      printf("FUGITIVE: %u notes in 5 s from four heads (rate %d, speeds %d %d %d %d)\n", all, q.rate, q.head[0].speed, q.head[1].speed, q.head[2].speed, q.head[3].speed);
      check(all > 40 && inKey, "every note in the key, the ornaments' too");
      const auto &v = a.view();bool heads = v.heads == 4 && v.count > 0;
      for (int h = 0; h < 4; ++h) heads &= v.head[size_t(h)].at >= 0 && v.head[size_t(h)].at < v.count;
      for (const auto &n : v.notes) heads &= n.at < -50 || (n.k >= 0 && n.k < v.count && n.head >= 0 && n.head < 4);
      check(heads && v.running, "the picture: four heads on the subject, the notes each played"); }
    { // one head: the others rest (and walk, silent); stopped, nothing more is played
      Fugitive a;auto q = k;q.heads = 1;std::vector<float> o(512);
      for (int i = 0; i < 44100 * 2 / 256; ++i) a.render(o.data(), 256, q, nullptr);
      bool one = a.view().head[1].at < 0;for (const auto &n : a.view().notes) one &= n.at < -50 || n.head == 0;
      check(one, "one head plays alone");
      q.playing = false;a.render(o.data(), 256, q, nullptr);const auto heard = a.notesHeard();
      for (int i = 0; i < 400; ++i) a.render(o.data(), 256, q, nullptr);
      check(a.notesQueued() == 0 && a.notesHeard() == heard && !a.view().running, "stopped: silent"); }
    { // the cycle: eight bars, then the heads meet at the top and play them again
      Fugitive a;auto q = k;q.heads = 3;q.head[1].speed = 6;q.head[1].direction = 1;q.head[2].speed = 4;q.head[2].transpose = 4;q.head[2].ratchet = .5f;q.head[1].echo = .5f;q.seed = 7;
      std::vector<float> o(512);const int cycle = int(std::lround(Fugitive::Total * 44100.0 * 60 / (120 * 24)));
      int done = 0;auto to = [&](int frames) { while (done + 256 <= frames) { a.render(o.data(), 256, q, nullptr);done += 256; } };
      to(cycle);const auto first = a.notesHeard();to(2 * cycle);auto both = a.notesHeard();
      bool again = true;for (int n = 0; n < 128; ++n) again &= std::abs(int(both[size_t(n)]) - 2 * int(first[size_t(n)])) <= 2;
      check(again, "every eight bars the same fugue again"); }
    { // with the SYNTH: four heads busy with ornaments sound, under the ceiling, and ring out when stopped
      GranolaSynth syn;granolaDrawSynthSound(syn, 3, 61);std::vector<GranolaNote> steps;int ticks = 0;float level = 0;
      auto line = granolaRenderSynth(syn, 0, 0, steps, ticks, &level);auto inst = GranolaInstrument::make(syn, 0, level);
      Fugitive a;auto q = k;q.heads = 4;q.rate = 3;for (int h = 0; h < 4; ++h) { q.head[size_t(h)].speed = 4 + h;q.head[size_t(h)].transpose = h * 2;q.head[size_t(h)].ratchet = .5f;q.head[size_t(h)].echo = .5f; }
      std::vector<float> o(512);double sum = 0;float peak = 0;bool finite = true;
      for (int i = 0; i < 44100 * 3 / 256; ++i) { std::fill(o.begin(), o.end(), 0.f);a.render(o.data(), 256, q, inst.get());for (float x : o) { sum += double(x) * x;peak = std::max(peak, std::fabs(x));finite &= std::isfinite(x); } }
      const double r = std::sqrt(sum / (44100.0 * 3 * 2));
      printf("FUGITIVE %s: %d notes, rms %.3f peak %.3f\n", granolaSynthEngineName(syn.engine), a.notesPlayed(), r, peak);
      check(finite && a.notesPlayed() > 30 && r > .01 && peak < 2.9f, "the heads play the engine, under its ceiling");
      q.playing = false;for (int i = 0; i < 44100 * 30 / 256; ++i) { std::fill(o.begin(), o.end(), 0.f);a.render(o.data(), 256, q, inst.get()); }
      check(inst->active() == 0, "stopped, it rings out and falls quiet"); }
    { // in time: RESOLUTION's notes at the tempo, times SPEED, none lost at the fastest, and a slow head walks on
      auto count = [&](int rate, int speed, double tempo, double seconds) {
        Fugitive a;auto q = k;q.heads = 1;q.rate = rate;q.head[0].speed = speed;q.tempo = tempo;std::vector<float> o(512);
        for (int i = 0; i < int(44100 * seconds / 256); ++i) a.render(o.data(), 256, q, nullptr);
        int n = 0;for (uint32_t x : a.notesHeard()) n += int(x);
        return n; };
      const double beats = 30 * 76 / 60.0;bool right = true;
      for (int rate = 0; rate < FugitiveRates; ++rate) for (int speed = 0; speed < FugitiveSpeeds; ++speed) {
        const double want = beats * 24 / granolaFugitiveRateTicks(rate) * granolaFugitiveSpeed(speed);const int got = count(rate, speed, 76, 30);
        if (std::fabs(got - want) > 1.6) { right = false;printf("rate %d speed %d: %d notes, %.1f wanted\n", rate, speed, got, want); } }
      check(right, "every RESOLUTION and SPEED keeps to the tempo");
      check(std::abs(count(0, FugitiveUnison, 10, 60) - 10) <= 1, "at 10 BPM too");
      Fugitive a;auto q = k;q.heads = 1;q.rate = 0;q.head[0].speed = 0;q.tempo = 300;std::vector<float> o(512);
      for (int i = 0; i < 44100 * 30 / 256; ++i) a.render(o.data(), 256, q, nullptr);
      int different = 0;for (uint32_t x : a.notesHeard()) different += x > 0;
      check(different >= 4, "x1/32: the head walks the subject"); }
    { // on a track: the session's TEMPO, whatever the recipe's
      GranolaAudio au;au.activate(true);GranolaState st;st.playAll(false);st.tempo = 60;
      auto &t = st.track[0];t.synth = true;t.fugitive = true;t.fugitiveSeed = 5;granolaDrawSynthSound(t.syn, 2, 12);t.playing = true;
      t.fugSubject[FgHeads - FgHead] = 0;t.fugSubject[FgRate - FgHead] = granolaFugitiveValue(3, FugitiveRates);
      std::vector<GranolaNote> steps;int ticks = 0;float level = 0;
      std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = granolaRenderSynth(t.syn, st.root, st.scale, steps, ticks, &level);
      std::array<std::shared_ptr<GranolaInstrument>, GranolaTracks> inst{};inst[0] = GranolaInstrument::make(t.syn, st.root, level);
      auto spaced = [&](double gap) { au.submit(st, samples, inst);run(au, 5);au.report(st);
        std::vector<double> at;for (const auto &n : st.fugitive[0].notes) if (n.at > st.fugitive[0].now - 2) at.push_back(n.at);
        std::sort(at.begin(), at.end());bool ok = at.size() >= 3;for (size_t i = 1; i < at.size(); ++i) ok &= std::fabs(at[i] - at[i - 1] - gap) < .002;
        return ok; };
      check(spaced(.25), "FUGITIVE at 60 BPM: sixteenths a quarter of a second apart");
      st.tempo = 120;check(spaced(.125), "TEMPO turned while it plays: it follows");
      st.hostTempo = 90;check(spaced(60 / 90. / 4), "in a PARLIAMENT seat, PARLIAMENT's"); }
    // Through GRANOLA's engine: a SYNTH track switched to FUGITIVE plays live, and reports its heads.
    { GranolaAudio au;au.activate(true);GranolaState st;st.playAll(false);
      auto &t = st.track[0];t.synth = true;t.fugitive = true;uint32_t fs = 12;granolaRandomizeFugitive(t, fs);granolaDrawSynthSound(t.syn, 2, 12);t.reverb = 0;t.playing = true;
      std::vector<GranolaNote> steps;int ticks = 0;float level = 0;
      std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = granolaRenderSynth(t.syn, st.root, st.scale, steps, ticks, &level);
      std::array<std::shared_ptr<GranolaInstrument>, GranolaTracks> inst{};inst[0] = GranolaInstrument::make(t.syn, st.root, level);
      t.mod[GdTone][0] = 60;t.lfo[0] = {GLfoSine, 1.f, 0};   // an LFO walking every head's DIRECTION
      au.submit(st, samples, inst);
      auto out = run(au, 3);
      au.report(st);
      int notes = 0;for (const auto &n : st.fugitive[0].notes) notes += n.at > 0;
      printf("FUGITIVE track rms %.3f\n", rms(out, 22050));
      check(rms(out, 22050) > .01 && notes > 5 && st.fugitive[0].running && st.fugitive[0].count > 1, "a FUGITIVE track plays its SYNTH and shows its heads");
      check(std::fabs(st.live[0][FgDirection] - t.at(FgDirection)) > 1e-4f || std::fabs(st.live[0][FgGate] - t.at(FgGate)) < 1e-6f, "the matrix moves its heads (the picture: the selected one's)");
      t.fugitive = false;au.submit(st, samples, inst);auto grains = run(au, 2);check(rms(grains, 44100) > .01, "back to GRAINS: the cloud again"); }
  }
  // ---- BRICKLAYER: the notes laid, the steps, the SYNTH played live, the page
  {
    auto spread = [](int count, int length) { std::string s;for (int i = 0; i < length; ++i) s += granolaBrickAt(count, length, i) < 0 ? '.' : char('0' + granolaBrickAt(count, length, i));return s; };
    check(spread(3, 8) == "0..1..2." && spread(4, 4) == "0123" && spread(1, 4) == "0..." && spread(0, 4) == "....", "BRICKLAYER: the notes spread as evenly as can be, the first on the first step");
    { bool each = true;for (int length = 1; length <= BricksMax; ++length) for (int count = 1; count <= length; ++count) { int next = 0;for (int i = 0; i < length; ++i) { const int k = granolaBrickAt(count, length, i);if (k >= 0) each &= k == next++; } each &= next == count; }
      check(each, "every note once a run, in the order it was laid, at any LENGTH"); }
    { GranolaSound s;check(granolaBrickLength(s) == 1 && !s.brickCount, "empty at first");
      for (int k = 0; k < BricksMax; ++k) check(granolaBrickAdd(s, {int8_t(k % 7), 0}) && granolaBrickLength(s) == k + 1, "a note laid: LENGTH never shorter than the notes");
      check(!granolaBrickAdd(s, {}) && s.brickCount == BricksMax, "32 at most");
      granolaBrickRemove(s, 1);check(s.brickCount == 31 && s.brickNote[1].step == 2 && s.brickNote[0].step == 0, "one taken out, wherever it is");
      granolaBrickClear(s);check(!s.brickCount, "all of them"); }
    { const BrickNote low = granolaBrickOfKey(-1, 7);check(low.step == 6 && low.octave == -1 && granolaBrickDegree(low, 7) == -1 && granolaBrickSemitones(7, 3) == 12 && granolaBrickSemitones(-1, 3) == -1, "a note is a step of the scale and an octave"); }
    check(granolaParamOfDest(GdPosition, PlayBricks) == BrLength && granolaParamOfDest(GdTone, PlayBricks) == BrGate && granolaDestOfParam(BrClimb) == 4 && granolaCellParam(9, PlayBricks) == GLevel && granolaCellOf(BrGate) == 8, "the cells and the matrix");
    check(granolaParamValue(BrClimb, .5f) == "OFF" && granolaParamValue(BrLength, 1) == "32 STEPS" && granolaParamValue(BrRate, granolaParamDefault(BrRate)) == "1/16" && granolaParamValue(BrSpeed, granolaParamDefault(BrSpeed)) == "x1" && granolaParamValue(BrGate, granolaParamDefault(BrGate)) == "70%", "the values as shown");
    BricksControls k;k.scaleSize = 7;{ const int8_t major[7] = {0, 2, 4, 5, 7, 9, 11};for (int i = 0; i < 7; ++i) k.scale[size_t(i)] = major[i]; }
    k.lowest = 48;k.tempo = 60;k.playing = true;k.count = 3;k.length = 8;k.note[0] = {0, 0};k.note[1] = {4, 0};k.note[2] = {2, 1};
    std::vector<float> o(512);
    auto play = [&](Bricks &b, const BricksControls &q, double seconds) { for (int i = 0; i < int(44100 * seconds / 256); ++i) b.render(o.data(), 256, q, nullptr); };
    auto total = [](const Bricks &b) { int n = 0;for (uint32_t x : b.notesHeard()) n += int(x);return n; };
    { Bricks b;play(b, k, 7.99);const auto &h = b.notesHeard();check(h[48] == 4 && h[55] == 4 && h[64] == 4 && total(b) == 12, "sixteenths at 60 BPM: eight steps in two seconds, each note once"); }
    { bool right = true;auto q = k;q.count = q.length = 1;q.tempo = 76;
      for (int rate = 0; rate < FugitiveRates; ++rate) for (int speed = 0; speed < FugitiveSpeeds; ++speed) {
        q.rate = rate;q.speed = speed;Bricks b;play(b, q, 30);
        const double want = 38. * 24 / granolaFugitiveRateTicks(rate) * granolaFugitiveSpeed(speed);
        if (std::fabs(total(b) - want) > 1.1) { right = false;printf("BRICKLAYER rate %d speed %d: %d notes, %.1f wanted\n", rate, speed, total(b), want); } }
      check(right, "every RESOLUTION and SPEED keeps to the tempo"); }
    { auto q = k;q.climb = 1;Bricks b;play(b, q, 3.99);const auto &h = b.notesHeard();check(h[48] && h[50] && h[55] && h[57] && !h[52], "CLIMB: each run a step of the scale on");
      q.climb = 0;q.direction = 3;q.count = q.length = 3;Bricks r;play(r, q, 20);check(r.notesHeard()[48] && r.notesHeard()[55] && r.notesHeard()[64], "RANDOM reaches them all"); }
    { auto q = k;q.harmony = q.variation = q.stutter = .8f;q.climb = -1;q.seed = 77;Bricks a, b;play(a, q, 20);play(b, q, 20);
      bool key = true;for (int n = 0; n < 128; ++n) if (a.notesHeard()[size_t(n)]) { const int pc = n % 12;key &= pc == 0 || pc == 2 || pc == 4 || pc == 5 || pc == 7 || pc == 9 || pc == 11; }
      check(a.notesHeard() == b.notesHeard() && key && total(a) > 40, "all of it at once: in the key, and the same twice");
      // the pace always comes back onto the beat: every step played starts on half a step of the grid
      q.harmony = 0;q.gate = .1f;Bricks c;bool grid = true;int last = -1, moved = 0;
      for (int i = 0; i < 44100 * 60 / 256; ++i) { c.render(o.data(), 256, q, nullptr);const auto &v = c.view();
        if (v.step != last) { last = v.step;++moved;const double half = (double(v.now) - 128. / 44100) / .125;grid &= std::fabs(half - std::round(half)) < .05; } }
      check(grid && moved > 60, "VARIATION's rests, rushes and drags stay on the beat"); }
    { // however the audio is cut, the same notes at the same moments
      bool same = true;
      for (uint32_t s = 1; s <= 12; ++s) { auto q = k;q.seed = s * 7919;q.harmony = .4f;q.variation = .6f;q.stutter = .3f;q.direction = int(s % 4);q.climb = int(s % 3) - 1;q.tempo = 76 + s * 7;
        Bricks a, b;std::vector<std::array<float, 3>> na, nb;uint32_t w = s;
        auto take = [&](Bricks &x, std::vector<std::array<float, 3>> &to, int n) { const int was = x.view().noteAt;x.render(o.data(), n, q, nullptr);const auto &v = x.view();
          for (int j = was; j != v.noteAt; j = (j + 1) % int(v.notes.size())) to.push_back({v.notes[size_t(j)].at, float(v.notes[size_t(j)].degree), v.notes[size_t(j)].length}); };
        for (int i = 0; i < 44100 * 20 / 256; ++i) { take(a, na, 256);w = w * 1664525u + 1013904223u;const int part = i % 3 == 1 ? 1 + int((w >> 16) % 255) : 256;take(b, nb, part);if (part < 256) take(b, nb, 256 - part); }
        bool as = na.size() == nb.size() && na.size() > 20 && a.notesHeard() == b.notesHeard();
        for (size_t j = 0; as && j < na.size(); ++j) as = std::fabs(na[j][0] - nb[j][0]) < 1e-4f && na[j][1] == nb[j][1] && std::fabs(na[j][2] - nb[j][2]) < 1e-4f;
        same &= as; }
      check(same, "in cut blocks: the same notes at the same moments"); }
    { auto q = k;q.playing = false;Bricks b;play(b, q, .5);check(!total(b), "stopped: silent");q.press = {1, 9};play(b, q, .5);check(total(b) == 1 && b.notesHeard()[64], "X: the note heard, though stopped");
      play(b, q, 1);check(total(b) == 1, "once");q.press = {0, 0};play(b, q, .1);q.press = {1, 0};play(b, q, .1);check(total(b) == 2, "a new session's first note is heard too");
      q.playing = true;q.count = 0;play(b, q, 1);check(total(b) == 2 && b.view().step < 0, "nothing laid, nothing played"); }
    { bool ok = true;for (uint32_t s = 1; s < 300; ++s) for (int size : {5, 7, 12}) { GranolaSound z;z.value[GLevel] = .33f;uint32_t sz = s;granolaRandomizeBricks(z, sz, size);
        ok &= z.brickCount >= 3 && z.brickCount <= 9 && granolaBrickLength(z) >= 8 && z.brickSeed && z.value[GLevel] == .33f;
        for (int j = 0; j < z.brickCount; ++j) ok &= z.brickNote[size_t(j)].step >= 0 && z.brickNote[size_t(j)].step < size; }
      check(ok, "a draw: three to nine notes over eight steps or more, of the scale"); }
    { // the page: the keyboard, ENTER, X, the notes, the cells, undo, locks
      Editor e;e.openGranola();auto &g = *e.granola;auto &t = g.track[0];g.root = 2;g.scale = 3;   // D MAJOR
      granolaTakeSynth(t, 0);granolaDrawSynthSound(t.syn, 1, 5);t.bricks = true;t.brickSeed = 3;e.page = Page::GranolaTrack;
      check(granolaBrickArea(g, 0) == BaKeys && granolaBrickKey(g, 0) == 0, "the hand starts on the keyboard, on the root");
      e.action(Action::Enter);e.action(Action::Right);e.action(Action::Right);e.action(Action::Enter);
      check(t.brickCount == 2 && t.brickNote[0] == BrickNote{0, 0} && t.brickNote[1] == BrickNote{2, 0} && t.locks.empty(), "ENTER lays the key chosen at the end");
      e.action(Action::Left);e.action(Action::Left);e.action(Action::Left);check(granolaBrickKey(g, 0) == -1 && granolaBrickLow(g, 0) == -1, "past the end the keyboard goes an octave down");
      e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);check(granolaBrickKey(g, 0) == 6, "SHIFT + RIGHT: an octave");
      for (int j = 0; j < 60; ++j) e.action(Action::Right);
      check(granolaBrickKey(g, 0) == 28 && granolaBrickKey(g, 0) <= (granolaBrickLow(g, 0) + BricksKeyOctaves) * 7, "it stops at its top");
      const auto kept = t.brickNote;const auto serial = g.brickPress[0].serial;e.action(Action::RandomizerOptions);
      check(g.brickPress[0].serial == serial + 1 && g.brickPress[0].degree == 28 && t.brickNote == kept && t.brickCount == 2, "X tapped: the key heard, nothing laid");
      e.action(Action::Up);check(granolaBrickArea(g, 0) == BaNotes && g.brickAt[0] == 1, "UP: the notes, at the last");
      e.action(Action::RandomizerOptions);check(g.brickPress[0].degree == 2, "X there: that note");
      e.action(Action::Left);e.action(Action::Enter);check(t.brickCount == 1 && t.brickNote[0] == BrickNote{2, 0}, "ENTER there takes it out");
      e.action(Action::Shift2Down);e.action(Action::PrevTrack);e.action(Action::Shift2Up);check(t.brickCount == 2 && t.brickNote[0] == BrickNote{0, 0}, "undo puts it back (X was no step)");
      g.brickAt[0] = 2;e.action(Action::Enter);check(!t.brickCount && granolaBrickArea(g, 0) == BaKeys, "CLEAR: all of them, and back to the keyboard");
      t.at(BrLength) = 0;e.action(Action::Enter);e.action(Action::Down);check(granolaBrickArea(g, 0) == BaCells && g.param == BrLength, "DOWN: the cells");
      e.action(Action::Right);check(granolaBrickLength(t) == 2 && e.noticeDetail == "2 STEPS", "LENGTH");e.action(Action::Left);e.action(Action::Left);check(granolaBrickLength(t) == 1, "and never fewer than the notes");
      e.action(Action::Enter);check(t.locked(granolaLockOfParam(t, BrLength)), "ENTER on a cell locks it");e.action(Action::Enter);
      e.action(Action::Up);check(granolaBrickArea(g, 0) == BaKeys, "UP: the keyboard again");
      funcEnter(e);check(t.locked(granolaLockOfNotes()) && t.brickCount == 1, "FUNC + ENTER locks the notes");
      const auto notes = t.brickNote;const auto heads = g.heads[0];e.action(Action::RandomizeColumn);check(t.brickNote == notes && t.brickCount == 1 && g.heads[0] != heads, "X held: they stay, the rest is drawn");
      funcEnter(e);e.action(Action::RandomizeColumn);check(t.brickCount >= 3, "freed, X held draws a new sequence");
      const auto drawn = t.brickNote;granolaStoreSnapshot(g, 2, nullptr);granolaBrickClear(t);t.bricks = false;granolaRecallSnapshot(g, 2, nullptr);check(t.laying() && t.brickNote == drawn && t.brickCount >= 3, "a snapshot holds it");
      g.scale = 1;check(granolaBrickDegree(t.brickNote[0], granolaScaleSize(1)) >= -12, "another scale: the same steps of it"); }
    { // on a track: the session's TEMPO, and X heard while stopped, whatever FADE OUT left
      GranolaAudio au;au.activate(true);GranolaState st;st.playAll(false);st.tempo = 60;
      auto &t = st.track[0];t.synth = true;t.bricks = true;t.brickSeed = 5;granolaDrawSynthSound(t.syn, 2, 12);t.fadeOut = 3;
      std::vector<GranolaNote> steps;int ticks = 0;float level = 0;
      std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = granolaRenderSynth(t.syn, st.root, st.scale, steps, ticks, &level);
      std::array<std::shared_ptr<GranolaInstrument>, GranolaTracks> inst{};inst[0] = GranolaInstrument::make(t.syn, st.root, level);
      au.submit(st, samples, inst);auto quiet = run(au, 1);check(rms(quiet, 22050) < 1e-4, "stopped and empty: silent");
      st.brickPress[0] = {1, 4};au.submit(st, samples, inst);auto heard = run(au, 1);check(rms(heard, 0) > .001, "X while stopped is heard");
      granolaBrickAdd(t, {0, 0});granolaBrickAdd(t, {4, 0});t.playing = true;
      auto spaced = [&](double gap) { au.submit(st, samples, inst);run(au, 5);au.report(st);
        std::vector<double> at;for (const auto &n : st.bricks[0].notes) if (n.at > st.bricks[0].now - 2) at.push_back(n.at);
        std::sort(at.begin(), at.end());bool ok = at.size() >= 3;for (size_t i = 1; i < at.size(); ++i) ok &= std::fabs(at[i] - at[i - 1] - gap) < .002;
        return ok; };
      check(spaced(.25) && st.bricks[0].running, "BRICKLAYER at 60 BPM: sixteenths a quarter of a second apart");
      st.tempo = 120;check(spaced(.125), "TEMPO turned while it plays: it follows");
      st.hostTempo = 90;check(spaced(60 / 90. / 4), "in a PARLIAMENT seat, PARLIAMENT's"); }
  }
  // ---- LILLIPUT: the no-input mixer, eight channels in one track
  {
    { lil_patch_t a, b;lil_draw(&a, 4711, -1);lil_draw(&b, 4711, -1);check(!std::memcmp(&a, &b, sizeof a), "LILLIPUT: a draw is the same for a seed");
      lil_draw_channel(&a, 5, 9);lil_draw_channel(&b, 5, 9);check(!std::memcmp(&a, &b, sizeof a), "and a channel's");
      check(a.ch[5].src != LIL_SRC_CH1 + 5, "a channel never feeds itself through its own CH input"); }
    // every recipe sounds through a track, near the level its trim sets, and never past the ceiling
    std::vector<uint8_t> mem(lil_size());auto *L = reinterpret_cast<lil_t *>(mem.data());
    double lo = 1, hi = 0;
    for (int f = 0; f < lil_families(); ++f) {
      lil_patch_t p;check(lil_draw(&p, 1000 + uint32_t(f), f) == f && p.family == f, "a recipe draws its own family");
      lil_init(L, 3);std::vector<float> o(512);double sum = 0;int n = 0;float peak = 0;bool finite = true;
      for (int i = 0; i < 44100 * 5 / 256; ++i) {
        lil_render(L, &p, nullptr, 1, o.data(), 256);
        if (i > 44100 * 4 / 256) for (float x : o) { finite &= std::isfinite(x); sum += double(x) * x; ++n; peak = std::max(peak, std::fabs(x)); }
      }
      const double r = std::sqrt(sum / n);lo = std::min(lo, r);hi = std::max(hi, r);
      int alive = 0;for (int c = 0; c < LIL_NCH; ++c) alive += lil_alive(L, c);
      check(finite && r > .03 && peak < 1.f && alive > 0, lil_family_name(f));
    }
    printf("LILLIPUT recipes: rms %.3f .. %.3f\n", lo, hi);
    // odd block sizes: the same sound as whole blocks
    { lil_patch_t p;lil_draw(&p, 77, 3);std::vector<uint8_t> m2(lil_size());auto *L2 = reinterpret_cast<lil_t *>(m2.data());
      lil_init(L, 1);lil_init(L2, 1);std::vector<float> a(44100 * 2), b(44100 * 2);
      for (int at = 0; at < 44100; at += 256) lil_render(L, &p, nullptr, 1, a.data() + at * 2, std::min(256, 44100 - at));
      for (int at = 0, k = 0; at < 44100; ++k) { const int n = std::min(1 + (k * 37) % 300, 44100 - at); lil_render(L2, &p, nullptr, 1, b.data() + at * 2, n); at += n; }
      double d = 0;for (size_t i = 0; i < a.size(); ++i) d = std::max(d, double(std::fabs(a[i] - b[i])));
      check(d < 1e-6, "any block size plays the same"); }
    // Through GRANOLA: a LILLIPUT track sounds, reports its channels, and stops
    { GranolaAudio au;au.activate(true);GranolaState st;st.playAll(false);
      auto &t = st.track[0];t.lilliput = true;granolaLilDraw(t, 21, 0);t.reverb = 0;t.playing = true;
      au.submit(st, {}, {});
      auto out = run(au, 5);au.report(st);
      int alive = 0;float meters = 0;for (int c = 0; c < LIL_NCH; ++c) { alive += st.lil[0].alive[size_t(c)]; meters += st.lil[0].meter[size_t(c)]; }
      const double level = rms(out, 44100 * 4);
      // beside it, a SYNTH track's cloud at its defaults (its loudness, for comparison)
      GranolaAudio su;su.activate(true);GranolaState ss;ss.playAll(false);auto &y = ss.track[0];y.synth = true;granolaDrawSynthSound(y.syn, 2, 12);granolaDrawSynthLine(y.syn, 13);y.reverb = 0;y.playing = true;
      std::vector<GranolaNote> steps;int ticks = 0;std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = granolaRenderSynth(y.syn, ss.root, ss.scale, steps, ticks);
      su.submit(ss, samples);const double synth = rms(run(su, 5), 44100 * 4);
      printf("LILLIPUT track rms %.3f, a SYNTH track's %.3f\n", level, synth);
      check(level > .02 && alive > 0 && meters > 0 && st.lil[0].out > 0, "a LILLIPUT track sounds and shows its channels");
      check(level < synth * 2.5 && level > synth / 4, "about as loud as a SYNTH track");
      { t.playing = false;au.submit(st, {}, {});run(au, 25);auto late = run(au, 1);
        check(rms(late) < 1e-5, "STOP: its send effects ring out, then it is silent");
        t.playing = true;au.submit(st, {}, {});check(rms(run(au, 2), 44100) > .01, "and PLAY wakes it as it was"); }
      // the MOD MATRIX's first nine move every channel
      t.playing = true;t.lfo[0] = {GLfoSquare, 1, 0};t.mod[GdPosition + LIL_MAC_GAIN][0] = 100;au.submit(st, {}, {});run(au, .6);au.report(st);
      check(st.lil[0].now[0].gain != t.lil.ch[0].gain || st.lil[0].now[1].gain != t.lil.ch[1].gain, "an LFO on GAIN moves the channels' GAIN");
      check(std::string(granolaDestName(GdPosition, PlayLilliput)) == "GAIN" && std::string(granolaDestName(GdTone, PlayLilliput)) == "FOLD", "the matrix names LILLIPUT's"); }
    // The controls
    { Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
      e.action(Action::TrackSettings);g.setting = GsSource;e.action(Action::Right);e.action(Action::Right);
      check(t.lilliput && !t.synth && t.lilSeed && t.play() == PlayLilliput && t.name == lil_family_name(t.lil.family), "SOURCE: SAMPLE, SYNTH, LILLIPUT (drawn)");
      std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);
      check(n == 13 && std::find(rows.begin(), rows.begin() + n, int(GsMode)) == rows.begin() + n && std::find(rows.begin(), rows.begin() + n, int(GsTune)) == rows.begin() + n, "its settings: no MODE, no TUNE");
      e.action(Action::Down);check(g.setting == GsSample, "then its RECIPE");
      const int fam = t.lil.family;const uint32_t trim = t.lilTrim;e.action(Action::Right);
      check(t.lil.family == (fam + 1) % lil_families() && t.lilTrim != trim, "RIGHT: a patch of the next recipe, played into anew");
      e.action(Action::TrackSettings);check(e.page == Page::GranolaTrack, "B: back to the track");
      e.action(Action::ShiftDown);e.action(Action::Down);e.action(Action::Down);e.action(Action::Right);e.action(Action::ShiftUp);
      check(g.lilChannel[0] == 6, "SHIFT + DOWN, DOWN, RIGHT: channel 7");
      e.action(Action::ShiftDown);for (int i = 0; i < 5; ++i) e.action(Action::Down);e.action(Action::Left);e.action(Action::ShiftUp);
      check(g.lilChannel[0] == 3, "the rack ends hold; LEFT: the left rack's row");
      g.lilCell = LcLevel;const auto before = t.lil.ch[3];e.action(Action::Right);
      check(t.lil.ch[3].level > before.level && g.shown == GranolaLilShown && e.notice == "LEVEL 4", "RIGHT raises its LEVEL, its popup shows it");
      e.action(Action::Down);check(g.lilCell == LcPan, "PAN after LEVEL");
      e.action(Action::Down);check(g.lilCell == LcInput, "and round to INPUT");
      for (int i = 0; i < LIL_SRC_N; ++i) { e.action(Action::Right);check(t.lil.ch[3].src != LIL_SRC_CH1 + 3, "INPUT never offers the channel itself"); }
      const auto others = t.lil.ch[2];const auto mine = t.lil.ch[3];e.action(Action::RandomizeColumn);
      check(std::memcmp(&t.lil.ch[3], &mine, sizeof mine) && !std::memcmp(&t.lil.ch[2], &others, sizeof others), "X held: the channel alone drawn anew");
      const uint32_t was = t.lilSeed;e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
      check(t.lilSeed != was, "SHIFT + X held: a whole patch");
      e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 16; ++i) e.action(Action::Right);check(!t.lilliput && !t.synth && !t.weasel && !t.holos && !t.atom && !t.chown && !t.testy && !t.circuits && !t.garden && !t.audrey && !t.lyra && !t.humus && !t.knossos && !t.luna && t.lilSeed, "on (past WEASEL, HOLOS, ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS, KNOSSOS, METALBOX, CORPUS and LUNA) to SAMPLE: LILLIPUT kept for later"); }
  }
  // ---- WEASEL: the West Coast voice, eight modules and a pin matrix in one track
  {
    { wsl_patch_t a, b;wsl_draw(&a, 4711, -1);wsl_draw(&b, 4711, -1);check(!std::memcmp(&a, &b, sizeof a), "WEASEL: a draw is the same for a seed");
      wsl_draw_module(&a, WSL_GATES, 9);wsl_draw_module(&b, WSL_GATES, 9);check(!std::memcmp(&a, &b, sizeof a), "and a module's");
      wsl_draw_pins(&a, 5);wsl_draw_pins(&b, 5);check(!std::memcmp(&a, &b, sizeof a), "and the pins'");
      wsl_patch_t c = a;c.v[WP_PITCH] = 999;c.v[WP_TAPE] = -4;c.pin[2][3] = 120;wsl_check(&c);
      check(c.v[WP_PITCH] == wsl_param_max(WP_PITCH) && c.v[WP_TAPE] == 0 && c.pin[2][3] == 100, "a damaged patch is brought into range"); }
    std::vector<uint8_t> mem(wsl_size());auto *W = reinterpret_cast<wsl_t *>(mem.data());
    std::vector<int16_t> tape(size_t(44100 * 6 * 2));
    for (size_t i = 0; i < tape.size() / 2; ++i) tape[i * 2] = tape[i * 2 + 1] = int16_t(8000 * std::sin(double(i) * .05) * std::sin(double(i) * .0003));
    check(wsl_families() >= 30, "WEASEL: thirty recipes and more");
    double lo = 9, hi = 0;
    for (int f = 0; f < wsl_families(); ++f)
      for (int withTape = 0; withTape < 2; ++withTape) {   // (each with a sample on its TAPE and without)
        wsl_patch_t p;check(wsl_draw(&p, 1000 + uint32_t(f), f) == f && p.family == f, "a recipe draws its own family");
        wsl_init(W, 3);wsl_ctx_t c{};c.root = 2;c.scale = 0xad5;c.trim = 1;
        if (withTape) { c.tape = tape.data();c.tape_frames = 44100 * 6; }
        std::vector<float> o(512);double sum = 0;long n = 0;float peak = 0;bool finite = true;
        for (int i = 0; i < 44100 * 5 / 256; ++i) {
          wsl_render(W, &p, &c, o.data(), 256);
          if (i > 44100 * 2 / 256) for (float x : o) { finite &= std::isfinite(x);sum += double(x) * x;++n;peak = std::max(peak, std::fabs(x)); }
        }
        const double r = std::sqrt(sum / double(n));lo = std::min(lo, r);hi = std::max(hi, r);
        check(finite && (r > .01 || peak > .05) && peak <= 1.f, wsl_family_name(f));
      }
    printf("WEASEL recipes: rms %.3f .. %.3f\n", lo, hi);
    { // STOP: the voice and the reels let go at once; the space (the resonator) rings on
      auto tail = [&](int reson) {
        wsl_patch_t p;wsl_draw(&p, 31, 2);p.v[WP_RESON] = reson;p.v[WP_RDECAY] = WSL_PMAX;p.v[WP_SMEAR] = 0;p.v[WP_G1OPEN] = WSL_PMAX;p.v[WP_LEVEL] = WSL_PMAX;
        wsl_init(W, 4);wsl_ctx_t c{};c.scale = 0xad5;c.trim = 1;std::vector<float> o(512);
        for (int i = 0; i < 44100 * 2 / 256; ++i) wsl_render(W, &p, &c, o.data(), 256);
        c.stopped = 1;double s = 0;long n = 0;
        for (int i = 0; i < 44100 / 256; ++i) { wsl_render(W, &p, &c, o.data(), 256); if (i > 44100 / 5 / 256) for (float x : o) { s += double(x) * x; ++n; } }
        return std::sqrt(s / double(n));
      };
      const double dry = tail(0), wet = tail(WSL_PMAX);
      printf("WEASEL stopped: %.5f dry, %.5f with its resonator\n", dry, wet);
      check(dry < 1e-4 && wet > 20 * std::max(dry, 1e-5), "WEASEL stopped: the voice lets go, its space rings on"); }
    { wsl_patch_t p;wsl_draw(&p, 77, 3);std::vector<uint8_t> m2(wsl_size());auto *W2 = reinterpret_cast<wsl_t *>(m2.data());
      wsl_init(W, 1);wsl_init(W2, 1);wsl_ctx_t c{};c.scale = 0xad5;c.trim = 1;std::vector<float> a(44100 * 2), b(44100 * 2);
      for (int at = 0; at < 44100; at += 256) wsl_render(W, &p, &c, a.data() + at * 2, std::min(256, 44100 - at));
      for (int at = 0, k = 0; at < 44100; ++k) { const int n = std::min(1 + (k * 37) % 255, 44100 - at);wsl_render(W2, &p, &c, b.data() + at * 2, n);at += n; }
      double d = 0;for (size_t i = 0; i < a.size(); ++i) d = std::max(d, double(std::fabs(a[i] - b[i])));
      check(d < 1e-6, "WEASEL: any block size plays the same"); }
    // Through GRANOLA: a WEASEL track sounds, reports its modules, and stops; its REELS read the track's sample
    { GranolaAudio au;au.activate(true);GranolaState st;st.playAll(false);
      auto &t = st.track[0];t.weasel = true;granolaWslDraw(t, 21, 0);t.reverb = 0;t.playing = true;
      au.submit(st, {}, {});
      auto out = run(au, 5);au.report(st);
      float act = 0;for (float x : st.wsl[0].module) act += x;
      const double level = rms(out, 44100 * 4);
      printf("WEASEL track rms %.3f\n", level);
      check(level > .01 && act > 0 && st.wsl[0].out > 0, "a WEASEL track sounds and shows its modules");
      t.playing = false;au.submit(st, {}, {});run(au, 25);auto after = run(au, 1);check(rms(after) < 1e-5, "STOP: its space rings out, then it is silent");
      au.report(st);float rest = 0;for (float x : st.wsl[0].module) rest += x;check(rest == 0, "stopped, its modules shown at rest");
      check(std::string(granolaDestName(GdPosition, PlayWeasel)) == "TIMBRE" && std::string(granolaDestName(GdTone, PlayWeasel)) == "SMEAR", "the matrix names WEASEL's macros");
      check(granolaParamOfDest(GdPosition, PlayWeasel) == -1 && granolaWslDestOfParam(WP_G1OPEN) == GdPosition + 4, "a macro is no cloud parameter; OPEN 1 is the fifth"); }
    { // the TAPE: a SAMPLE reel reads the track's sample (silent without it), a SELF reel its own recording
      auto reel = [&](bool withSample) {
        GranolaAudio au;au.activate(true);GranolaState st;st.playAll(false);
        auto &t = st.track[0];t.weasel = true;granolaWslDraw(t, 5, 14);t.reverb = 0;t.playing = true;
        auto &v = t.wsl.v;v[WP_LEVEL] = 0;v[WP_NLEVEL] = 0;v[WP_BALANCE] = 0;v[WP_G1OPEN] = 0;v[WP_TAPE] = WT_SAMPLE;v[WP_RLEVEL] = 900;v[WP_RESON] = 0;v[WP_SMEAR] = 0;
        std::memset(t.wsl.pin, 0, sizeof t.wsl.pin);
        std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
        if (withSample) samples[0] = granolaFromFrames(tone(3, {220, 330}, .6), 44100, "T");
        au.submit(st, samples, {});return rms(run(au, 3), 44100);
      };
      const double with = reel(true), without = reel(false);
      printf("WEASEL's reels: %.3f with a sample, %.4f without\n", with, without);
      check(with > .02 && without < .002, "a SAMPLE reel reads the track's sample"); }
    // The controls
    { Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
      e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 3; ++i) e.action(Action::Right);
      check(t.weasel && !t.lilliput && !t.synth && t.wslSeed && t.play() == PlayWeasel && t.name == wsl_family_name(t.wsl.family), "SOURCE: SAMPLE, SYNTH, LILLIPUT, WEASEL (drawn)");
      check(t.reverb == 0 && t.delay == 0, "a draw writes no send (the performer's alone)");
      std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);
      auto has = [&](int r) { return std::find(rows.begin(), rows.begin() + n, r) != rows.begin() + n; };
      check(has(GsTape) && has(GsTune) && !has(GsMode) && !has(GsRing) && !has(GsMinLoop), "its settings: TAPE and TUNE, no MODE, RING or MIN LOOP");
      e.action(Action::Down);check(g.setting == GsSample, "then its RECIPE");
      const int fam = t.wsl.family;const uint32_t trim = t.wslTrim;e.action(Action::Right);
      check(t.wsl.family == (fam + 1) % wsl_families() && t.wslTrim != trim, "RIGHT: a patch of the next recipe, played into anew");
      e.action(Action::Left);check(t.wsl.family == fam, "LEFT: back");
      e.action(Action::Down);check(g.setting == GsTape, "then TAPE");
      e.action(Action::Enter);check(e.page == Page::GranolaPicker, "TAPE opens the picker");
      e.action(Action::Cancel);check(e.page == Page::GranolaSettings, "BACK returns");
      e.action(Action::TrackSettings);check(e.page == Page::GranolaTrack, "B: back to the track");
      e.action(Action::ShiftDown);e.action(Action::Down);e.action(Action::Right);e.action(Action::Right);e.action(Action::ShiftUp);
      check(g.wslModule[0] == WSL_SEQUENCER, "SHIFT + DOWN, RIGHT, RIGHT: the SEQUENCER");
      e.action(Action::ShiftDown);for (int i = 0; i < 5; ++i) e.action(Action::Right);e.action(Action::Up);e.action(Action::ShiftUp);
      check(g.wslModule[0] == WSL_REELS, "the ends hold; UP: the top row");
      g.wslCell[WSL_REELS] = 1;t.wsl.v[WP_SPEED] = 500;e.action(Action::Right);
      check(t.wsl.v[WP_SPEED] > 500 && g.shown == GranolaWslShown && e.notice == "SPEED", "RIGHT moves SPEED, its popup shows it");
      e.action(Action::Up);e.action(Action::Up);check(g.wslCell[WSL_REELS] == 8, "UP past TAPE: round to LEVEL");
      t.wsl.v[WP_HEADS] = 0;g.wslCell[WSL_REELS] = 5;e.action(Action::Left);check(t.wsl.v[WP_HEADS] == 0, "a choice holds at its end");
      e.action(Action::Right);check(t.wsl.v[WP_HEADS] == 1 && e.noticeDetail == "2 HEADS", "and steps one at a time");
      { const auto before = t.wsl;const uint32_t tr = t.wslTrim;e.action(Action::RandomizeColumn);
        bool reels = false;for (int k = WP_TAPE; k <= WP_RLEVEL; ++k) reels |= t.wsl.v[k] != before.v[k];
        check(reels && t.wsl.v[WP_PITCH] == before.v[WP_PITCH] && t.wsl.v[WP_FOLDER] == before.v[WP_FOLDER] && t.wsl.v[WP_S3] == before.v[WP_S3] && t.wslTrim != tr, "X held: the module alone drawn anew"); }
      funcEnter(e);check(g.wslPatch && g.wslSrc == WS_FOLLOW, "FUNC + ENTER: the PATCH, on the module's source (FOLLOW)");
      g.wslDst = WD_PITCH;t.wsl.pin[WS_FOLLOW][WD_PITCH] = 0;e.action(Action::Right);
      check(t.wsl.pin[WS_FOLLOW][WD_PITCH] == 5 && g.shown == GranolaWslShown && e.noticeDetail == "+5", "RIGHT: the pin's amount");
      e.action(Action::Left);check(t.wsl.pin[WS_FOLLOW][WD_PITCH] == 0 && e.noticeDetail == "OFF", "LEFT: out again");
      e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);check(g.wslSrc == WS_PRINCIPAL, "SHIFT + RIGHT: the next source");
      e.action(Action::Up);check(g.wslDst == WD_RATE, "UP: round the destinations");
      { std::array<std::array<int8_t, WSL_NDST>, WSL_NSRC> before{};std::memcpy(&before, t.wsl.pin, sizeof t.wsl.pin);const auto v0 = t.wsl.v[WP_PITCH];
        e.action(Action::RandomizeColumn);check(std::memcmp(&before, t.wsl.pin, sizeof t.wsl.pin) && t.wsl.v[WP_PITCH] == v0, "X held in the PATCH: the pins drawn anew"); }
      e.action(Action::Back);check(!g.wslPatch && e.page == Page::GranolaTrack, "BACK closes the PATCH");
      funcEnter(e);funcEnter(e);check(!g.wslPatch, "and FUNC + ENTER");
      const uint32_t was = t.wslSeed;e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
      check(t.wslSeed != was, "SHIFT + X held: a whole patch");
      e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 15; ++i) e.action(Action::Right);check(!t.weasel && !t.synth && !t.lilliput && !t.holos && !t.atom && !t.chown && !t.testy && !t.circuits && !t.garden && !t.audrey && !t.lyra && !t.humus && !t.knossos && !t.luna && t.wslSeed, "on (past HOLOS, ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS, KNOSSOS, METALBOX, CORPUS and LUNA) to SAMPLE: WEASEL kept for later");
      for (int i = 0; i < 15; ++i) e.action(Action::Left);check(t.weasel && t.name == wsl_family_name(t.wsl.family), "and back to it, as it was"); }
  }
  // ---- HOLOS: a whole synthesizer drawn from every engine's pieces, as a two-row rack
  {
    { HolosPatch a, b;holosDraw(a, 4711, -1);holosDraw(b, 4711, -1);check(holEq(a, b), "HOLOS: a draw is the same for a seed");
      holosDrawValues(a, HuStageA, 9);holosDrawValues(b, HuStageA, 9);check(holEq(a, b), "and a module's values");
      holosSwap(a, HuVoice, 3);holosSwap(b, HuVoice, 3);check(holEq(a, b), "and a swap");
      HolosPatch c = a;c.unit[HuVca].v[0] = 4000;c.unit[HuSeq].v[1] = -9;holosCheck(c);
      check(c.unit[HuVca].v[0] <= HolosPMax && c.unit[HuSeq].v[1] >= 0, "a damaged patch is brought into range"); }
    check(holosRecipes() >= 30, "HOLOS: thirty recipes and more");
    double lo = 9, hi = 0;double cpuMax = 0;int worst = 0;size_t bytesMax = 0;
    std::array<int, HolosLayouts> layouts{};std::array<int, HolosKinds> kinds{};
    for (int r = 0; r < holosRecipes(); ++r)
      for (int k = 0; k < 3; ++k) {
        HolosPatch p;holosDraw(p, 1000 + uint32_t(r * 7 + k), r);
        check(p.recipe == r, "a recipe draws its own");
        ++layouts[size_t(p.layout)];for (const auto &m : p.unit) ++kinds[size_t(m.kind)];
        auto rack = HolosRack::make(p, 2, 0, 1);bytesMax = std::max(bytesMax, rack->bytes());
        HolosCtx c;c.root = 2;c.running = true;c.trim = 1;
        std::vector<float> o(512);double sum = 0;long n = 0;float peak = 0;bool finite = true;
        const auto t0 = std::chrono::steady_clock::now();
        for (int i = 0; i < 44100 * 5 / 256; ++i) {
          rack->render(p, c, o.data(), 256);
          if (i > 44100 * 2 / 256) for (float x : o) { finite &= std::isfinite(x);sum += double(x) * x;++n;peak = std::max(peak, std::fabs(x)); }
        }
        const double cpu = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / 5;
        if (cpu > cpuMax) { cpuMax = cpu;worst = r; }
        const double rr = std::sqrt(sum / double(n));lo = std::min(lo, rr);hi = std::max(hi, rr);
        check(finite && (rr > .01 || peak > .05) && peak <= 1.f, (std::string(holosRecipeName(r)) + " " + std::to_string(k)).c_str());
      }
    printf("HOLOS recipes: rms %.3f .. %.3f; worst cpu %.2f%% (%s); %zu kB at most\n", lo, hi, cpuMax * 100, holosRecipeName(worst), bytesMax / 1024);
    for (int l = 0; l < HolosLayouts; ++l) check(layouts[size_t(l)] > 0, "every layout is drawn");
    { int voices = 0, stages = 0, mods = 0;
      for (int k = HkComplex; k <= HkEngine; ++k) voices += kinds[size_t(k)] > 0;
      for (int k = HkLpg; k <= HkNative; ++k) stages += kinds[size_t(k)] > 0;
      for (int k = HkLfo; k <= HkBounce; ++k) mods += kinds[size_t(k)] > 0;
      check(voices == 8 && stages == 11 && mods == 6, "every voice, processor and modulator is drawn"); }
    { HolosPatch p;holosDraw(p, 77, 3);auto ra = HolosRack::make(p, 0, 0, 1), rb = HolosRack::make(p, 0, 0, 2);
      HolosCtx c;c.running = true;c.trim = 1;std::vector<float> a(44100 * 2), b(44100 * 2);
      for (int at = 0; at < 44100 - 32; at += 256) ra->render(p, c, a.data() + at * 2, std::min(256, (44100 - at) / 32 * 32));
      for (int at = 0, k = 0; at < 44100 - 32; ++k) { const int n = std::min(32 * (1 + (k * 5) % 8), (44100 - at) / 32 * 32);rb->render(p, c, b.data() + at * 2, n);at += n; }
      double d = 0;for (size_t i = 0; i < 44000 * 2; ++i) d = std::max(d, double(std::fabs(a[i] - b[i])));
      check(d < 1e-5, "HOLOS: any block size plays the same"); }
    { HolosPatch p;holosDraw(p, 5, 0);HolosPatch q = p;q.unit[HuVca].v[0] = int16_t(q.unit[HuVca].v[0] ^ 1);
      check(holosSameStructure(p, q), "a value is no structure");
      q.layout = int16_t((q.layout + 1) % HolosLayouts);check(!holosSameStructure(p, q), "a layout is"); }
    { // an LFO through the MOD MATRIX turns its macro's knob for all to see (an offset of .3: a route of 60 at its peak)
      HolosPatch p;holosDraw(p, 31, 13);int m = 0;while (m < HolosMacros && p.macro[size_t(m)].unit < 0) ++m;
      check(m < HolosMacros, "(a macro routed)");
      const auto rt = p.macro[size_t(m)];
      auto knobAt = [&](float off) { auto rack = HolosRack::make(p, 0, 0, 1);HolosCtx c;c.running = true;c.macro[size_t(m)] = off;std::vector<float> o(512);rack->render(p, c, o.data(), 256);return rack->view().knob[size_t(rt.unit)][size_t(rt.param)]; };
      const float lo = knobAt(-.3f), mid = knobAt(0), hi = knobAt(.3f);
      check(std::fabs(hi - lo) > .2f || (mid < .05f || mid > .95f), "a macro's knob turns a fifth of its travel and more"); }
    // Through GRANOLA: a HOLOS track sounds, shows its modules, and stops
    { GranolaAudio au;au.activate(true);GranolaState st;st.playAll(false);
      auto &t = st.track[0];t.holos = true;granolaHolDraw(t, 21, 0);t.reverb = 0;t.playing = true;
      std::array<std::shared_ptr<HolosRack>, GranolaTracks> racks{};racks[0] = HolosRack::make(t.hol, st.root, st.scale, 1);
      au.submit(st, {}, {}, racks);
      auto out = run(au, 5);au.report(st);
      float act = 0;for (float x : st.hol[0].act) act += x;
      const double level = rms(out, 44100 * 4);
      printf("HOLOS track rms %.3f\n", level);
      check(level > .01 && act > 0 && st.hol[0].serial == 1, "a HOLOS track sounds and shows its modules");
      t.playing = false;au.submit(st, {}, {}, racks);run(au, 25);auto after = run(au, 1);check(rms(after) < 1e-5, "STOP: its tails ring out, then it is silent");
      check(std::string(granolaDestName(GdPosition, PlayHolos)) == "MACRO 1" && granolaParamOfDest(GdPosition, PlayHolos) == -1, "the matrix names HOLOS's macros"); }
    // The controls
    { Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
      e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 4; ++i) e.action(Action::Right);
      check(t.holos && !t.weasel && !t.lilliput && !t.synth && t.holSeed && t.play() == PlayHolos && t.name == holosRecipeName(t.hol.recipe), "SOURCE: SAMPLE, SYNTH, LILLIPUT, WEASEL, HOLOS (drawn)");
      check(t.reverb == 0 && t.delay == 0, "a draw writes no send (the performer's alone)");
      e.action(Action::Down);check(g.setting == GsSample, "then its RECIPE");
      const int rec = t.hol.recipe;const uint64_t build = t.holBuild;e.action(Action::Right);
      check(t.hol.recipe == (rec + 1) % holosRecipes() && t.holBuild != build, "RIGHT: a synthesizer of the next recipe, built anew");
      e.action(Action::Left);check(t.hol.recipe == rec, "LEFT: back");
      e.action(Action::TrackSettings);check(e.page == Page::GranolaTrack, "B: back to the track");
      int list[16];const int top = granolaHolosRowUnits(t.hol, 0, list);
      check(g.holRow[0] == 0 && g.holPanel[0] == HuSeq, "the rack opens on the SEQ");
      e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);check(g.holPanel[0] == list[1], "SHIFT + RIGHT: the next module");
      e.action(Action::ShiftDown);for (int i = 0; i < 12; ++i) e.action(Action::Right);e.action(Action::ShiftUp);check(g.holPanel[0] == list[top - 1] && g.holPanel[0] == HuOut, "the row's end holds: OUT");
      e.action(Action::ShiftDown);e.action(Action::Down);e.action(Action::ShiftUp);
      check(g.holRow[0] == 1 && g.holPanel[0] == HolosPanelScope, "SHIFT + DOWN: the control row, the SCOPE beneath OUT");
      e.action(Action::ShiftDown);e.action(Action::Left);e.action(Action::ShiftUp);check(g.holPanel[0] == HolosPanelMacros, "the MACROS beside it");
      { const auto before = t.hol.macro;e.action(Action::RandomizeColumn);check(std::memcmp(&before, &t.hol.macro, sizeof before) != 0, "X held on MACROS: drawn anew"); }
      e.action(Action::ShiftDown);for (int i = 0; i < 12; ++i) e.action(Action::Left);e.action(Action::ShiftUp);
      check(g.holPanel[0] == HuMod1, "the first modulator");
      { auto &m = t.hol.unit[HuMod1];int kn[16];const int n = holosShown(m, kn);
        check(n >= 2 && kn[n - 1] == HolosTargetParam, "a modulator's last knob is its TARGET");
        g.holCell[0][HuMod1] = uint8_t(n - 1);const int was = m.v[HolosTargetParam];e.action(Action::Right);
        check(m.v[HolosTargetParam] != was && g.shown == GranolaHolosShown && e.noticeDetail == holosTargetText(t.hol, m.v[HolosTargetParam]), "RIGHT on TARGET: the lead to another knob"); }
      e.action(Action::ShiftDown);e.action(Action::Up);e.action(Action::ShiftUp);check(g.holRow[0] == 0 && g.holPanel[0] == HuSeq, "SHIFT + UP: back to the sound row");
      e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);
      { const int u = g.holPanel[0];auto &m = t.hol.unit[size_t(u)];int kn[16];holosShown(m, kn);
        g.holCell[0][size_t(u)] = 0;e.action(Action::Down);check(g.holCell[0][size_t(u)] == 1, "DOWN: the next knob");
        e.action(Action::Up);const int p = kn[0];
        m.v[size_t(p)] = 500;const int steps = holosParamSteps(m, p);if (steps) m.v[size_t(p)] = 0;
        const int v0 = m.v[size_t(p)];e.action(Action::Right);
        check(m.v[size_t(p)] > v0 && e.notice == holosParamName(m, p) && g.shown == GranolaHolosShown, "RIGHT turns the knob, its popup shows it");
        const auto other = t.hol.unit[HuOut];const auto kind = m.kind;const auto before = m.v;e.action(Action::RandomizeColumn);
        check(m.kind == kind && before != m.v && other.v == t.hol.unit[HuOut].v && other.kind == t.hol.unit[HuOut].kind, "X held: the module's values alone drawn anew");
        const uint64_t b0 = t.holBuild;funcEnter(e);check(t.holBuild != b0 && holosKindRole(t.hol.unit[size_t(u)].kind) == holosKindRole(kind), "FUNC + ENTER: another module of its kind"); }
      const uint32_t was = t.holSeed;e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
      check(t.holSeed != was, "SHIFT + X held: a whole new synthesizer");
      e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 14; ++i) e.action(Action::Right);check(!t.holos && !t.weasel && !t.atom && !t.chown && !t.testy && !t.circuits && !t.garden && !t.audrey && !t.lyra && !t.humus && !t.knossos && !t.luna && t.holSeed, "on (past ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS, KNOSSOS, METALBOX, CORPUS and LUNA) to SAMPLE: HOLOS kept for later");
      for (int i = 0; i < 14; ++i) e.action(Action::Left);check(t.holos && t.name == holosRecipeName(t.hol.recipe), "and back to it, as it was"); }
  }
  // ---- the sends are the performer's: a track starts with none, and no draw of any SOURCE writes them (owner)
  {
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;
    for (const auto &tr : g.track) check(tr.reverb == 0 && tr.delay == 0, "every track's sends start at 0");
    GranolaTrackState t;t.reverb = .3f;t.delay = .2f;
    granolaHolDraw(t, 7, -1);granolaLilDraw(t, 7, 0);granolaWslDraw(t, 7, 0);granolaAtomDraw(t, -1, 7);granolaAtomRecipe(t, 3);
    granolaAtomMake(t, g, 3, AmGuided, 7);granolaChownDraw(t, -1, 7);granolaTestyDraw(t, -1, 7, 0, 0);granolaCircuitsDraw(t, -1, 7);
    uint32_t sd = 7;granolaRandomize(t, sd);
    check(t.reverb == .3f && t.delay == .2f, "draws of every SOURCE keep the sends as the performer set them");
  }
  // ---- CHOWN: our recreation of Stria (tests/chown_tests.cpp tests its engine; here, the track that plays it)
  {
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
    e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 6; ++i) e.action(Action::Right);
    check(t.chown && !t.atom && t.chwSeed && t.chw.recipe >= 0 && t.name == granolaChownName(t) && t.play() == PlayChown, "SOURCE: CHOWN, a recipe drawn");
    { std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);bool tape = false;for (int i = 0; i < n; ++i) tape |= rows[size_t(i)] == GsTape || rows[size_t(i)] == GsMode;
      check(n > 6 && !tape, "its settings: RECIPE and the mix, no TAPE, no MODE"); }
    { g.setting = GsSample;const int f = chownFamilyOf(t.chw);e.action(Action::Right);
      check(chownFamilyOf(t.chw) == (f + 1) % chownFamilies() && e.notice == "RECIPE", "RECIPE: RIGHT a recipe of the next family");
      const int f2 = chownFamilyOf(t.chw);e.action(Action::Enter);check(chownFamilyOf(t.chw) == f2, "ENTER: another of the same family"); }
    e.action(Action::TrackSettings);check(e.page == Page::GranolaTrack, "back to its track");
    { const ChownPatch was = t.chw;e.action(Action::RandomizeColumn);
      check(t.chw.v[CvPad1X] != was.v[CvPad1X] && t.chw.recipe == was.recipe && e.notice == "CURSORS", "X held: the cursor placed anew, the recipe kept"); }
    { e.action(Action::ShiftDown);const ChownPatch was = t.chw;e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
      check(t.chw != was && t.chw.recipe >= 0 && t.chw.v[CvHold2] == 0, "SHIFT + X held: a whole new patch from a recipe, one channel"); }
    { e.action(Action::Shift2Down);const ChownPatch was = t.chw;e.action(Action::RandomizeColumn);e.action(Action::Shift2Up);
      check(t.chw != was && chownFamilyOf(t.chw) == chownFamilyOf(was) && t.chw.v[CvHold1] == was.v[CvHold1], "FUNC + X held: a variation in its family, the HOLDs kept"); }
    { // the panels and their cells
      g.chwPanel[0] = 0;g.chwCell[0][0] = 0;e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);
      check(g.chwPanel[0] == CpnGrid, "SHIFT + RIGHT: the next panel");
      g.chwPanel[0] = CpnPad1;g.chwCell[0][CpnPad1] = 2;const float rate = t.chw.v[CvRate1];e.action(Action::Right);
      check(t.chw.v[CvRate1] > rate && g.shown == GranolaChownShown, "RIGHT on RATE: faster");
      g.chwCell[0][CpnPad1] = 0;const float hold = t.chw.v[CvHold1];funcEnter(e);check(t.chw.v[CvHold1] != hold, "FUNC + ENTER on HOLD: switched");
      for (int pn = 0; pn < GranolaChownPanels; ++pn) { int list[10];const int n = granolaChownCells(t.chw, pn, list);check(n >= 4 && n <= 10, "every panel: four to ten cells"); }
      bool every[ChownValues] = {};
      for (int grid = 0; grid < ChownGrids; ++grid) { ChownPatch q = t.chw;q.v[CvGrid] = float(grid);for (int pn = 0; pn < GranolaChownPanels; ++pn) { int list[10];const int n = granolaChownCells(q, pn, list);for (int i = 0; i < n; ++i) every[list[i]] = true; } }
      int missing = 0;for (int v = 0; v < ChownValues; ++v) if (!every[v] && v != CvPad1X && v != CvPad1Y && !(v >= CvPad2X && v <= CvAutoY) && v != CvXFade && v != CvHold2) ++missing;
      check(missing == 0, "every value of its channel on a panel (the cursor on the field; nothing of Stria's PAD 2)");
      bool secondShown = false;for (int pn = 0; pn < GranolaChownPanels; ++pn) { int list[10];const int n = granolaChownCells(t.chw, pn, list);for (int i = 0; i < n; ++i) secondShown |= (list[i] >= CvPad2X && list[i] <= CvAutoY) || list[i] == CvXFade || list[i] == CvHold2; }
      check(!secondShown, "no second channel on any panel");
      bool autoShown = false;for (int pn = 0; pn < GranolaChownPanels; ++pn) { int list[10];const int n = granolaChownCells(t.chw, pn, list);for (int i = 0; i < n; ++i) autoShown |= list[i] == CvAutoGen; }
      check(!autoShown && std::string(granolaChownPanelName(CpnPad1)) == "NOTES", "no AUTO; its first panel NOTES"); }
    { // the Brick Pro's sticks: SHIFT + the left one moves the cursor while pushed (its pad touched), and it stays when let go
      check(e.granolaPadHere() && !e.granolaSticksHere() && e.granolaStickHere(), "on a CHOWN track page: the left stick the DJ filter's, the right the modulator");
      e.action(Action::ShiftDown);check(e.granolaSticksHere() && e.granolaStickHere(), "SHIFT held: the left stick CHOWN's pad");
      t.chw.v[CvYTarget] = 1;t.chw.v[CvPad1X] = t.chw.v[CvPad1Y] = .5f;chownCheck(t.chw);const float x = t.chw.v[CvPad1X], y = t.chw.v[CvPad1Y];
      e.granolaSticks({.9f, .9f, .9f, .9f}, .1);
      check(t.chw.v[CvPad1X] > x && g.chwTouch[0][0] && !g.chwTouch[0][1], "SHIFT + the left stick moves the cursor and touches it");
      check(t.chw.v[CvPad1Y] > y && std::fabs(t.chw.v[CvLength1] - (chownRange(CvLength1).lo + t.chw.v[CvPad1Y] * (chownRange(CvLength1).hi - chownRange(CvLength1).lo))) < 1e-4f, "its Y scrubs LENGTH (Y MOVES)");
      const float at = t.chw.v[CvPad1X];e.granolaSticks({.05f, 0, .9f, .9f}, .1);
      check(t.chw.v[CvPad1X] == at && !g.chwTouch[0][0], "within the dead zone: still, untouched (the right stick moves no cursor)");
      const float hold = t.chw.v[CvHold1];e.granolaStickClick(0);check(t.chw.v[CvHold1] != hold && t.chw.v[CvHold2] == 0, "SHIFT + the left click HOLDs it");
      e.granolaStickClick(0);
      e.action(Action::ShiftUp);check(!e.granolaSticksHere(), "SHIFT let go: the left stick is the DJ filter's again");
      e.granolaSticks({.9f, 0, 0, 0}, .1);check(!g.chwTouch[0][0] && t.chw.v[CvPad1X] == at, "and moves nothing here");
      e.action(Action::ShiftDown);e.page = Page::GranolaSettings;check(!e.granolaSticksHere(), "elsewhere, SHIFT or not, the left stick is the DJ filter's");
      e.granolaSticks({.9f, 0, 0, 0}, .1);check(!g.chwTouch[0][0], "and touch nothing");e.action(Action::ShiftUp);e.page = Page::GranolaTrack; }
    { // it sounds, in its lane, near -20 dB RMS (its trim), and stops when stopped
      GranolaAudio a;a.activate(true);
      GranolaState st;st.track[0].chown = true;chownRecipe(st.track[0].chw, 5);st.track[0].chwSeed = 1;st.track[0].playing = true;st.track[0].reverb = 0;st.track[0].delay = 0;
      std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
      a.submit(st, samples);
      auto out = run(a, 6);double r = rms(out, 44100 * 2);
      check(r > .02 && r < .4, "a CHOWN track sounds, near its lane's level");
      bool fin = true;for (float x : out) fin &= std::isfinite(x);check(fin, "and every sample is a number");
      GranolaState shown;a.report(shown);check(shown.chw[0].serial > 0 && shown.chw[0].gridCount > 0, "its voice reports what the screen draws");
      st.track[0].playing = false;a.submit(st, samples);run(a, 12);auto tail = run(a, 1);check(rms(tail) < 1e-4, "stopped, it rings out and falls silent"); }
    // snapshots and undo hold it
    { const ChownPatch kept = t.chw;granolaStoreSnapshot(g, 4, nullptr);auto undo = granolaUndoTake(g, nullptr);
      t.chw.v[CvRate1] = 1;t.chown = false;
      granolaRecallSnapshot(g, 4, nullptr);check(t.chown && t.chw == kept, "a snapshot holds CHOWN");
      t.chw.v[CvRate1] = 2;granolaUndoPut(g, undo.get(), false);check(t.chw == kept, "undo too"); }
    // a session holds it, its LFOs too
    { auto dir = std::filesystem::temp_directory_path() / (std::string("granola-chown-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
      t.chw.lfo[0] = ChownLfo{int8_t(CvSpread1), 2, .75f, .1f, .8f};g.snapshots[4].track[0].chw.v[CvRate1] = 3.5f;
      std::string error;LifebloodSession net;check(saveGranola(g, net, dir.string(), 0, error), "a session with CHOWN saves");
      GranolaState back;LifebloodSession nb;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");
      check(back.track[0].chown && back.track[0].chw == t.chw && back.track[0].chwSeed == t.chwSeed && back.track[0].name == t.name, "the patch, its LFOs and its seed come back");
      check(back.stored[4] && back.snapshots[4].track[0].chown && back.snapshots[4].track[0].chw.v[CvRate1] == 3.5f, "and its snapshot's");
      std::filesystem::remove_all(dir); }
    { // its screens draw (GRANOLA_SCREENSHOTS: written there)
      Canvas c(1024, 768);AudioStats as;const char *dir = getenv("GRANOLA_SCREENSHOTS");
      g.chw[0].serial = 1;g.chw[0].notes = {3, 2};g.chw[0].pos = {t.chw.v[CvPad1X], t.chw.v[CvPad1Y], 0, 0};t.playing = true;
      auto shot = [&](const char *name) { drawUI(c, e, as); if (dir) writePPM(c, std::string(dir) + "/" + name + ".ppm"); };
      e.notice.clear();e.page = Page::GranolaTrack;shot("chown-track");
      g.chwPanel[0] = CpnGrid;shot("chown-grid");
      g.chwTouch[0] = {true, false};shot("chown-touched");g.chwTouch[0] = {};
      e.page = Page::GranolaSettings;g.setting = GsSample;shot("chown-settings");e.page = Page::GranolaTrack; }
  }
  // ---- TESTY: our recreation of Arguments (tests/testy_tests.cpp tests its engine; here, the track that plays it)
  {
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
    e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 7; ++i) e.action(Action::Right);
    check(t.testy && !t.chown && t.tstSeed && t.tst.recipe >= 0 && testyAlone(t.tst.recipe) && t.name == granolaTestyName(t) && t.play() == PlayTesty, "SOURCE: TESTY, a recipe that plays by itself");
    auto has = [&](int row) { std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);for (int i = 0; i < n; ++i) if (rows[size_t(i)] == row) return true;return false; };
    check(has(GsInputA) && has(GsInputB) && !has(GsTape) && !has(GsMode), "its settings: INPUT A and B; no sample row while neither reads one");
    { // the inputs: OFF, SAMPLE, the other tracks
      g.setting = GsInputA;check(granolaTestyInputs(t) == 0, "nothing fed");
      e.action(Action::Right);check(t.tstA == TinSample && has(GsTape) && granolaTestyInputs(t) == 1 && t.tst.choice(TvArgument) != TaB, "RIGHT: SAMPLE, its row, a patch that lets it through");
      e.action(Action::Right);check(t.tstA == TinTrack + 1 && granolaTestyInputName(e, t.tstA, false) == "TRACK 2", "then TRACK 2: never itself");
      for (int i = 0; i < GranolaTestyInputs; ++i) { e.action(Action::Right);check(t.tstA != TinTrack, "TRACK 1 cannot feed itself"); }
      t.tstA = TinSample;e.action(Action::Enter);check(e.page == Page::GranolaPicker && g.setting == GsInputA, "ENTER on SAMPLE: the picker");e.page = Page::GranolaSettings;
      g.setting = GsInputB;check(granolaTestyInputName(e, t.tstB, true) == "GENERATOR", "INPUT B: its GENERATOR");
      e.action(Action::Left);check(t.tstB == TinTrack + GranolaTracks - 1 && granolaTestyInputs(t) == 2, "LEFT: the last track"); t.tstB = TinOff; }
    { g.setting = GsSample;const int f = testyFamilyOf(t.tst);e.action(Action::Right);
      check(testyFamilyOf(t.tst) == testyFamilyNext(f, 1, 1) && e.notice == "RECIPE", "RECIPE: RIGHT the next family");
      const int f2 = testyFamilyOf(t.tst);e.action(Action::Enter);check(testyFamilyOf(t.tst) == f2, "ENTER: another of the same family"); }
    const uint8_t fed = t.tstA = TinTrack + 2;
    e.action(Action::TrackSettings);check(e.page == Page::GranolaTrack, "back to its track");
    for (int pn = 0; pn < GranolaTestyPanels; ++pn) { g.tstPanel[0] = uint8_t(pn);const int f = testyFamilyOf(t.tst);e.action(Action::RandomizeColumn);
      check(testyFamilyOf(t.tst) == f && t.tstA == fed, "X held: the panel anew, in its family, the inputs kept"); }
    { e.action(Action::ShiftDown);const TestyPatch was = t.tst;e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
      check(t.tst != was && t.tst.recipe >= 0 && t.tstA == fed, "SHIFT + X held: a whole new patch, the inputs kept"); }
    { e.action(Action::Shift2Down);const TestyPatch was = t.tst;e.action(Action::RandomizeColumn);e.action(Action::Shift2Up);
      check(t.tst != was && testyFamilyOf(t.tst) == testyFamilyOf(was) && t.tstA == fed, "FUNC + X held: a variation in its family"); }
    { // every value of the engine on a panel
      bool every[TestyValues] = {};
      for (int mode = 0; mode < 2; ++mode) for (int sync = 0; sync < 2; ++sync) { TestyPatch q = t.tst;q.v[TvMode] = float(mode);q.v[TvSync] = float(sync);
        for (int pn = 0; pn < GranolaTestyPanels; ++pn) { int list[10];const int n = granolaTestyCells(q, pn, list);check(n >= 4 && n <= 8, "every panel: four to eight cells");for (int i = 0; i < n; ++i) every[list[i]] = true; } }
      check(std::all_of(every, every + TestyValues, [](bool x) { return x; }), "every value of the engine has its cell");
      g.tstPanel[0] = TpnArgument;g.tstCell[0][TpnArgument] = 2;t.tst.v[TvGainA] = .3f;e.action(Action::Right);
      check(t.tst.v[TvGainA] > .3f && g.shown == GranolaTestyShown, "RIGHT on A GAIN: up"); }
    { // another track fed through it, the other one's LEVEL at 0; with nothing fed, silence
      GranolaAudio a;a.activate(true);
      GranolaState st;auto &src = st.track[2];src.chown = true;chownRecipe(src.chw, 5);src.chwSeed = 1;src.playing = true;src.value[GLevel] = 0;src.reverb = src.delay = 0;
      auto &x = st.track[0];x.testy = true;x.tstSeed = 1;testyDefaults(x.tst);x.tst.v[TvArgument] = TaA;x.playing = true;x.reverb = x.delay = 0;x.tstA = TinTrack + 2;
      std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
      a.submit(st, samples);auto out = run(a, 4);
      const double r = rms(out, 44100 * 2);check(r > .005 && r < .6, "a track with its LEVEL at 0 heard through the TESTY track it feeds");
      bool fin = true;for (float v : out) fin &= std::isfinite(v);check(fin, "and every sample is a number");
      GranolaState shown;a.report(shown);check(shown.tst[0].serial > 0, "its voice reports what the screen draws");
      // two that feed each other, and a chain: they run
      st.track[1] = x;st.track[1].tstA = TinTrack + 0;st.track[0].tstA = TinTrack + 1;a.submit(st, samples);out = run(a, 2);
      fin = true;for (float v : out) fin &= std::isfinite(v) && std::fabs(v) < 16;check(fin, "two feeding each other: bounded");
      for (auto &k : st.track) k.playing = false;
      a.submit(st, samples);run(a, 24);check(rms(run(a, 1)) < 1e-4, "stopped, it rings out and falls silent"); }
    { const TestyPatch kept = t.tst;granolaStoreSnapshot(g, 4, nullptr);auto undo = granolaUndoTake(g, nullptr);
      t.tst.v[TvMix] = .11f;t.tstA = TinOff;t.testy = false;
      granolaRecallSnapshot(g, 4, nullptr);check(t.testy && t.tst == kept && t.tstA == fed, "a snapshot holds TESTY and its inputs");
      t.tst.v[TvMix] = .12f;t.tstA = TinOff;granolaUndoPut(g, undo.get(), false);check(t.tst == kept && t.tstA == fed, "undo too"); }
    { auto dir = std::filesystem::temp_directory_path() / (std::string("granola-testy-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
      std::string error;LifebloodSession net;check(saveGranola(g, net, dir.string(), 0, error), "a session with TESTY saves");
      GranolaState back;LifebloodSession nb;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");
      check(back.track[0].testy && back.track[0].tst == t.tst && back.track[0].tstA == fed && back.track[0].name == t.name, "the patch and its inputs come back");
      check(back.stored[4] && back.snapshots[4].track[0].testy && back.snapshots[4].track[0].tstA == fed, "and its snapshot's");
      std::filesystem::remove_all(dir); }
    { // its screens draw (GRANOLA_SCREENSHOTS: written there)
      Canvas c(1024, 768);AudioStats as;const char *dir = getenv("GRANOLA_SCREENSHOTS");
      g.tst[0].serial = 1;for (int i = 0; i < TestyScope; ++i) { g.tst[0].a[size_t(i)] = std::sin(i * .2f) * .7f;g.tst[0].b[size_t(i)] = i / 48 ? .6f : -.6f;g.tst[0].out[size_t(i)] = g.tst[0].a[size_t(i)] * g.tst[0].b[size_t(i)]; }
      t.playing = true;
      auto shot = [&](const char *name) { drawUI(c, e, as);if (dir) writePPM(c, std::string(dir) + "/" + name + ".ppm"); };
      e.page = Page::GranolaTrack;e.notice.clear();
      for (int k = 0; k < GranolaTestyPanels; ++k) { g.tstPanel[0] = uint8_t(k);shot((std::string("testy-") + granolaTestyPanelName(k)).c_str()); }
      g.tstPanel[0] = TpnArgument;g.tstCell[0][TpnArgument] = 0;funcEnter(e);shot("testy-popup");e.notice.clear();
      e.page = Page::GranolaSettings;g.setting = GsInputA;shot("testy-settings");e.page = Page::GranolaTrack;t.playing = false; }
  }
  // ---- CIRCUITS: the touch-plate circuits (tests/circuits_tests.cpp tests its engine; here, the track that plays it)
  {
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
    e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 8; ++i) e.action(Action::Right);
    check(t.circuits && !t.testy && t.crcSeed && t.crc.recipe >= 0 && circuitsAlone(t.crc.recipe) && t.name == granolaCircuitsName(t) && t.play() == PlayCircuits, "SOURCE: CIRCUITS, a touch that sounds by itself");
    e.action(Action::Right);check(!t.circuits && t.garden && t.crcSeed, "on to GARDEN: CIRCUITS kept for later");
    e.action(Action::Left);check(t.circuits && t.name == granolaCircuitsName(t), "and back to it, as it was");
    auto has = [&](int row) { std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);for (int i = 0; i < n; ++i) if (rows[size_t(i)] == row) return true;return false; };
    check(has(GsInputA) && has(GsInputB) && !has(GsTape) && !has(GsMode), "its settings: INPUT A and B; no sample row while neither reads one");
    { g.setting = GsInputA;check(!granolaCircuitsFed(t), "nothing fed");
      e.action(Action::Right);check(t.crcA == TinSample && has(GsTape) && granolaCircuitsFed(t) && circuitsLets(t.crc.recipe) && t.tstA == TinOff, "RIGHT: SAMPLE, its row, a touch that lets it through; TESTY's input apart");
      e.action(Action::Right);check(t.crcA == TinTrack + 1 && granolaCircuitsInputName(e, t.crcA, false) == "TRACK 2", "then TRACK 2: never itself");
      for (int i = 0; i < GranolaTestyInputs; ++i) { e.action(Action::Right);check(t.crcA != TinTrack, "TRACK 1 cannot feed itself"); }
      t.crcA = TinSample;e.action(Action::Enter);check(e.page == Page::GranolaPicker && g.setting == GsInputA, "ENTER on SAMPLE: the picker");e.page = Page::GranolaSettings;
      g.setting = GsInputB;check(granolaCircuitsInputName(e, t.crcB, true) == "AS A", "INPUT B: as A");
      e.action(Action::Left);check(t.crcB == TinTrack + GranolaTracks - 1, "LEFT: the last track");t.crcB = TinOff; }
    { g.setting = GsSample;const int f = circuitsFamilyOf(t.crc);e.action(Action::Right);
      check(circuitsFamilyOf(t.crc) == circuitsFamilyNext(f, 1, true) && e.notice == "RECIPE", "RECIPE: RIGHT the next family");
      const int f2 = circuitsFamilyOf(t.crc);e.action(Action::Enter);check(circuitsFamilyOf(t.crc) == f2, "ENTER: another of the same family"); }
    const uint8_t fed = t.crcA = TinTrack + 2;
    e.action(Action::TrackSettings);check(e.page == Page::GranolaTrack, "back to its track");
    for (int pn = 0; pn < GranolaCircuitsPanels; ++pn) { g.crcPanel[0] = uint8_t(pn);const int f = circuitsFamilyOf(t.crc);e.action(Action::RandomizeColumn);
      check(circuitsFamilyOf(t.crc) == f && t.crcA == fed, "X held: the panel anew, in its family, the inputs kept"); }
    { e.action(Action::ShiftDown);const CircuitsPatch was = t.crc;e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
      check(t.crc != was && circuitsLets(t.crc.recipe) && t.crcA == fed, "SHIFT + X held: a whole new touch, the inputs kept"); }
    { e.action(Action::Shift2Down);const CircuitsPatch was = t.crc;e.action(Action::RandomizeColumn);e.action(Action::Shift2Up);
      check(t.crc != was && circuitsFamilyOf(t.crc) == circuitsFamilyOf(was) && t.crcA == fed, "FUNC + X held: a variation in its family"); }
    { bool every[CircuitsValues] = {};
      for (int pn = 0; pn < GranolaCircuitsPanels; ++pn) { int list[10];const int n = granolaCircuitsCells(pn, list);check(n >= 5 && n <= 6, "every panel: five or six cells");for (int i = 0; i < n; ++i) every[list[i]] = true; }
      check(std::all_of(every, every + CircuitsValues, [](bool x) { return x; }), "every value of the engine has its cell");
      g.crcPanel[0] = CrnCircuit;g.crcCell[0][CrnCircuit] = 0;t.crc.v[CiGain1] = .3f;e.action(Action::Right);
      check(t.crc.v[CiGain1] > .3f && g.shown == GranolaCircuitsShown, "RIGHT on GAIN 1: up");
      g.crcPanel[0] = CrnFingers;g.crcCell[0][CrnFingers] = 2;t.crc.v[CiFinger + 2] = 0;e.action(Action::Left);check(t.crc.plate(2) == CircuitsGround, "LEFT from LIFTED: the GROUND");
      e.action(Action::Right);check(t.crc.plate(2) == -1, "and back off"); }
    { // another track fed through it, the other one's LEVEL at 0
      GranolaAudio a;a.activate(true);
      GranolaState st;auto &src = st.track[2];src.chown = true;chownRecipe(src.chw, 5);src.chwSeed = 1;src.playing = true;src.value[GLevel] = 0;src.reverb = src.delay = 0;
      auto &x = st.track[0];x.circuits = true;x.crcSeed = 1;circuitsDefaults(x.crc);x.playing = true;x.reverb = x.delay = 0;
      std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
      a.submit(st, samples);check(rms(run(a, 2), 44100) < 2e-3, "no finger, nothing fed: silence");
      x.crcA = TinTrack + 2;a.submit(st, samples);auto out = run(a, 4);
      const double r = rms(out, 44100 * 2);if (!(r > .005 && r < .6)) printf("  fed: %.4f\n", r);
      check(r > .005 && r < .6, "a track with its LEVEL at 0 heard through the CIRCUITS track it feeds");
      bool fin = true;for (float v : out) fin &= std::isfinite(v);check(fin, "and every sample is a number");
      GranolaState shown;a.report(shown);check(shown.crc[0].serial > 0, "its voice reports what the screen draws");
      st.track[1] = x;st.track[1].crcA = TinTrack + 0;st.track[0].crcA = TinTrack + 1;a.submit(st, samples);out = run(a, 2);
      fin = true;for (float v : out) fin &= std::isfinite(v) && std::fabs(v) < 16;check(fin, "two feeding each other: bounded");
      for (auto &k : st.track) k.playing = false;
      a.submit(st, samples);run(a, 24);check(rms(run(a, 1)) < 1e-4, "stopped, it rings out and falls silent"); }
    { const CircuitsPatch kept = t.crc;granolaStoreSnapshot(g, 4, nullptr);auto undo = granolaUndoTake(g, nullptr);
      t.crc.v[CiGain2] = .11f;t.crcA = TinOff;t.circuits = false;
      granolaRecallSnapshot(g, 4, nullptr);check(t.circuits && t.crc == kept && t.crcA == fed, "a snapshot holds CIRCUITS and its inputs");
      t.crc.v[CiGain2] = .12f;t.crcA = TinOff;granolaUndoPut(g, undo.get(), false);check(t.crc == kept && t.crcA == fed, "undo too"); }
    { auto dir = std::filesystem::temp_directory_path() / (std::string("granola-circuits-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
      std::string error;LifebloodSession net;check(saveGranola(g, net, dir.string(), 0, error), "a session with CIRCUITS saves");
      GranolaState back;LifebloodSession nb;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");
      check(back.track[0].circuits && back.track[0].crc == t.crc && back.track[0].crcA == fed && back.track[0].name == t.name, "the patch and its inputs come back");
      check(back.stored[4] && back.snapshots[4].track[0].circuits && back.snapshots[4].track[0].crcA == fed, "and its snapshot's");
      std::filesystem::remove_all(dir); }
    { Canvas c(1024, 768);AudioStats as;const char *dir = getenv("GRANOLA_SCREENSHOTS");
      circuitsDraw(t.crc, 0, 7, CircuitsMove, false);t.name = granolaCircuitsName(t);t.playing = true;
      g.crc[0].serial = 1;for (int i = 0; i < CircuitsFingers; ++i) g.crc[0].press[size_t(i)] = t.crc.plate(i) < 0 ? 0 : .3f + .12f * i;
      g.crc[0].level = {.5f, .1f, .8f, .3f};
      auto shot = [&](const char *name) { drawUI(c, e, as);if (dir) writePPM(c, std::string(dir) + "/" + name + ".ppm"); };
      e.page = Page::GranolaTrack;e.notice.clear();
      for (int k = 0; k < GranolaCircuitsPanels; ++k) { g.crcPanel[0] = uint8_t(k);shot((std::string("circuits-") + granolaCircuitsPanelName(k)).c_str()); }
      g.crcPanel[0] = CrnFingers;g.crcCell[0][CrnFingers] = 0;e.action(Action::Right);shot("circuits-popup");e.notice.clear();
      e.page = Page::GranolaSettings;g.setting = GsInputA;shot("circuits-settings");e.page = Page::GranolaTrack;t.playing = false; }
  }
  // ---- AUDREY: the Audrey II feedback drone (tests/audrey_tests.cpp tests its engine; here, the track that plays it)
  {
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
    e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 10; ++i) e.action(Action::Right);
    check(t.audrey && !t.garden && t.audSeed && t.aud.recipe >= 0 && t.name == granolaAudreyName(t) && t.play() == PlayAudrey, "SOURCE: AUDREY, a recipe drawn");
    e.action(Action::Right);check(!t.audrey && t.lyra && t.audSeed && e.notice == "SOURCE" && e.noticeDetail == "LYRA", "on to LYRA: AUDREY kept for later");
    e.action(Action::Left);check(t.audrey && t.name == granolaAudreyName(t), "and back to it, as it was");
    auto has = [&](int row) { std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);for (int i = 0; i < n; ++i) if (rows[size_t(i)] == row) return true;return false; };
    check(has(GsInputA) && !has(GsInputB) && !has(GsTape) && !has(GsMode), "its rows: INPUT, no INPUT B, no SAMPLE until it reads one");
    { g.setting = GsInputA;check(!granolaAudreyFed(t), "nothing fed");
      e.action(Action::Right);check(t.audIn == TinSample && has(GsTape) && granolaAudreyFed(t) && t.gdnIn == TinOff, "RIGHT: SAMPLE, its row; GARDEN's input apart");
      e.action(Action::Right);check(t.audIn == TinTrack + 1, "then TRACK 2: never itself"); }
    const uint8_t fed = t.audIn;
    { g.setting = GsSample;const int f = audreyFamilyOf(t.aud);e.action(Action::Right);
      check(audreyFamilyOf(t.aud) == audreyFamilyNext(f, 1) && e.notice == "RECIPE" && t.audIn == fed, "RECIPE: RIGHT the next family, INPUT kept");
      const int f2 = audreyFamilyOf(t.aud);e.action(Action::Enter);check(audreyFamilyOf(t.aud) == f2, "ENTER: another of the same family"); }
    e.page = Page::GranolaTrack;
    for (int pn = 0; pn < AudreyPanels; ++pn) { g.audPanel[0] = uint8_t(pn);const int f = audreyFamilyOf(t.aud);e.action(Action::RandomizeColumn);
      check(audreyFamilyOf(t.aud) == f && t.audIn == fed, "X held: the panel anew, in its family, INPUT kept"); }
    { e.action(Action::ShiftDown);const AudreyPatch was = t.aud;e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
      check(t.aud != was && t.audIn == fed, "SHIFT + X held: a whole new drone, INPUT kept"); }
    { e.action(Action::Shift2Down);const AudreyPatch was = t.aud;e.action(Action::RandomizeColumn);e.action(Action::Shift2Up);
      check(t.aud != was && audreyFamilyOf(t.aud) == audreyFamilyOf(was) && t.audIn == fed, "FUNC + X held: a variation in its family"); }
    { bool every[AudreyValues] = {};
      for (int pn = 0; pn < AudreyPanels; ++pn) { int list[8];const int n = audreyPanelCells(pn, list);check(n >= 2 && n <= 6, "every panel: two to six cells");for (int i = 0; i < n; ++i) every[list[i]] = true; }
      check(std::all_of(every, every + AudreyValues, [](bool x) { return x; }), "every knob of the engine has its cell");
      g.audPanel[0] = ApLoop;g.audCell[0][ApLoop] = 0;t.aud.v[AvFeedback] = .5f;e.action(Action::Right);
      check(std::fabs(t.aud.v[AvFeedback] - .51f) < 1e-4f && g.shown == GranolaAudreyShown, "RIGHT on FEEDBACK: up, its popup");
      g.audPanel[0] = ApDelay;g.audCell[0][ApDelay] = 3;const int half = t.aud.choice(AvHalf);funcEnter(e);
      check(t.aud.choice(AvHalf) == 1 - half, "FUNC + ENTER on !!: flipped");
      g.audPanel[0] = ApLoop;g.audCell[0][ApLoop] = 0;e.action(Action::Down);check(g.audCell[0][ApLoop] == 1, "DOWN: the next control");e.action(Action::Up);check(g.audCell[0][ApLoop] == 0, "UP: back");
      const int oct = t.octave;e.action(Action::ShiftDown);e.action(Action::Right);check(g.audPanel[0] == ApReverb, "SHIFT + RIGHT: the section at the right");
      e.action(Action::Right);e.action(Action::Up);check(g.audPanel[0] == ApOut, "then DELAY, and OUT above it");e.action(Action::ShiftUp);check(t.octave == oct, "the OCTAVE left alone");
      g.audPanel[0] = ApLoop;t.aud.v[AvFeedback] = .2f;for (int i = 0; i < 12; ++i) e.action(Action::Right);check(t.aud.v[AvFeedback] > .33f, "held, it turns faster"); }
    { int dest = 0;for (int v = 0; v < AudreyValues; ++v) dest += granolaAudreyDestOfValue(v) >= 0;check(dest == AudreyMacros, "the macros move nine knobs");
      check(granolaDestName(GdPosition, PlayAudrey) == std::string(audreyMacroName(0)), "the MOD MATRIX names AUDREY's macros"); }
    { // AUDREY plays, another track fed through it, and it stops ringing
      GranolaAudio a;a.activate(true);
      GranolaState st;auto &x = st.track[0];x.audrey = true;x.audSeed = 1;audreyRecipe(x.aud, 5);x.playing = true;x.reverb = x.delay = 0;
      std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
      a.submit(st, samples);auto out = run(a, 4);
      const double r = rms(out, 44100 * 2);if (!(r > .02 && r < .5)) printf("  audrey: %.4f\n", r);
      check(r > .02 && r < .5, "an AUDREY track sounds");
      bool fin = true;for (float v : out) fin &= std::isfinite(v);check(fin, "and every sample is a number");
      GranolaState shown;a.report(shown);check(shown.audView[0].serial > 0, "its voice reports what the screen draws");
      st.track[1] = x;st.track[1].audIn = TinTrack + 0;st.track[0].audIn = TinTrack + 1;a.submit(st, samples);out = run(a, 2);
      fin = true;for (float v : out) fin &= std::isfinite(v) && std::fabs(v) < 16;check(fin, "two feeding each other: bounded");
      for (auto &k : st.track) k.playing = false;
      a.submit(st, samples);run(a, 40);check(rms(run(a, 1)) < 1e-4, "stopped, it rings out and falls silent"); }
    { const AudreyPatch kept = t.aud;granolaStoreSnapshot(g, 4, nullptr);auto undo = granolaUndoTake(g, nullptr);
      t.aud.v[AvBody] = .11f;t.audIn = TinOff;t.audrey = false;
      granolaRecallSnapshot(g, 4, nullptr);check(t.audrey && t.aud == kept && t.audIn == fed, "a snapshot holds AUDREY and its INPUT");
      t.aud.v[AvBody] = .12f;t.audIn = TinOff;granolaUndoPut(g, undo.get(), false);check(t.aud == kept && t.audIn == fed, "undo too"); }
    { auto dir = std::filesystem::temp_directory_path() / (std::string("granola-audrey-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
      std::string error;LifebloodSession net;check(saveGranola(g, net, dir.string(), 0, error), "a session with AUDREY saves");
      GranolaState back;LifebloodSession nb;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");
      check(back.track[0].audrey && back.track[0].aud == t.aud && back.track[0].audIn == fed && back.track[0].name == t.name, "the patch and its INPUT come back");
      check(back.stored[4] && back.snapshots[4].track[0].audrey && back.snapshots[4].track[0].audIn == fed, "and its snapshot's");
      std::filesystem::remove_all(dir); }
    { // the Brick Pro's left stick, SHIFT held: FREQUENCY and FEEDBACK bent; its click the !! switch
      e.page = Page::GranolaTrack;e.action(Action::ShiftDown);
      check(e.granolaSticksHere(), "SHIFT on an AUDREY track: the left stick bends it");
      e.granolaSticks({.6f, -.4f, 0, 0}, .02);check(g.audStick[0].on && g.audStick[0].x > .5f && g.audStick[0].y > .3f, "it lies where the stick is (up: up)");
      const int half = t.aud.choice(AvHalf);e.granolaStickClick(0);check(t.aud.choice(AvHalf) == 1 - half && e.notice == "!!", "the click: the !! switch");
      e.action(Action::ShiftUp);e.granolaSticks({.6f, -.4f, 0, 0}, .02);check(!g.audStick[0].on && g.audStick[0].x == 0, "SHIFT let go: it springs back"); }
    { Canvas c(1024, 768);AudioStats as;const char *dir = getenv("GRANOLA_SCREENSHOTS");
      audreyRecipe(t.aud, 23);t.name = granolaAudreyName(t);t.playing = true;
      g.audView[0].serial = 1;g.audView[0].knob = t.aud.v;g.audView[0].loop = .7f;g.audView[0].echo = .4f;g.audView[0].out = .6f;
      auto shot = [&](const char *name) { drawUI(c, e, as);if (dir) writePPM(c, std::string(dir) + "/" + name + ".ppm"); };
      e.page = Page::GranolaTrack;e.notice.clear();
      for (int k = 0; k < AudreyPanels; ++k) { g.audPanel[0] = uint8_t(k);g.audCell[0][size_t(k)] = 0;shot((std::string("audrey-") + audreyPanelName(k)).c_str()); }
      g.audPanel[0] = ApLoop;g.audCell[0][ApLoop] = 0;e.action(Action::Right);shot("audrey-popup");e.notice.clear();
      e.page = Page::GranolaSettings;g.setting = GsInputA;shot("audrey-settings");e.page = Page::GranolaTrack;t.playing = false; }
  }
  // ---- LYRA: the LYRA-8 (tests/lyra_tests.cpp tests its engine; here, the track that plays it)
  {
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
    e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 11; ++i) e.action(Action::Right);
    check(t.lyra && !t.audrey && t.lyrSeed && t.lyr.recipe >= 0 && t.name == granolaLyraName(t) && t.play() == PlayLyra, "SOURCE: LYRA, a recipe drawn");
    e.action(Action::Right);check(!t.lyra && !t.audrey && t.humus && t.lyrSeed && e.notice == "SOURCE" && e.noticeDetail == "HUMUS", "on to HUMUS: LYRA kept for later");
    e.action(Action::Left);check(t.lyra && !t.humus && t.name == granolaLyraName(t), "and back to it, as it was");
    e.action(Action::Left);check(!t.lyra && t.audrey, "LEFT: AUDREY before it");e.action(Action::Right);check(t.lyra, "RIGHT: LYRA again");
    auto has = [&](int row) { std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);for (int i = 0; i < n; ++i) if (rows[size_t(i)] == row) return true;return false; };
    check(has(GsInputA) && !has(GsInputB) && !has(GsTape) && !has(GsMode), "its rows: INPUT, no INPUT B, no SAMPLE until it reads one");
    { g.setting = GsInputA;check(!granolaLyraFed(t), "nothing fed");
      e.action(Action::Right);check(t.lyrIn == TinSample && has(GsTape) && granolaLyraFed(t) && t.audIn == TinOff, "RIGHT: SAMPLE, its row; AUDREY's input apart");
      e.action(Action::Right);check(t.lyrIn == TinTrack + 1, "then TRACK 2: never itself"); }
    const uint8_t fed = t.lyrIn;
    { g.setting = GsSample;const int f = lyraFamilyOf(t.lyr);e.action(Action::Right);
      check(lyraFamilyOf(t.lyr) == lyraFamilyNext(f, 1) && e.notice == "RECIPE" && t.lyrIn == fed, "RECIPE: RIGHT the next family, INPUT kept");
      const int f2 = lyraFamilyOf(t.lyr);e.action(Action::Enter);check(lyraFamilyOf(t.lyr) == f2, "ENTER: another of the same family"); }
    e.page = Page::GranolaTrack;
    for (int pn = 0; pn < LyraPanels; ++pn) { g.lyrPanel[0] = uint8_t(pn);const int f = lyraFamilyOf(t.lyr);e.action(Action::RandomizeColumn);
      check(lyraFamilyOf(t.lyr) == f && t.lyrIn == fed, "X held: the panel anew, in its family, INPUT kept"); }
    { e.action(Action::ShiftDown);const LyraPatch was = t.lyr;e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
      check(t.lyr != was && t.lyrIn == fed, "SHIFT + X held: a whole new patch, INPUT kept"); }
    { e.action(Action::Shift2Down);const LyraPatch was = t.lyr;e.action(Action::RandomizeColumn);e.action(Action::Shift2Up);
      check(t.lyr != was && lyraFamilyOf(t.lyr) == lyraFamilyOf(was) && t.lyrIn == fed, "FUNC + X held: a variation in its family"); }
    { bool every[LyraValues] = {};
      for (int pn = 0; pn < LyraPanels; ++pn) { int list[LyraMaxCells];const int n = lyraPanelCells(pn, list);check(n >= 2 && n <= LyraMaxCells, "every panel: two to eight cells");for (int i = 0; i < n; ++i) every[list[i]] = true; }
      check(std::all_of(every, every + LyraValues, [](bool x) { return x; }), "every knob, switch and hand of the engine has its cell");
      g.lyrPanel[0] = LyDelay;g.lyrCell[0][LyDelay] = 0;t.lyr.v[LvTime1] = .5f;e.action(Action::Right);
      check(t.lyr.v[LvTime1] > .5f && g.shown == GranolaLyraShown, "RIGHT on TIME 1: up, its popup");
      g.lyrPanel[0] = LyLfo;g.lyrCell[0][LyLfo] = 2;const int andOr = t.lyr.choice(LvAndOr);funcEnter(e);
      check(t.lyr.choice(LvAndOr) == 1 - andOr, "FUNC + ENTER on AND/OR: flipped"); }
    { int dest = 0;for (int v = 0; v < LyraValues; ++v) dest += granolaLyraDestOfValue(v) >= 0;check(dest >= LyraMacros, "the macros reach the panel");
      check(granolaDestName(GdPosition, PlayLyra) == std::string(lyraMacroName(0)), "the MOD MATRIX names LYRA's macros"); }
    { // LYRA plays, another track fed through it, and it stops ringing
      GranolaAudio a;a.activate(true);
      GranolaState st;auto &x = st.track[0];x.lyra = true;x.lyrSeed = 1;lyraRecipe(x.lyr, 5);x.playing = true;x.reverb = x.delay = 0;
      std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
      a.submit(st, samples);auto out = run(a, 4);
      const double r = rms(out, 44100 * 2);if (!(r > .02 && r < .5)) printf("  lyra: %.4f\n", r);
      check(r > .02 && r < .5, "a LYRA track sounds");
      bool fin = true;for (float v : out) fin &= std::isfinite(v);check(fin, "and every sample is a number");
      GranolaState shown;a.report(shown);check(shown.lyrView[0].serial > 0, "its voice reports what the screen draws");
      st.track[1] = x;st.track[1].lyrIn = TinTrack + 0;st.track[0].lyrIn = TinTrack + 1;a.submit(st, samples);out = run(a, 2);
      fin = true;for (float v : out) fin &= std::isfinite(v) && std::fabs(v) < 16;check(fin, "two feeding each other: bounded");
      for (auto &k : st.track) k.playing = false;
      a.submit(st, samples);run(a, 60);check(rms(run(a, 1)) < 3e-3, "stopped, it rings out and falls to its noise"); }
    { const LyraPatch kept = t.lyr;granolaStoreSnapshot(g, 4, nullptr);auto undo = granolaUndoTake(g, nullptr);
      t.lyr.v[LvFeedback] = .11f;t.lyrIn = TinOff;t.lyra = false;
      granolaRecallSnapshot(g, 4, nullptr);check(t.lyra && t.lyr == kept && t.lyrIn == fed, "a snapshot holds LYRA and its INPUT");
      t.lyr.v[LvFeedback] = .12f;t.lyrIn = TinOff;granolaUndoPut(g, undo.get(), false);check(t.lyr == kept && t.lyrIn == fed, "undo too"); }
    { auto dir = std::filesystem::temp_directory_path() / (std::string("granola-lyra-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
      std::string error;LifebloodSession net;check(saveGranola(g, net, dir.string(), 0, error), "a session with LYRA saves");
      GranolaState back;LifebloodSession nb;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");
      check(back.track[0].lyra && back.track[0].lyr == t.lyr && back.track[0].lyrIn == fed && back.track[0].name == t.name, "the patch and its INPUT come back");
      check(back.stored[4] && back.snapshots[4].track[0].lyra && back.snapshots[4].track[0].lyrIn == fed, "and its snapshot's");
      std::filesystem::remove_all(dir); }
    { // the Brick Pro's left stick, SHIFT held: a finger on the plates; its click latches the finger, the next lifts it
      e.page = Page::GranolaTrack;e.action(Action::ShiftDown);
      check(e.granolaSticksHere(), "SHIFT on a LYRA track: the left stick is a finger");
      e.granolaSticks({.6f, -.4f, 0, 0}, .02);check(g.lyrStick[0].on && g.lyrStick[0].x > .5f && g.lyrStick[0].y > .3f, "it lies where the stick is (up: pressing)");
      e.granolaStickClick(0);check(g.lyrStick[0].latches == 1 && e.notice == "LATCH" && e.noticeDetail == "HELD", "the click: latched");
      e.granolaStickClick(0);check(g.lyrStick[0].latches == 2 && e.noticeDetail == "LIFTED", "again: lifted");
      e.action(Action::ShiftUp);e.granolaSticks({.6f, -.4f, 0, 0}, .02);check(!g.lyrStick[0].on && g.lyrStick[0].x == 0, "SHIFT let go: the finger lifts"); }
    { Canvas c(1024, 768);AudioStats as;const char *dir = getenv("GRANOLA_SCREENSHOTS");
      lyraRecipe(t.lyr, 23);t.name = granolaLyraName(t);t.playing = true;
      auto &v = g.lyrView[0];v.serial = 1;v.knob = t.lyr.v;v.lfo = 1;v.out = .6f;v.delay = .4f;
      for (int k = 0; k < LyraVoices; ++k) { v.env[size_t(k)] = k < 3 ? .9f - .3f * float(k) : 0.f;v.skin[size_t(k)] = k < 3 ? .8f - .25f * float(k) : 0.f; }
      v.at = {1, -1, 6};v.skin[6] = .7f;v.env[6] = .5f;
      auto shot = [&](const char *name) { drawUI(c, e, as);if (dir) writePPM(c, std::string(dir) + "/" + name + ".ppm"); };
      e.page = Page::GranolaTrack;e.notice.clear();
      for (int k = 0; k < LyraPanels; ++k) { g.lyrPanel[0] = uint8_t(k);g.lyrCell[0][size_t(k)] = 0;shot((std::string("lyra-") + lyraPanelName(k)).c_str()); }
      g.lyrPanel[0] = LyDelay;g.lyrCell[0][LyDelay] = 0;e.action(Action::Right);shot("lyra-popup");e.notice.clear();
      e.page = Page::GranolaSettings;g.setting = GsInputA;shot("lyra-settings");e.page = Page::GranolaTrack;t.playing = false; }
  }
  // ---- HUMUS: the two loopers (tests/humus_tests.cpp tests its engine; here, the track that plays it)
  {
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
    e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 12; ++i) e.action(Action::Right);
    check(t.humus && !t.lyra && t.humSeed && t.hum.recipe >= 0 && t.name == granolaHumusName(t) && t.play() == PlayHumus, "SOURCE: HUMUS, a recipe drawn");
    e.action(Action::Right);check(!t.humus && !t.lyra && !t.synth && t.humSeed && e.notice == "SOURCE" && e.noticeDetail == "KNOSSOS" && t.knossos, "on to KNOSSOS: HUMUS kept for later");
    e.action(Action::Left);check(t.humus && t.name == granolaHumusName(t), "and back to it, as it was");
    e.action(Action::Left);check(!t.humus && t.lyra, "LEFT: LYRA before it");e.action(Action::Right);check(t.humus, "RIGHT: HUMUS again");
    auto has = [&](int row) { std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);for (int i = 0; i < n; ++i) if (rows[size_t(i)] == row) return true;return false; };
    check(has(GsInputA) && has(GsInputB) && has(GsTape) && has(GsTape2) && !has(GsMode), "its rows: two INPUTs, two SAMPLEs");
    { g.setting = GsInputA;check(!granolaHumusFed(t), "nothing fed");
      e.action(Action::Right);check(t.humA == TinTrack + 1, "INPUT 1, RIGHT: TRACK 2, never itself nor the SAMPLE");
      g.setting = GsInputB;check(granolaHumusInputName(e, t.humB, true) == "AS INPUT 1", "INPUT 2: as INPUT 1");
      e.action(Action::Right);e.action(Action::Right);check(t.humB == TinTrack + 2, "then a track of its own"); }
    const uint8_t fedA = t.humA, fedB = t.humB;
    { g.setting = GsTape2;e.action(Action::Right);check(e.page == Page::GranolaPicker && g.pickSecond, "SAMPLE 2: the picker, for the second looper");
      e.page = Page::GranolaSettings;t.path2 = "/x/two.wav";e.action(Action::Left);check(t.path2.empty() && e.noticeDetail == "NONE", "LEFT: none"); }
    { g.setting = GsSample;const int f = humusFamilyOf(t.hum);e.action(Action::Right);
      check(humusFamilyOf(t.hum) == humusFamilyNext(f, 1) && e.notice == "RECIPE" && t.humA == fedA && t.humB == fedB, "RECIPE: RIGHT the next family, INPUTs kept");
      const int f2 = humusFamilyOf(t.hum);e.action(Action::Enter);check(humusFamilyOf(t.hum) == f2, "ENTER: another of the same family"); }
    e.page = Page::GranolaTrack;
    for (int pn = 0; pn < HumusPanels; ++pn) { g.humPanel[0] = uint8_t(pn);const int f = humusFamilyOf(t.hum);e.action(Action::RandomizeColumn);
      check(humusFamilyOf(t.hum) == f && t.humA == fedA, "X held: the panel anew, in its family, INPUT kept"); }
    { e.action(Action::ShiftDown);const HumusPatch was = t.hum;e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
      check(t.hum != was && t.humA == fedA, "SHIFT + X held: a whole new patch, INPUT kept"); }
    { e.action(Action::Shift2Down);const HumusPatch was = t.hum;e.action(Action::RandomizeColumn);e.action(Action::Shift2Up);
      check(t.hum != was && humusFamilyOf(t.hum) == humusFamilyOf(was) && t.humA == fedA, "FUNC + X held: a variation in its family"); }
    { // the footswitches: ENTER the panel's looper's LOOP, SHIFT + ENTER its STOP, SHIFT + FUNC + ENTER its CLEAR; never undone
      g.humPanel[0] = KpLooper2;auto undo = granolaUndoTake(g, nullptr);
      e.action(Action::Enter);check(g.humFeet[0].loop[1] == 1 && g.humFeet[0].loop[0] == 0 && e.notice == "LOOPER 2" && e.noticeDetail == "RECORD", "ENTER: looper 2 records");
      e.action(Action::ShiftDown);e.action(Action::Enter);e.action(Action::ShiftUp);check(g.humFeet[0].stop[1] == 1 && e.noticeDetail == "STOP", "SHIFT + ENTER: STOP");
      funcEnter(e);check(g.humFeet[0].clear[1] == 0 && t.locks.size() == 1, "FUNC + ENTER: a lock");funcEnter(e);
      e.action(Action::ShiftDown);e.action(Action::Shift2Down);e.action(Action::Enter);e.action(Action::Shift2Up);e.action(Action::ShiftUp);check(g.humFeet[0].clear[1] == 1 && t.locks.empty() && e.noticeDetail == "CLEAR", "SHIFT + FUNC + ENTER: CLEAR");
      granolaUndoPut(g, undo.get(), false);check(g.humFeet[0].loop[1] == 1 && g.humFeet[0].clear[1] == 1, "undo leaves the presses"); }
    { g.humPanel[0] = KpLooper1;g.humCell[0][KpLooper1] = 0;int list[HumusMaxCells];humusPanelCells(KpLooper1, list);
      const float was = t.hum.v[size_t(list[0])];e.action(Action::Left);check(t.hum.v[size_t(list[0])] != was || was == 0, "LEFT on the cell: down");
      check(g.shown == GranolaHumusShown, "its popup"); }
    { int dest = 0;for (int v = 0; v < HumusValues; ++v) dest += granolaHumusDestOfValue(v) >= 0;check(dest >= HumusMacros, "the macros reach the panel");
      check(granolaDestName(GdPosition, PlayHumus) == std::string(humusMacroName(0)), "the MOD MATRIX names HUMUS's macros"); }
    { // HUMUS records another track, plays its loop with that track gone, and stops
      GranolaAudio a;a.activate(true);
      GranolaState st;auto &x = st.track[0];x.humus = true;x.humSeed = 1;humusDefaults(x.hum);x.hum.v[KvWait] = 0;x.humA = TinTrack + 1;x.playing = true;x.reverb = x.delay = 0;
      auto &y = st.track[1];y.lyra = true;y.lyrSeed = 1;lyraRecipe(y.lyr, 5);y.playing = true;y.reverb = y.delay = 0;
      std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
      a.submit(st, samples);run(a, .5);
      st.humFeet[0].loop[0]++;a.submit(st, samples);run(a, 2);
      st.humFeet[0].loop[0]++;a.submit(st, samples);run(a, .1);
      GranolaState shown;a.report(shown);check(shown.humView[0].looper[0].state == KsPlaying && shown.humView[0].looper[0].seconds > 1.8f, "LOOP, LOOP: two seconds of TRACK 2 looped");
      y.playing = false;a.submit(st, samples);run(a, 3);auto out = run(a, 2);
      const double r = rms(out);if (!(r > .01 && r < .5)) printf("  humus: %.4f\n", r);
      check(r > .01 && r < .5, "TRACK 2 stopped, the loop plays on");
      bool fin = true;for (float v : out) fin &= std::isfinite(v);check(fin, "and every sample is a number");
      st.humFeet[0].clear[0]++;a.submit(st, samples);run(a, .2);a.report(shown);check(shown.humView[0].looper[0].state == KsEmpty && shown.humView[0].looper[0].level < 1e-3f, "CLEAR: the loop gone");
      x.humus = false;a.submit(st, samples);run(a, .2); }
    { const HumusPatch kept = t.hum;t.path2 = "/x/two.wav";granolaStoreSnapshot(g, 4, nullptr);auto undo = granolaUndoTake(g, nullptr);
      t.hum.v[KvSpread] = 1 - t.hum.v[KvSpread];t.humA = TinOff;t.path2.clear();t.humus = false;
      granolaRecallSnapshot(g, 4, nullptr);check(t.humus && t.hum == kept && t.humA == fedA && t.humB == fedB && t.path2 == "/x/two.wav", "a snapshot holds HUMUS, its INPUTs and its SAMPLE 2");
      t.hum.v[KvSpread] = 1 - t.hum.v[KvSpread];t.humA = TinOff;granolaUndoPut(g, undo.get(), false);check(t.hum == kept && t.humA == fedA, "undo too"); }
    { auto dir = std::filesystem::temp_directory_path() / (std::string("granola-humus-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
      std::string error;LifebloodSession net;check(saveGranola(g, net, dir.string(), 0, error), "a session with HUMUS saves");
      GranolaState back;LifebloodSession nb;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");
      check(back.track[0].humus && back.track[0].hum == t.hum && back.track[0].humA == fedA && back.track[0].humB == fedB && back.track[0].path2 == t.path2 && back.track[0].name == t.name, "the patch, its INPUTs and SAMPLE 2 come back");
      check(back.stored[4] && back.snapshots[4].track[0].humus && back.snapshots[4].track[0].humA == fedA && back.snapshots[4].track[0].path2 == t.path2, "and its snapshot's");
      std::filesystem::remove_all(dir);t.path2.clear(); }
    { Canvas c(1024, 768);AudioStats as;const char *dir = getenv("GRANOLA_SCREENSHOTS");
      humusRecipe(t.hum, 9);t.name = granolaHumusName(t);t.playing = true;
      auto &v = g.humView[0];v.serial = 1;v.knob = t.hum.v;
      v.looper[0].state = KsPlaying;v.looper[0].seconds = 4.2f;v.looper[0].at = .3f;v.looper[0].start = .1f;v.looper[0].slice = .5f;v.looper[0].level = .6f;v.looper[0].fx = true;
      v.looper[1].state = KsRecording;v.looper[1].seconds = 1.5f;v.looper[1].level = .4f;
      for (int k = 0; k < HumusPeaks; ++k) { v.looper[0].peaks[size_t(k)] = .3f + .5f * float(std::fabs(std::sin(k * .21)));v.looper[1].peaks[size_t(k)] = k < 40 ? .5f : 0.f; }
      auto shot = [&](const char *name) { drawUI(c, e, as);if (dir) writePPM(c, std::string(dir) + "/" + name + ".ppm"); };
      e.page = Page::GranolaTrack;e.notice.clear();
      for (int k = 0; k < HumusPanels; ++k) { g.humPanel[0] = uint8_t(k);g.humCell[0][size_t(k)] = 0;shot((std::string("humus-") + humusPanelName(k)).c_str()); }
      g.humPanel[0] = KpLooper1;g.humCell[0][KpLooper1] = 0;e.action(Action::Right);shot("humus-popup");e.notice.clear();
      e.page = Page::GranolaSettings;g.setting = GsInputA;shot("humus-settings");e.page = Page::GranolaTrack;t.playing = false; }
  }
  // ---- METALBOX: a SOURCE of its own played as the SYNTH is (tests/metalbox_tests.cpp tests its engine)
  {
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
    e.action(Action::TrackSettings);g.setting = GsSource;
    e.action(Action::Right);check(t.synth && !t.metalbox(), "(the SYNTH first)");const GranolaSynth synth = t.syn;e.action(Action::Left);
    e.action(Action::Left);check(t.thrifty && !t.synth, "(THRIFTY first)");e.action(Action::Left);check(t.luna && !t.synth, "(then LUNA)");e.action(Action::Left);check(t.corpus() && e.noticeDetail == "CORPUS", "(CORPUS between LUNA and it)");const uint64_t serial = t.synthSerial;e.action(Action::Left);
    check(t.metalbox() && t.synth && t.syn.seed && t.syn.lineSeed && t.synthSerial != serial && e.notice == "SOURCE" && e.noticeDetail == "METALBOX" && t.name == granolaSynthRecipeName(t.syn), "SOURCE: METALBOX, a recipe and a line drawn");
    const GranolaSynth kept = t.syn;
    e.action(Action::Left);check(t.knossos && !t.synth && !t.metalbox(), "LEFT: KNOSSOS before it");e.action(Action::Right);check(t.metalbox() && t.syn == kept, "and back to it, as it was");
    e.action(Action::Right);check(t.corpus(), "RIGHT: CORPUS");e.action(Action::Right);check(t.luna, "RIGHT: LUNA");e.action(Action::Right);check(t.thrifty, "RIGHT: THRIFTY");e.action(Action::Right);check(!t.synth && e.noticeDetail == "SAMPLE", "RIGHT: SAMPLE");e.action(Action::Right);check(t.synth && !t.metalbox() && t.syn == synth, "then the SYNTH, its own patch untouched");
    for (int m = 0; m < 5; ++m) e.action(Action::Left);check(t.metalbox() && t.syn == kept, "METALBOX again");
    auto has = [&](int row) { std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);for (int i = 0; i < n; ++i) if (rows[size_t(i)] == row) return true;return false; };
    check(has(GsSample) && has(GsMode) && has(GsTune) && !has(GsEngine), "its rows: RECIPE and MODE, no ENGINE");
    g.setting = GsSample;const int recipe = t.syn.recipe;e.action(Action::Right);check(t.metalbox() && t.syn.recipe == (recipe + 1) % granolaSynthRecipes(GeMetalbox) && e.notice == "RECIPE", "RECIPE steps through its own");
    { const auto was = t.syn;e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);check(t.metalbox() && t.syn.seed != was.seed && e.notice == "METALBOX" && e.noticeDetail == t.name, "SHIFT + X held: a new recipe and line"); }
    { const auto was = t.syn;e.action(Action::Shift2Down);e.action(Action::RandomizeColumn);e.action(Action::Shift2Up);check(t.metalbox() && t.syn != was && t.syn.recipe == was.recipe && e.noticeDetail == "VARIATION", "FUNC + X held: a variation in the recipe"); }
    t.syn.more = {11, 22, 33, 44, 55};   // (its values past the SYNTH's: saved, and in snapshots, with the rest)
    g.setting = GsMode;e.action(Action::Right);check(t.bouncing() && t.metalbox(), "MODE: BALLSY");e.action(Action::Right);check(t.fleeing() && t.metalbox(), "FUGITIVE");e.action(Action::Right);check(t.laying() && t.metalbox(), "BRICKLAYER");e.action(Action::Right);check(!t.ballsy && !t.fugitive && !t.bricks, "and GRAINS");
    const GranolaSynth now = t.syn;granolaStoreSnapshot(g, 3, nullptr);
    g.setting = GsSource;for (int m = 0; m < 5; ++m) e.action(Action::Right);check(!t.metalbox() && t.synth && t.aside(1) && *t.aside(1) == now, "(the SYNTH, METALBOX aside)");
    granolaRecallSnapshot(g, 3, nullptr);check(t.metalbox() && t.syn == now && t.aside(0) && *t.aside(0) == synth, "a snapshot holds METALBOX, and the SYNTH waiting behind it");
    auto dir = std::filesystem::temp_directory_path() / (std::string("granola-metalbox-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
    std::string error;LifebloodSession net;check(saveGranola(g, net, dir.string(), 0, error), "a session with METALBOX saves");
    GranolaState back;LifebloodSession nb;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");
    const auto &b = back.track[0];check(b.metalbox() && b.syn == now && b.aside(0) && *b.aside(0) == synth && b.name == t.name, "both patches come back");
    check(back.stored[3] && back.snapshots[3].track[0].metalbox() && back.snapshots[3].track[0].syn == now && back.snapshots[3].track[0].aside(0) && *back.snapshots[3].track[0].aside(0) == synth, "and its snapshot's");
    std::filesystem::remove_all(dir);
    // Rendered for the grains: the loop's length, its steps, a healthy level, the same twice.
    std::vector<GranolaNote> steps;int ticks = 0;float level = 0;const auto s = granolaRenderSynth(now, 9, 2, steps, ticks, &level);
    float peak = 0;for (float p : s->peaks) peak = std::max(peak, p);
    check(!steps.empty() && level > 0 && peak > .5f && peak < .95f && s->name == granolaSynthRecipeName(now), "its line rendered, named for the recipe");
  }
  // ---- KNOSSOS: the Labyrinth (tests/knossos_tests.cpp tests its engine; here, the track that plays it)
  {
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
    e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 13; ++i) e.action(Action::Right);
    check(t.knossos && !t.humus && t.knoSeed && t.kno.recipe >= 0 && t.name == granolaKnossosName(t) && t.play() == PlayKnossos && !t.mangling(), "SOURCE: KNOSSOS, a recipe drawn");
    e.action(Action::Right);check(!t.knossos && !t.humus && t.metalbox() && e.noticeDetail == "METALBOX" && t.knoSeed, "on to METALBOX: KNOSSOS kept for later");
    e.action(Action::Left);check(t.knossos && t.name == granolaKnossosName(t), "and back to it, as it was");
    auto has = [&](int row) { std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);for (int i = 0; i < n; ++i) if (rows[size_t(i)] == row) return true;return false; };
    check(has(GsSample) && has(GsTune) && has(GsFine) && !has(GsInputA) && !has(GsTape) && !has(GsMode), "its rows: RECIPE and TUNE, no INPUT, no SAMPLE");
    { g.setting = GsSample;const int f = knossosFamilyOf(t.kno);e.action(Action::Right);check(knossosFamilyOf(t.kno) == knossosFamilyNext(f, 1) && e.notice == "RECIPE", "RECIPE: RIGHT the next family");
      const int f2 = knossosFamilyOf(t.kno);e.action(Action::Enter);check(knossosFamilyOf(t.kno) == f2, "ENTER: another of the same family"); }
    e.page = Page::GranolaTrack;
    const float sends[2] = {t.delay, t.reverb};
    for (int pn = 0; pn < KnossosPanels; ++pn) { g.knoPanel[0] = uint8_t(pn);const int f = knossosFamilyOf(t.kno);e.action(Action::RandomizeColumn);check(knossosFamilyOf(t.kno) == f, "X held: the panel anew, in its recipe"); }
    { const KnossosPatch was = t.kno;e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);check(t.kno != was && e.notice == "KNOSSOS", "SHIFT + X held: a new patch");
      const KnossosPatch then = t.kno;e.action(Action::Shift2Down);e.action(Action::RandomizeColumn);e.action(Action::Shift2Up);check(t.kno != then && knossosFamilyOf(t.kno) == knossosFamilyOf(then), "FUNC + X held: a variation in its recipe");
      check(t.delay == sends[0] && t.reverb == sends[1], "no draw touches the sends"); }
    { // BITS: the cross walks the lights, ENTER flips; the buttons
      g.knoPanel[0] = KpBits;g.knoCell[0][KpBits] = 0;e.action(Action::Right);e.action(Action::Right);e.action(Action::Down);check(g.knoCell[0][KpBits] == 10, "BITS: RIGHT twice and DOWN, SEQ2's third light");
      const bool was = t.kno.seq.on(1, 2);const uint32_t st = t.kno.stamp;e.action(Action::Enter);check(t.kno.seq.on(1, 2) != was && t.kno.stamp != st, "ENTER flips it");
      g.knoPanel[0] = KpButtons;auto cell = [&](int c) { int list[16];const int n = knossosPanelCells(KpButtons, list);for (int i = 0; i < n; ++i) if (list[i] == c) g.knoCell[0][KpButtons] = uint8_t(i); };
      cell(KnossosCellButton + KbBuffer);e.action(Action::ShiftDown);e.action(Action::Enter);e.action(Action::ShiftUp);check(t.kno.buffer.used && e.noticeDetail == "SAVED", "BUFFER: SHIFT + ENTER saves");
      const auto kept = t.kno.seq;knossosFlip(t.kno, 0, 0, 3);e.action(Action::Enter);check(t.kno.seq == kept && e.noticeDetail == "RECALLED", "ENTER recalls");
      cell(KnossosCellButton + KbShift1);t.kno.seq.bits[0] = 1;e.action(Action::Right);check(t.kno.seq.bits[0] == 2 || t.kno.length(0) == 1, "BIT SHIFT, RIGHT: a step");
      cell(KnossosCellButton + KbReset);e.action(Action::Enter);g.knoPanel[0] = KpClock;g.knoCell[0][KpClock] = 0;e.action(Action::Enter);check(g.knoPress[0].trigger == 1 && g.knoPress[0].reset == 1, "TRIGGER and RESET pressed");
      const int oct = t.octave;g.knoPanel[0] = KpOsc;g.knoCell[0][KpOsc] = 0;e.action(Action::Down);check(g.knoCell[0][KpOsc] == 1, "DOWN: the next control");
      e.action(Action::ShiftDown);e.action(Action::Right);check(g.knoPanel[0] == KpMixer, "SHIFT + RIGHT: the section at the right");e.action(Action::Down);check(g.knoPanel[0] == KpButtons, "SHIFT + DOWN: the one beneath");e.action(Action::ShiftUp);check(t.octave == oct, "the OCTAVE left alone"); }
    { bool m[GdTone + 1] = {};for (int c = 0; c < KnossosValues; ++c) { const int d = granolaKnossosDestOfValue(c);if (d >= 0 && d <= GdTone) m[d] = true; }
      for (bool x : m) check(x, "every macro moves a cell");check(granolaDestName(GdPosition, PlayKnossos) == std::string(knossosMacroName(0)), "the MOD MATRIX names them"); }
    { // it plays, its CORRUPTed pattern comes back to the track, and it stops ringing
      GranolaAudio a;a.activate(true);
      GranolaState st;auto &x = st.track[0];x.knossos = true;x.knoSeed = 1;knossosRecipe(x.kno, 0, 4);x.kno.v[KnCorrupt1] = 1;x.playing = true;x.reverb = x.delay = 0;
      std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
      a.submit(st, samples);const auto was = x.kno;auto out = run(a, 6);const double r = rms(out, 44100 * 2);if (!(r > .02 && r < .5)) printf("  knossos: %.4f\n", r);
      check(r > .02 && r < .5, "a KNOSSOS track sounds");
      a.report(st);check(st.knoView[0].serial > 0 && !(x.kno.seq == was.seq) && x.kno.stamp == was.stamp, "CORRUPT's pattern comes back into the track");
      granolaStoreSnapshot(st, 2, nullptr);const auto held = x.kno.seq;a.submit(st, samples);run(a, 4);a.report(st);check(!(x.kno.seq == held), "it goes on changing");
      granolaRecallSnapshot(st, 2, nullptr);check(x.kno.seq == held, "a snapshot holds the pattern as it was caught");
      x.kno.v[KnCorrupt1] = x.kno.v[KnCorrupt2] = 0;for (int i : {KiFlip1, KiFlip2}) x.kno.cable[size_t(i)] = -1;a.submit(st, samples);run(a, 1);a.report(st);check(x.kno.seq == held, "and the voice takes it up");
      for (auto &k : st.track) k.playing = false;a.submit(st, samples);run(a, 40);check(rms(run(a, 1)) < 1e-3, "stopped, it rings out"); }
    { const KnossosPatch kept = t.kno;granolaStoreSnapshot(g, 4, nullptr);auto undo = granolaUndoTake(g, nullptr);
      t.kno.seq.bits[0] ^= 5;t.kno.cable[KiCut] = KjNoise;t.knossos = false;granolaRecallSnapshot(g, 4, nullptr);check(t.knossos && t.kno == kept, "a snapshot holds KNOSSOS, its cables and its sequencers");
      const uint32_t st = t.kno.stamp;t.kno.seq.bits[1] ^= 9;granolaUndoPut(g, undo.get(), false);check(t.kno == kept && t.kno.stamp != st, "undo too"); }
    { auto dir = std::filesystem::temp_directory_path() / (std::string("granola-knossos-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
      std::string error;LifebloodSession net;check(saveGranola(g, net, dir.string(), 0, error), "a session with KNOSSOS saves");
      GranolaState back;LifebloodSession nb;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");
      check(back.track[0].knossos && back.track[0].kno == t.kno && back.track[0].name == t.name, "the whole patch comes back, BUFFER too");
      check(back.stored[4] && back.snapshots[4].track[0].knossos && back.snapshots[4].track[0].kno == t.kno, "and its snapshot's");
      std::filesystem::remove_all(dir); }
    { e.action(Action::ShiftDown);check(e.granolaSticksHere(), "SHIFT on a KNOSSOS track: the left stick is its own");
      e.granolaSticks({.6f, -.5f, 0, 0}, .02);check(g.knoStick[0].on && g.knoStick[0].x > .5f && g.knoStick[0].y > .4f, "across BLEND, up FOLD and CUTOFF");
      e.granolaStickClick(0);check(e.notice == "BUFFER", "its click: BUFFER");
      e.action(Action::ShiftUp);e.granolaSticks({.6f, -.5f, 0, 0}, .02);check(!g.knoStick[0].on && g.knoStick[0].x == 0, "SHIFT let go: back to the patch"); }
    { Canvas c(1024, 768);AudioStats as;const char *dir = getenv("GRANOLA_SCREENSHOTS");
      knossosRecipe(t.kno, 8, 7);t.name = granolaKnossosName(t);t.playing = true;
      t.kno.v[KnLength2] = 5;
      auto &v = g.knoView[0];v.serial = 1;v.stamp = t.kno.stamp;v.seq = t.kno.seq;for (int k = 0; k < KnossosKnobs; ++k) v.knob[size_t(k)] = t.kno.v[size_t(k)];v.play = {{2, 4}};v.write = {{2, 1}};v.eg = {{.5f, .8f}};
      auto shot = [&](const char *name) { drawUI(c, e, as);if (dir) writePPM(c, std::string(dir) + "/" + name + ".ppm"); };
      e.page = Page::GranolaTrack;e.notice.clear();
      for (int k = 0; k < KnossosPanels; ++k) { g.knoPanel[0] = uint8_t(k);g.knoCell[0][size_t(k)] = 1;std::string n = std::string("knossos-") + knossosPanelName(k);for (auto &ch : n) if (ch == ' ') ch = '_';shot(n.c_str()); }
      g.knoPanel[0] = KpPatch1;e.action(Action::Right);shot("knossos-popup");e.notice.clear();
      e.page = Page::GranolaSettings;g.setting = GsSource;shot("knossos-settings");e.page = Page::GranolaTrack;t.playing = false; }
  }
  // ---- GARDEN: strings, hands and three processors (tests/garden_tests.cpp tests its engine; here, the track that plays it)
  {
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
    e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 9; ++i) e.action(Action::Right);
    check(t.garden && !t.circuits && t.gdnSeed && t.gdn.recipe >= 0 && t.name == granolaGardenName(t) && t.play() == PlayGarden, "SOURCE: GARDEN, a recipe drawn");
    e.action(Action::Right);check(!t.garden && t.audrey && t.gdnSeed, "on to AUDREY: GARDEN kept for later");
    e.action(Action::Left);check(t.garden && t.name == granolaGardenName(t), "and back to it, as it was");
    e.action(Action::Left);e.action(Action::Right);check(t.garden, "LEFT then RIGHT: GARDEN again");
    auto has = [&](int row) { std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);for (int i = 0; i < n; ++i) if (rows[size_t(i)] == row) return true;return false; };
    check(has(GsInputA) && !has(GsInputB) && !has(GsTape) && !has(GsMode), "its rows: INPUT, no INPUT B, no SAMPLE until it reads one");
    { g.setting = GsInputA;check(!granolaGardenFed(t), "nothing fed");
      e.action(Action::Right);check(t.gdnIn == TinSample && has(GsTape) && granolaGardenFed(t) && t.crcA == TinOff && t.tstA == TinOff, "RIGHT: SAMPLE, its row; the others' inputs apart");
      e.action(Action::Right);check(t.gdnIn == TinTrack + 1 && granolaTestyInputName(e, t.gdnIn, false) == "TRACK 2", "then TRACK 2: never itself"); }
    const uint8_t fed = t.gdnIn;
    { g.setting = GsSample;const int f = gardenFamilyOf(t.gdn);e.action(Action::Right);
      check(gardenFamilyOf(t.gdn) == gardenFamilyNext(f, 1) && e.notice == "RECIPE" && t.gdnIn == fed, "RECIPE: RIGHT the next family, INPUT kept");
      const int f2 = gardenFamilyOf(t.gdn);e.action(Action::Enter);check(gardenFamilyOf(t.gdn) == f2, "ENTER: another of the same family"); }
    e.page = Page::GranolaTrack;
    for (int pn = 0; pn < GardenPanels; ++pn) { g.gdnPanel[0] = uint8_t(pn);const int f = gardenFamilyOf(t.gdn);e.action(Action::RandomizeColumn);
      check(gardenFamilyOf(t.gdn) == f && t.gdnIn == fed && (t.gdn.sprout(0) >= 0 || t.gdn.sprout(1) >= 0), "X held: the panel anew, in its family, INPUT kept, a hand playing"); }
    { e.action(Action::ShiftDown);const GardenPatch was = t.gdn;e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
      check(t.gdn != was && t.gdnIn == fed, "SHIFT + X held: a whole new garden, INPUT kept"); }
    { e.action(Action::Shift2Down);const GardenPatch was = t.gdn;e.action(Action::RandomizeColumn);e.action(Action::Shift2Up);
      check(t.gdn != was && gardenFamilyOf(t.gdn) == gardenFamilyOf(was) && t.gdnIn == fed, "FUNC + X held: a variation in its family"); }
    { bool every[GardenValues] = {};
      for (int pn = 0; pn < GardenPanels; ++pn) { int list[10];const int n = granolaGardenCells(pn, list);check(n >= 4 && n <= 8, "every panel: four to eight cells");for (int i = 0; i < n; ++i) every[list[i]] = true; }
      check(std::all_of(every, every + GardenValues, [](bool x) { return x; }), "every value of the engine has its cell");
      g.gdnPanel[0] = GpStrings;g.gdnCell[0][GpStrings] = 3;const float was = t.gdn.v[GvDamp];e.action(Action::Right);
      check(t.gdn.v[GvDamp] > was - 1e-6f && g.shown == GranolaGardenShown, "RIGHT on DAMP: up, its popup");
      g.gdnPanel[0] = GpLeft;g.gdnCell[0][GpLeft] = 0;const int prog = t.gdn.program(0);e.action(Action::Right);
      check(t.gdn.program(0) == (prog + 1) % GardenPrograms, "RIGHT on LEFT's PROGRAM: the next"); }
    { int dest = 0;for (int v = 0; v < GardenValues; ++v) dest += granolaGardenDestOfValue(v) >= 0;check(dest >= GardenMacros, "the macros move cells");
      check(granolaDestName(GdPosition, PlayGarden) == std::string(gardenMacroName(0)), "the MOD MATRIX names GARDEN's macros"); }
    { // GARDEN plays, another track fed through it with its LEVEL at 0, and it stops ringing
      GranolaAudio a;a.activate(true);
      GranolaState st;auto &x = st.track[0];x.garden = true;x.gdnSeed = 1;gardenRecipe(x.gdn, 5);x.playing = true;x.reverb = x.delay = 0;
      std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
      a.submit(st, samples);auto out = run(a, 4);
      const double r = rms(out, 44100 * 2);if (!(r > .005 && r < .6)) printf("  garden: %.4f\n", r);
      check(r > .005 && r < .6, "a GARDEN track sounds");
      bool fin = true;for (float v : out) fin &= std::isfinite(v);check(fin, "and every sample is a number");
      GranolaState shown;a.report(shown);check(shown.gdn[0].serial > 0, "its voice reports what the screen draws");
      auto &src = st.track[2];src.chown = true;chownRecipe(src.chw, 5);src.chwSeed = 1;src.playing = true;src.value[GLevel] = 0;src.reverb = src.delay = 0;
      gardenDefaults(x.gdn);x.gdn.v[size_t(gardenHand(0, GhSprout))] = 0;gardenCheck(x.gdn);x.gdnIn = TinTrack + 2;a.submit(st, samples);out = run(a, 4);
      check(rms(out, 44100 * 2) > .003, "a track with its LEVEL at 0 heard through the GARDEN it feeds, no hand on the strings");
      st.track[1] = x;st.track[1].gdnIn = TinTrack + 0;st.track[0].gdnIn = TinTrack + 1;a.submit(st, samples);out = run(a, 2);
      fin = true;for (float v : out) fin &= std::isfinite(v) && std::fabs(v) < 16;check(fin, "two feeding each other: bounded");
      for (auto &k : st.track) k.playing = false;
      a.submit(st, samples);run(a, 40);check(rms(run(a, 1)) < 1e-4, "stopped, it rings out and falls silent"); }
    { const GardenPatch kept = t.gdn;granolaStoreSnapshot(g, 4, nullptr);auto undo = granolaUndoTake(g, nullptr);
      t.gdn.v[GvDamp] = .11f;t.gdnIn = TinOff;t.garden = false;
      granolaRecallSnapshot(g, 4, nullptr);check(t.garden && t.gdn == kept && t.gdnIn == fed, "a snapshot holds GARDEN and its INPUT");
      t.gdn.v[GvDamp] = .12f;t.gdnIn = TinOff;granolaUndoPut(g, undo.get(), false);check(t.gdn == kept && t.gdnIn == fed, "undo too"); }
    { auto dir = std::filesystem::temp_directory_path() / (std::string("granola-garden-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
      std::string error;LifebloodSession net;check(saveGranola(g, net, dir.string(), 0, error), "a session with GARDEN saves");
      GranolaState back;LifebloodSession nb;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");
      check(back.track[0].garden && back.track[0].gdn == t.gdn && back.track[0].gdnIn == fed && back.track[0].name == t.name, "the patch and its INPUT come back");
      check(back.stored[4] && back.snapshots[4].track[0].garden && back.snapshots[4].track[0].gdnIn == fed, "and its snapshot's");
      std::filesystem::remove_all(dir); }
    { // the Brick Pro's left stick, SHIFT held: the hand on the strings; its click a knock
      e.page = Page::GranolaTrack;e.action(Action::ShiftDown);
      check(e.granolaSticksHere(), "SHIFT on a GARDEN track: the left stick is a hand");
      e.granolaSticks({.6f, -.4f, 0, 0}, .02);check(g.gdnStick[0].on && g.gdnStick[0].x > .5f && g.gdnStick[0].y > .3f, "it lies where the stick is (up: up)");
      const uint32_t k = g.gdnStick[0].knocks;e.granolaStickClick(0);check(g.gdnStick[0].knocks == k + 1, "the click: a knock");
      e.action(Action::ShiftUp);e.granolaSticks({.6f, -.4f, 0, 0}, .02);check(!g.gdnStick[0].on, "SHIFT let go: the hand lifts"); }
    { Canvas c(1024, 768);AudioStats as;const char *dir = getenv("GRANOLA_SCREENSHOTS");
      gardenRecipe(t.gdn, 0);t.name = granolaGardenName(t);t.playing = true;
      g.gdn[0].serial = 1;for (int i = 0; i < GardenStrings; ++i) g.gdn[0].string[size_t(i)] = float((i * 7) % 10) / 10;
      g.gdn[0].at = {7, 13, 2};g.gdn[0].hand = {.6f, .3f, .8f};g.gdn[0].effect = {.5f, .2f, .7f};g.gdn[0].mic = {.4f, .9f, .2f, .6f};
      auto shot = [&](const char *name) { drawUI(c, e, as);if (dir) writePPM(c, std::string(dir) + "/" + name + ".ppm"); };
      e.page = Page::GranolaTrack;e.notice.clear();
      for (int k = 0; k < GardenPanels; ++k) { g.gdnPanel[0] = uint8_t(k);shot((std::string("garden-") + granolaGardenPanelName(k)).c_str()); }
      g.gdnPanel[0] = GpLeft;g.gdnCell[0][GpLeft] = 0;e.action(Action::Right);shot("garden-popup");e.notice.clear();
      e.page = Page::GranolaSettings;g.setting = GsInputA;shot("garden-settings");e.page = Page::GranolaTrack;t.playing = false; }
  }
  // ---- ATOMSMASH: our recreation of GlitchScaper's channel (its reverb and delay are GRANOLA's sends)
  {
    auto atomEq = [](const AtomPatch &a, const AtomPatch &b) { return a.v == b.v && a.option == b.option && a.recipe == b.recipe; };
    auto play = [](const AtomPatch &p, uint32_t seed, double secs, double tempo, bool running, double &beat, AtomVoice &v) {
      std::vector<float> out;float buf[512];AtomCtx c;c.tempo = tempo;c.running = running;
      for (int i = 0; i < int(secs * 44100 / 256); ++i) { c.beat = beat;v.render(p, c, buf, 256);out.insert(out.end(), buf, buf + 512);beat += 256 * tempo / 60.0 / 44100; }
      (void)seed;return out;
    };
    check(atomRecipes() > 150 && atomRecipes() < atomFactoryCount(), "ATOMSMASH: the factory channels that play alone, as recipes");
    check(atomFamilies() >= 20 && std::string(atomFamilyName(0)) == "ABSTRACT A", "in families (a factory preset each)");
    { int all = 0;for (int f = 0; f < atomFamilies(); ++f) { all += atomFamilySize(f);
        for (int i = 0; i < atomFamilySize(f); ++i) { AtomPatch p;atomRecipe(p, atomFamilyMember(f, i));check(atomFamilyOf(p) == f, "a recipe of its family"); } }
      check(all == atomRecipes(), "every recipe in one family");
      bool beats = false;for (int f = 0; f < atomFamilies(); ++f) beats |= std::string(atomFamilyName(f)) == "CLASSIC BEATS";check(beats, "CLASSIC BEATS 01 .. 12: one family"); }
    // every recipe plays on its own as one channel: sounding a tenth of the time and more, heard
    { int quiet = 0;
      for (int r = 0; r < atomRecipes(); ++r) {
        AtomPatch p;atomRecipe(p, r);AtomVoice v;v.reset(1);double beat = 0;const auto out = play(p, 0, 40, 110, true, beat, v);
        int act = 0, wins = 0;double sum = 0;
        for (size_t w = 0; w + 1764 <= out.size(); w += 1764) { float pk = 0;for (size_t i = w; i < w + 1764; ++i) { pk = std::max(pk, std::fabs(out[i]));sum += double(out[i]) * out[i]; } ++wins;act += pk > .01f; }
        const double rr = 20 * std::log10(std::sqrt(sum / double(out.size())) + 1e-9);
        check(act * 10 >= wins * .8 && rr > -42, ("ATOMSMASH recipe plays alone: " + atomRecipeTitle(r)).c_str());
        quiet += rr < -34;
      }
      check(quiet < 5, "and hardly any quiet"); }
    // the same patch, the same sound; a make is the same for a seed
    { AtomPatch p;atomRecipe(p, 17);AtomVoice a, b;a.reset(3);b.reset(3);double ba = 0, bb = 0;
      const auto x = play(p, 0, 3, 120, true, ba, a), y = play(p, 0, 3, 120, true, bb, b);check(x == y, "ATOMSMASH: the same patch plays the same");
      AtomPatch m1, m2;atomMakeSequence(m1, AmRandom, 99);atomMakeSequence(m2, AmRandom, 99);atomMakeTone(m1, AmGuided, 7, 120);atomMakeTone(m2, AmGuided, 7, 120);
      check(atomEq(m1, m2), "a MAKE is the same for a seed");
      AtomPatch c = m1;c.v[AvBeats] = 250;c.v[AvLevel] = 200;atomCheck(c);check(c.v[AvBeats] <= 127 && c.v[AvLevel] <= 127, "values kept in range"); }
    // every recipe: finite, never past full scale
    { double cpu = 0;float top = 0;
      for (int r = 0; r < atomRecipes(); ++r) {
        AtomPatch p;atomRecipe(p, r);AtomVoice v;v.reset(1);double beat = 0;
        const auto t0 = std::chrono::steady_clock::now();
        const auto out = play(p, 0, 8, 120, true, beat, v);
        cpu += std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / 8;
        bool fin = true;float peak = 0;for (float x : out) { fin &= std::isfinite(x);peak = std::max(peak, std::fabs(x)); }
        check(fin && peak <= 1.f, ("ATOMSMASH recipe " + atomRecipeTitle(r)).c_str());
        top = std::max(top, peak);
      }
      printf("ATOMSMASH recipes: peak %.2f; Mac cpu %.3f%% a voice (the Brick: several times that)\n", top, cpu / atomRecipes() * 100); }
    // The owner's rule: never silent for more than five seconds while it plays, never stopping by itself. Every recipe
    // and MAKE draws of each kind (X held: GUIDED, FUNC + X: MINIMAL, SHIFT + X: RANDOM), a minute each, slow and fast.
    // Near-silence: 20 ms with no sample over -50 dBFS (the voice's output, its LEVEL in it).
    { auto longest = [&](const AtomPatch &p, double tempo) {
        AtomVoice v;v.reset(1);double beat = 0;const auto out = play(p, 0, 60, tempo, true, beat, v);
        double run = 0, worst = 0;
        for (size_t w = 0; w + 1764 <= out.size(); w += 1764) {
          float pk = 0;for (size_t i = w; i < w + 1764; ++i) pk = std::max(pk, std::fabs(out[i]));
          run = pk < .003f ? run + .02 : 0;worst = std::max(worst, run);
        }
        return worst;   // (silence to the end counts: it is the longest run)
      };
      double worst = 0;std::string where;
      auto judge = [&](const AtomPatch &p, double tempo, const std::string &what) {
        const double g = longest(p, tempo);
        if (g > worst) { worst = g; where = what + " at " + std::to_string(int(tempo)) + " BPM"; }
        check(g <= 5, ("ATOMSMASH never silent past 5 s: " + what + " at " + std::to_string(int(tempo)) + " BPM").c_str());
      };
      for (int r = 0; r < atomRecipes(); ++r) for (double tempo : {20.0, 120.0}) judge([&] { AtomPatch p;atomRecipe(p, r);return p; }(), tempo, atomRecipeTitle(r));
      // every gesture: SHIFT + X (a recipe drawn), FUNC + X (a variation), X held on each panel, MAKE's GUIDED
      static const char *kinds[] = {"SHIFT + X", "FUNC + X", "X SEQUENCE", "X SOUND", "X GLITCH", "MAKE"};
      for (int kind = 0; kind < 6; ++kind)
        for (uint32_t k = 0; k < 24; ++k) {
          GranolaState st;auto &t = st.track[0];t.atom = true;
          granolaAtomDraw(t, -1, 300 + k);
          for (int o = 0; o < AtomOptions; ++o) t.atm.option[size_t(o)] = uint8_t((k + uint32_t(o) * 2) % 3);
          st.tempo = k % 2 ? 30 : 160;
          if (kind == 0) granolaAtomDraw(t, -1, 700 + k);
          else if (kind == 1) for (uint32_t n = 0; n < 4; ++n) granolaVary(t, 900 + k * 7 + n, st.tempo);   // (four in a row)
          else if (kind < 5) granolaAtomPart(t, 1 << (kind - 2), 800 + k);
          else granolaAtomMake(t, st, 3, AmGuided, 600 + k);
          judge(t.atm, st.tempo, std::string(kinds[kind]) + " " + std::to_string(k));
        }
      { AtomPatch p;atomRecipe(p, 5);p.v[AvSource] = AsrLoop;judge(p, 120, "LOOP without a sample");
        p.v[AvPlay] = AtpLock;atomCheck(p);check(p.v[AvPlay] == AtpSequence, "LOCKED (silence) becomes SEQUENCE");judge(p, 120, "an old LOCKED patch"); }
      printf("ATOMSMASH: longest near-silence %.2f s (%s)\n", worst, where.c_str()); }
    // stopped: the step that sounds plays out, then silence
    { AtomPatch p;atomRecipe(p, 3);AtomVoice v;v.reset(2);double beat = 0;play(p, 0, 2, 140, true, beat, v);
      play(p, 0, 6, 140, false, beat, v);const auto after = play(p, 0, 1, 140, false, beat, v);
      float peak = 0;for (float x : after) peak = std::max(peak, std::fabs(x));check(peak < 1e-4f, "ATOMSMASH stopped: the step plays out, then silence"); }
    // Through GRANOLA: an ATOMSMASH track sounds, shows its sequence, and stops
    { GranolaAudio au;au.activate(true);GranolaState st;st.playAll(false);
      auto &t = st.track[0];t.atom = true;granolaAtomRecipe(t, 0);t.reverb = 0;t.delay = 0;t.playing = true;
      au.submit(st, {}, {});
      auto out = run(au, 5);au.report(st);
      const double level = rms(out, 44100);
      printf("ATOMSMASH track rms %.3f\n", level);
      check(level > .005 && st.atom[0].serial > 0 && st.atom[0].steps > 0, "an ATOMSMASH track sounds and shows its sequence");
      t.playing = false;au.submit(st, {}, {});run(au, 25);auto after = run(au, 1);check(rms(after) < 1e-5, "STOP: it plays out, then it is silent");
      check(std::string(granolaDestName(GdPosition, PlayAtom)) == atomMacroName(0) && granolaParamOfDest(GdPosition, PlayAtom) == -1, "the matrix names ATOMSMASH's macros"); }
    // TEMPO: the session's, PARLIAMENT's in a seat
    { GranolaState st;st.tempo = 97;check(granolaAtomTempo(st) == 97, "ATOMSMASH plays at the session's TEMPO");
      st.hostTempo = 133;check(granolaAtomTempo(st) == 133, "in a PARLIAMENT seat, at PARLIAMENT's"); }
    // The controls
    { Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
      check(g.tempo == 76, "a blank session: TEMPO at 76");
      e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 5; ++i) e.action(Action::Right);
      check(t.atom && !t.holos && !t.weasel && !t.lilliput && !t.synth && t.atmSeed && t.play() == PlayAtom && t.name == granolaAtomName(t), "SOURCE: SAMPLE, SYNTH, LILLIPUT, WEASEL, HOLOS, ATOMSMASH (made)");
      e.action(Action::Down);check(g.setting == GsSample, "then its RECIPE");
      check(atomRecipeOf(t.atm.recipe) >= 0 && t.name == atomRecipeName(t.atm.recipe), "the first ATOMSMASH: one of the recipes");
      { const int f = atomFamilyOf(t.atm);e.action(Action::Right);
        check(atomFamilyOf(t.atm) == (f + 1) % atomFamilies() && t.name == atomRecipeName(t.atm.recipe), "RIGHT: a patch of the next family");
        e.action(Action::Left);check(atomFamilyOf(t.atm) == f, "LEFT: back");
        const uint32_t seed = t.atmSeed;e.action(Action::Enter);check(atomFamilyOf(t.atm) == f && t.atmSeed != seed, "ENTER: another of the family"); }
      e.action(Action::TrackSettings);check(e.page == Page::GranolaTrack, "B: back to the track");
      check(g.atomPanel[0] == ApnSequence, "the track opens on the SEQUENCE");
      { g.atomCell[0][ApnSequence] = 0;const int was = t.atm.v[AvBeats];e.action(Action::Right);
        check(t.atm.v[AvBeats] != was && g.shown == GranolaAtomShown && atomFamilyOf(t.atm) >= 0, "RIGHT steps BEATS, its popup shows it; its family stays");
        e.action(Action::Down);check(g.atomCell[0][ApnSequence] == 1, "DOWN: the next cell"); }
      e.action(Action::ShiftDown);e.action(Action::Right);e.action(Action::ShiftUp);check(g.atomPanel[0] == ApnSound, "SHIFT + RIGHT: SOUND");
      { int list[10];const int n = granolaAtomCells(ApnSound, list);int at = 0;while (at < n && list[at] != GranolaAtomEnv) ++at;
        check(at < n, "SOUND holds the GATE envelope");
        g.atomCell[0][ApnSound] = uint8_t(at);const int was = t.atm.v[AvGateShape];funcEnter(e);
        check(t.atm.v[AvGateShape] != was && g.shown == GranolaAtomShown, "FUNC + ENTER on an envelope: its next shape");
        const auto seqWas = std::vector<uint8_t>(t.atm.v.begin() + AvBeats, t.atm.v.begin() + AvBeats + 4);
        const AtomPatch before = t.atm;e.action(Action::RandomizeColumn);
        check(!atomEq(before, t.atm) && std::vector<uint8_t>(t.atm.v.begin() + AvBeats, t.atm.v.begin() + AvBeats + 4) == seqWas && atomFamilyOf(t.atm) == atomFamilyOf(before), "X held on SOUND: the sound from its family, the sequence kept"); }
      e.action(Action::ShiftDown);e.action(Action::Left);e.action(Action::ShiftUp);
      { const AtomPatch before = t.atm;e.action(Action::RandomizeColumn);check(!atomEq(before, t.atm), "X held on SEQUENCE: the sequence made anew"); }
      e.action(Action::ShiftDown);e.action(Action::Up);e.action(Action::ShiftUp);check(t.octave == 1, "SHIFT + UP: OCTAVE");
      { const uint32_t was = t.atmSeed;e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
        check(t.atmSeed != was && atomRecipeOf(t.atm.recipe) >= 0, "SHIFT + X held: a whole new channel, from a recipe");
        AtomPatch r;atomRecipe(r, atomRecipeOf(t.atm.recipe));int far = 0;
        for (int k = 0; k < AtomValues; ++k) far = std::max(far, std::abs(int(r.v[size_t(k)]) - int(t.atm.v[size_t(k)])));
        check(far <= 10, "a little moved at most"); }
      { const AtomPatch was = t.atm;const int f = atomFamilyOf(t.atm);
        for (int n = 0; n < 3; ++n) { e.action(Action::Shift2Down);e.action(Action::RandomizeColumn);e.action(Action::Shift2Up); }
        check(!atomEq(was, t.atm) && e.notice == t.name && atomFamilyOf(t.atm) == f, "FUNC + X held: a variation inside its family"); }
      { g.atomPanel[0] = ApnMake;const AtomPatch was = t.atm;e.action(Action::RandomizeColumn);
        check(!atomEq(was, t.atm) && e.notice == "MAKE", "X held on MAKE: GlitchScaper's own GUIDED make");g.atomPanel[0] = ApnSequence; }
      // snapshots and undo hold it all, the TEMPO too
      { const AtomPatch kept = t.atm;const int tempo = g.tempo;granolaStoreSnapshot(g, 2, nullptr);
        auto undo = granolaUndoTake(g, nullptr);
        t.atm.v[AvBeats] = uint8_t((t.atm.v[AvBeats] + 9) % 128);g.tempo = tempo == 200 ? 201 : 200;t.atom = false;
        granolaRecallSnapshot(g, 2, nullptr);check(t.atom && atomEq(t.atm, kept) && g.tempo == tempo, "a snapshot holds ATOMSMASH and the TEMPO");
        t.atm.v[AvSteps] = uint8_t((t.atm.v[AvSteps] + 9) % 128);g.tempo = 55;
        granolaUndoPut(g, undo.get(), false);check(atomEq(t.atm, kept) && g.tempo == tempo, "undo too"); }
      // a session holds it
      { auto dir = std::filesystem::temp_directory_path() / (std::string("granola-atomsmash-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
        g.tempo = 87;g.snapshots[2].track[0].atm.v[AvPulses] = 5;
        std::string error;LifebloodSession net;check(saveGranola(g, net, dir.string(), 0, error), "a session with ATOMSMASH saves");
        GranolaState back;LifebloodSession nb;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");
        check(back.track[0].atom && atomEq(back.track[0].atm, t.atm) && back.track[0].atmSeed == t.atmSeed && back.tempo == 87 && back.track[0].name == t.name, "the channel, its seed and the TEMPO come back");
        check(back.stored[2] && back.snapshots[2].track[0].atom && back.snapshots[2].track[0].atm.v[AvPulses] == 5 && back.snapshots[2].tempo == g.snapshots[2].tempo, "and its snapshot's");
        std::filesystem::remove_all(dir); }
      { // its screens draw (GRANOLA_SCREENSHOTS: written there)
        Canvas c(1024, 768);AudioStats as;const char *dir = getenv("GRANOLA_SCREENSHOTS");
        g.atom[0] = atomPattern(t.atm);g.atom[0].serial = 1;g.atom[0].env = {.9f, .5f, .3f, .7f, .2f};t.playing = true;
        auto shot = [&](const char *name) { drawUI(c, e, as); if (dir) writePPM(c, std::string(dir) + "/" + name + ".ppm"); };
        e.notice.clear();
        for (int k = 0; k < GranolaAtomPanels; ++k) { g.atomPanel[0] = uint8_t(k);shot((std::string("atom-") + granolaAtomPanelName(k)).c_str()); }
        g.atomPanel[0] = ApnSound;funcEnter(e);shot("atom-popup");e.notice.clear();
        e.action(Action::Session);e.action(Action::Enter);shot("atom-key");
        e.page = Page::GranolaTrack;e.notice.clear();t.playing = false; }
      e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 13; ++i) e.action(Action::Right);check(!t.atom && !t.chown && !t.testy && !t.circuits && !t.garden && !t.audrey && !t.lyra && !t.humus && !t.knossos && !t.luna && t.atmSeed, "on (past CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS, KNOSSOS, METALBOX, CORPUS and LUNA) to SAMPLE: ATOMSMASH kept for later");
      for (int i = 0; i < 13; ++i) e.action(Action::Left);check(t.atom && t.name == granolaAtomName(t), "and back (past them) to it, as it was"); }
  }
  // ---- FUNC + X held: a variation inside the recipe, on every kind of track
  {
    { float lo = 1, hi = 0;int subtle = 0, sharp = 0;
      for (uint32_t k = 1; k <= 2000; ++k) { const float a = granolaVariationAmount(k * 2654435761u);lo = std::min(lo, a);hi = std::max(hi, a);subtle += a < .33f;sharp += a >= .66f; }
      check(lo >= .1f && hi <= 1.f && subtle > 600 && sharp > 150 && subtle > sharp, "a variation is mostly subtle, sometimes sharp");
}
    // HOLOS: in its recipe, the same for a seed, nothing at nought, and every variation plays
    { HolosPatch a;holosDraw(a, 99, 7);HolosPatch b = a, c = a;holosVary(b, 5, .5f);holosVary(c, 5, .5f);
      check(holEq(b, c) && b.recipe == 7 && !holEq(a, b), "HOLOS: a variation keeps the recipe, the same for a seed");
      HolosPatch z = a;holosVary(z, 6, 0);check(holEq(z, a), "nought: the same patch");
      int shapes = 0;for (uint32_t k = 0; k < 40; ++k) { HolosPatch v = a;holosVary(v, 100 + k, 1);shapes += !holosSameStructure(a, v); }
      check(shapes > 5, "sharp ones change its shape now and then");
      double lo = 9;
      for (int r = 0; r < holosRecipes(); ++r)
        for (float amt : {.2f, .9f}) {
          HolosPatch p;holosDraw(p, 300 + uint32_t(r), r);holosVary(p, 77 + uint32_t(r), amt);check(p.recipe == r, "HOLOS: varied in its recipe");
          auto rack = HolosRack::make(p, 0, 0, 1);HolosCtx cx;cx.running = true;cx.trim = 1;std::vector<float> o(512);double sum = 0;long n = 0;float peak = 0;bool fin = true;
          for (int i = 0; i < 44100 * 4 / 256; ++i) { rack->render(p, cx, o.data(), 256); if (i > 44100 * 2 / 256) for (float x : o) { fin &= std::isfinite(x);sum += double(x) * x;++n;peak = std::max(peak, std::fabs(x)); } }
          const double rr = std::sqrt(sum / double(n));lo = std::min(lo, rr);
          check(fin && (rr > .01 || peak > .05) && peak <= 1.f, (std::string("HOLOS varied: ") + holosRecipeName(r)).c_str());
        }
      printf("HOLOS variations: rms at least %.3f\n", lo); }
    // WEASEL: likewise
    { wsl_patch_t a;wsl_draw(&a, 4711, 9);wsl_patch_t b = a, c = a;wsl_vary(&b, 5, 500);wsl_vary(&c, 5, 500);
      check(!std::memcmp(&b, &c, sizeof b) && b.family == 9 && std::memcmp(&a, &b, sizeof a), "WEASEL: a variation keeps the recipe, the same for a seed");
      std::vector<uint8_t> mem(wsl_size());auto *W = reinterpret_cast<wsl_t *>(mem.data());
      std::vector<int16_t> tape(size_t(44100 * 6 * 2));
      for (size_t i = 0; i < tape.size() / 2; ++i) tape[i * 2] = tape[i * 2 + 1] = int16_t(8000 * std::sin(double(i) * .05) * std::sin(double(i) * .0003));
      for (int f = 0; f < wsl_families(); ++f)
        for (int amt : {200, 900}) {
          wsl_patch_t p;wsl_draw(&p, 500 + uint32_t(f), f);wsl_vary(&p, 31 + uint32_t(f), amt);check(p.family == f, "WEASEL: varied in its recipe");
          wsl_init(W, 3);wsl_ctx_t cx{};cx.root = 2;cx.scale = 0xad5;cx.trim = 1;cx.tape = tape.data();cx.tape_frames = int(tape.size() / 2);
          std::vector<float> o(512);double sum = 0;long n = 0;float peak = 0;bool fin = true;
          for (int i = 0; i < 44100 * 7 / 256; ++i) { wsl_render(W, &p, &cx, o.data(), 256); if (i > 44100 / 256) for (float x : o) { fin &= std::isfinite(x);sum += double(x) * x;++n;peak = std::max(peak, std::fabs(x)); } }
          check(fin && (std::sqrt(sum / double(n)) > .01 || peak > .05) && peak <= 1.f, (std::string("WEASEL varied: ") + wsl_family_name(f)).c_str());
        } }
    // LILLIPUT: likewise
    { lil_patch_t a;lil_draw(&a, 4711, 4);lil_patch_t b = a, c = a;lil_vary(&b, 5, 500);lil_vary(&c, 5, 500);
      check(!std::memcmp(&b, &c, sizeof b) && b.family == 4 && std::memcmp(&a, &b, sizeof a), "LILLIPUT: a variation keeps the recipe, the same for a seed");
      std::vector<uint8_t> mem(lil_size());auto *L = reinterpret_cast<lil_t *>(mem.data());
      for (int f = 0; f < lil_families(); ++f)
        for (int amt : {200, 900}) {
          lil_patch_t p;lil_draw(&p, 600 + uint32_t(f), f);lil_vary(&p, 41 + uint32_t(f), amt);check(p.family == f, "LILLIPUT: varied in its recipe");
          lil_init(L, 3);std::vector<float> o(512);double sum = 0;int n = 0;float peak = 0;bool fin = true;
          for (int i = 0; i < 44100 * 5 / 256; ++i) { lil_render(L, &p, nullptr, 1, o.data(), 256); if (i > 44100 * 4 / 256) for (float x : o) { fin &= std::isfinite(x);sum += double(x) * x;++n;peak = std::max(peak, std::fabs(x)); } }
          check(fin && std::sqrt(sum / n) > .03 && peak < 1.f, (std::string("LILLIPUT varied: ") + lil_family_name(f)).c_str());
        } }
    // SYNTH: the recipe kept, the line and sound moved; a cloud and a mangle moved part of the way
    { GranolaSynth s;s.engine = GeHybrid;granolaDrawSynthSound(s, 5, 11);granolaDrawSynthLine(s, 12);
      GranolaSynth v = s, w = s;granolaVarySynth(v, 9, .4f);granolaVarySynth(w, 9, .4f);
      check(v == w && v.recipe == 5 && v.engine == GeHybrid && v != s, "SYNTH: a variation keeps the recipe, the same for a seed");
      for (int e = 0; e < GranolaSynthEngines; ++e) {
        GranolaSynth x;x.engine = e;granolaDrawSynthSound(x, 1, 21);granolaDrawSynthLine(x, 22);GranolaSynth y = x;granolaVarySynth(y, 3, .15f);
        check(y.recipe == x.recipe && y.engine == e && y != x, "every engine varies, even subtly");
      }
      GranolaSound c;uint32_t sd = 5;granolaRandomize(c, sd);const auto before = c.value;uint32_t s2 = 8;granolaVaryCloud(c, s2, .3f);
      float moved = 0;for (size_t k = 0; k < before.size(); ++k) moved = std::max(moved, std::fabs(c.value[k] - before[k]));
      check(moved > 0 && moved < .5f && c.value[GLevel] == before[GLevel], "a cloud moved a part of the way, its LEVEL kept");
      GranolaSound m;uint32_t s3 = 6;granolaRandomizeMangler(m, s3);const auto mb = m.mangle;uint32_t s4 = 7;granolaVaryMangler(m, s4, .3f);
      check(m.mangle != mb, "and a mangle"); }
    // The gesture: FUNC held, X held
    { Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
      auto func = [&] { e.action(Action::Shift2Down);e.action(Action::RandomizeColumn);e.action(Action::Shift2Up); };
      e.action(Action::TrackSettings);g.setting = GsSource;for (int i = 0; i < 4; ++i) e.action(Action::Right);e.action(Action::TrackSettings);
      check(t.holos, "(a HOLOS track)");
      { const HolosPatch was = t.hol;const uint32_t seed = t.holSeed, trim = t.holTrim;func();
        check(t.hol.recipe == was.recipe && !holEq(was, t.hol) && t.holSeed == seed && t.holTrim != trim && e.notice == holosRecipeName(was.recipe)
              && e.noticeDetail == "VARIATION", "FUNC + X held on HOLOS: a variation of its recipe, said so"); }
      { const auto was = t.hol;g.holRow[0] = 0;g.holPanel[0] = HuVoice;e.action(Action::RandomizeColumn);
        check(t.hol.unit[HuOut].v == was.unit[HuOut].v, "X held alone: still the module alone"); }
      e.action(Action::TrackSettings);g.setting = GsSource;e.action(Action::Left);e.action(Action::TrackSettings);check(t.weasel, "(WEASEL)");
      { const auto was = t.wsl;func();check(t.wsl.family == was.family && std::memcmp(&was, &t.wsl, sizeof was) && e.notice == wsl_family_name(was.family), "FUNC + X held on WEASEL"); }
      e.action(Action::TrackSettings);g.setting = GsSource;e.action(Action::Left);e.action(Action::TrackSettings);check(t.lilliput, "(LILLIPUT)");
      { const auto was = t.lil;func();check(t.lil.family == was.family && std::memcmp(&was, &t.lil, sizeof was), "FUNC + X held on LILLIPUT"); }
      e.action(Action::TrackSettings);g.setting = GsSource;e.action(Action::Left);check(t.synth, "(SYNTH)");
      { const auto was = t.syn;const auto serial = t.synthSerial;func();check(t.syn.recipe == was.recipe && t.syn != was && t.synthSerial != serial, "FUNC + X held in TRACK SETTINGS: the SYNTH varied, rendered anew"); }
      e.action(Action::TrackSettings);
      t.ballsy = true;uint32_t bs = 4;granolaRandomizeBallsy(t, bs);
      { const auto was = t.syn;const auto balls = t.balls;func();check(t.syn.recipe == was.recipe && t.syn != was && t.balls == balls, "on a BALLSY track: its SYNTH varied, the box as it was"); }
      t.ballsy = false;
      e.action(Action::TrackSettings);g.setting = GsSource;e.action(Action::Left);e.action(Action::TrackSettings);check(!t.synth && !t.lilliput, "(SAMPLE)");
      { const auto was = t.value;func();check(t.value != was && e.notice == "CLOUD", "on a SAMPLE track: the cloud"); }
      { e.page = Page::GranolaLfo;const auto v = t.value;func();check(t.value == v, "on the LFO page: not the patch");e.page = Page::GranolaTrack; } }
  }
  // ---- sessions: everything, with LIFEBLOOD beside it
  {
    auto dir = std::filesystem::temp_directory_path() / (std::string("granola-session-test") + "-" + std::to_string(getpid()));
    std::filesystem::remove_all(dir);
    GranolaState g;g.root = 7;g.scale = 3;g.keySet = true;g.lifeblood = true;g.fx.reverbDecay = 61;g.fx.delayTone = 20;g.fx.compThreshold = 42;g.fx.compRatio = 77;g.fx.compOn = true;g.fx.compMakeup = 31;
    g.track[2].path = "/card/AMALTHEA/SAMPLES/MUSIC/M0007 TEXTURE.wav";g.track[2].value[GSize] = .123f;g.track[2].tune = -5;g.track[2].reverb = .4f;
    g.track[2].filter = GfBandPass;g.track[2].cutoff = .42f;g.track[2].resonance = .8f;
    g.track[2].lfo[0] = {GLfoSquare, 1.5f, .5f};g.track[2].mod[GdBody][0] = 25;g.track[2].mod[GdReverb][3] = -40;
    g.snapshots[4].track[2].value[GDensity] = .77f;g.stored[4] = true;
    g.track[4].synth = true;granolaDrawSynthSound(g.track[4].syn, 5, 77);granolaDrawSynthLine(g.track[4].syn, 78);
    g.track[4].syn.value[GsyBlend] = 99;g.track[4].syn.line.octave = -1;g.track[4].path = "/card/kept.wav";
    g.track[5].synth = true;g.track[5].syn.engine = GeRings;granolaDrawSynthSound(g.track[5].syn, 20, 55);granolaDrawSynthLine(g.track[5].syn, 56);
    { uint32_t ls = 31;granolaRandomizeLfos(g.track[3], ls);g.track[3].lfoOff = true; }
    { g.snapshots[4].whole = true;auto &z = g.snapshots[4].track[5];z.synth = true;z.syn.engine = GeRussolo;granolaDrawSynthSound(z.syn, 30, 81);granolaDrawSynthLine(z.syn, 82);z.name = granolaSynthRecipeName(z.syn); }
    g.track[3].mute = true;g.track[5].solo = true;g.track[1].minLoop = 11;g.track[2].octave = -2;g.track[4].fadeIn = 5;g.track[2].fadeOut = 19;
    { auto &f = g.track[5];f.fugitive = true;uint32_t fs = 888;granolaRandomizeFugitive(f, fs);f.fugHead[3][FgOrnament - FgDirection] = .42f;f.fugSubject[FgHead - FgHead] = 1;
      auto &z = g.snapshots[4].track[5];z.fugitive = true;z.fugHead[1][FgEcho - FgDirection] = .61f; }
    g.track[4].ballsy = true;g.track[4].ballsySeed = 777;g.track[4].at(ByEcho) = .35f;g.track[4].at(ByWalls) = 1;g.snapshots[4].track[4].at(ByScatter) = .6f;
    g.track[1].mangler = true;g.track[1].mangleSeed = 4242;g.track[1].at(MgSplice) = .4f;g.track[1].at(MgEcho) = .3f;g.snapshots[4].track[1].at(MgGlitch) = .6f;
    g.track[0].lilliput = true;granolaLilDraw(g.track[0], 555, 7);g.track[0].lil.ch[2].level = 333;g.snapshots[4].whole = true;g.snapshots[4].track[3].lilliput = true;granolaLilDraw(g.snapshots[4].track[3], 556, 9);
    { auto &q = g.track[3];uint32_t qs = 321;granolaRandomizeBricks(q, qs, 7);q.bricks = true;q.at(BrHarmony) = .37f;auto &z = g.snapshots[4].track[3];granolaBrickClear(z);granolaBrickAdd(z, {3, -2});z.bricks = true; }
    LifebloodSession net;uint32_t seed = 9;
    net.network = growLifeblood({CharacterAny, 4, PathAny, GranolaTracks, 0x3f}, seed, DeviceSettings{});net.mix = 66;net.tempo = 97;
    std::string error;
    check(saveGranola(g, net, dir.string(), 3, error), "a session saves");
    check(scanGranola(dir.string())[3] == 1 && scanGranola(dir.string())[0] == 0, "the bank shows it");
    GranolaState back;LifebloodSession netBack;
    check(loadGranola(back, netBack, dir.string(), 3, error), "and loads");
    check(back.root == 7 && back.scale == 3 && back.keySet && back.lifeblood && back.fx.reverbDecay == 61, "key, LIFEBLOOD on, effects");
    check(back.fx.compThreshold == 42 && back.fx.compRatio == 77 && back.fx.compOn && back.fx.compMakeup == 31, "the COMPRESSOR");
    check(back.fx.delayTone == 20, "the DELAY's TONE");
    { // before build 115 TONE darkened alone (100 flat): it becomes the dark half
      std::ifstream in(granolaSessionPath(dir.string(), 3));std::string all((std::istreambuf_iterator<char>(in)), {});
      const size_t at = all.find("\nfx ") + 1, end = all.find('\n', at);
      all.replace(at, end - at, "fx 55 50 60 80 35 10 100 80 65 80 100 13 43 44");
      std::ofstream(granolaSessionPath(dir.string(), 5)) << all;
      GranolaState old;LifebloodSession oldNet;
      check(loadGranola(old, oldNet, dir.string(), 5, error) && old.fx.delayTone == 30, "an older session's TONE 60: DARK, the same cutoff");
      all.replace(at, std::string("fx 55 50 60 80 35 10 100 80 65 80 100 13 43 44").size(), "fx 55 50 100 80 35 10 100 80 65 80 100 13 43 44");
      std::ofstream(granolaSessionPath(dir.string(), 5)) << all;
      check(loadGranola(old, oldNet, dir.string(), 5, error) && old.fx.delayTone == 50, "an older session's TONE 100: FLAT");
      // before build 292 SPEED had nine steps and RESOLUTION five: no "pace" on the line
      { GranolaState h;h.track[0].fugitiveSeed = 3;const int was[4] = {0, 4, 5, 8}, now[4] = {3, FugitiveUnison, 6, 7};
        for (int k = 0; k < 4; ++k) h.track[0].fugHead[size_t(k)][FgSpeed - FgDirection] = granolaFugitiveValue(was[k], 9);
        h.track[0].fugSubject[FgRate - FgHead] = granolaFugitiveValue(3, 5);
        check(saveGranola(h, net, dir.string(), 5, error), "FUGITIVE's old steps written");
        std::ifstream one(granolaSessionPath(dir.string(), 5));std::string text((std::istreambuf_iterator<char>(one)), {});one.close();
        for (size_t p; (p = text.find(" pace 1")) != std::string::npos;) text.erase(p, 7);
        std::ofstream(granolaSessionPath(dir.string(), 5)) << text;
        bool right = loadGranola(old, oldNet, dir.string(), 5, error);
        for (int k = 0; k < 4; ++k) right &= granolaFugitiveStep(old.track[0].fugHead[size_t(k)][FgSpeed - FgDirection], FugitiveSpeeds) == now[k];
        check(right && granolaParamValue(FgRate, old.track[0].fugSubject[FgRate - FgHead]) == "1/16", "an older session's SPEEDs at the nearest, its RESOLUTION as it was"); }
      std::filesystem::remove(granolaSessionPath(dir.string(), 5)); }
    check(back.track[2].path == g.track[2].path && back.track[2].name == "M0007 TEXTURE", "the sample's path and name");
    check(std::fabs(back.track[2].value[GSize] - .123f) < 1e-5f && back.track[2].tune == -5 && std::fabs(back.track[2].reverb - .4f) < 1e-5f, "the track's sound");
    check(back.track[2].filter == GfBandPass && std::fabs(back.track[2].cutoff - .42f) < 1e-5f && std::fabs(back.track[2].resonance - .8f) < 1e-5f, "its filter");
    check(back.track[2].lfo[0].shape == GLfoSquare && std::fabs(back.track[2].lfo[0].rate - 1.5f) < 1e-5f && back.track[2].mod[GdBody][0] == 25 && back.track[2].mod[GdReverb][3] == -40, "its LFOs and matrix");
    check(back.stored[4] && !back.stored[3] && std::fabs(back.snapshots[4].track[2].value[GDensity] - .77f) < 1e-5f, "the snapshots");
    check(back.track[4].synth && back.track[4].syn == g.track[4].syn && back.track[4].path == "/card/kept.wav" && back.track[4].name == granolaSynthRecipeName(5), "the SYNTH, its sample kept");
    check(back.track[5].synth && back.track[5].syn == g.track[5].syn && back.track[5].syn.engine == GeRings && back.track[5].name == granola_rings_family_name(20), "a RINGS synth, its engine and family");
    check(back.track[3].lfoOff && back.track[3].mod == g.track[3].mod && !back.track[2].lfoOff, "LFOS OFF kept, with their routes");
    check(back.snapshots[4].track[5].synth && back.snapshots[4].track[5].syn == g.snapshots[4].track[5].syn && back.snapshots[4].track[5].syn.engine == GeRussolo, "a RUSSOLO synth in a snapshot");
    check(back.track[1].mangler && back.track[1].mangleSeed == 4242 && std::fabs(back.track[1].at(MgSplice) - .4f) < 1e-5f && std::fabs(back.track[1].at(MgEcho) - .3f) < 1e-5f, "MANGLER: the mode, the design, the mangle");
    check(std::fabs(back.snapshots[4].track[1].at(MgGlitch) - .6f) < 1e-5f && !back.track[2].mangler, "a snapshot holds the mangle");
    check(back.track[0].lilliput && !std::memcmp(&back.track[0].lil, &g.track[0].lil, sizeof g.track[0].lil) && back.track[0].lilSeed == 555 && back.track[0].name == lil_family_name(7), "LILLIPUT: its patch whole");
    check(back.snapshots[4].track[3].lilliput && !std::memcmp(&back.snapshots[4].track[3].lil, &g.snapshots[4].track[3].lil, sizeof(lil_patch_t)), "a snapshot holds LILLIPUT's");
    check(back.track[0].lilTrim != g.track[0].lilTrim || back.track[0].lilTrim > 0, "a loaded LILLIPUT is played into anew");
    { // WEASEL: on, kept while its track plays a sample, and in a snapshot
      GranolaState w;w.track[3].weasel = true;granolaWslDraw(w.track[3], 991, 5);w.track[3].wsl.pin[WS_SMOOTH][WD_SMEAR] = -45;w.track[3].wsl.v[WP_PITCH] = 30;
      w.track[3].path = "/card/AMALTHEA/SAMPLES/MUSIC/TAPE.wav";
      granolaWslDraw(w.track[1], 992, 9);w.track[1].weasel = false;w.track[1].path = "/card/b.wav";w.track[1].name = "B";
      w.stored[2] = true;w.snapshots[2].whole = true;w.snapshots[2].track[5].weasel = true;granolaWslDraw(w.snapshots[2].track[5], 993, 12);
      check(saveGranola(w, net, dir.string(), 6, error), "a WEASEL session saves");
      GranolaState wb;LifebloodSession wn;wb.track[3].wslTrim = 40;
      check(loadGranola(wb, wn, dir.string(), 6, error), "and loads");
      check(wb.track[3].weasel && !std::memcmp(&wb.track[3].wsl, &w.track[3].wsl, sizeof(wsl_patch_t)) && wb.track[3].wslSeed == 991 && wb.track[3].name == wsl_family_name(5) && wb.track[3].path == w.track[3].path,
            "WEASEL: its patch whole, its TAPE's path, the recipe's name");
      check(!wb.track[1].weasel && wb.track[1].wslSeed == 992 && !std::memcmp(&wb.track[1].wsl, &w.track[1].wsl, sizeof(wsl_patch_t)) && wb.track[1].name == "B", "kept while the track plays its sample");
      check(wb.snapshots[2].track[5].weasel && !std::memcmp(&wb.snapshots[2].track[5].wsl, &w.snapshots[2].track[5].wsl, sizeof(wsl_patch_t)) && wb.snapshots[2].track[5].name == wsl_family_name(12), "a snapshot holds WEASEL's");
      check(wb.track[3].wslTrim == 41, "a loaded WEASEL is played into anew");
      std::filesystem::remove(granolaSessionPath(dir.string(), 6)); }
    { // HOLOS: on, kept while its track plays a sample, and in a snapshot
      GranolaState w;w.track[2].holos = true;granolaHolDraw(w.track[2], 881, 4);w.track[2].hol.unit[HuVca].v[1] = 333;
      granolaHolDraw(w.track[1], 882, 7);w.track[1].holos = false;w.track[1].path = "/card/b.wav";w.track[1].name = "B";
      w.stored[3] = true;w.snapshots[3].whole = true;w.snapshots[3].track[4].holos = true;granolaHolDraw(w.snapshots[3].track[4], 883, 11);
      check(saveGranola(w, net, dir.string(), 6, error), "a HOLOS session saves");
      GranolaState wb;LifebloodSession wn;wb.track[2].holTrim = 40;const uint64_t built = wb.track[2].holBuild;
      check(loadGranola(wb, wn, dir.string(), 6, error), "and loads");
      check(wb.track[2].holos && holEq(wb.track[2].hol, w.track[2].hol) && wb.track[2].holSeed == 881 && wb.track[2].name == holosRecipeName(4),
            "HOLOS: its rack whole, the recipe's name");
      check(!wb.track[1].holos && wb.track[1].holSeed == 882 && holEq(wb.track[1].hol, w.track[1].hol) && wb.track[1].name == "B", "kept while the track plays its sample");
      check(wb.snapshots[3].track[4].holos && holEq(wb.snapshots[3].track[4].hol, w.snapshots[3].track[4].hol), "a snapshot holds HOLOS's");
      check(wb.track[2].holTrim != 40 && wb.track[2].holBuild != built, "a loaded HOLOS is built and played into anew");
      std::filesystem::remove(granolaSessionPath(dir.string(), 6)); }
    check(back.track[4].ballsy && back.track[4].bouncing() && back.track[4].ballsySeed == 777 && std::fabs(back.track[4].at(ByEcho) - .35f) < 1e-5f && back.track[4].at(ByWalls) == 1, "BALLSY: the mode, the design, the box");
    check(std::fabs(back.snapshots[4].track[4].at(ByScatter) - .6f) < 1e-5f && !back.track[5].ballsy, "a snapshot holds BALLSY's");
    { const auto &f = back.track[5], &o = g.track[5];bool same = f.fugitiveSeed == o.fugitiveSeed;
      for (int h = 0; h < FugitiveHeads; ++h) for (int p = 0; p < FugitiveHeadParams; ++p) same &= std::fabs(f.fugHead[size_t(h)][size_t(p)] - o.fugHead[size_t(h)][size_t(p)]) < 1e-5f;
      for (int p = 0; p < FugitiveSubjectParams; ++p) same &= std::fabs(f.fugSubject[size_t(p)] - o.fugSubject[size_t(p)]) < 1e-5f;
      check(f.fleeing() && same && f.fugSelected() == 3 && std::fabs(f.at(FgOrnament) - .42f) < 1e-5f, "FUGITIVE: the mode, the subject, every head");
      check(back.snapshots[4].track[5].fugitive && std::fabs(back.snapshots[4].track[5].fugHead[1][FgEcho - FgDirection] - .61f) < 1e-5f && !back.track[4].fugitive, "a snapshot holds FUGITIVE's"); }
    { const auto &q = back.track[3], &w = g.track[3];check(q.bricks && q.brickCount == w.brickCount && q.brickNote == w.brickNote && q.brickSeed == w.brickSeed && std::fabs(q.at(BrHarmony) - .37f) < 1e-5f && granolaBrickLength(q) == granolaBrickLength(w), "BRICKLAYER: the mode, the notes, the values");
      const auto &z = back.snapshots[4].track[3];check(z.bricks && z.brickCount == 1 && z.brickNote[0] == BrickNote{3, -2} && !back.track[2].bricks, "a snapshot holds BRICKLAYER's"); }
    check(back.track[2].octave == -2 && back.track[0].octave == 0, "OCTAVE");
    check(back.track[4].fadeIn == 5 && back.track[4].fadeOut == 0 && back.track[2].fadeOut == 19 && back.track[0].fadeIn == 0, "FADE IN and FADE OUT");
    check(back.track[1].minLoop == 11 && back.track[2].minLoop == GranolaMinLoopDefault, "MANGLER's MIN LOOP, per track");
    { // builds 106-107 kept one MIN LOOP for the session: it becomes every track's (a track's own line wins)
      std::ifstream in(granolaSessionPath(dir.string(), 3));std::string all((std::istreambuf_iterator<char>(in)), {});
      all.insert(all.find('\n') + 1, "mangler 9\n");
      std::ofstream(granolaSessionPath(dir.string(), 5)) << all;
      GranolaState old;LifebloodSession oldNet;
      check(loadGranola(old, oldNet, dir.string(), 5, error) && old.track[0].minLoop == 9 && old.track[1].minLoop == 11, "a session's MIN LOOP of builds 106-107 reaches every track");
      std::filesystem::remove(granolaSessionPath(dir.string(), 5)); }
    { bool heard = true;for (int k = 0; k < GranolaTracks; ++k) heard &= back.audible(k);check(heard, "a session saved with a MUTE and a SOLO loads with every track heard"); }
    check(netBack.mix == 66 && netBack.tempo == 97 && netBack.network.count() == net.network.count(), "LIFEBLOOD's settings and network");
    { // a session written before PITCH (ten values a sound) still loads, PITCH at its centre
      std::ifstream in(granolaSessionPath(dir.string(), 3));std::string all((std::istreambuf_iterator<char>(in)), {}), out, line;
      std::istringstream lines(all);
      while (std::getline(lines, line)) {
        if (line == "AMALTHEA GRANOLA 6") line = "AMALTHEA GRANOLA 1";
        if (line.rfind("tempo ", 0) == 0 || line.rfind("synth ", 0) == 0 || line.rfind("mode ", 0) == 0) continue;
        if (line.rfind("track ", 0) == 0 || line.rfind("snapshot ", 0) == 0) {   // drop the eleventh value
          std::istringstream w(line);std::vector<std::string> f;std::string x;while (w >> x) f.push_back(x);
          size_t first = line[0] == 't' ? 2 : 3;
          // the LFOs as they were: two, each with a target and a depth (LFO 1: SQUARE on BODY, 25 %)
          f.resize(first + GranolaParams + 10);
          for (const char *x : {"5", "7", "1.5", "0.25", "0.5", "0", "2", "0.2", "0.3", "0"}) f.push_back(x);
          auto filterAt = f.begin() + long(first + GranolaParams + 5);   // after TUNE FINE PAN WIDTH RING
          f.erase(filterAt, filterAt + 3);f.insert(f.begin() + long(first + GranolaParams + 5), "0.5");   // BRIGHT
          f.erase(f.begin() + long(first + GPitch));
          line.clear();for (auto &s : f) line += (line.empty() ? "" : " ") + s;
        }
        out += line + "\n";
      }
      std::ofstream(granolaSessionPath(dir.string(), 6)) << out;
      GranolaState old;LifebloodSession oldNet;
      check(loadGranola(old, oldNet, dir.string(), 6, error), "an older session loads");
      check(std::fabs(old.track[2].value[GSize] - .123f) < 1e-5f && old.track[2].value[GPitch] == .5f && old.track[2].lfo[0].shape == GLfoSquare && old.track[2].mod[GdBody][0] == 25, "with its sound, its LFO as a route and PITCH centred");
      check(old.track[2].filter == GfOff && std::fabs(old.track[2].reverb - .4f) < 1e-5f, "BRIGHT dropped, the filter off, the sends kept");
    }
    { std::ofstream f(granolaSessionPath(dir.string(), 5)); f << "nonsense\n"; }
    check(scanGranola(dir.string())[5] == 2 && !loadGranola(back, netBack, dir.string(), 5, error), "a damaged file is refused and marked");
    std::filesystem::remove_all(dir);
  }
  // ---- SNAPSHOTS hold the whole machine
  {
    GranolaState g;LifebloodSession net;uint32_t seed = 21;
    net.network = growLifeblood({CharacterAny, 4, PathAny, GranolaTracks, 0x3f}, seed, DeviceSettings{});net.mix = 70;net.tempo = 101;net.master.compOn = 1;
    g.root = 4;g.scale = 3;g.keySet = true;g.lifeblood = true;g.fx.reverbDecay = 12;g.track[2].out = 7;
    g.track[0].path = "/a.wav";g.track[0].name = "A";g.track[0].value[GLevel] = .3f;g.track[0].playing = true;
    g.track[1].synth = true;granolaDrawSynthSound(g.track[1].syn, 3, 33);granolaDrawSynthLine(g.track[1].syn, 34);
    g.track[2].mangler = true;g.track[2].minLoop = 12;g.track[2].octave = 2;g.track[3].mute = true;g.track[4].solo = true;g.track[5].fadeOut = 9;
    granolaStoreSnapshot(g, 63, &net);
    const auto shot = g;const auto netShot = net;
    check(g.stored[63] && g.snapshots[63].whole && g.snapshots[63].network && g.snapshots[63].track[0].playing && !g.snapshots[63].track[1].playing, "a snapshot is stored whole, PLAY too");
    // everything moves
    g.root = 9;g.scale = 2;g.lifeblood = false;g.fx.reverbDecay = 80;g.track[2].out = 1;
    g.track[0].path = "/b.wav";g.track[0].value[GLevel] = .9f;g.track[0].playing = false;g.track[1].playing = true;
    g.track[1].synth = false;g.track[1].path = "/c.wav";
    g.track[2].mangler = false;g.track[2].minLoop = 3;g.track[2].octave = -1;g.track[3].mute = false;g.track[4].solo = false;
    uint32_t other = 5;net.network = growLifeblood({CharacterAny, 6, PathAny, GranolaTracks, 0x3f}, other, DeviceSettings{});net.mix = 20;net.tempo = 140;net.master.compOn = 0;
    const auto reload0 = g.reload[0], heads = g.heads[3];
    granolaRecallSnapshot(g, 63, &net);
    check(g.root == 4 && g.scale == 3 && g.keySet && g.lifeblood && g.fx.reverbDecay == 12 && g.track[2].out == 7, "recalled: the key, LIFEBLOOD on, the effects, a track's OUT");
    check(g.track[0].path == "/a.wav" && g.reload[0] != reload0 && std::fabs(g.track[0].value[GLevel] - .3f) < 1e-6f, "a track's sample (loaded again) and LEVEL");
    check(g.track[0].playing && !g.track[1].playing && g.heads[3] != heads && g.activeSnapshot == 63, "PLAY as it was stored, the playheads to POSITION");
    check(g.track[1].synth && g.track[1].syn == shot.track[1].syn, "a SYNTH track");
    check(g.track[2].mangler && g.track[2].minLoop == 12 && g.track[2].octave == 2 && g.track[3].mute && g.track[4].solo, "MODE, MIN LOOP, OCTAVE, MUTE and SOLO");
    check(net.mix == 70 && net.tempo == 101 && net.master.compOn == 1 && net.network.count() == netShot.network.count() && net.network.link == netShot.network.link, "LIFEBLOOD's network and settings");
    g.root = 5;auto serial = g.track[1].synthSerial;granolaRecallSnapshot(g, 63, &net);
    check(g.track[1].synthSerial != serial, "a SYNTH renders again when the key differs");
    serial = g.track[1].synthSerial;const auto again = g.reload[0];granolaRecallSnapshot(g, 63, &net);
    check(serial == g.track[1].synthSerial && again == g.reload[0], "nothing loads or renders when it is the same");
    // in the session
    auto dir = std::filesystem::temp_directory_path() / (std::string("granola-snapshot-test") + "-" + std::to_string(getpid()));
    std::filesystem::remove_all(dir);std::string error;
    check(saveGranola(shot, netShot, dir.string(), 2, error), "a session with a whole snapshot saves");
    GranolaState back;LifebloodSession netBack;
    check(loadGranola(back, netBack, dir.string(), 2, error), "and loads");
    const auto &b = back.snapshots[63];
    check(back.stored[63] && b.whole && b.root == 4 && b.scale == 3 && b.keySet && b.lifeblood && b.fx.reverbDecay == 12 && b.track[2].out == 7, "the snapshot's key, effects, a track's OUT");
    check(b.track[0].path == "/a.wav" && b.track[0].name == "A" && std::fabs(b.track[0].value[GLevel] - .3f) < 1e-6f, "its sample and LEVEL");
    check(b.track[1].synth && b.track[1].syn == shot.track[1].syn && b.track[1].name == granolaSynthRecipeName(shot.track[1].syn), "its SYNTH");
    check(b.track[2].mangler && b.track[2].minLoop == 12 && b.track[2].octave == 2 && !b.track[3].mute && !b.track[4].solo && !b.track[0].mangler, "its MODE, MIN LOOP and OCTAVE; its MUTE and SOLO let go");
    check(b.track[5].fadeOut == 9 && back.snapshots[63].track[0].fadeOut == 0, "its fades");
    check(b.play && b.track[0].playing && !b.track[1].playing && !back.track[0].playing, "its PLAY (and loading starts nothing)");
    { auto t = back;t.track[0].playing = false;t.track[2].playing = true;granolaRecallSnapshot(t, 63, &netBack);
      check(t.track[0].playing && !t.track[2].playing, "a loaded snapshot recalls PLAY"); }
    { auto t = back;t.snapshots[63].play = false;t.track[2].playing = true;granolaRecallSnapshot(t, 63, &netBack);
      check(t.track[2].playing && !t.track[0].playing, "a snapshot saved before build 131 leaves PLAY alone"); }
    check(b.network && b.network->mix == 70 && b.network->tempo == 101 && b.network->master.compOn == 1 && b.network->network.link == netShot.network.link && b.network->network.count() == netShot.network.count(), "its LIFEBLOOD");
    { // a session saved before build 111: its snapshots hold the sounds, and recall those alone
      std::ifstream in(granolaSessionPath(dir.string(), 2));std::string all((std::istreambuf_iterator<char>(in)), {}), out, line;
      std::istringstream lines(all);
      while (std::getline(lines, line)) if (line.rfind("snap", 0) != 0 || line.rfind("snapshot ", 0) == 0) out += line + "\n";
      std::ofstream(granolaSessionPath(dir.string(), 4)) << out;
      GranolaState old;LifebloodSession oldNet;
      check(loadGranola(old, oldNet, dir.string(), 4, error) && old.stored[63] && !old.snapshots[63].whole, "an older session's snapshot loads, as sounds");
      old.root = 11;old.track[2].octave = -3;old.track[0].value[GLevel] = .8f;const auto r = old.reload[0];
      granolaRecallSnapshot(old, 63, &oldNet);
      check(old.root == 11 && old.track[2].octave == -3 && r == old.reload[0] && std::fabs(old.track[0].value[GLevel] - .3f) < 1e-6f, "and recalls the sounds alone");
    }
    std::filesystem::remove_all(dir);
  }
  // ---- LIFEBLOOD fed by the six tracks
  {
    AudioStats stats;FxAudio fx(stats);GranolaAudio g;g.activate(true);
    GranolaState st;st.playAll(true);
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};
    samples[2] = granolaFromFrames(tone(3, {330}, .7), 44100, "T3");
    g.submit(st, samples);
    fx.setSource(&g);
    LifebloodNetwork n = blankLifeblood();uint32_t seed = 3;
    lifebloodSetInputs(n, GranolaTracks, 0x3f, seed);n.generation = 1;
    DeviceSettings device;
    check(fx.submit(n, 120, 50, false, device), "the network is accepted");
    fx.activate(true);
    std::vector<float> out(44100 * 2 * 2);
    for (size_t at = 0; at < out.size() / 2; at += 256) fx.render(out.data() + at * 2, int(std::min<size_t>(256, out.size() / 2 - at)));
    check(rms(out, 22050) > .03, "the tracks reach LIFEBLOOD's output");
    check((stats.lifebloodHeard.load() >> 2) & 1, "track 3 is heard");
  }
  // ---- the filter cuts what it should; the delay is heard after the cloud stops
  {
    auto s = granolaFromFrames(tone(3, {220, 5000}, .5), 44100, "TWO");
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = s;
    auto highs = [&](int mode) {
      GranolaAudio a;a.activate(true);GranolaState st;st.playAll(true);st.track[0].reverb = 0;
      st.track[0].filter = mode;st.track[0].cutoff = .26f;st.track[0].resonance = .2f;   // ~120 Hz
      a.submit(st, samples);auto out = run(a, 1.5);
      double hi = 0, x1 = 0;for (size_t i = 22050; i + 1 < out.size() / 2; ++i) { double x = out[i * 2]; hi += (x - x1) * (x - x1); x1 = x; }
      return hi;
    };
    check(highs(GfLowPass) < highs(GfOff) * .01, "LOW PASS at 120 Hz takes the highs away");
    check(highs(GfHighPass) > highs(GfOff) * .5, "HIGH PASS at 120 Hz keeps them");
    GranolaAudio a;a.activate(true);GranolaState st;st.playAll(true);st.track[0].reverb = 0;st.track[0].delay = 1;
    a.submit(st, samples);auto on = run(a, 1);st.playAll(false);a.submit(st, samples);auto tail = run(a, 1.2);
    check(rms(tail, 0) > rms(on, 0) * .15, "a full DELAY send is clearly heard once the cloud stops");
  }
  // ---- a MATRIX route moves its destination: LFO 1 on CUTOFF changes the sound over time
  {
    auto s = granolaFromFrames(tone(3, {220, 3000}, .5), 44100, "TWO");
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = s;
    GranolaAudio a;a.activate(true);GranolaState st;st.playAll(true);st.track[0].reverb = 0;
    st.track[0].filter = GfLowPass;st.track[0].cutoff = .55f;st.track[0].lfo[0] = {GLfoSquare, .5f, 0};st.track[0].mod[GdCutoff][0] = 100;
    a.submit(st, samples);auto out = run(a, 4);
    auto highs = [&](size_t from, size_t to) { double hi = 0, x1 = 0; for (size_t i = from; i < to; ++i) { double x = out[i * 2]; hi += (x - x1) * (x - x1); x1 = x; } return hi; };
    const double open = highs(22050, 44100), shut = highs(22050 + 44100, 88200);   // square: up the first second, down the next
    check(open > shut * 4, "a route on CUTOFF opens and closes the filter");
  }
  // ---- the COMPRESSOR pulls a loud cloud down; OFF (as it starts) it leaves it alone
  {
    for (int h = 0; h < McHosts; ++h) { std::set<std::string> names;for (int k = 0; k < McProfiles; ++k) { names.insert(mcProfile(h, k).name);const auto &v = mcProfile(h, k).v;
        check(mcProfileOf(h, v) == k && std::min({v.threshold, v.ratio, v.attack, v.release, v.makeup}) >= 0 && std::max({v.threshold, v.ratio, v.attack, v.release, v.makeup}) <= 100, ("a profile is found again from its knobs: " + std::string(mcProfile(h, k).name)).c_str()); }
      check(int(names.size()) == McProfiles, "every profile its own name"); }
    { GranolaState g;check(!g.fx.compOn && granolaFxValue(g.fx, GtCompressor, 0) == "OFF" && granolaFxValue(g.fx, GtCompressor, 1) == "GLUE", "the COMPRESSOR starts off, on GLUE");
      granolaSettingsStep(g, GtCompressor, 0, 1, false);granolaSettingsStep(g, GtCompressor, 1, -1, false);check(g.fx.compOn && granolaFxValue(g.fx, GtCompressor, 1) == "CRUSHED", "ON; LEFT from the first PROFILE: the last");
      granolaSettingsStep(g, GtCompressor, 6, 1, false);check(granolaFxValue(g.fx, GtCompressor, 1) == "CUSTOM", "a knob turned: CUSTOM"); }
    auto s = granolaFromFrames(tone(3, {220, 330}, .8), 44100, "LOUD");
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = s;
    auto level = [&](int threshold, bool on) {
      GranolaAudio a;a.activate(true);GranolaState st;st.playAll(true);st.track[0].reverb = 0;st.fx.compThreshold = threshold;st.fx.compRatio = 100;st.fx.compMakeup = 0;st.fx.compOn = on;
      a.submit(st, samples);return rms(run(a, 2), 44100);
    };
    const double open = level(100, true), squeezed = level(5, true), off = level(5, false);
    check(squeezed < open * .6, "a low THRESHOLD compresses");
    check(off >= open * .999, "OFF: nothing is compressed, whatever the knobs say");
  }
  // ---- real sessions (GRANOLA_SESSIONS=<bank folder>, e.g. a backup): every saved slot still loads
  if (const char *bank = getenv("GRANOLA_SESSIONS")) {
    auto state = scanGranola(bank);
    for (int k = 0; k < GranolaSessionSlots; ++k) {
      if (!state[size_t(k)]) continue;
      GranolaState g;LifebloodSession n;std::string error;
      const bool ok = loadGranola(g, n, bank, k, error);
      printf("slot %d: %s\n", k + 1, ok ? "loads" : error.c_str());
      check(ok, "a saved session loads");
    }
  }
  // ---- a real file (GRANOLA_WAV=<path>): loads and plays
  if (const char *wav = getenv("GRANOLA_WAV")) {
    std::string error;auto s = granolaLoad(wav, error);
    check(bool(s), error.c_str());
    GranolaAudio a;a.activate(true);GranolaState st;st.playAll(true);
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = s;
    st.track[0].value[GBody] = .5f;a.submit(st, samples);
    auto out = run(a, 3);
    printf("%s: %.1f s, rms %.3f\n", s->name.c_str(), s->seconds(), rms(out, 22050));
    check(rms(out, 22050) > .01, "the file's cloud sounds");
  }
  // ---- the screens
  // ---- the RECORDER: armed, a take starts when a track plays and ends after the tail
  {
    namespace fs = std::filesystem;
    auto folder = fs::temp_directory_path() / (std::string("granola-recorder-test") + "-" + std::to_string(getpid()));
    fs::remove_all(folder);fs::create_directories(folder);
    auto sine = granolaFromFrames(tone(4, {220}, .7), 44100, "SINE");
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = sine;
    StudioRecorder r;std::string err;
    GranolaAudio a;a.activate(true);a.setRecorder(&r);
    GranolaState st;st.playAll(false);st.track[0].reverb = 0;a.submit(st, samples);
    check(r.arm(folder.string(), StudioSource::Granola, true, 2, err), "the recorder arms for GRANOLA");
    run(a, .5);
    check(r.state() == RecordArmed, "armed with every track stopped: nothing is recorded");
    st.track[0].playing = true;a.submit(st, samples);run(a, 1);
    check(r.state() == RecordRunning, "a track playing starts the take");
    st.playAll(false);a.submit(st, samples);run(a, .1);
    check(r.state() == RecordTail, "every track stopped: the tail records");
    run(a, 4);
    check(r.state() == RecordArmed, "the tail ends; the recorder stays armed");
    StudioTakeResult t;bool done = false;
    for (int i = 0; i < 500 && !done; ++i) { done = r.poll(t); if (!done) std::this_thread::sleep_for(std::chrono::milliseconds(10)); }
    check(done && !t.failed && t.name == "TAKE-001" && t.stems == 1, "TAKE-001 with one stem");
    check(t.frames > 44100 && t.frames < uint64_t(44100 * 4), "the take runs from the start to the end of the tail");
    check(fs::exists(fs::path(t.folder) / "mix.wav") && fs::exists(fs::path(t.folder) / "stem-01-track-01.wav") && !fs::exists(fs::path(t.folder) / "stem-02-track-02.wav"), "a mix, and a stem only for the track with a sound");
    auto takes = scanStudioTakes(folder.string());
    check(takes.size() == 1 && takes[0].source == "GRANOLA", "take.txt names GRANOLA");
    r.disarm();a.setRecorder(nullptr);fs::remove_all(folder);
    // SHIFT + A in GRANOLA asks to arm, as in the TRACKER; A alone still opens the LFOs.
    Editor e;e.openGranola();
    check(e.recordSource() == int(StudioSource::Granola), "GRANOLA records as GRANOLA");
    int before = e.recordRequests;Page was = e.page;
    e.shift = true;e.action(Action::ColumnSettings);e.shift = false;
    check(e.recordRequests == before + 1 && e.page == was, "SHIFT + A: arm or disarm");
  }
  { // PERFORMANCE: B held, anything changed, B held again: back as it was
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;
    auto &t = g.track[1];g.selected = 1;t.path = "/card/a.wav";t.name = "A";t.value[GSize] = .3f;t.playing = true;
    { uint32_t ls = 5;granolaRandomizeLfos(t, ls); }
    g.track[2].synth = true;granolaDrawSynthSound(g.track[2].syn, 3, 9);g.root = 2;g.scale = 1;g.fx.reverbLevel = 40;
    g.stored[0] = true;granolaStoreSnapshot(g, 0, e.granolaLifeblood.get());g.activeSnapshot = 0;
    const auto before = g.track;const auto fx = g.fx;const uint64_t serial2 = g.track[2].synthSerial;
    e.page = Page::GranolaTrack;e.action(Action::LockParams);
    check(g.perf && e.notice == "PERFORMANCE ON", "B held: PERF on");
    t.value[GSize] = .9f;e.action(Action::LockFxLfos);check(t.lfoOff, "the LFOs switched off in PERF");
    e.action(Action::RandomizeColumn);t.mute = true;t.octave = 2;g.track[2].ballsy = true;g.track[2].at(ByEcho) = .8f;
    g.root = 5;g.fx.reverbLevel = 90;g.track[3].playing = true;
    e.page = Page::GranolaSnapshots;g.snapshotSlot = 4;e.action(Action::SavePattern);check(g.stored[4], "a snapshot stored in PERF");
    const auto heads = g.heads;
    e.page = Page::GranolaSettings;e.action(Action::LockParams);
    check(!g.perf && e.notice == "PERFORMANCE OFF", "B held again (in TRACK SETTINGS too): PERF off");
    check(std::fabs(t.value[GSize] - .3f) < 1e-6f && !t.lfoOff && t.lfo[0].shape == before[1].lfo[0].shape && t.mod == before[1].mod, "the cloud and the LFOs as they were");
    check(!t.mute && t.octave == 0 && !g.track[2].ballsy && g.track[2].at(ByEcho) == before[2].at(ByEcho), "the MIXER, OCTAVE and MODE as they were");
    check(g.root == 2 && g.fx.reverbLevel == fx.reverbLevel && g.activeSnapshot == 0, "the key, the effects, the snapshot in use");
    check(g.track[2].synthSerial != serial2, "the SYNTH renders again in its own key");
    check(t.playing && g.track[3].playing && g.heads == heads, "the transport untouched, no playhead jumps");
    check(g.stored[4], "the snapshot stored in PERF stays");
    // Saved during PERF: the session as it was before PERF.
    e.page = Page::GranolaTrack;e.action(Action::LockParams);t.value[GSize] = .7f;g.root = 9;
    { auto copy = g;LifebloodSession net = *e.granolaLifeblood;granolaPerfUndone(copy, &net);
      check(!copy.perf && std::fabs(copy.track[1].value[GSize] - .3f) < 1e-6f && copy.root == 2, "saving in PERF saves the state before it");
      check(g.perf && std::fabs(t.value[GSize] - .7f) < 1e-6f, "and PERF goes on"); }
    e.page = Page::GranolaSnapshots;e.action(Action::LockParams);check(g.perf, "B held on the SNAPSHOTS page does nothing");
    e.page = Page::GranolaTrack;
    auto kept = e.granola;e.leaveAppliance();
    check(!kept->perf && std::fabs(kept->track[1].value[GSize] - .3f) < 1e-6f && kept->root == 2, "leaving GRANOLA ends PERF, undone");
    check(!e.granola && !e.granolaLifeblood, "leaving GRANOLA drops it");
    e.openGranola();check(e.granola && e.granola->root == GranolaState{}.root && e.granola->activeSession < 0 && !e.granola->perf && e.granola->tracks == 1, "entered again: a blank slate");
    { auto &h = *e.granola;h.root = 7;h.activeSession = 2;const uint64_t was = h.born;
      e.page = Page::GranolaSessions;h.sessionSlot = 0;e.action(Action::Up);check(h.sessionNew, "UP from the top row: onto +");
      e.action(Action::Enter);check(e.granola->born != was && e.granola->root == GranolaState{}.root && e.granola->activeSession < 0 && e.page == Page::GranolaTrack, "ENTER on +: a blank slate"); }
  }
  { // Every pixel GRANOLA draws is opaque: the screen shows one without its alpha as black (build 118's BALLSY did)
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;auto &t = g.track[0];
    t.synth = true;t.ballsy = true;t.ballsySeed = 3;t.playing = true;g.selected = 0;e.page = Page::GranolaTrack;
    BallsyControls k;k.scaleSize = 7;k.balls = 6;k.sides = 9;k.echo = .5f;k.harmony = .5f;k.playing = true;
    Ballsy b;b.reset(3);std::vector<float> o(512);AudioStats st;
    for (int i = 0; i < 44100 * 3 / 256; ++i) { b.render(o.data(), 256, k, nullptr);if (i % 6 == 0) { g.ballsy[0] = b.view();Canvas c(1024, 768);drawUI(c, e, st); } }
    for (int p : {int(BySpeed), int(ByBalls), int(ByWalls)}) {
      g.param = p == ByWalls ? ByBalls : p;e.shift = p == ByWalls;
      Canvas c(1024, 768);drawUI(c, e, st);int clear = 0;for (uint32_t px : c.pixels) clear += (px >> 24) != 0xff;
      check(clear == 0, "BALLSY's page and cells: every pixel opaque");
    }
    e.shift = false;
    { t.ballsy = false;t.fugitive = true;uint32_t fs = 5;granolaRandomizeFugitive(t, fs);
      auto q = granolaFugitiveControls(t.fugHead, t.fugSubject);q.scaleSize = 7;q.playing = true;q.heads = 4;
      Fugitive f;for (int i = 0; i < 44100 * 2 / 256; ++i) { f.render(o.data(), 256, q, nullptr);if (i % 6 == 0) { g.fugitive[0] = f.view();Canvas c(1024, 768);drawUI(c, e, st); } }
      for (int p : {int(FgHead), int(FgDirection), int(FgTranspose), int(FgChord)}) {
        g.param = p == FgChord ? FgDirection : p;e.shift = p == FgChord;
        Canvas c(1024, 768);drawUI(c, e, st);int clear = 0;for (uint32_t px : c.pixels) clear += (px >> 24) != 0xff;
        check(clear == 0, "FUGITIVE's page and cells: every pixel opaque");
      }
      e.shift = false;t.fugitive = false; }
    { t.bricks = true;uint32_t bs = 5;granolaRandomizeBricks(t, bs, granolaScaleSize(g.scale));
      auto q = granolaBricksControls(t.brick.data());q.note = t.brickNote;q.count = t.brickCount;q.playing = true;
      Bricks b;for (int i = 0; i < 44100 * 2 / 256; ++i) { b.render(o.data(), 256, q, nullptr);if (i % 6 == 0) { g.bricks[0] = b.view();Canvas c(1024, 768);drawUI(c, e, st); } }
      const int was = g.scale;
      for (int scale : {was, 0, 5}) for (int area : {int(BaKeys), int(BaCells), int(BaNotes)}) for (int length : {8, 32}) {
        g.scale = scale;g.brickArea[0] = uint8_t(area);t.at(BrLength) = granolaFugitiveValue(length - 1, BricksMax);g.param = length == 8 ? BrDirection : BrClimb;
        Canvas c(1024, 768);drawUI(c, e, st);int clear = 0;for (uint32_t px : c.pixels) clear += (px >> 24) != 0xff;
        check(clear == 0, "BRICKLAYER's page: every pixel opaque");
      }
      g.scale = was;t.bricks = false; }
    t.ballsy = false;t.synth = false;t.lilliput = true;granolaLilDraw(t, 8, -1);
    for (int c = 0; c < LIL_NCH; ++c) { g.lil[0].meter[size_t(c)] = .1f * float(c);g.lil[0].alive[size_t(c)] = c % 3 != 0;g.lil[0].now[size_t(c)] = t.lil.ch[c]; }
    for (int ch : {0, 5}) { g.lilChannel[0] = uint8_t(ch);Canvas c(1024, 768);drawUI(c, e, st);int clear = 0;for (uint32_t px : c.pixels) clear += (px >> 24) != 0xff;check(clear == 0, "LILLIPUT's racks and cells: every pixel opaque"); }
    t.lilliput = false;t.weasel = true;granolaWslDraw(t, 8, -1);
    for (int m = 0; m < WSL_MODULES; ++m) g.wsl[0].module[m] = .12f * float(m);
    g.wsl[0].head[0] = .3f;g.wsl[0].head[1] = .7f;g.wsl[0].splice = .1f;g.wsl[0].mem_len = 8;g.wsl[0].memory[2] = -.5f;g.wsl[0].env[0] = .6f;g.wsl[0].gate[1] = .8f;g.wsl[0].out = .5f;
    for (int m = 0; m < WSL_MODULES; ++m)
      for (int patch = 0; patch < 2; ++patch) {
        g.wslModule[0] = uint8_t(m);g.wslPatch = patch;g.wslSrc = m % WSL_NSRC;g.wslDst = (m * 5) % WSL_NDST;
        Canvas c(1024, 768);drawUI(c, e, st);int clear = 0;for (uint32_t px : c.pixels) clear += (px >> 24) != 0xff;
        check(clear == 0, "WEASEL's modules, cells and PATCH: every pixel opaque");
      }
    g.wslPatch = false;
  }
  if (const char *dir = getenv("GRANOLA_SCREENSHOTS")) {
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;
    auto s = granolaFromFrames(tone(3, {220, 330, 440}, .6), 44100, "M0007 TEXTURE");
    g.track[0].name = s->name;g.track[0].peaks = s->peaks;g.track[0].seconds = s->seconds();g.track[0].path = "x";
    for (size_t i = 0; i < g.track[0].peaks.size(); ++i) g.track[0].peaks[i] *= float(.3 + .7 * std::fabs(std::sin(i * .02)));
    g.track[2].path = "y";g.meter[0] = .5f;g.meter[2] = .3f;g.playAll(true);g.track[1].playing = false;g.keySet = true;g.root = 9;
    liveFrom(g.live[0], g.track[0]);g.live[0][GPosition] = .37f;g.live[0][GSpray] = .4f;g.head[0] = .37f;
    for (int i = 0; i < 24; ++i) g.grains[0][size_t(i)] = {float(.37 + .05 * std::sin(i * 1.3)), float(i) / 24};
    g.track[0].lfo[0] = {GLfoSine, .3f, 0};g.track[0].mod[GdSize][0] = 40;g.live[0][GSize] = .7f;
    AudioStats st;
    auto shot = [&](const std::string &name) { Canvas c(1024, 768); drawUI(c, e, st); writePPM(c, std::string(dir) + "/granola-" + name + ".ppm"); };
    shot("track");
    e.recordState = 2;e.recordSeconds = 83;shot("recording");e.recordState = 0;
    e.notice = "SIZE";e.noticeDetail = "120 MS";e.noticeDetailSerial = ++e.noticeSerial;shot("popup");e.notice.clear();
    g.param = GShape;e.action(Action::Right);shot("popup-shape");e.notice.clear();
    g.param = GLevel;e.shift = true;shot("track-pan");g.param = GSpray;shot("track-width");e.shift = false;
    { auto &k = g.track[size_t(g.selected)];e.shift = true;e.action(Action::Up);shot("octave");e.action(Action::Down);e.action(Action::Down);shot("octave-down");e.action(Action::Up);e.shift = false;e.notice.clear();
      g.track[2].octave = -1;k.octave = 2;shot("octave-badges");g.track[2].octave = 0;k.octave = 0; }
    { uint32_t seed = 77;granolaRandomizeLfos(g.track[0], seed);g.lfoNow[0] = {.6f, -.3f, .9f, 0};
      e.page = Page::GranolaLfo;g.lfoTab = 0;g.lfoRow = 4;shot("lfos");
      g.lfoTab = 1;g.lfoRow = GdCutoff;g.lfoColumn = 1;g.lfoEdit = true;shot("matrix");g.lfoEdit = false;g.lfoRow = -1;shot("matrix-die");
      g.track[0].lfoOff = true;g.lfoTab = 0;g.lfoRow = 4;shot("lfos-off");g.lfoTab = 1;g.lfoRow = GdCutoff;shot("matrix-off");g.track[0].lfoOff = false; }
    e.page = Page::GranolaSettings;shot("settings");
    { auto &k = g.track[size_t(g.selected)];const int setting = g.setting;
      g.setting = GsCutoff;k.filter = GfLowPass;shot("settings-tone");k.filter = GfOff;
      g.setting = GsDelay;k.delay = .3f;shot("settings-mix");k.delay = 0;
      g.setting = GsFadeIn;k.fadeIn = 9;k.fadeOut = 14;shot("settings-fade");k.fadeIn = k.fadeOut = 0;g.setting = setting; }
    g.shelves = {{"BALANCED", "MUSIC", {{"a", "M0001 BALANCED"}, {"a2", "M0004 BALANCED"}}}, {"CHAOTIC", "MUSIC", {{"b", "M0002 CHAOTIC"}}},
                 {"DRONE", "MUSIC", {{"e", "M0003 DRONE"}, {"f", "M0005 DRONE"}, {"h", "M0006 DRONE"}}}, {"TEXTURE", "MUSIC", {{"c", "M0007 TEXTURE"}}},
                 {"POLITICS", "VOICES", {{"d", "V0001 POLITICS"}}}};
    g.pickFolder = true;g.shelf = 2;e.page = Page::GranolaPicker;shot("picker-folders");
    g.pickFolder = false;g.auditionPath = "f";g.entry = 1;shot("picker");g.pickFolder = true;
    g.stored[0] = g.stored[3] = g.stored[9] = true;g.activeSnapshot = 3;g.snapshotSlot = 9;e.page = Page::GranolaSnapshots;shot("snapshots");
    g.sessionState[0] = g.sessionState[1] = 1;g.activeSession = 1;e.page = Page::GranolaSessions;shot("sessions");
    { // the MIXER: faders and meters, the selected strip framed
      auto keep = g;
      g.meter = {.4f, .7f, 0, .2f, .55f, .1f};g.track[1].value[GLevel] = .5f;g.track[2].value[GLevel] = 1;g.track[0].playing = g.track[4].playing = true;
      e.page = Page::GranolaMixer;shot("mixer");
      { const int sel = g.setting;e.page = Page::GranolaSettings;g.setting = GsLevel;shot("settings-mix");g.setting = sel; }
      g = keep;
    }
    e.page = Page::GranolaSessionSettings;g.settingsTab = GtKey;shot("settings-key");
    g.settingsTab = GtDelay;g.settingsField = 2;g.fx.delayTone = 22;shot("settings-delay");g.fx.delayTone = 80;shot("settings-delay-bright");g.fx.delayTone = 50;
    g.settingsTab = GtReverb;g.settingsField = 2;shot("settings-reverb");
    g.settingsTab = GtCompressor;g.settingsField = 0;g.fx.compOn = true;shot("settings-compressor");g.fx.compOn = false;
    // SPEAKERS: the BRICK, an OUTBOX 8 and a Bluetooth speaker; and LIFEBLOOD's OUT as six lanes to the tracks' OUTs.
    {
      SpeakerPresence there;there.outbox = true;there.btAddress[0] = "41:42:DA:4C:90:EA";there.btName[0] = "TRIBIT";
      e.speakerMap = speakerResolve(g.speakers, there);e.speakerMap.outboxStatus = "OS 1.00E";
      g.track[1].out = 1;g.track[2].out = 8 + 6;
    }
    g.settingsTab = GtSpeakers;g.settingsField = 2;shot("settings-speakers");
    {
      e.lifeblood = std::make_shared<LifebloodSession>();uint32_t seed = 21;DeviceSettings device;
      e.lifeblood->network = growLifeblood({CharacterSpace, 5, PathAbstract, 6, 0x3f}, seed, device);
      e.lbLanes = true;e.lbLaneMask = 0x2f;for (int k = 0; k < 6; ++k) e.lbLaneNames[size_t(k)] = trackOutName(g.track[size_t(k)].out);
      lifebloodAssignLanes(e.lifeblood->network, seed, e.lbLaneMask);
      e.lbInputs = 6;e.page = Page::LifebloodField;e.lbVertex = LifebloodOut;shot("lifeblood-lanes");
      e.page = Page::GranolaSessionSettings;
    }
    g.settingsTab = GtKey;
    { // the SYNTH: its line where the waveform was, the grains over it; its page
      auto &y = g.track[3];y.synth = true;granolaDrawSynthSound(y.syn, 0, 5);granolaDrawSynthLine(y.syn, 9);y.syn.line.bars = 2;
      auto s3 = granolaRenderSynth(y.syn, 9, 2, y.steps, y.stepTicks);y.peaks = s3->peaks;y.seconds = s3->seconds();y.name = s3->name;
      g.selected = 3;liveFrom(g.live[3], y);g.live[3][GPosition] = .3f;g.live[3][GSpray] = .5f;
      for (int i = 0; i < 24; ++i) g.grains[3][size_t(i)] = {float(.3 + .06 * std::sin(i * 1.7)), float(i) / 24};
      e.page = Page::GranolaTrack;g.param = GPosition;shot("synth-track");
      e.page = Page::GranolaSettings;g.setting = GsSource;shot("settings-synth");
      { const auto keep = y.syn;granolaSetSynthEngine(y.syn, GeRings);granolaDrawSynthSound(y.syn, 7, 5);y.name = granolaSynthRecipeName(y.syn);g.setting = GsEngine;shot("settings-rings");
        granolaSetSynthEngine(y.syn, GeObrador);granolaDrawSynthSound(y.syn, 1, 5);y.name = granolaSynthRecipeName(y.syn);shot("settings-obrador");y.syn = keep; }
      g.selected = 0;
    }
    { // MANGLER: the loop lit and cut, the voices' playheads, the glitches as marks; its cells
      auto &m = g.track[0];m.mangler = true;uint32_t seed = 31;granolaRandomizeMangler(m, seed);
      m.at(MgSplice) = .4f;m.at(MgVoices) = 1;m.at(MgEcho) = .45f;m.at(MgLength) = .7f;
      liveFrom(g.live[0], m);g.mangle[0] = {.22f, .41f, granolaManglePieces(.4f), 3, {.31f, .48f, .57f}};
      for (int i = 0; i < 24; ++i) g.grains[0][size_t(i)] = {float(.22 + .41 * std::fabs(std::sin(i * 2.1))), float(i) / 24};
      e.page = Page::GranolaTrack;g.selected = 0;g.param = MgSplice;shot("mangler");
      g.param = MgEcho;e.shift = true;shot("mangler-echo-time");g.param = GPitch;shot("mangler-voices");e.shift = false;
      g.param = MgDirection;e.action(Action::Right);shot("mangler-popup");e.notice.clear();
      e.page = Page::GranolaSettings;g.setting = GsMode;shot("settings-mangler");
      e.page = Page::GranolaLfo;g.lfoTab = 1;g.lfoRow = GdSize;shot("mangler-matrix");m.mangler = false;
    }
    { // BALLSY: the box turning, its walls lit by the notes, the balls and their trails; the notes flowing out
      auto &y = g.track[3];y.synth = true;y.ballsy = true;y.ballsySeed = 21;granolaDrawSynthSound(y.syn, 0, 5);
      y.at(ByBalls) = 4 / 7.f;y.at(BySpin) = .7f;y.at(ByEcho) = .5f;y.at(ByHarmony) = .35f;y.at(ByScatter) = .2f;y.at(ByWalls) = 2 / 6.f;y.playing = true;
      BallsyControls k;k.scaleSize = 0;{ const uint16_t m = scaleMask(g.scale);for (int i = 0; i < 12; ++i) if (m >> i & 1) k.scale[size_t(k.scaleSize++)] = int8_t(i); }
      k.balls = granolaBallsyBalls(y.at(ByBalls));k.sides = granolaBallsySides(y.at(ByWalls));k.spin = y.at(BySpin);k.echo = y.at(ByEcho);k.harmony = y.at(ByHarmony);
      k.scatter = y.at(ByScatter);k.speed = y.at(BySpeed);k.chaos = y.at(ByChaos);k.length = y.at(ByLength);k.playing = true;
      Ballsy b;b.reset(21);std::vector<float> o(512);
      y.name = granolaSynthRecipeName(y.syn);g.selected = 3;e.page = Page::GranolaTrack;
      auto play = [&](int blocks) {   // the screen redrawn every 33 ms as it runs (the trails are what it saw)
        for (int i = 0; i < blocks; ++i) { b.render(o.data(), 256, k, nullptr);if (blocks - i < 60 && i % 6 == 0) { g.ballsy[3] = b.view();Canvas c(1024, 768);drawUI(c, e, st); } }
        g.ballsy[3] = b.view(); };
      play(44100 * 7 / 256);liveFrom(g.live[3], y);e.page = Page::GranolaTrack;g.param = BySpeed;shot("ballsy");
      g.perf = true;g.lifeblood = true;shot("perf");g.perf = false;g.lifeblood = false;
      g.param = ByBalls;shot("ballsy-balls");e.shift = true;shot("ballsy-walls");e.shift = false;
      y.at(ByWalls) = 1;k.sides = 9;k.balls = 6;y.at(ByBalls) = 5 / 7.f;
      g.param = BySpin;play(44100 * 3 / 256);shot("ballsy-circle");
      e.page = Page::GranolaSettings;g.setting = GsMode;shot("settings-ballsy");
      e.page = Page::GranolaLfo;g.lfoTab = 1;g.lfoRow = GdSize;shot("ballsy-matrix");
      y.ballsy = false;y.synth = false;y.playing = false;g.selected = 0;
    }
    { // FUGITIVE: the subject as a row of notes, lit by the heads that play them; the heads sliding over it
      auto &y = g.track[3];y.synth = true;y.fugitive = true;uint32_t fs = 4242;granolaRandomizeFugitive(y, fs);granolaDrawSynthSound(y.syn, 0, 5);y.playing = true;
      y.fugSubject[FgHeads - FgHead] = 1;y.fugSubject[FgPattern - FgHead] = granolaFugitiveValue(2, FugitivePatterns);y.fugSubject[FgChord - FgHead] = granolaFugitiveValue(1, FugitiveChords);
      auto q = granolaFugitiveControls(y.fugHead, y.fugSubject);q.scaleSize = 0;{ const uint16_t m = scaleMask(g.scale);for (int i = 0; i < 12; ++i) if (m >> i & 1) q.scale[size_t(q.scaleSize++)] = int8_t(i); }
      q.playing = true;q.tempo = 110;q.seed = y.fugitiveSeed;
      Fugitive f;std::vector<float> o(512);
      y.name = granolaSynthRecipeName(y.syn);g.selected = 3;e.page = Page::GranolaTrack;
      for (int i = 0; i < 44100 * 6 / 256; ++i) f.render(o.data(), 256, q, nullptr);
      g.fugitive[3] = f.view();liveFrom(g.live[3], y);g.param = FgDirection;shot("fugitive");
      g.param = FgHead;y.fugSubject[0] = granolaFugitiveValue(2, FugitiveHeads);shot("fugitive-head");y.fugSubject[0] = granolaFugitiveValue(1, FugitiveHeads);
      e.shift = true;shot("fugitive-heads");g.param = FgSpeed;shot("fugitive-resolution");g.param = FgTranspose;e.shift = false;shot("fugitive-transpose");
      g.param = FgSpeed;e.action(Action::Right);shot("fugitive-popup");e.notice.clear();
      e.page = Page::GranolaSettings;g.setting = GsMode;shot("settings-fugitive");
      e.page = Page::GranolaLfo;g.lfoTab = 1;g.lfoRow = GdSize;shot("fugitive-matrix");
      y.fugitive = false;y.synth = false;y.playing = false;g.selected = 0;
    }
    { // BRICKLAYER: the keyboard, the notes, the cells, two rows of steps, the notes locked
      auto &y = g.track[3];y.synth = true;y.bricks = true;uint32_t bs = 4242;granolaRandomizeBricks(y, bs, granolaScaleSize(g.scale));granolaDrawSynthSound(y.syn, 0, 5);y.playing = true;
      y.at(BrLength) = granolaFugitiveValue(15, BricksMax);
      auto q = granolaBricksControls(y.brick.data());q.note = y.brickNote;q.count = y.brickCount;q.playing = true;q.scaleSize = 0;{ const uint16_t m = scaleMask(g.scale);for (int i = 0; i < 12; ++i) if (m >> i & 1) q.scale[size_t(q.scaleSize++)] = int8_t(i); }
      Bricks b;std::vector<float> o(512);for (int i = 0; i < 44100 * 6 / 256; ++i) b.render(o.data(), 256, q, nullptr);
      g.bricks[3] = b.view();liveFrom(g.live[3], y);y.name = granolaSynthRecipeName(y.syn);g.selected = 3;g.brickKey[3] = 3;e.page = Page::GranolaTrack;shot("bricklayer");
      g.brickArea[3] = BaNotes;g.brickAt[3] = 1;shot("bricklayer-notes");g.brickAt[3] = y.brickCount;shot("bricklayer-clear");
      y.at(BrLength) = 1;g.brickArea[3] = BaCells;g.param = BrLength;shot("bricklayer-cells");
      g.brickArea[3] = BaKeys;const int was = g.scale;for (int s = 0; s < Scales; ++s) if (granolaScaleSize(s) == 12) g.scale = s;
      shot("bricklayer-chromatic");g.scale = was;
      granolaToggleLock(y, granolaLockOfNotes());shot("bricklayer-locked");y.locks.clear();
      e.page = Page::GranolaSettings;g.setting = GsMode;shot("settings-bricklayer");
      y.bricks = false;y.synth = false;y.playing = false;g.selected = 0;
    }
    { // LILLIPUT: the racks, the buses, the selected channel's cells; its RECIPE
      auto &l = g.track[4];l.lilliput = true;granolaLilDraw(l, 3, 6);l.playing = true;
      std::vector<uint8_t> mem(lil_size());auto *L = reinterpret_cast<lil_t *>(mem.data());lil_init(L, 1);std::vector<float> o(512);
      for (int i = 0; i < 44100 * 3 / 256; ++i) lil_render(L, &l.lil, nullptr, 1, o.data(), 256);
      for (int c = 0; c < LIL_NCH; ++c) { g.lil[4].meter[size_t(c)] = lil_meter(L, c);g.lil[4].alive[size_t(c)] = uint8_t(lil_alive(L, c));g.lil[4].now[size_t(c)] = *lil_now(L, c); }
      g.lil[4].out = lil_out_meter(L);g.selected = 4;g.lilChannel[4] = 1;g.lilCell = LcLimit;e.page = Page::GranolaTrack;shot("lilliput");
      g.lilChannel[4] = 6;g.lilCell = LcInput;shot("lilliput-input");
      g.lilCell = LcLevel;e.action(Action::Right);shot("lilliput-popup");e.notice.clear();
      granolaLilDraw(l, 41, 24);for (int c = 0; c < LIL_NCH; ++c) { g.lil[4].alive[size_t(c)] = l.lil.ch[c].level > 0;g.lil[4].now[size_t(c)] = l.lil.ch[c]; }shot("lilliput-free");
      e.page = Page::GranolaSettings;g.setting = GsSample;shot("settings-lilliput");
      e.page = Page::GranolaLfo;g.lfoTab = 1;g.lfoRow = GdSize;shot("lilliput-matrix");
      l.lilliput = false;l.playing = false;g.selected = 0;
    }
    { // WEASEL: the modules, the chosen module's cells, the PATCH; its RECIPE and TAPE
      auto &w = g.track[5];w.weasel = true;granolaWslDraw(w, 11, 1);w.playing = true;w.path = "y";
      std::vector<uint8_t> mem(wsl_size());auto *W = reinterpret_cast<wsl_t *>(mem.data());wsl_init(W, 1);std::vector<float> o(512);
      wsl_ctx_t c{};c.scale = 0xad5;c.trim = 1;
      for (int i = 0; i < 44100 * 3 / 256; ++i) wsl_render(W, &w.wsl, &c, o.data(), 256);
      g.wsl[5] = *wsl_view(W);g.selected = 5;e.page = Page::GranolaTrack;g.wslModule[5] = WSL_PRINCIPAL;g.wslCell[WSL_PRINCIPAL] = 3;shot("weasel");
      g.wslModule[5] = WSL_ENVELOPES;shot("weasel-envelopes");
      g.wslModule[5] = WSL_GATES;g.wslCell[WSL_GATES] = 1;e.action(Action::Right);shot("weasel-popup");e.notice.clear();
      g.wslPatch = true;g.wslSrc = WS_ENV1;g.wslDst = WD_GATE1;shot("weasel-patch");
      g.wslPatch = false;granolaWslDraw(w, 12, 3);wsl_init(W, 2);for (int i = 0; i < 44100 * 3 / 256; ++i) wsl_render(W, &w.wsl, &c, o.data(), 256);
      g.wsl[5] = *wsl_view(W);g.wslModule[5] = WSL_REELS;shot("weasel-reels");
      e.page = Page::GranolaSettings;g.setting = GsSample;shot("settings-weasel");
      e.page = Page::GranolaLfo;g.lfoTab = 1;g.lfoRow = GdSize;shot("weasel-matrix");
      w.weasel = false;w.playing = false;g.selected = 0;
    }
    { // HOLOS: the rack's two rows, a knob's popup, the MACROS, the SCOPE; its RECIPE and its matrix
      auto &h = g.track[4];h.holos = true;granolaHolDraw(h, 31, 13);h.playing = true;
      auto rack = HolosRack::make(h.hol, g.root, g.scale, 1);HolosCtx c;c.running = true;c.trim = 1;c.root = g.root;std::vector<float> o(512);
      for (int i = 0; i < 44100 * 3 / 256; ++i) rack->render(h.hol, c, o.data(), 256);
      g.hol[4] = rack->view();g.selected = 4;e.page = Page::GranolaTrack;g.holRow[4] = 0;g.holPanel[4] = HuVoice;g.holCell[4][HuVoice] = 2;shot("holos");
      g.holPanel[4] = HuOut;shot("holos-out");
      g.holPanel[4] = HuVoice;e.action(Action::Right);shot("holos-popup");e.notice.clear();
      g.holRow[4] = 1;g.holPanel[4] = HuMod1;shot("holos-row2");
      g.holPanel[4] = HolosPanelMacros;shot("holos-macros");
      g.holPanel[4] = HolosPanelScope;shot("holos-scope");
      for (int k : {2, 5, 22}) {   // other recipes: other layouts
        granolaHolDraw(h, 40 + uint32_t(k), k);rack = HolosRack::make(h.hol, g.root, g.scale, 2);
        for (int i = 0; i < 44100 * 2 / 256; ++i) rack->render(h.hol, c, o.data(), 256);
        g.hol[4] = rack->view();g.holRow[4] = 0;g.holPanel[4] = HuStageA;shot("holos-" + std::string(holosRecipeName(k)));
      }
      e.page = Page::GranolaSettings;g.setting = GsSample;shot("settings-holos");
      e.page = Page::GranolaLfo;g.lfoTab = 1;g.lfoRow = GdSize;shot("holos-matrix");
      h.holos = false;h.playing = false;g.selected = 0;
    }
    e.page = Page::Appliances;e.applianceItem = 5;shot("home");
  }
  // ---- the Brick Pro's right stick: 3 to 10 MATRIX destinations no LFO moves, turned by hand
  {
    GranolaSound t;uint32_t seed = 11;granolaRandomizeLfos(t, seed);
    bool counts = true, free = true, mixed = true, routedFree = true;
    for (uint32_t k = 1; k <= 200; ++k) {
      granolaRandomizeLfos(t, seed);
      const int n = granolaDrawStick(t, k * 2654435761u);
      int open = 0;for (int d = 0; d < GranolaDests; ++d) open += !t.routed(d);
      counts &= n == t.stickTargets() && n == std::min(open, n) && n <= GranolaStickMost && (n >= GranolaStickLeast || n == open);
      int up = 0, down = 0;
      for (int d = 0; d < GranolaDests; ++d) { const int a = t.stick[size_t(d)]; free &= !(a && t.routed(d)); up += a > 0; down += a < 0;
        if (d == GdPosition) free &= std::abs(a) <= 30; }
      mixed &= n < 2 || (up && down);
      counts &= t.stickTurn == 0;
      uint32_t s2 = k;granolaRandomizeMatrix(t, s2);   // the matrix drawn again keeps off them
      for (int d = 0; d < GranolaDests; ++d) routedFree &= !(t.stick[size_t(d)] && t.routed(d));
    }
    check(counts, "the right stick: 3 to 10 targets (fewer only when fewer are free), from the middle");
    check(free && mixed, "none an LFO moves, POSITION at most 30, some up and some down");
    check(routedFree, "a matrix drawn afterwards keeps off them");
    { GranolaSound u;granolaClearLfos(u);check(granolaDrawStick(u, 5) >= GranolaStickLeast, "no LFOs: all fifteen free");
      int d = 0;while (!u.stick[size_t(d)]) ++d;
      u.lfo[0].shape = GLfoSine;u.mod[size_t(d)][0] = 40;check(granolaStickYield(u) == 1 && !u.stick[size_t(d)], "a route set by hand takes its destination from the stick");
      check(granolaStickTo(u, .5f) && u.stickTurn == .5f && !granolaStickTo(u, .5f) && granolaStickTo(u, 7) && u.stickTurn == 1, "turned, to its end");
      granolaClearStick(u);check(!u.stickTargets() && u.stickTurn == 0 && !granolaStickTo(u, .2f), "let go: nothing to turn"); }
    // the editor: click, turn, SHIFT + click, undo; snapshots and sessions hold it
    Editor e;e.openGranola();auto &g = *e.granola;g.tracks = GranolaTracks;g.selected = 2;auto &tr = g.track[2];tr.chown = false;e.page = Page::GranolaTrack;
    check(e.granolaStickHere(), "here on a track page");
    e.granolaStickClick();const auto drawn = tr.stick;const int n = tr.stickTargets();
    check(n >= 1 && e.notice == "STICK" && e.noticeDetail == std::to_string(n) + (n == 1 ? " TARGET" : " TARGETS"), "the click draws them");
    const uint64_t rev = g.revision;check(e.granolaStickTurn(.25f) && g.revision != rev && std::fabs(tr.stickTurn - .25f) < 1e-6f && e.noticeDetail == "TRACK 3" && g.stickSerial == e.noticeSerial && !g.stickAll, "turned, the turn shown as a bar");
    e.page = Page::GranolaLfo;g.lfoTab = 1;check(e.granolaStickTurn(.25f) && std::fabs(tr.stickTurn - .5f) < 1e-6f, "on the MATRIX page too");
    { const auto dir = std::filesystem::temp_directory_path() / (std::string("granola-stick-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
      granolaStoreSnapshot(g, 5, nullptr);
      std::string error;LifebloodSession net;check(saveGranola(g, net, dir.string(), 0, error), "a session with the stick saves");
      GranolaState back;LifebloodSession nb;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");
      check(back.track[2].stick == drawn && back.track[2].stickTurn == .5f && back.stored[5] && back.snapshots[5].track[2].stick == drawn, "its targets and turn come back, its snapshot's too");
      std::filesystem::remove_all(dir); }
    e.action(Action::ShiftDown);e.granolaStickClick();e.action(Action::ShiftUp);
    check(!tr.stickTargets() && e.noticeDetail == "CLEARED", "SHIFT + click: let go");
    e.action(Action::ShiftDown);e.action(Action::Shift2Down);e.action(Action::PrevTrack);e.action(Action::Shift2Up);e.action(Action::ShiftUp);
    check(tr.stick == drawn && tr.stickTurn == .5f, "undo brings them back");
    tr.chown = true;e.page = Page::GranolaTrack;check(e.granolaStickHere(), "on a CHOWN track page too (SHIFT + the left stick plays its pad)");
    e.page = Page::GranolaLfo;check(e.granolaStickHere(), "and on its MATRIX page");
    e.page = Page::Appliances;check(!e.granolaStickHere(), "only in GRANOLA");
    { Canvas c(1024, 768);AudioStats as;const char *dir = getenv("GRANOLA_SCREENSHOTS");tr.chown = false;
      e.page = Page::GranolaLfo;g.lfoTab = 1;g.lfoRow = 0;e.notice.clear();drawUI(c, e, as);if (dir) writePPM(c, std::string(dir) + "/stick-matrix.ppm");
      e.page = Page::GranolaTrack;e.granolaStickTurn(-.1f);drawUI(c, e, as);if (dir) writePPM(c, std::string(dir) + "/stick-turn.ppm"); }
    // FUNC + the stick: every track with a SOURCE at once, the others left alone; FUNC + SHIFT + click lets all go
    { Editor f;f.openGranola();auto &h = *f.granola;h.selected = 0;f.page = Page::GranolaTrack;
      for (auto &u : h.track) { u.chown = false;u.synth = false;u.lilliput = u.weasel = u.holos = u.atom = u.testy = u.circuits = false;u.path.clear();granolaClearStick(u); }
      h.track[0].synth = true;h.track[2].circuits = true;h.track[5].path = "x.wav";
      f.action(Action::Shift2Down);f.granolaStickClick();
      bool drawn = true;for (int k = 0; k < GranolaTracks; ++k) drawn &= (h.track[size_t(k)].stickTargets() > 0) == h.track[size_t(k)].sourced();
      check(drawn && f.noticeDetail == "3 TRACKS" && h.stickAll, "FUNC + click: targets on every track with a SOURCE, none on the empty ones");
      check(h.track[0].stick != h.track[2].stick || h.track[2].stick != h.track[5].stick, "each its own");
      check(f.granolaStickTurn(.4f) && h.track[0].stickTurn == .4f && h.track[2].stickTurn == .4f && h.track[5].stickTurn == .4f && h.track[1].stickTurn == 0, "FUNC + turn: all turned together");
      { Canvas c(1024, 768);AudioStats as;const char *dir = getenv("GRANOLA_SCREENSHOTS");h.track[2].stickTurn = -.7f;drawUI(c, f, as);if (dir) writePPM(c, std::string(dir) + "/stick-all.ppm"); }
      f.action(Action::Shift2Up);check(f.granolaStickTurn(.2f) && std::fabs(h.track[0].stickTurn - .6f) < 1e-6f && std::fabs(h.track[5].stickTurn - .4f) < 1e-6f, "FUNC let go: the selected track alone");
      granolaPerfStart(h, nullptr);f.action(Action::Shift2Down);f.granolaStickTurn(-.3f);f.action(Action::ShiftDown);f.granolaStickClick();f.action(Action::ShiftUp);f.action(Action::Shift2Up);
      check(!h.track[0].stickTargets() && !h.track[5].stickTargets() && f.noticeDetail == "ALL CLEARED", "FUNC + SHIFT + click: all let go");
      granolaPerfEnd(h, nullptr);check(h.track[0].stickTargets() && std::fabs(h.track[0].stickTurn - .6f) < 1e-6f && h.track[5].stickTurn == .4f, "in PERFORMANCE all of it was for the moment"); }
  }
  { // LOCKS: ENTER locks the parameter chosen, no draw touches it, ENTER frees it
    Editor e;e.splash = false;e.openGranola();e.page = Page::GranolaTrack;auto &g = *e.granola;auto &t = g.track[0];
    auto shot = [&](const char *name) { Canvas c(1024, 768);AudioStats as;e.notice.clear();drawUI(c, e, as);if (const char *dir = getenv("GRANOLA_SCREENSHOTS")) writePPM(c, std::string(dir) + "/" + name + ".ppm"); };
    auto draws = [&] {   // every X on the page
      for (int k = 0; k < 6; ++k) {
        e.action(Action::RandomizeColumn);
        e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
        e.action(Action::Shift2Down);e.action(Action::RandomizeColumn);e.action(Action::Shift2Up);
      }
    };
    { // the cloud
      t.path = "/card/x.wav";t.name = "X";g.param = GDensity;t.value[GDensity] = .37f;t.value[GPosition] = .21f;const auto rev = g.revision;
      e.action(Action::Enter);check(t.locks.size() == 1 && t.locked(granolaLockOfParam(t, GDensity)) && e.notice.empty() && g.revision != rev, "ENTER locks the parameter, no popup over its padlock");
      g.param = GSpray;t.width = .43f;e.action(Action::ShiftDown);e.action(Action::Enter);e.action(Action::ShiftUp);check(t.locked(granolaLockOfParam(t, GranolaWidthCell)) && !t.locked(granolaLockOfParam(t, GSpray)), "SHIFT + ENTER: its second one, WIDTH");
      g.param = GPosition;e.action(Action::Enter);const int heads = int(g.heads[0]);const auto was = t.value;draws();
      check(t.value[GDensity] == .37f && t.value[GPosition] == .21f && t.width == .43f, "no draw touches what is locked");check(t.value != was, "and the rest is drawn");check(int(g.heads[0]) == heads, "a locked POSITION: the playhead stays");
      g.param = GDensity;e.action(Action::Right);check(t.value[GDensity] > .37f, "by hand it still turns");
      shot("locks-cloud");e.action(Action::Enter);check(!t.locked(granolaLockOfParam(t, GDensity)), "ENTER again frees it");const float free = t.value[GDensity];draws();check(t.value[GDensity] != free, "and it is drawn again");
      e.action(Action::Enter);e.action(Action::Undo);check(!t.locked(granolaLockOfParam(t, GDensity)), "undo takes a lock back"); }
    { // the LFOs' routes and the right stick
      t.locks.clear();g.param = GDensity;e.action(Action::Enter);const int d = granolaDestOfParam(GDensity);const auto row = t.mod[size_t(d)];const auto stick = t.stick[size_t(d)];
      e.page = Page::GranolaLfo;for (int k = 0; k < 12; ++k) { e.action(Action::RandomizeColumn);for (int j = 0; j < GranolaLfos; ++j) check(!t.mod[size_t(d)][size_t(j)] || t.mod[size_t(d)][size_t(j)] == row[size_t(j)], "no new route to a locked parameter"); }
      e.page = Page::GranolaTrack;for (int k = 0; k < 12; ++k) { e.granolaStickClick();check(t.stick[size_t(d)] == stick, "nor the stick"); } }
    { // sessions, snapshots; older ones have none
      const auto locks = t.locks;granolaStoreSnapshot(g, 2, nullptr);t.locks = {uint16_t(GPitch), uint16_t(granolaLockOfCell(PlayLyra, 3))};
      auto dir = std::filesystem::temp_directory_path() / (std::string("granola-locks-test") + "-" + std::to_string(getpid()));std::filesystem::remove_all(dir);
      std::string error;LifebloodSession net, nb;check(saveGranola(g, net, dir.string(), 0, error), "a session with locks saves");
      GranolaState back;check(loadGranola(back, nb, dir.string(), 0, error), "and loads");check(back.track[0].locks == t.locks && back.snapshots[2].track[0].locks == locks && back.track[1].locks.empty(), "with its locks, and its snapshots'");
      granolaRecallSnapshot(g, 2, nullptr);check(t.locks == locks, "a snapshot recalls its locks");
      { const auto path = granolaSessionPath(dir.string(), 0);std::ifstream in(path);std::string text, line;while (std::getline(in, line)) text += line.rfind("locks ", 0) ? line + "\n" : "locks 0 3 999 64000\n";in.close();std::ofstream(path, std::ios::trunc) << text; }
      GranolaState odd;check(loadGranola(odd, nb, dir.string(), 0, error) && odd.track[0].locks == std::vector<uint16_t>{3}, "a lock this build does not know is left out");
      std::filesystem::remove_all(dir); }
    // every instrument: each parameter of each panel locked in turn, drawn over, the same
    auto all = [&](const char *name, int play, int values, auto &patch) {
      check(t.play() == play, name);
      for (int v = 0; v < values; ++v) { t.locks.clear();granolaToggleLock(t, granolaLockOfCell(play, v));const auto was = patch.v[size_t(v)];draws();if (patch.v[size_t(v)] != was) fprintf(stderr, "%s, value %d\n", name, v);check(patch.v[size_t(v)] == was, "a locked value of an instrument is not drawn"); }
      t.locks.clear();const std::vector<float> was(std::begin(patch.v), std::end(patch.v));draws();check(std::vector<float>(std::begin(patch.v), std::end(patch.v)) != was, "without locks everything is"); };
    auto only = [&](bool GranolaTrackState::*on) { t.path.clear();t.synth = t.lilliput = t.weasel = t.holos = t.atom = t.chown = t.testy = t.circuits = t.garden = t.audrey = t.lyra = t.humus = t.knossos = t.luna = t.thrifty = false;t.*on = true;t.locks.clear(); };
    only(&GranolaTrackState::lyra);granolaLyraDraw(t, -1, 5);all("LYRA", PlayLyra, LyraValues, t.lyr);shot("locks-lyra");
    only(&GranolaTrackState::audrey);granolaAudreyDraw(t, -1, 5);all("AUDREY", PlayAudrey, AudreyValues, t.aud);
    g.audPanel[0] = ApLoop;for (int v = 0; v < AudreyValues; ++v) if (v % 2 == 0) granolaToggleLock(t, granolaLockOfCell(PlayAudrey, v));shot("locks-audrey");
    only(&GranolaTrackState::garden);granolaGardenDraw(t, -1, 5);all("GARDEN", PlayGarden, GardenValues, t.gdn);
    only(&GranolaTrackState::circuits);granolaCircuitsDraw(t, -1, 5);all("CIRCUITS", PlayCircuits, CircuitsValues, t.crc);
    only(&GranolaTrackState::testy);granolaTestyDraw(t, -1, 5, g.root, g.scale);all("TESTY", PlayTesty, TestyValues, t.tst);
    only(&GranolaTrackState::chown);granolaChownDraw(t, -1, 5);all("CHOWN", PlayChown, ChownValues, t.chw);
    only(&GranolaTrackState::atom);granolaAtomDraw(t, -1, 5);all("ATOMSMASH", PlayAtom, AtomValues, t.atm);
    { // an envelope's cell is its shape and where it changes
      g.atomPanel[0] = ApnSound;int list[10];const int n = granolaAtomCells(ApnSound, list);for (int i = 0; i < n; ++i) if (list[i] == GranolaAtomEnv) g.atomCell[0][ApnSound] = uint8_t(i);
      e.action(Action::Enter);const int shape = t.atm.v[AvGateShape], at = t.atm.v[AvGateAt];check(t.locks.size() == 1, "ENTER on an envelope locks it");draws();check(t.atm.v[AvGateShape] == shape && t.atm.v[AvGateAt] == at, "whole"); }
    only(&GranolaTrackState::knossos);granolaKnossosDraw(t, -1, 5);all("KNOSSOS", PlayKnossos, KnossosValues, t.kno);
    { // a light: ENTER flips it, FUNC + ENTER locks it, with its voltage; a jack
      g.knoPanel[0] = KpBits;g.knoCell[0][KpBits] = 10;const bool on = t.kno.seq.on(1, 2);e.action(Action::Enter);check(t.kno.seq.on(1, 2) != on && t.locks.empty(), "ENTER flips the light");funcEnter(e);check(t.locks.size() == 1, "FUNC + ENTER locks it");
      granolaToggleLock(t, granolaLockOfCell(PlayKnossos, KnossosCellIn + 2));const float cv = t.kno.seq.cv[1][2];const int cable = t.kno.cable[2];draws();check(t.kno.seq.on(1, 2) != on && t.kno.seq.cv[1][2] == cv && t.kno.cable[2] == cable, "a step and a cable stay");shot("locks-knossos");
      g.knoPanel[0] = KpButtons;check(granolaLockHere(g, false) == -1 || granolaLockable(granolaLockHere(g, false)), "a button is pressed, not locked"); }
    only(&GranolaTrackState::humus);granolaHumusDraw(t, -1, 5);all("HUMUS", PlayHumus, HumusValues, t.hum);
    only(&GranolaTrackState::weasel);granolaWslDraw(t, 5, -1);all("WEASEL", PlayWeasel, WSL_NPARAM, t.wsl);
    { // a pin of the PATCH
      funcEnter(e);g.wslSrc = 1;g.wslDst = 2;t.wsl.pin[1][2] = 35;e.action(Action::Enter);check(g.wslPatch && t.locks.size() == 1, "in the PATCH ENTER locks the pin");draws();e.action(Action::Back);draws();check(t.wsl.pin[1][2] == 35, "and it stays");shot("locks-weasel"); }
    only(&GranolaTrackState::lilliput);granolaLilDraw(t, 5, -1);
    for (int cell = 0; cell < GranolaLilCells; ++cell) { t.locks.clear();g.lilChannel[0] = uint8_t(cell % LIL_NCH);g.lilCell = cell;e.action(Action::Enter);const int ch = cell % LIL_NCH;const auto was = granolaLilCellValue(t.lil.ch[ch], cell);draws();check(t.locks.size() == 1 && granolaLilCellValue(t.lil.ch[ch], cell) == was, "LILLIPUT: a locked cell stays"); }
    only(&GranolaTrackState::holos);
    for (uint32_t seed = 1; seed < 40; ++seed) {   // whatever is drawn, the module comes back with its locked knob
      t.locks.clear();granolaHolDraw(t, seed, -1);int unit = int(seed % HolosUnits);while (t.hol.unit[size_t(unit)].kind == HkNone) unit = (unit + 1) % HolosUnits;
      int kn[16];const int n = holosShown(t.hol.unit[size_t(unit)], kn);if (!n || kn[0] == HolosTargetParam) continue;
      g.holPanel[0] = uint8_t(unit);g.holRow[0] = 0;{ int row[16];const int many = granolaHolosRowUnits(t.hol, 0, row);if (std::find(row, row + many, unit) == row + many) g.holRow[0] = 1; }g.holCell[0][size_t(unit)] = 0;e.action(Action::Enter);check(t.locked(granolaLockOfHolos(unit, kn[0])), "HOLOS: ENTER locks the knob");
      const auto module = t.hol.unit[size_t(unit)];
      for (int k = 0; k < 4; ++k) {
        const HolosPatch before = t.hol;const uint64_t build = t.holBuild;draws();const auto &m = t.hol.unit[size_t(unit)];
        check(m.kind == module.kind && m.sub == module.sub && m.v[size_t(kn[0])] == module.v[size_t(kn[0])], "HOLOS: the knob stays, in its module");check(holosSameStructure(before, t.hol) || t.holBuild != build, "a new rack is built");
        HolosPatch whole = t.hol;holosCheck(whole);check(holosSameStructure(whole, t.hol), "the rack is a sound one"); }
      if (seed == 7) shot("locks-holos");
      funcEnter(e);check(!t.locked(granolaLockOfHolos(unit, kn[0])), "another module by hand: its locks go"); }
  }
  (void)argc;(void)argv;
  puts("granola ok");
  return 0;
}
