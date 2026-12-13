// TESTY against the plug-in it recreates, on the Mac: both play the same setting on the same input. Needs the plug-in
// installed; nothing of it is in this repository. Presets come as a text file, a line each: name, then the 22 controls in
// TestyValue order, then B's source (1: the generator). Not part of the firmware's build:
//   clang++ -std=c++17 -O2 -Isrc tools/testy_check.cpp src/testy.cpp src/testy_dsp.cpp -framework AudioToolbox
//     -framework CoreFoundation -o testy_check && ./testy_check presets.txt
// A second argument, quick: the random settings once, not averaged; a third: TESTY's OVERSAMPLE capped at that choice.
// --levels: every recipe's RMS and peak, and the CPU it takes.
#include "testy.hpp"
#include <AudioToolbox/AudioToolbox.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <complex>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <vector>
using namespace amalthea;
static constexpr int Rate = 44100, Block = 64, Seconds = 8, Frames = Rate * Seconds / Block * Block;
static const AudioUnitParameterID ids[TestyValues] = {622445277, 1445582840, 47484375, 47484376, 77372, 225838369, 1382435514, 1584418011,
  698560588, 698275574, 1942242281, 698464238, 174265992, 165442327, 976858070, 1642519067, 1890957115, 440413938, 1840741797, 1501559702, 532584987, 587793248};
static std::vector<float> inA, inB;
static void inputs() {   // A: a plucked line over a low saw; B: noise bursts. Music-like, full of edges
  inA.resize(size_t(Frames) * 2);inB = inA;uint32_t r = 1;double p = 0, q = 0;
  for (int i = 0; i < Frames; ++i) {
    const int step = i / 5512;const double t = (i % 5512) / double(Rate), hz = 110 * std::exp2(double((step * 5) % 12) / 12);
    p += hz / Rate;q += 55.0 / Rate;
    const float l = float(std::sin(6.2831853 * p) * std::exp(-t * 9) * .5 + (2 * (q - std::floor(q)) - 1) * .15);
    r = r * 1664525u + 1013904223u;const float n = float(int32_t(r)) / 2147483648.f * float(std::exp(-((i % 11025) / double(Rate)) * 14)) * .6f;
    inA[size_t(i) * 2] = l;inA[size_t(i) * 2 + 1] = l * .8f;inB[size_t(i) * 2] = n;inB[size_t(i) * 2 + 1] = n * .9f;
  }
}
static OSStatus feed(void *, AudioUnitRenderActionFlags *, const AudioTimeStamp *at, UInt32 bus, UInt32 n, AudioBufferList *b) {
  const auto &src = bus ? inB : inA;
  for (UInt32 c = 0; c < b->mNumberBuffers; ++c) for (UInt32 i = 0; i < n; ++i) static_cast<float *>(b->mBuffers[c].mData)[i] = src[size_t(at->mSampleTime + i) * 2 + c];
  return noErr;
}
static void must(OSStatus s, const char *what) { if (s) { std::fprintf(stderr, "%s: %d\n", what, int(s));std::exit(1); } }
static std::vector<float> plugin(const TestyPatch &p, bool own) {
  AudioComponentDescription d{'aufx', 'ArgH', 'AdTg', 0, 0};auto comp = AudioComponentFindNext(nullptr, &d);
  if (!comp) { std::fputs("the plug-in is not installed\n", stderr);std::exit(1); }
  AudioUnit u;must(AudioComponentInstanceNew(comp, &u), "instance");
  AudioStreamBasicDescription f{};f.mSampleRate = Rate;f.mFormatID = kAudioFormatLinearPCM;f.mFormatFlags = kAudioFormatFlagsNativeFloatPacked | kAudioFormatFlagIsNonInterleaved;
  f.mBytesPerPacket = f.mBytesPerFrame = 4;f.mFramesPerPacket = 1;f.mChannelsPerFrame = 2;f.mBitsPerChannel = 32;
  AURenderCallbackStruct cb{feed, nullptr};
  must(AudioUnitSetProperty(u, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Output, 0, &f, sizeof f), "format");
  for (UInt32 bus = 0; bus < 2; ++bus) {
    must(AudioUnitSetProperty(u, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Input, bus, &f, sizeof f), "format");
    must(AudioUnitSetProperty(u, kAudioUnitProperty_SetRenderCallback, kAudioUnitScope_Input, bus, &cb, sizeof cb), "input");
  }
  for (int k = 0; k < TestyValues; ++k) AudioUnitSetParameter(u, ids[k], kAudioUnitScope_Global, 0, p.v[size_t(k)], 0);
  AudioUnitSetParameter(u, 1204719515, kAudioUnitScope_Global, 0, own, 0);
  must(AudioUnitInitialize(u), "initialize");
  std::vector<float> out(size_t(Frames) * 2);float ch[2][Block];
  struct { UInt32 n;AudioBuffer b[2]; } list{2, {{1, sizeof ch[0], ch[0]}, {1, sizeof ch[1], ch[1]}}};
  AudioTimeStamp at{};at.mFlags = kAudioTimeStampSampleTimeValid;
  for (int i = 0; i < Frames; i += Block) {
    AudioUnitRenderActionFlags flags = 0;at.mSampleTime = i;
    for (int c = 0; c < 2; ++c) { list.b[c].mData = ch[c];list.b[c].mDataByteSize = sizeof ch[c]; }
    must(AudioUnitRender(u, &flags, &at, 0, Block, reinterpret_cast<AudioBufferList *>(&list)), "render");
    for (int k = 0; k < Block; ++k) for (int c = 0; c < 2; ++c) out[size_t(i + k) * 2 + c] = static_cast<float *>(list.b[c].mData)[k];
  }
  AudioUnitUninitialize(u);AudioComponentInstanceDispose(u);
  return out;
}
static std::vector<float> ours(const TestyPatch &p, bool own, const float *a, const float *b, uint32_t seed, int block = Block) {
  TestyVoice v;v.reset(seed, Rate);std::vector<float> out(size_t(Frames) * 2);
  for (int i = 0; i < Frames; i += block) {
    TestyCtx c;c.sidechain = !own;c.a = a ? a + size_t(i) * 2 : nullptr;c.b = own || !b ? nullptr : b + size_t(i) * 2;
    v.render(p, c, out.data() + size_t(i) * 2, std::min(block, Frames - i));
  }
  return out;
}
static double rms(const std::vector<float> &x) { double s = 0;for (size_t i = Rate; i < x.size(); ++i) s += double(x[i]) * x[i];return std::sqrt(s / double(x.size() - Rate)); }
// The mean difference of the two spectra in third-octave bands, in dB, over the bands within 50 dB of the loudest.
static void fft(std::vector<std::complex<double>> &a) {
  const size_t n = a.size();for (size_t i = 1, j = 0; i < n; ++i) { size_t b = n >> 1;for (; j & b; b >>= 1) j ^= b;j ^= b;if (i < j) std::swap(a[i], a[j]); }
  for (size_t l = 2; l <= n; l <<= 1) { const auto w = std::polar(1., -2 * M_PI / double(l));for (size_t i = 0; i < n; i += l) { std::complex<double> z = 1;for (size_t k = 0; k < l / 2; ++k, z *= w) { const auto u = a[i + k], v = a[i + k + l / 2] * z;a[i + k] = u + v;a[i + k + l / 2] = u - v; } } }
}
static std::vector<double> bands(const std::vector<float> &x) {
  std::vector<double> e(30);const size_t N = 8192;
  for (size_t at = Rate / 2; at + N < x.size() / 2; at += N / 2) {
    std::vector<std::complex<double>> z(N);for (size_t i = 0; i < N; ++i) z[i] = x[(at + i) * 2] * (.5 - .5 * std::cos(2 * M_PI * double(i) / N));
    fft(z);for (size_t i = 3; i < N / 2; ++i) { const int b = int(std::floor(3 * std::log2(double(i) * Rate / N / 20)));if (b >= 0 && b < 30) e[size_t(b)] += std::norm(z[i]); }
  }
  return e;
}
static double apart(const std::vector<double> &a, const std::vector<double> &b) {
 const double top = *std::max_element(a.begin(), a.end());double s = 0;int n = 0;
  for (size_t i = 0; i < a.size(); ++i) if (a[i] > top * 1e-5) { s += std::fabs(10 * std::log10((b[i] + top * 1e-9) / a[i]));++n; }
  return n ? s / n : 0;
}
static double colour(const std::vector<float> &x, const std::vector<float> &y) { return apart(bands(x), bands(y)); }
int main(int argc, char **argv) {
  testyWarm();inputs();
  if (argc > 1 && !std::strcmp(argv[1], "--levels")) {
    // a line a recipe: its number, whether it plays by itself, the loudest of its RMS (alone, fed, as a duet), the peak.
    // With a third argument, words instead, and the CPU.
    for (int k = 0; k < testyRecipes(); ++k) {
      TestyPatch p;testyRecipe(p, k);const auto t = std::chrono::steady_clock::now();
      const auto fed = ours(p, !testyDuet(k), inA.data(), inB.data(), 1, 256);const double cpu = std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count() / Seconds;
      const auto own = ours(p, true, nullptr, nullptr, 1, 256);float peak = 0;
      const double o = rms(own), w = std::max(o, rms(fed));
      for (const auto *x : {&own, &fed}) for (size_t i = Rate; i < x->size(); ++i) peak = std::max(peak, std::fabs((*x)[i]));
      const bool alone = o > .02 && o > .12 * w;
      if (argc > 2) std::printf("%2d %-30s alone %d %.4f  fed %.4f  peak %.2f  out %.2f  cpu %.2f%%\n", k, testyRecipeName(k).c_str(), alone, o, rms(fed), peak, testyGain(p.v[TvOutput]), cpu * 100);
      else std::printf("%d\t%d\t%.6f\t%.6f\n", k, alone, w, peak);
    }
    return 0;
  }
  if (argc < 2) return 2;
  std::ifstream in(argv[1]);std::string line;int n = 0, off = 0;
  std::printf("%-34s %8s %8s %7s %7s %8s | %7s %7s %7s\n", "setting", "plug-in", "testy", "lvl dB", "colour", "null dB", "self lv", "self co", "self nl");
  while (std::getline(in, line)) {
    const auto bar = line.find('|');std::istringstream l(line.substr(bar + 1));TestyPatch p;for (auto &v : p.v) l >> v;bool own;l >> own;
    TestyPatch q = p;if (argc > 3) q.v[TvOversample] = std::min(q.v[TvOversample], float(std::atoi(argv[3])));
    const auto x = plugin(p, own), again = plugin(p, own), y = ours(q, own, inA.data(), inB.data(), 7);
    auto null = [&](const std::vector<float> &o) { double d = 0, s = 1e-20;for (size_t i = Rate; i < x.size(); ++i) { d += std::pow(double(x[i]) - o[i], 2);s += double(x[i]) * x[i]; } return 10 * std::log10(d / s + 1e-20); };
    if (null(again) > -12 && argc > 2 && !std::strcmp(argv[2], "quick")) { std::printf("%-34s random, not averaged (lvl %+.2f dB, colour %.2f)\n", line.substr(0, bar).c_str(), 20 * std::log10((rms(y) + 1e-9) / (rms(x) + 1e-9)), colour(x, y));continue; }
    if (null(again) > -12) {   // random by design (S&H, FUZZY): no two runs alike, so the mean of many, the plug-in's split in two halves
      constexpr int Runs = 16;std::vector<double> pa(30), pb(30), us(30);double ea = 0, eb = 0, eu = 0;
      for (int k = 0; k < Runs; ++k) {
        const auto one = plugin(p, own), two = plugin(p, own);
        auto add = [](std::vector<double> &to, double &e, const std::vector<float> &o, double w) { const auto f = bands(o);for (size_t i = 0; i < f.size(); ++i) to[i] += w * f[i];e += w * rms(o) * rms(o); };
        add(pa, ea, one, 1);add(pb, eb, two, 1);
        add(us, eu, ours(p, own, inA.data(), inB.data(), uint32_t(100 + 2 * k)), .5);add(us, eu, ours(p, own, inA.data(), inB.data(), uint32_t(101 + 2 * k)), .5);
      }
      std::vector<double> all(30);for (size_t i = 0; i < 30; ++i) all[i] = (pa[i] + pb[i]) / 2;
      const double lv = 10 * std::log10(eu / ((ea + eb) / 2)), co = apart(all, us), sl = 10 * std::log10(eb / ea), sc = apart(pa, pb);
      ++n;const bool bad = std::fabs(lv) > std::max(.5, 1.5 * std::fabs(sl)) || co > std::max(1., 1.5 * sc);off += bad;
      std::printf("%-34s %8.4f %8.4f %+7.2f %7.2f %8s | %+7.2f %7.2f %7s%s\n", line.substr(0, bar).c_str(), std::sqrt((ea + eb) / 2 / Runs), std::sqrt(eu / Runs), lv, co, "random", sl, sc, "x32", bad ? "  <--" : "");
      continue;
    }
    const double lv = 20 * std::log10((rms(y) + 1e-9) / (rms(x) + 1e-9)), co = colour(x, y);
    const double sl = 20 * std::log10((rms(again) + 1e-9) / (rms(x) + 1e-9)), sc = colour(x, again);   // the plug-in against itself
    ++n;const bool bad = std::fabs(lv) > std::max(.5, 1.5 * std::fabs(sl)) || co > std::max(1., 1.5 * sc);off += bad;
    std::printf("%-34s %8.4f %8.4f %+7.2f %7.2f %8.1f | %+7.2f %7.2f %7.1f%s\n", line.substr(0, bar).c_str(), rms(x), rms(y), lv, co, null(y), sl, sc, null(again), bad ? "  <--" : "");
  }
  std::printf("%d settings, %d off\n", n, off);
}
