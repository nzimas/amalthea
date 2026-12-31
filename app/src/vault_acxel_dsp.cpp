// SPDX-License-Identifier: GPL-3.0-or-later
// ACXEL's sound (vault_acxel.hpp, docs/ACXEL.md). A voice is a crowd of cells; each reads a wave of its own at a level and a pitch that stand still
// for a moment, and all of them change together: the machine's own way, heard on recordings of it, or glide from one moment to the next. FM turns
// every cell's phase alike; then the voice's level, its analogue filter, out. What the cells do is worked out every 128 samples; levels go there in a line.
#include "vault_acxel.hpp"
#include "vault_acxel_kept.hpp"
#include "vault_parts.hpp"
#include "core.hpp"
#include <array>
#include <cstring>
namespace amalthea {
using vault_parts::exp2f_; using vault_parts::tan_;
namespace {
constexpr float Pi = 3.14159265f;
constexpr int Tick = 4;                                       // blocks between one look at the cells and the next
constexpr float TickRate = VaultControlRate / Tick, TickTime = 1 / TickRate;
constexpr int Slots = AxVoices + 4;                // (four more: those that make room)
uint32_t mixed(uint32_t x) { x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; return x ^ x >> 16; }
float chance(uint32_t a, uint32_t b) { return float(mixed(a * 2654435769u ^ mixed(b + 0x51ed27u)) >> 8) / 16777216.f; }

struct Cell { uint32_t phase = 0, step = 0; float at = 0, by = 0, left = 1, right = 1; const float *wave = nullptr; uint8_t side = 0; };   // at: its level now, by: what it gains a sample
struct Walk { float pos = 0; bool down = true; };             // where an envelope is, in points
struct Voice {
  int key = -1, notes = 0; float note = 60, velocity = 1, press = 0, bend = 0; bool on = false, down = false, held = false, sost = false, dying = false; uint32_t age = 0; float time = 0, fade = 1, dieBy = 0;
  std::array<Walk, AxEnvelopes> env; std::array<float, 2> turn{}, slow{}; float place = 0, wait = 0; bool back = false, over = false, fresh = true;
  int cells = 0; std::array<Cell, AxMost> cell; uint32_t fmPhase = 0; float index = 0, level = 0, levelTo = 0, cut = 1000; std::array<float, 4> l{}, r{}; float heard = 0; std::array<int8_t, 32> shift{}; std::array<float, 32> gene{};
};

struct Acxel final : VaultEngine {
  std::array<float, AcxelParams> v{}; std::shared_ptr<const AxKept> kept = axKept(); std::array<const VaultSound *, VaultSounds> own{}; std::array<Voice, Slots> voice; std::vector<float> drawn = std::vector<float>(size_t(AxLevels) * (AxPointsWave + 1)); int redraw = 0;
  std::array<float, AxCells> amp{}, beat{}; std::array<uint8_t, AxCells> harmonic{}, wave{}; float norm = 1; bool dirty = true; uint32_t ages = 0, noise = 0x2f6e2b1u; int cap = AxVoices; float wheeled = 0, sliding = .5f, express = 1; bool sus = false; int clock = 0; uint16_t scaleMask_ = 0xfff; int root = 0; std::array<int8_t, 32> shift{}; std::array<float, 32> gene{};
  float hissL = 0, hissAt = 0; mutable std::array<float, 64> shown{};
  Acxel() { for (int k = 0; k < AcxelParams; ++k) v[size_t(k)] = vaultAcxel().param[k].def; gene.fill(1); while (redraw < AxLevels) draw(); redraw = AxLevels; }
  int place(int k) const { const auto &q = vaultAcxel().param[k]; return q.steps > 1 ? std::clamp(int(v[size_t(k)] * float(q.steps)), 0, int(q.steps) - 1) : 0; }
  // ---- what is asked of it
  void set(int k, float x, bool) override {
    if (k < 0 || k >= AcxelParams || v[size_t(k)] == x) return; v[size_t(k)] = x; if (k >= AxAmp && k < AxDrawn) dirty = true; if (k >= AxDrawn && k < AxDrawn + AxPoints) redraw = 0; if (k == AxTilt) dirty = true; if (k == AxBreed && x <= .005f) { shift.fill(0); gene.fill(1); }
  }
  void sound(int k, const VaultSound *s) override { if (k < 0 || k >= VaultSounds || own[size_t(k)] == s) return; own[size_t(k)] = s; for (auto &o : voice) if (o.on && source(k) == s) o.fresh = true; }
  void key(int mask, int r) override { scaleMask_ = uint16_t(mask & 0xfff) ? uint16_t(mask & 0xfff) : uint16_t(0xfff); root = ((r % 12) + 12) % 12; }
  void settle() override { while (redraw < AxLevels) draw(); read(); }
  void voices(int most) override { cap = std::clamp(most, 1, AxVoices); }
  void read() {   // the spectra
    dirty = false; const float tilt = (v[AxTilt] - .5f) * 3; float sum = 0; for (int k = 0; k < AxCells; ++k) { const float a = v[size_t(AxAmp + k)], g = a * a * std::pow(float(k + 1), tilt); amp[size_t(k)] = g; sum += g * g; beat[size_t(k)] = axBeat(v[size_t(AxBeat + k)]); harmonic[size_t(k)] = uint8_t(1 + place(AxInt + k)); wave[size_t(k)] = uint8_t(place(AxWave + k)); }
    norm = .42f / std::sqrt(std::max(sum, .02f));
  }
  void draw() { axDrawWave(&v[AxDrawn], redraw, drawn.data() + size_t(redraw) * (AxPointsWave + 1)); ++redraw; }   // (one size at a time: the audio thread's)
  const VaultSound *source(int k) const { const int p = place(AxSoundA + k); if (!p) return nullptr; if (p == AxOwnSound) return own[size_t(k)] && own[size_t(k)]->cells ? own[size_t(k)] : nullptr; return kept->model[size_t(p - 1)].get(); }
  int count() const { static constexpr int n[] = {16, 32, 48, 64, 96, 128}; int most = 0; const int want = n[place(AxCount)]; for (int k = 0; k < VaultSounds; ++k) if (const auto *s = source(k)) most = std::max(most, std::min(want, s->cells)); const bool cells = !source(0) || !source(1); return std::max(most, cells ? AxCells : 0); }

  // ---- keys
  void strike(int key, float note, float velocity) {
    const int need = count(), most = std::min({cap, 1 + int(v[AxVoiceMost] * 15.99f), std::max(1, AxCard * (1 + place(AxCards)) / std::max(1, need))}); int used = 0; for (auto &o : voice) used += o.on && !o.dying;
    while (used >= most) { Voice *w = nullptr; for (auto &o : voice) if (o.on && !o.dying && (!w || (w->down && !o.down) || (w->down == o.down && o.age < w->age))) w = &o; if (!w) break; w->dying = true; w->dieBy = 1.f / 8; --used; }
    Voice *o = nullptr; for (auto &q : voice) if (!q.on) { o = &q; break; } if (!o) for (auto &q : voice) if (q.dying && (!o || q.fade < o->fade)) o = &q; if (!o) return; const uint32_t age = ++ages; *o = Voice(); o->on = o->down = true; o->key = key; o->note = note; o->velocity = std::clamp(velocity, .01f, 1.f); o->age = age; o->cells = need; breed(age); o->shift = shift; o->gene = gene;
    o->place = place(AxWay) == WyBackward && v[AxFrom] < .005f ? 1.f : v[AxFrom]; o->back = place(AxWay) == WyBackward; for (int n = 0; n < 2; ++n) o->turn[size_t(n)] = 0;
    const bool still = !source(0); for (int i = 0; i < AxMost; ++i) { auto &c = o->cell[size_t(i)]; c.phase = still && i < AxCells ? uint32_t(double(v[size_t(AxPhase + i)]) * 4294967295.) : mixed(uint32_t(i) * 7919u + 11); c.side = chance(uint32_t(i), 77) < v[AxMorph]; }
  }
  // BREED: a note's cells are the children of the last note's. A child takes its level from two neighbours, a harmonic a step or two away, and now and
  // then is what it was at first again
  void breed(uint32_t age) {
    const float p = v[AxBreed]; if (p <= .005f) return; const auto g = gene; const auto s = shift; auto r = [&](int k, int n) { return chance(age * 131u + uint32_t(k), uint32_t(n) + 900); };
    for (int k = 0; k < 32; ++k) { if (r(k, 0) > .15f + .7f * p) continue; if (r(k, 1) < .16f) { gene[size_t(k)] = 1; shift[size_t(k)] = 0; continue; } const int a = std::clamp(k - 1 - int(r(k, 2) * 4), 0, 31), b = std::clamp(k + 1 + int(r(k, 3) * 4), 0, 31); gene[size_t(k)] = std::clamp(std::sqrt(g[size_t(a)] * g[size_t(b)]) * exp2f_((r(k, 4) - .5f) * 5 * p), .05f, 2.5f); shift[size_t(k)] = int8_t(std::clamp(int(s[size_t(r(k, 5) < .5f ? a : b)]) + int(std::lround((r(k, 6) - .5f) * 6 * p)), -8, 8)); }
  }
  Voice *of(int key) { for (auto &o : voice) if (o.on && o.key == key && !o.dying) return &o; return nullptr; }
  void lift(Voice &o) { o.down = o.held = false; for (auto &e : o.env) e.down = false; }
  void on(int key, float note, float velocity) override { for (auto &o : voice) if (o.on && o.key == key && o.down) { lift(o); o.key = -1; } strike(key, note, velocity); }
  void off(int key, float) override { for (auto &o : voice) if (o.on && o.key == key && o.down && !o.held) { if (sus || o.sost) o.held = true; else lift(o); } }
  void sustain(bool b) override { sus = b; if (!b) for (auto &o : voice) if (o.on && o.held && !o.sost) lift(o); }
  void sostenuto(bool b) override { for (auto &o : voice) if (o.on) { const bool was = o.sost; o.sost = b && o.down && !o.held; if (!b && was && o.held && !sus) lift(o); } }
  void portamento(bool) override {}
  void touch(int key, float p) override { for (auto &o : voice) if (o.on && (key < 0 || o.key == key)) o.press = p; }
  void bend(int key, float s) override { for (auto &o : voice) if (o.on && (key < 0 || o.key == key)) o.bend = s; }
  void slide(int, float x) override { sliding = x; }
  void wheel(float x) override { wheeled = x; }
  void expression(float x) override { express = x; }
  void letGo() override { sus = false; for (auto &o : voice) if (o.on) lift(o); }
  void quiet() override { for (auto &o : voice) o.on = false; sus = false; hissAt = 0; }
  void clear() override { quiet(); ages = 0; noise = 0x2f6e2b1u; wheeled = 0; sliding = .5f; express = 1; clock = 0; shift.fill(0); gene.fill(1); }

  // ---- the envelopes. Between two shapes, soft and hard, by velocity: in between, or one or the other
  float shape(const Voice &o, int first, float pos) const {
    const float hard = place(AxVelMode) ? (o.velocity >= .62f ? 1.f : 0.f) : std::clamp((o.velocity - .15f) / .75f, 0.f, 1.f); const int a = std::clamp(int(pos), 0, AxPoints - 1), b = std::min(a + 1, AxPoints - 1); const float f = std::clamp(pos - float(a), 0.f, 1.f);
    auto at = [&](int s) { const float *p = &v[size_t(first + s * AxPoints)]; return p[a] + (p[b] - p[a]) * f; }; const float x = at(0); return x + (at(1) - x) * hard;
  }
  float stepped(float pos) const { return place(AxGrid) ? pos : std::floor(pos * 4.1290323f + 1e-3f) / 4.1290323f; }   // (128 moments from end to end)
  void walk(Voice &o, int e, float seconds) {
    const auto &c = AxCurves[e]; Walk &w = o.env[size_t(e)]; const float end = AxPoints - 1, by = seconds * end / axTime(v[size_t(c.time)]); const int hold = place(c.hold), loop = place(c.loop); w.pos += by; if (w.down && hold) { const float h = float(hold - 1), l = float(std::max(0, loop - 1)); if (w.pos >= h) w.pos = loop && l < h ? l + std::fmod(w.pos - l, h - l) : h; } w.pos = std::min(w.pos, end);
  }
  float ended(const Voice &o, int e) const { return o.env[size_t(e)].pos >= AxPoints - 1; }

  float lfo(Voice &o, int n, float seconds) {
    float &t = o.turn[size_t(n)], &s = o.slow[size_t(n)]; t += seconds * axRate(v[size_t(axLfo(n, AlRate))]); t -= std::floor(t); s = std::min(1.f, s + seconds / axTime(v[size_t(axLfo(n, AlTime))])); const float *w = &v[size_t(axLfo(n, AxLfoKeys))], *e = w + AxPoints; auto read = [](const float *p, float x, bool round) { const int a = std::min(int(x), AxPoints - 1), b = a + 1 < AxPoints ? a + 1 : round ? 0 : a; return p[a] + (p[b] - p[a]) * (x - float(a)); };
    return (2 * read(w, t * AxPoints, true) - 1) * read(e, s * (AxPoints - 1), false);
  }
  float nearest(float hz, float base) const {   // the pitch a cell is drawn to
    if (place(AxTuning) == TuHarmonic) return base * std::max(1.f, std::round(hz / base)); const float n = 69 + 12 * std::log2(hz / 440); int best = int(std::lround(n)); float far = 99; for (int d = -6; d <= 6; ++d) { const int k = int(std::lround(n)) + d; if (scaleMask_ >> (((k - root) % 12 + 12) % 12) & 1 && std::fabs(float(k) - n) < far) { far = std::fabs(float(k) - n); best = k; } } return 440 * exp2f_((float(best) - 69) / 12);
  }

  // ---- a look at a voice's cells
  void look(Voice &o) {
    std::array<float, AxTargets> to{}; o.time += TickTime; for (int n = 0; n < 2; ++n) { const float d = v[size_t(axLfo(n, AlDepth))]; to[size_t(place(axLfo(n, AlTo)))] += lfo(o, n, TickTime) * d * d; }
    to[size_t(place(AxTouchTo))] += o.press * (2 * v[AxTouch] - 1); to[size_t(place(AxWheelTo))] += wheeled * (2 * v[AxWheel] - 1); for (int e = 0; e < AxEnvelopes; ++e) if (e != EnFm || o.time > axDelay(v[AxFmDelay])) walk(o, e, o.time <= TickTime ? 0 : TickTime);
    const auto *a = source(0), *b = source(1); const bool smooth = place(AxGrid) != 0; auto env = [&](int e, int curve) { return shape(o, AxCurves[e].first + curve * AxShapes * AxPoints, stepped(o.env[size_t(e)].pos)); };
    // the voice
    const float vel = 1 - v[AxVelocity] * (1 - o.velocity), vol = env(EnVolume, 0); o.levelTo = vol * vol * vel * std::clamp(1 + to[TgVolume], 0.f, 2.f); if (place(AxConverter)) o.levelTo = std::round(o.levelTo * 255) / 255;   // (its level goes by 8 bits)
    if (!o.down) o.fade *= std::exp(-TickTime * 5 / axRelease(v[AxRelease])); if (o.dying) { o.fade -= o.dieBy; if (o.fade <= 0) { o.on = false; return; } } o.levelTo *= o.fade;
    o.index = o.time > axDelay(v[AxFmDelay]) ? axIndex(v[AxIndex]) * env(EnFm, 0) * std::max(0.f, 1 + 2 * to[TgFm]) : 0; const float follow = (o.note - 60) / 12 * (2 * v[AxKeys]); o.cut = std::clamp(axCut(v[AxCut]) * exp2f_(follow + 8 * (2 * v[AxFlDepth] - 1) * env(EnFilter, 0) + 4 * to[TgFilter] + 2 * (sliding - .5f)), 20.f, 19000.f);
    const float colour = std::clamp(2 * v[AxColour] - 1, -1.f, 1.f), centre = axCentre(v[AxCentre]) + 31 * (2 * v[AxCoDepth] - 1) * env(EnColour, 0) + 20 * to[TgColour], narrow = .06f + 3.2f * v[AxNarrow] * v[AxNarrow]; const bool coloured = std::fabs(colour) > .01f;
    // where a sound of many moments is
    float at = 0; const auto *lead = a ? a : b; if (lead) { const float whole = std::max(.02f, lead->seconds * axLength(v[AxLength])), from = v[AxFrom]; const int way = place(AxWay); if (way != WyStill && o.time > TickTime) { o.place += (o.back ? -1 : 1) * TickTime / whole; const float low = way == WyBackward ? 0.f : from, high = way == WyBackward && from >= .005f ? from : 1.f; if (o.place >= high || o.place <= low) { const bool out = o.back ? o.place <= low : o.place >= high; if (out) { if (way == WyPendulum) { o.back = !o.back; o.place = std::clamp(o.place, low, high); } else if (place(AxRound)) o.place = o.back ? high : low; else { o.place = o.back ? low : high; o.over = true; } } } } at = std::clamp(o.place + to[TgPlace] * .5f, 0.f, 1.f); }
    auto frameOf = [&](const VaultSound *s) { float f = at * float(s->frames - 1); if (place(AxWay) == WyScramble) f = float(mixed(uint32_t(f) * 2654435761u + 5) % uint32_t(s->frames)); return smooth && place(AxWay) != WyScramble ? f : std::floor(f); };
    const float fa = a ? frameOf(a) : 0, fb = b ? frameOf(b) : 0, morph = std::clamp(v[AxMorph] + to[TgMorph], 0.f, 1.f); const int swap = place(AxSwap), tuning = place(AxTuning), kind = place(AxSpectra), ceiling = place(AxCeiling); const float pull = v[AxPull];
    // the cells' own envelopes, four curves from the lowest cells to the highest
    std::array<float, 32> own; std::array<float, 32> push{}; own.fill(1); if (kind != SkFas) { float z[AxZones], p[AxBends]; for (int k = 0; k < AxZones; ++k) z[k] = env(EnCells, k); for (int k = 0; k < AxBends; ++k) p[k] = 2 * env(EnPitch, k) - 1; for (int k = 0; k < 32; ++k) { const float x = float(k) / 31, q = x * (AxZones - 1); const int i = std::min(int(q), AxZones - 2); const float e = z[i] + (z[i + 1] - z[i]) * (q - float(i)); own[size_t(k)] = e * e; push[size_t(k)] = p[0] + (p[1] - p[0]) * x; } }
    const float semis = axSemis(v[AxTune]) + o.bend + .6f * std::clamp(to[TgPitch], -1.f, 1.f), base = 440 * exp2f_((o.note + semis - 69) / 12), reach = axRange(v[AxRange]), stretch = axStretch(v[AxStretch]), stagger = axStagger(v[AxStagger]), wide = v[AxWidth]; const int jump = int(std::lround(8 * to[TgInt])); const float beats = std::max(0.f, 1 + 3 * to[TgBeat]), tilted = to[TgTilt] * 1.5f;
    std::array<float, 32> bin; for (int g = 0; g < 32; ++g) { float x = amp[size_t(g)] * own[size_t(g)] * o.gene[size_t(g)]; if (tilted != 0) x *= exp2f_(tilted * std::log2(float(g + 1))); if (coloured) { const float d = (float(harmonic[size_t(g)]) - centre) * narrow, w = 1 / (1 + d * d); x *= colour > 0 ? 1 + colour * (w * 1.8f - 1) : 1 + colour * w; } bin[size_t(g)] = std::max(0.f, x); }
    float loud = 0; bool live = false; o.cells = std::max(o.cells, count()); const int n = std::min(o.cells, AxMost);
    for (int i = 0; i < n; ++i) {
      Cell &c = o.cell[size_t(i)]; bool want = false; switch (swap) { case SwSwap: want = chance(uint32_t(i), 31) < morph; break; case SwSweep: want = (float(i % 32) + .5f) / 32 < morph; break; case SwDrift: { const uint32_t t = uint32_t(o.time * (.35f + 1.1f * chance(uint32_t(i), 5)) + 9 * chance(uint32_t(i), 6)); want = chance(uint32_t(i) * 257u + t, o.age) < morph; break; } default: break; }
      const bool graft = swap == SwGraft; float target = 0, hz = 0; int g = i & 31;
      if (!o.fresh && want != bool(c.side) && c.at > 1e-5f) c.by = -c.at / float(Tick * VaultBlock);   // (it lets go of one sound before it takes the other)
      else {
        c.side = want; const VaultSound *s = c.side ? b : a; const float f = c.side ? fb : fa; float level = 0, ratio = 1;
        if (!s) { if (i < AxCells) { level = norm; ratio = float(harmonic[size_t(i)]); } }
        else if (i < s->cells) {
          const int k = std::min(int(f), s->frames - 1), m = std::min(k + 1, s->frames - 1); const size_t row = size_t(i) * size_t(s->frames); const float x = f - float(k); level = axLevel(s->level[row + size_t(k)]); float p = float(s->pitch[row + size_t(k)]); if (smooth) { const float q = float(s->pitch[row + size_t(m)]); level += (axLevel(s->level[row + size_t(m)]) - level) * x; if (std::fabs(q - p) < 200) p += (q - p) * x; }
          ratio = exp2f_(p / 3072); g = std::clamp(int(ratio + .5f) - 1, 0, 31); level *= .5f; if (level > 0 && harmonic[size_t(g)] != g + 1) ratio *= float(harmonic[size_t(g)]) / float(g + 1);
        }
        if (graft && morph > 0) { const VaultSound *z = b; float other = 0; if (!z) other = i < AxCells ? norm : 0; else if (i < z->cells) other = .5f * axLevel(z->level[size_t(i) * size_t(z->frames) + size_t(fb)]); level = level > 0 || morph > .98f ? std::pow(std::max(level, 1e-4f), 1 - morph) * std::pow(std::max(other, 1e-6f), morph) : 0; }
        level *= bin[size_t(g)]; if (s) level *= 1.8f; if (stagger > 0 && o.time < stagger * float(i % 32) / 31) level = 0;
        if (level > 1e-6f) {
          int step = jump + o.shift[size_t(g)]; if (kind == SkDasI) step += int(std::lround(push[size_t(g)] * reach * 31)); if (step) { const float h = std::clamp(s ? float(g + 1) : ratio, 1.f, 64.f); ratio *= std::clamp(h + float(step), 1.f, 64.f) / h; }
          if (stretch != 0) ratio = std::pow(std::max(ratio, .05f), 1 + stretch); ratio += beat[size_t(g)] * beats; if (kind == SkDasP) ratio += push[size_t(g)] * reach; ratio = std::max(ratio, .02f); hz = base * ratio;
          if (tuning != TuDrawn && pull > 0) { const float t = nearest(hz, base); hz *= exp2f_(std::log2(t / hz) * pull); }
          if (hz > AxTop) { if (ceiling == CePile) hz = AxTop; else if (ceiling == CeMute) level = 0; else { hz = std::fmod(hz, 2 * AxTop); if (hz > AxTop) hz = 2 * AxTop - hz; } }
          c.step = uint32_t(int64_t(double(hz) * (4294967296. / double(VaultRate)))); const int w = wave[size_t(g)], size = axLevelFor(hz); c.wave = w < AxWaves ? kept->wave(w, size) : drawn.data() + size_t(size) * (AxPointsWave + 1);
          const float side = wide * (chance(uint32_t(i), 91) * 2 - 1); c.left = 1 - std::max(0.f, side); c.right = 1 + std::min(0.f, side);
        }
        target = level; if (!c.wave) target = 0; c.by = (target - c.at) / float(Tick * VaultBlock);
      }
      live |= target > 1e-5f || c.at > 1e-5f; loud += target * target;
    }
    o.fresh = false; o.heard = std::sqrt(loud) * o.levelTo; const bool past = !o.down && (o.fade < 1e-4f || ended(o, EnVolume)), gone = o.levelTo < 1e-5f && o.level < 1e-5f; if ((gone && (past || (ended(o, EnVolume) && !place(AxVlHold)))) || (!live && o.over && !place(AxRound)) || (!o.down && o.fade < 2e-5f)) o.on = false;
  }

  // ---- a block of a voice's cells
  template <bool Fm, bool Wide> static void sum(Voice &o, int n, const uint32_t *turn, float *l, float *r) {
    for (int i = 0; i < n; ++i) {
      Cell &c = o.cell[size_t(i)]; if ((c.at < 1e-6f && c.by <= 0) || !c.wave) { c.at = 0; c.phase += c.step * uint32_t(VaultBlock); continue; } uint32_t p = c.phase; const uint32_t s = c.step; float a = c.at; const float d = c.by, *w = c.wave, gl = c.left, gr = c.right; constexpr int Shift = 32 - AxBitsWave; constexpr float Part = 1.f / float(1u << Shift);
      for (int k = 0; k < VaultBlock; ++k) { const uint32_t q = Fm ? p + turn[k] : p; const uint32_t j = q >> Shift; const float f = float(q & ((1u << Shift) - 1)) * Part, x = (w[j] + (w[j + 1] - w[j]) * f) * a; if (Wide) { l[k] += x * gl; r[k] += x * gr; } else l[k] += x; p += s; a += d; }
      c.phase = p; c.at = std::max(0.f, a);
    }
  }
  static float filtered(std::array<float, 4> &z, float x, float g, float k, float h, int kind) {   // two state-variable sections, one after the other
    auto part = [&](float in, float &p, float &q, int out) { const float hp = (in - (k + g) * p - q) * h, bp = hp * g + p, lp = bp * g + q; p = bp + hp * g; q = lp + bp * g; return out == 0 ? lp : out == 1 ? bp * k : hp; };
    switch (kind) { case FkLow24: return part(part(x, z[0], z[1], 0), z[2], z[3], 0); case FkLow12: return part(x, z[0], z[1], 0); case FkBand: return part(x, z[0], z[1], 1); case FkHigh: return part(x, z[0], z[1], 2); default: return x; }
  }
  bool render(float *l, float *r) override {
    if (redraw < AxLevels) draw(); if (dirty) read(); std::fill(l, l + VaultBlock, 0.f); std::fill(r, r + VaultBlock, 0.f); const bool looks = clock == 0; clock = (clock + 1) % Tick; bool any = false; const int kind = place(AxKind); const float q = v[AxRes], k = (kind == FkLow24 ? 1.42f - 1.18f * q : 1.42f - 1.34f * q);
    const bool wide = v[AxWidth] > .01f; float power = 0;
    for (auto &o : voice) {
      if (!o.on) continue; if (looks || o.fresh) { look(o); if (!o.on) continue; } any = true; float x[VaultBlock]{}, y[VaultBlock]{}; uint32_t turn[VaultBlock]; const bool fm = o.index > .003f;
      if (fm) { const uint32_t by = uint32_t(int64_t(double(440 * exp2f_((o.note + o.bend + axSemis(v[AxTune]) - 69) / 12) * axRatio(v[AxRatio])) * (4294967296. / double(VaultRate)))); const float deep = o.index * (4294967296.f / (2 * Pi)); const float *w = kept->wave(0, 0); for (int i = 0; i < VaultBlock; ++i) { turn[i] = uint32_t(int64_t(w[o.fmPhase >> (32 - AxBitsWave)] * deep)); o.fmPhase += by; } }
      const int n = std::min(o.cells, AxMost); if (fm) { if (wide) sum<true, true>(o, n, turn, x, y); else sum<true, false>(o, n, turn, x, y); } else if (wide) sum<false, true>(o, n, turn, x, y); else sum<false, false>(o, n, turn, x, y);
      const float g = tan_(std::min(Pi * o.cut / VaultRate, 1.4f)), h = 1 / (1 + g * (g + k)), to = o.level + (o.levelTo - o.level) * .5f, by = (to - o.level) / VaultBlock;   // (there in a few blocks: no click)
      float a = o.level; for (int i = 0; i < VaultBlock; ++i) { a += by; const float s = x[i] * a; l[i] += filtered(o.l, s, g, k, h, kind); if (wide) r[i] += filtered(o.r, y[i] * a, g, k, h, kind); power += s * s; } o.level = to; for (auto *z : {&o.l, &o.r}) for (float &s : *z) if (!std::isfinite(s)) s = 0;
      if (!wide) o.r = o.l;
    }
    if (!wide) std::copy(l, l + VaultBlock, r);
    const float out = v[AxVolume] * v[AxVolume] * 2.1f * express; hissAt += (std::sqrt(power / VaultBlock) - hissAt) * .05f;
    if (place(AxConverter) && hissAt > 1e-6f) for (int i = 0; i < VaultBlock; ++i) { noise = noise * 1664525u + 1013904223u; const float w = float(int32_t(noise)) * 4.65661e-10f * hissAt * .006f; const float hp = w - hissL; hissL = w; l[i] += hp; r[i] += hp; any = true; }   // (what its converter leaves above the sound, some 50 dB under it)
    if (!any) hissAt = 0; for (int i = 0; i < VaultBlock; ++i) { l[i] *= out; r[i] *= out; } return any;
  }
  void view(VaultState::View &w) const override {   // voices in the first eight; then where the newest one is: its place in the sound, its six envelopes, an LFO
    w.voice.fill(0); w.note.fill(-1); int n = 0; const Voice *last = nullptr; for (const auto &o : voice) if (o.on) { if (n < 8 && !o.dying) { w.voice[size_t(n)] = std::clamp(o.heard * 2, 0.f, 1.f); w.note[size_t(n++)] = int8_t(std::clamp(int(std::lround(o.note)), 0, 127)); } if (!last || o.age > last->age) last = &o; }
    if (!last) { for (int k = 8; k < 16; ++k) w.voice[size_t(k)] = -1; for (auto &q : w.form) q = int8_t(int(q) * 3 / 4); return; } w.voice[8] = last->place; for (int e = 0; e < AxEnvelopes; ++e) w.voice[size_t(9 + e)] = last->env[size_t(e)].pos / (AxPoints - 1); w.voice[15] = last->turn[0];
    shown.fill(0); for (const auto &o : voice) if (o.on) for (int i = 0; i < std::min(o.cells, AxMost); ++i) { const auto &c = o.cell[size_t(i)]; if (c.at < 1e-5f) continue; const float hz = float(double(c.step) * double(VaultRate) / 4294967296.), x = std::clamp(std::log2(std::max(hz, 28.f) / 28) / 9 * 63, 0.f, 63.f); shown[size_t(x)] += c.at * c.at * o.level * o.level; }
    for (size_t k = 0; k < 64; ++k) w.form[k] = int8_t(std::clamp(100 + 1.6f * 10 * std::log10(shown[k] + 1e-9f), 0.f, 100.f));
  }
};
} // namespace
std::unique_ptr<VaultEngine> vaultAcxelEngine() { return std::make_unique<Acxel>(); }
} // namespace amalthea
