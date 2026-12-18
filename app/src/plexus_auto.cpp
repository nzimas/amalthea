// AUTO (docs/PLEXUS.md): the pedal played by a second player, who listens. It is neither a sequence nor a die thrown:
//   the ear      whether something is being played in, its attacks, its pauses;
//   the piece    sections of a few moves that GROW the loop, PLAY with it or STRIP it, each with one ReadFX it comes back to;
//   the choice   every move weighed by what is heard and by the section; chance picks among the few that fit best, and
//                the last ones made weigh less.
// It works by the commands a foot and a hand have, on the bar or the quant clock, and never turns the player down. It
// undoes only its own work. Switched off it lets go: a function being recorded ends on its clock, the loop, its takes,
// SCROLL, the ReadFX and the Game stay as they are.
#include "plexus.hpp"
#include <algorithm>
#include <cmath>
namespace amalthea {
namespace {
enum { Grow, Play, Strip };
constexpr int Reaction = 4;                         // hundredths of a second between a note and knowing of it
uint32_t next(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
struct Hands {
  PlexusState &g; PlexusAuto &a; const PlexusReport &r;
  double bar, len, quant, phrase, speed, Longest; bool drew = false;   // speed: AUTO PACE, 1 in the middle; Longest: seconds a loop is made to last
  explicit Hands(PlexusState &s) : g(s), a(s.self), r(s.report) {
    bar = double(r.bar) / PlexusRate; len = double(r.length) / PlexusRate;
    if (bar <= 0) bar = len;
    quant = bar / plexusQuantDivOf(g.now.game.p.quantDiv);
    phrase = bar > 0 ? bar : 4; while (phrase < 2) phrase *= 2; while (phrase > 6) phrase /= 2;
    speed = std::pow(2., (double(g.now.autoPace) - .5) * 4.6);
    phrase = std::max(std::max(.25, quant), phrase / std::pow(speed, .6)); Longest = std::clamp(48 / std::sqrt(speed), 24., 80.);
  }
  double uni() { return double(next(a.rng) >> 8) / 16777216.0; }
  bool chance(int percent) { return uni() * 100 < percent; }
  int range(int lo, int hi) { return hi <= lo ? lo : lo + int(uni() * (hi - lo + 1)); }
  double pick(std::initializer_list<double> v) { return *(v.begin() + range(0, int(v.size()) - 1)); }
  // Where a layer goes: the first loop near the middle, then mostly to the side that has less, seldom twice the same place.
  bool fed() const { return g.now.resample && r.layers > 0; }   // (RESAMPLE: there is always something to record)
  // Is there something to record? A signal, or with RESAMPLE the loop's own layers.
  bool live(double within = .35) const { return a.quiet < within || fed(); }
  static bool takesIn(int f) { return f == PfRecord || f == PfOverdub || f == PfHalfDub || f == PfReplace || f == PfSubstitute || f == PfInsert || f == PfStack; }
  static bool silences(int f) { return f == PfReplace || f == PfSubstitute || f == PfInsert; }   // (where nothing is played the loop has a hole)
  bool empty() const { return !fed() && a.sung < std::max(.25, a.taken * .25); }
  // What was being recorded is mostly silence: it does not stay.
  void drop(int f) {
    plexusSend(g, PcShake); if (f == PfReplace || f == PfSubstitute) plexusSend(g, PcUndo);   // (those are in the loop already)
    a.func = PfNone;
  }
  void place(int f) {
    if (f != PfRecord && f != PfOverdub && f != PfHalfDub && f != PfReplace && f != PfSubstitute && f != PfInsert && f != PfMultiply && f != PfStack) return;
    if (!a.panKnown) { a.panKnown = true; a.panHome = g.now.layerPan; }
    float p;
    if (f == PfRecord) { a.side = 0; p = float(range(-3, 3)) / 20; }
    else {
      const bool left = std::fabs(a.side) < .05f ? chance(50) : (a.side > 0) == chance(78);
      p = float(chance(15) ? range(0, 4) : range(6, f == PfMultiply ? 12 : 20)) / 20 * (left ? -1.f : 1.f);
    }
    a.side = std::clamp(a.side + p, -1.5f, 1.5f); g.now.layerPan = p; changed();
  }
  void panBack() { if (a.panKnown) g.now.layerPan = a.panHome; a.panKnown = false; changed(); }
  void scrollTo(int by) { plexusSend(g, PcScroll, by); if (chance(80)) plexusSend(g, PcTakePan, 256 | (100 + (chance(50) ? 5 : -5) * range(4, 20))); }   // (a take heard before keeps its place)
  void act(int f, int when, int late = 0) { place(f); plexusSend(g, PcAct, f | when << 5 | late << 8); a.func = uint8_t(f); a.at = 0; a.sung = a.taken = 0; }
  void stop(int f, int late = 0) { plexusSend(g, PcStop, f | late << 8); if (a.func == f) a.func = PfNone; }
  bool runs(int f) const { return (r.mode == PmFunction || r.mode == PmPaused) && r.func == f; }
  void changed() { ++g.revision; drew = true; }
  void go(int step) { a.step = step; a.t = 0; }
  void done(double rest) { a.before = a.last; a.last = a.move; a.move = MvRest; a.step = 0; a.t = 0; a.rest = rest; ++a.moved; drew = true; }
  void breathe() { done(phrase * (a.presence > .5 ? pick({.25, .5, .5, 1, 1.5}) : pick({.25, .25, .5, 1})) / std::pow(speed, .6)); }
  void decay(float v) { if (a.decayHome < 0) a.decayHome = g.now.knob[PkDecay]; g.now.knob[PkDecay] = a.decaySet = v; ++g.decayMoves; changed(); }
  void decayBack() {                                // (unless the player has turned it since)
    if (a.decayHome >= 0 && std::fabs(g.now.knob[PkDecay] - a.decaySet) < 1e-4f) { g.now.knob[PkDecay] = a.decayHome; ++g.decayMoves; changed(); }
    a.decayHome = -1;
  }
  void printFx(bool on) {                           // what MULTIPLY records has the ReadFX in it
    auto &f = g.now.game.p.feedback;
    if (on && a.feedbackHome < 0) { a.feedbackHome = f; f = 10; changed(); }
    else if (!on && a.feedbackHome >= 0) { f = uint8_t(a.feedbackHome); a.feedbackHome = -1; changed(); }
  }
  void swell(float pedal) {                         // the expression pedal: what is played grows into the loop
    auto &k = g.now.knob[PkPedal]; auto &e = g.now.game.p.exp;
    if (pedal < 0) { if (a.swell) { a.swell = false; e = PeOff; k = 0; changed(); } return; }
    if (!a.swell) { a.swell = true; e = PeSwell1; k = 0; changed(); }
    if (std::fabs(pedal - k) > .015f) { k = pedal; changed(); }
  }
  void handOff() { if (a.handFx >= 0) plexusSend(g, PcFx, a.handFx); a.handFx = -1; }
  void letGo(bool fx) {
    handOff(); swell(-1);
    if (a.func != PfNone) stop(a.func);
    if (a.dub) { plexusSend(g, PcStop, PfOverdub); a.dub = false; }
    if (fx && a.fx >= 0) plexusSend(g, PcFx, a.fx);
    a.fx = -1; decayBack(); printFx(false);
  }
  // ---- the ReadFX of a section: one of the Game's switches, its effect drawn anew now and then
  int readFx(bool other = false) {
    int sw[PlexusSwitches], n = 0;
    for (int k = 0; k < PlexusSwitches; ++k) if (g.now.game.sw[size_t(k)].func == PfReadFx && (!other || k != a.motif)) sw[n++] = k;
    return n ? sw[range(0, n - 1)] : -1;
  }
  void fxOn(int sw, bool on) { plexusSend(g, PcFx, sw | (on ? 256 : 0)); a.fx = on ? sw : -1; }
  void newGame() {
    auto &game = g.now.game; const PlexusParams was = game.p; const int from = g.now.gameNumber;
    int own[PlexusGames], n = 0; for (int k = 0; k < int(g.user.size()); ++k) if (g.user[size_t(k)]) own[n++] = PlexusFactoryGames + 1 + k;
    const double u = uni(); a.fx = -1; int number = 0;
    if (game.recipe >= 0 && u < .15) plexusVaryGame(game, next(a.rng));
    else if (u < .4) { plexusDrawGame(game, range(0, PlexusRecipes - 1), next(a.rng)); ++g.gameSerial; }
    else {                                          // GAME turned: one of the pedal's fifty, or of the player's own
      do number = n && chance(30) ? own[range(0, n - 1)] : range(1, PlexusFactoryGames); while (number == from);
      const uint64_t rev = g.revision; plexusTakeGame(g, number); g.revision = rev;
    }
    game.p.exp = was.exp; game.p.killDry = was.killDry; game.p.forceDry = was.forceDry; game.p.sync = was.sync; game.p.bpm = was.bpm;   // (the player's own sound is the player's)
    plexusCheck(game); g.now.gameNumber = number; a.motif = -1; a.gameAge = 0; ++a.games; changed();
  }
  void turnParam() {
    auto &p = g.now.game.p;
    switch (range(0, 6)) {
      case 0: p.quantDiv = uint8_t(pick({2, 3, 4, 6, 6, 7})); break;      // 3 4 5 8 8 16
      case 1: case 2: p.scrollDiv = uint8_t(pick({0, 1, 2, 3, 4})); p.scrollQuant = uint8_t(pick({0, 2, 2})); break;
      case 3: p.mix = uint8_t(pick({10, 10, 8, 7, 5})); break;
      case 4: p.lpf = uint8_t(p.lpf ? 0 : range(1, 4)); break;            // (heard in what is written from now on)
      case 5: p.hpf = uint8_t(p.hpf ? 0 : range(1, 3)); break;
      default: {                                                          // the loop nearer or further; the player stays where he is
        auto &k = g.now.knob[PkDryLoop]; if (k <= .505f) k = float(range(37, 50)) / 100; break;
      }
    }
    plexusCheck(g.now.game); changed();
  }
  void bendFx(PlexusFx &f) {                        // one thing about a ReadFX, while it sounds
    switch (range(0, 7)) {
      case 0: f.pitch = int8_t(f.pitch ? 0 : pick({12, 7, 5, -5, -12, -24, 19})); break;
      case 1: f.reverse = uint8_t(f.reverse ? 0 : pick({1, 1, 2})); break;
      case 2: case 3: f.stutter = uint8_t(f.stutter ? std::clamp(int(f.stutter) + int(pick({-3, -2, -1, 1, 2, 3})), 1, PlexusStutters) : range(6, PlexusFractions)); break;
      case 4: f.drift = uint8_t(f.drift && chance(50) ? 0 : range(1, PlexusDrifts)); if (!f.stutter) f.stutter = uint8_t(range(6, PlexusFractions)); break;
      case 5: f.rabit = uint8_t(f.rabit ? 0 : range(1, PlexusRabits)); break;
      case 6: f.wave = uint8_t(f.wave && chance(40) ? 0 : range(1, 100)); f.speed = uint8_t(range(4, 40)); f.depth = uint8_t(range(1, 12)); break;
      default: if (f.habit || chance(50)) f.habit = uint8_t(f.habit ? 0 : range(1, 4)); else if (chance(50)) f.redux = uint8_t(f.redux ? 0 : range(4, 30)); else f.glide = uint8_t(f.glide ? 0 : range(10, 45)); break;
    }
    if (plexusFxPlain(f)) plexusDrawFx(f, next(a.rng), g.now.game.recipe);
    plexusCheck(g.now.game); changed();
  }
  // ---- the other hand: busier with the pace, and free while a foot is down
  void hands(double dt) {
    if (a.handFx >= 0 && (a.tap -= dt) <= 0) handOff();
    if (g.now.autoPace < .03f || r.length <= 0 || r.scrolling || (a.hand -= dt) > 0) return;
    a.hand = 7 / std::pow(speed, 1.4) * (.4 + 1.2 * uni());
    const bool idle = r.mode == PmSample || r.mode == PmTails, sounding = a.fx >= 0 || a.handFx >= 0;
    if (a.move == MvRecord || a.move == MvGame) return;
    ++a.handed;
    if (sounding && chance(65)) { if (!g.editing) bendFx(g.now.game.sw[size_t(a.fx >= 0 ? a.fx : a.handFx)].fx); return; }
    if (!sounding && !r.fxOn && a.move != MvFx && a.move != MvScroll && chance(60)) {
      const int sw = readFx(); if (sw < 0) return;
      a.handFx = sw; a.tap = std::clamp(quant * pick({1, 1, 2, 3, 4}), .12, 5.); plexusSend(g, PcFx, sw | 256); return;
    }
    if (idle && quant > .06 && chance(45)) { if (chance(35)) plexusSend(g, PcAct, PfStart | PwQuant << 5); plexusSend(g, PcAct, PfTrig | PwQuant << 5); return; }
    if (!g.editing && !a.swell && a.feedbackHome < 0) turnParam();
  }
  // ---- what next
  void choose() {
    if (a.left <= 0) {                              // another section
      a.section = a.section == Grow ? Play : a.section == Play ? (a.layers >= 3 || chance(45) ? Strip : Grow) : chance(75) ? Grow : Play;
      a.left = range(3, 6); a.motif = -1;
    }
    --a.left;
    double w[PlexusMoves] = {};
    const bool heard = a.quiet < .5, plays = heard || fed(); const double bars = bar > 0 ? len / bar : 1;
    const bool own = r.undo > a.baseUndo, room = len * 1.5 < Longest, free = !g.editing;
    handOff();
    auto brisk = [&](double secs) { return 1 / (1 + secs * speed / 60); };   // (the busier, the less is spent on one long thing)
    const bool theirs = r.hand != PfNone;
    auto lean = [&](double grow, double play, double strip) { return a.section == Grow ? grow : a.section == Play ? play : strip; };
    if (r.scrolling) w[MvScroll] = 1;               // (left in the past by someone: nothing else can be done there)
    else {
      w[MvLayer] = !plays || r.overdub ? 0 : lean(3, 1.2, .5) * (a.layers < 5 ? 1 : .3);
      w[MvStretch] = len * 2 > Longest ? 0 : (plays ? 1.4 : .35) * lean(1.6, .7, .2) * brisk(len * 2);
      w[MvCrop] = bars < 2 ? 0 : lean(.2, .9, 1.6) * std::min(1.5, bars / 4) * brisk(len / 2);
      w[MvInsert] = !plays || !room ? 0 : lean(1, .7, .4);
      w[MvInstut] = !room ? 0 : lean(.7, .7, .2);
      w[MvRevins] = !room ? 0 : lean(.4, .7, .2);
      w[MvReplace] = !plays || a.layers < 2 ? 0 : lean(.5, .8, 1.5);
      w[MvScroll] = r.scrollMost < 1 ? 0 : lean(.6, 2, 1.1) * (plays ? .8 : 1.4);
      w[MvFx] = readFx() < 0 ? 0 : lean(.8, 2.4, .8) * (plays ? .9 : 1.4);
      w[MvRetrig] = quant < .08 ? 0 : lean(.4, 1.1, .7);
      w[MvMute] = quant < .08 ? 0 : lean(.15, .4, .8);
      w[MvThin] = !own || a.layers < 2 ? 0 : lean(.15, .4, 1.3) * std::min(3, a.layers - 1) * .6;
      w[MvFade] = g.now.knob[PkDecay] < .995f || len > 20 ? 0 : lean(.4, .5, 1.3) * (a.layers >= 2 ? 1 : .3);
      w[MvGame] = !free || a.gameAge < 16 / speed ? 0 : lean(1, 2, 1.2) * std::min(2.5, a.gameAge * speed / 35);   // (the longer since, the likelier)
      w[MvParam] = !free ? 0 : lean(.6, .8, .5);
      w[MvStack] = !plays || len * 2 > Longest || bar < .4 ? 0 : lean(1, .5, .1) * brisk(len * 2);
      w[MvHalf] = !plays || r.overdub ? 0 : lean(.6, .6, .2);
      w[MvPause] = lean(.1, .5, .5);
      w[MvSwell] = !plays || r.overdub || !free || g.now.game.p.exp != PeOff || g.now.knob[PkPedal] > 0 ? 0 : lean(1.2, .6, .3);
      w[MvRecord] = a.loopAge < 75 / std::sqrt(speed) || !heard || a.busy > 3 || r.hosted ? 0 : lean(.2, .2, 1.4);   // (a new phrase after a pause: a new loop)
      w[MvRest] = plays ? .5 : .25;
    }
    if (theirs) for (int k = 0; k < PlexusMoves; ++k) if (k != MvFx && k != MvGame && k != MvParam && k != MvRest) w[k] = 0;   // (the player is at work in the loop: only around it)
    if (g.handFx >= 0) w[MvFx] = w[MvGame] = 0;
    for (int k = 0; k < PlexusMoves; ++k) w[k] *= 1 + .15 * a.ago[size_t(k)];
    w[a.last] *= .2; w[a.before] *= .55;
    if (a.shaken) {                                 // (the player did not like it: anything but that, and the likely ones less so)
      for (auto &v : w) v = std::sqrt(v);
      w[a.last] = w[MvRest] = 0; a.shaken = false;
    }
    // chance, among the six that fit best
    constexpr int Few = 6; int best[Few]; std::fill(best, best + Few, -1);
    for (int k = 0; k < PlexusMoves; ++k) if (w[k] > 0) for (int i = 0; i < Few; ++i) if (best[i] < 0 || w[k] > w[best[i]]) { for (int j = Few - 1; j > i; --j) best[j] = best[j - 1]; best[i] = k; break; }
    double sum = 0; for (int k : best) if (k >= 0) sum += w[k];
    double u = uni() * sum; int m = MvRest;
    for (int k : best) if (k >= 0) { m = k; if ((u -= w[k]) < 0) break; }
    for (auto &n : a.ago) n = uint8_t(std::min(n + 1, 20));
    a.ago[size_t(m)] = 0;
    a.move = uint8_t(m); a.step = 0; a.t = 0; a.count = a.count2 = 0; a.flag = false; drew = true;
  }
  // a function of so many bars: 0 asks for it, 1 waits for it, 2 ends it half a bar before its last line
  bool cycles(int func, int bars) {
    if (a.step == 0) { if (takesIn(func) && !live()) return true; act(func, PwBar); go(1); }
    else if (a.step == 1) { if (runs(func)) go(2); else if (takesIn(func) && !live(.8)) { stop(func); return true; } else if (a.t > bar * 1.2 + 1) { stop(func); return true; } }
    else if (a.step == 2) { if (!runs(func)) return true; if (double(r.recorded) / PlexusRate > (bars - .5) * bar) { plexusSend(g, PcStop, func); go(3); } }
    else if (!runs(func) || a.t > bar * 2 + 1) { a.func = PfNone; return true; }
    return false;
  }
  // a function for a while, on the quant clock
  bool stretch(int func, double secs) {
    if (a.step == 0) { if (takesIn(func) && !live()) return true; act(func, PwQuant); go(1); }
    else if (a.step == 1) { if (runs(func)) { a.sung = a.taken = 0; go(2); } else if (takesIn(func) && !live(.5)) { stop(func); return true; } else if (a.t > quant * 2 + 1) { stop(func); return true; } }
    else if (a.step >= 2 && silences(func) && runs(func) && (!live(.6) || (a.step == 3 && a.taken > .5 && empty()))) { drop(func); return true; }   // (the player has stopped: no hole)
    else if (a.step == 2) { if (!runs(func)) return true; if (a.t > std::max(.02, secs - quant * .5) || (takesIn(func) && !live(1.2))) { plexusSend(g, PcStop, func); go(3); } }
    else if (!runs(func) || a.t > quant * 2 + 1) { a.func = PfNone; return true; }
    return false;
  }
  void record() {
    const double got = double(r.recorded) / PlexusRate;
    if (a.step == 0) {
      if (r.recorded > 0 && r.func == PfRecord) { a.func = PfRecord; a.count = range(5, 12); go(2); return; }   // (the player has begun one)
      if (len > 0 && a.quiet > 2) { breathe(); return; }   // (nobody plays: there is nothing to listen to, and the loop has other uses)
      if (a.onset) { act(PfRecord, r.hosted ? PwBar : PwNow, Reaction); a.count = r.hosted ? int(pick({1, 2, 2, 4})) : range(4, 11); go(1); drew = true; }
    } else if (a.step == 1) { if (r.recorded > 0) { a.sung = a.taken = 0; go(2); } else if (a.quiet > 1.2) { stop(PfRecord); go(0); } else if (a.t > (r.hosted ? bar * 1.2 : 0) + 1) { stop(PfRecord); go(0); } }
    else if (a.step == 2) {
      if (r.recorded <= 0) { go(3); return; }
      if (a.func == PfRecord && ((a.quiet > 2.5 && empty()) || (r.hosted && got > (a.count - .5) * bar && empty()) || (a.quiet > 1.1 && got > 2 && a.sung < .35))) {   // (a knock, not music: not a loop)
        drop(PfRecord); if (len > 0) breathe(); else go(0); return;
      }
      if (r.hosted && bar > 0) { if (got > (a.count - .5) * bar) { plexusSend(g, PcStop, PfRecord); go(3); } return; }
      // free: after a while it ends on a note, so that the loop falls in with what is played; or in a pause, the pause left out
      if (a.quiet > 1.1 && got > 2) { plexusSend(g, PcStop, PfRecord | int(std::clamp(a.quiet * 100 - 25, 0., 120.)) << 8); go(3); }
      else if ((got > a.count && a.onset) || got > a.count * 1.7) { plexusSend(g, PcStop, PfRecord | Reaction << 8); go(3); }
    } else if (r.recorded <= 0 || a.t > bar * 2 + 1) {
      a.func = PfNone; if (r.length <= 0) { go(0); return; }
      a.layers = 1; a.loopAge = 0; a.mixed = false; a.baseUndo = r.undo; a.section = Grow; a.left = range(3, 5); a.motif = -1; done(phrase * pick({.5, 1}));
    }
  }
  void play() {
    switch (a.move) {
      case MvRecord: record(); break;
      case MvLayer:
        if (a.step == 0 && !live()) { done(.2); break; }
        if (a.step == 0) { act(PfOverdub, PwQuant); a.func = PfNone; a.dub = true; a.count = len < 4 ? range(1, 3) : 1; go(1);
          if (chance(30) && !r.fxOn) { if (a.motif < 0) a.motif = readFx(); if (a.motif >= 0) fxOn(a.motif, true); } }   // (now and then through the section's ReadFX)
        else if (a.step == 1) { if (r.overdub) { a.sung = a.taken = 0; go(2); } else if (a.t > quant + 1 || !live(.8)) { plexusSend(g, PcStop, PfOverdub); a.dub = false; if (a.fx >= 0) fxOn(a.fx, false); breathe(); } }
        else if (!r.overdub) { a.dub = false; ++a.layers; if (a.fx >= 0) fxOn(a.fx, false); breathe(); }
        else if (a.step == 2 && (a.t > std::min(24. / std::sqrt(speed), std::max(2.5, a.count * len)) || (!fed() && a.quiet > std::max(1.5, bar * .5) && a.t > 1))) { plexusSend(g, PcStop, PfOverdub); go(3); }
        else if (a.step == 3 && a.t > quant * 2 + 1) { a.dub = false; ++a.layers; if (a.fx >= 0) fxOn(a.fx, false); breathe(); }
        break;
      case MvStretch:
        if (!a.count) a.count = std::max(2, int(std::lround(len / bar)) * (len * 3 < Longest * .5 && chance(35) ? 3 : 2));
        if (cycles(PfMultiply, a.count)) { if (a.presence > .3) ++a.layers; breathe(); }
        break;
      case MvCrop:
        if (!a.count) { const int b = std::max(2, int(std::lround(len / bar))); a.count = std::max(1, chance(60) ? b / 2 : range(1, b - 1)); }
        if (cycles(PfMultiply, a.count)) breathe();
        break;
      case MvInsert: case MvInstut: case MvRevins: case MvReplace:
        if (!a.count) { a.count = a.move == MvInsert ? PfInsert : a.move == MvInstut ? PfInstut : a.move == MvRevins ? PfRevins : chance(55) ? PfSubstitute : PfReplace; a.count2 = int(std::min(6., std::max(quant, bar * pick({.25, .5, .5, 1}))) * 1000); }
        if (stretch(a.count, a.count2 / 1000.)) breathe();
        break;
      case MvScroll:   // back through the takes, a step or two there, then back to now, kept, or the walk itself recorded
        if (a.step == 0) {
          a.count = range(0, 3); a.flag = !r.scrolling && r.scrollMost > 0 && len * 2 < Longest && chance(25);
          if (a.flag) { a.count = int(std::max(1., std::round(phrase * 2 / bar))); act(PfMultiply, PwBar); }
          const int div = plexusScrollDivOf(g.now.game.p.scrollDiv);
          if (!r.scrolling) scrollTo(-range(1, std::max(1, std::min(r.scrollMost, div * 2))));
          a.at = 0; go(1);
        } else if (a.flag) {
          const double got = runs(PfMultiply) ? double(r.recorded) / PlexusRate : 0;
          if (a.step == 1) { if (got > 0) go(2); else if (a.t > bar + 1) { stop(PfMultiply); a.flag = false; a.count = 0; go(1); } }
          else if (a.step == 2) {
            if (got <= 0) { a.func = PfNone; breathe(); }
            else if (got > (a.count - .5) * bar) { plexusSend(g, PcStop, PfMultiply); go(3); }
            else if (a.at > std::max(phrase / 2, quant)) { a.at = 0; scrollTo(r.scroll > 1 && chance(55) ? 1 : -1); }
          } else if (got <= 0 || a.t > bar * 2 + 1) { a.func = PfNone; breathe(); }
        } else if (a.t > 1 && !r.scrolling) breathe();   // (it did not get there, or someone came back)
        else if (a.at > phrase * (a.count ? .5 : 1)) {
          a.at = 0;
          if (a.count-- > 0) scrollTo(r.scroll > 1 && chance(50) ? 1 : -1);
          else if (a.layers >= 3 && !a.mixed && chance(25)) { plexusSend(g, PcScrollApply); a.layers = std::max(1, a.layers - 1); a.baseUndo = 0; breathe(); }
          else { plexusSend(g, PcScroll, 10000); breathe(); }
        }
        break;
      case MvFx:       // the section's ReadFX; now and then another after it, or the loop recorded through it
        if (a.step == 0) {
          if (r.fxOn && a.fx < 0 && a.t < .15) return;   // (the other hand is only just off it)
          if (g.handFx >= 0) { done(.2); return; }
          if (r.fxOn && a.fx < 0) { for (int k = 0; k < PlexusSwitches; ++k) if (r.fxOn >> k & 1) plexusSend(g, PcFx, k); breathe(); return; }   // (one left on: off)
          if (a.motif < 0 || g.now.game.sw[size_t(a.motif)].func != PfReadFx || chance(45)) { a.motif = readFx(chance(80)); if (a.motif < 0) a.motif = readFx(); }
          if (a.motif < 0) { done(.2); return; }
          if (!g.editing && chance(30)) { plexusDrawFx(g.now.game.sw[size_t(a.motif)].fx, next(a.rng), chance(50) ? g.now.game.recipe : -1); ++a.made; changed(); }   // (another effect on that switch)
          a.flag = len < 20 / speed && bar > 0 && r.hand == PfNone && chance(22); a.count = int(uni() * (1.2 + speed)); a.count = std::min(a.count, 5);   // (how many more after it)
          fxOn(a.motif, true);
          if (a.flag) { printFx(true); a.count2 = std::max(1, int(std::lround(len / bar))); go(10); }
          else { a.count2 = int(phrase * pick({.25, .5, .5, 1, 1, 2}) * 1000); go(1); }
        } else if (a.step >= 10) {                  // (recorded: one time round)
          a.step -= 10; const bool over = cycles(PfMultiply, a.count2); a.step += 10;
          if (over) { printFx(false); if (a.fx >= 0) fxOn(a.fx, false); breathe(); }
        } else if (a.t > a.count2 / 1000.) {
          if (a.fx >= 0) fxOn(a.fx, false);
          const int other = a.count ? readFx(true) : -1;
          if (other >= 0) { --a.count; a.motif = other; fxOn(other, true); a.count2 = int(phrase * pick({.25, .5, 1}) * 1000); go(1); } else breathe();
        }
        break;
      case MvRetrig:
        if (a.step == 0 && !a.count2) { a.count = range(1, 4); a.count2 = 1; }
        if (stretch(PfMutrig, quant)) { if (--a.count > 0) go(0); else breathe(); }
        break;
      case MvMute:
        if (!a.count) a.count = int(std::min(4., quant * range(1, 4)) * 1000) + 1;
        if (stretch(PfMute, a.count / 1000.)) breathe();
        break;
      case MvThin:
        if (a.step == 0) { a.count = a.layers >= 4 && chance(50) ? 2 : 1; go(1); a.t = 99; }
        if (a.t > phrase) {
          if (a.count-- > 0 && r.undo > a.baseUndo) { plexusSend(g, PcUndo); a.layers = std::max(1, a.layers - 1); go(1); } else breathe();
        }
        break;
      case MvFade:     // the loop left to die away for a while; played into, if there is something
        if (a.step == 0) {
          decay(float(range(55, 82)) / 100); a.count = int(std::min(24., std::max(3., len * range(1, 3))) * 1000);
          if ((a.quiet < .5 || fed()) && !r.overdub) { act(PfOverdub, PwQuant); a.func = PfNone; a.dub = true; }
          go(1);
        } else if (a.t > a.count / 1000.) { if (a.dub) { plexusSend(g, PcStop, PfOverdub); a.dub = false; } else a.layers = std::max(1, a.layers - 1); decayBack(); breathe(); }
        break;
      case MvStack:
        if (!a.count) a.count = range(2, std::max(2, std::min(4, int(Longest / bar))));
        if (cycles(PfStack, a.count)) { ++a.layers; breathe(); }
        break;
      case MvHalf:
        if (!a.count) a.count = int(std::clamp(len * pick({.5, 1, 1, 2}), 1., 12 / std::sqrt(speed)) * 1000);
        if (stretch(PfHalfDub, a.count / 1000.)) { ++a.layers; breathe(); }
        break;
      case MvPause:
        if (!a.count) a.count = int(std::clamp(quant * range(1, 3), .1, 1.5) * 1000);
        if (stretch(PfPause, a.count / 1000.)) breathe();
        break;
      case MvSwell: {
        const double secs = a.count / 1000.;
        if (a.step == 0 && !live()) { done(.2); break; }
        if (a.step == 0) { swell(0); act(PfOverdub, PwNow); a.func = PfNone; a.dub = true; a.count = int(std::clamp(phrase * pick({1, 2, 2}), 1.5, 12.) * 1000); go(1); }
        else if (a.t < secs && (a.t < .5 || r.overdub)) swell(float(.5 - .5 * std::cos(6.283185307 * a.t / secs)));
        else if (a.step == 1) { swell(0); plexusSend(g, PcStop, PfOverdub); go(2); a.count = 0; }
        else if (a.t > .1) { a.dub = false; swell(-1); ++a.layers; breathe(); }
        break;
      }
      case MvGame: {                                // and then what it has is heard
        newGame(); done(.1); a.move = readFx() >= 0 ? MvFx : MvRest; a.count = a.count2 = 0; a.flag = false; a.rest = .2; break;
      }
      case MvParam: turnParam(); done(phrase * .25); break;
      default: done(phrase * pick({.5, 1})); break;
    }
  }
};
} // namespace

const char *plexusAutoWord(const PlexusState &g) {
  const auto &a = g.self; const auto &r = g.report;
  const bool waits = a.move == MvRest || (a.move == MvRecord && r.recorded <= 0);
  return waits && a.quiet > 2 ? "NO SIGNAL" : plexusMoveName(waits ? int(MvRest) : a.move);
}
const char *plexusMoveName(int m) {
  static const char *const n[PlexusMoves] = {"LISTENING", "RECORD", "LAYER", "STRETCH", "CROP", "INSERT", "DOUBLE", "BACKWARDS", "OVERWRITE", "LOOK BACK", "BEND", "RETRIG", "DROP OUT", "THIN OUT", "FADE", "NEW GAME", "TURN", "STACK", "HALF SPEED", "PAUSE", "SWELL"};
  return n[std::clamp(m, 0, PlexusMoves - 1)];
}
void plexusAutoSet(PlexusState &g, bool on, uint32_t seed) {
  if (on == g.now.autoOn) return;
  if (!on) {
    Hands h(g);
    h.letGo(false);                                 // (its ReadFX stays on, its SCROLL where it is)
    if (h.r.hand == PfNone) h.panBack();            // (PAN where the player had it; the layers stay where they are)
    for (int f : {PfMute, PfPause, PfMutrig}) if (h.runs(f)) plexusSend(g, PcStop, f);
    g.self = PlexusAuto();
  } else {
    g.self = PlexusAuto(); uint32_t s = (seed ? seed : g.seed) ^ 0x41b5a7c3u; if (!s) s = 1; for (int k = 0; k < 6; ++k) next(s);
    g.self.rng = s; g.self.baseUndo = g.report.undo; g.self.layers = g.report.length > 0 ? 2 : 0; g.self.rest = .6; g.self.left = 3;
  }
  g.now.autoOn = on; ++g.moves;
}
void plexusAutoShake(PlexusState &g) {
  if (!g.now.autoOn) return;
  auto &a = g.self; Hands h(g);
  plexusSend(g, PcShake);
  a.func = PfNone; a.dub = false; h.letGo(true);
  if (a.move != MvRest) { a.before = a.last; a.last = a.move; }
  a.move = MvRest; a.step = 0; a.t = 0; a.rest = .05; a.shaken = true;
  a.section = h.range(Grow, Strip); a.left = h.range(3, 6); a.motif = -1;
  if (a.last == MvFx && !g.editing && g.handFx < 0) {   // (other effects, then)
    for (auto &s : g.now.game.sw) if (s.func == PfReadFx) plexusDrawFx(s.fx, next(a.rng), h.chance(50) ? g.now.game.recipe : -1);
    plexusCheck(g.now.game); h.changed();
  }
}
void plexusAutoHands(PlexusState &g, int func) {
  if (!g.now.autoOn) return;
  Hands h(g); auto &a = g.self;
  if (func != PfNone && (func == a.func || (func == PfOverdub && a.dub))) { a.func = PfNone; a.dub = false; }   // (the press ends it: not twice)
  const bool works = plexusTwoStep(func);
  if (works && h.r.hand != func) { if (a.panSet) { g.now.layerPan = a.panHome; h.changed(); } else h.place(func); }   // (the player's layer too, unless PAN was set by hand)
  if (works && a.move == MvFx && a.step < 10 && a.step > 0) return;   // (its ReadFX goes on over what the player does)
  h.letGo(true);
  a.move = MvRest; a.step = 0; a.t = 0; a.rest = h.phrase * (works ? .5 : 2);
}
PlexusScene plexusAutoScene(const PlexusState &g) {
  PlexusScene n = g.now; const auto &a = g.self;
  if (a.decayHome >= 0 && std::fabs(n.knob[PkDecay] - a.decaySet) < 1e-4f) n.knob[PkDecay] = a.decayHome;
  if (a.feedbackHome >= 0) n.game.p.feedback = uint8_t(a.feedbackHome);
  if (a.panKnown) n.layerPan = a.panHome;
  if (a.swell) { n.game.p.exp = PeOff; n.knob[PkPedal] = 0; }
  return n;
}
bool plexusAutoTick(PlexusState &g, double dt) {
  if (!g.now.autoOn) return false;
  dt = std::clamp(dt, 0., .25);
  auto &a = g.self; const auto &r = g.report;
  // the ear
  const float in = r.inPeak;
  a.env = std::max(in, a.env * float(std::exp(-dt / .18)));
  // what never stops is hum or hiss: the least of the last four to eight seconds. Only a faint one counts as that, so a
  // long steady note is still a note.
  if (a.low < 0) a.low = a.env;
  a.low = std::min(a.low, a.env);
  if ((a.lowFor += dt) > 4) { a.lowFor = 0; a.lowBefore = a.low; a.low = a.env; }
  a.floor = a.lowBefore < 0 ? a.low : std::min(a.low, a.lowBefore);
  const bool on = a.env > std::clamp(a.floor * 2.2f, .008f, .02f);
  a.quick = std::max(in, a.quick * float(std::exp(-dt / .04)));
  a.taken += dt; if (a.quick > std::clamp(a.floor * 2.2f, .008f, .02f)) a.sung += dt;   // (without the tail of the slow one: a knock is short)
  a.sinceOnset += dt; a.onset = on && a.sinceOnset > .12 && (a.env > a.slow * 1.8f || a.quiet > .25);
  if (a.onset) a.sinceOnset = 0;
  a.slow += (a.env - a.slow) * float(1 - std::exp(-dt / .25));
  if (on) { if (a.quiet > .5) a.busy = 0; a.quiet = 0; a.busy += dt; } else a.quiet += dt;
  a.presence += ((on ? 1.f : 0.f) - a.presence) * float(1 - std::exp(-dt / 8));
  if (!g.now.playing || r.mode == PmStopped) { if (a.move != MvRest || a.dub) { a.func = PfNone; a.dub = false; Hands(g).letGo(false); a.move = MvRest; a.step = 0; } a.rest = .3; return false; }
  a.t += dt; a.at += dt; a.loopAge += dt; a.gameAge += dt; a.baseUndo = std::min(a.baseUndo, r.undo);
  // the player's own function: it goes before everything here, and what it leaves is not AUTO's to undo
  a.since += dt;
  if (r.hand != PfNone) {
    a.theirs = r.hand; a.since = 0; a.baseUndo = r.undo;
    if (a.func != PfNone || a.dub || (a.move != MvFx && a.move != MvGame && a.move != MvParam && a.move != MvRest) || (a.move == MvFx && a.step >= 10)) {
      Hands h(g); a.func = PfNone; a.dub = false; h.letGo(true); a.move = MvRest; a.step = 0; a.t = 0; a.rest = h.phrase * .5;
    }
  } else if (a.since < 1.5) {
    a.baseUndo = r.undo;
    if (a.theirs != PfNone) {
      if (a.theirs == PfRecord) { a.layers = 1; a.section = Grow; a.left = 4; } else ++a.layers;
      a.theirs = PfNone; a.mixed = true; a.loopAge = 0; a.rest = std::max(a.rest, 1.5);
    }
  }
  if (!g.commands.empty()) return false;            // (what it has asked for is still on its way)
  Hands h(g);
  if (r.length <= 0 && r.hand != PfNone) return false;    // (the player records the loop)
  if (r.length <= 0 && a.move != MvRecord) {        // no loop (any more): it waits for something to be played
    if (a.move != MvRest) { h.letGo(true); a.func = PfNone; }
    a.move = MvRecord; a.step = 0; a.t = 0; a.layers = 0; h.drew = true;
  }
  if (a.move == MvRest) { if ((a.rest -= dt) <= 0) { if (r.hand == PfNone && r.overdub) { plexusSend(g, PcStop, PfOverdub); a.rest = .3; } else if (r.hand == PfNone && r.mode == PmFunction) { if (a.t > h.bar * 2 + 8) { plexusSend(g, PcStop, r.func); a.t = 0; } } else h.choose(); } }   // (the player's own function runs: let it, for a while)
  else h.play();
  h.hands(dt);
  return h.drew;
}
} // namespace amalthea
