// AUDREY's engine (audrey.hpp): silent with FEEDBACK down, the loop waking past unity, the same output for the same seed,
// every recipe sounding near the others' level, no patch that breaks it, STOP ringing out, FREQUENCY and TUNE moving its
// pitch, IN KEY landing on the key, the macros and the stick reaching it, what is fed heard, the draws, its cost.
#include "audrey.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
using namespace amalthea;

static int failures = 0;
#define CHECK(c, m) do { if (!(c)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, m); ++failures; } } while (0)

using Sound = std::vector<float>;
constexpr int Second = 44100;
static Sound play(const AudreyPatch &p, int frames, const Sound *in = nullptr, uint32_t seed = 1, int stop = -1, float transpose = 0,
                  const std::array<float, AudreyMacros> &macro = {}, AudreyStick stick = {}) {
  static AudreyVoice v;v.reset(seed);
  Sound out(size_t(frames) * 2);
  for (int at = 0; at < frames; at += 256) {
    AudreyCtx ctx;ctx.in = in ? in->data() + at * 2 : nullptr;ctx.running = stop < 0 || at < stop;
    ctx.transpose = transpose;ctx.macro = macro;ctx.stick = stick;ctx.root = 0;ctx.scaleMask = 0xab5;   // (C major)
    v.render(p, ctx, out.data() + at * 2, std::min(256, frames - at));
  }
  return out;
}
static double rms(const Sound &s, int from = 0, int to = -1) {
  double t = 0;size_t n = 0;const size_t end = to < 0 ? s.size() : size_t(to) * 2;
  for (size_t i = size_t(from) * 2; i < end; ++i, ++n) t += double(s[i]) * s[i];
  return std::sqrt(t / double(std::max<size_t>(1, n)));
}
static bool finite(const Sound &s) { return std::all_of(s.begin(), s.end(), [](float x) { return std::isfinite(x) && std::fabs(x) < 2; }); }
// its pitch: the strongest period by autocorrelation (left channel), 40 Hz .. 2 kHz
static double pitch(const Sound &s, int from) {
  const int n = std::min<int>(8192, int(s.size() / 2) - from);double best = -1;int lag = 0;
  for (int l = Second / 2000; l < Second / 40; ++l) {
    double c = 0;for (int i = 0; i + l < n; ++i) c += double(s[size_t(from + i) * 2]) * s[size_t(from + i + l) * 2];
    if (c > best) { best = c;lag = l; }
  }
  return lag ? double(Second) / lag : 0;
}

int main() {
  // ---- the firmware's mappings
  CHECK(std::fabs(audreyNote(0) - 16) < 1e-4f && std::fabs(audreyNote(1) - 72) < 1e-4f, "FREQUENCY: notes 16 .. 72");
  CHECK(std::fabs(audreyFeedbackDb(0) + 60) < 1e-4f && std::fabs(audreyFeedbackDb(1) - 12) < 1e-4f, "FEEDBACK: -60 .. +12 dB");
  CHECK(std::fabs(audreyBodySeconds(.5f) - (.001f + .25f * .099f)) < 1e-6f, "BODY: exponential");
  CHECK(std::fabs(audreyLowpassHz(0) - 100) < .01f && std::fabs(audreyLowpassHz(1) - 18000) < 1, "LOWPASS: 100 .. 18000 Hz");
  CHECK(std::fabs(audreyHighpassHz(.5f) - 200) < .5f, "HIGHPASS: logarithmic, 200 Hz at the middle");
  CHECK(std::fabs(audreyDecay(0) - .2f) < 1e-5f && std::fabs(audreyDecay(1) - 1) < 1e-5f && audreyDecay(.5f) > .75f, "DECAY: .2 .. 1, quick to rise (the anti-exponential curve)");
  CHECK(std::fabs(audreyTimeSeconds(1, true) - audreyTimeSeconds(.5f, false)) < 1e-6f, "!!: the TIME knob halved");
  CHECK(std::fabs(audreyRepeats(1) - 1.5f) < 1e-6f, "REPEATS: past unity");
  // ---- FEEDBACK down: the noise alone, inaudible
  AudreyPatch p;audreyDefaults(p);p.v[AvFeedback] = 0;
  CHECK(rms(play(p, Second * 2), Second) < 1e-4, "FEEDBACK down: silence");
  // ---- the firmware's start, the knob turned up: the loop wakes
  audreyDefaults(p);
  const Sound a = play(p, Second * 3, nullptr, 7), b = play(p, Second * 3, nullptr, 7);
  CHECK(rms(a, Second * 2) > .02, "the defaults: the loop wakes");
  CHECK(a == b, "the same seed: the same drone");
  // ---- what is fed is heard, with the loop asleep
  { AudreyPatch q;audreyDefaults(q);q.v[AvFeedback] = .3f;
    Sound in(size_t(Second) * 8);for (int i = 0; i < Second * 4; ++i) in[size_t(i) * 2] = in[size_t(i) * 2 + 1] = .2f * float(std::sin(6.283185307 * 220 * i / Second));
    CHECK(rms(play(q, Second * 2, &in), Second) > .005, "fed: heard");
    q.v[AvInput] = 0;CHECK(rms(play(q, Second * 2, &in), Second) < 1e-3, "INPUT at 0: nothing fed"); }
  // ---- FREQUENCY moves its pitch (BODY long, so its own comb is too low to be heard as one), TUNE an octave doubles it, IN KEY lands on the key
  { AudreyPatch q;audreyDefaults(q);q.v[AvFeedback] = .86f;q.v[AvBody] = 1;q.v[AvLowpass] = .7f;q.v[AvHighpass] = .2f;q.v[AvFrequency] = (45.f - 16) / 56;
    const double lo = pitch(play(q, Second * 3), Second * 2), up = pitch(play(q, Second * 3, nullptr, 1, -1, 12), Second * 2);
    std::printf("AUDREY: A2 %.1f Hz, an octave up %.1f Hz\n", lo, up);
    CHECK(lo > 95 && lo < 125, "A2 at about 110 Hz");
    CHECK(up > lo * 1.8 && up < lo * 2.2, "TUNE +12: an octave up");
    q.v[AvFrequency] = (46.f - 16) / 56;q.v[AvKey] = 1;   // A#2, out of C major: to A or B
    const double k = pitch(play(q, Second * 3), Second * 2);CHECK((k > 100 && k < 117) || (k > 117 && k < 132), "IN KEY: a note of the key"); }
  // ---- every recipe sounds, near the others' level, a number all the way
  { double lo = 1, hi = 0;std::string quiet, loud;
    for (int k = 0; k < audreyRecipes(); ++k) {
      AudreyPatch q;audreyRecipe(q, k);const Sound s = play(q, Second * 8, nullptr, uint32_t(k + 3));
      const double r = rms(s, Second * 4);
      if (r < lo) { lo = r;quiet = audreyRecipeName(k); }
      if (r > hi) { hi = r;loud = audreyRecipeName(k); }
      CHECK(finite(s), "a recipe: finite");
    }
    std::printf("AUDREY: %d recipes, quietest %.1f dB (%s), loudest %.1f dB (%s)\n", audreyRecipes(), 20 * std::log10(lo), quiet.c_str(), 20 * std::log10(hi), loud.c_str());
    CHECK(lo > .05, "every recipe sounds (over -26 dB)");
    CHECK(hi < .4, "none far over the rest (under -8 dB)"); }
  // ---- any patch: a number
  { uint32_t r = 99;auto u = [&] { r ^= r << 13;r ^= r >> 17;r ^= r << 5;return float(r >> 8) / 16777216.f; };
    Sound in(static_cast<size_t>(Second));for (size_t i = 0; i < in.size(); ++i) in[i] = .9f * (u() * 2 - 1);
    for (int i = 0; i < 40; ++i) {
      AudreyPatch q;for (int k = 0; k < AudreyValues; ++k) q.v[size_t(k)] = audreySteps(k) ? std::floor(u() * 1.9999f) : u();
      if (i % 4 == 0) { q.v[AvFeedback] = 1;q.v[AvRepeats] = 1;q.v[AvMix] = 1;q.v[AvDecay] = 1;q.v[AvDryWet] = 1; }   // (everything at its end)
      audreyCheck(q);
      CHECK(finite(play(q, Second / 2, i & 1 ? &in : nullptr, uint32_t(i + 1))), "a random patch: finite");
    }
    AudreyPatch bad;bad.v.fill(NAN);bad.v[AvHalf] = 7;audreyCheck(bad);
    bool ok = bad.choice(AvHalf) == 1;for (float x : bad.v) ok &= std::isfinite(x) && x >= 0 && x <= 1;CHECK(ok, "a broken patch: into range"); }
  // ---- STOP: FEEDBACK falls, the reverb and the delay ring out, then silence
  { AudreyPatch q;audreyRecipe(q, 3);   // (not a CATHEDRAL: DECAY at its end holds the reverb for ever, and GRANOLA fades it)
    const Sound s = play(q, Second * 30, nullptr, 1, Second * 4);
    CHECK(rms(s, Second * 4, Second * 4 + Second / 4) > .002, "stopped: it rings on a moment");
    CHECK(rms(s, Second * 28) < 1e-4, "and falls silent"); }
  // ---- the macros and the stick reach it
  { AudreyPatch q;audreyDefaults(q);q.v[AvFeedback] = .3f;
    std::array<float, AudreyMacros> m{};m[1] = 1;   // FEEDBACK up by half its turn
    CHECK(rms(play(q, Second * 3, nullptr, 1, -1, 0, m), Second * 2) > .02, "the FEEDBACK macro wakes the loop");
    AudreyStick st;st.on = true;st.y = 1;
    q.v[AvFeedback] = .4f;CHECK(rms(play(q, Second * 3), Second * 2) < 2e-3 && rms(play(q, Second * 3, nullptr, 1, -1, 0, {}, st), Second * 2) > .02, "the stick pushes FEEDBACK past unity");
    for (int v = 0; v < AudreyValues; ++v) if (audreyMacroOf(v) >= 0) CHECK(std::string(audreyMacroName(audreyMacroOf(v))) == audreyValueName(v), "a macro named for its knob"); }
  // ---- the draws: a recipe of the family asked, INPUT kept; a part moves only its panel
  { AudreyPatch q;audreyDefaults(q);q.v[AvInput] = .31f;
    for (int f = 0; f < audreyFamilies(); ++f) { audreyDraw(q, f, uint32_t(f * 77 + 1), AudreyMove);CHECK(audreyFamilyOf(q) == f && q.v[AvInput] == .31f, "a draw: its family, INPUT kept"); }
    const AudreyPatch was = q;audreyDrawPart(q, ApReverb, 5);
    bool kept = true;for (int v : {AvFrequency, AvFeedback, AvMix, AvTime, AvInput}) kept &= q.v[size_t(v)] == was.v[size_t(v)];CHECK(kept, "a part: the rest kept");
    q = was;audreyVary(q, 9, .3f);CHECK(audreyFamilyOf(q) == audreyFamilyOf(was) && q != was, "a variation: in its family");
    int names = 0;for (int k = 0; k < audreyRecipes(); ++k) for (int j = 0; j < k; ++j) names += audreyRecipeName(k) == audreyRecipeName(j);CHECK(!names, "every recipe its own name"); }
  // ---- what it costs
  { AudreyPatch q;audreyRecipe(q, 40);AudreyVoice v;v.reset(1);AudreyCtx c;float buf[512];
    const auto t0 = std::chrono::steady_clock::now();for (int i = 0; i < Second * 10 / 256; ++i) v.render(q, c, buf, 256);
    const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    std::printf("AUDREY: %.2f%% of real time a voice\n", s * 10); }
  if (failures) std::printf("%d FAILED\n", failures);
  else std::printf("audrey: all passed\n");
  return failures ? 1 : 0;
}
