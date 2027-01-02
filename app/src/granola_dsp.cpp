// GRANOLA's audio: the grain clouds, the BODY strings, the TONE filter and the mix
// (granola_dsp.hpp; docs/GRANOLA.md for the reasons behind each choice).
#include "granola_luna.hpp"
#include "granola_thrifty.hpp"
#include "dj_filter.hpp"
#include "granola_dsp.hpp"
#include "granola_mangler.hpp"
#include "granola_ballsy.hpp"
#include "granola_bricks.hpp"
#include "granola_fugitive.hpp"
#include "speakers.hpp"
#include "core.hpp"
#include "effects.hpp"
#include "studio_recorder.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <condition_variable>
#include <deque>
#include <thread>
#ifdef __linux__
#include <pthread.h>
#endif
namespace amalthea {
float granolaScanSpeed(float v);
float granolaSizeSeconds(float v);
float granolaDensityHz(float v);
float granolaSpraySeconds(float v);
namespace {
constexpr int MaxGrains = 40;      // per track; a full cloud skips new grains (never cuts one short)
constexpr int Table = 1024;
constexpr float WslGain = 1.f;
constexpr float TestyGain = .62f;   // TESTY's output into its lane (its recipes play at .16 RMS)
constexpr float CircuitsGain = .62f;   // CIRCUITS's, likewise (each recipe's trim, circuitsTrim, brings it to .16 RMS)
constexpr float GardenGain = .85f;   // GARDEN's (its leveller holds it near .12 RMS)
constexpr float AudreyGain = .72f;   // AUDREY's (its recipes play at -17 dB RMS, about .14)
constexpr float HumusGain = 1.f;     // HUMUS's (its loops are what it was fed, at unity with LOOP at noon)
constexpr float LunaGain = 1;        // LUNA's (not measured yet: its recipes' own VOLUME is vault_luna_loudness.inc's)
constexpr float ThriftyGain = 1.6f;  // THRIFTY's (each draw sets its own VOLUME: whole kits then play near -18 dB RMS, their peaks under .9)
constexpr float KnossosGain = 1;     // KNOSSOS's (its recipes are levelled to -17 dB RMS, about .14)
constexpr float LyraGain = .72f;     // LYRA's (its recipes play near -17 dB RMS, about .14)
constexpr float TapGain = 1.6f;     // another track's lane into TESTY or CIRCUITS (near a sample's level: its operators bend by level)
constexpr float ChownGain = 1.f;    // CHOWN's output into its lane (its leveller, from the recipe's trim, holds it near -20 dB RMS)
constexpr float AtomGain = 1.5f;    // ATOMSMASH's output (GlitchScaper's own, its mix's 0.4 in it) into its lane: near -20 dB RMS as it plays
constexpr float HolGain = 1.f;      // HOLOS's output into its lane (its trim brings every patch near -20 dB RMS)      // WEASEL's output into its lane (its trim brings every patch near -20 dB RMS)
constexpr float LilGain = 1.f;      // LILLIPUT's output into its lane (its trim brings every patch near -16 dB)
constexpr double Pi = 3.14159265358979323846;

// ---------------------------------------------------------------- loading
uint32_t le32(const uint8_t *p) { return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24; }
uint16_t le16(const uint8_t *p) { return uint16_t(p[0] | p[1] << 8); }
double bessel0(double x) { double sum = 1, term = 1; for (int k = 1; k < 40; ++k) { term *= (x / (2 * k)) * (x / (2 * k)); sum += term; } return sum; }
// A Kaiser-windowed sinc low-pass, `taps` long, cutoff as a share of Nyquist.
std::vector<float> lowpass(int taps, double cutoff, double beta = 7) {
  std::vector<float> h(static_cast<size_t>(taps), 0.f);
  const double mid = (taps - 1) / 2.0, norm = bessel0(beta);
  double sum = 0;
  for (int i = 0; i < taps; ++i) {
    double n = i - mid, x = n * cutoff, s = std::fabs(x) < 1e-9 ? 1 : std::sin(Pi * x) / (Pi * x), w = n / mid;
    double v = cutoff * s * bessel0(beta * std::sqrt(std::max(0.0, 1 - w * w))) / norm;
    h[size_t(i)] = float(v); sum += v;
  }
  for (auto &v : h) v = float(v / sum);
  return h;
}
// Any rate to 44.1 kHz: a 48-tap Kaiser sinc per output frame (offline, once per load).
std::vector<float> resample(const std::vector<float> &in, int rate) {
  if (rate == GranolaRate) return in;
  const size_t frames = in.size() / 2;
  const double ratio = double(rate) / GranolaRate;   // input frames per output frame
  const double cutoff = std::min(1.0, 1 / ratio) * .94;
  const size_t outFrames = size_t(double(frames) / ratio);
  std::vector<float> out(outFrames * 2);
  constexpr int Half = 24;
  const double norm = bessel0(7);
  for (size_t o = 0; o < outFrames; ++o) {
    double at = o * ratio;
    long i0 = long(std::floor(at));
    double l = 0, r = 0, sum = 0;
    for (long k = i0 - Half + 1; k <= i0 + Half; ++k) {
      double n = at - double(k), x = n * cutoff, s = std::fabs(x) < 1e-9 ? 1 : std::sin(Pi * x) / (Pi * x), w = n / Half;
      double h = s * bessel0(7 * std::sqrt(std::max(0.0, 1 - w * w))) / norm;
      sum += h;
      if (k < 0 || k >= long(frames)) continue;
      l += h * in[size_t(k) * 2]; r += h * in[size_t(k) * 2 + 1];
    }
    if (sum > 0) { l /= sum; r /= sum; }
    out[o * 2] = float(l); out[o * 2 + 1] = float(r);
  }
  return out;
}
// Half the rate: low-pass at 0.45 of the new Nyquist, then every second frame.
std::vector<float> halve(const std::vector<float> &in) {
  static const std::vector<float> h = lowpass(47, .45);
  const long frames = long(in.size() / 2), half = long(h.size() / 2);
  std::vector<float> out(size_t(frames / 2) * 2);
  for (long o = 0; o < frames / 2; ++o) {
    float l = 0, r = 0;
    for (long k = 0; k < long(h.size()); ++k) {
      long i = o * 2 + k - half;
      if (i < 0 || i >= frames) continue;
      l += h[size_t(k)] * in[size_t(i) * 2]; r += h[size_t(k)] * in[size_t(i) * 2 + 1];
    }
    out[size_t(o) * 2] = l; out[size_t(o) * 2 + 1] = r;
  }
  return out;
}
std::vector<int16_t> quantize(const std::vector<float> &in) {
  std::vector<int16_t> out(in.size());
  for (size_t i = 0; i < in.size(); ++i) out[i] = int16_t(std::lrint(std::clamp(in[i], -1.f, 1.f) * 32767.f));
  return out;
}

// ---------------------------------------------------------------- windows
struct Windows {
  // SMOOTH (Hann), FLAT (a Tukey with short tapers: keeps more of the source) and SHARP (a fast
  // rise into an exponential fall: struck, percussive grains). SHAPE morphs across the three.
  std::array<float, Table + 2> hann{}, tukey{}, struck{};
  Windows() {
    for (int i = 0; i <= Table + 1; ++i) {
      double x = std::min(1.0, double(i) / Table);
      hann[size_t(i)] = float(.5 - .5 * std::cos(2 * Pi * x));
      constexpr double taper = .18;
      tukey[size_t(i)] = float(x < taper ? .5 - .5 * std::cos(Pi * x / taper) : x > 1 - taper ? .5 - .5 * std::cos(Pi * (1 - x) / taper) : 1);
      constexpr double rise = .035;
      double tail = x < rise ? .5 - .5 * std::cos(Pi * x / rise) : std::exp(-6.9 * (x - rise) / (1 - rise));
      struck[size_t(i)] = float(tail * (x > .97 ? (1 - x) / .03 : 1));
    }
  }
};
const Windows &windows() { static const Windows w; return w; }

// ---------------------------------------------------------------- the BODY
// Six plucked-string loops (Karplus-Strong) tuned to the key, excited by the cloud: they only ever
// ring at their own pitches, so whatever the sample is, what they add is in key.
struct Body {
  static constexpr int Strings = 6, Line = 2048;
  struct String { std::array<float, Line> line{}; int write = 0; float delay = 200, target = 200, lp = 0, gain = .99f; float panL = 1, panR = 1; };
  std::array<String, Strings> s;
  float hpState = 0, hpIn = 0, energy = 0;
  bool tuned = false;
  Body() {
    static const float pans[Strings] = {-.2f, .25f, -.6f, .6f, -.85f, .85f};
    for (int k = 0; k < Strings; ++k) { float a = (pans[k] + 1) * float(Pi) / 4; s[size_t(k)].panL = std::cos(a) * 1.4142f; s[size_t(k)].panR = std::sin(a) * 1.4142f; }
  }
  void tune(const std::array<int, 6> &notes, float ring, float lpCoef) {
    const float t60 = .6f * std::pow(20.f, ring);   // 0.6 .. 12 s
    for (int k = 0; k < Strings; ++k) {
      auto &st = s[size_t(k)];
      float f = 440.f * std::pow(2.f, (notes[size_t(k)] - 69) / 12.f);
      // The loop's low-pass delays the signal by about (1 - c) / c samples at low frequencies.
      float d = GranolaRate / f - (1 - lpCoef) / lpCoef;
      st.target = std::clamp(d, 8.f, float(Line - 4));
      if (!tuned) st.delay = st.target;
      st.gain = std::pow(10.f, -3.f * (GranolaRate / f) / (t60 * GranolaRate));
    }
    tuned = true;
  }
  // in / out: interleaved stereo; mix 0 .. 1 (the wet share). Returns the wet energy.
  void process(float *io, int n, float mix0, float mix1, float lpCoef) {
    for (auto &st : s) st.delay += (st.target - st.delay) * .08f;   // a key change glides
    float e = 0;
    const float hpC = .978f;   // ~150 Hz: the strings are played by the cloud's body, not its rumble
    for (int f = 0; f < n; ++f) {
      float x = (io[f * 2] + io[f * 2 + 1]) * .5f;
      float hp = hpC * (hpState + x - hpIn); hpIn = x; hpState = hp;
      float exc = hp * .3f;
      float wl = 0, wr = 0;
      for (auto &st : s) {
        float rd = float(st.write) - st.delay;
        if (rd < 0) rd += Line;
        int i0 = int(rd); float fr = rd - float(i0);
        float a = st.line[size_t(i0 & (Line - 1))], b = st.line[size_t((i0 + 1) & (Line - 1))];
        float y = a + fr * (b - a);
        st.lp += lpCoef * (y - st.lp);
        float fb = st.lp * st.gain;
        fb = fb / (1 + std::fabs(fb) * .25f);   // soft: a loud cloud saturates, never blows up
        st.line[size_t(st.write)] = exc + fb;
        st.write = (st.write + 1) & (Line - 1);
        wl += y * st.panL; wr += y * st.panR;
      }
      e += wl * wl + wr * wr;
      // BODY at full: the strings lead, the cloud a little under them.
      float m = mix0 + (mix1 - mix0) * float(f + 1) / float(n), dry = 1 - .6f * m, wet = m * .6f;
      io[f * 2] = io[f * 2] * dry + wl * wet;
      io[f * 2 + 1] = io[f * 2 + 1] * dry + wr * wet;
    }
    energy = e / float(n);
  }
  void clear() { for (auto &st : s) { st.line.fill(0); st.lp = 0; } hpState = hpIn = 0; energy = 0; }
};

// ---------------------------------------------------------------- TONE
// Two TPT state-variable filters in series: the low-pass closes below the centre, the high-pass
// opens above it. Resonance rises with the distance from the centre.
struct Svf {
  float ic1[2]{}, ic2[2]{}, g = 1, k = 1.414f, a1 = 0, a2 = 0, a3 = 0;
  void set(float hz, float q) { g = std::tan(float(Pi) * std::min(hz, 20000.f) / GranolaRate); k = 1 / q; a1 = 1 / (1 + g * (g + k)); a2 = g * a1; a3 = g * a2; }
  float run(float v0, int c, bool high) {
    float v3 = v0 - ic2[c], v1 = a1 * ic1[c] + a2 * v3, v2 = ic2[c] + a2 * ic1[c] + a3 * v3;
    ic1[c] = 2 * v1 - ic1[c]; ic2[c] = 2 * v2 - ic2[c];
    return high ? v0 - k * v1 - v2 : v2;
  }
};

// The track's multimode filter: one TPT state-variable filter, every response from the same state.
struct Multimode {
  float ic1[2]{}, ic2[2]{}, hz = 2000, g = .1f, k = 1, a1 = 0, a2 = 0, a3 = 0;int mode = GfOff;
  void set(int m, float targetHz, float resonance) {
    if (m != mode) { mode = m; clear(); hz = targetHz; }
    hz += (targetHz - hz) * .35f;   // a cutoff change glides over a few blocks
    g = std::tan(float(Pi) * std::min(hz, 19000.f) / GranolaRate);
    k = 1 / (.5f + resonance * resonance * 15.5f);   // Q .5 .. 16
    a1 = 1 / (1 + g * (g + k)); a2 = g * a1; a3 = g * a2;
  }
  void clear() { ic1[0] = ic1[1] = ic2[0] = ic2[1] = 0; }
  void process(float *io, int n) {
    if (mode == GfOff) return;
    // Resonance raises the peak by about Q: trim the low and high pass so a sweep stays even.
    const float trim = mode == GfLowPass || mode == GfHighPass ? std::min(1.f, 1.6f * k + .2f) : 1.f;
    for (int f = 0; f < n; ++f)
      for (int c = 0; c < 2; ++c) {
        float v0 = io[f * 2 + c], v3 = v0 - ic2[c], v1 = a1 * ic1[c] + a2 * v3, v2 = ic2[c] + a2 * ic1[c] + a3 * v3;
        ic1[c] = 2 * v1 - ic1[c]; ic2[c] = 2 * v2 - ic2[c];
        float y = mode == GfLowPass ? v2 : mode == GfHighPass ? v0 - k * v1 - v2 : mode == GfBandPass ? k * v1 * 2 : v0 - k * v1;
        io[f * 2 + c] = y * trim;
      }
  }
};

uint32_t xorshift(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
float urand(uint32_t &s) { return float(xorshift(s) >> 8) * (1.f / 16777216.f); }

struct Grain {
  const GranolaSample *sample = nullptr;
  int level = 0, left = 0, offset = 0;
  uint64_t pos = 0, inc = uint64_t(1) << 32;   // 32.32 fixed point, in the level's frames
  float phase = 0, phaseInc = 0, mix = 0, gl = 1, gr = 1;
  const float *wa = nullptr, *wb = nullptr;   // the two windows SHAPE blends between
};

struct Patch {
  struct Track {
    std::array<float, GranolaParams> value{};
    std::array<float, ManglerParams> mangle{};uint32_t mangleSeed = 1;bool mangler = false;float minLoop = .05f;
    std::array<float, BallsyParams> balls{};uint32_t ballsySeed = 1;bool ballsy = false;   // BALLSY (a SYNTH track's)
    FugitiveHeadValues fugHead{};FugitiveSubjectValues fugSubject{};uint32_t fugitiveSeed = 1;bool fugitive = false;   // FUGITIVE (likewise)
    std::array<float, BricksParams> brick{};std::array<BrickNote, BricksMax> brickNote{};int brickCount = 0;uint32_t brickSeed = 1;bool bricks = false;BrickPress brickPress{};   // BRICKLAYER (likewise)
    GranolaInstrument *instrument = nullptr;double tempo = 100;int lowest = 48;
    bool lilliput = false;lil_patch_t lil{};uint32_t lilTrim = 0;   // LILLIPUT: its patch, and the trim's serial
    bool weasel = false;wsl_patch_t wsl{};uint32_t wslTrim = 0;     // WEASEL: likewise (its REELS read `sample`)
    bool holos = false;HolosPatch hol{};uint32_t holTrim = 0;HolosRack *rack = nullptr;   // HOLOS: its patch and the rack made of it
    bool atom = false;AtomPatch atm{};   // ATOMSMASH: its patch (LOOP and STREAM read `sample`)
    bool chown = false;ChownPatch chw{};std::array<bool, 2> touch{};   // CHOWN: its patch, the pads touched
    bool testy = false;TestyPatch tst{};int inA = 0, inB = 0;   // TESTY: its patch and its inputs (the SAMPLE is `sample`)
    bool circuits = false;CircuitsPatch crc{};   // CIRCUITS: its patch (its inputs: inA and inB too)
    bool garden = false;GardenPatch gdn{};GardenStick hand{};   // GARDEN: its patch, the player's hand (its input: inA)
    bool audrey = false;AudreyPatch aud{};AudreyStick bend{};   // AUDREY: likewise
    bool knossos = false;KnossosPatch kno{};KnossosStick knoStick{};KnossosPress knoPress{};   // KNOSSOS: likewise
    bool thrifty = false;ThriftyPatch thr{};ThriftyStick thrStick{};   // THRIFTY: likewise
    bool luna = false;GranolaLunaValues lun{};int lunRecipe = 0;LunaStick lunStick{};GranolaLunaVoice *lunVoice = nullptr;   // LUNA: its controls, and its voice
    bool lyra = false;LyraPatch lyr{};LyraStick finger{};      // LYRA: likewise
    bool humus = false;HumusPatch hum{};HumusFeet feet{};HumusTape *humTape = nullptr;   // HUMUS: its patch, the footswitches, the loops' memory
    const GranolaSample *sample2 = nullptr;   // (its second looper's SAMPLE; its inputs: inA and inB, B off as A)
    int tune = 0, fine = 0, octave = 0; float pan = 0, width = .6f, ring = .55f, delay = 0, reverb = 0;
    int filter = GfOff; float cutoff = .7f, resonance = .3f;
    std::array<GranolaLfo, GranolaLfos> lfo{};
    GranolaMatrix mod{};
    bool lfoOff = false;   // switched off: no LFO runs (they start again from their phase when back on)
    std::array<int8_t, GranolaDests> stick{};float stickTurn = 0;   // the right stick: a fifth modulator, turned by hand
    bool playing = false, audible = true;
    float fadeIn = 0, fadeOut = 0;   // seconds
    const GranolaSample *sample = nullptr;
    uint64_t heads = 0;
  };
  std::array<Track, GranolaTracks> track{};
  int root = 0, scale = 2;
  std::array<int8_t, 8> harmony{};int harmonyCount = 0;   // HARMONY's intervals for the key
  std::array<int8_t, 12> scaleSteps{};int scaleSize = 7;   // the key's semitones above the root (BALLSY's walls)
  GranolaFx fx;
  std::array<uint8_t, GranolaTracks> out{};   // each track's OUT
  double atomTempo = 120;   // the ATOMSMASH tracks' clock
};

struct Report {
  std::array<float, GranolaTracks> head{}, meter{};
  std::array<std::array<float, GranolaAllParams>, GranolaTracks> live{};
  std::array<GranolaState::Mangle, GranolaTracks> mangle{};
  std::array<GranolaState::Ballsy, GranolaTracks> ballsy{};
  std::array<GranolaState::Fugitive, GranolaTracks> fugitive{};
  std::array<GranolaState::Bricks, GranolaTracks> bricks{};
  std::array<GranolaState::Lil, GranolaTracks> lil{};
  std::array<wsl_view_t, GranolaTracks> wsl{};
  std::array<HolosView, GranolaTracks> hol{};
  std::array<AtomView, GranolaTracks> atom{};
  std::array<ChownView, GranolaTracks> chw{};
  std::array<TestyView, GranolaTracks> tst{};
  std::array<CircuitsView, GranolaTracks> crc{};
  std::array<GardenView, GranolaTracks> gdn{};
  std::array<AudreyView, GranolaTracks> aud{};
  std::array<LyraView, GranolaTracks> lyr{};
  std::array<KnossosView, GranolaTracks> kno{};
  std::array<HumusView, GranolaTracks> hum{};
  std::array<LunaGlance, GranolaTracks> lun{};
  std::array<ThriftyView, GranolaTracks> thr{};
  std::array<std::array<float, GranolaLfos>, GranolaTracks> lfo{};
  std::array<std::array<GranolaState::Grain, 24>, GranolaTracks> grains{};
  float audition = -1;
};
} // namespace

struct GranolaAudio::Impl {
  // UI side.
  std::mutex pendingMutex;Patch pending;bool fresh = false;uint64_t submitted = 0;
  std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> held{};
  std::shared_ptr<const GranolaSample> auditionHeld;
  struct Retired { std::shared_ptr<const GranolaSample> sample; std::chrono::steady_clock::time_point at; uint64_t serial; std::shared_ptr<GranolaInstrument> instrument; std::shared_ptr<HolosRack> rack; std::shared_ptr<HumusTape> tape; std::shared_ptr<GranolaLunaVoice> luna; };
  std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> held2{};   // HUMUS's SAMPLE 2s
  std::array<std::shared_ptr<HumusTape>, GranolaTracks> tapes{};             // HUMUS's loops, made here (never on the audio thread)
  std::array<std::shared_ptr<GranolaLunaVoice>, GranolaTracks> lunas{};       // LUNA's voices, likewise
  std::array<std::shared_ptr<GranolaInstrument>, GranolaTracks> instruments{};
  std::array<std::shared_ptr<HolosRack>, GranolaTracks> racks{};
  std::deque<Retired> retired;
  std::atomic<uint64_t> adopted{0};
  std::mutex auditionMutex;const GranolaSample *auditionNext = nullptr;bool auditionFresh = false;
  // Audio side.
  Patch patch;
  struct TrackDsp {
    std::array<Grain, MaxGrains> grains{};int count = 0;
    const GranolaSample *sample = nullptr;float fade = 1;bool swapping = false;const GranolaSample *next = nullptr;
    double head = 0, toNext = 0;uint64_t heads = ~0ull;
    std::array<double, GranolaLfos> lfoPhase{};std::array<float, GranolaLfos> held{}, drift{}, driftTarget{};
    std::array<GranolaLfo, GranolaLfos> lfoSeen{};
    Body body;Svf lowpass, highpass;Multimode filter;float lpHz = 20000, hpHz = 20, bodyMix = 0, level = 0, panNow = 0;
    float meter = 0;uint32_t rng = 1;float sendD = 0, sendR = 0;
    float delayNow = 0, reverbNow = 0;   // the sends as the matrix moves them (lanes() reads them)
    float playFade = 0, fadeGain = 1;   // FADE IN / OUT: 0 silent .. 1 full, and the gain it gives (its square)
    float dAmount = 0, rAmount = 0;   // this block's DELAY and REVERB sends, their mean level (the OUTBOX share)
    std::array<GranolaState::Grain, 24> recent{};int recentAt = 0;
    std::array<float, GranolaAllParams> live{};std::array<float, GranolaLfos> lfoNow{};
    std::array<float, GranolaDests> stickOff{};   // the right stick's offsets as they glide to where it is turned
    Mangler mangler;bool mangling = false;
    Ballsy ballsy;bool bouncing = false;
    Fugitive fugitive;bool fleeing = false;
    Bricks bricks;bool laying = false, trying = false;   // trying: a note heard by hand while stopped
    lil_t *lil = nullptr;bool lilOn = false;   // LILLIPUT: its own mixer (made with the audio, never on its thread)
    wsl_t *wsl = nullptr;bool wslOn = false;   // WEASEL: its own voice (likewise)
    // Stopped, LILLIPUT's send effects and WEASEL's space ring out: rendered on until four seconds under -90 dB (at
    // most twenty, the last two faded), then they wait where they were.
    struct Tail {
      bool ringing = false;float quiet = 0, stopped = 0;
      // gain(): the last two seconds faded; after(): a stopped block heard, whether to go on
      float gain() const { return stopped > 18 ? std::max(0.f, (20 - stopped) / 2) : 1.f; }
      void playing() { ringing = true; quiet = stopped = 0; }
      void after(const float *buf, int n, double dt) {
        float peak = 0;for (int i = 0; i < n * 2; ++i) peak = std::max(peak, std::fabs(buf[i]));
        quiet = peak < 3e-5f ? quiet + float(dt) : 0.f; stopped += float(dt);
        if (quiet > 4 || stopped >= 20) ringing = false;
      }
    } lilTail, wslTail, atomTail, chownTail, testyTail, circuitsTail, gardenTail, audreyTail, lyraTail, humusTail, knossosTail, lunaTail, thriftyTail;
    AtomVoice *atomVoice = nullptr;bool atomOn = false;   // ATOMSMASH: its own voice (made with the audio)
    ChownVoice *chownVoice = nullptr;bool chownOn = false;   // CHOWN: likewise
    ChownLeveller chownLevel;int chownRecipe = -2;           // (its level, from the recipe's trim when the recipe changes)
    TestyVoice testyVoice;bool testyOn = false;double tape = 0;float feed = 0;   // TESTY: its voice, its place in the sample, its inputs' gate
    CircuitsVoice circuitsVoice;bool circuitsOn = false;float circuitsTrim = 0;   // CIRCUITS: likewise (`tape` and `feed` are its too)
    GardenVoice gardenVoice;bool gardenOn = false;   // GARDEN: likewise (`tape` and `feed` too)
    AudreyVoice audreyVoice;bool audreyOn = false;   // AUDREY: likewise
    GranolaThriftyVoice thriftyVoice;bool thriftyOn = false;uint32_t thriftyStrikes = 0;   // THRIFTY: its voice
    GranolaLunaVoice *lunaVoice = nullptr;           // LUNA: the one playing (made in submit)
    KnossosVoice knossosVoice;bool knossosOn = false;   // KNOSSOS: likewise
    LyraVoice lyraVoice;bool lyraOn = false;         // LYRA: likewise
    HumusVoice humusVoice;bool humusOn = false;      // HUMUS: likewise (`feed` too)
    float tap[512]{}, tapWas[512]{};   // the lane before LEVEL and MUTE, for a TESTY or CIRCUITS track to read: this block's, and the last 256 frames before it
    HolosRack *rack = nullptr, *oldRack = nullptr;int oldFade = 0;   // HOLOS: the rack playing, and the one it replaced (faded out)
    float lane[512]{};
  };
  std::array<TrackDsp, GranolaTracks> t{};
  // ATOMSMASH's clock, shared by its tracks so their sequences lock: beats since the first of them started (it starts
  // again from 0 when none plays). Only its tracks read it.
  double atomBeat = 0;bool atomClock = false;
  // Audition voice.
  const GranolaSample *aud = nullptr;double audPos = 0;float audGain = 0;bool audFading = false;const GranolaSample *audNext = nullptr;
  // Output limiter: instant attack on a peak above -1 dBFS, 200 ms release.
  float limitGain = 1;MasterCompressor compressor;
  // The master DELAY and REVERB (the TRACKER's buses), fed by each track's sends.
  EffectBuses buses;GranolaFx fxSeen;bool fxConfigured = false;
  float delayBus[512]{}, reverbBus[512]{};
  // SPEAKERS: the tracks spread over the channels (each with its share of the DELAY and REVERB).
  SpeakerTracks spread;
  float compGain[256]{};   // the COMPRESSOR's gain, sample by sample: every channel's tracks get it too
  std::atomic<FxAudio *> network{nullptr};
  // The recorder: each track's lane at the mix's .7, kept while it is armed (its stems).
  std::atomic<StudioRecorder *> recorder{nullptr};
  float stem[GranolaTracks][512]{};
  void keepStems(const float (*src)[512], int frames) {
    auto *rec = recorder.load(std::memory_order_acquire);
    if (!rec || !rec->armed()) return;
    for (int k = 0; k < GranolaTracks; ++k) for (int i = 0; i < frames * 2; ++i) stem[k][i] = src[k][i] * .7f;
  }
  std::mutex reportMutex;Report report;
  bool wasPlaying = false;

  // Two workers share the tracks with the audio thread (the Brick has four cores).
  std::array<std::thread, 2> workers;std::mutex jobMutex;std::condition_variable jobReady, jobDone;
  uint64_t generation = 0;int remaining = 0, jobFrames = 0;bool exiting = false;
  std::atomic<int> nextTrack{0};
  void share(int n) { for (int k; (k = nextTrack.fetch_add(1, std::memory_order_relaxed)) < passCount;) renderTrack(pass[size_t(k)], n); }
  // The tracks of this pass. A TESTY or CIRCUITS track that reads another is rendered after the rest (the second pass).
  std::array<int, GranolaTracks> pass{};int passCount = 0;
  static bool reads(const Patch::Track &p) { return ((p.testy || p.circuits) && (p.inA >= TinTrack || p.inB >= TinTrack)) || ((p.garden || p.audrey || p.lyra) && p.inA >= TinTrack) || (p.humus && (p.inA >= TinTrack || p.inB >= TinTrack)); }
  static void realtime() {
#ifdef __linux__
    sched_param priority{};priority.sched_priority = 11;pthread_setschedparam(pthread_self(), SCHED_FIFO, &priority);
#endif
#if defined(__aarch64__)
    uint64_t fpcr;asm volatile("mrs %0, fpcr" : "=r"(fpcr));fpcr |= uint64_t(1) << 24;asm volatile("msr fpcr, %0" ::"r"(fpcr));
#endif
  }
  Impl() {
    for (int k = 0; k < GranolaTracks; ++k) t[size_t(k)].rng = 0x9e3779b9u * uint32_t(k + 1) + 12345;
    for (int k = 0; k < GranolaTracks; ++k) if ((t[size_t(k)].lil = static_cast<lil_t *>(std::malloc(lil_size())))) lil_init(t[size_t(k)].lil, uint32_t(k + 1) * 7919u);
    for (int k = 0; k < GranolaTracks; ++k) if ((t[size_t(k)].wsl = static_cast<wsl_t *>(std::malloc(wsl_size())))) wsl_init(t[size_t(k)].wsl, uint32_t(k + 1) * 104729u);
    for (auto &tr : t) tr.atomVoice = new AtomVoice;   // (its noises built here, never on the audio thread)
    knossosWarm();testyWarm();chownWarm();for (auto &tr : t) tr.chownVoice = new ChownVoice;   // (likewise: its tables, its effects' memory)
    (void)windows();   // built here, never on the audio thread
    for (int w = 0; w < 2; ++w) workers[size_t(w)] = std::thread([this, w] {
      realtime();
      std::unique_lock<std::mutex> lock(jobMutex);uint64_t seen = 0;
      while (true) {
        jobReady.wait(lock, [&] { return generation != seen || exiting; });
        if (exiting) return;
        seen = generation;int n = jobFrames;
        lock.unlock();
        share(n);
        lock.lock();
        if (--remaining == 0) jobDone.notify_one();
      }
    });
  }
  ~Impl() { { std::lock_guard<std::mutex> lock(jobMutex); exiting = true; } jobReady.notify_all(); for (auto &w : workers) if (w.joinable()) w.join(); for (auto &tr : t) { std::free(tr.lil); std::free(tr.wsl); delete tr.atomVoice; delete tr.chownVoice; } }

  void adopt() {
    if (pendingMutex.try_lock()) {
      if (fresh) { patch = pending; fresh = false; adopted.store(submitted, std::memory_order_release); for (int k = 0; k < GranolaTracks; ++k) asked[size_t(k)] = patch.track[size_t(k)].playing; }
      if (!fxConfigured || patch.fx != fxSeen) {
        fxSeen = patch.fx; fxConfigured = true;
        MasterSettings m;
        m.extra[8] = {{uint8_t(fxSeen.delayTime), uint8_t(fxSeen.delayFeedback), 100}};
        m.extra[9] = {{uint8_t(fxSeen.reverbDecay), uint8_t(fxSeen.reverbLow), uint8_t(fxSeen.reverbHigh)}};
        m.reverbSpace = {{uint8_t(fxSeen.reverbPredelay), uint8_t(fxSeen.reverbWidth), 20, 75}};
        buses.configureMaster(m);
        buses.setDelayColor(fxSeen.delayTone);   // TONE: dark, flat or bright repeats
      }
      pendingMutex.unlock();
    }
    if (auditionMutex.try_lock()) {
      if (auditionFresh) { auditionFresh = false; if (aud) { audFading = true; audNext = auditionNext; } else { aud = auditionNext; audPos = 0; audGain = 0; } }
      auditionMutex.unlock();
    }
  }

  // n frames of a track's sample at `ratio` of its speed, looped, the end faded into the start over 10 ms.
  static void readTape(TrackDsp &tr, const GranolaSample *s, double ratio, float *out, int n) {
    std::fill(out, out + n * 2, 0.f);
    if (!s || s->frames < 64) return;
    const int level = ratio > 1.9 ? (ratio > 3.8 ? 2 : 1) : 0;   // (read fast: the band-limited copy, as the grains do)
    const auto &d = s->level[size_t(level)];
    const int frames = int(d.size() / 2);
    if (frames < 16) return;
    const double share = 1. / double(1 << level), fade = std::min(441. * share, frames * .25), length = frames - fade;
    auto at = [&](double pos, int c) {
      const int i = int(pos);const float x = float(pos - i);
      auto v = [&](int k) { return float(d[size_t(std::clamp(i + k, 0, frames - 1)) * 2 + size_t(c)]) * (1.f / 32768); };
      const float a = v(-1), b = v(0), e = v(1), g = v(2);   // (Hermite)
      return b + .5f * x * (e - a + x * (2 * a - 5 * b + 4 * e - g + x * (3 * (b - e) + g - a)));
    };
    for (int f = 0; f < n; ++f) {
      double pos = tr.tape * share;   // (tape: in the sample's own frames)
      if (pos >= length + fade || pos < 0) { pos = 0; tr.tape = 0; }
      const double over = pos - length;
      for (int c = 0; c < 2; ++c) out[f * 2 + c] = over > 0 ? at(pos, c) * float(1 - over / fade) + at(over, c) * float(over / fade) : at(pos, c);
      tr.tape += ratio;
      if (tr.tape * share >= length + fade) tr.tape -= length / share;
    }
  }
  // One track over n frames into tr.lane (stereo, level and pan applied).
  void renderTrack(int k, int n) {
    auto &tr = t[size_t(k)];
    const auto &p = patch.track[size_t(k)];
    float *out = tr.lane;
    std::fill(out, out + n * 2, 0.f);
    // A new sample: the grains reading the old one fade out over this block, then it lets go.
    if (p.sample != tr.sample && !tr.swapping) { tr.swapping = true; tr.next = p.sample; if (!tr.sample) tr.fade = 0; }
    const double dt = double(n) / GranolaRate;
    // ---- FADE IN / OUT: PLAY raises the track over FADE IN; stopped, it falls over FADE OUT and runs on
    // until silent. FADE OUT off: it stops at once and its grains ring out, as before fades.
    if (p.playing) { tr.playFade = p.fadeIn > 0 ? std::min(1.f, tr.playFade + float(dt / p.fadeIn)) : 1.f; tr.fadeGain = tr.playFade * tr.playFade; }
    else if (p.fadeOut > 0) { tr.playFade = std::max(0.f, tr.playFade - float(dt / p.fadeOut)); tr.fadeGain = tr.playFade * tr.playFade; }
    else tr.playFade = 0;
    const bool running = p.playing || tr.playFade > 0;
    // BRICKLAYER's X while stopped: heard, whatever FADE OUT left the track at
    if (p.bricks && p.brickPress.serial && p.brickPress.serial != tr.bricks.pressed()) tr.trying = true;
    if (running || !p.bricks) tr.trying = false;
    if (tr.trying) tr.fadeGain = 1;
    // ---- LFOs, at the block's start, through the MOD MATRIX
    std::array<float, GranolaAllParams> v{};
    std::copy(p.value.begin(), p.value.end(), v.begin());std::copy(p.mangle.begin(), p.mangle.end(), v.begin() + MgPosition);
    std::copy(p.balls.begin(), p.balls.end(), v.begin() + BySpeed);
    { const int h = granolaFugitiveStep(p.fugSubject[0], FugitiveHeads);   // (FUGITIVE: the selected head's, as at() reads them)
      std::copy(p.fugHead[size_t(h)].begin(), p.fugHead[size_t(h)].end(), v.begin() + FgDirection);
      std::copy(p.fugSubject.begin(), p.fugSubject.end(), v.begin() + FgHead); }
    std::copy(p.brick.begin(), p.brick.end(), v.begin() + BrLength);
    std::array<float, GranolaLfos> lv{};
    for (int l = 0; l < GranolaLfos; ++l) {
      const auto &lfo = p.lfoOff ? GranolaLfo{} : p.lfo[size_t(l)];
      auto &seen = tr.lfoSeen[size_t(l)];
      if (lfo.shape != seen.shape || lfo.phase != seen.phase) { tr.lfoPhase[size_t(l)] = lfo.phase; tr.held[size_t(l)] = urand(tr.rng) * 2 - 1; tr.drift[size_t(l)] = 0; tr.driftTarget[size_t(l)] = urand(tr.rng) * 2 - 1; }
      seen = lfo;
      if (lfo.shape == GLfoOff) continue;
      double before = tr.lfoPhase[size_t(l)];
      tr.lfoPhase[size_t(l)] += lfo.rate * dt;
      if (std::floor(tr.lfoPhase[size_t(l)]) != std::floor(before)) { tr.held[size_t(l)] = urand(tr.rng) * 2 - 1; tr.driftTarget[size_t(l)] = urand(tr.rng) * 2 - 1; }
      tr.drift[size_t(l)] += (tr.driftTarget[size_t(l)] - tr.drift[size_t(l)]) * float(std::min(1.0, lfo.rate * dt * 4));
      lv[size_t(l)] = granolaLfoValue(lfo.shape, tr.lfoPhase[size_t(l)], tr.held[size_t(l)], tr.drift[size_t(l)]);
    }
    // Each destination moves by the sum of its cells: 100 is half its travel each way.
    std::array<float, GranolaDests> off{};
    for (int dd = 0; dd < GranolaDests; ++dd)
      for (int l = 0; l < GranolaLfos; ++l) if (p.mod[size_t(dd)][size_t(l)]) off[size_t(dd)] += lv[size_t(l)] * p.mod[size_t(dd)][size_t(l)] * .005f;
    // The right stick (LFOs switched off or not): a full turn moves a target its cell's share of the whole travel (100:
    // all of it). It glides there (~30 ms), so turning never steps and a new draw of its targets never jumps.
    { const float k = float(1 - std::exp(-dt / .03));
      for (int dd = 0; dd < GranolaDests; ++dd) {
        auto &o = tr.stickOff[size_t(dd)];
        o += (p.stickTurn * p.stick[size_t(dd)] * .01f - o) * k;
        if (std::fabs(o) < 1e-6f) o = 0;
        off[size_t(dd)] += o;
      } }
    const float positionOffset = off[GdPosition];
    // On a MANGLER track the first nine destinations are MANGLER's parameters, on a BALLSY track BALLSY's (the
    // first, SPEED, included: POSITION's offset is the playhead's).
    // On a FUGITIVE track they move every head (the picture shows the selected one's).
    const int play = p.bricks ? PlayBricks : p.fugitive ? PlayFugitive : p.ballsy ? PlayBallsy : p.mangler ? PlayMangler : PlayGrains;
    for (int dd = p.ballsy || p.fugitive || p.bricks ? GdPosition : GdScan; dd <= GdTone; ++dd) { auto &x = v[size_t(granolaParamOfDest(dd, play))]; x = std::clamp(x + off[size_t(dd)], 0.f, 1.f); }
    const float panNow = std::clamp(p.pan + off[GdPan] * 2, -1.f, 1.f), widthNow = std::clamp(p.width + off[GdWidth], 0.f, 1.f);
    const float cutoffNow = std::clamp(p.cutoff + off[GdCutoff], 0.f, 1.f), resonanceNow = std::clamp(p.resonance + off[GdResonance], 0.f, 1.f);
    tr.delayNow = std::clamp(p.delay + off[GdDelay], 0.f, 1.f); tr.reverbNow = std::clamp(p.reverb + off[GdReverb], 0.f, 1.f);
    const GranolaSample *s = tr.sample;
    const int frames = s ? s->frames : 0;
    // ---- the playhead: set by hand, else it travels at SCAN while playing
    if (p.heads != tr.heads) { tr.heads = p.heads; tr.tape = 0; tr.head = double(p.value[GPosition]) * frames; tr.mangler.restart(); tr.ballsy.reset(p.ballsySeed ^ uint32_t(p.heads * 0x9e3779b9u)); tr.fugitive.reset(); tr.bricks.reset(); }
    if (running && frames > 0) {
      tr.head += granolaScanSpeed(v[GScan]) * n;
      tr.head = std::fmod(tr.head, double(frames));
      if (tr.head < 0) tr.head += frames;
    }
    v[GPosition] = frames > 0 ? float(tr.head / frames) : p.value[GPosition];
    tr.live = v;tr.lfoNow = lv;
    tr.live[GPosition] = frames > 0 ? float(std::fmod(std::fmod(tr.head / frames + positionOffset, 1.0) + 1, 1.0)) : v[GPosition];
    tr.live[MgPosition] = float(std::fmod(std::fmod(double(v[MgPosition]) + positionOffset, 1.0) + 1, 1.0));
    // ---- new grains (only while playing)
    const float size = granolaSizeSeconds(v[GSize]), density = granolaDensityHz(v[GDensity]);
    const float overlap = size * density, norm = 1.15f / std::sqrt(std::max(1.f, overlap));
    if (running && s && !tr.swapping && !p.mangler && !p.ballsy && !p.fugitive && !p.bricks && !p.weasel && !p.holos && !p.atom && !p.chown && !p.testy && !p.circuits && !p.garden && !p.audrey && !p.lyra && !p.humus && !p.knossos && !p.luna && !p.thrifty) {
      const double interval = GranolaRate / density;
      const float spray = granolaSpraySeconds(v[GSpray]) * GranolaRate;
      const float shape = v[GShape];
      while (tr.toNext < n) {
        int o = std::max(0, int(tr.toNext));
        // The next onset, jittered by a third either way: the cloud never locks into a pulse.
        tr.toNext += interval * (1 + .66 * (urand(tr.rng) - .5));
        if (tr.count >= MaxGrains) continue;
        Grain g;
        g.sample = s; g.offset = o;
        double semis = p.tune + 12 * p.octave + p.fine * .01 + granolaPitchSemitones(v[GPitch]);
        if (v[GHarmony] > 0 && patch.harmonyCount && urand(tr.rng) < v[GHarmony])
          semis += patch.harmony[size_t(xorshift(tr.rng) % uint32_t(patch.harmonyCount))];
        double ratio = std::pow(2.0, std::clamp(semis, -48.0, 36.0) / 12);
        g.level = ratio > 1.9 ? (ratio > 3.8 ? 2 : 1) : 0;
        g.inc = uint64_t(ratio / double(1 << g.level) * 4294967296.0);
        const int length = std::max(16, int(size * GranolaRate));
        g.left = length;
        double span = length * ratio;
        double centre = (double(tr.live[GPosition]) * frames) + (urand(tr.rng) * 2 - 1) * spray;
        double start = centre;
        if (span < frames - 4) start = std::clamp(start, 0.0, double(frames) - span - 4);
        else start = std::fmod(std::fmod(start, double(frames)) + frames, double(frames));
        g.pos = uint64_t(std::max(0.0, start / double(1 << g.level)) * 4294967296.0);
        g.phase = 0; g.phaseInc = float(Table) / float(length);
        { const auto &W = windows(); g.wa = shape < .5f ? W.hann.data() : W.tukey.data(); g.wb = shape < .5f ? W.tukey.data() : W.struck.data(); g.mix = shape < .5f ? shape * 2 : shape * 2 - 1; }
        // Its own place in the field, for its whole life: equal power, the source's stereo kept.
        float place = (urand(tr.rng) * 2 - 1) * widthNow, a = (place + 1) * float(Pi) / 4;
        g.gl = std::min(1.f, std::cos(a) * 1.4142f) * norm; g.gr = std::min(1.f, std::sin(a) * 1.4142f) * norm;
        tr.grains[size_t(tr.count++)] = g;
        auto &r = tr.recent[size_t(tr.recentAt++ % int(tr.recent.size()))];
        r.at = frames > 0 ? float(start / frames) : 0; r.age = 0;
      }
    } else if (!running) tr.toNext = std::min(tr.toNext, 0.0);
    tr.toNext -= n;
    for (auto &r : tr.recent) r.age = std::min(1.f, r.age + float(dt) * 1.5f);
    // ---- the grains
    for (int i = 0; i < tr.count;) {
      Grain &g = tr.grains[size_t(i)];
      const int16_t *d = g.sample->level[size_t(g.level)].data();
      const long lf = long(g.sample->level[size_t(g.level)].size() / 2);
      const uint64_t end = uint64_t(lf) << 32;
      for (int f = g.offset; f < n && g.left > 0; ++f, --g.left) {
        long i0 = long(g.pos >> 32);
        float fr = float(uint32_t(g.pos)) * 2.3283064365386963e-10f;
        float y[2];
        if (i0 >= 1 && i0 + 2 < lf) {
          const int16_t *q = d + (i0 - 1) * 2;
          for (int c = 0; c < 2; ++c) {
            float xm = q[c], x0 = q[2 + c], x1 = q[4 + c], x2 = q[6 + c];
            float c1 = .5f * (x1 - xm), c2 = xm - 2.5f * x0 + 2 * x1 - .5f * x2, c3 = .5f * (x2 - xm) + 1.5f * (x0 - x1);
            y[c] = ((c3 * fr + c2) * fr + c1) * fr + x0;
          }
        } else {
          for (int c = 0; c < 2; ++c) {
            auto at = [&](long j) { j %= lf; if (j < 0) j += lf; return float(d[j * 2 + c]); };
            float xm = at(i0 - 1), x0 = at(i0), x1 = at(i0 + 1), x2 = at(i0 + 2);
            float c1 = .5f * (x1 - xm), c2 = xm - 2.5f * x0 + 2 * x1 - .5f * x2, c3 = .5f * (x2 - xm) + 1.5f * (x0 - x1);
            y[c] = ((c3 * fr + c2) * fr + c1) * fr + x0;
          }
        }
        int wi = int(g.phase);
        float wf = g.phase - float(wi);
        wi = std::min(wi, Table);
        float ea = g.wa[wi] + wf * (g.wa[wi + 1] - g.wa[wi]), eb = g.wb[wi] + wf * (g.wb[wi + 1] - g.wb[wi]);
        float env = ea + g.mix * (eb - ea);
        env *= (1.f / 32768.f);
        out[f * 2] += y[0] * env * g.gl;
        out[f * 2 + 1] += y[1] * env * g.gr;
        g.pos += g.inc;
        if (g.pos >= end) g.pos -= end;
        g.phase += g.phaseInc;
      }
      g.offset = 0;
      if (g.left <= 0) { tr.grains[size_t(i)] = tr.grains[size_t(--tr.count)]; continue; }
      ++i;
    }
    // ---- swapping the sample: fade what is there, then let it go
    if (tr.swapping) {
      if (tr.sample) {
        float f0 = tr.fade, f1 = 0;
        for (int f = 0; f < n; ++f) { float g = f0 + (f1 - f0) * float(f + 1) / float(n); out[f * 2] *= g; out[f * 2 + 1] *= g; }
      }
      tr.count = 0; tr.sample = tr.next; tr.swapping = false; tr.fade = 1; tr.head = double(p.value[GPosition]) * (tr.sample ? tr.sample->frames : 0);
      tr.toNext = 0;
      tr.mangler.reset(tr.sample);
    }
    // ---- MANGLER: the sample played, cut and broken (the grains of a cloud it took over die away)
    if (p.mangler != tr.mangling) { tr.mangling = p.mangler; tr.mangler.reset(tr.sample); }
    if (p.mangler && tr.sample && !tr.swapping) {
      ManglerControls mc;
      mc.position = tr.live[MgPosition]; mc.travel = v[MgTravel]; mc.length = v[MgLength]; mc.splice = v[MgSplice]; mc.glitch = v[MgGlitch];
      mc.direction = v[MgDirection]; mc.crush = v[MgCrush]; mc.echo = v[MgEcho]; mc.echoTime = v[MgEchoTime];
      mc.voices = granolaMangleVoices(v[MgVoices]);
      mc.semis = p.tune + 12 * p.octave + p.fine * .01 + granolaPitchSemitones(v[GPitch]);
      mc.width = widthNow; mc.seed = p.mangleSeed ? p.mangleSeed : 1; mc.playing = running;
      mc.harmony = patch.harmony; mc.harmonyCount = patch.harmonyCount; mc.minLoop = p.minLoop;
      tr.mangler.render(out, n, mc);
      float at[16];
      for (int e = 0, got = tr.mangler.events(at, 16); e < got; ++e) { auto &r = tr.recent[size_t(tr.recentAt++ % int(tr.recent.size()))]; r.at = at[e]; r.age = 0; }
    }
    // ---- BALLSY: the balls play the SYNTH live (the cloud it took over dies away)
    if (p.ballsy != tr.bouncing) { tr.bouncing = p.ballsy; if (p.ballsy) tr.ballsy.reset(p.ballsySeed ^ uint32_t(p.heads * 0x9e3779b9u)); }
    // ---- FUGITIVE: the heads play the SYNTH live (likewise)
    if (p.fugitive != tr.fleeing) { tr.fleeing = p.fugitive; if (p.fugitive) tr.fugitive.reset(); }
    // ---- BRICKLAYER: the sequence plays the SYNTH live (likewise)
    if (p.bricks != tr.laying) { tr.laying = p.bricks; if (p.bricks) tr.bricks.reset(); }
    if (p.bricks) {
      BricksControls bc = granolaBricksControls(v.data() + BrLength);
      bc.note = p.brickNote; bc.count = p.brickCount;
      bc.tempo = patch.atomTempo; bc.seed = p.brickSeed ? p.brickSeed : 1; bc.playing = running && p.playing; bc.press = p.brickPress;
      bc.lowest = p.lowest + 12 * p.octave + p.tune;
      bc.scale = patch.scaleSteps; bc.scaleSize = patch.scaleSize;
      tr.bricks.render(out, n, bc, p.instrument);
      if (tr.trying && !(p.instrument && p.instrument->active())) tr.trying = false;
    } else if (p.fugitive) {
      FugitiveControls fc = granolaFugitiveControls(p.fugHead, p.fugSubject, off.data());
      fc.tempo = patch.atomTempo; fc.seed = p.fugitiveSeed ? p.fugitiveSeed : 1; fc.playing = running && p.playing;
      // The subject an octave under the recipe's register (VASCULAR's: the heads' octaves and the chord's span stack up), OCTAVE and TUNE.
      fc.lowest = p.lowest - 12 + 12 * p.octave + p.tune;
      fc.scale = patch.scaleSteps; fc.scaleSize = patch.scaleSize;
      tr.fugitive.render(out, n, fc, p.instrument);
    } else if (p.ballsy || (p.instrument && p.instrument->active())) {
      BallsyControls bc;
      bc.speed = v[BySpeed]; bc.gravity = v[ByGravity]; bc.spin = v[BySpin]; bc.chaos = v[ByChaos]; bc.length = v[ByLength];
      bc.echo = v[ByEcho]; bc.harmony = v[ByHarmony]; bc.scatter = v[ByScatter]; bc.bounce = v[ByBounce];
      bc.balls = granolaBallsyBalls(v[ByBalls]); bc.sides = granolaBallsySides(v[ByWalls]); bc.range = granolaBallsyRange(v[ByRange]);
      bc.echoStep = granolaBallsyEchoStep(v[ByEchoTime]);
      bc.tempo = p.tempo; bc.seed = p.ballsySeed ? p.ballsySeed : 1; bc.playing = running && p.playing && p.ballsy;
      // The walls' lowest note: the recipe's register, OCTAVE and TUNE, RANGE's octaves spread around it.
      bc.lowest = p.lowest + 12 * p.octave + p.tune - 12 * (bc.range / 2);
      bc.scale = patch.scaleSteps; bc.scaleSize = patch.scaleSize;
      tr.ballsy.render(out, n, bc, p.instrument);
    }
    // ---- LILLIPUT: its eight channels (from silence each time the track turns LILLIPUT), the MOD MATRIX's first
    // nine on every channel, WIDTH on its sides. Stopped, its send effects ring out, then it waits where it was.
    if (p.lilliput != tr.lilOn) { tr.lilOn = p.lilliput; if (p.lilliput && tr.lil) lil_init(tr.lil, uint32_t(k + 1) * 7919u ^ p.lilTrim); }
    if (p.lilliput && tr.lil && running) tr.lilTail.playing();
    if (p.lilliput && tr.lil && (running || tr.lilTail.ringing)) {
      lil_stopped(tr.lil, !running);
      int16_t macro[LIL_MACROS];
      for (int m = 0; m < LIL_MACROS; ++m) macro[m] = int16_t(std::clamp(int(std::lround(off[size_t(GdPosition + m)] * 1000)), -1000, 1000));
      float buf[512];
      lil_render(tr.lil, &p.lil, macro, p.lilTrim, buf, n);
      if (!running) { const float g = tr.lilTail.gain(); for (int i = 0; i < n * 2; ++i) buf[i] *= g; tr.lilTail.after(buf, n, dt); }
      const float side = widthNow * 2;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] += (mid + sd) * LilGain; out[f * 2 + 1] += (mid - sd) * LilGain;
      }
    }
    // ---- WEASEL: its voice (from silence each time the track turns WEASEL), its REELS on the track's sample, the
    // MOD MATRIX's first nine on its macros, WIDTH on its sides. Stopped, its space rings out, then it waits where it was.
    if (p.weasel != tr.wslOn) { tr.wslOn = p.weasel; if (p.weasel && tr.wsl) wsl_init(tr.wsl, uint32_t(k + 1) * 104729u ^ p.wslTrim); }
    if (p.weasel && tr.wsl && running) tr.wslTail.playing();
    if (p.weasel && tr.wsl && (running || tr.wslTail.ringing)) {
      wsl_ctx_t ctx{};
      ctx.stopped = !running;
      ctx.root = patch.root; ctx.scale = scaleMask(patch.scale); ctx.transpose = p.tune + 12 * p.octave;
      if (s && !tr.swapping && s->frames > 0) { ctx.tape = s->level[0].data(); ctx.tape_frames = s->frames; }
      for (int m = 0; m < WSL_MACROS; ++m) ctx.macro[m] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);   // (100: half the travel each way)
      ctx.trim = p.wslTrim;
      float buf[512];
      wsl_render(tr.wsl, &p.wsl, &ctx, buf, n);
      if (!running) { const float g = tr.wslTail.gain(); for (int i = 0; i < n * 2; ++i) buf[i] *= g; tr.wslTail.after(buf, n, dt); }
      const float side = widthNow * 2;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] += (mid + sd) * WslGain; out[f * 2 + 1] += (mid - sd) * WslGain;
      }
    }
    // ---- HOLOS: its rack (a new one takes over at once, the old one faded out over a few milliseconds), the MOD
    // MATRIX's first nine on its MACROS, WIDTH on its sides. Stopped, its SEQ stops and its tails ring out.
    if (p.rack != tr.rack) { if (tr.rack && p.rack) { tr.oldRack = tr.rack; tr.oldFade = 512; } else tr.oldRack = nullptr; tr.rack = p.rack; }
    if (p.holos && tr.rack) {
      HolosCtx ctx;
      ctx.root = patch.root; ctx.scale = patch.scale; ctx.transpose = p.tune + 12 * p.octave;
      for (int m = 0; m < HolosMacros; ++m) ctx.macro[size_t(m)] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);
      ctx.running = p.playing; ctx.trim = p.holTrim;
      float buf[512];
      tr.rack->render(p.hol, ctx, buf, n);
      if (tr.oldRack && tr.oldFade > 0) {
        float old[512];
        tr.oldRack->render(tr.oldRack->built(), ctx, old, n);
        for (int f = 0; f < n; ++f) {
          const float g = std::max(0.f, float(tr.oldFade - f) / 512.f);
          buf[f * 2] = buf[f * 2] * (1 - g) + old[f * 2] * g; buf[f * 2 + 1] = buf[f * 2 + 1] * (1 - g) + old[f * 2 + 1] * g;
        }
        if ((tr.oldFade -= n) <= 0) tr.oldRack = nullptr;
      }
      const float side = widthNow * 2;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] += (mid + sd) * HolGain; out[f * 2 + 1] += (mid - sd) * HolGain;
      }
    }
    // ---- ATOMSMASH: its voice (from silence each time the track turns ATOMSMASH), on the shared clock, the MOD MATRIX's
    // first nine on its macros, WIDTH on its sides. Stopped, the step that sounds plays out, and the chorus' tail rings.
    if (p.atom != tr.atomOn) { tr.atomOn = p.atom; if (p.atom && tr.atomVoice) tr.atomVoice->reset(uint32_t(k + 1)); }
    if (p.atom && tr.atomVoice && p.playing) tr.atomTail.playing();
    if (p.atom && tr.atomVoice && (p.playing || tr.atomTail.ringing)) {
      AtomCtx ctx;
      ctx.beat = atomBeat; ctx.tempo = patch.atomTempo; ctx.running = p.playing;
      ctx.transpose = p.tune + 12 * p.octave;
      for (int m = 0; m < AtomMacros; ++m) ctx.macro[size_t(m)] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);
      if (s && !tr.swapping && s->frames > 0) { ctx.tape = s->level[0].data(); ctx.tapeFrames = s->frames; }
      float buf[512];
      tr.atomVoice->render(p.atm, ctx, buf, n);
      if (!p.playing) tr.atomTail.after(buf, n, dt);
      const float side = widthNow * 2;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] += (mid + sd) * AtomGain; out[f * 2 + 1] += (mid - sd) * AtomGain;
      }
    }
    // ---- CHOWN: its voice (from silence each time the track turns CHOWN; its control periods staggered by track), the
    // MOD MATRIX's first nine on its macros, the key held by PAD 2, WIDTH on its sides. Stopped, no new notes: those
    // sounding end and its effects' tails ring.
    if (p.chown != tr.chownOn) { tr.chownOn = p.chown; tr.chownRecipe = -2; if (p.chown && tr.chownVoice) tr.chownVoice->reset(uint32_t(k + 1), k * ChownBlock / GranolaTracks); }
    if (p.chown && tr.chownVoice && p.playing) tr.chownTail.playing();
    if (p.chown && tr.chownVoice && (p.playing || tr.chownTail.ringing)) {
      ChownCtx ctx;
      ctx.running = p.playing; ctx.touch = p.touch;
      ctx.transpose = p.tune + 12 * p.octave;
      ctx.root = patch.root; ctx.scaleMask = 0;
      for (int i = 0; i < patch.scaleSize; ++i) ctx.scaleMask = uint16_t(ctx.scaleMask | 1u << patch.scaleSteps[size_t(i)]);
      for (int m = 0; m < ChownMacros; ++m) ctx.macro[size_t(m)] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);
      float buf[512];
      tr.chownVoice->render(p.chw, ctx, buf, n);
      if (!p.playing) tr.chownTail.after(buf, n, dt);
      if (p.chw.recipe != tr.chownRecipe) { tr.chownRecipe = p.chw.recipe; tr.chownLevel.reset(chownTrim(p.chw)); }
      tr.chownLevel.process(buf, n, p.playing);   // (draws move the tone far from where a trim was measured)
      const float side = widthNow * 2, gain = ChownGain;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] += (mid + sd) * gain; out[f * 2 + 1] += (mid - sd) * gain;
      }
    }
    // ---- TESTY: its voice (from silence each time the track turns TESTY). A and B are the sample, looped, or another
    // track's lane, or (B) its own GENERATOR; the MOD MATRIX's first nine on its macros, WIDTH on its sides. Stopped,
    // its inputs close and its generator stands still: what its filter holds rings out.
    if (p.testy != tr.testyOn) { tr.testyOn = p.testy; if (p.testy) { tr.testyVoice.reset(uint32_t(k + 1)); tr.tape = 0; tr.feed = 0; } }
    if (p.testy && running) tr.testyTail.playing();
    if (p.testy && (running || tr.testyTail.ringing)) {
      TestyCtx ctx;
      float tape[512], in[2][512], buf[512];
      const bool wants = p.inA == TinSample || p.inB == TinSample;
      if (wants) readTape(tr, running && !tr.swapping ? s : nullptr, std::pow(2., (p.tune + 12 * p.octave + p.fine * .01) / 12), tape, n);
      const float f0 = tr.feed, f1 = std::clamp(running ? f0 + n / 220.f : f0 - n / 220.f, 0.f, 1.f);   // (5 ms)
      tr.feed = f1;
      for (int i = 0; i < 2; ++i) {
        const int from = i ? p.inB : p.inA;
        if (from == TinOff) continue;
        const float *src = tape;float gain = 1;
        if (from >= TinTrack) {
          const int o = from - TinTrack;
          if (o == k || o >= GranolaTracks) continue;
          // (one read in this same pass may not be done: its block before this one)
          src = reads(patch.track[size_t(o)]) ? t[size_t(o)].tapWas + (256 - n) * 2 : t[size_t(o)].tap; gain = TapGain;
        }
        for (int f = 0; f < n; ++f) { const float g = gain * (f0 + (f1 - f0) * float(f + 1) / float(n)); in[i][f * 2] = src[f * 2] * g; in[i][f * 2 + 1] = src[f * 2 + 1] * g; }
        (i ? ctx.b : ctx.a) = in[i];
      }
      ctx.sidechain = p.inB != TinOff; ctx.running = running;
      ctx.tempo = patch.atomTempo; ctx.seconds = atomBeat * 60 / patch.atomTempo; ctx.clocked = true;
      ctx.transpose = p.tune + 12 * p.octave;
      for (int m = 0; m < TestyMacros; ++m) ctx.macro[size_t(m)] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);
      tr.testyVoice.render(p.tst, ctx, buf, n);
      if (!running) { const float g = tr.testyTail.gain(); for (int i = 0; i < n * 2; ++i) buf[i] *= g; tr.testyTail.after(buf, n, dt); }
      const float side = widthNow * 2;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] += (mid + sd) * TestyGain; out[f * 2 + 1] += (mid - sd) * TestyGain;
      }
    }
    // ---- CIRCUITS: its voice (from silence each time the track turns CIRCUITS). INPUT A into circuit 1, INPUT B into
    // circuit 2, as TESTY takes its own; the MOD MATRIX's first nine on its macros, TUNE on its capacitors, WIDTH on its
    // sides. Stopped, its inputs close and the fingers lift: what the capacitors hold rings out.
    if (p.circuits != tr.circuitsOn) { tr.circuitsOn = p.circuits; if (p.circuits) { tr.circuitsVoice.reset(uint32_t(k + 1)); tr.tape = 0; tr.feed = 0; tr.circuitsTrim = 0; } }
    if (p.circuits && running) tr.circuitsTail.playing();
    if (p.circuits && (running || tr.circuitsTail.ringing)) {
      CircuitsCtx ctx;
      float tape[512], in[2][512], buf[512];
      if (p.inA == TinSample || p.inB == TinSample) readTape(tr, running && !tr.swapping ? s : nullptr, std::pow(2., (p.tune + 12 * p.octave + p.fine * .01) / 12), tape, n);
      const float f0 = tr.feed, f1 = std::clamp(running ? f0 + n / 220.f : f0 - n / 220.f, 0.f, 1.f);   // (5 ms)
      tr.feed = f1;
      for (int i = 0; i < 2; ++i) {
        const int from = i ? p.inB : p.inA;
        if (from == TinOff) continue;
        const float *src = tape;float gain = 1;
        if (from >= TinTrack) {
          const int o = from - TinTrack;
          if (o == k || o >= GranolaTracks) continue;
          src = reads(patch.track[size_t(o)]) ? t[size_t(o)].tapWas + (256 - n) * 2 : t[size_t(o)].tap; gain = TapGain;   // (as TESTY's)
        }
        for (int f = 0; f < n; ++f) { const float g = gain * (f0 + (f1 - f0) * float(f + 1) / float(n)); in[i][f * 2] = src[f * 2] * g; in[i][f * 2 + 1] = src[f * 2 + 1] * g; }
        (i ? ctx.b : ctx.a) = in[i];
      }
      ctx.running = running; ctx.tempo = patch.atomTempo; ctx.seconds = atomBeat * 60 / patch.atomTempo;
      ctx.transpose = float(p.tune + 12 * p.octave) + p.fine * .01f;
      for (int m = 0; m < CircuitsMacros; ++m) ctx.macro[size_t(m)] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);
      tr.circuitsVoice.render(p.crc, ctx, buf, n);
      if (!running) { const float g = tr.circuitsTail.gain(); for (int i = 0; i < n * 2; ++i) buf[i] *= g; tr.circuitsTail.after(buf, n, dt); }
      const float side = widthNow * 2, t0 = tr.circuitsTrim, t1 = circuitsTrim(p.crc, ctx.a || ctx.b);
      for (int f = 0; f < n; ++f) {   // (a touch can burst far past its usual level: rounded off)
        const float g = t0 + (t1 - t0) * float(f + 1) / float(n), l = std::tanh(buf[f * 2] * g * 1.6f) * .625f, r = std::tanh(buf[f * 2 + 1] * g * 1.6f) * .625f;
        const float mid = (l + r) * .5f, sd = (l - r) * .5f * side;
        out[f * 2] += (mid + sd) * CircuitsGain; out[f * 2 + 1] += (mid - sd) * CircuitsGain;
      }
      tr.circuitsTrim = t1;
    }
    // ---- GARDEN: its voice (from silence each time the track turns GARDEN). INPUT into the processors beside the
    // strings; the MOD MATRIX's first nine on its macros, TUNE on the strings, WIDTH on its sides. Stopped, the hands lift
    // and what is fed closes: the strings and the processors ring out.
    if (p.garden != tr.gardenOn) { tr.gardenOn = p.garden; if (p.garden) { tr.gardenVoice.reset(uint32_t(k + 1)); tr.tape = 0; tr.feed = 0; } }
    if (p.garden && running) tr.gardenTail.playing();
    if (p.garden && (running || tr.gardenTail.ringing)) {
      GardenCtx ctx;
      float tape[512], in[512], buf[512];
      if (p.inA == TinSample) readTape(tr, running && !tr.swapping ? s : nullptr, std::pow(2., (p.tune + 12 * p.octave + p.fine * .01) / 12), tape, n);
      const float f0 = tr.feed, f1 = std::clamp(running ? f0 + n / 220.f : f0 - n / 220.f, 0.f, 1.f);   // (5 ms)
      tr.feed = f1;
      if (p.inA != TinOff) {
        const float *src = tape;float gain = 1;bool ok = true;
        if (p.inA >= TinTrack) {
          const int o = p.inA - TinTrack;
          if (o == k || o >= GranolaTracks) ok = false;
          else { src = reads(patch.track[size_t(o)]) ? t[size_t(o)].tapWas + (256 - n) * 2 : t[size_t(o)].tap; gain = TapGain; }
        }
        if (ok) { for (int f = 0; f < n; ++f) { const float g = gain * (f0 + (f1 - f0) * float(f + 1) / float(n)); in[f * 2] = src[f * 2] * g; in[f * 2 + 1] = src[f * 2 + 1] * g; } ctx.in = in; }
      }
      ctx.running = running; ctx.tempo = patch.atomTempo; ctx.seconds = atomBeat * 60 / patch.atomTempo;
      ctx.transpose = float(p.tune + 12 * p.octave) + p.fine * .01f;
      ctx.root = patch.root; ctx.scaleMask = 0;
      for (int i = 0; i < patch.scaleSize; ++i) ctx.scaleMask = uint16_t(ctx.scaleMask | 1u << patch.scaleSteps[size_t(i)]);
      for (int m = 0; m < GardenMacros; ++m) ctx.macro[size_t(m)] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);
      ctx.stick = p.hand;
      tr.gardenVoice.render(p.gdn, ctx, buf, n);
      if (!running) { const float g = tr.gardenTail.gain(); for (int i = 0; i < n * 2; ++i) buf[i] *= g; tr.gardenTail.after(buf, n, dt); }
      const float side = widthNow * 2;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] += (mid + sd) * GardenGain; out[f * 2 + 1] += (mid - sd) * GardenGain;
      }
    }
    // ---- AUDREY: its voice (from silence each time the track turns AUDREY). INPUT summed into the loop; the MOD MATRIX's
    // first nine on its knobs, TUNE on FREQUENCY, WIDTH on its sides. Stopped, FEEDBACK falls and what is fed closes:
    // the reverb and the delay ring out.
    if (p.audrey != tr.audreyOn) { tr.audreyOn = p.audrey; if (p.audrey) { tr.audreyVoice.reset(uint32_t(k + 1)); tr.tape = 0; tr.feed = 0; } }
    if (p.audrey && running) tr.audreyTail.playing();
    if (p.audrey && (running || tr.audreyTail.ringing)) {
      AudreyCtx ctx;
      float tape[512], in[512], buf[512];
      if (p.inA == TinSample) readTape(tr, running && !tr.swapping ? s : nullptr, std::pow(2., (p.tune + 12 * p.octave + p.fine * .01) / 12), tape, n);
      const float f0 = tr.feed, f1 = std::clamp(running ? f0 + n / 220.f : f0 - n / 220.f, 0.f, 1.f);   // (5 ms)
      tr.feed = f1;
      if (p.inA != TinOff) {
        const float *src = tape;float gain = 1;bool ok = true;
        if (p.inA >= TinTrack) {
          const int o = p.inA - TinTrack;
          if (o == k || o >= GranolaTracks) ok = false;
          else { src = reads(patch.track[size_t(o)]) ? t[size_t(o)].tapWas + (256 - n) * 2 : t[size_t(o)].tap; gain = TapGain; }
        }
        if (ok) { for (int f = 0; f < n; ++f) { const float g = gain * (f0 + (f1 - f0) * float(f + 1) / float(n)); in[f * 2] = src[f * 2] * g; in[f * 2 + 1] = src[f * 2 + 1] * g; } ctx.in = in; }
      }
      ctx.running = running;
      ctx.transpose = float(p.tune + 12 * p.octave) + p.fine * .01f;
      ctx.root = patch.root; ctx.scaleMask = 0;
      for (int i = 0; i < patch.scaleSize; ++i) ctx.scaleMask = uint16_t(ctx.scaleMask | 1u << patch.scaleSteps[size_t(i)]);
      for (int m = 0; m < AudreyMacros; ++m) ctx.macro[size_t(m)] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);
      ctx.stick = p.bend;
      tr.audreyVoice.render(p.aud, ctx, buf, n);
      if (!running) { const float g = tr.audreyTail.gain(); for (int i = 0; i < n * 2; ++i) buf[i] *= g; tr.audreyTail.after(buf, n, dt); }
      const float side = widthNow * 2;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] += (mid + sd) * AudreyGain; out[f * 2 + 1] += (mid - sd) * AudreyGain;
      }
    }
    // ---- KNOSSOS: its voice (from silence each time the track turns KNOSSOS). The MOD MATRIX's first nine on its knobs,
    // TUNE, FINE and OCTAVE on both oscillators, WIDTH on its sides. Stopped, the sequencers stand and the envelopes ring.
    if (p.knossos != tr.knossosOn) { tr.knossosOn = p.knossos; if (p.knossos) tr.knossosVoice.reset(uint32_t(k + 1)); }
    if (p.knossos && running) tr.knossosTail.playing();
    if (p.knossos && (running || tr.knossosTail.ringing)) {
      KnossosCtx ctx;
      float buf[512];
      ctx.running = running;
      ctx.tempo = patch.atomTempo; ctx.beat = atomBeat;
      ctx.transpose = float(p.tune + 12 * p.octave) + p.fine * .01f;
      ctx.root = patch.root; ctx.scaleMask = 0;
      for (int i = 0; i < patch.scaleSize; ++i) ctx.scaleMask = uint16_t(ctx.scaleMask | 1u << patch.scaleSteps[size_t(i)]);
      for (int m = 0; m < KnossosMacros; ++m) ctx.macro[size_t(m)] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);
      ctx.stick = p.knoStick; ctx.press = p.knoPress;
      tr.knossosVoice.render(p.kno, ctx, buf, n);
      if (!running) { const float g = tr.knossosTail.gain(); for (int i = 0; i < n * 2; ++i) buf[i] *= g; tr.knossosTail.after(buf, n, dt); }
      const float side = widthNow * 2;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] += (mid + sd) * KnossosGain; out[f * 2 + 1] += (mid - sd) * KnossosGain;
      }
    }
    // ---- THRIFTY: its kit (from silence, its supply full, each time the track turns THRIFTY). The MOD MATRIX's first nine on its
    // knobs, TUNE on its voices, WIDTH on its sides. Stopped, what sounds ends its step; struck by hand it sounds then too.
    if (p.thrifty != tr.thriftyOn) { tr.thriftyOn = p.thrifty; tr.thriftyStrikes = p.thrStick.strikes; if (p.thrifty) { tr.thriftyVoice.reset(p.thrStick.strikes); tr.thriftyTail.ringing = false; } }
    if (p.thrifty && (running || p.thrStick.strikes != tr.thriftyStrikes)) tr.thriftyTail.playing();
    tr.thriftyStrikes = p.thrStick.strikes;
    if (p.thrifty && (running || tr.thriftyTail.ringing)) {
      GranolaThriftyCtx ctx;float buf[512];
      ctx.running = running; ctx.tempo = patch.atomTempo; ctx.beat = atomBeat; ctx.transpose = p.tune; ctx.root = patch.root; ctx.scale = patch.scale; ctx.stick = p.thrStick;
      for (int m = 0; m < GranolaThriftyDests; ++m) ctx.macro[size_t(m)] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);
      tr.thriftyVoice.render(p.thr, ctx, buf, n);
      if (!running) { const float g = tr.thriftyTail.gain(); for (int i = 0; i < n * 2; ++i) buf[i] *= g; tr.thriftyTail.after(buf, n, dt); }
      const float side = widthNow * 2;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] += (mid + sd) * ThriftyGain; out[f * 2 + 1] += (mid - sd) * ThriftyGain;
      }
    }
    // ---- LUNA: its voice (from silence each time the track turns LUNA). The MOD MATRIX's first nine on its knobs, WIDTH on its
    // sides; what it is tuned to stands on its panel. Stopped, its key is let go, and what it has for after the keys is heard out.
    if (p.luna && p.lunVoice) {
      if (tr.lunaVoice != p.lunVoice) { tr.lunaVoice = p.lunVoice; p.lunVoice->reset(); tr.lunaTail.ringing = false; }
      if (running) tr.lunaTail.playing();
      if (running || tr.lunaTail.ringing) {
        GranolaLunaCtx ctx;float buf[512];
        ctx.running = running; ctx.tempo = patch.atomTempo; ctx.beat = atomBeat; ctx.root = patch.root; ctx.stick = p.lunStick;
        for (int m = 0; m < GranolaLunaDests; ++m) ctx.macro[size_t(m)] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);
        p.lunVoice->render(p.lun, p.lunRecipe, ctx, buf, n);
        if (!running) { const float g = tr.lunaTail.gain(); for (int i = 0; i < n * 2; ++i) buf[i] *= g; tr.lunaTail.after(buf, n, dt); }
        const float side = widthNow * 2;
        for (int f = 0; f < n; ++f) {
          const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
          out[f * 2] += (mid + sd) * LunaGain; out[f * 2 + 1] += (mid - sd) * LunaGain;
        }
      }
    } else tr.lunaVoice = nullptr;
    // ---- LYRA: its voice (from silence each time the track turns LYRA). INPUT into its delay and distortion; the MOD
    // MATRIX's first nine on its knobs, TUNE on every voice, WIDTH on its sides. Stopped, the hands lift and what is fed
    // closes: the voices fall as their envelopes let them, the delay rings out.
    if (p.lyra != tr.lyraOn) { tr.lyraOn = p.lyra; if (p.lyra) { tr.lyraVoice.reset(uint32_t(k + 1)); tr.tape = 0; tr.feed = 0; } }
    if (p.lyra && running) tr.lyraTail.playing();
    if (p.lyra && (running || tr.lyraTail.ringing)) {
      LyraCtx ctx;
      float tape[512], in[512], buf[512];
      if (p.inA == TinSample) readTape(tr, running && !tr.swapping ? s : nullptr, std::pow(2., (p.tune + 12 * p.octave + p.fine * .01) / 12), tape, n);
      const float f0 = tr.feed, f1 = std::clamp(running ? f0 + n / 220.f : f0 - n / 220.f, 0.f, 1.f);   // (5 ms)
      tr.feed = f1;
      if (p.inA != TinOff) {
        const float *src = tape;float gain = 1;bool ok = true;
        if (p.inA >= TinTrack) {
          const int o = p.inA - TinTrack;
          if (o == k || o >= GranolaTracks) ok = false;
          else { src = reads(patch.track[size_t(o)]) ? t[size_t(o)].tapWas + (256 - n) * 2 : t[size_t(o)].tap; gain = TapGain; }
        }
        if (ok) { for (int f = 0; f < n; ++f) { const float g = gain * (f0 + (f1 - f0) * float(f + 1) / float(n)); in[f * 2] = src[f * 2] * g; in[f * 2 + 1] = src[f * 2 + 1] * g; } ctx.in = in; }
      }
      ctx.running = running;
      ctx.tempo = patch.atomTempo; ctx.seconds = atomBeat * 60 / patch.atomTempo;
      ctx.transpose = float(p.tune + 12 * p.octave) + p.fine * .01f;
      ctx.root = patch.root; ctx.scaleMask = 0;
      for (int i = 0; i < patch.scaleSize; ++i) ctx.scaleMask = uint16_t(ctx.scaleMask | 1u << patch.scaleSteps[size_t(i)]);
      for (int m = 0; m < LyraMacros; ++m) ctx.macro[size_t(m)] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);
      ctx.stick = p.finger;
      tr.lyraVoice.render(p.lyr, ctx, buf, n);
      if (!running) { const float g = tr.lyraTail.gain(); for (int i = 0; i < n * 2; ++i) buf[i] *= g; tr.lyraTail.after(buf, n, dt); }
      const float side = widthNow * 2;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] += (mid + sd) * LyraGain; out[f * 2 + 1] += (mid - sd) * LyraGain;
      }
    }
    // ---- HUMUS: its two loopers, on the tape made for the track (a new tape: the loopers empty). INPUT 1 into the first,
    // INPUT 2 (or INPUT 1) into the second; the SAMPLEs read as they are (TUNE, FINE and OCTAVE move both speeds); the MOD
    // MATRIX's first nine on its knobs, WIDTH on its sides. Stopped, the loopers wait where they are and a reverb rings out.
    if (p.humus != tr.humusOn) { tr.humusOn = p.humus; if (p.humus) tr.feed = 0; }
    if (p.humus && tr.humusVoice.tape() != p.humTape) tr.humusVoice.reset(p.humTape);
    if (p.humus && running) tr.humusTail.playing();
    if (p.humus && (running || tr.humusTail.ringing)) {
      HumusCtx ctx;
      float inA[512], inB[512], buf[512];
      const float f0 = tr.feed, f1 = std::clamp(running ? f0 + n / 220.f : f0 - n / 220.f, 0.f, 1.f);   // (5 ms)
      tr.feed = f1;
      auto fetch = [&](int input, float *dst) -> const float * {   // another track's lane, before its LEVEL
        if (input < TinTrack) return nullptr;
        const int o = input - TinTrack;
        if (o == k || o >= GranolaTracks) return nullptr;
        const float *src = reads(patch.track[size_t(o)]) ? t[size_t(o)].tapWas + (256 - n) * 2 : t[size_t(o)].tap;
        for (int f = 0; f < n; ++f) { const float g = f0 + (f1 - f0) * float(f + 1) / float(n); dst[f * 2] = src[f * 2] * g; dst[f * 2 + 1] = src[f * 2 + 1] * g; }
        return dst;
      };
      ctx.in[0] = fetch(p.inA, inA);
      ctx.in[1] = p.inB == TinOff ? ctx.in[0] : fetch(p.inB, inB);
      const GranolaSample *samples[HumusLoopers] = {p.sample, p.sample2};
      for (int l = 0; l < HumusLoopers; ++l)
        if (const auto *smp = samples[l]; smp && smp->frames > 64 && !smp->level[0].empty()) { ctx.sample[size_t(l)] = smp->level[0].data(); ctx.sampleFrames[size_t(l)] = int(smp->level[0].size() / 2); }
      ctx.running = running;
      ctx.tempo = patch.atomTempo;
      ctx.ratio = float(std::pow(2., (p.tune + 12 * p.octave + p.fine * .01) / 12));
      for (int m = 0; m < HumusMacros; ++m) ctx.macro[size_t(m)] = std::clamp(off[size_t(GdPosition + m)], -1.f, 1.f);
      ctx.feet = p.feet;
      tr.humusVoice.render(p.hum, ctx, buf, n);
      if (!running) { const float g = tr.humusTail.gain(); for (int i = 0; i < n * 2; ++i) buf[i] *= g; tr.humusTail.after(buf, n, dt); }
      const float side = widthNow * 2;
      for (int f = 0; f < n; ++f) {
        const float mid = (buf[f * 2] + buf[f * 2 + 1]) * .5f, sd = (buf[f * 2] - buf[f * 2 + 1]) * .5f * side;
        out[f * 2] += (mid + sd) * HumusGain; out[f * 2 + 1] += (mid - sd) * HumusGain;
      }
    }
    // ---- BODY
    const float mix = p.mangler || p.ballsy || p.fugitive || p.bricks || p.lilliput || p.weasel || p.holos || p.atom || p.chown || p.testy || p.circuits || p.garden || p.audrey || p.lyra || p.humus || p.knossos || p.luna || p.thrifty ? 0.f : v[GBody];   // BODY and TONE are the cloud's
    const float lpCoef = .535f;   // the strings' loop low-pass (their brightness), fixed
    if (mix > .001f || tr.bodyMix > .001f) {
      tr.body.tune(granolaBodyNotes(patch.root, patch.scale), p.ring, lpCoef);
      tr.body.process(out, n, tr.bodyMix, mix, lpCoef);
    } else if (tr.body.energy != 0) tr.body.clear();
    tr.bodyMix = mix;
    // ---- TONE
    {
      // The square root makes the first steps either side of the centre already audible.
      float d = p.mangler || p.ballsy || p.fugitive || p.bricks || p.lilliput || p.weasel || p.holos || p.atom || p.chown || p.testy || p.circuits || p.garden || p.audrey || p.lyra || p.humus || p.knossos || p.luna || p.thrifty ? 0.f : (v[GTone] - .5f) * 2, a = std::fabs(d), s = std::sqrt(a);
      float lpTarget = d < 0 ? 16000.f * std::pow(150.f / 16000.f, s) : 20000.f;
      float hpTarget = d > 0 ? 60.f * std::pow(6000.f / 60.f, s) : 20.f;
      tr.lpHz += (lpTarget - tr.lpHz) * .35f; tr.hpHz += (hpTarget - tr.hpHz) * .35f;
      float q = .707f + 1.6f * std::sin(a * float(Pi) * .8f);
      tr.lowpass.set(tr.lpHz, d < 0 ? q : .707f); tr.highpass.set(tr.hpHz, d > 0 ? q : .707f);
      if (tr.lpHz < 19500 || tr.hpHz > 21)
        for (int f = 0; f < n; ++f)
          for (int c = 0; c < 2; ++c) out[f * 2 + c] = tr.highpass.run(tr.lowpass.run(out[f * 2 + c], c, false), c, true);
      // A resonant low-pass over a heavy cloud swells: trim it as it closes.
      if (d < 0) { float trim = 1 - a * .45f; for (int f = 0; f < n * 2; ++f) out[f] *= trim; }
    }
    // ---- the multimode FILTER
    tr.filter.set(p.filter, granolaCutoffHz(cutoffNow), resonanceNow);
    tr.filter.process(out, n);
    for (int i = 0; i < n * 2; ++i) tr.tap[i] = std::isfinite(out[i]) ? out[i] * tr.fadeGain : 0.f;   // (for a TESTY track: before LEVEL)
    // ---- LEVEL and PAN (equal-power balance), gliding across the block
    float level = v[GLevel] / .75f; level *= level;
    level *= hostGain[size_t(k)];   // (PARLIAMENT: the seat's LEVEL)
    if (!p.audible) level = 0;   // MUTE / SOLO: faded over the block, before the sends and the lanes
    level *= tr.fadeGain;
    float l0 = tr.level, p0 = tr.panNow, p1 = panNow;
    float peak = 0;
    for (int f = 0; f < n; ++f) {
      float k = float(f + 1) / float(n), lv = l0 + (level - l0) * k, pn = p0 + (p1 - p0) * k;
      float a = (pn + 1) * float(Pi) / 4, bl = std::min(1.f, std::cos(a) * 1.4142f), br = std::min(1.f, std::sin(a) * 1.4142f);
      out[f * 2] *= lv * bl; out[f * 2 + 1] *= lv * br;
      if (!std::isfinite(out[f * 2]) || !std::isfinite(out[f * 2 + 1])) { out[f * 2] = out[f * 2 + 1] = 0; tr.body.clear(); }
      peak = std::max(peak, std::max(std::fabs(out[f * 2]), std::fabs(out[f * 2 + 1])));
    }
    tr.level = level; tr.panNow = p1;
    tr.meter = std::max(peak, tr.meter * .9f);
  }

  void auditionInto(float *out, int n) {
    if (!aud) return;
    const auto &d = aud->level[0];
    const long frames = aud->frames;
    for (int f = 0; f < n; ++f) {
      if (audFading) { audGain -= 1.f / 256; if (audGain <= 0) { aud = audNext; audNext = nullptr; audFading = false; audPos = 0; audGain = 0; if (!aud) return; } }
      else audGain = std::min(1.f, audGain + 1.f / 220);
      long i = long(audPos);
      if (i >= frames) { aud = nullptr; return; }
      out[f * 2] += d[size_t(i) * 2] * (.8f / 32768.f) * audGain;
      out[f * 2 + 1] += d[size_t(i) * 2 + 1] * (.8f / 32768.f) * audGain;
      audPos += 1;
    }
  }

  void publish() {
    if (!reportMutex.try_lock()) return;
    for (int k = 0; k < GranolaTracks; ++k) {
      auto &tr = t[size_t(k)];
      report.head[size_t(k)] = tr.sample && tr.sample->frames ? float(tr.head / tr.sample->frames) : patch.track[size_t(k)].value[GPosition];
      report.mangle[size_t(k)] = tr.mangler.view();
      report.ballsy[size_t(k)] = tr.ballsy.view();
      report.fugitive[size_t(k)] = tr.fugitive.view();
      report.bricks[size_t(k)] = tr.bricks.view();
      if (tr.lilOn && tr.lil) {
        auto &l = report.lil[size_t(k)];
        const float heard = patch.track[size_t(k)].playing || tr.playFade > 0 ? 1.f : 0.f;   // (stopped, it waits: no levels shown)
        for (int c = 0; c < LIL_NCH; ++c) { l.meter[size_t(c)] = lil_meter(tr.lil, c) * heard; l.alive[size_t(c)] = uint8_t(lil_alive(tr.lil, c)); l.now[size_t(c)] = *lil_now(tr.lil, c); }
        l.out = lil_out_meter(tr.lil) * heard;
      }
      if (tr.wslOn && tr.wsl) {   // (stopped, it waits: its modules shown at rest)
        auto &w = report.wsl[size_t(k)];w = *wsl_view(tr.wsl);
        if (!patch.track[size_t(k)].playing && tr.playFade <= 0) { for (auto &a : w.module) a = 0; w.out = 0; w.gate[0] = w.gate[1] = 0; }
      }
      if (tr.rack) report.hol[size_t(k)] = tr.rack->view(); else report.hol[size_t(k)] = HolosView{};
      report.atom[size_t(k)] = tr.atomOn && tr.atomVoice ? tr.atomVoice->view() : AtomView{};
      report.chw[size_t(k)] = tr.chownOn && tr.chownVoice ? tr.chownVoice->view() : ChownView{};
      report.crc[size_t(k)] = tr.circuitsOn ? tr.circuitsVoice.view() : CircuitsView{};
      report.gdn[size_t(k)] = tr.gardenOn ? tr.gardenVoice.view() : GardenView{};
      report.aud[size_t(k)] = tr.audreyOn ? tr.audreyVoice.view() : AudreyView{};
      report.kno[size_t(k)] = tr.knossosOn ? tr.knossosVoice.view() : KnossosView{};
      report.thr[size_t(k)] = tr.thriftyOn && (patch.track[size_t(k)].playing || tr.thriftyTail.ringing) ? tr.thriftyVoice.view() : ThriftyView{};
      report.lun[size_t(k)] = tr.lunaVoice && (patch.track[size_t(k)].playing || tr.lunaTail.ringing) ? tr.lunaVoice->view() : LunaGlance{};   // (at rest: no lamps)
      report.lyr[size_t(k)] = tr.lyraOn ? tr.lyraVoice.view() : LyraView{};
      report.hum[size_t(k)] = tr.humusOn ? tr.humusVoice.view() : HumusView{};
      report.tst[size_t(k)] = tr.testyOn ? tr.testyVoice.view() : TestyView{};
      report.meter[size_t(k)] = tr.meter;
      report.live[size_t(k)] = tr.live;report.lfo[size_t(k)] = tr.lfoNow;
      report.grains[size_t(k)] = tr.recent;
    }
    report.audition = aud && aud->frames ? float(audPos / aud->frames) : -1;
    reportMutex.unlock();
  }

  std::array<float, GranolaTracks> hostGain = [] { std::array<float, GranolaTracks> a;a.fill(1.f);return a; }();
  uint32_t hostHeld = 0, wasHeld = 0;   // PARLIAMENT: the tracks held (hold()), and those held the last block
  std::array<bool, GranolaTracks> asked{};   // each track's PLAY as submitted (a held one plays only once released)
  DjPartFilter dj;   // (the Brick Pro's DJ filter, locked to a track)
  void lanes(float (*dst)[512], int frames) {
    adopt();
    // held: not playing yet; released: it starts from the top, as PLAY starts it (its playheads set again)
    for (int k = 0; k < GranolaTracks; ++k) {
      const bool held = hostHeld >> k & 1;
      patch.track[size_t(k)].playing = asked[size_t(k)] && !held;
      if (held) t[size_t(k)].heads = ~0ull;
      // (released: LILLIPUT and WEASEL from silence, their sequences from the top)
      else if (wasHeld >> k & 1) { t[size_t(k)].lilOn = false;t[size_t(k)].wslOn = false;t[size_t(k)].atomOn = false;t[size_t(k)].testyOn = false;t[size_t(k)].circuitsOn = false;t[size_t(k)].gardenOn = false;t[size_t(k)].audreyOn = false;t[size_t(k)].lyraOn = false;t[size_t(k)].knossosOn = false;t[size_t(k)].lunaVoice = nullptr;t[size_t(k)].thriftyOn = false; }
    }
    wasHeld = hostHeld;
    for (int at = 0; at < frames; at += 256) {
      int n = std::min(256, frames - at);
      // ATOMSMASH's clock (TESTY's synced LFOs and CIRCUITS's synced fingers keep it too): from 0 when the first of their tracks starts
      bool atomRunning = false;for (const auto &tk : patch.track) atomRunning |= (tk.atom || tk.testy || tk.circuits || tk.garden || tk.audrey || tk.lyra || tk.knossos || tk.luna || tk.thrifty) && tk.playing;
      if (atomRunning && !atomClock) atomBeat = 0;
      atomClock = atomRunning;
      // The six tracks shared out between this thread and the two workers, a track at a time.
      // A TESTY track that reads another waits for the rest: a second pass, when there is one.
      for (int second = 0; second < 2; ++second) {
        int count = 0;for (int k = 0; k < GranolaTracks; ++k) if (reads(patch.track[size_t(k)]) == bool(second)) ++count;
        if (!count) continue;
        {
          std::lock_guard<std::mutex> lock(jobMutex);   // (the workers are idle: the pass is theirs to read once woken)
          passCount = 0;for (int k = 0; k < GranolaTracks; ++k) if (reads(patch.track[size_t(k)]) == bool(second)) pass[size_t(passCount++)] = k;
          nextTrack.store(0, std::memory_order_relaxed);
          if (count > 1) { jobFrames = n; remaining = 2; ++generation; }
        }
        if (count > 1) jobReady.notify_all();
        share(n);
        if (count > 1) { std::unique_lock<std::mutex> lock(jobMutex); jobDone.wait(lock, [&] { return remaining == 0; }); }
      }
      for (auto &tr : t) { std::memmove(tr.tapWas, tr.tapWas + n * 2, sizeof(float) * size_t(512 - n * 2)); std::memcpy(tr.tapWas + 512 - n * 2, tr.tap, sizeof(float) * size_t(n * 2)); }
      // The Brick Pro's DJ filter locked to a track: on that track as it leaves it (its sends are taken after).
      { const int k = dj.follow(DjTarget::Granola); if (k >= 0 && k < GranolaTracks) dj.f.process(t[size_t(k)].lane, n, 2, dj.value(), GranolaRate); }
      for (int k = 0; k < GranolaTracks; ++k) std::copy(t[size_t(k)].lane, t[size_t(k)].lane + n * 2, dst[k] + at * 2);
      if (atomClock) atomBeat += double(n) * patch.atomTempo / (60.0 * GranolaRate);
      // The sends, post LEVEL and PAN, gliding across the block.
      std::fill(delayBus + at * 2, delayBus + (at + n) * 2, 0.f);std::fill(reverbBus + at * 2, reverbBus + (at + n) * 2, 0.f);
      for (int k = 0; k < GranolaTracks; ++k) {
        auto &tr = t[size_t(k)];const auto &p = patch.track[size_t(k)];
        const float d0 = tr.sendD, d1 = tr.delayNow, r0 = tr.sendR, r1 = tr.reverbNow;
        tr.dAmount = tr.rAmount = 0;
        if (d0 <= 0 && d1 <= 0 && r0 <= 0 && r1 <= 0) continue;
        float level = 0, dSum = 0, rSum = 0;
        for (int f = 0; f < n; ++f) {
          const float q = float(f + 1) / float(n), d = d0 + (d1 - d0) * q, r = r0 + (r1 - r0) * q;
          for (int c = 0; c < 2; ++c) { float x = tr.lane[f * 2 + c]; delayBus[(at + f) * 2 + c] += x * d; reverbBus[(at + f) * 2 + c] += x * r; level = std::fabs(x); dSum += level * d; rSum += level * r; }
        }
        tr.dAmount = dSum / float(n * 2); tr.rAmount = rSum / float(n * 2);
        tr.sendD = d1; tr.sendR = r1;
      }
      // The audition rides on the first lane (with LIFEBLOOD on, it is heard through the network).
      float a[512]{};
      auditionInto(a, n);
      for (int f = 0; f < n * 2; ++f) dst[0][at * 2 + f] += a[f];
    }
    publish();
  }
};

GranolaAudio::GranolaAudio() : impl(std::make_unique<Impl>()) {}
GranolaAudio::~GranolaAudio() = default;
void GranolaAudio::rest() { enabled.store(false);auditionOn.store(false);impl.reset(); }
void GranolaAudio::wake() { if (impl) return;impl = std::make_unique<Impl>();impl->recorder.store(recorder); }
void GranolaAudio::activate(bool on) { enabled.store(on, std::memory_order_release); }

void GranolaAudio::submit(const GranolaState &st, const std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> &samples,
                          const std::array<std::shared_ptr<GranolaInstrument>, GranolaTracks> &instruments,
                          const std::array<std::shared_ptr<HolosRack>, GranolaTracks> &racks,
                          const std::array<std::shared_ptr<const GranolaSample>, GranolaTracks> &samples2) {
  auto &m = *impl;
  const auto now = std::chrono::steady_clock::now();
  const uint64_t serial = ++m.submitted;
  Patch p;
  for (int k = 0; k < GranolaTracks; ++k) {
    const auto &s = st.track[size_t(k)];
    auto &d = p.track[size_t(k)];
    d.value = s.value; d.tune = s.tune; d.fine = s.fine; d.pan = s.pan; d.width = s.width; d.ring = s.ring; d.filter = s.filter; d.cutoff = s.cutoff; d.resonance = s.resonance; d.lfo = s.lfo; d.mod = s.mod; d.lfoOff = s.lfoOff; d.stick = s.stick; d.stickTurn = s.stickTurn; d.playing = s.playing; d.fadeIn = granolaFadeSeconds(s.fadeIn); d.fadeOut = granolaFadeSeconds(s.fadeOut);
    d.audible = st.audible(k); d.octave = s.octave;
    d.delay = s.delay; d.reverb = s.reverb;
    d.mangle = s.mangle; d.mangleSeed = s.mangleSeed; d.mangler = s.mangling(); d.minLoop = granolaMinLoopSeconds(s.minLoop);
    d.sample = s.lilliput || s.holos || s.chown || s.knossos || s.luna || s.thrifty ? nullptr : samples[size_t(k)].get();
    d.holos = s.holos && racks[size_t(k)]; d.hol = s.hol; d.holTrim = s.holTrim; d.rack = s.holos ? racks[size_t(k)].get() : nullptr;
    if (m.racks[size_t(k)] != racks[size_t(k)]) { if (m.racks[size_t(k)]) m.retired.push_back({nullptr, now, serial, nullptr, m.racks[size_t(k)]}); m.racks[size_t(k)] = racks[size_t(k)]; }
    d.lilliput = s.lilliput; d.lil = s.lil; d.lilTrim = s.lilTrim;
    d.weasel = s.weasel && !s.lilliput && !s.synth; d.wsl = s.wsl; d.wslTrim = s.wslTrim;
    d.atom = s.atom && !s.weasel && !s.lilliput && !s.synth && !s.holos; d.atm = s.atm;
    d.chown = s.chown && !s.atom && !s.weasel && !s.lilliput && !s.synth && !s.holos; d.chw = s.chw; d.touch = st.chwTouch[size_t(k)];
    d.testy = s.testy && !s.chown && !s.atom && !s.weasel && !s.lilliput && !s.synth && !s.holos; d.tst = s.tst; d.inA = s.tstA; d.inB = s.tstB;
    d.circuits = s.circuits && !s.testy && !s.chown && !s.atom && !s.weasel && !s.lilliput && !s.synth && !s.holos; d.crc = s.crc;
    if (d.circuits) { d.inA = s.crcA; d.inB = s.crcB == TinOff ? s.crcA : s.crcB; }   // (B off: as A)
    d.garden = s.garden && !s.circuits && !s.testy && !s.chown && !s.atom && !s.weasel && !s.lilliput && !s.synth && !s.holos; d.gdn = s.gdn; d.hand = st.gdnStick[size_t(k)];
    if (d.garden) { d.inA = s.gdnIn; d.inB = TinOff; }
    d.audrey = s.audrey && !s.garden && !s.circuits && !s.testy && !s.chown && !s.atom && !s.weasel && !s.lilliput && !s.synth && !s.holos; d.aud = s.aud; d.bend = st.audStick[size_t(k)];
    if (d.audrey) { d.inA = s.audIn; d.inB = TinOff; }
    d.knossos = s.knossos && !s.humus && !s.lyra && !s.audrey && !s.garden && !s.circuits && !s.testy && !s.chown && !s.atom && !s.weasel && !s.lilliput && !s.synth && !s.holos; d.kno = s.kno; d.knoStick = st.knoStick[size_t(k)]; d.knoPress = st.knoPress[size_t(k)];
    d.thrifty = s.thrifty && !s.luna && !s.knossos && !s.humus && !s.lyra && !s.audrey && !s.garden && !s.circuits && !s.testy && !s.chown && !s.atom && !s.weasel && !s.lilliput && !s.synth && !s.holos; d.thr = s.thr; d.thrStick = st.thrStick[size_t(k)];
    d.luna = s.luna && s.lun && !s.knossos && !s.humus && !s.lyra && !s.audrey && !s.garden && !s.circuits && !s.testy && !s.chown && !s.atom && !s.weasel && !s.lilliput && !s.synth && !s.holos; d.lunStick = st.lunStick[size_t(k)];
    if (d.luna) {
      std::copy_n(s.lun->v.begin(), d.lun.size(), d.lun.begin()); d.lunRecipe = s.lun->recipe;
      if (!m.lunas[size_t(k)]) m.lunas[size_t(k)] = std::make_shared<GranolaLunaVoice>();
      d.lunVoice = m.lunas[size_t(k)].get();
    } else if (m.lunas[size_t(k)]) { m.retired.push_back({nullptr, now, serial, nullptr, nullptr, nullptr, m.lunas[size_t(k)]}); m.lunas[size_t(k)].reset(); }
    d.lyra = s.lyra && !s.audrey && !s.garden && !s.circuits && !s.testy && !s.chown && !s.atom && !s.weasel && !s.lilliput && !s.synth && !s.holos; d.lyr = s.lyr; d.finger = st.lyrStick[size_t(k)];
    if (d.lyra) { d.inA = s.lyrIn; d.inB = TinOff; }
    d.humus = s.humus && !s.lyra && !s.audrey && !s.garden && !s.circuits && !s.testy && !s.chown && !s.atom && !s.weasel && !s.lilliput && !s.synth && !s.holos; d.hum = s.hum; d.feet = st.humFeet[size_t(k)];
    if (d.humus) {
      d.inA = s.humA; d.inB = s.humB;
      if (!m.tapes[size_t(k)]) m.tapes[size_t(k)] = std::make_shared<HumusTape>();   // (its memory taken as it is written)
      d.humTape = m.tapes[size_t(k)].get();
      d.sample2 = samples2[size_t(k)].get();
    } else if (m.tapes[size_t(k)]) { m.retired.push_back({nullptr, now, serial, nullptr, nullptr, m.tapes[size_t(k)]}); m.tapes[size_t(k)].reset(); }
    if (m.held2[size_t(k)] != samples2[size_t(k)]) { if (m.held2[size_t(k)]) m.retired.push_back({m.held2[size_t(k)], now, serial}); m.held2[size_t(k)] = samples2[size_t(k)]; }
    d.balls = s.balls; d.ballsySeed = s.ballsySeed ? s.ballsySeed : 1; d.ballsy = s.bouncing();
    d.fugHead = s.fugHead; d.fugSubject = s.fugSubject; d.fugitiveSeed = s.fugitiveSeed ? s.fugitiveSeed : 1; d.fugitive = s.fleeing();
    d.brick = s.brick; d.brickNote = s.brickNote; d.brickCount = s.brickCount; d.brickSeed = s.brickSeed; d.bricks = s.laying(); d.brickPress = st.brickPress[size_t(k)];
    d.instrument = s.synth ? instruments[size_t(k)].get() : nullptr;
    if (s.synth) { d.tempo = st.hostTempo > 0 ? st.hostTempo : granolaSynthTempo(s.syn); d.lowest = 48 + st.root + 12 * granolaSynthOctave(s.syn); }
    if (m.instruments[size_t(k)] != instruments[size_t(k)]) { if (m.instruments[size_t(k)]) m.retired.push_back({nullptr, now, serial, m.instruments[size_t(k)]}); m.instruments[size_t(k)] = instruments[size_t(k)]; }
    d.heads = st.heads[size_t(k)];
    p.out[size_t(k)] = s.out;
    if (m.held[size_t(k)] != samples[size_t(k)]) { if (m.held[size_t(k)]) m.retired.push_back({m.held[size_t(k)], now, serial}); m.held[size_t(k)] = samples[size_t(k)]; }
  }
  auto iv = granolaHarmonyIntervals(st.scale);
  p.harmonyCount = int(std::min<size_t>(iv.size(), p.harmony.size()));
  for (int i = 0; i < p.harmonyCount; ++i) p.harmony[size_t(i)] = int8_t(iv[size_t(i)]);
  p.root = st.root; p.scale = st.scale; p.fx = st.fx; p.atomTempo = granolaAtomTempo(st);
  { const uint16_t mask = scaleMask(st.scale); p.scaleSize = 0; for (int i = 0; i < 12; ++i) if (mask >> i & 1) p.scaleSteps[size_t(p.scaleSize++)] = int8_t(i); if (!p.scaleSize) { p.scaleSize = 1; p.scaleSteps[0] = 0; } }
  { std::lock_guard<std::mutex> lock(m.pendingMutex); m.pending = p; m.fresh = true; }
  // A sample is freed once the audio has taken a later patch and had a moment to fade it out.
  const auto adopted = m.adopted.load(std::memory_order_acquire);
  while (!m.retired.empty() && m.retired.front().serial <= adopted && now - m.retired.front().at > std::chrono::seconds(1)) m.retired.pop_front();
}

void GranolaAudio::audition(std::shared_ptr<const GranolaSample> s) {
  if (!impl) return;
  auto &m = *impl;
  if (m.auditionHeld) m.retired.push_back({m.auditionHeld, std::chrono::steady_clock::now(), m.submitted + 1});
  m.auditionHeld = s;
  { std::lock_guard<std::mutex> lock(m.auditionMutex); m.auditionNext = s.get(); m.auditionFresh = true; }
  auditionOn.store(bool(s), std::memory_order_relaxed);
}

void GranolaAudio::report(GranolaState &st) {
  auto &m = *impl;
  std::lock_guard<std::mutex> lock(m.reportMutex);
  st.ballsy = m.report.ballsy;st.fugitive = m.report.fugitive;st.bricks = m.report.bricks;st.lil = m.report.lil;st.wsl = m.report.wsl;st.hol = m.report.hol;st.atom = m.report.atom;st.chw = m.report.chw;st.tst = m.report.tst;st.crc = m.report.crc;st.gdn = m.report.gdn;st.audView = m.report.aud;st.lyrView = m.report.lyr;st.knoView = m.report.kno;st.lunView = m.report.lun;st.thrView = m.report.thr;
  // KNOSSOS: what CORRUPT (and the patched BIT FLIPs) made of the sequencers comes back into the track, so a snapshot or
  // a session holds them as they play (no edit: the voice has them already)
  for (int k = 0; k < GranolaTracks; ++k) if (st.track[size_t(k)].knossos) knossosFold(st.track[size_t(k)].kno, st.knoView[size_t(k)]);
  st.humView = m.report.hum;
  st.head = m.report.head; st.live = m.report.live; st.lfoNow = m.report.lfo; st.grains = m.report.grains; st.mangle = m.report.mangle; st.meter = m.report.meter;
  if (m.report.audition < 0 && auditionOn.load() && m.auditionHeld) auditionOn.store(false);
}

namespace {
// Denormals in the strings' and filters' tails cost hundreds of cycles each on the A53: flush them.
struct FlushDenormals {
#if defined(__aarch64__)
  uint64_t previous = 0;
  FlushDenormals() { asm volatile("mrs %0, fpcr" : "=r"(previous)); uint64_t v = previous | (uint64_t(1) << 24); asm volatile("msr fpcr, %0" ::"r"(v)); }
  ~FlushDenormals() { asm volatile("msr fpcr, %0" ::"r"(previous)); }
#endif
};
} // namespace
void GranolaAudio::tracks(float (*lanes)[512], int frames) { FlushDenormals ftz; impl->lanes(lanes, frames); impl->keepStems(lanes, frames); }
void GranolaAudio::hold(uint32_t mask) { impl->hostHeld = mask; }
void GranolaAudio::trim(const float *gain) { for (int k = 0; k < GranolaTracks; ++k) impl->hostGain[size_t(k)] = gain[k]; }
void GranolaAudio::sendLevels(float *delay, float *reverb) { for (int k = 0; k < GranolaTracks; ++k) { delay[k] = impl->t[size_t(k)].sendD; reverb[k] = impl->t[size_t(k)].sendR; } }
void GranolaAudio::sends(float *delay, float *reverb, int frames) {
  for (int i = 0; i < std::min(frames, 256) * 2; ++i) { delay[i] += impl->delayBus[i]; reverb[i] += impl->reverbBus[i]; }
}
void GranolaAudio::setRecorder(StudioRecorder *r) { recorder = r;if (impl) impl->recorder.store(r, std::memory_order_release); }
void GranolaAudio::setLifeblood(FxAudio *network) { if (impl) impl->network.store(network, std::memory_order_release); }

bool GranolaAudio::render(float *out, int frames, float *chans) {
  FlushDenormals ftz;
  auto &m = *impl;
  m.hostHeld = 0;m.hostGain.fill(1.f);
  float lanes[GranolaTracks][512];
  const uint16_t present = speakerPresent();
  const bool spreads = chans && SpeakerTracks::spreads(m.patch.out.data(), GranolaTracks, present);
  for (int at = 0; at < frames; at += 256) {
    int n = std::min(256, frames - at);
    float *o = out + at * 2;
    // LIFEBLOOD on: the network renders the tracks (it calls tracks(), which also fills the sends).
    // For SPEAKERS it also splits its OUT into six lanes (lane k: track k where it passes straight).
    bool laned = true;float laneGain = .7f;   // (the tracks' gain in the mix; LIFEBLOOD's mix is taken as it comes, so its lanes are)
    if (auto *net = m.network.load(std::memory_order_acquire)) {
      laneGain = 1;
      if (!spreads) net->render(o, n);
      else if (!net->render(o, n, lanes)) { for (auto &l : lanes) std::fill(l, l + n * 2, 0.f); laned = false; }
    } else {
      m.lanes(lanes, n);
      m.keepStems(lanes, n);
      for (int f = 0; f < n * 2; ++f) {
        float x = 0;
        for (int k = 0; k < GranolaTracks; ++k) x += lanes[k][f];
        o[f] = x * .7f;
      }
    }
    // The COMPRESSOR, as in the TRACKER: on the dry mix, before the DELAY and REVERB returns, so
    // their tails stay natural (compressor.hpp).
    const auto &x = m.patch.fx;
    const McUnits units(x.comp(), x.compOn, float(GranolaRate));
    for (int f = 0; f < n; ++f) {
      const float gain = m.compressor.gain(std::max(std::fabs(o[f * 2]), std::fabs(o[f * 2 + 1])), units);
      o[f * 2] *= gain; o[f * 2 + 1] *= gain;
      m.compGain[f] = gain;
    }
    // The master DELAY and REVERB returns, after LIFEBLOOD: the tracks' sends at the same .7 as the mix.
    // The shared delay bus returns at .65 for the TRACKER's mix; under a dense cloud its echoes
    // vanished, so GRANOLA lifts the return: at a full send the echo is as loud as the dry track.
    float dRet[512], rRet[512];
    const float dLevel = m.patch.fx.delayLevel * .01f * 2.4f, rLevel = m.patch.fx.reverbLevel * .01f;
    for (int f = 0; f < n; ++f) {
      float dl = 0, dr = 0, rl = 0, rr = 0;
      m.buses.delay(m.delayBus[f * 2] * .7f, m.delayBus[f * 2 + 1] * .7f, dl, dr);
      m.buses.reverb(m.reverbBus[f * 2] * .7f, m.reverbBus[f * 2 + 1] * .7f, rl, rr);
      o[f * 2] += dl * dLevel + rl * rLevel; o[f * 2 + 1] += dr * dLevel + rr * rLevel;
      dRet[f * 2] = dl * dLevel; dRet[f * 2 + 1] = dr * dLevel; rRet[f * 2] = rl * rLevel; rRet[f * 2 + 1] = rr * rLevel;
    }
    // The limiter: peaks above -1 dBFS pull the gain down at once, it recovers over ~200 ms.
    for (int f = 0; f < n; ++f) {
      float peak = std::max(std::fabs(o[f * 2]), std::fabs(o[f * 2 + 1]));
      float need = peak * m.limitGain > .89f ? .89f / peak : 1.f;
      if (need < m.limitGain) m.limitGain = need; else m.limitGain += (1 - m.limitGain) * .00012f;
      for (int c = 0; c < 2; ++c) { float y = o[f * 2 + c] * m.limitGain; o[f * 2 + c] = std::isfinite(y) ? std::clamp(y, -.98f, .98f) : 0.f; }
    }
    // The recorder: the mix as heard, the tracks' stems; a take runs while any track plays (its tail
    // after the last one stops is the recorder's, until the effects have rung out).
    if (auto *rec = m.recorder.load(std::memory_order_acquire)) {
      bool running = false;
      for (const auto &tr : m.patch.track) running |= tr.playing;
      const float *stems[StudioStemSlots]{};
      if (rec->armed()) for (int k = 0; k < GranolaTracks; ++k) if (m.patch.track[size_t(k)].sample || m.patch.track[size_t(k)].lilliput || m.patch.track[size_t(k)].weasel || m.patch.track[size_t(k)].holos || m.patch.track[size_t(k)].atom || m.patch.track[size_t(k)].chown || m.patch.track[size_t(k)].testy || m.patch.track[size_t(k)].circuits || m.patch.track[size_t(k)].garden || m.patch.track[size_t(k)].audrey || m.patch.track[size_t(k)].lyra || m.patch.track[size_t(k)].humus || m.patch.track[size_t(k)].knossos || m.patch.track[size_t(k)].luna || m.patch.track[size_t(k)].thrifty) stems[k] = m.stem[k];   // (tracks with a sample, a synth, LILLIPUT or WEASEL)
      rec->block(o, n, stems, running);
    }
    // SPEAKERS: each track on its OUT with its share of the DELAY and REVERB (speakers.hpp), the COMPRESSOR's
    // gain sample by sample, each channel limited.
    if (spreads) {
      const float *ln[GranolaTracks];float dSent[GranolaTracks], rSent[GranolaTracks];
      for (int k = 0; k < GranolaTracks; ++k) { ln[k] = lanes[k];dSent[k] = m.t[size_t(k)].dAmount;rSent[k] = m.t[size_t(k)].rAmount; }
      SpeakerTracks::Block b;
      b.frames = n;b.tracks = GranolaTracks;b.lane = ln;b.gain = laneGain;b.dry = m.compGain;b.delay = laned ? dRet : nullptr;b.reverb = laned ? rRet : nullptr;
      b.delaySent = dSent;b.reverbSent = rSent;b.out = m.patch.out.data();b.delayTail = granolaDelayTail(x);b.reverbTail = granolaReverbTail(x);
      m.spread.mix(b, chans + at * SpeakerChannels, present);
      if (!laned) for (int f = 0; f < n; ++f) { chans[(at + f) * SpeakerChannels] += o[f * 2];chans[(at + f) * SpeakerChannels + 1] += o[f * 2 + 1]; }   // (a network giving no lanes: its mix on 1-2)
    }
  }
  return spreads;
}

// ---------------------------------------------------------------- files
std::shared_ptr<GranolaSample> granolaFromFrames(const std::vector<float> &stereo, int rate, const std::string &name) {
  auto s = std::make_shared<GranolaSample>();
  s->name = name;
  std::vector<float> at44 = resample(stereo, rate);
  const size_t maxFrames = size_t(GranolaMaxSeconds * GranolaRate);
  if (at44.size() / 2 > maxFrames) at44.resize(maxFrames * 2);
  // Normalise quiet files to -1 dBFS peak (a grain cloud of a faint recording is a whisper).
  float peak = 0;
  for (float v : at44) peak = std::max(peak, std::fabs(v));
  if (peak > 1e-5f && peak < .89f) for (auto &v : at44) v *= .89f / peak;
  s->frames = int(at44.size() / 2);
  s->peaks.assign(GranolaPeaks, 0.f);
  for (int i = 0; i < s->frames; ++i) {
    int col = int(int64_t(i) * GranolaPeaks / std::max(1, s->frames));
    s->peaks[size_t(col)] = std::max(s->peaks[size_t(col)], std::max(std::fabs(at44[size_t(i) * 2]), std::fabs(at44[size_t(i) * 2 + 1])));
  }
  s->level[0] = quantize(at44);
  auto half = halve(at44);
  s->level[1] = quantize(half);
  s->level[2] = quantize(halve(half));
  return s;
}

std::shared_ptr<GranolaSample> granolaLoad(const std::string &path, std::string &error) {
  FILE *f = std::fopen(path.c_str(), "rb");
  if (!f) { error = "CANNOT OPEN THE FILE"; return nullptr; }
  std::vector<uint8_t> bytes;
  std::fseek(f, 0, SEEK_END);
  long size = std::ftell(f);
  std::fseek(f, 0, SEEK_SET);
  // Never more than the 40 seconds kept, at the most data-heavy format (8 ch, 64-bit, 192 kHz).
  size = std::min(size, long(64) << 20);
  bytes.resize(size_t(std::max(0L, size)));
  size_t got = std::fread(bytes.data(), 1, bytes.size(), f);
  std::fclose(f);
  bytes.resize(got);
  if (bytes.size() < 12 || std::memcmp(bytes.data(), "RIFF", 4) || std::memcmp(bytes.data() + 8, "WAVE", 4)) { error = "NOT A WAV FILE"; return nullptr; }
  int format = 0, channels = 0, rate = 0, bits = 0;
  size_t at = 12, dataAt = 0, dataSize = 0;
  while (at + 8 <= bytes.size()) {
    uint32_t len = le32(bytes.data() + at + 4);
    const uint8_t *body = bytes.data() + at + 8;
    if (!std::memcmp(bytes.data() + at, "fmt ", 4) && len >= 16 && at + 8 + 16 <= bytes.size()) {
      format = le16(body); channels = le16(body + 2); rate = int(le32(body + 4)); bits = le16(body + 14);
      if (format == 0xfffe && len >= 26 && at + 8 + 26 <= bytes.size()) format = le16(body + 24);
    } else if (!std::memcmp(bytes.data() + at, "data", 4)) {
      dataAt = at + 8;
      dataSize = std::min<size_t>(len == 0 || len == 0xffffffffu ? bytes.size() - dataAt : len, bytes.size() - dataAt);
      break;
    }
    at += 8 + len + (len & 1);
  }
  if (!dataAt || channels <= 0 || rate < 4000 || rate > 384000) { error = "UNREADABLE WAV FILE"; return nullptr; }
  const bool isFloat = format == 3 && (bits == 32 || bits == 64), isPcm = format == 1 && (bits == 8 || bits == 16 || bits == 24 || bits == 32);
  if (!isFloat && !isPcm) { error = "UNSUPPORTED WAV FORMAT"; return nullptr; }
  const int width = bits / 8;
  size_t frames = dataSize / size_t(width * channels);
  frames = std::min(frames, size_t(GranolaMaxSeconds * rate) + 64);
  if (frames < 64) { error = "THE FILE IS EMPTY"; return nullptr; }
  std::vector<float> stereo(frames * 2);
  auto value = [&](const uint8_t *q) -> float {
    if (isFloat) { if (bits == 32) { float v; std::memcpy(&v, q, 4); return v; } double v; std::memcpy(&v, q, 8); return float(v); }
    switch (bits) {
    case 8: return (float(q[0]) - 128) / 128.f;
    case 16: return float(int16_t(le16(q))) / 32768.f;
    case 24: return float(int32_t(uint32_t(q[0]) << 8 | uint32_t(q[1]) << 16 | uint32_t(q[2]) << 24) >> 8) / 8388608.f;
    default: return float(int32_t(le32(q))) / 2147483648.f;
    }
  };
  for (size_t i = 0; i < frames; ++i) {
    const uint8_t *q = bytes.data() + dataAt + i * size_t(width * channels);
    float l = value(q), r = channels > 1 ? value(q + width) : l;
    stereo[i * 2] = std::isfinite(l) ? l : 0; stereo[i * 2 + 1] = std::isfinite(r) ? r : 0;
  }
  auto name = path.substr(path.find_last_of('/') + 1);
  if (name.size() > 4 && (name.substr(name.size() - 4) == ".wav" || name.substr(name.size() - 4) == ".WAV")) name.resize(name.size() - 4);
  auto s = granolaFromFrames(stereo, rate, name);
  s->path = path;
  return s;
}
} // namespace amalthea
