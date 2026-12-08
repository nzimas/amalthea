// SPDX-License-Identifier: GPL-3.0-or-later
// ARSONIST offline: a blank session's song drawn from a seed and rendered to a WAV, for listening checks.
//   arsonist_render [--seed N] [--style NAME] [--seconds S] [--packs DIR] [--solo T] [--kit 0|1|2] [--tuning E|Eb|D|C|B] [--engine T:NAME] [--granular T] out.wav
#include "arsonist_dsp.hpp"
#include "arsonist_gen.hpp"
#include <algorithm>
#include <chrono>
#include <thread>
#ifdef __linux__
#include <pthread.h>
#include <sched.h>
#endif
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
using namespace amalthea;

static bool writeWav(const char *path, const std::vector<float> &s) {
  FILE *f = std::fopen(path, "wb");
  if (!f) return false;
  uint32_t frames = uint32_t(s.size() / 2), bytes = frames * 4, rate = 44100, byteRate = rate * 4, fmt = 16, riff = 36 + bytes;
  uint16_t pcm = 1, ch = 2, align = 4, bits = 16;
  std::fwrite("RIFF", 1, 4, f);std::fwrite(&riff, 4, 1, f);std::fwrite("WAVEfmt ", 1, 8, f);std::fwrite(&fmt, 4, 1, f);
  std::fwrite(&pcm, 2, 1, f);std::fwrite(&ch, 2, 1, f);std::fwrite(&rate, 4, 1, f);std::fwrite(&byteRate, 4, 1, f);
  std::fwrite(&align, 2, 1, f);std::fwrite(&bits, 2, 1, f);std::fwrite("data", 1, 4, f);std::fwrite(&bytes, 4, 1, f);
  std::vector<int16_t> out(s.size());
  for (size_t i = 0; i < s.size(); ++i) out[i] = int16_t(std::lrint(std::fmax(-1.f, std::fmin(1.f, s[i])) * 32767.f));
  std::fwrite(out.data(), 2, out.size(), f);
  std::fclose(f);
  return true;
}


// --bench: what each amp and pedal costs (percent of one core in real time, 10 s of noise through it).
static void bench() {
  auto time = [](const RigPatch &p) {
    Rig r;r.set(p);
    std::vector<float> buf(32);uint32_t s = 1;
    auto t0 = std::chrono::steady_clock::now();
    for (int b = 0; b < 44100 * 10 / 32; ++b) {
      for (auto &v : buf) { s = s * 1664525u + 1013904223u; v = float(int32_t(s)) * 2e-10f; }
      r.process(buf.data(), buf.data(), 32);
    }
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() * 10.0;
  };
  RigPatch base;for (auto &pd : base.pedal) pd.kind = RpNone;
  base.amp = RaNone;base.cabMix = 0;std::printf("bare            %.2f%%\n", time(base));
  base.cabMix = 1;std::printf("cab only        %.2f%%\n", time(base));
  for (int t = 0; t < RigTubes; ++t) { RigPatch p = base; p.amp = RaTube; p.tube = uint8_t(t); std::printf("tube %2d %-10s %.2f%%\n", t, rigTubeName(t), time(p)); }
  { RigPatch p = base; p.amp = RaMetalAmp; std::printf("metal amp       %.2f%%\n", time(p)); }
  { RigPatch p = base; p.amp = RaMetalHead; std::printf("metal head      %.2f%%\n", time(p)); }
  for (int k = RpGate; k < RigPedalKinds; ++k) { RigPatch p = base; p.pedal[0].kind = uint8_t(k); p.pedal[0].on = true; std::printf("pedal %-9s %.2f%%\n", rigPedalName(k), time(p)); }
}

int main(int argc, char **argv) {
  uint32_t seed = 1;double seconds = 60;int style = -1, solo = -1, tuning = -1, parts = -1, kit = -1;bool rt = false, tail = false;double tailWait = 4;float master = -1;std::vector<std::pair<int, int>> engines;
  std::vector<int> granularTracks;
  int any = 0;
  std::string packs = arsonistPackDir(), out;
  for (int i = 1; i < argc; ++i) {
    std::string a = argv[i];
    auto next = [&]() -> const char * { return i + 1 < argc ? argv[++i] : ""; };
    if (a == "--bench") { bench(); return 0; }
    else if (a == "--seed") seed = uint32_t(std::strtoul(next(), nullptr, 10));
    else if (a == "--seconds") seconds = std::atof(next());
    else if (a == "--packs") packs = next();
    else if (a == "--solo") solo = std::atoi(next());
    else if (a == "--granular") granularTracks.push_back(std::atoi(next()) - 1);   // (1-based: that OBRADOR / HIVE played GRANULAR)
    else if (a == "--parts") parts = std::atoi(next());
    else if (a == "--kit") kit = std::atoi(next());
    else if (a == "--rt") rt = true;
    else if (a == "--tail") tail = true;
    else if (a == "--tailwait") tailWait = std::atof(next());
    else if (a == "--master") master = float(std::atof(next()));
    else if (a == "--tuning") { std::string t = next(); tuning = t == "Eb" ? AtEb : t == "D" ? AtD : t == "C" ? AtC : t == "B" ? AtB : AtE; }
    else if (a == "--engine") { std::string e = next();size_t c = e.find(':');if (c != std::string::npos) { int t = std::atoi(e.substr(0, c).c_str()) - 1;for (int k = 0; k < ArsonistEngines; ++k) if (e.substr(c + 1) == arsonistEngineName(k)) engines.push_back({t, k}); } }
    else if (a == "--any") any = std::atoi(next());   // (1: any style of the genre, 2: of any genre)
    else if (a == "--style") { std::string n = next(); for (int k = 0; k < ArsonistStyles; ++k) if (n == arsonistStyleName(k)) style = k; }
    else out = a;
  }
  if (out.empty()) { std::fprintf(stderr, "usage: arsonist_render [--seed N] [--style NAME] [--seconds S] [--packs DIR] [--solo T] out.wav\n"); return 2; }
  ArsonistState s;
  arsBlank(s, seed);
  if (style >= 0 || tuning >= 0 || any) { if (style >= 0) s.style = style; if (tuning >= 0) s.tuning = tuning; s.any = any; arsDrawSong(s, seed, true); }
  for (auto [t, e] : engines) if (t >= 0 && t < ArsonistTracks) { arsSetEngine(s, t, e, seed * 7 + uint32_t(t));for (int r = 0; r < ArsonistRiffs; ++r) if (s.riff[size_t(r)].drawn) arsDrawPart(s, r, t, seed * 31 + uint32_t(r)); }
  for (int t : granularTracks) if (t >= 0 && t < ArsonistTracks) { s.track[size_t(t)].granular = true; arsDrawGrains(s, t, seed * 13 + uint32_t(t)); }
  if (master >= 0) s.master = master;
  if (solo >= 0 && solo < ArsonistTracks) s.track[size_t(solo)].solo = true;
  if (kit >= 0) for (auto &t : s.track) t.kit = std::min(kit, ArsonistKits - 1);
  std::printf("style %s, tuning %s\n", arsStyleTitle(s).c_str(), arsonistTuningName(s.tuning));
  for (int t = 0; t < ArsonistTracks; ++t) std::printf("  track %d: %s%s%s%s%s%s\n", t + 1, arsonistEngineName(s.track[size_t(t)].engine), s.track[size_t(t)].engine == AeVap ? " " : "", s.track[size_t(t)].engine == AeVap ? arsVapRecipeName(s.track[size_t(t)].recipe) : "", s.track[size_t(t)].granular ? " GRANULAR" : "",
                                                       s.any ? " / " : "", s.any ? arsonistStyleName(arsTrackStyle(s, t)) : "");
  for (int k = 0; k < s.sections(); ++k) {
    const ArsSection &sec = s.song[size_t(k)];const ArsRiff &r = s.riff[size_t(sec.riff)];
    std::printf("  %2d: riff %d x%d  %d bpm %s %s %d bars%s%s  [", k + 1, sec.riff + 1, sec.repeats, r.tempo, arsonistFeelName(r.feel), arsMeterName(r).c_str(), r.bars,
                s.any && r.style >= 0 ? " / " : "", s.any && r.style >= 0 ? arsonistStyleName(r.style) : "");
    for (int t = 0; t < ArsonistTracks; ++t) std::printf("%s%s", t ? ", " : "", arsonistPartName(r.part[size_t(t)].kind));
    std::printf("]\n");
  }
  if (parts >= 0 && parts < ArsonistTracks) {
    for (int r = 0; r < ArsonistRiffs; ++r) {
      if (!s.riff[size_t(r)].drawn) continue;
      const ArsPart &pt = s.riff[size_t(r)].part[size_t(parts)];
      std::printf("riff %d %s, %zu notes:", r + 1, arsonistPartName(pt.kind), pt.notes.size());
      for (size_t i = 0; i < pt.notes.size() && i < 24; ++i) std::printf(" %.2f+%.2f:%d/%d/s%d", pt.notes[i].start, pt.notes[i].length, pt.notes[i].note, pt.notes[i].vel, pt.notes[i].string);
      std::printf("\n");
    }
    return 0;
  }
  auto p = arsonistLoadPacks(packs);
  if (!p->missing.empty()) std::printf("missing packs: %s\n", p->missing.c_str());
  std::vector<float> stereo;
  if (tail) {   // what each member leaves behind after STOP: played `seconds`, stopped, `--tailwait` (4) s of tails, then 6 s measured
    for (int t = -1; t < ArsonistTracks; ++t) {
      if (t >= 0 && s.track[size_t(t)].engine == AeOff) continue;
      ArsonistAudio a;a.setPacks(p);
      ArsonistState st = s;for (auto &x : st.track) x.solo = false;if (t >= 0) st.track[size_t(t)].solo = true;
      st.playing = true;a.submit(st);
      std::vector<float> block(512);
      for (int k = 0; k < int(seconds * 44100 / 256); ++k) a.render(block.data(), 256);
      st.playing = false;a.submit(st);
      for (int k = 0; k < int(tailWait * 44100 / 256); ++k) a.render(block.data(), 256);
      double sum = 0;float pk = 0;long cross = 0, n = 0;float last = 0;
      for (int k = 0; k < int(6 * 44100 / 256); ++k) {
        a.render(block.data(), 256);
        for (int i = 0; i < 256; ++i) { const float v = block[size_t(i) * 2]; sum += double(v) * v; pk = std::fmax(pk, std::fabs(v)); cross += (v > 0) != (last > 0); last = v; ++n; }
      }
      const double rms = std::sqrt(sum / double(std::max(1L, n)));
      std::printf("tail %-10s rms %6.1f dB peak %6.1f dB ~%5.0f Hz\n", t < 0 ? "MIX" : arsonistEngineName(s.track[size_t(t)].engine), 20 * std::log10(rms + 1e-12), 20 * std::log10(pk + 1e-12), cross / 2.0 / 6.0);
    }
    return 0;
  }
  if (rt) {   // as the app plays it: 256 frames a callback, paced in real time; each callback's time against its 5.8 ms
#ifdef __linux__
    { sched_param pr{};pr.sched_priority = 12;pthread_setschedparam(pthread_self(), SCHED_FIFO, &pr); }   // (the app's audio thread)
#endif
    ArsonistAudio a;a.setPacks(p);
    ArsonistState st = s;st.playing = false;a.submit(st);
    std::vector<float> block(512);a.render(block.data(), 256);
    st.playing = true;a.submit(st);
    std::vector<double> took;
    const double budget = 256.0 / 44100.0;
    auto next = std::chrono::steady_clock::now();
    for (int k = 0; k < int(seconds * 44100 / 256); ++k) {
      next += std::chrono::nanoseconds(int64_t(budget * 1e9));
      auto t0 = std::chrono::steady_clock::now();
      a.render(block.data(), 256);
      took.push_back(std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / budget);
      if (took.back() >= 1) {
        const ArsonistProfile pf = a.profile();
        std::printf("  over at %.2f s: %.0f%% (members %.0f%%, serial %.0f%%) each:", k * budget, 100 * pf.total / budget, 100 * pf.tracks / budget, 100 * (pf.total - pf.tracks) / budget);
        for (double v : pf.track) std::printf(" %.0f", 100 * v / budget);
        std::printf("\n");
      }
      stereo.insert(stereo.end(), block.begin(), block.end());
      std::this_thread::sleep_until(next);
    }
    std::vector<double> sorted = took;std::sort(sorted.begin(), sorted.end());
    double mean = 0;for (double v : took) mean += v;mean /= double(std::max<size_t>(1, took.size()));
    int over = 0;for (double v : took) over += v >= 1;
    std::printf("voice-chunks silent waiting for the card: %llu\n", (unsigned long long)a.profile().starved);
    std::printf("callbacks %zu: mean %.0f%%, p99 %.0f%%, p99.9 %.0f%%, max %.0f%%, over budget %d\n", took.size(), 100 * mean,
                100 * sorted[sorted.size() * 99 / 100], 100 * sorted[sorted.size() * 999 / 1000], 100 * sorted.back(), over);
  } else arsonistRenderOffline(s, p, seconds, stereo);
  float peak = 0;double sum = 0;
  for (float v : stereo) { peak = std::fmax(peak, std::fabs(v)); sum += double(v) * v; }
  std::printf("%.1f s, peak %.3f, rms %.3f\n", stereo.size() / 2 / 44100.0, peak, std::sqrt(sum / std::fmax(1.0, double(stereo.size()))));
  return writeWav(out.c_str(), stereo) ? 0 : 1;
}
