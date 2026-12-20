// CABLE BY CABLE, how a patch finds its way (universe_recipes.cpp reads this, inside its own namespace).
//
// Every cable put in is a reading of the whole patch. What could be done is listed (a cable more; a module put into the
// middle of a cable that is there), each is tried on a copy, and the copy is weighed as a patch: is a bare oscillator
// standing on OUTPUT, is there something in the rack that could shape it, does what opens a gate ever move, does a line
// reach a pitch, is a module patched and not heard. One of the better ones is taken, not always the best. Then what has
// become wrong because of it is put right: the oscillator that went straight to OUTPUT goes there from the end of what it
// now runs through. So the first cable may well be a source to OUTPUT, and it does not stay that for long.
//
// (Splitting an edge to grow a graph: NEAT, and asNEAT's Web Audio patches. Only moves that leave a whole patch: Garcia's
// AGeSS. A hidden manner for each patch: Voxglitch's PatchSeq. The weighing and what is put right after are ours.)

// How this patch likes to be: from the seed it was drawn with, so it stays the same from its first cable to its last.
struct Taste { float bare = 1, gate = 1, move = 1, line = 1, cross = 1, beside = 1, plan = 1; int voices = 4, crossings = 1; };
Taste tasteOf(const UniPatch &p) {
  Rand r(p.plan ^ 0x2f6e2b1u); Taste t; auto a = [&](float x) { return x * r.in(.7f, 1.3f); };
  t.bare = a(1); t.gate = a(1); t.move = a(1); t.line = a(1); t.cross = a(1); t.plan = a(1); t.beside = r.uni() < .2f ? .15f : a(1); t.voices = 3 + r.below(4); t.crossings = r.below(3);
  switch (uniRecipeFamily(p.recipe)) {
    case UfAbyss: case UfDrone: t.gate *= .45f; t.line *= .6f; t.move *= 1.4f; break;
    case UfCosmos: case UfField: t.gate *= .7f; t.move *= 1.2f; break;
    case UfIdm: case UfMachine: t.gate *= 1.5f; t.line *= 1.4f; break;
    case UfRitual: case UfElektronik: t.gate *= 1.2f; t.line *= 1.2f; break;
    case UfLaboratory: case UfOrganism: t.cross *= 1.6f; ++t.crossings; break;
    default: break;
  }
  return t;
}
// How much a source is a tone, or a noise, that never stops by itself.
float bareOf(int kind) {
  switch (kind) {
    case UkVco: case UkNoise: case UkSwarm: case UkWave: case UkComplex: case UkChaos: return 1;
    case UkOperator: case UkMacro: case UkBreak: return .85f;
    case UkHarmon: case UkRungler: case UkDuffing: case UkNoInput: return .7f;
    case UkCrackle: case UkThroat: case UkChoir: case UkFriction: return .4f;
    case UkPulses: case UkRadio: case UkTape: case UkGrains: return .2f;
    default: return 0;
  }
}
bool struckItself(int kind) { return kind == UkOperator || kind == UkMacro || kind == UkBody || kind == UkString || kind == UkRings || kind == UkPulses || kind == UkTape || kind == UkGrains; }   // (a gate gives it an envelope of its own)
bool plainMix(int kind) { return kind == UkMixer || kind == UkStereo || kind == UkSwitch || kind == UkOffset || kind == UkScope || kind == UkMatrix || kind == UkFade; }
bool gateKind(int kind) { return kind == UkVca || kind == UkLpg; }
bool controlJack(int kind, int in) { return (kind == UkVca && (in == 1 || in == 3 || in == UniKnob)) || (kind == UkLpg && (in == 1 || in == 2 || in == UniKnob)); }
bool clockedKind(int kind) { return kind == UkDivide || kind == UkEuclid || kind == UkTuring || kind == UkMarbles || kind == UkSeq || kind == UkBurst || kind == UkCoin; }   // (nothing without its first jack)
bool wants(int kind) { return clockedKind(kind) || kind == UkEnv || kind == UkHold || kind == UkSlew || kind == UkFollow || kind == UkQuant || kind == UkLogic; }

constexpr uint32_t bit(int k) { return 1u << k; }
static_assert(UniModulesMax <= 32, "a bit for each module");
enum CableSort : uint8_t { CsHeard, CsLine, CsGate, CsMove, CsKnob, CsCross };   // what is heard on to the next; a pitch; a trigger; a voltage into a jack; one into a knob; a sound that bends another
int sortOf(const UniPatch &p, const UniCable &q) {
  auto sounds = [](int kind) { return audible(kind) || kind == UkSwitch; }; const int ka = p.mod[size_t(q.from)].kind, kb = p.mod[size_t(q.to)].kind; const auto &a = uniKind(ka), &b = uniKind(kb); const int ta = a.out[size_t(q.out)].type;
  if (q.in >= UniKnob) return ta == JtAudio && sounds(ka) && ka != UkAttract ? CsCross : CsKnob; const int tb = b.in[size_t(q.in)].type;
  if (ta == JtGate) return CsGate; if (tb == JtPitch) return CsLine; if (tb != JtAudio || !sounds(kb) || !sounds(ka) || ta != JtAudio) return CsMove;
  if (b.role == UrSource) return kb == UkRings || kb == UkBody || kb == UkString ? CsHeard : CsCross;
  if ((kb == UkRing || kb == UkMeld || kb == UkWavesets) && q.in == 1) return CsCross; return CsHeard;
}
// What the cables make of the modules, a bit for each.
struct Sight {
  const UniPatch &p; const int n, cables; int out = 0; std::array<uint8_t, UniCablesMax + 4> sort{};
  uint32_t heard = 0, sound = 0, tick = 0, fed = 0, moved = 0, shapers = 0, gates = 0, shut = 0;   // comes to OUTPUT; a sound runs in it; triggers come out of it; has what it needs; something moves it; what could shape; what could open and close; does
  explicit Sight(const UniPatch &q) : p(q), n(int(q.mod.size())), cables(std::min(int(q.cable.size()), UniCablesMax + 4)) {
    for (int k = 0; k < cables; ++k) sort[size_t(k)] = uint8_t(sortOf(p, p.cable[size_t(k)]));
    for (int k = 0; k < n; ++k) {
      const int kd = p.mod[size_t(k)].kind, role = uniKind(kd).role; if (kd == UkOut) { out = k; heard |= bit(k); } if (role == UrSource) sound |= bit(k);
      if (role == UrColour || role == UrSpace || kd == UkPan || kd == UkVca) shapers |= bit(k); if (gateKind(kd)) gates |= bit(k);
      if (kd == UkClock || kd == UkLfo || kd == UkDust || kd == UkBounce || kd == UkConduct || kd == UkField || kd == UkForm || kd == UkBreak || kd == UkFriction) tick |= bit(k);
      if ((kd == UkRandom && !into(k, 0, 0)) || (kd == UkPulses && !into(k, 1, 1))) tick |= bit(k); if (kd == UkFunction && p.mod[size_t(k)].v[3] > .5f) tick |= bit(k);
    }
    for (bool more = true; more;) {
      more = false; auto set = [&](uint32_t &m, int k) { if (!(m & bit(k))) { m |= bit(k); more = true; } };
      for (int c = 0; c < cables; ++c) {
        const auto &q = p.cable[size_t(c)]; const int s = sort[size_t(c)]; if (heard & bit(q.to)) set(heard, q.from);
        if (s == CsHeard && (sound & bit(q.from))) set(sound, q.to); const int kb = p.mod[size_t(q.to)].kind, role = uniKind(kb).role;
        if (s == CsGate && (tick & bit(q.from)) && (role == UrSeq || role == UrMod) && (!clockedKind(kb) || q.in == 0)) set(tick, q.to);
        if (kb == UkLogic && (role == UrSeq) && q.in < 2) set(tick, q.to); if (kb == UkFollow && q.in == 0) set(tick, q.to);
      }
    }
    for (int k = 0; k < n; ++k) { const int kd = p.mod[size_t(k)].kind; if ((!wants(kd) && kd != UkFunction) || (tick & bit(k))) fed |= bit(k); if (kd == UkQuant || kd == UkSlew) { if (into(k, 0, 0)) fed |= bit(k); else fed &= ~bit(k); } if (kd == UkHold && !into(k, 1, 1)) fed &= ~bit(k); }
    for (int c = 0; c < cables; ++c) { const auto &q = p.cable[size_t(c)]; const int s = sort[size_t(c)]; if (s != CsHeard && s != CsCross && (fed & bit(q.from))) { moved |= bit(q.to); if (controlJack(p.mod[size_t(q.to)].kind, q.in)) shut |= bit(q.to); } }
    for (int k = 0; k < n; ++k) if ((shut & bit(k)) && p.mod[size_t(k)].v[0] > .45f) shut &= ~bit(k);   // (it stands open whatever comes in)
  }
  bool into(int k, int lo, int hi) const { for (auto &q : p.cable) if (q.to == k && q.in >= lo && q.in <= hi) return true; return false; }
  // Where a sound goes from a module on: all of it, or only past what does nothing to it (1), or only past what is open (2)
  uint32_t onward(int from, int how) const {
    uint32_t seen = bit(from), next = bit(from); auto stops = [&](int k) { const int kd = p.mod[size_t(k)].kind; return k != from && ((how == 1 && !plainMix(kd)) || (how == 2 && (shut & bit(k)))); };
    while (next) { const uint32_t now = next; next = 0; for (int c = 0; c < cables; ++c) { if (sort[size_t(c)] != CsHeard) continue; const auto &q = p.cable[size_t(c)]; if (!(now & bit(q.from)) || (seen & bit(q.to)) || stops(q.from)) continue; next |= bit(q.to); } seen |= next; } return seen;
  }
  bool reaches(int a, int b) const { return a == b || (onward(a, 0) & bit(b)); }
};
int count(uint32_t x) { int n = 0; for (; x; x &= x - 1) ++n; return n; }

// The patch weighed: more is better. Only what one cable or one cable moved can change, in about the same measure each.
float weigh(const UniPatch &p, const Taste &t, const std::vector<UniCable> &plan) {
  const Sight s(p); float w = 0; int voices = 0, crossings = 0; std::array<uint8_t, UniModulesMax> knobs{}, sends{}, lines{}; int ends = 0;
  // ---- each source: does it stand there bare?
  const bool shapes = s.shapers != 0, opens = s.gates != 0;
  for (int k = 0; k < s.n; ++k) {
    const int kd = p.mod[size_t(k)].kind, role = uniKind(kd).role; const bool h = s.heard & bit(k);
    if (role == UrSource && h && kd != UkAttract) {
      const uint32_t all = s.onward(k, 0); if (!(all & bit(s.out))) { w += .5f; continue; }   /* (heard only in what it bends) */ ++voices; w += 1.1f;
      const int hit = [&] { const auto &d = uniKind(kd); for (auto &q : p.cable) if (q.to == k && q.in < UniKnob && d.in[size_t(q.in)].type == JtGate && (s.tick & bit(q.from))) return 1; return 0; }(); const bool struck = hit && struckItself(kd);
      const float bare = struck ? 0 : bareOf(kd); const bool raw = s.onward(k, 1) & bit(s.out), open = s.onward(k, 2) & bit(s.out); const bool alive = ((all | bit(k)) & ~bit(s.out)) & s.moved;
      w -= t.bare * bare * ((raw ? (shapes ? 3.4f : .5f) : 0) + (open ? (opens ? 1.5f : .4f) * t.gate : 0)) * (alive ? .7f : 1);
      if (!raw && struck) w += .2f; if (raw && count(all & s.shapers) > 0) w -= .9f * t.beside;   // (and the same again through what shapes it)
      if (!alive && !struck) w -= .5f * t.move;
    } else if (role == UrColour || role == UrSpace || role == UrMix) {
      const bool in = s.sound & bit(k); if (h) w += in ? .9f : -.9f; else if (in) w -= .25f; if (h && in && gateKind(kd)) w += (s.shut & bit(k)) ? 1.3f * t.gate : 0;
    } else if (role == UrMod || role == UrSeq || kd == UkAttract) { const bool f = s.fed & bit(k); if (h) w += f ? .8f : -.3f; else if (f && wants(kd)) w += .4f; }
  }
  if (voices > t.voices) w -= .7f * float(voices - t.voices);
  // ---- each cable
  for (int c = 0; c < s.cables; ++c) {
    const auto &q = p.cable[size_t(c)]; const int ka = p.mod[size_t(q.from)].kind, kb = p.mod[size_t(q.to)].kind; const auto &a = uniKind(ka), &b = uniKind(kb); const bool h = s.heard & bit(q.to), f = s.fed & bit(q.from);
    if (const int sent = sends[size_t(q.from)]++; sent >= 2 && (a.role == UrMod || ka == UkAttract || (a.role == UrSeq && ka != UkClock && ka != UkDivide))) w -= .25f * float(sent - 1);   // (one thing does not move everything)
    for (int j = 0; j < c; ++j) { const auto &o = p.cable[size_t(j)]; if (o.from != q.from || o.to != q.to || s.sort[size_t(j)] != s.sort[size_t(c)]) continue; const bool sides = q.in != o.in && q.in < 2 && o.in < 2 && inNamed(b, "RIGHT") == 1; if (!sides) w -= s.sort[size_t(c)] == CsHeard ? .9f : s.sort[size_t(c)] == CsKnob ? .15f : .35f; break; }   // (the same way twice)
    switch (s.sort[size_t(c)]) {
      case CsHeard:
        if (q.to == s.out && q.in < 2) { bool first = true; for (int j = 0; j < c; ++j) first &= !(p.cable[size_t(j)].to == s.out && p.cable[size_t(j)].from == q.from && p.cable[size_t(j)].in < 2); ends += first; }
        if (a.role == UrSpace && b.role == UrColour) w -= .4f; if (a.role == UrSpace && b.role == UrSpace) w -= .7f;   // (one room in another: mud)
        if (q.in == 1 && stereoOut(a) && q.out == 1 && !std::strcmp(b.in[1].name, "RIGHT")) w += .35f;   // (its other side)
        if (s.reaches(q.to, q.from)) w -= .6f; break;
      case CsLine: w += (lines[size_t(q.to)]++ ? -.8f : !f ? -.2f : a.out[size_t(q.out)].type == JtPitch ? 1.f : -.2f) * (h ? t.line : .3f); break;
      case CsGate: {
        const bool first = [&] { for (int j = 0; j < c; ++j) if (p.cable[size_t(j)].to == q.to && p.cable[size_t(j)].in == q.in) return false; return true; }(); const char *in = b.in[size_t(q.in)].name; const bool minor = !std::strcmp(in, "RESET") || !std::strcmp(in, "FREEZE") || !std::strcmp(in, "HOLD") || !std::strcmp(in, "RECORD");
        if (!(s.tick & bit(q.from))) w -= .4f; else if (!first) w -= .3f; else if (minor) w += h ? .15f : -.1f; else if (b.role == UrSource) w += h ? struckItself(kb) ? 1.1f * t.gate : .4f : .05f; else if (gateKind(kb)) w += h ? 1.2f * t.gate : 0; else w += .5f; break; }
      case CsMove: w += controlJack(kb, q.in) ? (f ? .5f : -.1f) : h || b.role == UrSeq ? .45f : .1f; break;
      case CsCross: if (++crossings > t.crossings) w -= .5f; else w += h ? .6f * t.cross : 0; break;
      case CsKnob: {
        const auto &u = b.p[size_t(q.in - UniKnob)]; bool twice = false; for (int j = 0; j < c; ++j) twice |= p.cable[size_t(j)].to == q.to && p.cable[size_t(j)].in == q.in; if (!h) { w -= .1f; break; } if (!f) { w -= .3f; break; } if (twice) { w -= .4f; break; }
        const int k = knobs[size_t(q.to)]++; float g = (k == 0 ? .6f : k == 1 ? .25f : .02f) * t.move; if (!audible(kb)) g *= .6f; if (!std::strcmp(u.name, "MIX") || !std::strncmp(u.name, "LEVEL", 5) || u.unit == UuPitch) g *= .5f; w += g; break; }
    }
    for (auto &x : plan) if (x.from == q.from && x.out == q.out && x.to == q.to && x.in == q.in) { w += .55f * t.plan; break; }
  }
  if (ends > 3) w -= .35f * float(ends - 3); return w;
}
// A VCA, or a gate, left open because nothing opened it, and now something does: closed, as it was made, if what is heard
// is still heard so.
void closeGates(UniPatch &p) {
  const Sight s(p); for (int k = 0; k < s.n; ++k) { auto &m = p.mod[size_t(k)]; if (!gateKind(m.kind) || std::fabs(m.v[0] - .7f) > 1e-4f) continue; bool cv = false; for (auto &q : p.cable) cv |= q.to == k && controlJack(m.kind, q.in) && (s.fed & bit(q.from)); if (!cv) continue; const int was = uniVoices(p); m.v[0] = .03f; if (uniVoices(p) < was) m.v[0] = .7f; }
}
bool holds(const UniPatch &p, int mod, int in) { for (auto &t : p.stick) if (t.mod == mod && UniKnob + t.knob == in) return true; return false; }
bool filled(const UniPatch &p, int mod, int in) { for (auto &q : p.cable) if (q.to == mod && q.in == in) return true; return false; }
// the jack a sound goes in by, if it is free (-1: none)
int way(const UniPatch &p, int k) {
  const auto &d = uniKind(p.mod[size_t(k)].kind); for (int j = 0; j < d.ins; ++j) if (d.in[size_t(j)].type == JtAudio && !filled(p, k, j)) { const int kd = p.mod[size_t(k)].kind; if (kd == UkMixer || kd == UkStereo || kd == UkMatrix || kd == UkVca || kd == UkSwitch || kd == UkFade || kd == UkMeld || kd == UkOut) return j; return j == 0 ? 0 : -1; } return -1;
}
int outOf(const UniPatch &p, int k, int in, Rand &r) {   // the jack it comes out of, when it went in there
  const int kd = p.mod[size_t(k)].kind; const auto &d = uniKind(kd); if (kd == UkVca) return in == 2 ? 1 : 0; if (d.role == UrColour && !stereoOut(d) && d.outs > 1 && d.out[1].type == JtAudio && r.uni() < .35f) return 1 + r.below(d.outs - 1) * (d.out[size_t(d.outs - 1)].type == JtAudio); return 0;
}
struct Try { UniPatch p; float w = 0; int sort = 0; };

// What has become wrong is put right: a cable between what is heard begins further along or ends elsewhere, what moves a
// thing nobody hears moves another. One end of one cable each time.
int mend(UniPatch &p, Rand &r, const Taste &t, const std::vector<UniCable> &plan, int most, bool light, std::vector<UniCable> *moved) {
  int done = 0; std::vector<int> touched;
  while (done < most) {
    const Sight s(p); const float now = weigh(p, t, plan); const int voices = uniVoices(p), n = int(p.cable.size()); struct Way { int k; UniCable q; float g; }; std::vector<Way> ways;
    auto look = [&](int k, UniCable q) {
      if (q.from == q.to || has(p, q) || holds(p, q.to, q.in) || int(ways.size()) > (light ? 24 : 80)) return; const UniCable old = p.cable[size_t(k)]; p.cable[size_t(k)] = q; float g = weigh(p, t, plan) - now; p.cable[size_t(k)] = old; if (k >= n - 3) g -= .6f;   /* (the last ones put in have hardly been heard) */ if (g > .55f) ways.push_back({k, q, g + r.in(-.15f, .15f)});
    };
    for (int k = 0; k + 1 < n; ++k) {   // (not the one just put in)
      if (std::find(touched.begin(), touched.end(), k) != touched.end()) continue; const UniCable q = p.cable[size_t(k)]; const int kb = p.mod[size_t(q.to)].kind, sort = s.sort[size_t(k)];
      if (sort == CsHeard && !(q.to == s.out && q.in >= 2) && (q.to == s.out || plainMix(kb) || uniKind(kb).role == UrSpace)) {
        const uint32_t on = s.onward(q.from, 0);
        for (int x = 0; x < s.n; ++x) {
          if (x == q.from || x == q.to || x == s.out) continue; const int kx = p.mod[size_t(x)].kind; const auto &d = uniKind(kx);
          if ((on & bit(x)) && d.outs && d.out[0].type == JtAudio && !s.reaches(q.to, x)) { UniCable c = q; c.from = int8_t(x); c.out = int8_t(stereoOut(d) && q.in == 1 ? 1 : 0); look(k, c); if (stereoOut(d) && q.to == s.out && q.in == 0 && s.onward(x, 0) & bit(s.out)) { c.out = 1; c.in = 1; look(k, c); } if (!stereoOut(d) && q.to == s.out && q.in == 0 && !filled(p, s.out, 1)) { c.out = 0; c.in = 1; look(k, c); } }   // from further along, or its other side
          if (audible(kx) && d.role != UrSource && !s.reaches(x, q.from)) { const int in = way(p, x); if (in >= 0) { UniCable c = q; c.to = int8_t(x); c.in = int8_t(in); look(k, c); } }   // into something that does something
        }
      } else if (sort == CsKnob && (!(s.heard & bit(q.to)) || !(s.fed & bit(q.from)) || r.uni() < .1f)) {
        const auto free = freeKnobs(p); for (int go = 0; go < 4 && !free.empty(); ++go) { const auto x = free[size_t(r.below(int(free.size())))]; if (!(s.heard & bit(x.first))) continue; UniCable c = q; c.to = int8_t(x.first); c.in = int8_t(UniKnob + x.second); c.depth = depthFor(uniKind(p.mod[size_t(x.first)].kind).p[size_t(x.second)], r); look(k, c); }
      }
    }
    std::sort(ways.begin(), ways.end(), [](const Way &a, const Way &b) { return a.g > b.g; }); bool any = false;
    for (size_t j = 0; j < ways.size() && j < 4 && !any; ++j) { UniPatch q = p; q.cable[size_t(ways[j].k)] = ways[j].q; closeGates(q); openGates(q); if (uniVoices(q) < voices) continue; p = std::move(q); touched.push_back(ways[j].k); if (moved) moved->push_back(ways[j].q); any = true; }
    if (!any) break; ++done;
  }
  return done;
}
// One step: a cable more, and up to two that were there put elsewhere. light: less is looked at (a variation asks often).
bool weave(UniPatch &p, Rand &r, const UniPatch &whole, bool light, UniCable &placed, std::vector<UniCable> *moved) {
  const Sight s(p); const int n = s.n, voices = uniVoices(p); if (!p.cable.size() || voices < 1) return false;   // (the first sound is found elsewhere)
  std::vector<int> at(whole.mod.size(), -1); for (int k = 0; k < n; ++k) { const int q = p.mod[size_t(k)].part; if (p.mod[size_t(k)].kind == UkOut) { for (size_t j = 0; j < whole.mod.size(); ++j) if (whole.mod[j].kind == UkOut) at[j] = k; } else if (q >= 0 && q < int(whole.mod.size()) && whole.mod[size_t(q)].kind == p.mod[size_t(k)].kind && at[size_t(q)] < 0) at[size_t(q)] = k; }
  std::vector<UniCable> plan; for (auto q : whole.cable) { const int a = at[size_t(q.from)], b = at[size_t(q.to)]; if (a < 0 || b < 0) continue; q.from = int8_t(a); q.to = int8_t(b); plan.push_back(q); }
  const Taste t = tasteOf(p); const float now = weigh(p, t, plan); std::array<std::vector<Try>, 7> found; std::array<int, 7> looked{}; const int most = light ? 8 : 22, keep = light ? 2 : 4;
  auto offer = [&](UniPatch &&q, int sort) {   // (the new cable last)
    if (int(q.cable.size()) != int(p.cable.size()) + 1) return; { const auto &c = q.cable.back(); if (controlJack(q.mod[size_t(c.to)].kind, c.in) || (sortOf(q, c) == CsGate && s.gates)) closeGates(q); }   /* (weighed as it will be, opening and closing) */ Try x{std::move(q), 0, sort}; x.w = weigh(x.p, t, plan) - now + r.in(-.2f, .2f); auto &f = found[size_t(sort)]; f.push_back(std::move(x)); std::sort(f.begin(), f.end(), [](const Try &a, const Try &b) { return a.w > b.w; }); if (int(f.size()) > keep) f.pop_back();
  };
  auto add = [&](int a, int o, int b, int in, float depth, int sort) { if (looked[size_t(sort)]++ >= most) return; UniPatch q = p; if (join(q, a, o, b, in, depth)) offer(std::move(q), sort); };
  // ---- a module put into the middle of a cable: what went there goes through it
  std::vector<std::pair<int, int>> cut; for (int x = 0; x < n; ++x) { const int kd = p.mod[size_t(x)].kind; const auto &d = uniKind(kd); if (!audible(kd) || d.role == UrSource || d.role == UrOut || !d.outs || kd == UkScope || (s.sound & bit(x) && kd != UkVca) || way(p, x) < 0) continue; for (int c = 0; c < s.cables; ++c) { const auto &q = p.cable[size_t(c)]; if (s.sort[size_t(c)] == CsHeard && (s.heard & bit(q.to)) && q.from != x && q.to != x && !(q.to == s.out && q.in >= 2)) cut.push_back({x, c}); } }
  for (size_t k = cut.size(); k > 1; --k) std::swap(cut[k - 1], cut[size_t(r.below(int(k)))]);
  for (auto &z : cut) {
    if (looked[0]++ >= most) break; const int x = z.first; UniPatch q = p; const int in = way(q, x); const UniCable old = q.cable[size_t(z.second)]; if (s.reaches(x, old.from)) continue; const int o = outOf(q, x, in, r); bool taken = false; for (auto &c : q.cable) taken |= c.from == x && c.out == o && sortOf(q, c) == CsHeard; if (taken) continue;
    const auto &d = uniKind(q.mod[size_t(x)].kind); int left = 0;
    for (auto &c : q.cable) if (c.from == old.from && c.to == old.to && c.in < UniKnob && sortOf(q, c) == CsHeard && (c.in == old.in || (c.in ^ old.in) == 1)) {   // (both its sides, or the one)
      UniCable to = c; to.to = int8_t(x); if (left == 0) { to.in = int8_t(in); to.depth = 1; } else { const int rr = inNamed(d, "RIGHT"); if (rr >= 0 && !filled(q, x, rr)) to.in = int8_t(rr); else to.in = int8_t(in); to.depth = rr >= 0 ? 1 : .75f; } if (has(q, to)) continue; c = to; ++left; if (left == 2) break;
    }
    const bool mix = q.mod[size_t(x)].kind == UkMixer || q.mod[size_t(x)].kind == UkStereo;
    if (mix) { int more = 2; for (auto &c : q.cable) { if (!more) break; if (c.to != old.to || c.in >= 2 || sortOf(q, c) != CsHeard || c.from == x || uniKind(q.mod[size_t(c.from)].kind).role == UrSpace) continue; const int j = way(q, x); if (j < 0 || j > 3) break; UniCable to = c; to.to = int8_t(x); to.in = int8_t(j); to.depth = 1; if (has(q, to) || has(q, {int8_t(c.from), 0, int8_t(x), 0, 1})) continue; c = to; --more; } }   // (what else went there comes along)
    if (left && join(q, x, o, old.to, old.in == 1 && left == 2 ? 0 : old.in, old.depth)) offer(std::move(q), 0);
  }
  // ---- a cable more: what the recipe has, then anything that fits its jack
  { auto list = plan; for (size_t k = list.size(); k > 1; --k) std::swap(list[k - 1], list[size_t(r.below(int(k)))]); for (auto &q : list) if (!has(p, q)) { if (sortOf(p, q) == CsHeard && !(s.sound & bit(q.from))) continue; add(q.from, q.out, q.to, q.in, q.depth, 6); } }
  struct End { int k, j; uint8_t type; }; std::vector<End> outs, ins;
  for (int k = 0; k < n; ++k) { const int kd = p.mod[size_t(k)].kind; const auto &d = uniKind(kd); for (int j = 0; j < d.outs; ++j) if (d.out[size_t(j)].type != JtAudio || (s.sound & bit(k))) outs.push_back({k, j, d.out[size_t(j)].type}); for (int j = 0; j < (kd == UkOut ? 2 : d.ins); ++j) if (kd == UkOut || !filled(p, k, j) || (j == 0 && (d.role == UrColour || d.role == UrSpace) && kd != UkVocoder && (s.heard & bit(k)))) ins.push_back({k, j, d.in[size_t(j)].type}); }
  struct Pair { End a, b; int sort; }; std::vector<Pair> pairs;
  for (auto &a : outs) for (auto &b : ins) {
    if (a.k == b.k) continue; const int ka = p.mod[size_t(a.k)].kind, kb = p.mod[size_t(b.k)].kind; const auto &da = uniKind(ka), &db = uniKind(kb); const bool ctl = db.role == UrMod || db.role == UrSeq; const bool other = stereoOut(da) && a.j == 1; if (ka == UkAttract && a.type == JtAudio && kb != UkHold) continue; if (b.type == JtAudio && !other && !std::strcmp(db.in[size_t(b.j)].name, "RIGHT")) continue;
    int sort = -1;
    if (a.type == JtAudio && b.type == JtAudio) { if (b.j == 0 && db.role != UrOut && filled(p, b.k, 0) && da.role != UrSource) continue; /* (another voice may join what goes in) */ if (other) { const int rr = inNamed(db, "RIGHT"); if (b.j != rr || !has(p, {int8_t(a.k), 0, int8_t(b.k), int8_t(rr - 1), 1})) continue; } if (!ctl && s.reaches(b.k, a.k)) continue; if (ctl && kb != UkHold && kb != UkFollow && kb != UkLogic && kb != UkSwitch) continue; sort = 1; }
    else if (a.type == JtGate && (b.type == JtGate || kb == UkLogic)) sort = 2;
    else if (a.type == JtPitch && (b.type == JtPitch || kb == UkQuant)) sort = 3;
    else if (a.type == JtCv && (b.type == JtCv || (b.type == JtAudio && ctl))) sort = kb == UkQuant || ctl ? 3 : 4;
    if (sort < 0) continue; if ((s.heard & bit(b.k)) || ctl) pairs.push_back({a, b, sort});
  }
  for (size_t k = pairs.size(); k > 1; --k) std::swap(pairs[k - 1], pairs[size_t(r.below(int(k)))]);
  for (auto &x : pairs) add(x.a.k, x.a.j, x.b.k, x.b.j, x.sort == 1 && uniKind(p.mod[size_t(x.b.k)].kind).role == UrSource ? r.in(.15f, .6f) : 1, x.sort);
  { const auto free = freeKnobs(p); std::vector<End> cv; for (auto &o : outs) if (o.type == JtCv || p.mod[size_t(o.k)].kind == UkAttract) cv.push_back(o);
    for (int go = 0; go < most * 2 && !free.empty() && !cv.empty(); ++go) { const auto x = free[size_t(r.below(int(free.size())))]; const auto &o = cv[size_t(r.below(int(cv.size())))]; if (x.first == o.k || !(s.heard & bit(x.first))) continue; add(o.k, o.j, x.first, UniKnob + x.second, depthFor(uniKind(p.mod[size_t(x.first)].kind).p[size_t(x.second)], r), 5); } }
  // ---- one of the better ones: wilder while there is little, surer as it fills
  std::vector<Try *> list; float best = -99; for (auto &f : found) for (auto &x : f) { list.push_back(&x); best = std::max(best, x.w); } if (list.empty()) return false; const float heat = std::max(.4f, .85f - .015f * float(p.cable.size()));
  for (int go = 0; go < 12 && !list.empty(); ++go) {
    float all = 0; for (auto *x : list) all += std::exp((x->w - best) / heat); float u = r.uni() * all; size_t k = 0; while (k + 1 < list.size() && (u -= std::exp((list[k]->w - best) / heat)) > 0) ++k; Try *x = list[k]; list.erase(list.begin() + long(k));
    UniPatch q = std::move(x->p); std::vector<UniCable> went; for (size_t j = 0; j < p.cable.size(); ++j) { const auto &a = p.cable[j], &b = q.cable[j]; if (a.from != b.from || a.out != b.out || a.to != b.to || a.in != b.in) went.push_back(b); }
    openGates(q); closeGates(q); if (uniVoices(q) < voices) continue; mend(q, r, t, plan, light ? 1 : went.size() > 1 ? 1 : 2, light, &went); calm(q); p = std::move(q); placed = p.cable.back(); if (moved) *moved = std::move(went); return true;
  }
  return false;
}
