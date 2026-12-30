// HARVESTER: analysis, gates, phrase cuts and file I/O against synthetic sound with known answers,
// plus the URL, JSON and RSS readers the sources depend on.
#include "harvest_dsp.hpp"
#include "harvest_net.hpp"
#include "harvest_decode.hpp"
#include "harvest_sources.hpp"
#include "harvest_aac_tone.hpp"
#include <set>
#include "core.hpp"
#include "harvester.hpp"
#include "ui.hpp"
#include "audio.hpp"
#include <algorithm>
#include <unistd.h>
#include <chrono>
#include <functional>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
using namespace amalthea::harvest;
namespace amalthea { int harvestSettingsRows(const HarvestSettings &); }
static void check(bool b, const char *m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m); exit(1); } }
static const double Pi = 3.14159265358979323846;

static Pcm make(int rate, double seconds, const std::function<double(double)> &fn) {
  Pcm p; p.rate = rate; p.channels = 2;
  const size_t n = size_t(seconds * rate);
  p.data.resize(n * 2);
  for (size_t i = 0; i < n; ++i) {
    const double v = std::max(-1.0, std::min(1.0, fn(double(i) / rate)));
    p.data[i * 2] = p.data[i * 2 + 1] = int16_t(std::lrint(v * 32000));
  }
  return p;
}
static double noise(uint64_t &s) { s = s * 6364136223846793005ull + 1442695040888963407ull; return double(int64_t(s >> 11) % 2000000) / 1e6 - 1.0 + 0.0; }

struct Analysed { std::vector<float> mono; Frames f; std::vector<double> onsets; Descriptors d; double speech; };
static Analysed analyse(const Pcm &p) {
  Analysed a;
  a.mono = resample(p, -1, AnalysisRate);
  a.f = analyseFrames(a.mono);
  a.onsets = detectOnsets(a.f.flux, a.f.hop);
  a.d = aggregate(a.f, 0, a.f.count(), a.onsets, double(a.mono.size()) / AnalysisRate);
  a.speech = speechLikelihood(a.f, 0, a.f.count());
  return a;
}

int main() {
  // The website's picture of the HARVEST page: eight passages, three of them kept, one playing.
  if (const char *dir = getenv("HARVEST_SCREENSHOTS")) {
    amalthea::Editor e; e.openHarvest(); auto &h = *e.harvest;
    h.settings.music.character = Character::Texture; h.youtube = true;
    const double lengths[8] = {12.5, 7.0, 21.0, 4.5, 16.0, 9.5, 30.0, 6.0};
    for (int i = 0; i < 8; ++i) {
      amalthea::HarvestTile t; t.state = amalthea::HarvestTile::Ready;
      t.sample.seconds = lengths[i]; t.sample.kept = i == 1 || i == 4 || i == 6;
      for (int k = 0; k < 48; ++k)
        t.sample.peaks[size_t(k)] = uint8_t(60 + 190 * std::fabs(std::sin(k * (0.11 + 0.05 * i) + i)) * (0.5 + 0.5 * std::fabs(std::cos(k * 0.07 * (i + 1)))));
      h.tiles.push_back(t);
    }
    h.selected = 2; h.playingTile = 2; h.playPosition = 8; h.playLength = 21;
    amalthea::Canvas c(1024, 768); amalthea::drawUI(c, e, amalthea::AudioStats{});
    amalthea::writePPM(c, std::string(dir) + "/harvester.ppm");
    return 0;
  }
  // Resampling keeps a tone's level and pitch (48k -> 22.05k), and stops aliasing above Nyquist.
  {
    auto tone = make(48000, 1.0, [](double t) { return 0.5 * std::sin(2 * Pi * 1000 * t); });
    auto out = resample(tone, 0, AnalysisRate);
    check(std::abs(long(out.size()) - long(AnalysisRate)) <= 2, "length follows the rate");
    double sq = 0; for (size_t i = 2000; i < out.size() - 2000; ++i) sq += out[i] * out[i];
    const double rms = std::sqrt(sq / double(out.size() - 4000));
    check(std::fabs(rms - 0.5 * 32000 / 32768 / std::sqrt(2.0)) < 0.01, "a tone keeps its level");
    auto high = make(48000, 1.0, [](double t) { return 0.5 * std::sin(2 * Pi * 16000 * t); });
    auto alias = resample(high, 0, AnalysisRate);
    sq = 0; for (size_t i = 2000; i < alias.size() - 2000; ++i) sq += alias[i] * alias[i];
    check(std::sqrt(sq / double(alias.size() - 4000)) < 0.005, "16 kHz does not fold back into 22.05 kHz");
  }
  // A pitched tone: pitch found, harmonic, stable, no pulse.
  {
    auto a = analyse(make(44100, 6, [](double t) { return 0.4 * std::sin(2 * Pi * 220 * t) + 0.2 * std::sin(2 * Pi * 440 * t); }));
    double pitch = 0; int n = 0;
    for (int i = 0; i < a.f.count(); ++i) if (a.f.salience[size_t(i)] > 0.5f) { pitch += a.f.pitchHz[size_t(i)]; ++n; }
    check(n > a.f.count() / 2, "a steady tone is voiced throughout");
    pitch /= n;
    check(std::fabs(pitch - 220) < 3, "pitch of 220 Hz is found");
    check(a.d.harmonicity > 0.7, "a tone is harmonic");
    check(a.d.pitchStability > 0.6, "a steady tone is pitch-stable");
    check(a.d.rhythmicity < 0.2, "a drone has no pulse");
    check(a.d.silence < 0.05, "a drone is not silent");
    check(a.speech < 0.5, "a drone is not speech");
  }
  // A metronome: clicks every 0.5 s are pulsed; random clicks are not.
  {
    auto beat = analyse(make(44100, 12, [](double t) { const double ph = std::fmod(t, 0.5); return ph < 0.03 ? std::exp(-ph * 150) * std::sin(2 * Pi * 900 * t) : 0.0; }));
    check(beat.onsets.size() >= 18 && beat.onsets.size() <= 26, "metronome onsets are found");
    check(beat.d.rhythmicity > 0.6, "a metronome is pulsed");
    uint64_t seed = 7;
    std::vector<double> clicks;
    double t = 0; while (t < 12) { t += 0.08 + 0.9 * (noise(seed) * 0.5 + 0.5); clicks.push_back(t); }
    auto random = analyse(make(44100, 12, [&](double x) {
      for (double c : clicks) if (x >= c && x < c + 0.03) return std::exp(-(x - c) * 150) * std::sin(2 * Pi * 900 * x);
      return 0.0;
    }));
    check(random.d.rhythmicity < beat.d.rhythmicity - 0.3, "irregular clicks are far less pulsed");
  }
  // White noise: flat, noisy, unpitched.
  {
    uint64_t seed = 99;
    auto a = analyse(make(44100, 4, [&](double) { return 0.3 * noise(seed); }));
    check(a.d.flatness > 0.3, "noise is spectrally flat");
    check(a.d.noisiness > 0.6, "noise reads as noisy");
    check(a.d.harmonicity < 0.4, "noise is not harmonic");
  }
  // The gates: a mostly silent region and a pulsed one are refused; the drone is accepted.
  {
    MusicSettings s; s.minSeconds = 2; s.maxSeconds = 6; Rng rng(3);
    auto quiet = analyse(make(44100, 20, [](double t) { return std::fmod(t, 5.0) < 1.0 ? 0.3 * std::sin(2 * Pi * 300 * t) : 0.0; }));
    auto regions = musicRegions(quiet.f, quiet.onsets, 20, s, rng, 40);
    int ok = 0; for (auto &r : regions) ok += r.qualified && r.d.silence > 0.4;
    check(ok == 0, "regions over 40% silence never qualify");
    uint64_t air = 17;
    auto drone = analyse(make(44100, 20, [&](double t) {
      return (0.3 + 0.1 * std::sin(2 * Pi * 0.13 * t)) * std::sin(2 * Pi * (110 + 3 * std::sin(t)) * t) + 0.1 * std::sin(2 * Pi * 165 * t) + 0.02 * noise(air);
    }));
    for (auto &r : musicRegions(drone.f, drone.onsets, 20, s, rng, 40))
      check(speechLikelihood(drone.f, drone.f.index(r.start), drone.f.index(r.end)) < 0.5, "a drone never reads as speech");
    regions = musicRegions(drone.f, drone.onsets, 20, s, rng, 40);
    ok = 0; for (auto &r : regions) ok += r.qualified;
    check(ok > 30, "a drone qualifies");
    check(drawRegion(regions, {}, rng) >= 0, "a region is drawn");
    for (auto &r : regions) check(r.end - r.start >= 2 - 1e-6 && r.end - r.start <= 6 + 1e-6, "every region within MIN and MAX");
    for (auto range : {std::pair<double, double>{1, 1}, {4, 5}, {12, 60}, {30, 40}}) {
      MusicSettings t; t.minSeconds = range.first; t.maxSeconds = range.second;
      Rng r3(8);
      auto rs = musicRegions(drone.f, drone.onsets, 20, t, r3, 30);
      check(!rs.empty() || range.first > 20, "regions in range");
      for (auto &r : rs) check(r.end - r.start >= std::min(range.first, 20.0) - 1e-6 && r.end - r.start <= range.second + 1e-6, "lengths stay in the range (or the source)");
    }
    MusicSettings n = s; n.character = Character::Noise;
    Rng r2(3);
    int noisy = 0; for (auto &r : musicRegions(drone.f, drone.onsets, 20, n, r2, 20)) noisy += r.qualified;
    check(noisy == 0, "a drone never passes as NOISE");
  }
  // CHARACTER is a test: each kind of sound passes its own and not the ones it is not.
  {
    uint64_t seed = 99;
    auto rnd = [&] { return noise(seed) * 0.5 + 0.5; };
    const double len = 24;
    auto drone = make(44100, len, [&](double t) {
      return (0.3 + 0.05 * std::sin(2 * Pi * 0.07 * t)) * (std::sin(2 * Pi * 110 * t) + 0.5 * std::sin(2 * Pi * 220 * t) + 0.3 * std::sin(2 * Pi * 330 * t)) / 1.8 + 0.01 * noise(seed);
    });
    // Rain: a dense, irregular shower of tiny filtered noise grains over a soft wash.
    std::vector<std::pair<double, double>> drops;
    for (double t = 0; t < len; t += -std::log(std::max(1e-6, rnd())) / 40) drops.push_back({t, 0.15 + 0.85 * rnd()});
    double lp = 0;
    size_t next = 0;
    std::vector<std::pair<double, double>> active;
    auto texture = make(44100, len, [&](double t) {
      while (next < drops.size() && drops[next].first <= t) active.push_back(drops[next++]);
      double v = 0;
      for (size_t i = 0; i < active.size();) {
        const double age = t - active[i].first;
        if (age > 0.03) { active[i] = active.back(); active.pop_back(); continue; }
        v += active[i].second * std::exp(-age * 180) * noise(seed);
        ++i;
      }
      lp += 0.5 * (noise(seed) - lp);
      return 0.35 * v + 0.03 * lp;
    });
    auto white = make(44100, len, [&](double) { return 0.3 * noise(seed); });
    // Drips: a decaying ping every 1.4 to 2.6 s, silence between.
    std::vector<double> pings;
    for (double t = 0.3; t < len; t += 1.4 + 1.2 * rnd()) pings.push_back(t);
    auto sparse = make(44100, len, [&](double t) {
      double v = 0;
      for (double h : pings) if (t >= h && t < h + 0.5) v += 0.6 * std::exp(-(t - h) * 12) * std::sin(2 * Pi * (900 + 40 * h) * (t - h));
      return v;
    });
    // A slow melody: harmonic notes, legato, of uneven lengths (free time, no beat).
    const double notes[] = {220, 247, 262, 294, 330, 294, 262, 247};
    std::vector<double> starts{0};
    while (starts.back() < len) starts.push_back(starts.back() + 0.5 + 1.3 * rnd());
    auto pitched = make(44100, len, [&](double t) {
      const size_t k = size_t(std::upper_bound(starts.begin(), starts.end(), t) - starts.begin()) - 1;
      const double f0 = notes[k % 8], ph = t - starts[k];
      double v = 0; for (int h = 1; h <= 6; ++h) v += std::sin(2 * Pi * f0 * h * t) / (h * h);
      return 0.35 * v * std::min(1.0, ph / 0.03);
    });
    struct Case { const char *name; const Pcm *pcm; Character own; std::vector<Character> never; };
    const Case cases[] = {
        {"drone", &drone, Character::Drone, {Character::Texture, Character::Noise, Character::Sparse}},
        {"rain", &texture, Character::Texture, {Character::Drone, Character::Sparse, Character::Pitched}},
        {"white noise", &white, Character::Noise, {Character::Texture, Character::Drone, Character::Sparse, Character::Pitched}},
        {"drips", &sparse, Character::Sparse, {Character::Drone, Character::Texture, Character::Noise}},
        {"melody", &pitched, Character::Pitched, {Character::Texture, Character::Noise, Character::Sparse}}};
    for (const auto &c : cases) {
      auto a = analyse(*c.pcm);
      for (auto character : {c.own}) {
        MusicSettings s; s.character = character; s.minSeconds = 4; s.maxSeconds = 10; Rng rng(5);
        auto regions = musicRegions(a.f, a.onsets, len, s, rng, 30);
        int ok = 0; for (auto &r : regions) ok += r.qualified;
        if (ok < int(regions.size()) * 2 / 3) {
          auto &d = regions[0].d;
          fprintf(stderr, "%s as %s: %d of %zu (sil %.2f on %.2f fl %.2f dr %.2f harm %.2f ps %.2f noisy %.2f rhy %.2f)\n", c.name, characterName(character), ok, regions.size(),
                  d.silence, d.transientDensity, d.flicker, d.drift, d.harmonicity, d.pitchStability, d.noisiness, d.rhythmicity);
          check(false, "a sound passes its own CHARACTER");
        }
      }
      for (auto character : c.never) {
        MusicSettings s; s.character = character; s.minSeconds = 4; s.maxSeconds = 10; Rng rng(6);
        int ok = 0; for (auto &r : musicRegions(a.f, a.onsets, len, s, rng, 30)) ok += r.qualified;
        if (ok) { fprintf(stderr, "%s passed as %s %d times\n", c.name, characterName(character), ok); check(false, "a sound never passes a CHARACTER it is not"); }
      }
    }
  }
  // ONE-SHOTS: decaying hits between silences. Each cut starts just before its attack (to a few ms),
  // ends once it has died away, and never reaches the next hit.
  {
    std::vector<double> hits{0.0, 0.73, 1.61, 2.9, 3.35, 4.4};
    auto p = make(44100, 5.5, [&](double t) {
      double v = 0;
      for (double h : hits) if (t >= h && t < h + 0.4) v += 0.6 * std::exp(-(t - h) * 14) * std::sin(2 * Pi * (300 + 900 * h) * (t - h));
      return v;
    });
    auto a = analyse(p);
    auto shots = oneShotRegions(a.mono, a.f, a.onsets, 0.25, 4);
    check(shots.size() >= 5, "the hits are found");
    for (auto &r : shots) {
      double nearest = 1e9, next = 1e9;
      for (double h : hits) { if (std::fabs(h - r.start) < std::fabs(nearest - r.start)) nearest = h; if (h > r.start + 0.01) next = std::min(next, h); }
      check(r.start <= nearest + 0.001 && r.start >= nearest - 0.006, "starts on its attack, within 6 ms before it");
      check(r.end <= next + 1e-6, "never reaches the next hit");
      check(r.end - r.start >= 0.25 - 1e-6 && r.end - r.start <= 4 + 1e-6, "within MIN and MAX");
    }
    // A short MAX trims the tail; a MIN longer than the gap to the next hit refuses that hit.
    for (auto &r : oneShotRegions(a.mono, a.f, a.onsets, 0.1, 0.2)) check(r.end - r.start <= 0.2 + 1e-6, "MAX trims");
    for (auto &r : oneShotRegions(a.mono, a.f, a.onsets, 1.0, 4)) check(std::fabs(r.start - 2.9) > 0.01, "a hit 0.45 s before the next is not a 1 s one-shot");
    // Drone: no attacks, no one-shots.
    auto drone = analyse(make(44100, 4, [](double t) { return 0.3 * std::sin(2 * Pi * 110 * t); }));
    int clean = 0; for (auto &r : oneShotRegions(drone.mono, drone.f, drone.onsets, 0.25, 4)) clean += r.start > 0.05;
    check(clean == 0, "a drone has no one-shots");
  }
  // Variety: with a region already taken, its twin is drawn far less often.
  {
    std::vector<Region> rs(2);
    rs[0].qualified = rs[1].qualified = true; rs[0].score = rs[1].score = 0.8;
    rs[0].d.rmsDB = -20; rs[0].d.harmonicity = 0.9;
    rs[1].d.rmsDB = -20; rs[1].d.harmonicity = 0.1; rs[1].d.flatness = 0.4; rs[1].d.timbralChange = 0.8;
    Rng rng(11); int twin = 0;
    for (int i = 0; i < 400; ++i) twin += drawRegion(rs, {rs[0].d.vector()}, rng) == 0;
    check(twin < 60, "variety steers away from what was already harvested");
  }
  // VOICES: syllable-like voiced bursts with pauses. Every cut lands inside a pause.
  {
    // "Words" of 3 syllables (0.18 s voiced, 0.05 s gaps), 0.15 s between words, 0.6 s between sentences.
    struct Burst { double a, b; };
    std::vector<Burst> bursts;
    uint64_t seed = 5;
    double t = 0.7;
    while (t < 28) {
      const int words = 4 + int((noise(seed) * 0.5 + 0.5) * 6);
      for (int w = 0; w < words; ++w) {
        for (int s = 0; s < 3; ++s) { bursts.push_back({t, t + 0.18}); t += 0.23; }
        t += 0.15;
      }
      t += 0.6;
    }
    auto voice = make(44100, 30, [&](double x) {
      for (auto &b : bursts) if (x >= b.a && x < b.b) {
        const double env = std::sin(Pi * (x - b.a) / (b.b - b.a));
        const double f0 = 140 + 40 * std::sin(2 * Pi * 0.7 * x) + 25 * std::sin(2 * Pi * 3 * b.a);
        double v = 0; for (int h = 1; h <= 8; ++h) v += std::sin(2 * Pi * f0 * h * x) / h;
        return 0.25 * env * v;
      }
      return 0.0;
    });
    auto a = analyse(voice);
    check(a.speech > 0.5, "syllabic voiced bursts read as speech");
    auto inPause = [&](double x) { for (auto &b : bursts) if (x > b.a - 0.005 && x < b.b + 0.005) return false; return true; };
    for (auto length : {VoiceLength::Words, VoiceLength::Sentence, VoiceLength::Passage, VoiceLength::Mixed}) {
      Rng rng(21);
      auto phrases = speechPhrases(a.mono, a.f, length, rng);
      check(!phrases.empty(), "phrases are found");
      for (auto &p : phrases) {
        check(inPause(p.start) && inPause(p.end), "cuts fall in pauses, never in a syllable");
        check(p.start <= p.speechStart && p.end >= p.speechEnd, "the cut holds the whole phrase");
        const double span = p.speechEnd - p.speechStart;
        if (length == VoiceLength::Words) check(span >= 0.35 && span <= 2.2, "WORDS length");
        if (length == VoiceLength::Sentence) check(span >= 1.8 && span <= 9, "SENTENCE length");
        if (length == VoiceLength::Passage) check(span >= 8 && span <= 24, "PASSAGE length");
      }
      if (length == VoiceLength::Sentence) {
        // A sentence starts after a sentence pause, not after a word gap.
        for (auto &p : phrases) {
          double gap = 1e9;
          for (auto &b : bursts) if (b.b <= p.speechStart + 0.02) gap = std::min(gap, p.speechStart - b.b);
          check(gap > 0.3, "SENTENCE begins after a sentence pause");
        }
      }
    }
    // Excerpt edges are not pauses: a burst running into the excerpt's start is never the start.
    Rng rng(4);
    auto cut = make(44100, 10, [&](double x) { return voice.data[size_t((x + 0.79) * 44100) * 2] / 32000.0; });
    auto b = analyse(cut);
    for (auto &p : speechPhrases(b.mono, b.f, VoiceLength::Words, rng)) check(p.speechStart > 0.1, "never starts on a word cut by the excerpt");
    // Music is not voice.
    auto drone = analyse(make(44100, 10, [](double t) { return 0.3 * std::sin(2 * Pi * 110 * t); }));
    check(speechPhrases(drone.mono, drone.f, VoiceLength::Sentence, rng).empty(), "a drone yields no phrases");
  }
  // Render: level to -1 dBFS, fades to zero, DC gone; WAV round trip at 24 bits; peaks.
  {
    auto p = make(48000, 3, [](double t) { return 0.05 + 0.1 * std::sin(2 * Pi * 330 * t); });
    auto out = renderRegion(p, 0.5, 2.5, 0.01, 0.02);
    check(std::abs(long(out.size() / 2) - 88200) <= 2, "2 s at 44.1 kHz");
    float top = 0; double mean = 0;
    for (size_t i = 0; i < out.size(); ++i) { top = std::max(top, std::fabs(out[i])); mean += out[i]; }
    check(std::fabs(top - 0.891f) < 0.01f, "peak at -1 dBFS");
    check(std::fabs(mean / double(out.size())) < 0.01, "DC removed");
    check(std::fabs(out[0]) < 1e-4f && std::fabs(out[out.size() - 1]) < 1e-4f, "fades reach silence");
    const std::string path = "/tmp/harvest_test.wav";
    std::string err;
    check(writeWav24(path, out, err), "WAV written");
    std::vector<float> back; int rate = 0;
    check(readWav(path, back, rate, err), "WAV read");
    check(rate == 44100 && back.size() == out.size(), "same shape");
    double worst = 0; for (size_t i = 0; i < out.size(); ++i) worst = std::max(worst, double(std::fabs(back[i] - out[i])));
    check(worst < 2.0 / 8388608.0, "24-bit round trip");
    std::remove(path.c_str());
    auto pk = peaks(out);
    for (auto v : pk) check(v > 200, "a steady tone draws a flat thumbnail");
    std::vector<float> swell(44100 * 2);
    for (size_t i = 0; i < 44100; ++i) swell[i * 2] = swell[i * 2 + 1] = float(i) / 44100 * float(std::sin(i * 0.05));
    auto sp = peaks(swell);
    check(sp[0] < 20 && sp[47] > 240 && sp[12] < sp[36], "a swell draws a rising thumbnail");
  }
  // Cost: one minute of 48 kHz stereo analysed end to end.
  {
    uint64_t seed = 1;
    auto p = make(48000, 60, [&](double t) { return 0.2 * std::sin(2 * Pi * 200 * t) + 0.05 * noise(seed); });
    const auto t0 = std::chrono::steady_clock::now();
    auto a = analyse(p);
    MusicSettings s; Rng rng(1);
    auto regions = musicRegions(a.f, a.onsets, 60, s, rng, 96);
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    printf("analysis of 60 s: %.0f ms (%zu regions)\n", ms, regions.size());
  }
  // URL, JSON, RSS.
  {
    Url u;
    check(parseUrl("https://ia800.us.archive.org/12/items/x/a%20b.mp3", u) && u.tls && u.host == "ia800.us.archive.org" && u.port == 443 && u.path == "/12/items/x/a%20b.mp3", "https URL");
    check(parseUrl("http://stream.example:8000", u) && !u.tls && u.port == 8000 && u.path == "/", "http URL with port");
    check(urlEncode("a b&c/é") == "a%20b%26c%2F%C3%A9", "url encoding");
    Json j;
    check(parseJson(R"({"response":{"numFound":12,"docs":[{"identifier":"abc","title":"Té 🎵"}]},"x":[1,2.5,-3e2,true,null]})", j), "JSON parses");
    check(j["response"]["numFound"].num() == 12 && j["response"]["docs"][0]["identifier"].str() == "abc", "JSON members");
    check(j["response"]["docs"][0]["title"].str() == "T\xc3\xa9 \xf0\x9f\x8e\xb5", "JSON unicode escapes");
    check(j["x"].size() == 5 && j["x"][2].num() == -300 && j["missing"]["deeper"].type == Json::Null, "JSON arrays and missing keys");
    const std::string feed = R"(<rss><channel><item><title>One &amp; Two</title><enclosure url="https://a.example/1.mp3?x=1&amp;y=2" length="1234" type="audio/mpeg"/><itunes:duration>1:02:03</itunes:duration></item>
<item><title>Video</title><enclosure url="https://a.example/2.mp4" type="video/mp4"/></item></channel></rss>)";
    auto eps = parseFeed(feed);
    check(eps.size() == 1 && eps[0].title == "One & Two" && eps[0].url == "https://a.example/1.mp3?x=1&y=2", "RSS audio enclosures only");
    check(std::fabs(eps[0].seconds - 3723) < 1e-6 && eps[0].bytes == 1234, "RSS duration and size");
    check(parseDuration("04:00") == 240 && std::fabs(parseDuration("240.42") - 240.42) < 1e-9, "durations");
  }
  // AAC as stations send it: entered in the middle of a frame, cut off in another.
  {
    const std::string tone(reinterpret_cast<const char *>(AacTone), sizeof AacTone);
    const std::string joined = tone.substr(tone.size() / 3 + 5) + tone + tone.substr(0, tone.size() / 2 + 3);
    Pcm p; std::string err;
    check(decodeAac(joined, 0, 60, p, err), "AAC decodes");
    check(p.rate == 44100 && p.channels == 2, "at its own rate, in stereo");
    check(p.seconds() > 1.8 && p.seconds() < 2.4, "every whole frame of it");
    // Pitch by counting upward crossings, inside the whole tone in the middle.
    auto hz = [&](size_t channel) {
      const size_t from = size_t(0.9 * p.rate), to = size_t(1.4 * p.rate);
      int up = 0;
      for (size_t i = from; i < to; ++i) up += p.data[(i - 1) * 2 + channel] < 0 && p.data[i * 2 + channel] >= 0;
      return up / 0.5;
    };
    check(std::fabs(hz(0) - 440) < 8 && std::fabs(hz(1) - 660) < 8, "left and right keep their notes");
    check(decodeAac(joined, 0, 0.5, p, err) && p.seconds() < 0.6, "no more than asked for");
    check(!decodeAac(std::string(5000, 'x'), 0, 5, p, err) && !decodeAac("", 0, 5, p, err), "what is not AAC is refused");
  }
  // A station's titles come out of its sound, however the bytes arrive.
  {
    std::string sound, sent;
    for (int i = 0; i < 1000; ++i) sound += char('a' + i % 26);
    auto title = [](std::string t) { while (t.size() % 16) t += '\0'; return char(t.size() / 16) + t; };
    sent = sound.substr(0, 300) + title("StreamTitle='Parmegiani - L'Oeil \xe9';StreamUrl='';") + sound.substr(300, 300) + std::string(1, '\0') +
           sound.substr(600, 300) + title("StreamTitle='Two';") + sound.substr(900);
    for (size_t step : {size_t(1), size_t(7), size_t(299), size_t(5000)}) {
      IcyReader r; r.interval = 300;
      for (size_t at = 0; at < sent.size(); at += step) r.feed(sent.data() + at, std::min(step, sent.size() - at));
      check(r.audio == sound, "the sound is whole, and only sound");
      check(r.titles.size() == 2 && r.titles[0] == "Parmegiani - L'Oeil \xc3\xa9" && r.titles[1] == "Two", "each title once, in UTF-8");
    }
    IcyReader plain; plain.feed(sound.data(), sound.size());
    check(plain.audio == sound && plain.titles.empty(), "a station without titles is sound alone");
  }
  // STATIONS: each address once, music and world both there, and hand-picked names are not refused.
  {
    std::set<std::string> urls;
    int field = 0, music = 0;
    for (auto &s : stations()) {
      Url u;
      check(parseUrl(s.url, u) && s.kbps > 0 && *s.name && *s.title, "a station has an address, a rate and a name");
      check(urls.insert(s.url).second, "no station twice");
      ++(s.field ? field : music);
      Candidate c; c.kind = SourceKind::Station; c.title = s.title; c.channel = s.name;
      check(musicPasses(c), "a station is never refused for calling itself radio");
    }
    check(music >= 15 && field >= 5, "stations for music and for the world");
    Rng rng(3); SourceContext cx; cx.rng = &rng;
    std::string err;
    auto found = searchStations(cx, Character::Drone, false, err);   // (music: nothing is asked of the network)
    check(int(found.size()) == music, "all of the music stations");
    int leaning = 0; for (auto &c : found) { check(!c.field && c.kind == SourceKind::Station, "music stations"); leaning += c.lean > 0; }
    check(leaning > 0 && leaning < music, "some are known for DRONE");
    auto mics = locusMicrophones(R"({"icestats":{"source":[{"listenurl":"http://a.example/1.mp3","server_name":"quay","server_type":"audio/mpeg","bitrate":0},
{"listenurl":"http://a.example/2.ogg","server_name":"wood","server_type":"application/ogg"}]}})");
    check(mics.size() == 1 && mics[0].field && !mics[0].credit.empty() && mics[0].title == "LOCUS SONUS quay", "open microphones: MP3 only, credited");
    check(locusMicrophones(R"({"icestats":{"source":{"listenurl":"http://a.example/1.mp3","server_type":"audio/mpeg"}}})").size() == 1, "one microphone alone");
    check(locusMicrophones("<html>").empty(), "no list, no microphones");
  }
  // Controls.
  {
    using amalthea::Editor; using amalthea::Page; using amalthea::Action; using amalthea::HarvestState; using amalthea::HarvestTile; using amalthea::HarvestMode;
    Editor e; e.page = Page::Appliances; e.applianceItem = 1;
    e.action(Action::Down); check(e.applianceItem == 4, "HARVESTER sits below FX RACK");
    e.action(Action::Enter); check(e.inHarvest() && e.page == Page::HarvestGrid && e.harvest && e.harvest->request == HarvestState::Open, "Enter opens HARVESTER");
    check(e.inAppliance() && e.recordSource() < 0, "an appliance the recorder never arms");
    auto &h = *e.harvest; h.request = HarvestState::None;
    e.action(Action::Enter); check(h.request == HarvestState::Harvest, "ENTER harvests when there is nothing yet");
    h.request = HarvestState::None;
    h.tiles.assign(8, HarvestTile{});
    for (auto &t : h.tiles) t.state = HarvestTile::Ready;
    e.action(Action::Right); e.action(Action::Down); check(h.selected == 5, "a 4 x 2 grid for eight");
    e.action(Action::Enter); check(h.request == HarvestState::Keep, "ENTER keeps the chosen one");
    h.request = HarvestState::None;
    e.action(Action::Play); check(h.request == HarvestState::Audition, "PLAY auditions");
    h.request = HarvestState::None; h.playingTile = 5;
    e.action(Action::Play); check(h.request == HarvestState::StopAudition, "PLAY again stops");
    h.request = HarvestState::None; h.playingTile = -1;
    e.action(Action::RandomizerOptions); check(h.request == HarvestState::Replace, "X replaces the chosen one");
    h.request = HarvestState::None;
    h.tiles[5].sample.kept = true;
    e.action(Action::RandomizerOptions); check(h.request == HarvestState::None, "a kept sample is never replaced");
    e.action(Action::RandomizeColumn); check(h.request == HarvestState::Harvest, "hold X: a new harvest");
    h.request = HarvestState::None;
    // SETTINGS: MUSIC has six rows, VOICES four; COUNT cycles 4, 8, 12.
    e.action(Action::Master); check(e.page == Page::HarvestSettings, "Y opens SETTINGS");
    e.action(Action::Right); check(h.settings.mode == HarvestMode::Voices, "MODE flips to VOICES");
    e.action(Action::Down); e.action(Action::Right); e.action(Action::Right); check(h.settings.topic == 2, "TOPIC steps");
    e.action(Action::Up); e.action(Action::Up); check(h.settingsField == 3, "rows wrap (COUNT is last of four)");
    e.action(Action::Right); check(h.settings.count == 12, "COUNT steps");
    e.action(Action::Right); check(h.settings.count == 4, "and wraps");
    e.action(Action::Cancel); check(e.page == Page::HarvestGrid, "back to the harvest");
    check(amalthea::harvestSettingsRows(h.settings) == 4, "VOICES: MODE, TOPIC, LENGTH, COUNT");
    { auto m = h.settings; m.mode = HarvestMode::Music; check(amalthea::harvestSettingsRows(m) == 6, "MUSIC: MODE, TYPE, CHARACTER, MIN, MAX, COUNT"); }
    // MUSIC: MIN and MAX in seconds, never crossing.
    e.action(Action::Master); e.action(Action::Right); check(h.settings.mode == HarvestMode::Music, "back to MUSIC");
    e.action(Action::Down); e.action(Action::Down); e.action(Action::Down); check(h.settingsField == 3, "MIN is the fourth row (after TYPE and CHARACTER)");
    for (int k = 0; k < 9; ++k) e.action(Action::Right);
    check(h.settings.music.minSeconds == 25 && h.settings.music.maxSeconds == 30, "MIN climbs the steps");
    e.action(Action::Right); e.action(Action::Right); check(h.settings.music.minSeconds == 40 && h.settings.music.maxSeconds == 40, "MIN pushes MAX");
    e.action(Action::Down);
    for (int k = 0; k < 20; ++k) e.action(Action::Left);
    check(h.settings.music.maxSeconds == 0.25 && h.settings.music.minSeconds == 0.25, "MAX pulls MIN down, 0.25 s at least");
    for (int k = 0; k < 20; ++k) e.action(Action::Right);
    check(h.settings.music.maxSeconds == 60, "60 s at most");
    // TYPE: ONE-SHOTS has its own range and KIND instead of CHARACTER.
    e.action(Action::Up); e.action(Action::Up); e.action(Action::Up); check(h.settingsField == 1, "TYPE");
    e.action(Action::Right); check(h.settings.type == amalthea::MusicType::OneShots, "ONE-SHOTS");
    e.action(Action::Down); e.action(Action::Right); e.action(Action::Right); check(h.settings.kind == 2, "KIND steps (METAL)");
    e.action(Action::Down); e.action(Action::Down); e.action(Action::Right);
    check(h.settings.shotMax == 5 && h.settings.music.maxSeconds == 60, "ONE-SHOTS' MAX is its own");
    e.action(Action::Up); e.action(Action::Up); e.action(Action::Up); e.action(Action::Right); check(h.settings.type == amalthea::MusicType::Passages, "back to PASSAGES");
    e.action(Action::Up); e.action(Action::Left);   // VOICES again, as below
    check(h.settings.mode == HarvestMode::Voices, "VOICES again");
    e.action(Action::Cancel);
    // SOURCES: Shift + bottom-middle, from any page; ENTER switches.
    e.action(Action::Session); check(e.page == Page::HarvestSources, "Shift + bottom-middle opens SOURCES");
    for (int i = 0; i < amalthea::HarvestSettings::Sources; ++i) check(std::string(amalthea::harvestSourceName(i)).size() > 3, "every source has a name");
    e.action(Action::Enter); check(!h.settings.sources[amalthea::HarvestSettings::YouTube], "YOUTUBE off");
    e.action(Action::Right); e.action(Action::Enter); check(!h.settings.sources[amalthea::HarvestSettings::Archive], "ARCHIVE off");
    check(h.settings.anySource(), "VOICES still has PODCASTS and RADIO");
    h.settings.mode = HarvestMode::Music; check(h.settings.anySource(), "MUSIC still has COMMONS");
    e.action(Action::Right); e.action(Action::Enter); check(h.settings.anySource(), "and STATIONS");
    h.settings.type = amalthea::MusicType::OneShots; check(!h.settings.anySource(), "which ONE-SHOTS cannot use");
    h.settings.type = amalthea::MusicType::Passages;
    e.action(Action::Right); e.action(Action::Enter); check(h.sourceItem == amalthea::HarvestSettings::Stations && !h.settings.anySource(), "and then none");
    e.action(Action::Up); check(h.sourceItem == 0, "up to the first row");
    e.action(Action::Down); check(h.sourceItem == 3, "down to the second row");
    h.settings.mode = HarvestMode::Voices;
    e.action(Action::Session); check(e.page == Page::HarvestGrid, "and closes it");
    e.action(Action::Master); e.action(Action::Session); check(e.page == Page::HarvestSources, "from SETTINGS too");
    e.action(Action::Cancel); check(e.page == Page::HarvestGrid, "B goes back");
    h.settings.sources.fill(true);
    // LIBRARY: shelves, and deleting needs a YES.
    e.action(Action::Patterns); check(e.page == Page::HarvestLibrary && h.request == HarvestState::Library && h.shelf == 1, "LIBRARY opens on the mode's shelf");
    h.request = HarvestState::None;
    e.action(Action::PrevTrack); check(h.shelf == 0 && h.request == HarvestState::Library, "F1 changes shelf");
    h.request = HarvestState::None;
    h.library.resize(3);
    e.action(Action::RandomizerOptions); check(h.confirmDelete && !h.deleteYes, "X asks first, NO chosen");
    e.action(Action::Enter); check(!h.confirmDelete && h.request == HarvestState::None, "NO deletes nothing");
    e.action(Action::RandomizerOptions); e.action(Action::Left); e.action(Action::Enter); check(h.request == HarvestState::Delete, "YES deletes");
    h.request = HarvestState::None;
    e.action(Action::Home); check(e.page == Page::HarvestGrid, "HOME returns to the harvest");
    // Leaving: no SAVE step; the state stays for next time.
    e.action(Action::Shift2Down); e.action(Action::ShiftDown); e.action(Action::ShiftUp); e.action(Action::Shift2Up);
    check(e.exitStage == Editor::ExitStage::Confirm, "the exit asks");
    e.action(Action::Right); e.action(Action::Enter);
    check(e.page == Page::Appliances && e.harvest && e.harvest->settings.count == 4, "leaves straight home, keeping the settings");
  }
  // Leaving any appliance keeps the device's Wi-Fi and update state (it used to switch Wi-Fi off and forget the network).
  {
    using amalthea::Editor; using amalthea::Page;
    Editor e; e.wifi.enabled = true; e.wifi.ssid = "home"; e.wifi.passphrase = "secret"; e.wifiJoins = 3; e.update.accepted = 2; e.auditionSerial = 9;
    e.page = Page::HarvestGrid; e.leaveAppliance();
    check(e.page == Page::Appliances && e.wifi.enabled && e.wifi.ssid == "home" && e.wifi.passphrase == "secret", "Wi-Fi stays on, network remembered");
    check(e.wifiJoins == 3 && e.update.accepted == 2 && e.auditionSerial == 9, "no join, forget, update or audition is triggered");
  }
  // The archive: kept samples in their CHARACTER's (MUSIC) or TOPIC's (VOICES) folder; loose ones of
  // older builds sorted into theirs, with their sidecars; a hand-placed WAV stays; the library sees all.
  {
    namespace fs = std::filesystem;
    const auto card = (fs::temp_directory_path() / (std::to_string(getpid()) + "-harvest-archive-test")).string();
    fs::remove_all(card);
    const fs::path music = amalthea::harvestShelfFolder(card, false), voices = amalthea::harvestShelfFolder(card, true);
    fs::create_directories(music);fs::create_directories(voices);
    std::vector<float> st(4410 * 2, .1f);std::string err;
    auto put = [&](const fs::path &wav, const char *label) { check(writeWav24(wav.string(), st, err), "a WAV is written"); if (label) { std::ofstream(wav.string().substr(0, wav.string().size() - 4) + ".txt") << "mode=MUSIC\nlabel=" << label << "\nseconds=0.1\n"; } };
    put(music / "M0001 DRONE.wav", "DRONE");
    put(music / "M0002 LO FI.wav", nullptr);            // no sidecar: the label from its name
    put(music / "M0003 DRONE.wav", "DRONE");
    put(music / "my loop.wav", nullptr);                // put there by hand
    put(voices / "V0001 POLITICS.wav", "POLITICS");
    check(amalthea::harvestLabelFolder("lo-fi / dusty") == "LO-FI   DUSTY" && amalthea::harvestLabelFolder(" ") == "UNSORTED", "a label's folder name");
    check(amalthea::harvestSortArchive(card) == 4, "four older samples sorted");
    check(fs::exists(music / "DRONE" / "M0001 DRONE.wav") && fs::exists(music / "DRONE" / "M0001 DRONE.txt") && fs::exists(music / "DRONE" / "M0003 DRONE.wav"), "into their CHARACTER's folder, with their sidecars");
    check(fs::exists(music / "LO FI" / "M0002 LO FI.wav") && fs::exists(voices / "POLITICS" / "V0001 POLITICS.wav"), "a name's label, and VOICES by TOPIC");
    check(fs::exists(music / "my loop.wav"), "a WAV put there by hand stays");
    check(amalthea::harvestSortArchive(card) == 0, "sorted once");
    auto lib = amalthea::harvestLibrary(card, false);
    check(lib.size() == 4 && lib[0].number == 3 && lib[0].label == "DRONE" && lib[1].number == 2 && lib[1].label == "LO FI", "the library sees the folders, newest first");
    fs::remove_all(card);
  }
  printf("harvest tests passed\n");
  return 0;
}
