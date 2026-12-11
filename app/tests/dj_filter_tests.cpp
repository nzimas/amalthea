// The Brick Pro's DJ filter: neutral is untouched, the low pass, band pass and high pass do what they say,
// the knob turns the right way and finds neutral again.
#include "dj_filter.hpp"
#include <cmath>
#include <cstdio>
#include <vector>
using namespace amalthea;

static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

// a sine through the filter at `value`, after it has settled: its RMS gain
static float gain(float value, float hz) {
  DjFilter f;
  std::vector<float> b(512 * 2);
  double ph = 0;
  float in = 0, out = 0;
  for (int block = 0; block < 200; ++block) {
    for (int i = 0; i < 512; ++i) { const float x = float(std::sin(ph)); ph += 2 * M_PI * hz / 44100; b[i * 2] = b[i * 2 + 1] = x; }
    std::vector<float> dry = b;
    f.process(b.data(), 512, 2, value);
    if (block >= 150) for (int i = 0; i < 1024; ++i) { in += dry[i] * dry[i]; out += b[i] * b[i]; }
  }
  return std::sqrt(out / in);
}

int main() {
  { // neutral: bit for bit
    DjFilter f; std::vector<float> b(256 * 2), d;
    for (size_t i = 0; i < b.size(); ++i) b[i] = std::sin(float(i) * .1f);
    d = b; f.process(b.data(), 256, 2, 0.f);
    CHECK(b == d);
  }
  CHECK(std::fabs(gain(-1, 25) - 1) < 0.5f);    // low pass closed: the lows pass
  CHECK(gain(-1, 5000) < 0.01f);                // and the highs are gone
  CHECK(gain(-0.5f, 300) > 0.7f && gain(-0.5f, 8000) < 0.1f);
  CHECK(gain(1, 100) < 0.01f);                  // high pass: the lows gone
  CHECK(gain(1, 12000) > 0.6f);                 // the highs pass
  CHECK(gain(0.5f, 50) < 0.05f && gain(0.5f, 15000) < 0.1f && gain(0.5f, 600) > 0.4f);   // band pass
  { // settled, it is finite everywhere and loud nowhere
    for (float v = -1; v <= 1; v += 0.125f) for (float hz : {40.f, 400.f, 4000.f}) { const float g = gain(v, hz); CHECK(std::isfinite(g) && g < 4); }
  }
  { // the knob: counter-clockwise goes low, clockwise high, neutral in between
    DjKnob k;
    auto turn = [&](float turns) {   // in small steps along the rim
      const int steps = int(std::fabs(turns) * 72);
      float a = std::atan2(k.y, k.x);
      if (!k.valid) { a = 0; k.move(1, 0); }
      for (int i = 0; i < steps; ++i) { a += float(turns > 0 ? 1 : -1) * 2 * float(M_PI) / 72; k.move(std::cos(a), std::sin(a)); }
    };
    turn(0.25f); CHECK(k.value() < 0);          // a quarter turn counter-clockwise: low pass
    turn(-0.25f); CHECK(k.value() == 0);        // back: neutral
    turn(-0.5f); CHECK(k.value() > 0.2f);       // clockwise: high side
    turn(-3); CHECK(k.value() == 1);            // stops at the end
    turn(6); CHECK(k.value() == -1);
    k.move(0, 0); turn(0.1f);                   // let go: it holds its value
    CHECK(k.value() < -0.9f);
  }
  std::printf(failures ? "dj_filter: %d failures\n" : "dj_filter: ok\n", failures);
  return failures != 0;
}
