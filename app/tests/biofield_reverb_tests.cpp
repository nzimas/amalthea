// SPDX-License-Identifier: GPL-3.0-or-later
// The master REVERB (docs/REVERB.md): bit for bit what the Biofield's program makes of the same sound, and how the bus behaves.
#include "biofield_reverb.hpp"
#include "core.hpp"
#include "vault_biofield_core.hpp"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <new>
#include <vector>
namespace whole {
#include "vault_biofield_core.inc"
}
static std::atomic<size_t> allocations{0};
void *operator new(size_t n) { ++allocations; if (auto p = std::malloc(n)) return p; throw std::bad_alloc(); }
void operator delete(void *p) noexcept { std::free(p); }
void operator delete(void *p, size_t) noexcept { std::free(p); }
using namespace amalthea;
static void check(bool ok, const char *what) { if (!ok) { fprintf(stderr, "FAIL: %s\n", what); std::exit(1); } }

// ---- the whole instrument, its second effect the reverb, playing notes
namespace {
using biofield::State;
void unpack(const uint32_t *from, size_t n, int *to) { for (size_t i = 0; i < n; ++i) if (from[i] >> 24) to += from[i] - (1u << 24); else *to++ = biofield::sx(from[i]); }
void turn(State &S) { S.half ^= 0x20; S.X[biofield::MX] = S.Y[biofield::MY] = 0; biofield::f_19d(S); }
void write(State &S, int number, int value) {
  char kept[offsetof(State, half)]; std::memcpy(kept, &S, sizeof kept); S.m0 = S.m1 = S.m2 = S.m3 = S.m4 = S.m5 = S.m6 = S.m7 = 0xffffff; S.x0 = 0; S.a = int64_t(value << 16) << 32; S.b = int64_t(number) << 32; S.X[0x76c] = 0xc0; biofield::f_831(S);
  std::memcpy(static_cast<void *>(&S), kept, sizeof kept);
}
void midi(State &S, std::initializer_list<int> m) { for (int b : m) { const int at = S.X[0x3b] & 0xffff; S.X[at] = biofield::sx(int64_t(b) << 16); S.X[0x3b] = 0x2f80 | ((at + 1) & 0x3f); } }
void exact() {
  static State first; unpack(whole::BiofieldX, std::size(whole::BiofieldX), first.X); unpack(whole::BiofieldY, std::size(whole::BiofieldY), first.Y); first.voices = 16; biofield::f_10b(first); for (int k = 0; k < 400; ++k) turn(first);
  const BiofieldReverb::Controls sets[] = {{}, {53, 64, 100, 127, 0, 100, 110}, {0, 0, 0, 0, 0, 0, 0}, {127, 127, 127, 127, 127, 127, 127}, {20, 100, 60, 70, 40, 30, 80}, {90, 10, 120, 110, 10, 64, 125}, {64, 64, 64, 64, 64, 64, 64}, {110, 90, 115, 30, 90, 127, 20}};
  static State S, own; long heard = 0;   // (own: the program's routine by itself, on the words the whole program gave it: the whole program writes over its output before a turn ends)
  int peak = 0;
  for (const auto &c : sets) {
    S = first; write(S, 144, 8); write(S, 145, 127); const int n[7][2] = {{2, c.size}, {3, c.shape}, {4, c.decay}, {7, c.lowpass}, {8, c.highpass}, {9, c.diffusion}, {10, c.damping}}; for (auto &q : n) write(S, 144 + q[0], q[1]); for (int k = 0; k < 600; ++k) turn(S);
    BiofieldReverb rv; rv.set(c); int out[32]; own = S; const int out0 = S.X[0x12];
    for (int k = 0; k < 9000; ++k) {   // three seconds and a quarter: chords, then what rings
      if (k < 5000 && k % 700 == 0) { midi(S, {0x90, 40 + k / 100 % 37, 110}); midi(S, {0x90, 64, 100}); } if (k % 700 == 350) { midi(S, {0x80, 40 + (k - 350) / 100 % 37, 64}); midi(S, {0x80, 64, 64}); }
      turn(S); rv.play(S.X + 0x640, out); std::copy(S.X + 0x640, S.X + 0x660, own.X + 0x640); own.m0 = own.m1 = own.m2 = own.m3 = own.m4 = own.m5 = own.m6 = own.m7 = 0xffffff; own.r0 = 0x640; own.r4 = 0x530; biofield::f_1f40(own);
      for (int i = 0; i < 32; ++i) { heard += out[i] != 0; peak = std::max(peak, std::abs(out[i])); if (out[i] != own.Y[out0 + i]) { fprintf(stderr, "set %d block %d word %d: %d, the program's %d\n", int(&c - sets), k, i, out[i], own.Y[out0 + i]); check(false, "the same words as the instrument's own reverb"); } }
      if (k % 500 == 499) check(S.X[0x530] == own.X[0x530] && !std::memcmp(S.Y + 0x10000, own.Y + 0x10000, 0x6000 * sizeof(int)) && !std::memcmp(S.Y + 0xc4c0, own.Y + 0xc4c0, 0x40 * sizeof(int)) && !std::memcmp(S.X + 0xc460, own.X + 0xc460, 0x84 * sizeof(int)), "and the whole program's reverb holds the same words in its memory");
    }
    check(!S.lost, "the program never strayed");
  }
  check(heard > 1000000 && peak > 20000, "there was something to compare"); printf("PASS: %d settings, every word the instrument's own (%ld heard, peak %.3f)\n", int(std::size(sets)), heard, peak / 8388608.);
}

// ---- the bus
std::vector<float> ring(const MasterSettings &s, double seconds, float level = .3f) {
  MasterReverb rv; rv.configure(s); std::vector<float> o(size_t(seconds * 44100) * 2); uint32_t z = 1; for (size_t i = 0; i < o.size() / 2; ++i) { float x = 0; if (i < 4410) { z = z * 1664525u + 1013904223u; x = float(int32_t(z)) / 2147483648.f * level; } rv.process(x, x, o[2 * i], o[2 * i + 1]); } return o;
}
double energy(const std::vector<float> &v, double a, double b) { double e = 0; for (size_t i = size_t(a * 44100) * 2; i < std::min(v.size(), size_t(b * 44100) * 2); ++i) e += double(v[i]) * v[i]; return e; }
size_t arrival(const std::vector<float> &v) { for (size_t i = 0; i < v.size(); ++i) if (std::fabs(v[i]) > 1e-4f) return i / 2; return v.size() / 2; }
void master() {
  MasterSettings s; const auto o = ring(s, 4); double ll = 0, rr = 0, lr = 0; for (size_t i = 0; i < o.size(); i += 2) { ll += o[i] * o[i]; rr += o[i + 1] * o[i + 1]; lr += o[i] * o[i + 1]; } check(energy(o, 0, 4) > 1 && std::fabs(lr / std::sqrt(ll * rr)) < .3, "wide");
  s.value(9, 5) = 0; const auto mono = ring(s, 1); for (size_t i = 0; i < mono.size(); i += 2) check(mono[i] == mono[i + 1], "WIDTH at 0 is mono"); s = MasterSettings{};
  s.value(9, 4) = 0; const size_t soon = arrival(ring(s, 3)); s.value(9, 4) = 100; const size_t late = arrival(ring(s, 3)); check(late - soon >= 44099 && late - soon <= 44101, "PREDELAY: up to one second"); s = MasterSettings{};
  for (int p : {2, 3}) { s.value(9, p) = 0; const double cut = energy(ring(s, 2), 0, 2); s.value(9, p) = 100; check(energy(ring(s, 2), 0, 2) > cut * 1.03, "LOW TONE and HIGH TONE"); s = MasterSettings{}; }
  float was = 0; int number = -1; for (int v = 0; v <= 100; ++v) { check(masterReverbSeconds(v) >= was && biofieldDecay(v) >= number, "DECAY only ever lengthens"); was = masterReverbSeconds(v); number = biofieldDecay(v); }
  for (int v : {20, 35, 50}) { s.value(9, 1) = uint8_t(v); const float t = masterReverbSeconds(v); const auto w = ring(s, t * .5 + 1); const double fall = 10 * std::log10(energy(w, .3, .5) / energy(w, .3 + t * .4, .5 + t * .4)); check(fall > 18 && fall < 30, "it rings as long as it says"); } s = MasterSettings{};
  MasterReverb rv; rv.configure(s); const size_t before = allocations.load(); uint32_t z = 5; float l = 0, r = 0, most = 0;
  for (int k = 0; k < 400; ++k) { for (int p = 1; p < 8; ++p) { z = z * 1664525u + 1013904223u; s.value(9, p) = uint8_t((z >> 20) % 101); } rv.configure(s); for (int i = 0; i < 256; ++i) { z = z * 1664525u + 1013904223u; rv.process(float(int32_t(z)) / 1073741824.f, i & 64 ? 2.f : -2.f, l, r); check(std::isfinite(l) && std::isfinite(r), "finite"); most = std::max({most, std::fabs(l), std::fabs(r)}); } } check(most < 15.1f, "bounded, whatever comes in");
  rv.process(NAN, INFINITY, l, r); for (int i = 0; i < 60000; ++i) { rv.process(0, 0, l, r); check(std::isfinite(l) && std::isfinite(r), "a broken input does not stay"); }
  s = MasterSettings{}; rv.configure(s); rv.clear(); check(allocations.load() == before, "nothing is allocated while it plays"); z = 1; for (size_t i = 0; i < 44100; ++i) { float x = 0; if (i < 4410) { z = z * 1664525u + 1013904223u; x = float(int32_t(z)) / 2147483648.f * .3f; } rv.process(x, x, l, r); check(l == o[2 * i] && r == o[2 * i + 1], "cleared, it is as new"); }
  // DECAY moved while it rings: no jump beyond what the ringing itself has
  auto turned = [](bool move) { MasterSettings q; MasterReverb v; v.configure(q); float a = 0, b = 0, last = 0, jump = 0; for (int i = 0; i < 88200; ++i) { v.process(i < 22050 ? .3f * std::sin(float(i) * .03f) : 0, 0, a, b); if (move && i > 30000 && i % 441 == 0) { q.value(9, 1) = uint8_t(30 + i / 441 % 20); v.configure(q); } if (i > 30000) jump = std::max(jump, std::fabs(a - last)); last = a; } return jump; };
  check(turned(true) < turned(false) * 1.6f + 1e-4f, "DECAY turned while it rings does not click"); printf("PASS: the bus (loudest %.2f)\n", double(most));
}
void sleep() {   // rung out, it is silent, and costs nothing
  for (int v : {0, 20, 35, 45}) { MasterSettings s; s.value(9, 1) = uint8_t(v); s.value(9, 4) = 100; const double t = masterReverbSeconds(v) * 2.2 + 4; const auto o = ring(s, t); check(energy(o, 1, 3) > 0, "it rang"); for (size_t i = o.size() - 8820; i < o.size(); ++i) check(o[i] == 0, "silent in the end"); }
  puts("PASS: it falls asleep");
}
}
int main(int c, char **v) { const char *part = c > 1 ? v[1] : ""; if (!std::strcmp(part, "exact")) exact(); else if (!std::strcmp(part, "master")) master(); else if (!std::strcmp(part, "sleep")) sleep(); else { exact(); master(); sleep(); } }
