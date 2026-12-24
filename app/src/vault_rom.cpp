// SPDX-License-Identifier: GPL-3.0-or-later
#include "vault_rom.hpp"
#include "studio.hpp"
#include "updater.hpp"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
namespace amalthea {
namespace {
using Bytes = std::vector<uint8_t>; namespace fs = std::filesystem;
#include "vault_rom_virus.inc"
#include "vault_rom_wavestation.inc"
std::string sum(const Bytes &b) { return update::sha256(std::string(b.begin(), b.end())); }
Bytes read(const fs::path &p) { std::ifstream f(p, std::ios::binary); return Bytes((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>()); }
std::vector<fs::path> sized(const std::string &folder, uintmax_t least, uintmax_t most) {   // plain files of a likely size, a few dozen at most
  std::vector<fs::path> v; std::error_code ec; for (fs::directory_iterator i(folder, ec), end; !ec && i != end && v.size() < 32; i.increment(ec)) { std::error_code e; const auto n = i->file_size(e); if (!e && i->is_regular_file(e) && n >= least && n <= most) v.push_back(i->path()); }
  std::sort(v.begin(), v.end()); return v;
}
// The delta: numbers of seven bits a byte. n / 3 bytes: n % 3 = 0 written here, 1 copied from the ROM, 2 from what was made before.
Bytes wake(const Bytes &rom, const uint8_t *d, size_t size, size_t whole, const char *want) {
  Bytes out; out.reserve(whole); size_t p = 0; bool good = true; auto number = [&] { size_t v = 0; for (int s = 0; s < 35; s += 7) { if (p >= size) { good = false; return size_t(0); } const uint8_t b = d[p++]; v |= size_t(b & 127) << s; if (b < 128) return v; } good = false; return size_t(0); };
  while (good && p < size) {
    const size_t q = number(), n = q / 3; if (!good || n > whole - out.size()) return {};
    if (q % 3 == 0) { if (n > size - p) return {}; out.insert(out.end(), d + p, d + p + n); p += n; continue; }
    const size_t at = number(); if (!good) return {}; if (q % 3 == 1) { if (at > rom.size() || n > rom.size() - at) return {}; out.insert(out.end(), rom.begin() + std::ptrdiff_t(at), rom.begin() + std::ptrdiff_t(at + n)); }
    else { if (at >= out.size()) return {}; for (size_t i = 0; i < n; ++i) out.push_back(out[at + i]); }
  }
  return good && out.size() == whole && sum(out) == want ? out : Bytes{};
}
// ---- Access's update: a MIDI file whose messages carry the flash memory, a byte in two halves
Bytes flash(const Bytes &d) {
  Bytes out; size_t p = 0; const size_t end = d.size(); if (end < 14 || std::memcmp(d.data(), "MThd", 4)) return out; p = 14;
  auto length = [&](size_t stop) { size_t v = 0; for (int i = 0; i < 4 && p < stop; ++i) { const uint8_t b = d[p++]; v = v << 7 | (b & 127); if (b < 128) break; } return v; };
  while (end - p >= 8 && !std::memcmp(&d[p], "MTrk", 4)) {
    const size_t n = size_t(d[p + 4]) << 24 | size_t(d[p + 5]) << 16 | size_t(d[p + 6]) << 8 | d[p + 7]; p += 8; const size_t stop = p + std::min(n, end - p); Bytes m; bool open = false; uint8_t running = 0;
    while (p < stop) {
      length(stop); if (p >= stop) break; const uint8_t s = d[p];
      if (s == 0xff) { p += 2; if (p > stop) break; const size_t k = length(stop); p += std::min(k, stop - p); }
      else if (s == 0xf0 || s == 0xf7) {
        ++p; const size_t k = std::min(length(stop), stop - p); if (s == 0xf0) { m.assign(1, 0xf0); open = true; } if (open) m.insert(m.end(), d.begin() + std::ptrdiff_t(p), d.begin() + std::ptrdiff_t(p + k)); p += k;
        if (open && m.back() == 0xf7) { open = false; if (m.size() > 11 && (m[5] == 0x57 || m[5] == 0x50)) for (size_t i = 8; i + 3 < m.size(); i += 2) out.push_back(uint8_t((m[i] & 15) | (m[i + 1] & 15) << 4)); }
      } else { if (s & 128) { running = s; ++p; } p += running >> 4 == 12 || running >> 4 == 13 ? 1 : 2; }
    }
    p = stop;
  }
  return out;
}
constexpr size_t Flash = 0x40000, Memory = 0x40000, Half = 0x20000, Low = 0xf00;
Bytes loaded(const Bytes &f) {   // what the flash memory puts into the processor's X, its Y below 0x20000 and its program's first part, 24 bits each, the lowest first
  std::vector<uint32_t> w; for (size_t i = 0; i < 5; ++i) { const size_t o = 0x18000 + i * 0x8000, n = (size_t(f[o + 1]) - 1) << 8 | f[o + 2]; if (!f[o + 1] || n * 3 + 3 > 0x8000) return {}; for (size_t k = 0; k < n; ++k) { const uint8_t *q = &f[o + 3 + 3 * k]; w.push_back(uint32_t(q[0]) << 16 | uint32_t(q[1]) << 8 | q[2]); } }
  Bytes m((Memory + Half + Low) * 3); auto put = [&](size_t at, uint32_t v) { for (int i = 0; i < 3; ++i) m[at * 3 + size_t(i)] = uint8_t(v >> 8 * i); };
  auto word = [&](uint32_t kind, size_t a, uint32_t v) { if (a >= Memory) return; if (a >= Half) put(a, v); else if (kind == 1) put(a, v); else if (kind == 2) put(Memory + a, v); else if (a < Low) put(Memory + Half + a, v); };
  if (w.size() < 2 || w[0] > w.size() - 2) return {}; size_t p = 2 + w[0]; while (p + 2 < w.size() && w[p] < 4) { const uint32_t c = w[p]; const size_t a = w[p + 1], n = w[p + 2]; p += 3; if (n > w.size() - p) return {}; for (size_t k = 0; k < n; ++k) { const uint32_t v = w[p + k]; if (c < 3) word(c, a + k, v); else { word(2, a + 2 * k, v >> 12); word(2, a + 2 * k + 1, v & 0xfff); } } p += n; }
  return m;
}
} // namespace

std::string vaultRomFolder(const char *name, const char *environment) {
  if (const char *e = std::getenv(environment)) return e;
  std::error_code ec; if (fs::exists("/dev/mmcblk1p1", ec)) { std::string status, root = studioCardRoot("", status); if (!root.empty()) return root + "/AMALTHEA/" + name; }   // (the card is mounted on demand, as GONG does)
  return std::string("/mnt/SDCARD/AMALTHEA/") + name;
}
std::vector<uint8_t> virusFromUpdate(const std::string &folder) {
  for (auto &p : sized(folder, 500000, 800000)) { auto f = flash(read(p)); if (f.size() < Flash) continue; f.resize(Flash); if (sum(f) != "9153c6d42e9b2c510e4223f478cddb524d2d74785e0834e60a6ea7fb29e653a4") continue;
    auto m = wake(loaded(f), VirusWake, sizeof VirusWake, 1199731, "34daad2d2c19cfbdcadacfb9366854d555e2b81975457c17a37ba1185d4c5411"); if (!m.empty()) return m; }
  return {};
}
bool wavestationFromRoms(const std::string &folder, WavestationRom &r) {
  static const char *const known[6] = {"0c6872fa22a96bef7cefe3ca966616422d91f4c7098ba19c3dd37197f1cea9b4", "2daa7c1fbcd376514176df5e542ba2e444b41050583c7fb450ad177d3091b53a",
    "89bbacc287f36e847d17d6ee79f938c9395645d2ccb37779fa607d9977738615", "d7bbb3481049d99cea91fbddaa04efb73f69f5f4227f4c3e17a4f8efca5f4fd2",
    "20dffb8a472abcdeb5c32428cbae18aca60e76b203b305a31fb99a9be67ba6bd", "c9900f7fe30e83256d43e165f4d346de9c371210de1bba07e08937c64f254c35"};
  const auto program = sized(folder, 0x20000, 0x20000), waves = sized(folder, 0x80000, 0x80000); if (program.size() < 2 || waves.size() < 4) return false;   // (nothing is read until there are enough)
  Bytes got[6]; for (auto *list : {&program, &waves}) for (auto &p : *list) { auto b = read(p); const auto s = sum(b); for (int i = 0; i < 6; ++i) if (s == known[i]) got[i] = std::move(b); }
  for (auto &g : got) if (g.empty()) return false;
  r.rom.resize(0x80000); for (size_t i = 0; i < 0x20000; ++i) { r.rom[2 * i] = got[0][i]; r.rom[2 * i + 1] = got[1][i]; } std::copy_n(r.rom.begin(), 0x40000, r.rom.begin() + 0x40000); for (int i = 0; i < 4; ++i) r.wave[i] = std::move(got[i + 2]);
  const auto m = wake(r.rom, WavestationWake, sizeof WavestationWake, 8192 + 131072 + 9448, "9bc3052cdf06826ec5a57ed64736dc7ec4f1dcbbb99fc817ee9451e014effe3d"); if (m.empty()) return false;
  r.first.assign(m.begin(), m.begin() + 8192); r.ram.assign(m.begin() + 8192, m.begin() + 8192 + 131072); r.start.assign(m.begin() + 8192 + 131072, m.end()); return true;
}
} // namespace amalthea
