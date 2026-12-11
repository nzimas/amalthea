// GAIN2 reference, written from spec/gain2.md. Compile with -ffp-contract=off.
#include "gain2.hpp"

namespace sf {

void Gain2::init(double rate) {
    sr = rate;
    dirty = false;
    in[0] = in[1] = out[0] = out[1] = 0;
    gain = 0;
}

void Gain2::reset() {
    in[0] = in[1] = out[0] = out[1] = 0;
    dirty = false;
}

void Gain2::prepare(double rate) {
    if (sr == rate) return;
    sr = rate;
    reset();
}

void Gain2::setControl(int i, float v) {
    if (i != 0 || gain == v) return;
    gain = v;
    dirty = true;
}

void Gain2::config(const char *name, float v) {
    if (!std::strcmp(name, "GAIN")) setControl(0, v);
}

void Gain2::process() {
    out[0] = in[0] * gain;
    out[1] = in[1] * gain;
}

}  // namespace sf
