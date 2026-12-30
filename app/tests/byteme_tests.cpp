// BYTEME: the generator against Relic Waves' own (docs/BYTEME-DECODE.md 4.6, checked there against the app's bytecode),
// BITSTREAM's passes, the voice and the RELIC FX bus.
#include "byteme.hpp"
#include "rhythm_distance.hpp"
#include "rhythm_shape.hpp"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace amalthea;
static int failures = 0;
static void check(bool b, const char *m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m); ++failures; } }
static uint32_t crc32(const void *data, size_t n) {
  const uint8_t *b = static_cast<const uint8_t *>(data);uint32_t c = ~0u;
  for (size_t i = 0; i < n; ++i) { c ^= b[i]; for (int j = 0; j < 8; ++j) c = (c >> 1) ^ (0xedb88320u & -(c & 1)); }
  return ~c;
}
struct Vec { int alg, N, rate, lt, ls, ll;uint32_t crc; };
int main() {
  // ---- code 1234ABCD, ALGORITHM RANDOM: every pad's length, rate, loop and PCM (CRC-32) as the app makes them
  const Vec random[12] = {{2, 3202, 8810, 2, 23, 3179, 0x5CD10B1A}, {1, 32768, 18434, 1, 0, 29492, 0x70BFD98B}, {2, 4169, 9170, 2, 0, 4144, 0xD85ACDDF},
                          {2, 40497, 22685, 1, 0, 32398, 0xC2C38D73}, {2, 13994, 12825, 2, 20, 13855, 0x9012279D}, {1, 65536, 27661, 1, 0, 65536, 0x7CFA233D},
                          {2, 15064, 13223, 2, 0, 14991, 0xE2B2ACE6}, {1, 2048, 8018, 1, 0, 1844, 0x26C4384B}, {2, 23433, 16336, 2, 207, 23141, 0x166D2579},
                          {0, 1078, 8020, 2, 6, 1070, 0xFA99C3A0}, {2, 33749, 20174, 2, 141, 33370, 0x9D3F8A59}, {0, 29252, 18501, 2, 287, 28965, 0xC4FEFC43}};
  int exact = 0, close = 0;
  for (int pad = 0; pad < 12; ++pad) {
    ByteSound s;byteGenerate(s, 0x1234ABCDu, BaRandom, pad);
    const auto &v = random[pad];
    const bool shape = s.alg == v.alg && int(s.pcm.size()) == v.N && s.rate == v.rate && s.loopType == v.lt && s.loopStart == v.ls && s.loopLen == v.ll;
    check(shape, "RANDOM: every pad's algorithm, length, rate and loop as Relic Waves'");
    if (!shape) fprintf(stderr, "  pad %d: alg %d N %zu rate %d lt %d ls %d ll %d\n", pad, s.alg, s.pcm.size(), s.rate, s.loopType, s.loopStart, s.loopLen);
    const uint32_t c = crc32(s.pcm.data(), s.pcm.size() * 2);
    if (c == v.crc) ++exact;
    else { ++close; fprintf(stderr, "  pad %d crc %08X want %08X\n", pad, c, v.crc); }
  }
  check(exact == 12 && !close, "RANDOM: every pad bit-exact");
  // ---- forced FRACTAL (no libm at all): every pad bit-exact
  const uint32_t fractal[12] = {0x8F16768D, 0xB7833252, 0xE1CCC8EA, 0x0F954C7A, 0x678E7923, 0xA1B8EF24, 0x4673BD25, 0x55AB192C, 0x24CDA82F, 0xA9748635, 0x52C49D19, 0x1291AAB8};
  const int fractalN[12] = {14418, 33649, 61297, 4206, 15736, 35688, 64058, 4862, 17113, 37783, 1030, 5581};
  for (int pad = 0; pad < 12; ++pad) {
    ByteSound s;byteGenerate(s, 0x1234ABCDu, BaFractal, pad);
    check(int(s.pcm.size()) == fractalN[pad], "FRACTAL: the pad's length");
    const uint32_t c = crc32(s.pcm.data(), s.pcm.size() * 2);
    check(c == fractal[pad], "FRACTAL: every pad bit-exact");
    if (c != fractal[pad]) fprintf(stderr, "  pad %d crc %08X want %08X\n", pad, c, fractal[pad]);
  }
  // ---- forced SPECTRUM and FM: bit-exact too (sin and cos correctly rounded to float32)
  const uint32_t spectrum[12] = {0xEDB54D8D, 0x7EE8CDCD, 0x8D73FB51, 0x31EE7678, 0x94357377, 0xB524CD1E, 0x0B0B197B, 0x2C9CDCEB, 0x1316C62F, 0x6DBC95FA, 0x7AA887DF, 0x13499297};
  const uint32_t fm[12] = {0x8C80D860, 0xDA9C0361, 0x8C0D6678, 0xC5596BE2, 0x716C41FB, 0x4D5537D3, 0xBB06F065, 0x093E26DC, 0x10D594FB, 0x3673E019, 0xCF7DBCC6, 0x4705F477};
  for (int pad = 0; pad < 12; ++pad) {
    ByteSound a, b;byteGenerate(a, 0x1234ABCDu, BaSpectrum, pad);byteGenerate(b, 0x1234ABCDu, BaFm, pad);
    check(crc32(a.pcm.data(), a.pcm.size() * 2) == spectrum[pad], "SPECTRUM: every pad bit-exact");
    check(crc32(b.pcm.data(), b.pcm.size() * 2) == fm[pad], "FM: every pad bit-exact");
  }
  { ByteSound s;byteGenerate(s, 0x1234ABCDu, BaSpectrum, 1);int peak = 0;for (auto x : s.pcm) peak = std::max(peak, std::abs(int(x)));
    check(int(s.pcm.size()) == 65536 && peak == 0, "SPECTRUM pad 2 of 1234ABCD is silent, as it is in the app"); }
  { // how long a kit takes (the worker makes it, never the audio)
    const auto t0 = std::chrono::steady_clock::now();
    for (int pad = 0; pad < 12; ++pad) { ByteSound s;byteGenerate(s, 0xC0FFEEu, BaRandom, pad); }
    fprintf(stderr, "a RANDOM kit of 12 made in %.1f ms\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
  }

  // ---- BITSTREAM
  BytePatch p;byteDraw(p, 1234, 0);
  check(p.code != 0 && p.seed != 0, "a drawn row has a code and a rhythm");
  for (int g = 0; g < ByteGens; ++g) {
    p.v[YpGen] = int16_t(g);
    for (int groove = 0; groove < ByteGrooves; ++groove) {
      p.v[YpForm] = int16_t(groove);
      for (uint32_t sd : {11u, 222u, 3333u}) {
        p.seed = sd;
        const auto lo = bytePassAt(p, 0, .1f), mid = bytePassAt(p, 0, .5f), hi = bytePassAt(p, 0, 1.f);
        if (!(lo.count < hi.count && mid.count <= hi.count + 2)) fprintf(stderr, "gen %d groove %d seed %u: %d %d %d\n", g, groove, sd, lo.count, mid.count, hi.count);
        check(lo.count < hi.count && mid.count <= hi.count + 2, "more DENSITY, more hits");
        check(lo.count >= 1 && lo.hit[0].pos == 0 && lo.hit[0].role == BrKick, "the kick on the one, always");
        // 100 %: never a straight row of sixteenths; the gaps between the hits vary
        float gmin = 99, gmax = 0;for (int i = 1; i < hi.count; ++i) { const float gap = hi.hit[size_t(i)].pos - hi.hit[size_t(i - 1)].pos; gmin = std::min(gmin, gap); gmax = std::max(gmax, gap); }
        check(gmax > gmin * 1.9f, (std::string("DENSITY 100 %: the gaps vary (") + byteGrooveName(groove) + ")").c_str());
        for (int i = 0; i < hi.count; ++i) check(hi.hit[size_t(i)].role != BrRoll, "RATCHETS off: no rolls");
        for (int i = 0; i + 1 < mid.count; ++i) check(mid.hit[size_t(i)].pos < mid.hit[size_t(i + 1)].pos && mid.hit[size_t(i)].pos < float(mid.length), "the hits in time, inside the loop");
        for (int i = 0; i < mid.length; ++i) check(mid.first[size_t(i)] <= mid.first[size_t(i + 1)], "each step's hits");
      }
    }
    p.v[YpForm] = 0;p.seed = 1234;
    { int off = 0;p.v[YpA] = 80;for (uint32_t sd = 1; sd < 30; ++sd) { p.seed = sd; const auto a = bytePassAt(p, 0, .5f); for (int i = 0; i < a.count; ++i) off += a.hit[size_t(i)].pos != std::floor(a.hit[size_t(i)].pos); }
      check(off > 30, "SPLIT: hits off the sixteenths (triplets, 32nds, off-beats)"); p.v[YpA] = 40; }
    { int rolls = 0;for (uint32_t sd = 1; sd < 30; ++sd) { p.seed = sd; const auto a = bytePassAt(p, 0, .5f, 1.f); for (int i = 0; i < a.count; ++i) rolls += a.hit[size_t(i)].role == BrRoll; }
      check(rolls > 10, "RATCHETS on: drill rolls"); }
    p.seed = 1234;
    p.v[YpEvolve] = 0;
    auto same = [](const BytePass &a, const BytePass &b) { if (a.count != b.count || a.hits != b.hits) return false; for (int i = 0; i < a.count; ++i) if (a.hit[size_t(i)].pos != b.hit[size_t(i)].pos || a.hit[size_t(i)].state != b.hit[size_t(i)].state) return false; return true; };
    check(same(bytePassAt(p, 0, .4f), bytePassAt(p, 1, .4f)) && same(bytePassAt(p, 0, .4f), bytePassAt(p, 3, .4f)), "EVOLVE 0: every pass the same");
    p.v[YpEvolve] = 60;p.v[YpLoop] = 2;
    check(same(bytePassAt(p, 0, .4f), bytePassAt(p, 4, .4f)) && same(bytePassAt(p, 1, .4f), bytePassAt(p, 5, .4f)), "LOOP 4: the loop starts over every 4 passes");
    { int moved = 0;for (uint32_t sd = 1; sd < 20; ++sd) { p.seed = sd; moved += !same(bytePassAt(p, 0, .4f), bytePassAt(p, 3, .4f)); }
      check(moved >= 12, "EVOLVE: the passes of a phrase differ, the last one a fill"); }
  }
  { // X held: a really new rhythm, every time
    BytePatch r;byteDraw(r, 77, 4);HolosFeel f;int fails = 0;
    for (int i = 0; i < 40; ++i) { const uint32_t was = byteHits(r, feelBreakShare(f.density));byteDrawRhythm(r, 1000 + i, &f);if (rhythmDistance(was, byteLength(r), byteHits(r, feelBreakShare(f.density)), byteLength(r)) < RhythmNew) ++fails; }
    check(fails <= 2, "X held: at least half the hits move (nearly always)");
  }
  { // the STATE sources
    BytePatch r;byteDraw(r, 5, 2);r.v[YpSource] = BsSteps;for (int i = 0; i < ByteLoopMax; ++i) r.step[size_t(i)].state = int8_t(i % ByteStates);
    auto a = bytePassAt(r, 0, .5f);bool ok = true;for (int i = 0; i < a.length; ++i) ok &= a.state[size_t(i)] == i % ByteStates;
    check(ok, "SOURCE STEPS: each step its own STATE");
    r.v[YpSource] = BsGray;r.step[3].lock = true;r.step[3].state = 6;a = bytePassAt(r, 0, .5f);
    check(a.state[3] == 6, "a locked step keeps its STATE whatever the SOURCE");
    check(a.state[2] == (0x2 ^ 1), "SOURCE GRAY: the Gray code of the step's count");
  }

  // ---- the voice: plays on the clock, with a kit
  {
    BytePatch r;byteDraw(r, 99, 0);r.v[YpAlg] = BaFm;
    ByteKit kit;for (int k = 0; k < BytePads; ++k) { auto s = std::make_shared<ByteSound>();byteGenerate(*s, bytePadCode(r, k), r.v[YpAlg], k);kit.pad[size_t(k)] = s; }
    ByteVoice v;ByteCtx c;c.running = true;c.bpm = 120;c.density = .5f;c.kit = &kit;
    float out[1024], rv[1024], ec[1024];double peak = 0, energy = 0, sends = 0;int hits = 0;
    const auto t0 = std::chrono::steady_clock::now();
    for (int b = 0; b < 44100 * 4 / 256; ++b) {
      c.frame = b * 256.0;v.render(r, c, out, rv, ec, 256);hits += v.sig.hits;
      for (int f = 0; f < 512; ++f) { peak = std::max(peak, double(std::fabs(out[f]))); energy += out[f] * out[f]; sends += std::fabs(rv[f]) + std::fabs(ec[f]); check(std::isfinite(out[f]), "the row stays finite"); }
    }
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    fprintf(stderr, "4 s of one BYTEME row rendered in %.1f ms (%d hits, peak %.2f)\n", ms, hits, peak);
    check(hits >= 8 && energy > 1 && peak <= 1.0001, "the row plays its hits, bounded by the saturator");
    check(sends > 0, "and sends to the RELIC FX bus");
    ByteFx fx;float ret[512] = {};double tail = 0;
    for (int b = 0; b < 200; ++b) { std::fill(ret, ret + 512, 0.f);if (b < 20) { c.frame += 256; v.render(r, c, out, rv, ec, 256); } else { std::fill(rv, rv + 512, 0.f); std::fill(ec, ec + 512, 0.f); }
      fx.render(rv, ec, ret, 256, 50, 30); for (float x : ret) { tail += std::fabs(x); check(std::isfinite(x) && std::fabs(x) <= 1.0001f, "the bus stays finite and bounded"); } }
    check(tail > 0, "the RELIC FX bus answers (reverb and echo)");
  }
  { // the TRIGGER button sounds the selected pad
    BytePatch r;byteDraw(r, 3, 1);ByteKit kit;for (int k = 0; k < BytePads; ++k) { auto s = std::make_shared<ByteSound>();byteGenerate(*s, bytePadCode(r, k), BaFractal, k);kit.pad[size_t(k)] = s; }
    ByteVoice v;ByteCtx c;c.kit = &kit;float out[1024], rv[1024], ec[1024];
    v.render(r, c, out, rv, ec, 256);c.trigger = 1;c.triggerPad = 5;v.render(r, c, out, rv, ec, 256);
    check(v.sig.hits == 1 && v.view.padLed[5] > .5f, "the TRIGGER sounds the pad chosen");
  }
  { // NEXT and PREV CODE, the lock
    BytePatch r;byteDraw(r, 8, 0);const uint32_t a = r.code;byteNextCode(r, 1);const uint32_t b = r.code;
    check(b != a, "NEXT CODE: another code");check(bytePrevCode(r) && r.code == a, "PREV CODE: back to the last");
    byteToggleLock(r, 4);byteNextCode(r, 2);check(bytePadCode(r, 4) == a && bytePadCode(r, 3) == r.code, "a locked pad keeps its code");
  }
  if (getenv("BYTEME_PATTERNS")) {   // the passes as text: 32nds, K kick S snare k s ghosts h hat g ghost x glitch f fill r roll, digits off the grid
    BytePatch r;byteDraw(r, 4242, 0);
    const int only = getenv("BYTEME_SPLIT") ? atoi(getenv("BYTEME_SPLIT")) : -1;if (only >= 0) r.v[YpA] = int16_t(only);
    for (int groove = 0; groove < ByteGrooves; ++groove) for (float d : {.3f, .6f, 1.f}) {
      r.v[YpForm] = int16_t(groove);r.v[YpLoop] = 2;r.v[YpEvolve] = 50;
      for (int pass = 0; pass < 4; ++pass) {
        const auto a = bytePassAt(r, pass, d);char line[200];std::fill(line, line + 200, '.');const int W = a.length * 4;line[W] = 0;
        for (int i = 0; i < W; i += 4) line[i] = ':';
        static const char rc[] = "KSkshgxfr";
        for (int i = 0; i < a.count; ++i) { const int at = int(std::lround(a.hit[size_t(i)].pos * 4)) % W; line[at] = rc[a.hit[size_t(i)].role]; }
        fprintf(stderr, "%-9s %3.0f%% p%d %s\n", pass ? "" : byteGrooveName(groove), d * 100, pass, line);
      }
    }
  }
  if (failures) { fprintf(stderr, "%d failures\n", failures); return 1; }
  fprintf(stderr, "PASS: BYTEME generator (Relic Waves' vectors), BITSTREAM, voice, RELIC FX bus\n");
  return 0;
}
