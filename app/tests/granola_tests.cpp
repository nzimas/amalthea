// GRANOLA: the engine's quality claims (no clicks from the stereo placement, no aliasing when
// pitched up, a BODY that only rings in key), the key a recording suggests, the controls, LIFEBLOOD
// over the six tracks, and the screens (GRANOLA_SCREENSHOTS=<dir> writes them).
#include "core.hpp"
#include "effects.hpp"
#include "fx_audio.hpp"
#include "granola.hpp"
#include "granola_ballsy.hpp"
#include "granola_dsp.hpp"
#include "granola_mangler.hpp"
#include "granola_synth.h"
#include "lifeblood.hpp"
#include "outbox.hpp"
#include "studio.hpp"
#include "studio_recorder.hpp"
#include "ui.hpp"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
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
      e.shift = true;e.action(Action::NextTrack);check(g.setting == GsPan, "MIX: PAN first");
      e.action(Action::NextTrack);check(g.setting == GsFadeIn, "FADE: FADE IN first");
      e.action(Action::NextTrack);check(g.setting == GsSource, "round to SOURCE");
      e.action(Action::PrevTrack);e.shift = false;check(g.setting == GsFadeIn, "SHIFT + F1: back");
      e.action(Action::Right);e.action(Action::Right);check(g.track[1].fadeIn == 2 && e.noticeDetail == granolaFadeText(2), "FADE IN steps");
      e.action(Action::Down);check(g.setting == GsFadeOut, "then FADE OUT");
      e.shift = true;e.action(Action::Right);e.shift = false;check(g.track[1].fadeOut == 4, "SHIFT: four steps at once");
      e.action(Action::NextTrack);check(g.selected == (track + 1) % GranolaTracks, "F2 alone still chooses the track");
      e.action(Action::PrevTrack);g.track[1].fadeIn = g.track[1].fadeOut = 0;g.setting = GsTune; }
    e.action(Action::TrackSettings);check(e.page == Page::GranolaTrack, "B again returns");
    { // MIXER: FUNC + bottom-middle, worked as the TRACKER's
      SessionButton b;e.shift2 = true;b.press(0, e);check(b.release(10) == Action::Mixer, "FUNC + bottom-middle: the mixer");e.shift2 = false;
      e.action(Action::Mixer);check(e.page == Page::GranolaMixer && g.mixerField == 0 && !g.mixerEdit, "the mixer opens on LEVEL");
      const int was = g.selected;
      e.action(Action::Right);const int k = g.selected;check(k == (was + 1) % GranolaTracks, "RIGHT: the next strip, the selected track");
      auto &m = g.track[size_t(k)];const float lv = m.value[GLevel];
      e.action(Action::Up);check(g.mixerField == 2 && m.value[GLevel] == lv, "UP before ENTER chooses the row");
      e.action(Action::Down);e.action(Action::Enter);check(g.mixerEdit, "ENTER edits LEVEL");
      e.action(Action::Down);check(std::fabs(m.value[GLevel] - (lv - .01f)) < 1e-4f, "DOWN lowers it a step");
      e.action(Action::ShiftDown);e.action(Action::Up);e.action(Action::ShiftUp);check(std::fabs(m.value[GLevel] - (lv + .09f)) < 1e-4f, "SHIFT: ten steps");
      e.action(Action::Left);check(std::fabs(m.value[GLevel] - (lv + .09f)) < 1e-4f, "LEFT leaves LEVEL alone");
      e.action(Action::Cancel);check(!g.mixerEdit && e.page == Page::GranolaMixer, "CANCEL ends the edit");
      e.action(Action::Down);e.action(Action::Enter);e.action(Action::Right);check(m.mute && !g.audible(k), "MUTE silences the track");
      e.action(Action::Up);check(!m.mute, "any direction turns it back");
      e.action(Action::Cancel);e.action(Action::Down);e.action(Action::Enter);e.action(Action::Left);
      check(m.solo && g.audible(k) && !g.audible(was), "SOLO: only soloed tracks are heard");
      e.action(Action::Cancel);e.action(Action::Cancel);check(e.page == Page::GranolaTrack, "CANCEL again leaves");
      e.action(Action::Mixer);e.action(Action::Mixer);check(e.page == Page::GranolaTrack, "the gesture again returns to the track");
      e.page = Page::LifebloodField;e.action(Action::Mixer);check(e.page == Page::GranolaMixer, "the mixer opens from LIFEBLOOD too");
      e.action(Action::TrackSettings);check(e.page == Page::GranolaSettings, "B from the mixer: track settings");
      e.action(Action::TrackSettings);
      m.solo = false;m.value[GLevel] = lv;g.mixerField = 0;g.selected = was;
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
    e.action(Action::Right);check(g.root == 1 && g.keySet, "ROOT steps");
    e.action(Action::Down);e.action(Action::Right);check(g.scale == 3, "SCALE steps");
    e.action(Action::NextTrack);check(g.settingsTab == GtDelay, "F2: DELAY");
    int time = g.fx.delayTime;e.action(Action::Right);check(g.fx.delayTime == time + 1, "TIME steps");
    e.action(Action::NextTrack);check(g.settingsTab == GtReverb, "F2: REVERB");
    e.action(Action::NextTrack);check(g.settingsTab == GtCompressor, "F2: COMP");
    e.action(Action::NextTrack);check(g.settingsTab == GtKey, "no OUTBOX connected: back round to KEY");
    e.action(Action::Cancel);check(e.page == Page::GranolaTrack, "back to the track");
    // The sends in TRACK SETTINGS.
    e.action(Action::TrackSettings);g.setting = GsPan;while (g.setting != GsReverb) e.action(Action::Down);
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
    // Leaving: the exit prompt, YES leaves without a save step; the state is kept, stopped.
    e.action(Action::Shift2Down);e.action(Action::ShiftDown);e.action(Action::ShiftUp);e.action(Action::Shift2Up);
    check(e.exitStage == Editor::ExitStage::Confirm, "FUNC then SHIFT asks to leave");
    e.action(Action::Right);e.action(Action::Enter);
    check(e.exitStage == Editor::ExitStage::Save, "YES asks whether to save");
    e.action(Action::Enter);   // NO
    check(e.page == Page::Appliances && !e.inGranola() && e.granola && !e.granola->anyPlaying(), "NO leaves, the state kept, stopped");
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
      Editor e;e.openGranola();auto &g = *e.granola;auto &t = g.track[0];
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
      check(y.engine == GeHybrid && names == std::vector<std::string>{"HYBRID", "RINGS", "FIBER", "ANIMA", "RUSSOLO", "OBRADOR"}, "ENGINE: HYBRID, RINGS, FIBER, ANIMA, RUSSOLO, OBRADOR, round");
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
    // The picker: the folders (the groups as tabs), ENTER into one, its samples, BACK out again.
    { Editor e;e.openGranola();auto &g = *e.granola;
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
      g.track[0].path = "/m/c";e.action(Action::Enter);
      check(e.page == Page::GranolaPicker && !g.pickFolder && g.shelf == 1 && g.entry == 1, "with a sample: straight into its folder, on it");
      e.action(Action::Enter);check(g.loadPath == "/m/c" && e.page == Page::GranolaTrack, "ENTER keeps it"); }
    // The controls: MODE (a SAMPLE track only), the cells, SHIFT, X held.
    { Editor e;e.openGranola();auto &g = *e.granola;auto &t = g.track[0];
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
        check(!ring && n == 15, "its RING gives way"); }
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
      e.action(Action::Down);check(g.setting == GsMode, "and MODE: GRAINS or BALLSY");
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
      t.playing = false;au.submit(st, {}, {});auto after = run(au, 1);check(rms(after, 22050) < 1e-4, "STOP silences it");
      // the MOD MATRIX's first nine move every channel
      t.playing = true;t.lfo[0] = {GLfoSquare, 1, 0};t.mod[GdPosition + LIL_MAC_GAIN][0] = 100;au.submit(st, {}, {});run(au, .6);au.report(st);
      check(st.lil[0].now[0].gain != t.lil.ch[0].gain || st.lil[0].now[1].gain != t.lil.ch[1].gain, "an LFO on GAIN moves the channels' GAIN");
      check(std::string(granolaDestName(GdPosition, PlayLilliput)) == "GAIN" && std::string(granolaDestName(GdTone, PlayLilliput)) == "FOLD", "the matrix names LILLIPUT's"); }
    // The controls
    { Editor e;e.openGranola();auto &g = *e.granola;auto &t = g.track[0];
      e.action(Action::TrackSettings);g.setting = GsSource;e.action(Action::Right);e.action(Action::Right);
      check(t.lilliput && !t.synth && t.lilSeed && t.play() == PlayLilliput && t.name == lil_family_name(t.lil.family), "SOURCE: SAMPLE, SYNTH, LILLIPUT (drawn)");
      std::array<int, GranolaSettings> rows{};const int n = granolaSettingRows(t, rows);
      check(n == 11 && std::find(rows.begin(), rows.begin() + n, int(GsMode)) == rows.begin() + n && std::find(rows.begin(), rows.begin() + n, int(GsTune)) == rows.begin() + n, "its settings: no MODE, no TUNE");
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
      e.action(Action::TrackSettings);g.setting = GsSource;e.action(Action::Right);check(!t.lilliput && !t.synth && t.lilSeed, "on to SAMPLE: LILLIPUT kept for later"); }
  }
  // ---- sessions: everything, with LIFEBLOOD beside it
  {
    auto dir = std::filesystem::temp_directory_path() / "granola-session-test";
    std::filesystem::remove_all(dir);
    GranolaState g;g.root = 7;g.scale = 3;g.keySet = true;g.lifeblood = true;g.fx.reverbDecay = 61;g.fx.delayTone = 20;g.fx.compThreshold = 42;g.fx.compRatio = 77;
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
    g.track[4].ballsy = true;g.track[4].ballsySeed = 777;g.track[4].at(ByEcho) = .35f;g.track[4].at(ByWalls) = 1;g.snapshots[4].track[4].at(ByScatter) = .6f;
    g.track[1].mangler = true;g.track[1].mangleSeed = 4242;g.track[1].at(MgSplice) = .4f;g.track[1].at(MgEcho) = .3f;g.snapshots[4].track[1].at(MgGlitch) = .6f;
    g.track[0].lilliput = true;granolaLilDraw(g.track[0], 555, 7);g.track[0].lil.ch[2].level = 333;g.snapshots[4].whole = true;g.snapshots[4].track[3].lilliput = true;granolaLilDraw(g.snapshots[4].track[3], 556, 9);
    LifebloodSession net;uint32_t seed = 9;
    net.network = growLifeblood({CharacterAny, 4, PathAny, GranolaTracks, 0x3f}, seed, DeviceSettings{});net.mix = 66;net.tempo = 97;
    std::string error;
    check(saveGranola(g, net, dir.string(), 3, error), "a session saves");
    check(scanGranola(dir.string())[3] == 1 && scanGranola(dir.string())[0] == 0, "the bank shows it");
    GranolaState back;LifebloodSession netBack;
    check(loadGranola(back, netBack, dir.string(), 3, error), "and loads");
    check(back.root == 7 && back.scale == 3 && back.keySet && back.lifeblood && back.fx.reverbDecay == 61, "key, LIFEBLOOD on, effects");
    check(back.fx.compThreshold == 42 && back.fx.compRatio == 77, "the COMPRESSOR");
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
    check(back.track[4].ballsy && back.track[4].bouncing() && back.track[4].ballsySeed == 777 && std::fabs(back.track[4].at(ByEcho) - .35f) < 1e-5f && back.track[4].at(ByWalls) == 1, "BALLSY: the mode, the design, the box");
    check(std::fabs(back.snapshots[4].track[4].at(ByScatter) - .6f) < 1e-5f && !back.track[5].ballsy, "a snapshot holds BALLSY's");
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
    check(back.track[3].mute && !back.track[3].solo && back.track[5].solo && !back.track[5].mute && !back.track[0].mute, "the MIXER's MUTE and SOLO");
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
    g.root = 4;g.scale = 3;g.keySet = true;g.lifeblood = true;g.fx.reverbDecay = 12;g.outbox[2] = 7;
    g.track[0].path = "/a.wav";g.track[0].name = "A";g.track[0].value[GLevel] = .3f;g.track[0].playing = true;
    g.track[1].synth = true;granolaDrawSynthSound(g.track[1].syn, 3, 33);granolaDrawSynthLine(g.track[1].syn, 34);
    g.track[2].mangler = true;g.track[2].minLoop = 12;g.track[2].octave = 2;g.track[3].mute = true;g.track[4].solo = true;g.track[5].fadeOut = 9;
    granolaStoreSnapshot(g, 7, &net);
    const auto shot = g;const auto netShot = net;
    check(g.stored[7] && g.snapshots[7].whole && g.snapshots[7].network && !g.snapshots[7].track[0].playing, "a snapshot is stored whole");
    // everything moves
    g.root = 9;g.scale = 2;g.lifeblood = false;g.fx.reverbDecay = 80;g.outbox[2] = 1;
    g.track[0].path = "/b.wav";g.track[0].value[GLevel] = .9f;g.track[0].playing = false;
    g.track[1].synth = false;g.track[1].path = "/c.wav";
    g.track[2].mangler = false;g.track[2].minLoop = 3;g.track[2].octave = -1;g.track[3].mute = false;g.track[4].solo = false;
    uint32_t other = 5;net.network = growLifeblood({CharacterAny, 6, PathAny, GranolaTracks, 0x3f}, other, DeviceSettings{});net.mix = 20;net.tempo = 140;net.master.compOn = 0;
    const auto reload0 = g.reload[0], heads = g.heads[3];
    granolaRecallSnapshot(g, 7, &net);
    check(g.root == 4 && g.scale == 3 && g.keySet && g.lifeblood && g.fx.reverbDecay == 12 && g.outbox[2] == 7, "recalled: the key, LIFEBLOOD on, the effects, the OUTBOX routing");
    check(g.track[0].path == "/a.wav" && g.reload[0] != reload0 && std::fabs(g.track[0].value[GLevel] - .3f) < 1e-6f, "a track's sample (loaded again) and LEVEL");
    check(!g.track[0].playing && g.heads[3] != heads && g.activeSnapshot == 7, "the transport left alone, the playheads to POSITION");
    check(g.track[1].synth && g.track[1].syn == shot.track[1].syn, "a SYNTH track");
    check(g.track[2].mangler && g.track[2].minLoop == 12 && g.track[2].octave == 2 && g.track[3].mute && g.track[4].solo, "MODE, MIN LOOP, OCTAVE, MUTE and SOLO");
    check(net.mix == 70 && net.tempo == 101 && net.master.compOn == 1 && net.network.count() == netShot.network.count() && net.network.link == netShot.network.link, "LIFEBLOOD's network and settings");
    g.root = 5;auto serial = g.track[1].synthSerial;granolaRecallSnapshot(g, 7, &net);
    check(g.track[1].synthSerial != serial, "a SYNTH renders again when the key differs");
    serial = g.track[1].synthSerial;const auto again = g.reload[0];granolaRecallSnapshot(g, 7, &net);
    check(serial == g.track[1].synthSerial && again == g.reload[0], "nothing loads or renders when it is the same");
    // in the session
    auto dir = std::filesystem::temp_directory_path() / "granola-snapshot-test";
    std::filesystem::remove_all(dir);std::string error;
    check(saveGranola(shot, netShot, dir.string(), 2, error), "a session with a whole snapshot saves");
    GranolaState back;LifebloodSession netBack;
    check(loadGranola(back, netBack, dir.string(), 2, error), "and loads");
    const auto &b = back.snapshots[7];
    check(back.stored[7] && b.whole && b.root == 4 && b.scale == 3 && b.keySet && b.lifeblood && b.fx.reverbDecay == 12 && b.outbox[2] == 7, "the snapshot's key, effects, routing");
    check(b.track[0].path == "/a.wav" && b.track[0].name == "A" && std::fabs(b.track[0].value[GLevel] - .3f) < 1e-6f, "its sample and LEVEL");
    check(b.track[1].synth && b.track[1].syn == shot.track[1].syn && b.track[1].name == granolaSynthRecipeName(shot.track[1].syn), "its SYNTH");
    check(b.track[2].mangler && b.track[2].minLoop == 12 && b.track[2].octave == 2 && b.track[3].mute && b.track[4].solo && !b.track[0].mangler, "its MODE, MIN LOOP, OCTAVE, MUTE and SOLO");
    check(b.track[5].fadeOut == 9 && back.snapshots[7].track[0].fadeOut == 0, "its fades");
    check(b.network && b.network->mix == 70 && b.network->tempo == 101 && b.network->master.compOn == 1 && b.network->network.link == netShot.network.link && b.network->network.count() == netShot.network.count(), "its LIFEBLOOD");
    { // a session saved before build 111: its snapshots hold the sounds, and recall those alone
      std::ifstream in(granolaSessionPath(dir.string(), 2));std::string all((std::istreambuf_iterator<char>(in)), {}), out, line;
      std::istringstream lines(all);
      while (std::getline(lines, line)) if (line.rfind("snap", 0) != 0 || line.rfind("snapshot ", 0) == 0) out += line + "\n";
      std::ofstream(granolaSessionPath(dir.string(), 4)) << out;
      GranolaState old;LifebloodSession oldNet;
      check(loadGranola(old, oldNet, dir.string(), 4, error) && old.stored[7] && !old.snapshots[7].whole, "an older session's snapshot loads, as sounds");
      old.root = 11;old.track[2].octave = -3;old.track[0].value[GLevel] = .8f;const auto r = old.reload[0];
      granolaRecallSnapshot(old, 7, &oldNet);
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
  // ---- the COMPRESSOR pulls a loud cloud down; at its default it leaves it alone
  {
    auto s = granolaFromFrames(tone(3, {220, 330}, .8), 44100, "LOUD");
    std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> samples{};samples[0] = s;
    auto level = [&](int threshold) {
      GranolaAudio a;a.activate(true);GranolaState st;st.playAll(true);st.track[0].reverb = 0;st.fx.compThreshold = threshold;st.fx.compRatio = 100;
      a.submit(st, samples);return rms(run(a, 2), 44100);
    };
    const double open = level(100), squeezed = level(5);
    check(squeezed < open * .6, "a low THRESHOLD compresses");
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
    auto folder = fs::temp_directory_path() / "granola-recorder-test";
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
    Editor e;e.openGranola();auto &g = *e.granola;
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
  }
  { // Every pixel GRANOLA draws is opaque: the screen shows one without its alpha as black (build 118's BALLSY did)
    Editor e;e.openGranola();auto &g = *e.granola;auto &t = g.track[0];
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
    t.ballsy = false;t.synth = false;t.lilliput = true;granolaLilDraw(t, 8, -1);
    for (int c = 0; c < LIL_NCH; ++c) { g.lil[0].meter[size_t(c)] = .1f * float(c);g.lil[0].alive[size_t(c)] = c % 3 != 0;g.lil[0].now[size_t(c)] = t.lil.ch[c]; }
    for (int ch : {0, 5}) { g.lilChannel[0] = uint8_t(ch);Canvas c(1024, 768);drawUI(c, e, st);int clear = 0;for (uint32_t px : c.pixels) clear += (px >> 24) != 0xff;check(clear == 0, "LILLIPUT's racks and cells: every pixel opaque"); }
  }
  if (const char *dir = getenv("GRANOLA_SCREENSHOTS")) {
    Editor e;e.openGranola();auto &g = *e.granola;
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
    { // the MIXER: levels, a mute, a solo, meters, the edit on the selected strip
      auto keep = g;
      g.meter = {.4f, .7f, 0, .2f, .55f, .1f};g.track[1].value[GLevel] = .5f;g.track[2].value[GLevel] = 1;g.track[3].mute = true;g.track[4].solo = true;g.track[0].playing = g.track[4].playing = true;
      e.page = Page::GranolaMixer;g.mixerField = 0;g.mixerEdit = false;shot("mixer");
      g.track[4].solo = false;g.mixerField = 1;g.mixerEdit = true;shot("mixer-edit");
      g = keep;
    }
    e.page = Page::GranolaSessionSettings;g.settingsTab = GtKey;shot("settings-key");
    g.settingsTab = GtDelay;g.settingsField = 2;g.fx.delayTone = 22;shot("settings-delay");g.fx.delayTone = 80;shot("settings-delay-bright");g.fx.delayTone = 50;
    g.settingsTab = GtReverb;g.settingsField = 2;shot("settings-reverb");
    g.settingsTab = GtCompressor;g.settingsField = 0;g.fx.compThreshold = 60;shot("settings-compressor");g.fx.compThreshold = 100;
    // OUTBOX 8: the routing grid (with an Outbox connected), and LIFEBLOOD's OUT as six lanes.
    g.outboxPresent = true;g.outboxStatus = "OS 1.00E";g.outbox[GoMix] = 12;g.outbox[4] = 0;
    g.outboxMeter = {.5f, .2f, .7f, .1f, 0, .4f, .6f, .55f};g.settingsTab = GtOutbox;g.settingsField = 2;shot("settings-outbox");
    {
      e.lifeblood = std::make_shared<LifebloodSession>();uint32_t seed = 21;DeviceSettings device;
      e.lifeblood->network = growLifeblood({CharacterSpace, 5, PathAbstract, 6, 0x3f}, seed, device);
      e.lbLanes = true;e.lbLaneMask = 0x2f;for (int k = 0; k < 6; ++k) e.lbLaneNames[size_t(k)] = outboxDestinationName(g.outbox[size_t(k)]);
      lifebloodAssignLanes(e.lifeblood->network, seed, e.lbLaneMask);
      e.lbInputs = 6;e.page = Page::LifebloodField;e.lbVertex = LifebloodOut;shot("lifeblood-lanes");
      e.page = Page::GranolaSessionSettings;
    }
    g.outboxPresent = false;g.settingsTab = GtKey;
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
    e.page = Page::Appliances;e.applianceItem = 5;shot("home");
  }
  (void)argc;(void)argv;
  puts("granola ok");
  return 0;
}
