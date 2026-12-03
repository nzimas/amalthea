// harvest_probe <seconds> <file.wav>...: how HARVESTER hears a recording. Each file is cut into
// windows of <seconds> (half overlapping); every window's descriptors are printed with the
// CHARACTERs whose test it passes, then the share of windows each CHARACTER accepts.
// Used to calibrate the tests in harvest_dsp.cpp against real recordings of each kind.
#include "harvest_dsp.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <string>
using namespace amalthea::harvest;
int main(int argc, char **argv) {
  if (argc < 3) { std::fprintf(stderr, "usage: harvest_probe <seconds> <file.wav>...\n"); return 2; }
  const double window = std::atof(argv[1]);
  const bool quiet = std::getenv("PROBE_SUMMARY") != nullptr;
  for (int a = 2; a < argc; ++a) {
    std::vector<float> stereo; int rate = 0; std::string err;
    if (!readWav(argv[a], stereo, rate, err)) { std::fprintf(stderr, "%s: %s\n", argv[a], err.c_str()); continue; }
    Pcm p; p.rate = rate; p.channels = 2; p.data.resize(stereo.size());
    for (size_t i = 0; i < stereo.size(); ++i) p.data[i] = int16_t(std::lrint(std::max(-1.f, std::min(1.f, stereo[i])) * 32767));
    const auto mono = resample(p, -1, AnalysisRate);
    const auto f = analyseFrames(mono);
    const auto onsets = detectOnsets(f.flux, f.hop);
    const double duration = double(mono.size()) / AnalysisRate;
    if (const char *ch = std::getenv("PROBE_REGIONS")) {
      // The harvester's own path: 96 regions of 3-30 s, gated, for one CHARACTER.
      MusicSettings ms; ms.character = Character(std::atoi(ch));
      Rng rng(7);
      auto regions = musicRegions(f, onsets, duration, ms, rng);
      int ok = 0; for (auto &r : regions) ok += r.qualified;
      std::printf("   %s: %d of %zu regions pass\n", characterName(ms.character), ok, regions.size());
    }
    int windows = 0, fits[int(Character::Count)] = {};
    std::vector<std::array<double, 12>> rows;
    std::printf("== %s (%.0f s)\n", argv[a], duration);
    if (!quiet) std::printf("   at   sil  onset/s flick drift grain harm pstab noisy flat  rhy  dB  | fits\n");
    for (double t = 0; t + window <= duration + 1e-6; t += window / 2) {
      const int from = f.index(t), to = f.index(t + window);
      const auto d = aggregate(f, from, to, onsets, window);
      const double speech = speechLikelihood(f, from, to);
      std::string fit;
      const bool common = d.rmsDB >= -52 && speech <= 0.68;
      for (int c = 1; c < int(Character::Count); ++c) {
        const bool silenceOk = Character(c) == Character::Sparse ? d.silence <= 0.8 : d.silence <= 0.4;
        const bool loose = Character(c) == Character::Pitched || Character(c) == Character::Texture;
        if (common && silenceOk && d.rhythmicity <= (loose ? 0.6 : 0.35) && characterFits(Character(c), d)) { fit += std::string(" ") + characterName(Character(c)); ++fits[c]; }
      }
      ++windows;
      rows.push_back({d.silence, d.transientDensity, d.flicker, d.drift, d.grain, d.harmonicity, d.pitchStability, d.noisiness, d.rhythmicity, d.pitchHold, d.lull, d.voiced});
      if (!quiet)
        std::printf("%6.1f %5.2f %6.2f %5.2f %5.2f %5.2f %5.2f %5.2f %5.2f %5.3f %4.2f %4.0f |%s%s\n", t, d.silence, d.transientDensity, d.flicker, d.drift, d.grain,
                    d.harmonicity, d.pitchStability, d.noisiness, d.flatness, d.rhythmicity, d.rmsDB, fit.c_str(),
                    speech > 0.68 ? " (speech)" : d.rhythmicity > 0.35 ? " (beat)" : "");
    }
    if (!rows.empty()) {
      double med[12];
      for (int k = 0; k < 12; ++k) {
        std::vector<double> col; for (auto &r : rows) col.push_back(r[size_t(k)]);
        std::nth_element(col.begin(), col.begin() + long(col.size() / 2), col.end());
        med[k] = col[col.size() / 2];
      }
      std::printf("   median: sil %.2f on %.2f fl %.2f dr %.2f grain %.2f harm %.2f ps %.2f noisy %.2f rhy %.2f hold %.2f lull %.2f voiced %.2f\n", med[0], med[1], med[2], med[3], med[4], med[5], med[6], med[7], med[8], med[9], med[10], med[11]);
    }
    std::printf("   share:");
    for (int c = 1; c < int(Character::Count); ++c) std::printf(" %s %d%%", characterName(Character(c)), windows ? 100 * fits[c] / windows : 0);
    std::printf("\n");
  }
  return 0;
}
