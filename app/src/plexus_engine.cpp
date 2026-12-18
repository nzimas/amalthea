// PLEXUS's engine: see plexus_engine.hpp and docs/PLEXUS.md.
#include "plexus_engine.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
namespace amalthea {
namespace {
constexpr int64_t Shortest = 1024;                 // a function that changes the length lasts at least this long (23 ms)
constexpr int64_t TidyAge = PlexusEngine::Memory - PlexusMaxFrames - 108192;   // a loop this old is copied forward
constexpr int JobFrames = 65536;                   // a block's share of a copy
constexpr int TidySegs = 160;
float slew(float v, float to, float by) { return v < to ? std::min(to, v + by) : std::max(to, v - by); }
int64_t wrap(int64_t v, int64_t n) { v %= n; return v < 0 ? v + n : v; }
const char *ledName(int f) {
  static const char *const n[PlexusFuncs] = {"Loop", "Record", "Overdub", "Replace", "Substitute", "Insert", "Instut", "Revins", "Multiply", "Stack", "HalfDub", "Mute", "Pause", "Mutrig", "Undo", "Trig", "Start", "Reset", "ReadFX"};
  return f == 100 ? "Tails" : n[std::clamp(f, 0, PlexusFuncs - 1)];
}
} // namespace
uint64_t plexusNewId() { static std::atomic<uint64_t> n{1}; return n.fetch_add(1, std::memory_order_relaxed); }

// ---- the map
void PlexusMap::take(const PlexusMap &o) { len = o.len; n = o.n; std::copy(o.seg.begin(), o.seg.begin() + o.n, seg.begin()); }
bool PlexusMap::add(int64_t phase, int64_t addr) {
  if (n > 0) {
    auto &s = seg[size_t(n - 1)];
    if (s.phase == phase) { s.addr = addr; return true; }
    if (s.addr + (phase - s.phase) == addr) return true;
  }
  if (n >= PlexusSegs) return false;
  seg[size_t(n++)] = {phase, addr};
  return true;
}
bool PlexusMap::addFrom(const PlexusMap &o, int64_t from, int64_t frames, int64_t phase) {
  if (o.len <= 0) return frames <= 0;
  from = wrap(from, o.len);
  int k = 0;
  while (frames > 0) {
    k = o.find(from, k);
    const int64_t end = k + 1 < o.n ? o.seg[size_t(k + 1)].phase : o.len, take = std::min(frames, end - from);
    if (!add(phase, o.seg[size_t(k)].addr + (from - o.seg[size_t(k)].phase))) return false;
    phase += take; frames -= take; from += take;
    if (from >= o.len) { from = 0; k = 0; }
  }
  return true;
}
int PlexusMap::find(int64_t phase, int h) const {
  if (h >= 0 && h < n && seg[size_t(h)].phase <= phase) {
    if (h + 1 >= n || phase < seg[size_t(h + 1)].phase) return h;
    if (h + 2 >= n || phase < seg[size_t(h + 2)].phase) return h + 1;
  }
  int lo = 0, hi = n - 1;
  while (lo < hi) { const int m = (lo + hi + 1) / 2; if (seg[size_t(m)].phase <= phase) lo = m; else hi = m - 1; }
  return lo;
}
int64_t PlexusMap::oldest() const { int64_t v = INT64_MAX; for (int k = 0; k < n; ++k) v = std::min(v, seg[size_t(k)].addr); return v; }

// ---- the path to the memory
void PlexusEngine::Biquad::make(bool highPass, float hz) {
  const float w = 6.2831853f * std::min(hz, 20000.f) / float(PlexusRate), c = std::cos(w), a = std::sin(w) * .70710678f, n = 1 / (1 + a);
  b0 = (highPass ? (1 + c) : (1 - c)) * .5f * n; b1 = (highPass ? -(1 + c) : (1 - c)) * n; b2 = b0; a1 = -2 * c * n; a2 = (1 - a) * n;
}
float PlexusEngine::Biquad::run(float x, int ch) {
  const float y = b0 * x + z[ch][0];
  z[ch][0] = b1 * x - a1 * y + z[ch][1]; z[ch][1] = b2 * x - a2 * y;
  return y;
}

PlexusEngine::PlexusEngine() : mem(static_cast<int16_t *>(std::calloc(size_t(Memory) * 2, sizeof(int16_t)))), level(size_t(Levels)), stem(static_cast<int16_t *>(std::calloc(size_t(Stems) * 2, sizeof(int16_t)))), layer(size_t(Layers)), past(size_t(Past) * 2) { id = plexusNewId(); say("Ready"); }

void PlexusEngine::say(const std::string &a, const std::string &b) {
  std::snprintf(message[0], sizeof message[0], "%s", a.c_str());
  std::snprintf(message[1], sizeof message[1], "%s", b.c_str());
  ++messages;
}
void PlexusEngine::touch() { id = plexusNewId(); }

void PlexusEngine::setup(const PlexusSetup &s) {
  const bool div = s.p.quantDiv != set.p.quantDiv;
  if (s.p.lpf != set.p.lpf || s.p.hpf != set.p.hpf || !filters) {
    if (!filters) { std::memset(hp.z, 0, sizeof hp.z); std::memset(lp.z, 0, sizeof lp.z); }
    hp.make(true, plexusHpfOf(s.p.hpf)); lp.make(false, plexusLpfOf(s.p.lpf));
  }
  if (s.layerPan != layAt) { layAt = s.layerPan; layWant = Pan::at(layAt); }
  filters = s.p.lpf > 0 || s.p.hpf > 0;               // (wide open: the memory gets the sound untouched, pass after pass)
  if (s.decayMoves != decaySeen) { decaySeen = s.decayMoves; decayHeld = false; }
  if (s.gameSerial != set.gameSerial) { fxCount = 0; if (fxOnNow) fxGo(-1); }   // (another Game: its ReadFX ends, nothing else)
  const int was = set.preview;
  const bool fresh = fxOnNow && fxTop >= 0 && fxTop < PlexusSwitches && s.sw[size_t(fxTop)].fx != fx;
  set = s;
  if (div) nextQuant();
  if (set.preview != was) {
    if (was >= 0) fxPress(PlexusSwitches, false);
    if (set.preview >= 0) fxPress(PlexusSwitches, true);
  } else if (set.preview >= 0 && fxTop == PlexusSwitches && set.sw[size_t(set.preview)].fx != fx) fxGo(PlexusSwitches);
  else if (fresh) { if (set.sw[size_t(fxTop)].func == PfReadFx) fxGo(fxTop); else fxPress(fxTop, false); }
  settle();
}

// ---- the clocks
void PlexusEngine::clocks(int64_t barFrames, int64_t at) {
  bar = std::max<int64_t>(barFrames, 0);
  barPos = bar > 0 ? wrap(at, bar) : 0;
  syncPhase = 0;
  nextQuant();
}
void PlexusEngine::nextQuant() {
  if (bar <= 0) { quantAt = 0; quantIndex = 0; return; }
  const int64_t d = plexusQuantDivOf(set.p.quantDiv);
  quantIndex = int((barPos * d + bar - 1) / bar);     // the first tick at or after here
  quantAt = quantIndex >= d ? bar : (quantIndex * bar + d - 1) / d;
}

void PlexusEngine::hostClock(int64_t barFrames, int64_t at, int64_t slack) {
  const bool had = hosted;
  hosted = barFrames > 0;
  if (cur.len > 0 || cycling || job.what == Job::Load) return;   // (a loop keeps its own time)
  if (!hosted) { if (had) clocks(0, 0); return; }
  at = wrap(at, barFrames);
  const int64_t off = std::abs(at - barPos);
  if (bar != barFrames || (off > slack && barFrames - off > slack)) clocks(barFrames, at);
}

// ---- reading
int64_t PlexusEngine::history(int64_t phase, int64_t back) const {
  if (cur.len <= 0) return 0;
  return refW - 1 - wrap(refPh - 1 - phase, cur.len) - back;
}
// ---- RESAMPLE
void PlexusEngine::keep(float l, float r) {
  if (!keeping) { keeping = true; open = Layer(); open.start = stemW; open.phase = dryVoice.phase; }
  int16_t *m = stem.get() + 2 * (stemW & (Stems - 1));
  auto to = [](float v) { return int16_t(std::lrint(std::clamp(v, -1.f, .9999f) * 32767)); };
  m[0] = to(l); m[1] = to(r); ++stemW; ++open.n; open.peak = std::max(open.peak, std::max(std::abs(l), std::abs(r)));
  if (open.n >= PlexusMaxFrames || (!cycling && cur.len > Shortest && open.n >= cur.len)) keepEnd();   // (every time round is a layer)
}
void PlexusEngine::keepEnd() {
  if (!keeping) return;
  keeping = false;
  if (open.n >= Stems / 2) { open.start += open.n - Stems / 2; open.phase += open.n - Stems / 2; open.n = Stems / 2; }
  layer[size_t(layerNext % Layers)] = open; ++layerNext;
}
// A head on a layer: from a moment of it that is loud enough, in step with the loop's grid, for some bars; then on to
// another. Mostly as it was played; now and then an octave up or down, or backwards.
void PlexusEngine::feedHead(Head &h) {
  h = Head();
  int64_t there[Layers]; int n = 0;
  for (int64_t s = std::max(layerFrom, layerNext - Layers); s < layerNext; ++s) if (layerThere(s)) there[n++] = s;
  int64_t phase = 0;
  if (n) { const auto &l = layerOf(there[dice() % uint32_t(n)]); h.start = l.start; h.n = l.n; phase = l.phase; }
  else if (cur.len > 4096) { h.whole = true; h.n = cur.len; }   // (a loop recalled has no layers: it is one)
  else return;
  const int64_t grid = bar > 0 ? std::max<int64_t>(1024, bar / plexusQuantDivOf(set.p.quantDiv)) : PlexusRate / 4;
  const int64_t in = wrap(dryVoice.phase - phase, grid), steps = std::max<int64_t>(1, (h.n - in) / grid);
  const uint32_t how = dice() % 100; h.speed = how < 64 ? 1 : how < 76 ? .5 : how < 87 ? 2 : -1;
  float best = -1; int64_t at = 0;
  for (int k = 0; k < 5; ++k) {
    const int64_t p = std::min(h.n - 1, in + int64_t(dice() % uint32_t(steps)) * grid); float e = 0;
    for (int q = 0; q < 48; ++q) {
      const int64_t i = p + (h.speed < 0 ? -1 : 1) * int64_t(q) * 400; if (i < 0 || i >= h.n) break;
      if (h.whole) { float l, r; read(cur.at(i, h.hint), l, r); e += std::abs(l) + std::abs(r); }
      else { const int16_t *m = stem.get() + 2 * ((h.start + i) & (Stems - 1)); e += float(std::abs(int(m[0])) + std::abs(int(m[1]))) / 32768; }
    }
    if (e > best) { best = e; at = p; }
  }
  h.pos = double(at);
  const int64_t room = int64_t((h.speed < 0 ? double(at) : double(h.n - 1 - at)) / std::abs(h.speed)) - 4;
  h.len = h.left = std::min<int64_t>(room, grid * (int64_t(2) << (dice() % 4)));
  if (h.len < 4 * Fade) { h.on = false; return; }
  h.pan = Pan::at((dice() & 1 ? 1.f : -1.f) * float(dice() % 90) / 100); h.on = true;
}
void PlexusEngine::feedPick(bool start) {
  headCount = 0; for (auto &h : heads) h.on = false;
  if (!start) return;
  const int n = std::max(1, layerCount()); const uint32_t d = dice() % 100;
  headCount = std::min(n, d < 45 ? 1 : d < 80 ? 2 : 3);
  for (int k = 0; k < headCount; ++k) feedHead(heads[size_t(k)]);
}
void PlexusEngine::feed(float &l, float &r) {
  l = r = 0;
  for (int k = 0; k < headCount; ++k) {
    auto &h = heads[size_t(k)];
    if (!h.on || h.left <= 0 || (!h.whole && stemW - h.start > Stems - 1024) || (h.whole && h.n != cur.len)) {
      if (h.wait > 0) { --h.wait; h.on = false; continue; }
      feedHead(h); if (!h.on) { h.wait = 2048; continue; }   // (nothing that will do: not asked again every frame)
    }
    const int64_t i = int64_t(h.pos); const float x = float(h.pos - double(i));
    float a[2], b[2];
    if (h.whole) { read(cur.at(i, h.hint), a[0], a[1]); read(cur.at(std::min(i + 1, h.n - 1), h.hint), b[0], b[1]); }
    else for (int c = 0; c < 2; ++c) { a[c] = float(stem[size_t(2 * ((h.start + i) & (Stems - 1)) + c)]) / 32767; b[c] = float(stem[size_t(2 * ((h.start + std::min(i + 1, h.n - 1)) & (Stems - 1)) + c)]) / 32767; }
    float pl = a[0] + (b[0] - a[0]) * x, pr = a[1] + (b[1] - a[1]) * x;
    h.pan.run(pl, pr);
    const float e = std::min(1.f, float(std::min(h.left, h.len - h.left)) / (2 * Fade));
    l += pl * e; r += pr * e;
    h.pos += h.speed; --h.left;
  }
  const float g = headCount > 2 ? .55f : headCount > 1 ? .65f : .8f; l *= g; r *= g;
}
PlexusEngine::Pan PlexusEngine::Pan::at(float p) {
  Pan g; p = std::clamp(p, -1.f, 1.f); if (std::fabs(p) < .004f) return g;
  const float a = std::fabs(p) * 1.5707963f, c = std::fabs(p) > .999f ? 0.f : std::cos(a), s = std::sin(a);
  const float n = std::sqrt(std::max(0.f, 2 - .5858f * s * s - c * c)) / (1 + s);   // (a little under the same loudness: a hard side must not clip)
  const float near = n * (1 + s), L = p > 0 ? c : near, R = p > 0 ? near : c, w = 1 - .65f * std::fabs(p);   // the middle's two sides; the width
  g.ll = (L + w) * .5f; g.lr = (L - w) * .5f; g.rl = (R - w) * .5f; g.rr = (R + w) * .5f;
  return g;
}
const PlexusEngine::TakePlace *PlexusEngine::takeAt(int steps) const {
  if (cur.len <= 0 || steps <= 0) return nullptr;
  const int64_t by = takeStep(), at = refW - steps * by; const TakePlace *best = nullptr; int64_t near = by / 2 + 1;
  for (const auto &t : places) if (t.addr >= 0 && std::llabs(t.addr - at) < near) { near = std::llabs(t.addr - at); best = &t; }
  return best;
}
void PlexusEngine::setTakePan(float pan, bool fresh) {
  if (!scrolling || scrollWant <= 0) return;
  auto *t = const_cast<TakePlace *>(takeAt(scrollWant));
  if (t && fresh) return;
  if (!t) { t = &places[size_t(placeNext)]; placeNext = (placeNext + 1) % int(places.size()); t->addr = refW - scrollWant * takeStep(); }
  t->pan = pan; if (scrollWant == scrollSteps) takeWant = Pan::at(pan);
}
void PlexusEngine::voice(Voice &v, float &l, float &r) const {
  if (v.absolute) { read(v.addr, l, r); return; }
  const PlexusMap &m = v.old ? old : cur;
  if (m.len <= 0) { l = r = 0; return; }
  if (v.back > 0 && !v.old) { const int64_t a = history(v.phase, v.back); if (a < lowest()) { l = r = 0; return; } read(a, l, r); return; }
  read(m.at(v.phase, v.hint), l, r);
}
int64_t PlexusEngine::fxAddr(int64_t phase, int64_t back, int &hint) const {
  if (back > 0) return history(phase, back);
  if (scrolling && scrollBack > 0) return history(phase, scrollBack);
  if (runOn && phase >= runPhase && phase < runPhase + runN) return runAddr + (phase - runPhase);
  return cur.at(phase, hint);
}
void PlexusEngine::fxRead(FxVoice &v, double offset, float &l, float &r) const {
  const double p = v.pos + offset;
  const double f = std::floor(p);
  const float x = float(p - f);
  const int64_t i = int64_t(f), len = cur.len, low = lowest();
  float s[4][2];
  const int64_t p0 = wrap(i - 1, len);
  const int64_t a0 = fxAddr(p0, v.back, v.hint);
  int h = v.hint;
  const int64_t p3 = p0 + 3 < len ? p0 + 3 : wrap(p0 + 3, len), a3 = fxAddr(p3, v.back, h);
  if (a3 - a0 == 3 && a0 >= low) for (int k = 0; k < 4; ++k) read(a0 + k, s[k][0], s[k][1]);
  else for (int k = 0; k < 4; ++k) {
    const int64_t a = fxAddr(wrap(p0 + k, len), v.back, h);
    if (a < low) s[k][0] = s[k][1] = 0; else read(a, s[k][0], s[k][1]);
  }
  float o[2];
  for (int c = 0; c < 2; ++c) {
    const float a = s[0][c], b = s[1][c], d = s[2][c], e = s[3][c];
    o[c] = b + .5f * x * (d - a + x * (2 * a - 5 * b + 4 * d - e + x * (3 * (b - d) + e - a)));
  }
  l = o[0]; r = o[1];
}
void PlexusEngine::swapFade() {
  if (dryVoice.old) return;
  old.take(cur);
  oldVoice = dryVoice; oldVoice.old = true;
  if (dryVoice.back > 0 && cur.len > 0) {            // (a scrolled window is not the map: its place in the memory)
    oldVoice.absolute = true; oldVoice.addr = history(dryVoice.phase, dryVoice.back);
    if (oldVoice.addr < lowest()) { oldVoice.absolute = false; old.clear(); }
  }
  fade = Fade;
}

// ---- the levels of UNDO
void PlexusEngine::push(int func) {
  if (levels == Levels) { levelFirst = (levelFirst + 1) % Levels; --levels; }
  auto &v = level[size_t((levelFirst + levels) % Levels)];
  v.layerFrom = layerFrom; v.layerNext = layerNext; v.map.take(cur); v.func = uint8_t(func); v.bar = bar; v.trig = trig; v.refW = refW; v.refPh = refPh; v.low = cur.n ? cur.oldest() : INT64_MAX;
  ++levels;
}
void PlexusEngine::dropStale() {
  while (levels > 0) {
    const auto &v = level[size_t(levelFirst)];
    if (v.low == INT64_MAX || high - v.low <= Memory - v.map.len - 16384) break;
    levelFirst = (levelFirst + 1) % Levels; --levels;
  }
  // (an empty loop at the bottom stays only while the loop after it does)
  while (levels > 1 && level[size_t(levelFirst)].low == INT64_MAX) {
    const auto &v = level[size_t((levelFirst + 1) % Levels)];
    if (v.low == INT64_MAX || high - v.low <= Memory - v.map.len - 16384) break;
    levelFirst = (levelFirst + 1) % Levels; --levels;
  }
}
void PlexusEngine::commit() {
  if (!runOn || runN <= 0) { runOn = false; runN = 0; return; }
  const int64_t a = runPhase, b = std::min(cur.len, runPhase + runN);
  scratch.n = 0; scratch.len = cur.len;
  bool ok = scratch.addFrom(cur, 0, a, 0);
  ok = ok && scratch.add(a, runAddr);
  ok = ok && scratch.addFrom(cur, b, cur.len - b, b);
  if (ok) { cur.take(scratch); dryVoice.hint = 0; fxNow.hint = fxOld.hint = 0; touch(); }
  runOn = false; runN = 0;
}
void PlexusEngine::startRun() { commit(); runOn = true; runPhase = dryVoice.phase; runAddr = W; runN = 0; }

float PlexusEngine::decayNow() const {
  float d = set.knob[PkDecay] >= .995f || decayHeld ? 1.f : set.knob[PkDecay];
  if (set.p.exp == PeFeedback) d *= 1 - set.knob[PkPedal];
  if (set.p.exp == PeTails && set.knob[PkPedal] < .5f) d = 1;
  return d;
}
int PlexusEngine::effective() const {
  if (cur.len <= 0) return fn;
  if (!playing) return PfNone;
  if (fn != PfNone) return fn;
  if (scrolling) return PfNone;
  if (dub) return PfOverdub;
  return decayNow() < .9995f ? FnTails : int(PfNone);
}
void PlexusEngine::settle() {
  const int eff = effective();
  if (eff == lastEff) return;
  lastEff = eff; halfStep = false;
  if (cur.len <= 0) return;
  if (rewrites(eff)) {
    dropJob();
    commit(); push(eff); startRun(); post = 0;
  } else if (runOn && !cycling) post = Fade;
}

// ---- the functions
void PlexusEngine::targets(float &in, float &feed, float &loop, float &dry) const {
  const int eff = effective();
  const float pedal = set.knob[PkPedal];
  const bool swell = set.p.exp == PeSwell1 || set.p.exp == PeSwell2, forced = set.p.forceDry;
  bool mustDry = false;
  in = 0; feed = 1; loop = 1;
  switch (eff) {
  case PfRecord: in = 1; feed = 0; loop = 0; mustDry = true; break;
  case PfReplace: in = 1; feed = 0; loop = 0; mustDry = true; break;
  case PfInsert: in = 1; feed = 0; loop = 0; mustDry = true; break;
  case PfSubstitute: in = 1; feed = 0; loop = 1; break;
  case PfOverdub: case PfHalfDub: case PfInstut: case PfMultiply: case PfStack: in = forced ? 0.f : 1.f; break;
  case PfMute: loop = 0; mustDry = true; break;
  case PfPause: case PfMutrig: loop = 0; break;
  default: break;
  }
  if (firstLoop && cycling) { in = 1; feed = 0; loop = 0; mustDry = true; }
  if (swell) {
    in *= pedal;
    if (eff == PfReplace || eff == PfSubstitute) feed = 1 - pedal;   // (the soft replace)
  }
  if (eff != PfRevins) feed *= decayNow();
  if (cur.len <= 0 || !playing || (frozen && !freezeIn)) loop = 0;
  if (freezeIn > 0) loop = 0;
  const float k = set.knob[PkDryLoop];
  dry = set.p.killDry ? 0.f : k <= .5f ? 1.f : 2 * (1 - k);
  if (forced && mustDry) dry = 1;
  if (set.p.exp == PeSwell2) dry *= pedal;
  loop *= set.p.killDry ? k : k >= .5f ? 1.f : 2 * k;
}
void PlexusEngine::begin(int func, int when, int sw) {
  dropJob();
  const bool reading = cur.len > 0;
  if (func == PfOverdub) {
    if (!reading) return;
    dub = true; dubEnding = false; dubWhen = when; dubSwitch = sw; settle(); return;
  }
  fn = func; fnWhen = when; fnSwitch = sw; fnEnding = false; firstLoop = false;
  if (plexusCycling(func)) {
    firstLoop = !reading && func != PfRecord;
    if (!reading && func == PfRevins) { fn = PfNone; return; }
    if (firstLoop) fnWhen = PwNow;
    commit(); push(func);
    if (scrolling && func != PfMultiply) { scrolling = false; scrollSteps = scrollWant = 0; scrollBack = 0; dryVoice.back = 0; }
    cycling = true; cycStart = W; cycFrom = dryVoice.phase; cycN = 0; cycBar = bar;
    post = 0;
    if (func == PfRecord || firstLoop) gIn = 1;
    if (gIn == 1 && fnWhen != PwBar && fnWhen != PwQuant) for (int64_t k = clock - std::min<int64_t>(beginLate, Past - 1024); k < clock; ++k) {   // (from a moment ago)
      const float *m = past.data() + 2 * (k & (Past - 1)); float l = m[0], r = m[1]; layWant.run(l, r);
      if (filters) { l = lp.run(hp.run(l, 0), 0); r = lp.run(hp.run(r, 1), 1); }
      put(W, std::clamp(l, -.98f, .98f), std::clamp(r, -.98f, .98f)); ++W; ++cycN; high = std::max(high, W);
    }
    if (func == PfRecord && when == PwBpm) clocks(std::max<int64_t>(1, int64_t(PlexusRate) * 240 / std::clamp<int>(set.p.bpm, 30, 250)), cycN);
    if (func == PfRevins) { dryVoice.phase = wrap(cycFrom - 1, cur.len); }
    lastEff = effective();
    return;
  }
  if (!reading) { fn = PfNone; return; }
  if (func == PfPause) freezeIn = Fade;
  settle();
}
void PlexusEngine::askEnd() {
  if (fn == PfNone) return;
  fnEnding = true;
  if (fnWhen == PwNow && !(cycling && cycN < Shortest)) finish();
}
void PlexusEngine::finish() {
  const int was = fn;
  fnEnding = false;
  if (cycling) { finishCycle(); return; }
  fn = PfNone;
  if (was == PfPause) { frozen = false; freezeIn = 0; }
  if (was == PfMutrig) trigger(fnWhen == PwNow, true);
  settle();
}
void PlexusEngine::finishCycle() {
  const int func = firstLoop ? int(PfRecord) : fn;
  const bool now = fnWhen == PwNow;
  const int64_t cut = func == PfRecord && now ? std::clamp<int64_t>(endLate, 0, std::max<int64_t>(0, (cycN - Shortest) / 2)) : 0;   // (it ended a moment ago)
  const int64_t n = cycN - cut, len = cur.len;
  bool ok = true;
  scratch.n = 0;
  if (func == PfRecord || func == PfMultiply || func == PfStack) {
    scratch.whole(cycStart, n);
    swapFade(); seamPan = takeNow;
    keepEnd(); if (func == PfRecord) { old.clear(); layerFrom = layerNext - 1; }             // (nothing was heard of the loop before: the new one fades in)
    cur.take(scratch);
    dryVoice = Voice();
    trig = 0;
    if (now) clocks(n, cut); else if (fnWhen == PwRound) clocks(cycBar, 0);
    if (cut > 0) { W = cycStart + n; dryVoice.phase = cut % n; }
    seam = Fade; seamAddr = cycStart; seamIn = cut > 0 ? 0 : gIn; seamFeed = gFeed; gIn = 0;
    refW = cycStart + n; refPh = 0;
  } else if (func == PfInsert) {
    scratch.len = len + n;
    ok = scratch.addFrom(cur, 0, cycFrom, 0) && scratch.add(cycFrom, cycStart) && scratch.addFrom(cur, cycFrom, len - cycFrom, cycFrom + n);
    if (ok) {
      cur.take(scratch); dryVoice = Voice(); dryVoice.phase = cycFrom + n < cur.len ? cycFrom + n : 0;
      if (trig > cycFrom) trig += n;
      refW = cycStart + n; refPh = cycFrom + n;
      runOn = true; runPhase = dryVoice.phase; runAddr = W; runN = 0; post = Fade;   // (out of the insertion, into the loop)
    }
  } else if (func == PfInstut) {
    const int64_t e = dryVoice.phase;                  // where it ended: the copy goes in here
    scratch.len = len + n;
    ok = scratch.addFrom(cur, 0, e, 0) && scratch.add(e, cycStart) && scratch.addFrom(cur, e, len - e, e + n);
    if (ok) {
      swapFade(); seamPan = Pan();
      tailVoice = oldVoice; tailFeed = 1; tailAddr = W; W += Fade; high = std::max(high, W);
      scratch.n = 0;                                   // (and the first frames after the copy, where its end dies away)
      const int64_t t = std::min<int64_t>(Fade, len - e);
      ok = scratch.addFrom(cur, 0, e, 0) && scratch.add(e, cycStart) && (t <= 0 || scratch.add(e + n, tailAddr)) && scratch.addFrom(cur, e + t, len - e - t, e + n + t);
      tail = t > 0 ? int(t) : 0;
      if (ok) cur.take(scratch);
      dryVoice = Voice(); dryVoice.phase = e;
      if (trig > e) trig += n;
      seam = Fade; seamAddr = cycStart; seamIn = gIn; seamFeed = gFeed; gIn = 0;
      refW = cycStart + n; refPh = e + n;
    }
  } else {   // REVINS: what was played backwards, then the same forwards, up to where it began
    scratch.len = len + 2 * n;
    ok = scratch.addFrom(cur, 0, cycFrom, 0) && scratch.add(cycFrom, cycStart) && scratch.addFrom(cur, cycFrom - n, n, cycFrom + n) &&
         scratch.addFrom(cur, cycFrom, len - cycFrom, cycFrom + 2 * n);
    if (ok) {
      cur.take(scratch); dryVoice = Voice(); dryVoice.phase = cycFrom + n;
      if (trig > cycFrom) trig += 2 * n;
      refW = cycStart + n; refPh = cycFrom + n;
    }
  }
  if (!ok) { if (levels > 0) --levels; dryVoice.phase = len > 0 ? wrap(dryVoice.phase, len) : 0; say("Memory Limit"); }   // (too many pieces: the loop stays as it was)
  else if (now && func != PfRecord && func != PfMultiply && func != PfStack) clocks(cur.len, dryVoice.phase);
  cycling = false; firstLoop = false; fn = PfNone;
  scrolling = false; scrollSteps = scrollWant = 0; scrollBack = 0; takeNow = takeWant = Pan();
  fxNow.back = fxBaseBack = 0; fxNow.hint = fxOld.hint = 0;
  if (cur.len > 0) { fxNow.pos = std::fmod(fxNow.pos, double(cur.len)); fxBase = std::fmod(fxBase, double(cur.len)); fxOld.pos = std::fmod(fxOld.pos, double(cur.len)); }
  touch();
  // the mode it falls back to writes from here (a level of its own), but not an INSERT's way out of itself
  const int keep = post; lastEff = PfNone;
  const bool on = runOn;
  if (on && rewrites(effective())) { lastEff = effective(); push(lastEff); post = 0; }
  else { settle(); if (on) post = keep; }
  if (!playing) playing = true;
}
void PlexusEngine::abandon() {
  next.func = PfNone; fnEnding = dubEnding = false; trigHeld = startHeld = -1;
  if (cycling) { if (fn == PfRevins) dryVoice.phase = cycFrom; cycling = false; dryVoice.absolute = false; if (levels > 0) --levels; }
  if (fn == PfPause) { frozen = !playing; freezeIn = 0; }
  fn = PfNone; firstLoop = false;
}

void PlexusEngine::press(int sw) {
  if (sw < 0 || sw >= PlexusSwitches) return;
  const PlexusSwitch s = set.sw[size_t(sw)];
  int when = plexusFuncAllows(s.func, s.when) ? s.when : int(PwNow);
  switch (s.func) {
  case PfNone: return;
  case PfReadFx: fxPress(sw, s.sustain || !([&] { for (int k = 0; k < fxCount; ++k) if (fxList[size_t(k)] == sw) return true; return false; })()); return;
  case PfUndo: undo(); return;
  case PfReset: reset(); return;
  case PfTrig:
    if (when == PwQuant) trigHeld = sw; else trigger(true);
    return;
  case PfStart:
    if (when == PwQuant) startHeld = sw;
    else if (cur.len > 0 && effective() == PfNone) { trig = dryVoice.phase; flash = PlexusRate / 5; say("Start"); }
    return;
  default: break;
  }
  if (!playing) play(true);
  if (scrolling && s.func != PfMultiply) return;
  if (dub && s.func != PfOverdub) {                    // (OVERDUB as the default mode lends the others its quantization)
    if (dubWhen == PwQuant && when == PwNow && plexusFuncAllows(s.func, PwQuant)) when = PwQuant;
    if (dubWhen == PwBar && when != PwBar && plexusFuncAllows(s.func, PwBar)) when = PwBar;
  }
  if (cur.len <= 0 && !cycling) {                      // the first loop: RECORD, or what adds to a loop
    if (next.func != PfNone && next.sw == sw) { if (!s.sustain) next.func = PfNone; return; }
    const bool waits = s.func == PfRecord && (when == PwBar || when == PwQuant);
    if (waits ? !hosted : s.func != PfRecord && s.func != PfMultiply && s.func != PfInsert && s.func != PfInstut) return;
    if (waits) { next.func = s.func; next.when = when; next.sw = sw; next.released = false; return; }   // (a host's bars: it begins on one)
    if (s.func != PfRecord) when = PwNow;
    begin(s.func, when, sw); return;
  }
  if (!s.sustain) {
    if (next.func != PfNone && next.sw == sw) { next.func = PfNone; return; }
    if (fn == s.func && (fnSwitch == sw || fnSwitch < 0)) { if (fnEnding) fnEnding = false; else askEnd(); return; }
    if (s.func == PfOverdub && dub && (dubSwitch == sw || dubSwitch < 0)) { if (when == PwNow) { dub = false; settle(); } else dubEnding = !dubEnding; return; }
  }
  next.func = s.func; next.when = when; next.sw = sw; next.released = false;
  if (fn != PfNone) askEnd();
  service(false, false);
}
void PlexusEngine::pressLate(int sw) { beginLate = std::clamp<int64_t>(clock - markAt, 0, PlexusRate); press(sw); beginLate = 0; }
void PlexusEngine::act(int func, int when, int64_t late) {
  if (func == PfTrig) trigOnce = true;                  // (on the next quant tick)
  if (func == PfStart) startOnce = true;
  if (!plexusTwoStep(func)) return;
  if (!plexusFuncAllows(func, when)) when = PwNow;
  if (playerFunc() != PfNone) return;
  if (!playing || (scrolling && func != PfMultiply) || fn == func || (func == PfOverdub && dub)) return;
  if (cur.len <= 0 && (func != PfRecord || cycling)) return;
  if (when != PwNow && cur.len <= 0 && !hosted) when = PwNow;
  next.func = func; next.when = when; next.sw = -1; next.released = false;
  if (fn != PfNone) askEnd();
  beginLate = late; service(false, false); beginLate = 0;
}
void PlexusEngine::stop(int func, int64_t late) {
  if (next.func == func && next.sw == -1) { next.func = PfNone; return; }
  if (func == PfOverdub) { if (dub && dubSwitch == -1) { if (dubWhen == PwNow || bar <= 0) { dub = false; settle(); } else dubEnding = true; } return; }
  if (fn == func && fnSwitch == -1 && !fnEnding) { endLate = late; askEnd(); endLate = 0; }
}
void PlexusEngine::hand(int func, bool late) {
  if (!playing) play(true);
  if (scrolling && func != PfMultiply) { scrollWant = 0; setScroll(0); scrolling = false; }   // (back to now, where things are done)
  const bool mine = func == PfOverdub ? dub && dubSwitch != -1 && !dubEnding : fn == func && fnSwitch != -1;
  if (next.func != PfNone && next.sw != -1 && next.func == func) { next.func = PfNone; return; }   // (asked for, and thought better of)
  if (next.sw == -1) next.func = PfNone;
  if (cur.len <= 0 && !cycling) {                      // nothing there yet: whatever adds to a loop records it
    if (func == PfMutrig) return;
    if (hosted) { next.func = PfRecord; next.when = PwBar; next.sw = -2; next.released = false; return; }
    beginLate = late ? std::clamp<int64_t>(clock - markAt, 0, PlexusRate) : 0; begin(PfRecord, PwNow, -2); beginLate = 0; return;
  }
  if (func == PfRecord && fn == PfRecord) { askEnd(); return; }   // (whoever began it)
  if (func == PfOverdub) {
    if (mine) { dub = dubEnding = false; settle(); return; }
    if (cur.len <= 0) { next.func = func; next.when = PwNow; next.sw = -2; next.released = false; askEnd(); service(false, false); return; }   // (RECORD ends and it goes on over it)
    if (fn != PfNone) { if (cycling) askEnd(); else finish(); }
    begin(func, PwNow, -2); return;                    // (AUTO's own becomes the player's: in, not out)
  }
  if (mine) { if (fnEnding) fnEnding = false; else askEnd(); return; }
  if (fn == func) { fnSwitch = -2; fnEnding = false; return; }
  if (dub && (dubSwitch == -1 || func == PfRecord)) { dub = dubEnding = false; settle(); }
  next.func = func; next.sw = -2; next.released = false;
  next.when = func == PfMultiply || (func == PfRecord && hosted) ? PwBar : func == PfInsert ? PwQuant : PwNow;
  if (fn != PfNone) { if (!cycling) finish(); else { if (func == PfRecord) fnWhen = PwNow; askEnd(); } }
  beginLate = late ? std::clamp<int64_t>(clock - markAt, 0, PlexusRate) : 0; service(false, false); beginLate = 0;
}
void PlexusEngine::shake() {
  if (next.sw == -1) next.func = PfNone;
  if (dub && dubSwitch == -1) { dub = dubEnding = false; settle(); }
  if (fn != PfNone && fnSwitch == -1) {
    if (cycling) {                                      // (the loop goes on as it was before)
      const auto mine = next; swapFade(); keeping = false; abandon(); next = mine; lastEff = PfNone; settle();
    } else finish();
  }
  if (scrolling && fn == PfNone) { scrollWant = 0; setScroll(0); scrolling = false; settle(); }
}
void PlexusEngine::handUp(int func) {
  if (next.func == func && next.sw == -2) { next.func = PfNone; return; }
  if (fn == func && fnSwitch == -2 && !fnEnding) askEnd();
}
void PlexusEngine::release(int sw) {
  if (sw < 0 || sw >= PlexusSwitches) return;
  if (trigHeld == sw) trigHeld = -1;
  if (startHeld == sw) startHeld = -1;
  const PlexusSwitch &s = set.sw[size_t(sw)];
  if (!s.sustain) return;
  if (s.func == PfReadFx) { fxPress(sw, false); return; }
  if (!plexusTwoStep(s.func)) return;
  if (next.func != PfNone && next.sw == sw) { next.released = true; return; }   // (it still has its one tick)
  if (s.func == PfOverdub && dub && dubSwitch == sw) { if (dubWhen == PwNow) { dub = false; settle(); } else dubEnding = true; return; }
  if (fn == s.func && fnSwitch == sw) askEnd();
}
void PlexusEngine::service(bool barTick, bool quantTick) {
  if (fn != PfNone && fnEnding) {
    const bool round = fnWhen == PwRound, may = !cycling || cycN >= Shortest;
    if (may && (round ? cycBar <= 0 || cycN % cycBar == 0 : due(fnWhen, barTick, quantTick))) finish();
  }
  if (dubEnding && due(dubWhen, barTick, quantTick)) { dub = dubEnding = false; settle(); }
  if (next.func != PfNone && fn == PfNone && due(next.when == PwBpm ? int(PwNow) : next.when, barTick, quantTick)) {
    const auto n = next; next.func = PfNone;
    begin(n.func, n.when, n.sw);
    if (n.released) { if (n.func == PfOverdub) { dubEnding = true; if (n.when == PwNow) { dub = dubEnding = false; settle(); } } else if (fn == n.func) askEnd(); }
  }
  if (scrollWant != scrollSteps && due(set.p.scrollQuant == 2 ? PwQuant : set.p.scrollQuant ? PwBar : PwNow, barTick, quantTick)) setScroll(scrollWant);
  if (quantTick) {
    if (startOnce && cur.len > 0 && effective() == PfNone && !scrolling) trig = dryVoice.phase;
    if (trigHeld >= 0 || trigOnce) trigger(false);
    trigOnce = startOnce = false;
    if (startHeld >= 0 && cur.len > 0 && effective() == PfNone) { trig = dryVoice.phase; flash = PlexusRate / 5; }
  }
  // a ReadFX coming comes on its own clock, and so does the one gone back to; the last one goes on its own
  const int want = fxCount > 0 ? fxList[size_t(fxCount - 1)] : -1;
  if (want != (fxOnNow ? fxTop : -1)) {
    const int k = want >= 0 ? want : fxTop;
    const int real = k == PlexusSwitches ? std::max(0, set.preview) : k;
    const int w = k >= 0 ? int(set.sw[size_t(std::clamp(real, 0, PlexusSwitches - 1))].when) : int(PwNow);
    if (cur.len <= 0 || due(w, barTick, quantTick)) fxGo(want);
  }
}
void PlexusEngine::trigger(bool resetClocks, bool always) {
  if (cur.len <= 0 || frozen) return;
  const int eff = effective();
  if (!always && eff != PfNone && eff != PfMultiply) return;
  if (always) { commit(); post = 0; }
  if (scrolling) return;
  swapFade();
  dryVoice.phase = std::min(trig, cur.len - 1);
  if (resetClocks && !cycling) { barPos = 0; syncPhase = 0; nextQuant(); }
  flash = PlexusRate / 5;
}
void PlexusEngine::undo() {
  dropJob();
  if (scrolling) { scrollWant = 0; setScroll(0); scrolling = false; }
  commit(); runOn = false; post = 0;
  const bool held = decayNow() < .9995f;
  if (levels <= 0) { abandon(); dub = false; settle(); say("Nothing To Undo"); flash = PlexusRate / 5; return; }
  const bool was = cycling && fn == PfRevins;
  if (cycling) { cycling = false; dryVoice.absolute = false; if (was) dryVoice.phase = cycFrom; }
  if (fn == PfPause) { frozen = !playing; freezeIn = 0; }
  fn = PfNone; firstLoop = false; next.func = PfNone; fnEnding = dubEnding = dub = false;
  auto &v = level[size_t((levelFirst + levels - 1) % Levels)];
  --levels;
  swapFade();
  const int64_t ph = dryVoice.phase;
  keeping = false; layerFrom = v.layerFrom; layerNext = std::min(layerNext, v.layerNext); feedPick(false); feeding = false;   // (undone: no source either)
  cur.take(v.map); trig = v.trig; refW = v.refW; refPh = v.refPh;
  dryVoice = Voice(); dryVoice.phase = cur.len > 0 ? ph % cur.len : 0;
  if (v.bar != bar) clocks(v.bar, dryVoice.phase);
  if (held) decayHeld = true;
  fxNow.back = fxBaseBack = 0; fxNow.hint = fxOld.hint = 0;
  if (cur.len > 0) { fxNow.pos = std::fmod(fxNow.pos, double(cur.len)); fxOld.pos = std::fmod(fxOld.pos, double(cur.len)); fxBase = std::fmod(fxBase, double(cur.len)); }
  lastEff = PfNone; seam = tail = 0;
  touch(); settle(); flash = PlexusRate / 5;
  say(std::string("Undo:") + ledName(v.func) + " " + std::to_string(levels + 1),
      levels > 0 ? std::string("Next:") + ledName(level[size_t((levelFirst + levels - 1) % Levels)].func) + " " + std::to_string(levels) : "Nothing To Undo");
}
void PlexusEngine::reset() {
  dropJob(); commit(); abandon();
  swapFade();
  cur.clear(); dryVoice = Voice(); dub = false; levels = 0; seam = tail = 0; runOn = false; post = 0;
  scrolling = false; scrollSteps = scrollWant = 0; scrollBack = 0; trig = 0; decayHeld = false;
  keeping = feeding = false; layerFrom = layerNext; feedPick(false);
  edges.n = 0; places.fill(TakePlace()); takeNow = takeWant = Pan();
  validFrom = W; refW = W; refPh = 0; lastEff = PfNone; fxNow = fxOld = FxVoice(); fxBase = 0; fxBaseBack = 0;
  clocks(0, 0); touch(); say("Ready");
}
void PlexusEngine::play(bool on) {
  if (on == playing) return;
  if (!on) {
    if (cycling && cycN >= Shortest) finish();
    abandon(); playing = false; freezeIn = Fade; settle();
  } else {
    playing = true; frozen = false; freezeIn = 0;
    if (cur.len > 0) { dryVoice.phase = std::min(trig, cur.len - 1); dryVoice.hint = 0; fade = 0; clocks(bar, 0); if (fxOnNow) fxGo(fxTop); }
    settle();
  }
}

// ---- SCROLL
void PlexusEngine::scroll(int steps) {
  if (cur.len <= 0 || (fn != PfNone && fn != PfMultiply)) return;
  if (!scrolling) { if (steps >= 0) return; if (dub) { dub = false; } commit(); runOn = false; post = 0; }
  scrollWant = std::clamp(scrollWant - steps, 0, scrollMost());
  if (!scrolling && scrollWant > 0) { scrolling = true; dropJob(); settle(); }
  if (scrolling && !scrollWant && !scrollSteps && !cycling) { scrolling = false; settle(); }
  service(false, false);
}
int PlexusEngine::scrollMost() const {
  if (cur.len <= 0) return 0;
  const int64_t by = std::max<int64_t>(1, cur.len / plexusScrollDivOf(set.p.scrollDiv));
  return int(std::clamp<int64_t>((refW - cur.len - lowest()) / by, 0, 9999));
}
void PlexusEngine::setScroll(int steps) {
  swapFade();
  scrollSteps = steps;
  scrollBack = steps * std::max<int64_t>(1, cur.len / plexusScrollDivOf(set.p.scrollDiv));
  dryVoice.back = scrollBack;
  { const auto *t = takeAt(steps); takeWant = Pan::at(t ? t->pan : 0); }
  if (steps == 0 && !cycling) { scrolling = false; settle(); }
}
void PlexusEngine::scrollApply() {
  if (!scrolling || cycling || scrollBack <= 0) return;
  swapFade();
  // the window as a loop of its own; what came after it is gone, and UNDO with it
  const int64_t len = cur.len, p = wrap(refPh, len), base = refW - scrollBack;
  if (const auto *t = takeAt(scrollSteps)) {           // kept where it was heard
    const Pan g = Pan::at(t->pan);
    while (edges.n && edges.e[0].addr <= lowest()) { std::move(edges.e.begin() + 1, edges.e.begin() + edges.n, edges.e.begin()); --edges.n; }
    if (!g.flat() && edges.n < int(edges.e.size())) edges.e[size_t(edges.n++)] = {base, g};
  }
  for (auto &t : places) if (t.addr >= base) t.addr = -1;   // (the memory from there on is written again)
  takeNow = takeWant = Pan();
  scratch.n = 0; scratch.len = len;
  if (p > 0) scratch.add(0, base - p);
  scratch.add(p, base - len);
  cur.take(scratch); refW = base; W = std::max(W, base);
  W = base; levels = 0;
  dryVoice.back = 0; dryVoice.hint = 0;
  scrolling = false; scrollSteps = scrollWant = 0; scrollBack = 0;
  touch(); say("Applying Scroll"); flash = PlexusRate / 3; lastEff = PfNone; settle();
}

// ---- the ReadFX
void PlexusEngine::fxPress(int sw, bool down) {
  int n = 0;
  for (int k = 0; k < fxCount; ++k) if (fxList[size_t(k)] != sw) fxList[size_t(n++)] = fxList[size_t(k)];
  fxCount = n;
  if (down) fxList[size_t(fxCount++)] = int8_t(sw);
  service(false, false);
}
void PlexusEngine::fxFade(int frames) {
  fxOld = fxNow; fxOldOffset = fxOffset;
  fxFadeLen = fxFadeLeft = std::clamp(frames, 1, Fade);
}
int64_t PlexusEngine::fxReach(int64_t barFrames) const {   // HABIT: so many bars back, as far as the memory goes
  int64_t back = int64_t(fx.habit) * barFrames + (scrolling ? scrollBack : 0);
  while (back > 0 && refW - cur.len - back < lowest()) back -= barFrames;
  return std::max<int64_t>(0, back);
}
void PlexusEngine::fxGo(int sw) {
  if (sw < 0) { fxOnNow = false; return; }              // (the head goes on while its sound fades)
  const int real = sw == PlexusSwitches ? std::max(0, set.preview) : sw;
  const bool sounding = fxAmount > 0;
  fx = set.sw[size_t(std::clamp(real, 0, PlexusSwitches - 1))].fx;
  fxTop = sw; fxOnNow = true;
  if (cur.len <= 0) return;
  if (sounding) fxFade(Fade);
  const double len = double(cur.len), b = double(bar > 0 ? bar : cur.len);
  double pos = double(dryVoice.phase) - plexusRabitOf(fx.rabit) * b;
  pos -= std::floor(pos / len) * len;
  fxBase = pos; fxBaseBack = fxReach(int64_t(b));
  if (!sounding) fxNow.speed = 1;
  fxWant = (fx.pitch <= -25 ? 0.0 : std::exp2((fx.pitch + fx.savarts / 24.0) * (1 / 12.0))) * (fx.reverse ? -1 : 1);
  fxNow.pos = pos; fxNow.back = fxBaseBack; fxNow.hint = 0;
  const double hz = plexusStutterHz(fx.stutter);
  stutLen = hz > 0 ? PlexusRate / hz : plexusStutterBars(fx.stutter) * b;
  followLen = fx.pitch || fx.savarts || fx.reverse || fx.stutter ? plexusStutterBars(fx.follow) * b : 0;
  stutT = followT = 0;
  double sb, sh; plexusSpeedOf(fx.speed, sb, sh);
  lfoLen = std::max(16.0, sh > 0 ? PlexusRate / sh : sb * b);
  lfoGain = fx.wave ? (std::pow(2.0, fx.depth / 12.0) - 1) * lfoLen : 0;
  lfoT = 0; lfoStep = 0; fxOffset = 0; crush = 0;
  if (lfoGain > 0) fxOffset = -lfoGain * plexusStepValue(plexusWave(fx.wave).step[size_t(fx.start & 15)], 0);
}
void PlexusEngine::fxSample(float &l, float &r) {
  const double len = double(cur.len);
  // the speed, and the GLIDE towards it
  const double want = fxWant;
  if (fx.glide == 0) fxNow.speed = want;
  else if (fxNow.speed != want) {
    const double g = fx.glide * .01, by = 2 / (std::max(.01, g * g * 4) * PlexusRate);
    fxNow.speed = fxNow.speed < want ? std::min(want, fxNow.speed + by) : std::max(want, fxNow.speed - by);
  }
  // back to the dry head, or round the stutter again
  if (followLen > 0 && followT >= followLen) {
    followT -= followLen;
    const double b = double(bar > 0 ? bar : cur.len);
    double pos = double(dryVoice.phase) - plexusRabitOf(fx.rabit) * b; pos -= std::floor(pos / len) * len;
    if (std::abs(pos - fxNow.pos) > 1.5 || fxNow.back != fxBaseBack) fxFade(stutLen > 0 ? int(std::min(stutLen / 4, double(Fade))) : Fade);
    fxBase = pos; fxBaseBack = fxReach(int64_t(b));
    fxNow.pos = pos; fxNow.back = fxBaseBack; stutT = 0;
  } else if (stutLen > 0 && stutT >= stutLen) {
    stutT -= stutLen;
    fxBase += plexusDriftOf(fx.drift) * stutLen;
    fxBase -= std::floor(fxBase / len) * len;
    if (std::abs(fxBase - fxNow.pos) > 1.5 || fxNow.back != fxBaseBack) fxFade(int(std::min(stutLen / 4, double(Fade))));
    fxNow.pos = fxBase; fxNow.back = fxBaseBack;
  }
  stutT += 1; followT += 1;
  // the LFO: where the head is, not how fast
  if (lfoGain > 0) {
    const auto &w = plexusWave(fx.wave);
    if (lfoT >= lfoLen) {
      lfoT -= lfoLen; lfoStep = (lfoStep + 1) % std::max<int>(1, fx.length);
      const double to = -lfoGain * plexusStepValue(w.step[size_t((fx.start + lfoStep) & 15)], 0);
      if (std::abs(to - fxOffset) > 4) fxFade(int(std::min(lfoLen / 4, double(Fade))));
    }
    fxOffset = -lfoGain * plexusStepValue(w.step[size_t((fx.start + lfoStep) & 15)], float(lfoT / lfoLen));
    lfoT += 1;
  }
  fxRead(fxNow, fxOffset, l, r);
  if (fxFadeLeft > 0) {
    float a, b;
    fxRead(fxOld, fxOldOffset, a, b);
    const float x = float(fxFadeLeft) / float(fxFadeLen);
    l += (a - l) * x; r += (b - r) * x;
    --fxFadeLeft;
    fxOld.pos += fxOld.speed;
    if (fxOld.pos >= len) fxOld.pos -= len; else if (fxOld.pos < 0) fxOld.pos += len;
  }
  fxNow.pos += fxNow.speed;
  if (fxNow.pos >= len) { fxNow.pos -= len; if (fx.reverse == 2 && fxNow.back >= cur.len) fxNow.back -= cur.len; }
  else if (fxNow.pos < 0) {
    fxNow.pos += len;
    if (fx.reverse == 2) {                              // INF: on into what the memory held before
      fxNow.back += cur.len;
      if (history(0, fxNow.back) - cur.len < lowest()) fxNow.back = fxBaseBack;
    }
  }
  if (fx.redux) { if (crush <= 0) { crushL = l; crushR = r; crush = fx.redux + 1; } --crush; l = crushL; r = crushR; }
}

// ---- copies: a loop brought in, or the loop carried forward before its memory is written over
bool PlexusEngine::load(const PlexusLoop *p) {
  if (!p || p->frames() < Shortest || p->frames() > PlexusMaxFrames) return false;
  dropJob(); commit(); runOn = false; post = 0; abandon();
  if (scrolling) { scrollWant = 0; setScroll(0); }
  job.what = Job::Load; job.loop = p; job.start = W; job.len = p->frames(); job.done = 0; job.waited = 0; job.hint = 0;
  W += job.len; high = std::max(high, W);
  return true;
}
void PlexusEngine::dropJob() {
  if (job.what == Job::Tidy) validFrom = std::max(validFrom, std::min(job.start + job.len, cur.n ? cur.oldest() : W));
  if (job.what != Job::Load) job.what = Job::None;      // (a loop coming in comes in)
}
void PlexusEngine::jobStep(int frames) {
  if (job.what == Job::None) {
    if (cur.len <= 0 || writing() || scrolling || post || seam || tail) return;
    const int64_t age = high - cur.oldest();
    if (age <= TidyAge && cur.n <= TidySegs) return;
    if ((fade || fxOnNow || fxAmount > 0) && age <= TidyAge + 100000) return;   // (a better moment will come)
    job.what = Job::Tidy; job.start = W; job.len = cur.len; job.done = 0; job.hint = 0;
    W += job.len; high = std::max(high, W);
  }
  int64_t n = std::min<int64_t>(JobFrames, job.len - job.done);
  if (job.what == Job::Load) {
    const int16_t *s = job.loop->audio.data() + job.done * 2;
    for (int64_t k = 0; k < n; ++k) { int16_t *m = cell(job.start + job.done + k); m[0] = s[2 * k]; m[1] = s[2 * k + 1]; }
    job.done += n;
  } else while (n > 0) {
    job.hint = cur.find(job.done, job.hint);
    const auto &s = cur.seg[size_t(job.hint)];
    const int64_t end = job.hint + 1 < cur.n ? cur.seg[size_t(job.hint + 1)].phase : cur.len, take = std::min(n, end - job.done);
    for (int64_t k = 0; k < take; ++k) { const int16_t *f = cell(s.addr + (job.done - s.phase) + k); int16_t *m = cell(job.start + job.done + k); m[0] = f[0]; m[1] = f[1];
      if (edges.n) { float l, r; read(s.addr + (job.done - s.phase) + k, l, r); put(job.start + job.done + k, l, r); } }
    job.done += take; n -= take;
  }
  if (job.done < job.len) { job.waited += frames; return; }
  if (job.what == Job::Load) { keeping = false; feedPick(false); feeding = false; }
  if (job.what == Job::Tidy) {
    cur.whole(job.start, job.len); dryVoice.hint = fxNow.hint = fxOld.hint = 0; refW = job.start + job.len; refPh = 0;
    job.what = Job::None; return;
  }
  commit(); runOn = false; post = 0;
  push(PfNone); layerFrom = layerNext;
  swapFade();
  cur.whole(job.start, job.len); refW = job.start + job.len; refPh = 0;
  trig = std::clamp<int64_t>(job.loop->trig, 0, job.len - 1);
  dryVoice = Voice();
  const int64_t b = job.loop->bar > 0 ? job.loop->bar : job.len;
  const int64_t in = playing ? job.waited : 0;          // (as if it had been there from the moment it was asked for)
  dryVoice.phase = (trig + in) % job.len;
  clocks(b, in); seam = tail = 0; decayHeld = false;
  id = job.loop->id ? job.loop->id : plexusNewId();
  job.what = Job::None; job.loop = nullptr;
  lastEff = PfNone; settle();
  if (fxOnNow) fxGo(fxTop);
}
void PlexusEngine::scene(const PlexusScene &s) {
  dropJob(); commit(); runOn = false; post = 0; abandon();
  if (scrolling) { scrollWant = 0; setScroll(0); }
  fxCount = 0;
  for (int k = 0; k < PlexusSwitches; ++k) if (k != s.fxTop && (s.fxOn >> k) & 1) fxList[size_t(fxCount++)] = int8_t(k);
  if (s.fxTop >= 0 && s.fxTop < PlexusSwitches && (s.fxOn >> s.fxTop) & 1) fxList[size_t(fxCount++)] = s.fxTop;
  dub = s.overdub; dubWhen = PwNow; dubSwitch = -1; dubEnding = false; decayHeld = false;
  for (int k = 0; k < PlexusSwitches; ++k) if (s.game.sw[size_t(k)].func == PfOverdub) { dubSwitch = k; dubWhen = s.game.sw[size_t(k)].when; }
  if (s.autoOn) { dubSwitch = -1; dubWhen = PwNow; }   // (AUTO's to end, or the player's to take)
  if (!s.loop) { if (cur.len > 0) { const bool d = dub; reset(); dub = d; } }
  else if (s.loop->id != id) load(s.loop.get());
  else if (cur.len > 0) { swapFade(); dryVoice.phase = std::min(trig, cur.len - 1); clocks(bar, 0); }
  if (s.playing != playing) play(s.playing);
  if (s.muted && cur.len + job.len > 0) { fn = PfMute; fnWhen = PwNow; fnSwitch = -1; for (int k = 0; k < PlexusSwitches; ++k) if (s.game.sw[size_t(k)].func == PfMute) fnSwitch = k; }
  lastEff = PfNone; settle();
  const int want = fxCount > 0 ? fxList[size_t(fxCount - 1)] : -1;
  fxGo(want);
}

// ---- a block
void PlexusEngine::process(const float *in, float *out, int frames, float *loopOut) {
  dropStale();
  jobStep(frames);
  if (wantCapture.load(std::memory_order_acquire) && !loading()) {
    if (runOn && !cycling) { commit(); startRun(); }
    shot.take(cur); shotEdges = edges; shotBar = bar; shotTrig = trig; shotId = id;
    wantCapture.store(false, std::memory_order_relaxed); haveCapture.store(true, std::memory_order_release);
  }
  if (pictureId != id && cur.len > 0) { pictureId = id; pictureAt = 0; }
  if (cur.len <= 0) { picture.fill(0); pictureId = id; pictureAt = PlexusPicture; }
  constexpr float By = 1.f / Fade;
  syncCount = 0;
  const float mF = set.p.mix * .1f, mD = 1 - mF, bF = set.p.feedback * .1f, bD = 1 - bF, rg = set.p.fxGain * (1.f / 7);
  const float mG = mF * (set.p.mix > 0 && set.p.mix < 10 ? rg : 1), bG = bF * (set.p.feedback > 0 && set.p.feedback < 10 ? rg : 1);
  const int ppq = plexusSyncOf(set.p.sync);
  for (int i = 0; i < frames; ++i) {
    const float il = in[2 * i], ir = in[2 * i + 1];
    { float *m = past.data() + 2 * (clock & (Past - 1)); m[0] = il; m[1] = ir; ++clock; }
    layPan.towards(layWant, By); takeNow.towards(takeWant, By);
    float pl = il, pr = ir; if (!layPan.flat()) layPan.run(pl, pr);   // (as it is recorded; the player is heard where they are)
    inPeak = std::max(inPeak, std::max(std::abs(il), std::abs(ir)));
    const bool clocked = bar > 0 && !frozen && (cur.len > 0 || hosted || (cycling && fnWhen == PwBpm));
    bool barTick = false, quantTick = false;
    if (clocked) {
      barTick = barPos == 0; quantTick = barTick || barPos == quantAt;
      if (quantTick) {
        quantFlash = PlexusRate / 16;
        const int64_t d = plexusQuantDivOf(set.p.quantDiv);
        if (barTick) { quantIndex = 0; barFlash = PlexusRate / 10; }
        ++quantIndex; quantAt = quantIndex >= d ? bar : (quantIndex * bar + d - 1) / d;
      }
    }
    if (barTick || quantTick || (fnEnding && (fnWhen == PwRound || cycN == Shortest)) || (fnEnding && fnWhen == PwNow)) service(barTick, quantTick);
    if (cycling) {                                      // the pedal's longest loop
      const int64_t would = fn == PfInsert || fn == PfInstut ? cur.len + cycN : fn == PfRevins ? cur.len + 2 * cycN : cycN;
      if (would + 2 >= PlexusMaxFrames && cycN >= Shortest) { finish(); say("Memory Limit"); service(false, false); }
    }
    float tIn, tFeed, tLoop, tDry;
    targets(tIn, tFeed, tLoop, tDry);
    gIn = slew(gIn, tIn, By); gFeed = slew(gFeed, tFeed, By); gLoop = slew(gLoop, tLoop, By); gDry = slew(gDry, tDry, By);
    // RESAMPLE: layers of its own come in beside the player, while something takes them in
    const bool takes = set.resample && tIn > 0 && !frozen && writing();
    if (takes != feeding && (takes || (gIn <= 0 && seam <= 0))) { feeding = takes; feedPick(takes); }
    float sl = 0, sr = 0;
    if (feeding) { feed(sl, sr); pl += sl; pr += sr; }
    if (writing() && gIn > 0 && tIn > 0 && !frozen) keep((il + sl) * gIn, (ir + sr) * gIn); else keepEnd();
    float ll = 0, lr = 0;                                // the loop as it is heard
    if (!frozen || freezeIn > 0) {
      // the seam: a recording's end dies away into its beginning, written before it is read
      if (seam > 0) {
        float a = 0, b = 0, c, d;
        Voice v = oldVoice; if (old.len > 0) { voice(v, a, b); if (!seamPan.flat()) seamPan.run(a, b); }
        const float x = float(Fade - seam) * By;
        read(seamAddr, c, d);
        put(seamAddr, (a * seamFeed + pl * seamIn) * (1 - x) + c * x, (b * seamFeed + pr * seamIn) * (1 - x) + d * x);
        if (tail > 0) {                                 // INSTUT: and after the copy, the loop with the same end
          float e = 0, f = 0; voice(tailVoice, e, f);
          put(tailAddr, e * tailFeed + pl * seamIn * (1 - x), f * tailFeed + pr * seamIn * (1 - x));
          ++tailAddr; --tail;
          if (!tailVoice.absolute && old.len > 0 && ++tailVoice.phase >= old.len) tailVoice.phase = 0;
        }
        ++seamAddr; --seam;
      }
      const bool playsHalf = fn == PfHalfDub && cur.len > 0;
      float dl = 0, dr = 0;
      if (cur.len > 0) {
        voice(dryVoice, dl, dr);
        if (playsHalf && halfStep) {                    // half way between two frames
          Voice v = dryVoice; v.phase = v.phase + 1 < cur.len ? v.phase + 1 : 0;
          float a, b; voice(v, a, b); dl = (dl + a) * .5f; dr = (dr + b) * .5f;
        }
      }
      if (fade > 0) {
        float a = 0, b = 0;
        if (old.len > 0 || oldVoice.absolute) voice(oldVoice, a, b);
        const float x = float(fade) * By;
        dl += (a - dl) * x; dr += (b - dr) * x;
        --fade;
        if (oldVoice.absolute) ++oldVoice.addr; else if (old.len > 0 && ++oldVoice.phase >= old.len) oldVoice.phase = 0;
      }
      float fl = 0, fr = 0;
      const bool wantFx = fxOnNow && cur.len > 0;
      if (wantFx || fxAmount > 0) {
        fxAmount = slew(fxAmount, wantFx ? 1.f : 0.f, By);
        if (cur.len > 0) fxSample(fl, fr); else fxAmount = 0;
      }
      if (!takeNow.flat()) { takeNow.run(dl, dr); takeNow.run(fl, fr); }
      const float a = fxAmount;
      ll = dl * (1 - a + a * mD) + fl * a * mG; lr = dr * (1 - a + a * mD) + fr * a * mG;
      if (writing()) {
        const bool rec = cycling && (fn == PfRecord || firstLoop), back = cycling && fn == PfRevins;
        float wl, wr;
        if (back) { wl = dl; wr = dr; }
        else {
          const float rl = dl * (1 - a + a * bD) + fl * a * bG, rr = dr * (1 - a + a * bD) + fr * a * bG;
          wl = (rec ? 0 : rl * gFeed) + pl * gIn; wr = (rec ? 0 : rr * gFeed) + pr * gIn;
          if (filters) { wl = lp.run(hp.run(wl, 0), 0); wr = lp.run(hp.run(wr, 1), 1); }
          const float peak = std::max(std::abs(wl), std::abs(wr));
          if (peak * limit > .98f) limit = std::max(.05f, .98f / peak); else limit = std::min(1.f, limit + (1 - limit) * .0006f + 1e-6f);
          wl *= limit; wr *= limit;
        }
        if (cycling) { put(W, wl, wr); ++W; ++cycN; }
        else if (playsHalf) {
          if (!halfStep) { halfL = wl; halfR = wr; }
          else { put(W, (halfL + wl) * .5f, (halfR + wr) * .5f); ++W; ++runN; refW = W; refPh = dryVoice.phase + 1; }
        } else { put(W, wl, wr); ++W; ++runN; refW = W; refPh = dryVoice.phase + 1; }
        high = std::max(high, W);
        if (post > 0 && --post == 0) commit();
      } else if (filters && cur.len > 0) { lp.run(hp.run(dl, 0), 0); lp.run(hp.run(dr, 1), 1); }   // (kept warm)
      // on
      if (cur.len > 0) {
        if (playsHalf) halfStep = !halfStep;
        if (!playsHalf || !halfStep) {
          if (cycling && fn == PfRevins) { if (--dryVoice.phase < 0) dryVoice.phase = cur.len - 1; }
          else if (cycling && fn == PfInsert && !firstLoop && cycN > Fade) {}   // (the loop waits where it was)
          else if (dryVoice.absolute) ++dryVoice.addr;
          else if (++dryVoice.phase >= cur.len) {
            dryVoice.phase = 0; trigFlash = trig == 0 ? PlexusRate / 10 : trigFlash;
            if (runOn && !cycling) { const int k = post; startRun(); post = k; if (k == 0 && !rewrites(lastEff)) runOn = false; }
          }
          if (dryVoice.phase == trig) trigFlash = PlexusRate / 10;
          if (cycling && fn == PfStack && !firstLoop && cycBar > 0 && cycN == cycBar) {
            // round the bar again, over what has just been recorded
            old.take(cur); oldVoice = dryVoice; oldVoice.old = !dryVoice.absolute; fade = Fade;
            dryVoice.absolute = true; dryVoice.addr = W - cycBar;
          }
        }
      }
      if (clocked) {
        if (ppq > 0) {
          double rate = double(ppq) * 4 / double(bar);
          for (int64_t b = bar; b > 0 && b < PlexusRate; b *= 2) rate *= .5;   // (a very short loop: the clock slows down)
          syncPhase += rate; if (syncPhase >= 1) { syncPhase -= 1; ++syncCount; }
        }
        if (++barPos >= bar) barPos = 0;
      }
      if (freezeIn > 0 && --freezeIn == 0) { if (runOn) commit(); post = 0; frozen = true; }
    }
    ll *= gLoop; lr *= gLoop;
    if (feeding) { const float k = set.knob[PkDryLoop], g = gIn * (k >= .5f ? 1.f : 2 * k); ll += sl * g; lr += sr * g; }   // (heard as it goes in)
    if (feeding || heardLimit < 1 || edges.n || !takeNow.flat()) {   // (what is fed in or put to a side may go over)
      const float peak = std::max(std::abs(ll), std::abs(lr));
      if (peak * heardLimit > .98f) heardLimit = .98f / peak; else heardLimit = std::min(1.f, heardLimit + (1 - heardLimit) * .0006f + 1e-6f);
      ll *= heardLimit; lr *= heardLimit;
    }
    if (loopOut) { loopOut[2 * i] = ll; loopOut[2 * i + 1] = lr; }
    out[2 * i] = ll + il * gDry; out[2 * i + 1] = lr + ir * gDry;
    outPeak = std::max(outPeak, std::max(std::abs(out[2 * i]), std::abs(out[2 * i + 1])));
  }
  for (int *f : {&flash, &barFlash, &quantFlash, &trigFlash}) *f = std::max(0, *f - frames);
  // the loop's picture, a few columns a block
  for (int k = 0; k < 8 && pictureAt < PlexusPicture && cur.len > 0; ++k, ++pictureAt) {
    float p = 0; int h = 0;
    const int64_t a = cur.len * pictureAt / PlexusPicture, b = cur.len * (pictureAt + 1) / PlexusPicture;
    for (int64_t q = a; q < b; q += std::max<int64_t>(1, (b - a) / 48)) { float l, r; read(cur.at(q, h), l, r); p = std::max(p, std::max(std::abs(l), std::abs(r))); }
    picture[size_t(pictureAt)] = uint8_t(std::clamp(std::sqrt(p), 0.f, 1.f) * 255);
  }
}
int PlexusEngine::syncPulses(int) { const int n = syncCount; syncCount = 0; return n; }

void PlexusEngine::fill(PlexusReport &r) {
  const int eff = effective();
  r.func = uint8_t(eff == FnTails ? int(PfNone) : eff); r.when = uint8_t(fnWhen);
  r.mode = !playing && cur.len > 0 ? PmStopped : cur.len <= 0 && !cycling ? PmReset : fn == PfPause ? PmPaused : scrolling ? PmScroll : eff == FnTails ? PmTails : eff == PfOverdub ? PmOverdub : eff == PfNone ? PmSample : PmFunction;
  auto ledOf = [](int f) { return f == PfMultiply || f == PfStack ? 0 : f == PfInsert || f == PfInstut || f == PfRevins ? 1 : f == PfReplace || f == PfSubstitute ? 2 : f == PfOverdub || f == PfHalfDub ? 3 : f == PfRecord ? 4 : -1; };
  for (int k = 0; k < 5; ++k) r.led[size_t(k)] = scrolling && k > 0 ? PlexusLight::Off : PlexusLight::Green;
  if (cur.len <= 0) for (int k : {2, 3}) r.led[size_t(k)] = PlexusLight::Off;
  if (dub) r.led[3] = fn != PfNone || dubEnding ? PlexusLight::Orange : PlexusLight::Red;
  if (fn != PfNone) {
    const int l = ledOf(fn); const uint8_t c = fnEnding ? PlexusLight::Orange : PlexusLight::Red;
    if (l >= 0) r.led[size_t(l)] = c; else r.led.fill(c);
  }
  if (next.func != PfNone) { const int l = ledOf(next.func); if (l >= 0) r.led[size_t(l)] = PlexusLight::Orange; else r.led.fill(PlexusLight::Orange); }
  if (flash > 0) r.led.fill((flash / 2200) % 2 ? PlexusLight::Red : PlexusLight::Off);
  r.quantLed = quantFlash > 0; r.barLed = barFlash > 0; r.trigLed = trigFlash > 0;
  r.length = cur.len; r.bar = bar; r.phase = dryVoice.phase; r.trig = trig; r.recorded = cycling ? cycN : 0;
  r.fxPhase = fxOnNow && cur.len > 0 ? (fxNow.pos + fxOffset) : -1;
  if (r.fxPhase != -1) r.fxPhase -= std::floor(r.fxPhase / double(cur.len)) * double(cur.len);
  const int64_t n = cycling && (fn == PfMultiply || fn == PfStack || fn == PfRecord || firstLoop) ? cycN : cur.len + (cycling ? cycN : 0);
  r.cycles = bar > 0 && n > 0 ? int((n + bar - 1) / bar) : n > 0 ? 1 : 0;
  r.undo = levels; r.fxSwitch = fxOnNow ? fxTop : -1;
  r.fxOn = 0; for (int k = 0; k < fxCount; ++k) if (fxList[size_t(k)] < PlexusSwitches) r.fxOn = uint16_t(r.fxOn | 1u << fxList[size_t(k)]);
  { const auto *t = scrolling ? takeAt(scrollWant) : nullptr; r.takePan = t ? t->pan : 0; }
  r.hand = uint8_t(playerFunc()); r.byHand = (fn != PfNone && fnSwitch == -2) || (dub && dubSwitch == -2);
  r.layers = layerCount(); r.feeding = feeding ? headCount : 0;
  r.hosted = hosted; r.overdub = dub; r.muted = fn == PfMute; r.decayHeld = decayHeld;
  r.scroll = scrollWant; r.scrollMost = scrollMost(); r.scrolling = scrolling;
  r.messageSerial = messages; std::memcpy(r.message, message, sizeof message);
  r.loopId = id; r.inPeak = inPeak; r.outPeak = outPeak; inPeak = outPeak = 0;
  r.unwritten = (std::max<int64_t>(0, Memory - high) + std::max<int64_t>(0, Stems - stemW)) * int64_t(2 * sizeof(int16_t));
  r.picture = picture;
}
void PlexusEngine::collect(PlexusLoop &p) {
  p.audio.resize(size_t(shot.len) * 2); p.bar = shotBar; p.trig = shotTrig; p.id = shotId;
  for (int k = 0; k < shot.n; ++k) {
    const auto &s = shot.seg[size_t(k)];
    const int64_t end = k + 1 < shot.n ? shot.seg[size_t(k + 1)].phase : shot.len;
    for (int64_t q = s.phase; q < end; ++q) {
      const int16_t *m = cell(s.addr + (q - s.phase));
      int16_t a = m[0], b = m[1];
      if (shotEdges.n) { float l = float(a), r = float(b); shotEdges.run(s.addr + (q - s.phase), l, r); a = int16_t(std::clamp(std::lrint(l), -32768l, 32767l)); b = int16_t(std::clamp(std::lrint(r), -32768l, 32767l)); }
      p.audio[size_t(q) * 2] = a; p.audio[size_t(q) * 2 + 1] = b;
    }
  }
  haveCapture.store(false, std::memory_order_release);
}
} // namespace amalthea
