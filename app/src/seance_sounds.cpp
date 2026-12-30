// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's recordings (seance.hpp): the pack inside the application, decoded a sound at a time, and what is measured of each.
#include "seance.hpp"
#include "seance_more.hpp"
#include "harvest_decode.hpp"
#include "vault_rom.hpp"
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
extern "C" { extern const unsigned char amalthea_seance_sounds[], amalthea_seance_sounds_end[]; }
#if defined(__APPLE__)
#define SEANCE_AT ".section __TEXT,__const\n"
#define SEANCE_NAME "_amalthea_seance_sounds"
#define SEANCE_AFTER ".text\n"
#else
#define SEANCE_AT ".pushsection .rodata\n"
#define SEANCE_NAME "amalthea_seance_sounds"
#define SEANCE_AFTER ".popsection\n"
#endif
__asm__(SEANCE_AT ".globl " SEANCE_NAME "\n.globl " SEANCE_NAME "_end\n.balign 16\n" SEANCE_NAME ":\n.incbin \"" SEANCE_SOUNDS "\"\n" SEANCE_NAME "_end:\n" SEANCE_AFTER);
namespace amalthea {
namespace {
struct Item { std::string name; size_t at = 0, bytes = 0; int key = 0, layer = 0; float raised = 0, seconds = 0; };
struct Set { std::string name; std::vector<Item> item; std::string file; };   // file: a pack's; none: inside the application
// "SEANCE1 <sounds>", a line a sound "<set>|<name>|<bytes>|<seconds>", an empty line, the sounds one after another
std::vector<Set> readPack() {
  std::vector<Set> all; const char *p = reinterpret_cast<const char *>(amalthea_seance_sounds), *const end = reinterpret_cast<const char *>(amalthea_seance_sounds_end); size_t at = 0;
  auto line = [&](std::string &s) { const char *q = static_cast<const char *>(std::memchr(p, '\n', size_t(end - p))); if (!q) return false; s.assign(p, q); p = q + 1; return true; };
  std::string s; if (!line(s) || s.compare(0, 8, "SEANCE1 ")) return {};
  while (line(s) && !s.empty()) {
    const size_t a = s.find('|'), b = s.find('|', a + 1), c = s.find('|', b + 1); if (a == std::string::npos || b == std::string::npos || c == std::string::npos) return {};
    const std::string set = s.substr(0, a); if (all.empty() || all.back().name != set) all.push_back({set, {}});
    const size_t bytes = size_t(std::strtoull(s.c_str() + b + 1, nullptr, 10)); all.back().item.push_back({s.substr(a + 1, b - a - 1), at, bytes}); at += bytes;
  }
  const size_t first = size_t(p - reinterpret_cast<const char *>(amalthea_seance_sounds)); if (at > size_t(end - p)) return {};
  for (auto &k : all) for (auto &i : k.item) i.at += first; return all;
}
const std::vector<Set> &sets() { static const std::vector<Set> k = readPack(); return k; }
// The packs on the card, one instrument each, in order of their names; only their lists are read here, once.
// "SEANCE2 <sounds>", a line a sound "<set>|<name>|<bytes>|<seconds>|<key>|<layer>|<dB>", an empty line, the sounds. One that is not whole is not there
bool readPack(const std::filesystem::path &path, Set &k) {
  std::error_code ec; const auto size = std::filesystem::file_size(path, ec); if (ec) return false; std::ifstream f(path, std::ios::binary); std::string s; if (!std::getline(f, s) || s.compare(0, 8, "SEANCE2 ")) return false;
  const long many = std::strtol(s.c_str() + 8, nullptr, 10); if (many < 1 || many > 512) return false; size_t at = 0; k = {}; k.file = path.string(); bool ended = false;
  while (std::getline(f, s)) {
    if (s.empty()) { ended = true; break; } if (s.size() > 256 || long(k.item.size()) >= many) return false; std::vector<std::string> w; std::istringstream l(s); for (std::string x; std::getline(l, x, '|');) w.push_back(x); if (w.size() != 7 || w[0].empty()) return false;
    if (k.name.empty()) k.name = w[0]; else if (k.name != w[0]) return false; Item i; i.name = w[1]; i.at = at; i.bytes = size_t(std::strtoull(w[2].c_str(), nullptr, 10)); if (!i.bytes || i.bytes > size) return false;
    i.seconds = std::clamp(std::strtof(w[3].c_str(), nullptr), 0.f, 20.f); i.key = std::clamp(int(std::strtol(w[4].c_str(), nullptr, 10)), 0, 127); i.layer = std::clamp(int(std::strtol(w[5].c_str(), nullptr, 10)), 0, 15); i.raised = std::clamp(std::strtof(w[6].c_str(), nullptr), -60.f, 90.f); at += i.bytes; k.item.push_back(std::move(i));
  }
  if (!ended || long(k.item.size()) != many) return false; const auto first = size_t(f.tellg()); if (first + at != size) return false; for (auto &i : k.item) i.at += first; return true;
}
const std::vector<Set> &packs() {
  static const std::vector<Set> k = [] {
    std::vector<std::filesystem::path> found; std::error_code ec; for (std::filesystem::directory_iterator i(vaultRomFolder("SEANCE", "SEANCE_PACKS"), ec), end; !ec && i != end; i.increment(ec)) { const auto n = i->path().filename().string(); if (i->path().extension() == ".snd" && n[0] != '.') found.push_back(i->path()); }   // (macOS leaves "._" files on a card)
    std::sort(found.begin(), found.end()); std::vector<Set> all; for (const auto &p : found) { Set s; if (!readPack(p, s)) continue; bool had = false; for (int n = 0; n < seanceFirstPack(); ++n) had |= s.name == seanceSetName(n); for (const auto &o : all) had |= o.name == s.name; if (!had) all.push_back(std::move(s)); }   // (sessions know a set by its name)
    return all; }();
  return k;
}
const Set *setAt(int s) { if (s >= 0 && s < int(sets().size())) return &sets()[size_t(s)]; const int k = s - seanceFirstPack(); return k >= 0 && k < int(packs().size()) ? &packs()[size_t(k)] : nullptr; }
void fft(std::vector<std::complex<float>> &a) {
  const size_t n = a.size(); for (size_t i = 1, j = 0; i < n; ++i) { size_t bit = n >> 1; for (; j & bit; bit >>= 1) j ^= bit; j ^= bit; if (i < j) std::swap(a[i], a[j]); }
  for (size_t len = 2; len <= n; len <<= 1) { const double w = -2 * M_PI / double(len); for (size_t k = 0; k < len / 2; ++k) { const std::complex<float> t(float(std::cos(w * double(k))), float(std::sin(w * double(k)))); for (size_t i = k; i < n; i += len) { const auto u = a[i], v = a[i + len / 2] * t; a[i] = u + v; a[i + len / 2] = u - v; } } }
}
}
int seanceSets() { return int(sets().size()); }
int seanceAllSets() { return seanceFirstPack() + int(packs().size()); }
const char *seanceSetName(int s) { if (seanceElectronic(s)) return seance_make::processName(s - seanceSets()); const auto *k = setAt(s); return k ? k->name.c_str() : ""; }
int seanceSetSounds(int s) { if (seanceElectronic(s)) return SeanceMadeSounds; const auto *k = setAt(s); return k ? int(k->item.size()) : 0; }
bool seanceSetItem(int s, int k, SeanceItem &i) { const auto *of = setAt(s); if (!of || k < 0 || k >= int(of->item.size())) return false; const auto &o = of->item[size_t(k)]; i = {o.name, o.key, o.layer, o.seconds, o.raised}; return true; }
void seanceMeasure(SeanceSound &s) {
  constexpr int Hop = 441; std::vector<float> e; for (int i = 0; i + Hop <= s.frames; i += Hop) { double q = 0; for (int k = 0; k < Hop * 2; ++k) { const double x = s.pcm[size_t(i * 2 + k)] / 32768.; q += x * x; } e.push_back(float(std::sqrt(q / (Hop * 2)))); }
  if (e.empty()) return; const float top = *std::max_element(e.begin(), e.end()); size_t first = 0; while (first < e.size() && e[first] < top * .5f) ++first; s.attack = float(first) * .01f;
  int most = 1; for (int16_t v : s.pcm) most = std::max(most, std::abs(int(v))); s.peak = float(most) / 32768;
  auto by = e; std::sort(by.rbegin(), by.rend()); const size_t third = std::max<size_t>(1, by.size() / 3); double q = 0; for (size_t i = 0; i < third; ++i) q += double(by[i]) * by[i]; s.loud = std::max(.002f, float(std::sqrt(q / double(third))));
  constexpr size_t N = 16384; std::vector<std::complex<float>> a(N); const int from = std::clamp(int((s.attack + .04f) * 44100), 0, std::max(0, s.frames - int(N)));
  for (size_t i = 0; i < N; ++i) { const size_t at = size_t(from) + i; const float w = .5f - .5f * float(std::cos(2 * M_PI * double(i) / N)); a[i] = at < size_t(s.frames) ? w * float(s.pcm[at * 2] + s.pcm[at * 2 + 1]) / 65536.f : 0.f; }
  fft(a); std::vector<float> m(N / 2); for (size_t i = 0; i < N / 2; ++i) m[i] = std::abs(a[i]); std::vector<SeancePartial> found;
  for (size_t i = 20; i + 3 < 3000; ++i) if (m[i] > m[i - 1] && m[i] >= m[i + 1] && m[i] > m[i - 2] && m[i] >= m[i + 2]) { const float l = std::log(m[i - 1] + 1e-9f), c = std::log(m[i] + 1e-9f), r = std::log(m[i + 1] + 1e-9f), d = l - 2 * c + r; found.push_back({(float(i) + (d < 0 ? .5f * (l - r) / d : 0)) * 44100.f / float(N), m[i]}); }
  std::sort(found.begin(), found.end(), [](const SeancePartial &x, const SeancePartial &y) { return x.level > y.level; }); s.partials.clear();
  for (const auto &p : found) { bool near = false; for (const auto &k : s.partials) near |= std::fabs(std::log2(p.hz / k.hz)) < .07f; if (!near) s.partials.push_back({p.hz, p.level / found[0].level}); if (s.partials.size() == 12) break; }
  // its pitch: what most of its strength is a harmonic of; the higher of two that explain it as well
  double all = 0; for (const auto &p : s.partials) all += p.level; float best = .72f; s.pitch = 0;
  for (size_t i = 0; i < std::min<size_t>(5, s.partials.size()); ++i) for (int h = 1; h <= 5; ++h) { const float f = s.partials[i].hz / float(h); if (f < 30 || f > 3000) continue; double fits = 0; for (const auto &p : s.partials) { const float n = p.hz / f, whole = std::round(n); if (whole >= 1 && whole <= 14 && std::fabs(n - whole) < .035f * std::min(whole, 3.f)) fits += p.level; } const float score = float(fits / std::max(1e-9, all)) - .05f * float(h - 1); if (score > best) { best = score; s.pitch = f; } }
}
std::shared_ptr<const SeanceSound> seanceDecode(int set, int sound) {
  const auto *of = setAt(set); if (!of || sound < 0 || sound >= int(of->item.size())) return nullptr; const auto &k = *of; const auto &i = k.item[size_t(sound)];
  std::string bytes; if (k.file.empty()) bytes.assign(reinterpret_cast<const char *>(amalthea_seance_sounds) + i.at, i.bytes);
  else { std::ifstream f(k.file, std::ios::binary); bytes.resize(i.bytes); if (!f.seekg(std::streamoff(i.at)) || !f.read(bytes.data(), std::streamsize(i.bytes))) return nullptr; }   // (the card is gone: it is not there)
  harvest::Pcm pcm; std::string why; if (!harvest::decodeWebmOpus(bytes, 0, k.file.empty() ? 12 : 20, pcm, why, 2400) || !pcm.channels || !pcm.frames()) return nullptr;
  auto s = std::make_shared<SeanceSound>(); s->set = k.name; s->name = i.name; const auto l = harvest::resample(pcm, 0, 44100), r = pcm.channels > 1 ? harvest::resample(pcm, 1, 44100) : l; s->frames = int(std::min(l.size(), r.size())); s->pcm.resize(size_t(s->frames) * 2);
  for (int f = 0; f < s->frames; ++f) { s->pcm[size_t(f * 2)] = int16_t(std::lround(std::clamp(l[size_t(f)], -1.f, 1.f) * 32767)); s->pcm[size_t(f * 2 + 1)] = int16_t(std::lround(std::clamp(r[size_t(f)], -1.f, 1.f) * 32767)); }
  seanceMeasure(*s); if (i.key) { s->key = i.key; s->pitch = 440 * std::exp2(float(i.key - 69) / 12); } s->layer = i.layer; s->raised = i.raised; return s;   // (a pack says what note it is: nothing to guess)
}
} // namespace amalthea
