// ATTIC's modulation (spec/modulation.md): AGITATION, PEAK and CONTROL, wired by depth onto parameters in their
// normalised range. POLYADIC: every place a parameter is evaluated (a view) holds its own instance of every
// modulator wired to it, and each instance holds views of its own parameters in turn; with polyadic off an instance
// gives the modulator's one shared value instead. Everything steps once a 64-sample block.
#include "attic_mod.hpp"
#include <climits>
#include <random>
namespace amalthea {
namespace attic {
namespace {
inline uint32_t lcg(uint32_t x) { return x * 1664525u + 1013904223u; }
inline float unit01(uint32_t x) { return float(x) * 2.3283064e-10f; }
enum AgP { AgFreq, AgAmp, AgEase, AgPeriodicity, AgSlant, AgJitter, AgRun, AgPolyadic };
enum PkP { PkTrigger, PkTime, PkSlant, PkAmplitude, PkDelay, PkRepeats, PkEase, PkHold, PkChance, PkInfRepeat, PkPolyadic };
enum CtP { CtAmp, CtDelay, CtSmooth, CtSkew, CtLoop, CtRun, CtPolyadic };
enum LfP { LfRate, LfWave, LfAmp, LfPhase, LfSpread, LfPolyadic };
enum FoP { FoAmp, FoFloor, FoAttack, FoRelease, FoPolyadic };
enum StP { StRate, StCount, StGlide, StAmp, StStep1, StPolyadic = StStep1 + 8 };
enum ChP { ChSpeed, ChAmp, ChChaos, ChPolyadic };
int polyadicSlot(int kind) {
  switch (kind) {
    case AmLfo: return LfPolyadic;
    case AmFollow: return FoPolyadic;
    case AmSteps: return StPolyadic;
    case AmChaos: return ChPolyadic;
    default: return kind == AmAgitation ? AgPolyadic : kind == AmPeak ? PkPolyadic : CtPolyadic;
  }
}

// PEAK's curve (§3.5): a cubic Bezier whose inner points move through five anchors as ease goes from -1 to 1.
float peakShape(float u, float e) {
  static const float a[5][2] = {{0, 0}, {0, 1}, {1.f / 3, 2.f / 3}, {1, 0}, {1, 1}};
  float c0, c1;
  if (e >= 1) { c0 = 1; c1 = 1; }
  else {
    const float x = std::max(0.f, 4 * e);
    const int k = std::min(3, int(x));
    const float fr = x - float(k);
    c0 = a[k][0] + fr * (a[k + 1][0] - a[k][0]);
    c1 = a[k][1] + fr * (a[k + 1][1] - a[k][1]);
  }
  const float v = 1 - u;
  float b = 3 * v * v * u * c0 + 3 * v * u * u * c1 + u * u * u;
  if (c0 == 0) b += (1 - c1) * (b * b * b - b);
  return b;
}
} // namespace

float ModSystem::View::eval(ModSystem &sys, const AtticParamDef &p, float baseNorm, bool isBool) {
  if (block == sys.block) return cached;
  block = sys.block;
  float sum = 0;
  for (auto &c : conns) sum += c.inst->value() * sys.patch->wires[size_t(c.wire)].scale;
  if (isBool) cached = (atticFromNorm(p, baseNorm) > 0) != (sum > 0) ? 1.f : 0.f;
  else cached = atticFromNorm(p, std::clamp(baseNorm + sum, 0.f, 1.f));
  return cached;
}

void ModSystem::View::take(View &o, const std::vector<int> &wireFrom) {
  block = o.block; cached = o.cached;
  for (auto &c : conns) {
    const int w = wireFrom[size_t(c.wire)];
    if (w < 0) continue;
    for (auto &x : o.conns) if (x.wire == w) { c.inst->take(*x.inst, wireFrom); break; }
  }
}
void ModSystem::Inst::take(Inst &o, const std::vector<int> &wireFrom) {
  rng = o.rng;
  phase = o.phase; dir = o.dir; running = o.running; jit = o.jit; from = o.from; to = o.to;
  prevTrig = o.prevTrig; ok = o.ok; lastAmp = o.lastAmp; y = o.y; dc = o.dc; stage = o.stage; idx = o.idx;
  std::swap(buf, o.buf); w = o.w; v = o.v; d = o.d; y1 = o.y1; y2 = o.y2;
  ph = o.ph; env = o.env; si = o.si; sy = o.sy; cx = o.cx; cy = o.cy; cz = o.cz;
  for (size_t k = 0; k < views.size() && k < o.views.size(); ++k) views[k].take(o.views[k], wireFrom);
}
void ModSystem::inherit(ModSystem &o, const std::vector<int> &modFrom, const std::vector<int> &wireFrom) {
  block = o.block;
  level = o.level;
  for (size_t m = 0; m < shared.size(); ++m) {
    const int j = modFrom[m];
    if (j < 0) continue;
    auto &s = shared[m]; auto &x = o.shared[size_t(j)];
    s.wanted = x.wanted; s.out = x.out; lastOut[m] = o.lastOut[size_t(j)];
    s.inst->take(*x.inst, wireFrom);
  }
}

ModSystem::Inst::Inst(ModSystem &s, int m, int depth) : sys(s), mod(m) {
  rng = sys.seed();
  const auto &def = atticModKindDef(sys.patch->mods[size_t(m)].kind);
  views.resize(size_t(def.slots));
  if (depth < 6)   // (Atelier refuses loops; a recipe never makes one, the depth keeps a bad file finite)
    for (size_t k = 0; k < sys.patch->wires.size(); ++k) {
      const auto &w = sys.patch->wires[k];
      if (w.toMod && w.target == m && w.source >= 0 && size_t(w.source) < sys.patch->mods.size() && w.slot >= 0 && w.slot < def.slots)
        views[size_t(w.slot)].conns.push_back({std::make_unique<Inst>(sys, w.source, depth + 1), int(k)});
    }
  init();
}

float ModSystem::Inst::param(int slot) {
  const auto &m = sys.patch->mods[size_t(mod)];
  const auto &def = atticModKindDef(m.kind);
  const auto &p = def.params[slot];
  auto &v = views[size_t(slot)];
  if (v.conns.empty()) return m.v[size_t(slot)];
  return v.eval(sys, p, atticToNorm(p, m.v[size_t(slot)]), p.flags & ApfBool);
}

void ModSystem::Inst::init() {   // the starting state, from the base values (no modulation)
  const auto &m = sys.patch->mods[size_t(mod)];
  if (m.kind == AmAgitation) {
    const float sf = 0.5f + 0.5f * m.v[AgSlant];
    const float kp = std::pow(1 - m.v[AgPeriodicity], 1.5f);
    const uint32_t x1 = lcg(rng), x2 = lcg(x1), x3 = lcg(x2), x4 = lcg(lcg(x3));
    phase = x2;
    const float a = std::pow(unit01(x3), kp), b = std::pow(unit01(x4), kp);
    dir = unit01(x1) > sf;
    from = 2 * (dir ? a : 1 - a) - 1;
    to = 2 * (dir ? 1 - b : b) - 1;
    rng = lcg(x4);
    jit = 1 + m.v[AgJitter] * float(int32_t(rng)) * 4.656612873e-10f;
    running = true;
  } else if (m.kind == AmControl) {
    const int n = int(std::ceil(sys.fs * 0.3125)) + 2;
    buf.assign(size_t(n), 0.f);
    w = n - 1;
  }
  else if (m.kind == AmLfo) {   // where it starts: its PHASE, each instance apart by up to SPREAD of a cycle
    rng = lcg(rng);
    ph = std::fmod(double(m.v[LfPhase]) + double(m.v[LfSpread]) * unit01(rng), 1.0);
  } else if (m.kind == AmChaos) {   // somewhere on the attractor's way in, a little apart each instance
    rng = lcg(rng); cx = 0.1 + 8 * unit01(rng);
    rng = lcg(rng); cy = 8 * unit01(rng) - 4;
    rng = lcg(rng); cz = 15 + 15 * unit01(rng);
  }
}

float ModSystem::Inst::value() {
  if (param(polyadicSlot(sys.patch->mods[size_t(mod)].kind)) <= 0) {
    auto &sh = sys.shared[size_t(mod)];
    sh.wanted = true;
    return sh.out;
  }
  const float y = step();
  sys.lastOut[size_t(mod)] = y;
  return y;
}

float ModSystem::Inst::step() {
  const float x = sys.cr;
  switch (sys.patch->mods[size_t(mod)].kind) {
    case AmAgitation: {
      const float freq = param(AgFreq), amp = param(AgAmp), ease = param(AgEase), per = param(AgPeriodicity),
                  slant = param(AgSlant), jitter = param(AgJitter);
      const bool run = param(AgRun) > 0;
      const float P = x / std::max(freq, 1e-11f);
      const float sf = 0.5f + 0.5f * slant;
      const float Lup = 2 + sf * (P - 4), Ldn = P - Lup;
      const float A = amp * 0.5f;
      const float ke = ease >= 0 ? (1 - ease) * (1 - ease) : 1 / ((1 + ease) * (1 + ease));
      const float kp = std::pow(1 - per, 1.5f);
      if (run) running = true;
      else if (!running) return from * A;
      auto seglen = [&](float a, float b) { return b < a ? Ldn : Lup; };
      const float dur = std::max(jit * seglen(from, to), 2.f);
      const uint32_t inc = uint32_t(std::min(4294967295.0, 4294967296.0 / double(dur)));
      const uint32_t before = phase;
      phase += inc;
      if (phase < before) {   // the segment ended: a new target
        from = to;
        const bool old = dir;
        dir = !dir;
        rng = lcg(rng);
        const float r = std::pow(unit01(rng), kp);
        to = 2 * (old ? r : 1 - r) - 1;
        rng = lcg(rng);
        jit = 1 + jitter * float(int32_t(rng)) * 4.656612873e-10f;
        const float nd = std::max(jit * seglen(from, to), 2.f);
        phase = uint32_t(std::min(4294967295.0, double(dur) * double(phase) / double(nd)));
        if (!run) { phase = 0; running = false; }
      }
      const float u = std::pow(float(phase) * 2.3283064e-10f, ke);
      const float s = u * u * (3 - 2 * u);
      return (from + (to - from) * s) * A;
    }
    case AmPeak: {
      const bool trig = param(PkTrigger) > 0, hold = param(PkHold) > 0, inf = param(PkInfRepeat) > 0;
      const float time = param(PkTime), slant = param(PkSlant), amplitude = param(PkAmplitude), delay = param(PkDelay),
                  repeats = param(PkRepeats), ease = param(PkEase), chance = param(PkChance);
      const float T = time * x;
      const int n = std::max(1, int(repeats));
      const float r = (0.5f + 0.5f * slant) * T / float(n), f = (0.5f - 0.5f * slant) * T / float(n);
      const float a = std::max(amplitude, 0.001f), m = 1 / a, k = 2 * m;
      auto soft = [&](float z) { return z >= k ? z : z * z / (4 * m) + m; };
      const float r2 = soft(r), f2 = soft(f);
      const float R = r2 > k ? r2 + (f - f2) : r2;
      const float F = f2 + (f2 > k ? (r - r2) : 0);
      const float up = 1 / R, down = -1 / F;
      const float Dly = delay * x / float(n);
      const float Tot = float(n) * (a * (R + F) + Dly);
      const float e = 0.5f + 0.5f * ease;
      enum { Idle, Rise, Fall, Hold };
      const float NegInf = -std::numeric_limits<float>::infinity();
      if (stage == Hold) { if (y == lastAmp) y = a; lastAmp = a; }
      const bool edge = trig && !prevTrig, release = prevTrig && !trig;
      prevTrig = trig;
      enum Next { Dispatch, Roll, FallStep } next = Dispatch;
      if ((stage == Idle && dc == NegInf) ? (edge || inf) : edge) {
        dc = 0; idx = 1;
        if (Dly > 0) { dc = 1; next = Dispatch; } else next = Roll;
      } else if (release && hold && ok) {
        stage = Fall; dc = NegInf; next = FallStep;
      } else if (dc >= Dly) next = Roll;
      else if (dc != NegInf) dc += 1;
      bool top = false, end = false;
      if (next == Roll) {
        rng = lcg(rng);
        const float u = unit01(rng);
        ok = u < chance;
        if (idx > 1 || u < chance) {
          stage = Rise; y += up * (dc - Dly); dc = NegInf;
          y += up; top = y >= a;
        } else {
          dc = inf ? dc + 1 - Tot : NegInf;
          next = Dispatch;
        }
      }
      if (next == FallStep || (next == Dispatch && stage == Fall)) {
        y += down;
        if (y >= a) top = true; else if (y <= 0) end = true;
      } else if (next == Dispatch) {
        if (stage == Rise) y += up;
        top = y >= a;
      }
      if (top) {
        if (hold && trig) { stage = Hold; y = a; }
        else { stage = Fall; y = a + (y - a) * down / up; if (y <= 0) end = true; }
      }
      if (end) {
        stage = Idle;
        if (idx < n) { dc = y / down; idx += 1; y = 0; }
        else if (inf) { dc = y / down; idx = 1; y = 0; }
        else y = 0;
      }
      return peakShape(std::clamp(y / a, 0.f, 1.f), e) * a;
    }
    case AmControl: {
      const float amp = param(CtAmp), delay = param(CtDelay), smooth = param(CtSmooth), skew = param(CtSkew), loop = param(CtLoop);
      const bool run = param(CtRun) > 0;
      auto coef = [&](float s) { const float den = s * smooth * x; return den > 0 ? std::min(6.284f / den, 1.f) : 1.f; };
      const float cU = coef(1 + skew), cD = coef(1 - skew);
      const float D = delay * x;
      if (run) v = amp * 0.5f;
      const float g = loop * loop * (3 - 2 * loop);
      const int N = int(buf.size());
      ++w;
      buf[size_t(w % N)] = v + (d - v) * g;
      const int i = int(D);
      const float fr = D - float(i);
      const float b0 = buf[size_t(((w - i) % N + N) % N)], b1 = buf[size_t(((w - i - 1) % N + N) % N)];
      d = b0 + (b1 - b0) * fr;
      y1 += (d - y1) * (d - y1 > 0 ? cU : cD);
      y2 += (y1 - y2) * (y1 - y2 > 0 ? cU : cD);
      return y2;
    }
    case AmLfo: {   // a steady wave: SINE, TRIANGLE, SQUARE, SAW UP, SAW DOWN; bipolar, as AGITATION
      const float rate = param(LfRate), amp = param(LfAmp);
      const int wave = std::clamp(int(std::lround(param(LfWave))), 0, 4);
      ph += double(rate) / double(x);
      ph -= std::floor(ph);
      const float u = float(ph);
      float s;
      switch (wave) {
        case 1: s = 1 - 4 * std::fabs(u - 0.5f); break;
        case 2: s = u < 0.5f ? 1.f : -1.f; break;
        case 3: s = 2 * u - 1; break;
        case 4: s = 1 - 2 * u; break;
        default: s = std::sin(6.2831853f * u); break;
      }
      return s * amp * 0.5f;
    }
    case AmFollow: {   // the patch's own loudness, above FLOOR: up at ATTACK, down at RELEASE; unipolar, as PEAK
      const float amp = param(FoAmp), floor = std::min(param(FoFloor), -1.f), attack = param(FoAttack), release = param(FoRelease);
      const float db = 20 * std::log10(std::max(sys.level, 1e-6f));
      const float e = std::clamp((db - floor) / -floor, 0.f, 1.f);
      const float t = e > env ? attack : release;
      const float c = t > 0 ? 1 - std::exp(-1 / (t * x)) : 1.f;
      env += (e - env) * c;
      return env * amp;
    }
    case AmSteps: {   // COUNT values in turn at RATE, a GLIDE between them (of a step's time); bipolar
      const float rate = param(StRate), glide = param(StGlide), amp = param(StAmp);
      const int count = std::clamp(int(std::lround(param(StCount))), 2, 8);
      ph += double(rate) / double(x);
      if (ph >= 1) { ph -= std::floor(ph); si = (si + 1) % count; }
      if (si >= count) si = 0;
      const float to = param(StStep1 + si) * amp * 0.5f;
      const float t = glide / std::max(rate, 1e-3f);
      const float c = t > 0 ? 1 - std::exp(-1 / (t * x)) : 1.f;
      sy += (to - sy) * c;
      return sy;
    }
    case AmChaos: {   // Lorenz's attractor at SPEED; CHAOS from a steady swing (rho 24) to a wild one (rho 60); bipolar
      const float speed = param(ChSpeed), amp = param(ChAmp), chaos = param(ChChaos);
      const double rho = 24 + 36 * double(chaos), h = double(speed) / double(x) / 4;
      for (int k = 0; k < 4; ++k) {
        const double dx = 10 * (cy - cx), dy = cx * (rho - cz) - cy, dz = cx * cy - 8.0 / 3.0 * cz;
        cx += h * dx; cy += h * dy; cz += h * dz;
      }
      if (!std::isfinite(cx) || !std::isfinite(cy) || !std::isfinite(cz) || std::fabs(cx) > 1e3) { cx = 0.1; cy = 0; cz = 20; }
      return std::clamp(float(cx / (8 + 0.25 * rho)), -1.f, 1.f) * amp * 0.5f;
    }
  }
  return 0;
}

uint32_t ModSystem::seed() { return seeder(); }

void ModSystem::rebuild(const AtticPatch &p, double rate) {
  patch = &p;
  fs = rate;
  cr = float(rate / 64.0);
  shared.clear();
  lastOut.assign(p.mods.size(), 0.f);
  for (size_t m = 0; m < p.mods.size(); ++m) {
    Shared s;
    s.inst = std::make_unique<Inst>(*this, int(m), 0);
    shared.push_back(std::move(s));
  }
}
void ModSystem::beginBlock() {
  ++block;
  for (auto &s : shared)
    if (s.wanted) { s.wanted = false; s.out = s.inst->step(); lastOut[size_t(&s - shared.data())] = s.out; }
}
ModSystem::View ModSystem::makeView(int processor, int slot) {
  View v;
  for (size_t k = 0; k < patch->wires.size(); ++k) {
    const auto &w = patch->wires[k];
    if (!w.toMod && w.target == processor && w.slot == slot && w.source >= 0 && size_t(w.source) < patch->mods.size())
      v.conns.push_back({std::make_unique<Inst>(*this, w.source, 0), int(k)});
  }
  return v;
}
} // namespace attic
} // namespace amalthea
