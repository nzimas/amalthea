// STUDIO profiler (phase 3): measurements against signals with known answers.
#include "core.hpp"
#include "studio.hpp"
#include "studio_profile.hpp"
#include "studio_recorder.hpp"
#include "ui.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <functional>
#include <random>
#include <unistd.h>
#include <vector>
using namespace amalthea;
namespace fs = std::filesystem;
static void check(bool b, const char *m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m); exit(1); } }
static void near(double v, double want, double tol, const char *m) { if (std::abs(v - want) > tol) { fprintf(stderr, "FAIL: %s (got %.3f, want %.3f +- %.3f)\n", m, v, want, tol); exit(1); } }
static std::string dir;
// Writes a STUDIO take (32-bit float stereo) from a generator of (frame) -> (l, r).
static std::string take(const char *name, double seconds, const std::function<void(uint64_t, float &, float &)> &gen) {
  auto path = dir + "/" + name + ".wav"; uint64_t n = uint64_t(seconds * 44100);
  FILE *f = fopen(path.c_str(), "wb"); uint8_t h[StudioWavHeader]; studioWavHeader(h, n); fwrite(h, 1, sizeof h, f);
  std::vector<float> buf; buf.reserve(8192);
  for (uint64_t i = 0; i < n; i++) { float l, r; gen(i, l, r); buf.push_back(l); buf.push_back(r); if (buf.size() >= 8192) { fwrite(buf.data(), 4, buf.size(), f); buf.clear(); } }
  fwrite(buf.data(), 4, buf.size(), f); fclose(f); return path;
}
static StudioProfile profile(const std::string &path) {
  StudioProfile p; std::string err; std::atomic<float> progress{0};
  check(analyseTake(path, p, &progress, nullptr, err), err.c_str());
  check(progress.load() == 1.f, "progress reaches 100%");
  return p;
}
static bool has(const StudioProfile &p, const char *label) { for (auto &f : p.findings) if (f.label == label) return true; return false; }
int main() {
  dir = (fs::temp_directory_path() / ("amalthea-profile-test-" + std::to_string(::getpid()))).string();
  fs::remove_all(dir); fs::create_directories(dir);
  const double tau = 2 * M_PI;
  // BS.1770: a 997 Hz sine of amplitude A on both channels reads 20 log10(A) LUFS.
  {
    auto p = profile(take("sine", 10, [&](uint64_t i, float &l, float &r) { l = r = float(0.1 * std::sin(tau * 997 * double(i) / 44100)); }));
    near(p.integrated, -20.0, 0.1, "997 Hz at -20 dBFS on both channels: -20.0 LUFS");
    near(p.samplePeak, -20.0, 0.05, "sample peak");
    near(p.truePeak, -20.0, 0.15, "true peak of a low tone equals its sample peak");
    near(p.shortTermMax, -20.0, 0.1, "short-term maximum");
    near(p.lra, 0.0, 0.2, "a steady tone has no loudness range");
    check(!p.lraValid, "LRA needs a minute");
    near(p.correlation, 1, 0.001, "identical channels correlate fully");
    check(p.sideToMid <= -59, "and have no side");
    near(p.crest, 3.01, 0.05, "a sine's crest factor is 3 dB");
    check(p.clipRuns == 0 && std::abs(p.dcLeft) < 1e-4f, "clean");
    check(p.findings.back().label == "LOUDNESS" || has(p, "LOUDNESS"), "the loudness finding is always there");
  }
  // True peak: fs/4 at 45 degrees: samples at +-0.707 A, the waveform reaches A between them.
  {
    auto p = profile(take("isp", 5, [&](uint64_t i, float &l, float &r) { l = r = float(0.9 * std::sin(tau * double(i) / 4 + M_PI / 4)); }));
    near(p.samplePeak, 20 * std::log10(0.9 * std::sqrt(0.5)), 0.05, "inter-sample: the samples sit 3 dB low");
    near(p.truePeak, 20 * std::log10(0.9), 0.6, "the 4x interpolator finds the true peak");
  }
  // Spectral tilt: white noise rises 3 dB per octave of band power (slope exponent 0); brown falls 3 dB (slope -1).
  {
    std::mt19937 rng(7); std::normal_distribution<float> g(0, 0.1f);
    auto w = profile(take("white", 20, [&](uint64_t, float &l, float &r) { l = g(rng); r = g(rng); }));
    near(w.tilt, 3.01, 0.4, "white noise: +3 dB/oct");
    near(w.slope, 0, 0.08, "white noise: slope exponent 0");
    near(w.correlation, 0, 0.05, "independent channels do not correlate");
    near(w.sideToMid, 0, 0.3, "and have as much side as mid");
    check(has(w, "LOW END NOT MONO-SAFE"), "uncorrelated bass is reported");
    near(w.centroid, 10000, 600, "white noise: centroid mid-band");
    check(w.bandLimit == 0, "full range");
    float lb = 0, rb = 0;
    auto b = profile(take("brown", 20, [&](uint64_t, float &l, float &r) { float n = g(rng); lb = lb * 0.999f + n * 0.05f; rb = lb; l = lb; r = rb; }));
    near(b.tilt, -3.0, 0.6, "brown noise: -3 dB/oct over 100 Hz .. 10 kHz");
    check(b.correlation > 0.999f && !has(b, "LOW END NOT MONO-SAFE"), "mono brown noise is mono-safe");
    check(b.share[0] > w.share[0] + 20, "brown noise carries far more sub than white");
  }
  // A band-limited take: white noise through a steep low-pass at 8 kHz.
  {
    std::mt19937 rng(9); std::normal_distribution<float> g(0, 0.1f);
    float s[8]{};
    auto p = profile(take("dull", 12, [&](uint64_t, float &l, float &r) {
      float x = g(rng); double c = std::exp(-tau * 7000 / 44100);
      for (int k = 0; k < 8; k++) { s[k] = float((1 - c) * x + c * s[k]); x = s[k]; }
      l = r = x; }));
    check(p.bandLimit > 0 || has(p, "LACKS AIR"), "a missing top octave is reported");
  }
  // Rhythm: a click every 0.5 s (120 BPM).
  {
    std::mt19937 rng(3); std::uniform_real_distribution<float> u(-1, 1);
    auto p = profile(take("clicks", 30, [&](uint64_t i, float &l, float &r) {
      uint64_t at = i % 22050; float env = at < 1500 ? std::exp(-float(at) / 200.f) : 0.f; l = r = 0.5f * env * u(rng) + 0.0005f * u(rng); }));
    near(p.tempo, 120, 3, "120 BPM clicks");
    near(p.onsets, 2, 0.4, "two onsets a second");
    // Accents on every other beat pull a naive estimator down to half time.
    auto q = profile(take("accents", 30, [&](uint64_t i, float &l, float &r) {
      uint64_t at = i % 22050; float env = at < 1500 ? std::exp(-float(at) / 200.f) : 0.f; float g = (i / 22050) % 2 ? 0.35f : 1.f;
      l = r = 0.5f * g * env * u(rng) + 0.0005f * u(rng); }));
    near(q.tempo, 120, 3, "accented 120 BPM is still 120, not 60");
    auto n = profile(take("drone", 12, [&](uint64_t i, float &l, float &r) { l = r = 0.2f * float(std::sin(tau * 55 * double(i) / 44100)); }));
    check(n.tempo == 0, "a drone has no tempo");
  }
  // Hygiene: clipping, DC, silence at the start.
  {
    auto p = profile(take("dirty", 12, [&](uint64_t i, float &l, float &r) {
      double t = double(i) / 44100; float v = t < 2 ? 0.f : float(1.4 * std::sin(tau * 110 * t));
      l = r = std::clamp(v, -1.f, 1.f) * (t < 2 ? 0.f : 1.f) + (t < 2 ? 0.f : 0.02f); }));
    check(p.clipRuns > 100 && has(p, "CLIPPING"), "clipping is counted and reported first");
    check(p.findings.front().severity == 3, "problems lead the findings");
    check(has(p, "DC OFFSET"), "DC offset");
    near(p.silenceStart, 2, 0.05, "two seconds of silence at the start");
    check(has(p, "SILENCE AT START"), "and reported");
  }
  // Families: weights sum to one; profile.txt round-trips; refusals.
  {
    std::mt19937 rng(5); std::normal_distribution<float> g(0, 0.1f); float lb = 0;
    auto p = profile(take("mix", 15, [&](uint64_t, float &l, float &r) { float n = g(rng); lb = lb * 0.995f + n * 0.1f; l = lb + g(rng) * 0.3f; r = lb + g(rng) * 0.3f; }));
    float sum = 0; for (float w : p.family) { check(w >= 0 && w <= 1, "a weight is a share"); sum += w; }
    near(sum, 1, 1e-4, "family weights sum to one");
    check(p.targetLoudness <= -10 && p.targetLoudness >= -16 && p.plrFloor >= 8 && p.plrFloor <= 12, "targets stay out of the loudness war");
    StudioProfile back; check(parseProfile(profileText(p), back), "profile.txt reads back");
    check(std::abs(back.integrated - p.integrated) < 0.01f && back.findings.size() == p.findings.size() && back.findings[0].label == p.findings[0].label && std::abs(back.deviation[12] - p.deviation[12]) < 0.01f, "every field survives");
    check(!parseProfile("nonsense", back), "a damaged profile is refused");
    StudioProfile q; std::string err;
    check(!analyseTake(take("short", 1, [](uint64_t, float &l, float &r) { l = r = 0.1f; }), q, nullptr, nullptr, err) && err.find("SHORT") != std::string::npos, "under 3 s is refused");
    check(!analyseTake(take("silent", 5, [](uint64_t, float &l, float &r) { l = r = 0; }), q, nullptr, nullptr, err) && err == "THE TAKE IS SILENT", "silence is refused");
    std::atomic<bool> stop{true};
    check(!analyseTake(dir + "/white.wav", q, nullptr, &stop, err) && err == "CANCELLED", "a profile can be cancelled");
    // Screens.
    for (int tab = 0; tab < 3; tab++) for (int state = 0; state < 3; state++) {
      Editor e; e.studio = std::make_shared<StudioState>(); auto &s = *e.studio; e.page = Page::StudioProfile; s.cardReady = true;
      s.profileTab = tab; s.profileTake = "TAKE-001"; s.profile = p; s.profileReady = state == 2; s.profiling = state == 1; s.profileProgress = .4f;
      Canvas c(1024, 768); drawUI(c, e, AudioStats{});
      if (const char *d = getenv("STUDIO_SCREENSHOTS")) writePPM(c, std::string(d) + "/profile-" + std::to_string(tab) + std::to_string(state) + ".ppm");
    }
    // Controls: Enter on a take opens its profile; tabs; Enter measures again; A goes back.
    Editor e; e.page = Page::StudioTakes; e.studio = std::make_shared<StudioState>(); e.studio->takes.resize(1);
    e.action(Action::Enter); check(e.page == Page::StudioProfile && e.studio->request == StudioState::Profile, "Enter: PROFILE");
    e.studio->request = 0;
    e.action(Action::Enter); check(e.studio->request == StudioState::Reprofile, "Enter measures again");
    e.action(Action::Cancel); check(e.page == Page::StudioTakes, "A: back to the takes");
  }
  fs::remove_all(dir);
  printf("studio profile tests passed\n");
  return 0;
}
