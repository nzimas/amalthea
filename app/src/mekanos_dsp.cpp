// MEKANOS's voice (mekanos.hpp): one macro oscillator struck by a sequencer that decides as it goes.
//
// The clock is DRUMATIC's (the row's CLOCK a ratio of it: 1/2X .. 2X). At each step the POINTER moves: on by one (back
// by one, REVERSED), or, by CHAIN's odds, to one of the steps the step permits (its EXITS: a Markov walk through a
// network of permissions), or where a CROSS lane set to ADDRESS pushes it. The step plays if its RANK is under HITS (DENSITY), and if no other row struck within YIELD
// (one hit at a time). At each turn of the loop MUTATE may move one hit, add or take one exit (the matrix rewriting
// itself) or change one step's model, and now and then the loop goes home again. The RULE counts another row's hits (or its own) and, at COUNT, does its thing.
//
// Every one of those choices comes from a logistic map (CHAOS its parameter) seeded by the pattern each time the
// transport starts: the same pattern plays the same each time. Nothing is dice.
//
// A hit takes its step's locks, LFO A and B as they stand then, and the CROSS lanes' DECAY and MODEL as they stand then
// (sampled at the hit, as Autechre's sequencers sample); PITCH, TIMBRE, COLOR, LEVEL and CRUSH lanes move all the time.
// A roll is a run of hits faster or slower by CURVE (each interval × 0.75 .. 1.33), each PITCH semitones on, TIMBRE
// opening as it goes; never with RATCHETS off.
//
// A step plays its KIT sound (VOICES KIT: by CHANCE another of the kit; ALL: another of the kit on any of the 47 models,
// the choice the pattern's chaos makes, so it repeats). Two voices: a hit takes the quieter, so a drone or a pad rings
// on under the hits that follow it. The row's sum goes through BENT when it is on (bent_dsp.hpp).
//
// The oscillators render twelve frames at a time (mekanos_osc.cpp), their controls set before each twelve; the
// amplitude envelope (ATTACK from where it stands, an exponential DECAY), the pitch envelope, BITS and RATE frame by frame.
#include "mekanos.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr float Sr = 44100.f;
inline float clampf(float x, float a, float b) { return x < a ? a : x > b ? b : x; }
inline uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
inline float sat(float x) { if (x > 3.f) return 1.f; if (x < -3.f) return -1.f; const float x2 = x * x; return x * (27.f + x2) / (27.f + 9.f * x2); }
inline float hashUni(uint32_t h) { return float(mix32(h) >> 8) * (1.f / 16777216.f); }
// an LFO's value (-1 .. 1) at a phase in cycles
float lfoAt(int shape, double ph, uint32_t seed) {
  const double f = ph - std::floor(ph);const long long i = (long long)std::floor(ph);
  switch (shape) {
  case 1: return float(std::sin(f * 6.283185307));
  case 2: return float(f < .5 ? 4 * f - 1 : 3 - 4 * f);
  case 3: return float(2 * f - 1);
  case 4: return f < .5 ? 1.f : -1.f;
  case 5: return hashUni(uint32_t(i) * 0x9e3779b9u ^ seed) * 2 - 1;
  case 6: { const float a = hashUni(uint32_t(i) * 0x9e3779b9u ^ seed) * 2 - 1, b = hashUni(uint32_t(i + 1) * 0x9e3779b9u ^ seed) * 2 - 1;
            const float s = float(f * f * (3 - 2 * f)); return a + (b - a) * s; }
  default: return 0;
  }
}
const int RateHold[MekanosRates] = {1, 2, 3, 4, 6, 9, 11};
} // namespace

MekanosVoice::MekanosVoice() { for (auto &v : part) v.osc.reset(); mutModel.fill(-1); bent.prepare(Sr, 1); }

void MekanosVoice::render(const MekanosPatch &p0, const MekanosCtx &c, float *out, int n) {
  sig.hits = 0;
  // ---- the knobs with the MOD MATRIX's macros (a full swing moves a knob half its travel each way): the kit's
  // TIMBRE, COLOR, NOTE, DECAY, PITCH DECAY and crush move at each hit; CHAIN and MUTATE here
  MekanosPatch p = p0;
  auto move = [&](int k, float m) { p.v[size_t(k)] = int16_t(std::clamp(int(std::lround(p.v[size_t(k)] + m * .5f * MekanosKnob)), 0, MekanosKnob)); };
  const int crushUp = c.macro[5] > 0 ? int(std::lround(c.macro[5] * 4)) : 0;
  const float crossScale = clampf(1 + c.macro[6], 0, 2);
  move(MpChain, c.macro[7]); move(MpMutate, c.macro[8]);
  const int sounds = std::clamp(int(p.sounds), 1, MekanosSounds);
  auto kit = [&](int snd, int k) { return mekanosSoundValue(p, snd, k); };
  const int len = mekanosLength(p), rot = p.v[MpRotate];
  const float chainOdds = p.v[MpChain] / 1000.f, mutateOdds = p.v[MpMutate] / 1000.f;
  const float rollOdds = c.noRatchets ? 0.f : p.v[MpRoll] / 1000.f;
  auto stepOf = [&](int slot) -> const MekanosStep & { return p.step[size_t(((slot - rot) % len + len) % len)]; };

  // ---- the rows heard: the CROSS lanes' sources, the RULE's count, YIELD's last hit of another row
  auto rowSig = [&](int from) -> const HolosRowSignal * { return c.rows && from > 0 && from <= HolosRowsMax ? &c.rows[from - 1] : nullptr; };
  float lane[2] = {0, 0}, laneDepth[2] = {0, 0};int laneTo[2] = {-1, -1};
  for (int l = 0; l < 2; ++l) {
    const int base = l ? MpX2From : MpX1From;
    const HolosRowSignal *s = rowSig(p.v[size_t(base)]);
    float &e = l ? env2 : env1;
    e += ((s ? std::max(s->env, s->level) : 0.f) - e) * .35f;
    if (!s) continue;
    lane[l] = clampf(e, 0, 1);laneTo[l] = p.v[size_t(base + 1)];
    laneDepth[l] = clampf((p.v[size_t(base + 2)] - 500) / 500.f * crossScale, -2, 2);
  }
  auto crossOf = [&](int to) { float x = 0; for (int l = 0; l < 2; ++l) if (laneTo[l] == to) x += laneDepth[l] * lane[l]; return x; };
  auto laneOf = [&](int to) { float x = 0; for (int l = 0; l < 2; ++l) if (laneTo[l] == to) x = std::max(x, lane[l]); return x; };   // (the source's contour itself)
  const bool clocked = c.running && c.frame >= 0;
  if (c.rows && clocked)
    for (int j = 0; j < HolosRowsMax; ++j) if (j != c.self && c.rows[j].hits) { lastOther = c.frame; break; }
  if (clocked) if (const HolosRowSignal *s = rowSig(p.v[MpRuleWhen])) count += p.v[MpRuleWhen] - 1 == c.self ? 0 : s->hits;   // (its own: counted below)

  // ---- the chaos: a logistic map, seeded by the pattern at the transport's start
  const double rr = 3.6 + .4 * (p.v[MpChaos] / 1000.0);
  auto chaosUni = [&] { chaos = rr * chaos * (1 - chaos); if (!(chaos > 1e-9 && chaos < 1 - 1e-9)) chaos = .1 + .8 * hashUni(chaosSeed++); return float(std::asin(std::sqrt(chaos)) * .63661977); };
  auto restart = [&] {
    chaosSeed = p.seed;chaos = .05 + .9 * hashUni(p.seed ^ 0x6d2b79f5u);pos = -1;reverse = c.direction != 0;count = 0;
    muteUntil = shortUntil = octaveUntil = -1;rollNext = false;swap = 0;pendingN = 0;mutMask = 0;
    mutModel.fill(-1);mutExits.fill(0);
    turns = FeelTurns{};turns.r = mix32(p.seed) | 1;
  };
  if (chaosPattern != p.seed) { chaosPattern = p.seed; restart(); }

  // ---- the clock: this render's hits (a roll's later hits wait in `pending`)
  struct Ev { int at;Hit h; };
  Ev ev[48];int evN = 0;
  auto add = [&](double t, double p0f, const Hit &h) {
    if (t < p0f + n) { if (evN < 48) ev[evN++] = {std::clamp(int(t - p0f), 0, n - 1), h}; }
    else if (pendingN < 48) { pending[pendingN] = h; pending[pendingN].at = t; ++pendingN; }
  };
  view.length = len;
  if (clocked) {
    const double p0f = c.frame, p1 = p0f + n;
    const float ratio = mekanosClockRatio(p.v[MpClock]);
    const double stepLen = 60.0 / std::max(1.f, c.bpm) / 4.0 * Sr / ratio;
    const double swing = (ratio == 1 || ratio == .5f) ? clampf(c.swing, 0, .9f) * .5 * stepLen : 0;
    if (c.rewind) { lastStep = -(1LL << 62); restart(); }
    if (lastStep > -(1LL << 61) && lastStepLen > 0 && stepLen != lastStepLen) lastStep = (long long)std::floor(double(lastStep) * lastStepLen / stepLen + 1e-6);
    lastStepLen = stepLen;
    if (lastStep > -(1LL << 61) && double(lastStep) * stepLen > p1 + stepLen) { lastStep = -(1LL << 62); restart(); }   // (the transport went back)
    if (lastStep <= -(1LL << 61) && p0f < stepLen) restart();   // (a start from the top: the pattern from its beginning)
    for (int i = 0; i < pendingN;) {   // a roll's hits that fall here
      if (pending[i].at < p1) { const Hit q = pending[i]; pending[i] = pending[--pendingN]; if (q.at >= p0f - 1 && evN < 48) ev[evN++] = {std::clamp(int(q.at - p0f), 0, n - 1), q}; }
      else ++i;
    }
    const double yieldFrames = p.v[MpYield] * .06 * Sr / 1000;
    const float nudgeK = p.v[MpNudge] / 1000.f;
    for (long long st = (long long)std::floor((p0f - swing) / stepLen) - 1; double(st) * stepLen < p1; ++st) {
      const double t = double(st) * stepLen + ((st & 1) ? swing : 0.0);
      if (t < p0f || t >= p1 || st <= lastStep) continue;
      lastStep = st;
      // the POINTER
      const int was = pos;
      if (pos < 0) pos = reverse ? len - 1 : 0;
      else {
        const MekanosStep &from = stepOf(pos);
        if (chainOdds > 0 && chaosUni() < chainOdds) {   // a jump the step permits (one of its EXITS, as rewritten), or anywhere
          const int idx = ((pos - rot) % len + len) % len;
          const uint32_t ex = (from.exits ^ mutExits[size_t(idx)]) & (len >= 32 ? ~0u : (1u << len) - 1);
          if (ex) { int k = int(chaosUni() * float(__builtin_popcount(ex))), j = 0; for (; j < len; ++j) if (ex >> j & 1 && k-- == 0) break; pos = (std::min(j, len - 1) + rot) % len; }
          else pos = int(chaosUni() * len) % len;
        }
        else pos = reverse ? pos - 1 : pos + 1;
        const float addr = crossOf(MxAddress);
        if (std::fabs(addr) > .35f) pos += int(std::lround(addr * len * .5f));
        pos = ((pos % len) + len) % len;
      }
      // a turn of the loop (back at its start): MUTATE, and now and then home again
      if (was >= 0 && pos == (reverse ? len - 1 : 0)) {
        if ((mutMask || mutExits != decltype(mutExits){}) && chaosUni() < .25f) { mutMask = 0; mutModel.fill(-1); mutExits.fill(0); }
        else if (mutateOdds > 0 && chaosUni() < mutateOdds) {
          const int a = int(chaosUni() * len) % len, b = int(chaosUni() * len) % len;
          if (mekanosPlays(p, a) != mekanosPlays(p, b)) mutMask ^= (1u << a) | (1u << b);   // a hit moved
          if (chainOdds > 0 && chaosUni() < .6f) mutExits[size_t(int(chaosUni() * len) % len)] ^= 1u << (int(chaosUni() * len) % len);   // an exit added or taken
          if (chaosUni() < .5f) {   // one step takes another's model
            const int to = int(chaosUni() * len) % len, from = int(chaosUni() * len) % len;
            const int m = stepOf(from).model;
            mutModel[size_t(to)] = int8_t(m >= 0 ? m : p.v[MpModel]);
          }
        }
      }
      view.step = pos;   // (the pointer; a step that sounds below takes its place, COMPLEXITY's turns included)
      // COMPLEXITY: now and then a bar plays up (rhythm_feel.hpp)
      long long play[2];double later[2];
      const int plays = turns.map(st, len, c.complexity, play, later);
      for (int k = 0; k < plays; ++k) {
        const int slot = ((pos + int(play[k] - st)) % len + len) % len;
        const MekanosStep &s = stepOf(slot);
        bool on = mekanosPlays(p, slot) != bool(mutMask >> slot & 1);
        float vel = s.accent ? 1.f : .72f;
        if (c.complexity > 0) {
          const bool now = turns.flip(on, c.complexity, 0), fill = !k && turns.fill(st, len, slot, c.complexity);
          if (!on && (now || fill)) vel = fill ? .8f : .45f;
          on = now || fill;
        }
        if (!on) continue;
        if (st < muteUntil) continue;
        double tk = t + later[k] * stepLen + (s.nudge > 0 ? s.nudge / 100.0 * nudgeK * .45 * stepLen : 0);
        if (yieldFrames > 0 && tk - lastOther < yieldFrames && tk >= lastOther) continue;   // YIELD: another row just struck
        // the RULE's own count
        if (p.v[MpRuleWhen] - 1 == c.self) ++count;
        if (p.v[MpRuleWhen] > 0 && count >= p.v[MpRuleCount] + 2) {
          count = 0;view.rule = 1;
          switch (p.v[MpRuleDo]) {
          case MrSwap: swap = swap ? 0 : 1 + int(chaosUni() * 6); break;
          case MrMute: muteUntil = st + 1 + len; break;
          case MrRestart: pos = -1; break;
          case MrReverse: reverse = !reverse; break;
          case MrShort: shortUntil = st + len; break;
          case MrOctave: octaveUntil = st + len; break;
          case MrRoll: if (!c.noRatchets) rollNext = true; else swap = swap ? 0 : 1 + int(chaosUni() * 6); break;
          }
          if (st < muteUntil) continue;
        }
        view.step = slot;
        vel = swellHit(p.seed, double(st) + later[k], vel, c.swell);
        Hit h{};h.slot = int8_t(slot);h.velocity = vel;h.of = 1;h.j = 0;
        int roll = s.roll > 1 && rollOdds > 0 && chaosUni() < rollOdds ? s.roll : 0;
        if (rollNext) { roll = std::max(roll, 4 + int(chaosUni() * 5)); rollNext = false; }
        if (roll > 1) {   // a shaped roll: each interval × r, each hit ROLL PITCH on, TIMBRE opening
          const float r = 1.f - (p.v[MpRollCurve] - 500) / 500.f * .25f;
          const float semis = (p.v[MpRollPitch] - 500) * .024f;
          double gap = Sr / mekanosRollSpeed(p.v[MpRollSpeed]) * (r < 1 ? 1.6 : .8), at = tk;
          for (int j = 0; j < roll; ++j) {
            Hit q = h;q.j = int8_t(j);q.of = int8_t(roll);
            q.velocity = vel * (j ? .55f + .45f * float(roll - j) / roll : 1.f);
            q.rollPitch = roll > 1 ? semis * j / float(roll - 1) : 0;q.rollTimbre = .3f * j / float(roll);
            add(at, p0f, q);
            at += gap;gap = clampf(float(gap * r), Sr / 60.f, Sr / 6.f);
          }
        } else add(tk, p0f, h);
      }
    }
  } else { lastStep = -(1LL << 62); pendingN = 0; if (pos >= 0) restart(); view.step = -1; }
  if (!triggerSeen) { triggerSeen = true; seenTrigger = c.trigger; }
  else if (c.trigger != seenTrigger) { seenTrigger = c.trigger; Hit h{};h.slot = -1;h.velocity = 1;h.of = 1; if (evN < 48) ev[evN++] = {0, h}; }   // (the sound shown)
  std::sort(ev, ev + evN, [](const Ev &a, const Ev &b) { return a.at < b.at; });
  if (c.hush) evN = 0;   // (GATE)

  // ---- a hit begins: its locks, the LFOs and the sampled lanes
  const double beatFrames = 60.0 / std::max(1.f, c.bpm) * Sr;
  auto begin = [&](const Hit &h, int f) {
    const MekanosStep *s = h.slot >= 0 ? &stepOf(h.slot) : nullptr;
    int snd = s ? std::clamp(int(s->sound), 0, sounds - 1) : std::clamp(int(p.v[MpSound]), 0, sounds - 1);
    bool anyModel = false;
    if (s && p.v[MpVoices] != MvOff && chaosUni() < p.v[MpChance] / 1000.f) {   // VOICES: another of the kit (ALL: any model too)
      snd = int(chaosUni() * sounds) % sounds;
      anyModel = p.v[MpVoices] == MvAll;
    }
    const bool own = s && snd == s->sound;   // (the step's locks belong to its own sound)
    int m = own && s->model >= 0 ? s->model : kit(snd, MpModel);
    if (h.slot >= 0 && mutModel[size_t(h.slot)] >= 0) m = mutModel[size_t(h.slot)];
    if (swap && s) { const MekanosStep &o = stepOf(h.slot + swap); m = o.model >= 0 && o.model != m ? o.model : kit(o.sound, MpModel); }
    if (std::fabs(crossOf(MxModel)) > .5f && s) { const MekanosStep &o = stepOf(h.slot + 1 + int(laneOf(MxModel) * 5)); m = o.model >= 0 ? o.model : kit(o.sound, MpModel); }
    if (anyModel) m = int(chaosUni() * MekanosModels) % MekanosModels;
    const double beats = std::max(0.0, c.frame) / beatFrames + double(f) / beatFrames;
    float tA = 0, tB = 0;
    if (p.v[MpLfoA]) tA = lfoAt(p.v[MpLfoA], beats / holosSyncBeats(p.v[MpRateA]), p.seed ^ 0xa11u) * p.v[MpDepthA] / 1000.f * .5f;
    if (p.v[MpLfoB]) tB = lfoAt(p.v[MpLfoB], beats / holosSyncBeats(p.v[MpRateB]), p.seed ^ 0xb22u) * p.v[MpDepthB] / 1000.f * .5f;
    view.lfoA = tA * 2; view.lfoB = tB * 2;
    const bool shortNow = lastStep < shortUntil, octave = lastStep < octaveUntil;
    // the voice: the quiet one (a long sound rings on in the other)
    int w = 0;
    for (int k = 1; k < Parts; ++k) {
      auto loud = [&](const Part &v) { return v.sounding || v.attacking ? v.amp * v.velocity + 1.f : v.gain; };
      if (loud(part[k]) < loud(part[w])) w = k;
    }
    Part &v = part[w];
    auto knob = [&](int lockv, int k) { return (own && lockv >= 0 ? lockv : kit(snd, k)) / 1000.f; };
    v.model = m;
    v.note = float(kit(snd, MpNote)) + (own ? s->note : 0) + c.transpose + float(std::lround(c.macro[2] * 12)) + (kit(snd, MpFine) - 500) / 500.f
           + (octave ? 12.f : 0.f) + h.rollPitch;
    v.timbre = clampf(knob(own ? s->timbre : -1, MpTimbre) + c.macro[0] * .5f + tA + h.rollTimbre, 0, 1);
    v.color = clampf(knob(own ? s->color : -1, MpColor) + c.macro[1] * .5f + tB, 0, 1);
    const int decayK = std::clamp(int(std::lround((knob(own ? s->decay : -1, MpDecay) + c.macro[3] * .5f) * 1000)), 0, MekanosKnob);
    float decayMs = mekanosDecayMs(decayK) * (shortNow ? .3f : 1.f) * std::exp2(clampf(crossOf(MxDecay), -2, 2) * 2);
    if (h.of > 1) decayMs = std::min(decayMs, 1000.f / mekanosRollSpeed(p.v[MpRollSpeed]) * 3);
    v.decayMul = std::exp(-9.21f / std::max(1.f, decayMs * Sr / 1000));   // (-80 dB at DECAY)
    const int pitchK = std::clamp(int(std::lround((knob(own ? s->pitch : -1, MpPitchAmt) + c.macro[4] * .5f) * 1000)), 0, MekanosKnob);
    v.pitchAmt = mekanosPitchSemis(pitchK);v.pitchEnv = 1;
    v.pitchMul = std::exp(-6.9f / std::max(1.f, mekanosPitchTimeMs(kit(snd, MpPitchTime)) * Sr / 1000));
    const float attMs = std::max(.25f, mekanosAttackMs(kit(snd, MpAttack)));
    v.attackInc = 1000.f / (attMs * Sr);v.attacking = true;v.velocity = h.velocity;v.sounding = true;
    v.level = std::pow(kit(snd, MpLevel) / 1000.f, 1.5f) * 1.6f;
    v.bits = std::min(MekanosBits - 1, kit(snd, MpBits) + crushUp);v.rate = std::min(MekanosRates - 1, kit(snd, MpRate) + crushUp);
    if (mekanosStruck(v.model)) v.strikeNext = true;
    v.fifoAt = MekanosTick;   // (the oscillator's next twelve frames start here)
    view.trigLed = 1;view.heard = snd;
    if (sig.hits < 16) { sig.at[size_t(sig.hits)] = std::max(0.0, c.frame) + f; sig.velocity[size_t(sig.hits)] = h.velocity; ++sig.hits; }
  };

  // ---- frame by frame: the two voices, summed; BENT on the sum
  float peak = 0;int e = 0;
  float lvlLane = 1;   // LEVEL: DEPTH up opens the row with the source (closed without it), DEPTH down ducks it under the source
  for (int l = 0; l < 2; ++l) if (laneTo[l] == MxLevel) { const float dd = clampf(laneDepth[l], -1, 1); lvlLane *= dd > 0 ? 1 - dd + dd * lane[l] : 1 + dd * lane[l]; }
  const float pitchLane = crossOf(MxPitch) * 24, timbreLane = crossOf(MxTimbre) * .5f, colorLane = crossOf(MxColor) * .5f;
  const float crushLane = clampf(crossOf(MxCrush), 0, 1);
  static const float steps[MekanosBits] = {32768, 2048, 512, 128, 32, 16, 8};
  float mixed[512];   // (a block: 256 frames at most)
  n = std::min(n, 512);
  for (int f = 0; f < n; ++f) {
    while (e < evN && ev[e].at <= f) begin(ev[e++].h, f);
    float sum = 0;
    for (auto &v : part) {
      if (!v.sounding && !v.attacking && v.gain < 1e-5f) {   // silent: the oscillator rests until the next hit
        v.gain = 0; v.pitchEnv *= v.pitchMul; v.fifoAt = MekanosTick; continue;
      }
      if (v.fifoAt >= MekanosTick) {   // the next twelve: the controls as they stand, the lanes that move
        const float pitch = v.note + v.pitchAmt * v.pitchEnv + pitchLane;
        v.osc.set(v.model, clampf(pitch, 0, 127), clampf(v.timbre + timbreLane, 0, 1), clampf(v.color + colorLane, 0, 1));
        if (v.strikeNext) { v.osc.strike(); v.strikeNext = false; }
        v.osc.render(v.fifo, nullptr, nullptr);
        v.fifoAt = 0;
      }
      float x = v.fifo[v.fifoAt++];
      if (v.attacking) { v.amp += v.attackInc; if (v.amp >= 1) { v.amp = 1; v.attacking = false; } }
      else if (v.sounding) { v.amp *= v.decayMul; if (v.amp < 1e-4f) { v.amp = 0; v.sounding = false; } }
      v.pitchEnv *= v.pitchMul;
      v.gain += (v.amp * v.velocity - v.gain) * .0625f;   // (the gain smoothed, a sixteenth a frame, as the ONO-SENDAI's)
      // CRUSH: BITS and RATE (and a lane's push)
      const int hold = RateHold[std::clamp(v.rate + int(crushLane * 4), 0, MekanosRates - 1)];
      if (++v.heldFor >= hold) { v.heldFor = 0; v.held = x; }
      x = v.held;
      const int b = std::clamp(v.bits + int(crushLane * 3), 0, MekanosBits - 1);
      if (b) x = std::round(x * steps[b]) / steps[b];
      sum += x * v.gain * v.level;
    }
    mixed[f] = sum * lvlLane;
  }
  const bool bentWanted = p.bentPreset > 0;
  if (bentWanted != bentOn) { bentOn = bentWanted; if (bentOn) bent.reset(); }
  if (bentOn) { float *lanes[1] = {mixed}; BentTransport t;t.bpm = c.bpm; bent.render(lanes, n, p.bent, t); }
  for (int f = 0; f < n; ++f) { const float o = .98f * sat(mixed[f]); out[f] = o; peak = std::max(peak, std::fabs(o)); }
  if (!std::isfinite(peak)) {
    for (auto &v : part) { v.osc.reset(); v.amp = v.gain = 0; v.sounding = v.attacking = false; }
    bent.prepare(Sr, 1); bentOn = false; std::fill(out, out + n, 0.f); peak = 0;
  }
  // ---- what the screens and the other rows see
  const Part &lead = part[0].amp >= part[1].amp ? part[0] : part[1];
  view.amp = lead.amp; view.pitch = lead.pitchEnv * (lead.pitchAmt != 0); view.cross1 = lane[0]; view.cross2 = lane[1];
  view.trigLed *= .8f; view.rule *= .85f; view.count = count;
  sig.level = std::max(peak, sig.level * .9f); sig.env = lead.amp;
  for (int i = 0; i < MekanosLoopMax; ++i) {
    if (i >= len) { view.steps[size_t(i)] = 0; continue; }
    const MekanosStep &s = stepOf(i);
    const bool on = mekanosPlays(p, i) != bool(mutMask >> i & 1);
    view.steps[size_t(i)] = int8_t(on ? (s.accent || s.roll > 1 ? 2 : 1) : 0);
    view.model[size_t(i)] = int8_t(mutModel[size_t(i)] >= 0 ? mutModel[size_t(i)] : s.model >= 0 ? s.model : kit(s.sound, MpModel));
    view.sound[size_t(i)] = s.sound;
  }
  if (!clocked || view.step >= len) view.step = -1;
}
} // namespace amalthea
