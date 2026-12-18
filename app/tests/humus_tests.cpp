// HUMUS's engine (humus.hpp): silent until it has a loop; LOOP records, closes, overdubs and plays; STOP and CLEAR; SPEED
// backwards and doubled; FADE burying what an overdub covers; a SAMPLE as the loop; WAIT locking the second recording to
// the first loop; SYNC's whole beats; a looper recording the other; LINK; every effect and every recipe finite and heard;
// the draws keeping the performer's LINK, WAIT and SYNC; every value on a panel; its cost.
#include "humus.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <memory>
#include <vector>
using namespace amalthea;

static int failures = 0;
#define CHECK(c, m) do { if (!(c)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, m); ++failures; } } while (0)
using Sound = std::vector<float>;
constexpr int Second = 44100;

static Sound sine(double hz, int frames, float amp = .3f) {
  Sound s(size_t(frames) * 2);
  for (int i = 0; i < frames; ++i) s[size_t(i) * 2] = s[size_t(i) * 2 + 1] = amp * float(std::sin(2 * 3.141592653589793 * hz * i / Second));
  return s;
}
static Sound saw(double hz, int frames, float amp = .25f) {   // (rich: every filter hears some of it)
  Sound s(size_t(frames) * 2);
  for (int i = 0; i < frames; ++i) { const double ph = std::fmod(hz * i / Second, 1.0);s[size_t(i) * 2] = s[size_t(i) * 2 + 1] = amp * float(2 * ph - 1); }
  return s;
}
static Sound noise(int frames, float amp = .25f) {   // (a sine against itself backwards cancels; this never does)
  Sound s(size_t(frames) * 2);uint32_t r = 22222;float lp = 0;
  for (int i = 0; i < frames; ++i) { r = r * 1664525u + 1013904223u;lp += (float(r >> 8) / 8388608.f - 1 - lp) * .3f;s[size_t(i) * 2] = s[size_t(i) * 2 + 1] = amp * 2 * lp; }
  return s;
}
static double rms(const Sound &s, int from = 0, int to = -1) {
  double t = 0;size_t n = 0;const size_t end = to < 0 ? s.size() : std::min(s.size(), size_t(to) * 2);
  for (size_t i = size_t(from) * 2; i < end; ++i, ++n) t += double(s[i]) * s[i];
  return std::sqrt(t / double(std::max<size_t>(1, n)));
}
static int crossings(const Sound &s, int from, int to) { int n = 0;for (int i = from + 1; i < to; ++i) n += (s[size_t(i - 1) * 2] < 0) != (s[size_t(i) * 2] < 0);return n; }
static bool finite(const Sound &s) { return std::all_of(s.begin(), s.end(), [](float x) { return std::isfinite(x) && std::fabs(x) < 4; }); }

// A run: the voice played for `frames`, presses at frames given (each a looper, a footswitch: 0 LOOP, 1 STOP, 2 CLEAR).
struct Press { int at, looper, what; };
struct Rig {
  std::unique_ptr<HumusTape> tape = std::make_unique<HumusTape>();
  HumusVoice v;HumusFeet feet{};
  Rig() { v.reset(tape.get());HumusPatch p;humusDefaults(p);run(p, 256, nullptr); }   // (the first block only learns the counts)
  Sound run(const HumusPatch &p, int frames, const Sound *in1, const Sound *in2 = nullptr, std::vector<Press> presses = {}, const int16_t *s1 = nullptr, int s1n = 0, double tempo = 120) {
    Sound out(size_t(frames) * 2);
    for (int at = 0; at < frames; at += 256) {
      const int n = std::min(256, frames - at);
      for (const auto &q : presses) if (q.at >= at && q.at < at + 256) {
        if (q.what == 0) ++feet.loop[size_t(q.looper)];else if (q.what == 1) ++feet.stop[size_t(q.looper)];else ++feet.clear[size_t(q.looper)];
      }
      HumusCtx c;c.feet = feet;c.tempo = tempo;
      if (in1 && size_t(at + n) * 2 <= in1->size()) c.in[0] = in1->data() + size_t(at) * 2;
      if (in2 && size_t(at + n) * 2 <= in2->size()) c.in[1] = in2->data() + size_t(at) * 2;
      c.sample[0] = s1;c.sampleFrames[0] = s1n;
      v.render(p, c, out.data() + size_t(at) * 2, n);
    }
    return out;
  }
};
static HumusPatch plain() { HumusPatch p;humusDefaults(p);p.v[KvWait] = 0;return p; }

int main() {
  // ---- silent with nothing in it; a recording closed by the second LOOP plays on with the input gone
  {
    Rig r;const HumusPatch p = plain();
    CHECK(rms(r.run(p, Second / 2, nullptr)) == 0, "nothing in it: silence");
    const Sound in = sine(220, Second);
    r.run(p, Second, &in, nullptr, {{0, 0, 0}});
    CHECK(r.v.view().looper[0].state == KsRecording && r.v.view().looper[0].seconds > .9f, "LOOP: recording");
    Sound out = r.run(p, Second * 2, nullptr, nullptr, {{0, 0, 0}});
    const auto &lv = r.v.view().looper[0];
    CHECK(lv.state == KsPlaying && std::fabs(lv.seconds - 1) < .02f, "LOOP again: the loop closed, a second long, playing");
    const double level = rms(out, Second / 2, Second * 2);
    if (!(level > .15 && level < .3)) std::printf("  loop level %.3f\n", level);
    CHECK(level > .15 && level < .3, "it plays what was recorded, at unity (LOOP at noon)");
    CHECK(std::abs(crossings(out, Second / 2, Second * 3 / 2) - 440) < 12, "at its pitch");
    // SPEED: 2X doubles it, -1X keeps it (backwards)
    HumusPatch fast = p;fast.v[size_t(humusLooper(0, KlSpeed))] = 6;
    out = r.run(fast, Second, nullptr);
    CHECK(std::abs(crossings(out, Second / 4, Second * 3 / 4) - 440) < 16, "SPEED 2X: an octave up");
    HumusPatch back = p;back.v[size_t(humusLooper(0, KlSpeed))] = 2;
    out = r.run(back, Second, nullptr);
    CHECK(std::abs(crossings(out, Second / 4, Second * 3 / 4) - 220) < 12 && rms(out) > .15, "SPEED -1X: backwards, its pitch");
    HumusPatch off = fast;off.v[size_t(humusLooper(0, KlSpeedOn))] = 0;
    out = r.run(off, Second, nullptr);
    CHECK(std::abs(crossings(out, Second / 4, Second * 3 / 4) - 220) < 12, "SPEED off: 1X whatever the knob");
    // STOP: silent; LOOP: plays again; CLEAR: empty
    out = r.run(p, Second, nullptr, nullptr, {{0, 0, 1}});
    CHECK(r.v.view().looper[0].state == KsStopped && rms(out, Second / 2) < 1e-4, "STOP: stopped, silent");
    out = r.run(p, Second, nullptr, nullptr, {{0, 0, 0}});
    CHECK(r.v.view().looper[0].state == KsPlaying && rms(out, Second / 2) > .15, "LOOP: playing again");
    out = r.run(p, Second, nullptr, nullptr, {{0, 0, 2}});
    CHECK(r.v.view().looper[0].state == KsEmpty && rms(out, Second / 2) < 1e-5, "CLEAR: empty, silent");
  }
  // ---- overdub: FADE at the top keeps the layer under; turned down, the old layer is buried
  {
    for (float fade : {1.f, .1f}) {
      Rig r;HumusPatch p = plain();p.v[size_t(humusLooper(0, KlFade))] = fade;
      const Sound in = sine(330, Second);
      r.run(p, Second, &in, nullptr, {{0, 0, 0}});
      r.run(p, 512, nullptr, nullptr, {{0, 0, 0}});   // closed
      const Sound none(size_t(Second) * 8, 0.f);
      r.run(p, Second * 4, &none, nullptr, {{0, 0, 0}});   // overdubbing silence for four passes
      const Sound out = r.run(p, Second, nullptr, nullptr, {{0, 0, 0}});
      const double level = rms(out, Second / 4);
      if (fade >= 1) CHECK(level > .15, "FADE at the top: overdubbing silence keeps the loop");
      else CHECK(level < .02, "FADE down: four passes of silence bury it");
    }
  }
  // ---- a SAMPLE is the loop: given, it plays; taken away, the looper empties
  {
    Rig r;const HumusPatch p = plain();
    std::vector<int16_t> smp(size_t(Second) * 2);
    for (int i = 0; i < Second; ++i) smp[size_t(i) * 2] = smp[size_t(i) * 2 + 1] = int16_t(8000 * std::sin(2 * 3.14159265 * 440 * i / Second));
    Sound out = r.run(p, Second, nullptr, nullptr, {}, smp.data(), Second);
    CHECK(r.v.view().looper[0].sample && r.v.view().looper[0].state == KsPlaying && rms(out, Second / 4) > .1, "a SAMPLE plays as the loop");
    out = r.run(p, Second / 2, nullptr);
    CHECK(r.v.view().looper[0].state == KsEmpty && rms(out, Second / 4) < 1e-5, "taken away, the looper empties");
    r.run(p, 512, nullptr, nullptr, {}, smp.data(), Second);r.run(p, 512, nullptr, nullptr, {{0, 0, 2}}, smp.data(), Second);
    CHECK(r.v.view().looper[0].state == KsEmpty, "CLEAR empties it");
    r.run(p, 512, nullptr, nullptr, {{0, 0, 0}}, smp.data(), Second);
    CHECK(r.v.view().looper[0].state == KsPlaying && r.v.view().looper[0].sample, "LOOP on it empty: the SAMPLE again");
  }
  // ---- WAIT: the second looper's recording starts when the first loop comes round, and its close likewise
  {
    Rig r;HumusPatch p = plain();p.v[KvWait] = 1;
    const Sound in = sine(220, Second * 6);
    r.run(p, Second, &in, &in, {{0, 0, 0}});
    r.run(p, 256, &in, &in, {{0, 0, 0}});   // looper 1: a second's loop
    r.run(p, Second / 2, &in, &in, {{0, 1, 0}});   // a press half way
    CHECK(r.v.view().looper[1].state == KsEmpty && r.v.view().looper[1].pending, "WAIT: looper 2's press waits for the loop");
    r.run(p, Second * 3 / 4, &in, &in);
    CHECK(r.v.view().looper[1].state == KsRecording, "and records once it came round");
    r.run(p, Second, &in, &in, {{Second / 3, 1, 0}});
    r.run(p, Second, &in, &in);
    const auto &lv = r.v.view().looper[1];
    if (std::fabs(lv.seconds - 1) > .02f) std::printf("  waited loop %.3f s\n", lv.seconds);
    CHECK(lv.state == KsPlaying && std::fabs(lv.seconds - 1) < .02f, "its close waited too: a loop as long as the first");
  }
  // ---- SYNC: a recording snaps to whole beats
  {
    Rig r;HumusPatch p = plain();p.v[KvSync] = 1;
    const Sound in = sine(220, Second * 4);
    r.run(p, Second * 13 / 10, &in, nullptr, {{0, 0, 0}});   // 1.3 s at 120: rounds down to 1 s (2 beats) ... or up
    r.run(p, Second, &in, nullptr, {{0, 0, 0}});
    const float sec = r.v.view().looper[0].seconds;
    CHECK(std::fabs(sec / .5f - std::round(sec / .5f)) < .01f && sec >= .99f, "SYNC: whole beats");
  }
  // ---- a looper recording the other; LINK FOOTSWITCHES pressing both
  {
    Rig r;HumusPatch p = plain();p.v[size_t(humusLooper(1, KlOther))] = 1;
    const Sound in = sine(220, Second);
    r.run(p, Second, &in, nullptr, {{0, 0, 0}});r.run(p, 256, nullptr, nullptr, {{0, 0, 0}});
    r.run(p, Second, nullptr, nullptr, {{0, 1, 0}});r.run(p, 256, nullptr, nullptr, {{0, 1, 0}});
    HumusPatch only2 = p;only2.v[size_t(humusLooper(0, KlLoop))] = 0;
    const Sound out = r.run(only2, Second, nullptr);
    CHECK(r.v.view().looper[1].state == KsPlaying && rms(out, Second / 4) > .1, "2 RECORDS 1: the second holds what the first played");
    Rig q;HumusPatch linked = plain();linked.v[KvLink] = KkFeet;
    q.run(linked, Second / 2, &in, &in, {{0, 0, 0}});
    CHECK(q.v.view().looper[1].state == KsRecording, "LINK FOOTSWITCHES: looper 1's press plays looper 2's too");
  }
  // ---- every effect, each way round, and every recipe: finite and heard
  {
    const Sound in = saw(110, Second * 3);
    for (int e = 0; e < HumusEffects; ++e) for (int way = 0; way < 3; ++way) for (int spread = 0; spread < 2; ++spread) {
      Rig r;HumusPatch p = plain();
      p.v[size_t(humusLooper(0, KlFxOn))] = 1;p.v[size_t(humusLooper(0, KlEffect))] = float(e);
      p.v[size_t(humusLooper(0, KlLoopFx))] = way != 1;p.v[size_t(humusLooper(0, KlDirectFx))] = way != 0;p.v[size_t(humusLooper(0, KlDirect))] = .5f;
      p.v[size_t(humusLooper(0, KlFx1))] = .7f;p.v[size_t(humusLooper(0, KlFx2))] = .3f;p.v[KvSpread] = float(spread);
      r.run(p, Second, &in, nullptr, {{0, 0, 0}});
      const Sound out = r.run(p, Second * 2, &in, nullptr, {{0, 0, 0}});
      char m[96];std::snprintf(m, sizeof m, "%s (%s, spread %d): finite and heard", humusEffectName(e), way == 0 ? "loop" : way == 1 ? "direct" : "both", spread);
      CHECK(finite(out) && rms(out, Second / 2) > .02, m);
    }
    const Sound mix = noise(Second * 3);
    for (int k = 0; k < humusRecipes(); ++k) {
      Rig r;HumusPatch p;humusRecipe(p, k);p.v[KvWait] = 0;
      r.run(p, Second, &mix, &mix, {{0, 0, 0}, {0, 1, 0}});
      const Sound out = r.run(p, Second * 2, &mix, &mix, {{0, 0, 0}, {0, 1, 0}});
      const double level = rms(out, Second / 2);
      if (!finite(out) || level < .02 || level > .9) std::printf("  %s: %.3f\n", humusRecipeName(k).c_str(), level);
      CHECK(finite(out) && level > .02 && level < .9, "every recipe plays its loops, bounded");
    }
  }
  // ---- the draws: in the family, the performer's LINK, WAIT and SYNC kept; every value on a panel
  {
    HumusPatch p;humusDraw(p, -1, 7, HumusMove);
    p.v[KvLink] = KkBoth;p.v[KvWait] = 0;p.v[KvSync] = 1;
    for (uint32_t s = 1; s < 40; ++s) {
      const int f = humusFamilyOf(p);
      HumusPatch q = p;humusVary(q, s, .5f);
      CHECK(humusFamilyOf(q) == f, "a variation stays in its family");
      humusDraw(q, -1, s * 7919, HumusMove);
      CHECK(q.choice(KvLink) == KkBoth && q.choice(KvWait) == 0 && q.choice(KvSync) == 1, "a draw keeps LINK, WAIT and SYNC");
      for (int pn = 0; pn < HumusPanels; ++pn) { HumusPatch x = p;humusDrawPart(x, pn, s);CHECK(x.choice(KvLink) == KkBoth && humusFamilyOf(x) == f, "X held: the panel, the rest kept"); }
    }
    bool every[HumusValues] = {};
    for (int pn = 0; pn < HumusPanels; ++pn) { int list[HumusMaxCells];const int n = humusPanelCells(pn, list);CHECK(n >= 2 && n <= HumusMaxCells, "two to eight cells a panel");for (int i = 0; i < n; ++i) every[list[i]] = true; }
    CHECK(std::all_of(every, every + HumusValues, [](bool x) { return x; }), "every value has its cell");
    CHECK(humusFamilies() >= 10 && humusRecipes() >= 60, "the recipes: families of them");
  }
  // ---- its cost: two loopers with effects, a second of audio
  {
    Rig r;HumusPatch p;humusRecipe(p, 0);
    for (int l = 0; l < HumusLoopers; ++l) { p.v[size_t(humusLooper(l, KlFxOn))] = 1;p.v[size_t(humusLooper(l, KlEffect))] = l ? KeReverb : KeStretch; }
    const Sound in = sine(200, Second * 4);
    r.run(p, Second, &in, &in, {{0, 0, 0}, {0, 1, 0}});r.run(p, 256, &in, &in, {{0, 0, 0}, {0, 1, 0}});
    const auto t0 = std::chrono::steady_clock::now();
    r.run(p, Second * 2, &in, &in);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / 2;
    std::printf("  HUMUS: %.2f ms a second of audio (%.2f%% of a core)\n", ms, ms / 10);
  }
  if (failures) std::printf("%d FAILED\n", failures);else std::printf("humus: all passed\n");
  return failures ? 1 : 0;
}
