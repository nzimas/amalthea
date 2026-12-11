// SPACE's data: what SpaceFields itself carries (its IRs, input noise, LFO shapes, saturation curves). It is never in
// this source or a public build: tools/space_extract.py takes it from the copy installed on the owner's Mac and the
// installer copies it to the Brick (/mnt/SDCARD/AMALTHEA/SPACE). Without it SPACE is not offered.
#pragma once
#include "engine.hpp"
#include <string>
#include <vector>
namespace sf {

constexpr int kIrCount = 57;
const char *irName(int index);   // SPACE's "ir" values: the plug-in's library in its order
int irIndex(const std::string &name);   // -1: not in it

struct Data {
    bool ok = false;
    std::string dir;
    std::vector<int16_t> lfo[4], noise;
    std::vector<float> satur;   // 3 x 16385
    long irFrames[kIrCount] = {};
    LfoTable lfoTable[4];
    NoiseSample noiseSample;
    Resources resources(bool sharedConvol) const;
};
// Loaded once (any thread; the first call reads the files): from $AMALTHEA_SPACE_DATA, else the Brick's folder.
const Data &data();
// IR `index` as the plug-in loads it (int32 * 2^-31, at most 18 s). False: no data, or no such IR.
bool loadIr(int index, std::vector<float> &L, std::vector<float> &R);

}  // namespace sf
