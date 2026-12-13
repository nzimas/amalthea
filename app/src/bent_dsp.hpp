#pragma once
// BENT: a circuit-bent filter after Sinevibes' Malfunction 3 (its audio processing, translated from the installed
// Audio Unit by the study in ~/development/malfunction-dsp-research; 20 renders matched sample for sample). Two
// coupled states at four times the rate, reset when they overflow (mode A both at once, B each by itself), a level gate,
// a multimode filter of one to four stages, two LFOs (the bend's cutoff, the filter's), a dry/wet blend full on both
// at its middle. Planar channels (1 .. 8, pairs share a gate). Its own file so any engine or module can carry one;
// MEKANOS's rows are the first (docs/DRUMATIC.md, BENT). Built with floating-point contraction off (CMakeLists.txt).

#include <array>
#include <limits>

namespace amalthea {

enum class BentFilter { bypass, lowPass, highPass, bandPass, notch, peaking };

struct BentLfo {
  float depthPercent = 0.f;
  float frequencyHz = 0.9999990463256836f;
  float stereoDegrees = 0.f;
  int numerator = 1;
  int denominator = 4;
  int waveform = 0;
  bool sync = true;
  bool operator==(const BentLfo &o) const {
    return depthPercent == o.depthPercent && frequencyHz == o.frequencyHz && stereoDegrees == o.stereoDegrees && numerator == o.numerator
        && denominator == o.denominator && waveform == o.waveform && sync == o.sync;
  }
};

struct BentPatch {
  float bendHz = 2500.f;
  float bendResonancePercent = 50.f;
  float gateDb = -60.f;
  float levelPercent = 50.f;
  bool bendB = false;
  float filterHz = 20000.f;
  float filterResonancePercent = 20.f;
  BentFilter filter = BentFilter::lowPass;
  int stages = 2;
  float mixPercent = 100.f;
  BentLfo bendLfo;
  BentLfo filterLfo;
  bool operator==(const BentPatch &o) const {
    return bendHz == o.bendHz && bendResonancePercent == o.bendResonancePercent && gateDb == o.gateDb && levelPercent == o.levelPercent
        && bendB == o.bendB && filterHz == o.filterHz && filterResonancePercent == o.filterResonancePercent && filter == o.filter
        && stages == o.stages && mixPercent == o.mixPercent && bendLfo == o.bendLfo && filterLfo == o.filterLfo;
  }
};

struct BentTransport {
  double bpm = 120.0;
  double quarterNote = std::numeric_limits<double>::quiet_NaN();
};

class BentDsp {
public:
  bool prepare(double rate, int channels) noexcept;
  void reset() noexcept;
  void render(float *const *audio, int frames, const BentPatch &patch,
              BentTransport transport = {}) noexcept;

private:
  struct Stage {
    float low = 0.f;
    float band = 0.f;
  };
  struct OversampleFilter {
    std::array<Stage, 4> stage{};
    std::array<float, 4> run(const std::array<float, 4> &input, float g) noexcept;
  };
  struct Channel {
    OversampleFilter up;
    OversampleFilter down;
    std::array<Stage, 4> filter{};
    float x = 0.f;
    float y = 0.f;
    float circuit(float input, float g, float k, float damping, bool modeB) noexcept;
    float multimode(float input, float g, float r, BentFilter mode, int stages) noexcept;
  };
  struct Gate {
    float env = 0.f;
    float counter = 0.f;
    int state = 0;
    float step(float input, float threshold, float attack, float hold, float release) noexcept;
  };
  struct Lfo {
    float phase = 0.f;
    std::array<Stage, 2> lag{};
    bool initialized = false;
    std::array<float, 2> step(int waveform, float frequency, float spread, float invRate,
                              float smooth) noexcept;
  };
  struct Parameters {
    float bend, resonance, gate, level, filter, filterResonance, mix;
    std::array<float, 2> depth, frequency, spread;
    void approach(const Parameters &target, float coefficient) noexcept;
  };

  static constexpr int TableSize = 2048;
  std::array<float, TableSize> tangent_{};
  std::array<Channel, 8> channels_{};
  std::array<Gate, 4> gates_{};
  std::array<Lfo, 2> lfos_{};
  Parameters parameters_{};
  bool snapParameters_ = false;
  int count_ = 0;
  float sampleRate_ = 0.f;
  float invRate_ = 0.f;
  float resample_ = 0.f;
  float bendScale_ = 0.f;
  float parameterLag_ = 0.f;
  float lfoLag_ = 0.f;
  float hold_ = 0.f;
};

// The 24 factory settings (bent_presets.inc), with our names; held by place, so append only.
int bentPresets();
const char *bentPresetName(int preset);
BentPatch bentPreset(int preset);

} // namespace amalthea
