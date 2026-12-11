// SPACE's data loader (space_data.hpp).
#include "space_data.hpp"
#include "satur.hpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <mutex>
#include <sstream>
namespace sf {
namespace {
const char *const kIrs[kIrCount] = {
    "Alpha centauri", "Andromeda", "Astral meadows", "Blue ocean", "Borealis base", "Capella nebula", "Cosmosis",
    "Creon X8BQ", "Deep sea", "Delta aquarii", "Enchanted experience", "Epsilon forest", "Genesis", "Glass castle",
    "Grain cloud", "Grim echo", "Hurricane galaxy", "Hyperion", "Icicle nebula", "In a galaxy far away",
    "Infinity station", "Long canyon", "Neverland space", "Phyria Z3O", "Power dome", "Proxima orion",
    "Sancus station", "Starfields", "Another space", "Boson visualizer", "Brown dwarf", "Cold fusion", "Cosmic rays",
    "Cygnus zeta", "Deformation collider", "Doppler effect", "Electromagnetic disrupter", "Event horizon",
    "Falling clouds", "Geomagnetic storm", "Heliopause", "Interstellar dust", "Iris cloud", "Microwave radiation",
    "Monolith of time", "Neutrino scanner", "Nuclear power", "Orion star system", "Pattern attractor",
    "Quantum cloud", "Sea of probability", "Sensory deprivation", "Solar wind", "Tachyon impulses",
    "Velocity reflector", "X-ray repeater", "Zeta ophiuchi"};

bool slurp(const std::string &path, std::vector<char> &out) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    out.assign(std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>());
    return true;
}
bool s16(const std::string &path, std::vector<int16_t> &out) {
    std::vector<char> b;
    if (!slurp(path, b) || b.size() < 2) return false;
    out.resize(b.size() / 2);
    std::memcpy(out.data(), b.data(), out.size() * 2);
    return true;
}
std::string folder() {
    if (const char *e = std::getenv("AMALTHEA_SPACE_DATA")) return e;
    return "/mnt/SDCARD/AMALTHEA/SPACE";
}
Data load() {
    Data d;
    d.dir = folder();
    std::vector<int16_t> raw;
    for (int k = 0; k < 4; ++k) {
        if (!s16(d.dir + "/lfo" + std::to_string(k) + ".s16", raw)) return d;
        d.lfo[k].resize(raw.size());
        makeNoiseTable(raw.data(), long(raw.size()), d.lfo[k].data());   // (the plug-in's own sample loader)
    }
    if (!s16(d.dir + "/noise.s16", raw)) return d;
    d.noise.resize(raw.size());
    makeNoiseTable(raw.data(), long(raw.size()), d.noise.data());
    std::vector<char> b;
    if (!slurp(d.dir + "/satur.f32", b) || b.size() != 3 * 16385 * 4) return d;
    d.satur.resize(3 * 16385);
    std::memcpy(d.satur.data(), b.data(), b.size());
    std::ifstream t(d.dir + "/irs.txt");
    std::string line;
    int n = 0;
    while (std::getline(t, line)) {
        const size_t tab = line.find('\t');
        if (tab == std::string::npos) continue;
        const int i = irIndex(line.substr(0, tab));
        if (i >= 0) { d.irFrames[i] = std::atol(line.c_str() + tab + 1); ++n; }
    }
    if (n != kIrCount) return d;
    for (int k = 0; k < 4; ++k) {
        d.lfoTable[k].data = d.lfo[k].data(); d.lfoTable[k].len = long(d.lfo[k].size());
        d.lfoTable[k].rate = 44100.0; d.lfoTable[k].baseFreq = 10.0f;
    }
    d.noiseSample.data = d.noise.data(); d.noiseSample.frames = long(d.noise.size());
    d.noiseSample.duration = double(d.noiseSample.frames) / 44100.0; d.noiseSample.fileRate = 44100.0;
    d.ok = true;
    return d;
}
}  // namespace

const char *irName(int i) { return i >= 0 && i < kIrCount ? kIrs[i] : ""; }
int irIndex(const std::string &name) {
    for (int i = 0; i < kIrCount; ++i) if (name == kIrs[i]) return i;
    return -1;
}

Resources Data::resources(bool sharedConvol) const {
    Resources r;
    r.lfo = lfoTable; r.nlfo = 4;
    r.noise = &noiseSample; r.nnoise = 1;
    r.sharedConvol = sharedConvol;
    return r;
}

const Data &data() {
    static Data d;
    static std::once_flag once;
    std::call_once(once, [] {
        d = load();
        if (d.ok) for (int m = 0; m < 3; ++m) gSaturCurves[m] = d.satur.data() + 16385 * m;
        // (the Data's vectors keep their buffers when moved: the tables point into them)
        if (d.ok) {
            for (int k = 0; k < 4; ++k) d.lfoTable[k].data = d.lfo[k].data();
            d.noiseSample.data = d.noise.data();
        }
    });
    return d;
}

bool loadIr(int index, std::vector<float> &L, std::vector<float> &R) {
    const Data &d = data();
    if (!d.ok || index < 0 || index >= kIrCount) return false;
    char name[16];
    std::snprintf(name, sizeof name, "/ir/%02d.s24", index);
    std::vector<char> b;
    if (!slurp(d.dir + name, b)) return false;
    const long frames = std::min<long>(long(b.size() / 6), 793800);
    L.resize(size_t(frames));
    R.resize(size_t(frames));
    const unsigned char *p = reinterpret_cast<const unsigned char *>(b.data());
    const float k = 0x1p-31f;
    for (long i = 0; i < frames; ++i, p += 6) {
        const int32_t l = int32_t(uint32_t(p[0]) << 8 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 24);
        const int32_t r = int32_t(uint32_t(p[3]) << 8 | uint32_t(p[4]) << 16 | uint32_t(p[5]) << 24);
        L[size_t(i)] = float(l) * k;
        R[size_t(i)] = float(r) * k;
    }
    return true;
}

}  // namespace sf
