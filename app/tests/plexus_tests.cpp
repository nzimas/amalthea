#include <set>
// SPDX-License-Identifier: GPL-3.0-or-later
// PLEXUS: the looper and the appliance around it. What is recorded comes back at the length it was played; OVERDUB adds,
// UNDO takes away, MULTIPLY and INSERT change the length; a ReadFX moves the second head; the Games and the recipes are
// within their ranges; snapshots and sessions hold the loop; the panel, the gestures and the undo history; a PARLIAMENT
// seat; every page draws.
#include "core.hpp"
#include "fx_rack.hpp"
#include "parliament.hpp"
#include "plexus.hpp"
#include "plexus_dsp.hpp"
#include "studio_recorder.hpp"
#include "ui.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <unistd.h>
#include <vector>
using namespace amalthea;

static void check(bool b, const std::string &m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m.c_str()); exit(1); } }

// A looper with a state and a sine to play into it.
struct Bench {
  PlexusUnit u; PlexusState s; std::vector<float> loop; double t = 0; float hz = 220, amp = .4f;
  Bench() { plexusBlank(s, 1); u.restart(); s.now.playing = true; plexusSend(s, PcPlay, 1); run(4); }
  void run(int blocks, bool in = false) {
    loop.clear();
    for (int b = 0; b < blocks; ++b) {
      u.submit(s);
      float x[512], d[512], l[512];
      for (int i = 0; i < 256; ++i) { x[2 * i] = x[2 * i + 1] = in ? amp * float(std::sin(t)) : 0.f; t += 6.283185307 * hz / PlexusRate; }
      u.run(x, d, l, 256, true);
      for (float v : l) check(std::isfinite(v), "the loop is finite");
      loop.insert(loop.end(), l, l + 512);
    }
    u.report(s);
  }
  void tap(int sw) { plexusSend(s, PcPress, sw); plexusSend(s, PcRelease, sw); }
  double loud() const { double e = 0; for (float v : loop) e += double(v) * v; return std::sqrt(e / double(std::max<size_t>(1, loop.size()))); }
  std::shared_ptr<const PlexusLoop> read() {
    std::shared_ptr<const PlexusLoop> p;
    for (int k = 0; k < 2000; ++k) { u.ask(); if (u.given(p)) return p; run(1); }
    check(false, "the loop can be read out"); return p;
  }
};
static double difference(const PlexusLoop &a, const PlexusLoop &b) {
  if (a.audio.size() != b.audio.size()) return 1;
  double d = 0; for (size_t k = 0; k < a.audio.size(); ++k) d = std::max(d, std::fabs(double(a.audio[k]) - b.audio[k]) / 32768); return d;
}
static void undo(Editor &e) { e.action(Action::ShiftDown); e.action(Action::Shift2Down); e.action(Action::PrevTrack); e.action(Action::Shift2Up); e.action(Action::ShiftUp); }
static Editor opened(uint32_t seed = 0x51ab3u) { Editor e; e.entropy = seed; e.page = Page::Appliances; e.applianceItem = 10; e.action(Action::Enter); return e; }

int main() {
  // ---- a press that counts from a moment ago: RECORD has what was played since
  {
    Bench b; b.run(20, true); plexusSend(b.s, PcMark); b.run(17, true); plexusSend(b.s, PcPressLate, PsRecord); b.run(1, true);
    check(b.s.report.recorded == 18 * 256, "RECORD began when A was pressed"); b.run(60, true); b.tap(PsRecord); b.run(1);
    check(b.s.report.length == 78 * 256, "and ended at once"); b.run(78); check(b.loud() > .25, "the start is in it");
  }
  // ---- AUTO: long performances with someone playing phrases and pausing; then it lets go, and what sounds stays
  {
    std::array<int, PlexusMoves> made{}; int loaded = 0, drawn = 0, games = 0;
    std::set<float> places;
    for (uint32_t seed = 1; seed <= 4; ++seed) {
      Bench b; auto &s = b.s; s.seed = seed * 7919; s.now.knob[PkDryLoop] = .5f; s.now.autoPace = float(seed - 1) / 3;
      plexusAutoSet(s, true, seed * 104729); check(s.now.autoOn, "AUTO on");
      uint32_t r = seed * 31337; auto rnd = [&] { r ^= r << 13; r ^= r >> 17; r ^= r << 5; return double(r >> 8) / 16777216; };
      double t = 0, note = 1, end = 8, hz = 220, env = 0, ph = 0, stuck = 0, none = 0; int last = MvRest; const double dt = 256.0 / PlexusRate;
      auto go = [&](double secs, bool plays) {
        for (int k = 0; k < int(secs / dt); ++k) {
          float x[512], d[512], l[512];
          for (int i = 0; i < 256; ++i) {
            const double at = t + double(i) / PlexusRate;
            if (plays && at >= note) { if (at < end) { env = .35; hz = 110 * std::pow(2, double(int(rnd() * 24)) / 12); note = at + (rnd() < .3 ? .25 : .5); } else { note = at + 2 + rnd() * 12; end = note + 4 + rnd() * 14; } }
            env *= .99988; ph += 6.283185307 * hz / PlexusRate; x[2 * i] = x[2 * i + 1] = float(env * std::sin(ph));
          }
          t += dt; b.u.submit(s); b.u.run(x, d, l, 256, true);
          for (float v : l) if (!std::isfinite(v) || std::fabs(v) > 2) check(false, "AUTO's loop is sound");
          b.u.report(s); plexusAutoTick(s, dt);
          places.insert(s.now.layerPan);
          if (s.self.move != last) { last = s.self.move; ++made[size_t(last)]; stuck = 0; }
          if (last != MvRest && s.report.length > 0) stuck += dt;
          none = s.report.length > 0 || s.report.recorded > 0 ? 0 : none + dt;
          check(stuck < 130, std::string("AUTO never hangs: ") + plexusMoveName(last)); check(none < 25, "it records what is played");
          check((s.now.game.p.exp == PeOff || (s.self.swell && s.now.game.p.exp == PeSwell1)) && plexusAutoScene(s).game.p.exp == PeOff && plexusAutoScene(s).knob[PkDecay] == 1.f && !s.now.game.p.killDry && !s.now.game.p.forceDry && s.now.knob[PkDryLoop] <= .5051f, "it never turns the player down");
        }
      };
      go(150 + 37 * seed, true); if (s.now.gameNumber > 0) ++loaded; else if (s.self.games) ++drawn; games += int(s.self.games);
      { PlexusGame held = s.now.game; s.editing = true; const auto n = s.self.games; go(40, true); check(s.self.games == n && s.now.game.p.mix == held.p.mix, "GAME EDIT open: AUTO leaves the Game alone"); s.editing = false; }
      check(s.report.length > 0 && s.report.length < 120ll * PlexusRate, "a loop, not an endless one");
      const bool mine = s.report.hand != PfNone;
      plexusAutoSet(s, false); check(mine || s.now.layerPan == 0.f, "PAN back where the player had it"); check(!s.now.autoOn && s.now.knob[PkDecay] == 1.f, "AUTO off: DECAY back, so that the loop stays");
      go(70, false);                                  // (what it was recording ends on its clock)
      check(s.report.mode != PmFunction && !s.report.overdub && s.report.recorded == 0, "nothing is left recording");
      const auto id = s.report.loopId; const auto len = s.report.length; const int scroll = s.report.scroll; const auto fx = s.report.fxOn; const auto was = b.read();
      go(30, false); const auto is = b.read();
      check(s.report.loopId == id && s.report.length == len && s.report.scroll == scroll && s.report.fxOn == fx && was && is && difference(*was, *is) == 0, "the loop stays as it was");
    }
    check(*std::min_element(places.begin(), places.end()) < -.5f && *std::max_element(places.begin(), places.end()) > .5f && places.size() > 12, "AUTO puts the layers across the stereo image: " + std::to_string(places.size()));
    int kinds = 0; for (int k = 1; k < PlexusMoves; ++k) kinds += made[size_t(k)] > 0;
    check(games >= 12 && loaded + drawn == 4, "AUTO changes the Game");
    check(kinds >= 17, "AUTO does all kinds of things: " + std::to_string(kinds));
  }
  // ---- PAN: a layer stays where it was put; a take has its own place, and keeps it when it is kept
  {
    auto sides = [](const std::vector<float> &v) { double l = 0, r = 0; for (size_t i = 0; i + 1 < v.size(); i += 2) { l += double(v[i]) * v[i]; r += double(v[i + 1]) * v[i + 1]; } return std::pair<double, double>(std::sqrt(l * 2 / double(v.size())), std::sqrt(r * 2 / double(v.size()))); };
    Bench b; auto &s = b.s; s.now.layerPan = -1; ++s.revision; b.run(4); b.tap(PsRecord); b.run(80, true); b.tap(PsRecord); b.run(2); b.run(80);
    auto [l, r] = sides(b.loop); check(l > .25 && r < .002, "the first layer is left");
    s.now.layerPan = 1; ++s.revision; b.run(78); b.hz = 330; b.tap(PsOverdub); b.run(80, true); b.tap(PsOverdub); b.run(2); b.run(160);
    auto [l2, r2] = sides(b.loop); check(std::fabs(l2 - l) < .01 && r2 > .25, "the second right, the first where it was");
    s.now.layerPan = 0; ++s.revision; b.run(160); auto [l3, r3] = sides(b.loop); check(std::fabs(l3 - l2) < .005 && std::fabs(r3 - r2) < .005, "PAN turned: what is there stays");
    const auto whole = b.read(); check(whole && whole->audio.size() > 100, "read");
    // back to the first layer alone (left), put right, and kept
    plexusSend(s, PcScroll, -2); b.run(4); check(s.report.scrolling && s.report.takePan == 0, "a take in the past, in its own place");
    b.run(80); auto [a1, a2] = sides(b.loop); check(a1 > .2 && a2 < a1, "the old take is heard as it was");
    plexusSend(s, PcTakePan, 200); b.run(4); check(s.report.takePan == 1.f, "its PAN"); b.run(80); auto [c1, c2] = sides(b.loop); check(c2 > c1 * 1.8 && c1 + c2 > a1 * .5, "the take goes right, as a whole: " + std::to_string(c1) + " " + std::to_string(c2));
    plexusSend(s, PcTakePan, 256 | 0); b.run(4); check(s.report.takePan == 1.f, "AUTO does not move one that has a place");
    plexusSend(s, PcScroll, 10000); b.run(4); b.run(160); auto [n1, n2] = sides(b.loop); check(std::fabs(n1 - l2) < .01 && std::fabs(n2 - r2) < .01, "now is as it was");
    plexusSend(s, PcScroll, -2); b.run(4); check(s.report.takePan == 1.f, "back there: it is where it was put"); b.run(80); const auto heard = sides(b.loop);
    plexusSend(s, PcScrollApply); b.run(4); check(!s.report.scrolling, "kept"); b.run(160); auto [k1, k2] = sides(b.loop); check(std::fabs(k1 - heard.first) < .02 && std::fabs(k2 - heard.second) < .02, "in its place");
    const auto kept = b.read(); std::vector<float> f(kept->audio.begin(), kept->audio.end()); auto [f1, f2] = sides(f); check(std::fabs(f1 / f2 - k1 / k2) < .03, "and so it is stored");
    s.now.layerPan = -1; ++s.revision; b.run(4); b.tap(PsOverdub); b.run(160, true); b.tap(PsOverdub); b.run(2); b.run(160); auto [o1, o2] = sides(b.loop); check(o1 > .25 && std::fabs(o2 - k2) < .02, "a layer over it: not moved twice");
    const auto x = b.read(); b.run(600); const auto y = b.read(); check(difference(*x, *y) == 0, "and it stays, to the bit");
  }
  // ---- PAN keeps a stereo sound stereo: 220 on its left and 331 on its right, put anywhere
  for (float pan : {-1.f, -.5f, 0.f, .5f, 1.f}) {
    PlexusUnit u; PlexusState s; plexusBlank(s, 3); u.restart(); s.now.playing = true; s.now.layerPan = pan; plexusSend(s, PcPlay, 1);
    double t = 0; std::vector<float> got; auto run = [&](int n, bool in) { got.clear(); for (int k = 0; k < n; ++k) { float x[512], d[512], l[512]; for (int i = 0; i < 256; ++i, t += 1. / PlexusRate) { x[2 * i] = in ? .3f * float(std::sin(6.283185307 * 220 * t)) : 0; x[2 * i + 1] = in ? .3f * float(std::sin(6.283185307 * 331 * t)) : 0; } u.submit(s); u.run(x, d, l, 256, true); got.insert(got.end(), l, l + 512); } u.report(s); };
    run(4, false); plexusSend(s, PcPress, PsRecord); plexusSend(s, PcRelease, PsRecord); run(172, true); plexusSend(s, PcPress, PsRecord); plexusSend(s, PcRelease, PsRecord); run(2, false); run(172, false);
    auto amp = [&](int ch, double hz) { double a = 0, b = 0; const size_t n = got.size() / 2; for (size_t i = 0; i < n; ++i) { const double w = 6.283185307 * hz * double(i) / PlexusRate; a += got[2 * i + size_t(ch)] * std::cos(w); b += got[2 * i + size_t(ch)] * std::sin(w); } return std::sqrt(a * a + b * b) * 2 / double(n); };
    const double ll = amp(0, 220), lr = amp(0, 331), rl = amp(1, 220), rr = amp(1, 331);   // [side][what was left, right]
    const double wasLeft = ll / (ll + rl), wasRight = lr / (lr + rr);   // how far left each is now
    check(wasLeft > wasRight + .08, "left is still left of right, pan " + std::to_string(pan) + ": " + std::to_string(wasLeft) + " " + std::to_string(wasRight));
    check(pan == 0 ? lr < .004 && rl < .004 : (pan < 0) == (ll + lr > rl + rr), "and the image has moved, pan " + std::to_string(pan) + ": " + std::to_string(ll) + " " + std::to_string(lr) + " " + std::to_string(rl) + " " + std::to_string(rr)); check(ll + rl > .15 && lr + rr > .15, "nothing of it is lost");
  }
  // ---- RESAMPLE: what is recorded has layers of the loop in it, each by itself and not the mix
  {
    auto tone = [](const std::vector<float> &v, double hz) { double a = 0, b = 0; for (size_t i = 0; i + 1 < v.size(); i += 2) { const double w = 6.283185307 * hz * double(i / 2) / PlexusRate, x = v[i] + v[i + 1]; a += x * std::cos(w); b += x * std::sin(w); } return std::sqrt(a * a + b * b) * 2 / double(v.size()); };
    Bench b; auto &s = b.s; b.amp = .25f; b.hz = 220; b.tap(PsRecord); b.run(344, true); b.tap(PsRecord); b.run(2);
    b.hz = 317; b.tap(PsOverdub); b.run(344, true); b.tap(PsOverdub); b.run(2); check(s.report.layers >= 2, "two layers there"); const int had = s.report.layers;
    const auto before = b.read(); b.tap(PsOverdub); b.run(344); b.tap(PsOverdub); b.run(4);
    check(difference(*before, *b.read()) == 0 && s.report.feeding == 0, "off: an OVERDUB of nothing changes nothing");
    s.now.resample = true; ++s.moves; int one = 0, two = 0, lots = 0, moved = 0;
    for (int k = 0; k < 24; ++k) {
      const auto was = b.read(); b.tap(PsOverdub); b.run(4); lots += s.report.feeding > 1; check(s.report.feeding > 0, "layers come in"); b.run(344); b.tap(PsOverdub); b.run(4); const auto is = b.read();
      check(is->audio.size() == was->audio.size(), "the loop is as long");
      std::vector<float> d(is->audio.size()); for (size_t i = 0; i < d.size(); ++i) d[i] = float(int(is->audio[i]) - int(was->audio[i])) / 32768;   // what came in
      double e = 0; for (float v : d) e += double(v) * v; moved += std::sqrt(e / double(d.size())) > .02;
      const double first = tone(d, 110) + tone(d, 220) + tone(d, 440), second = tone(d, 158.5) + tone(d, 317) + tone(d, 634);
      one += first > 12 * second || second > 12 * first; two += first < 6 * second && second < 6 * first;
      plexusSend(s, PcUndo); b.run(4); check(s.report.layers == had, "undone, it is no source either: " + std::to_string(s.report.layers));
    }
    check(moved >= 20 && one >= 4 && two >= 2 && lots >= 4, "one layer, or several: " + std::to_string(moved) + " " + std::to_string(one) + " " + std::to_string(two) + " " + std::to_string(lots));
    b.run(300); check(s.report.feeding == 0, "nothing comes in while nothing is recorded");
    // a new loop out of the old one's layers, with nobody playing
    b.tap(PsRecord); b.run(200); b.tap(PsRecord); b.run(2); b.run(200); check(b.loud() > .01, "RECORD makes a loop of them"); check(s.report.layers >= 1, "a source again");
    plexusSend(s, PcReset); b.run(4); check(s.report.layers == 0, "RESET: none"); b.tap(PsRecord); b.run(20, true); b.tap(PsRecord); b.run(4); check(s.report.length > 0, "and RECORD begins as ever");
    // AUTO goes on with them when the player stops, and it does not run away
    Bench c; auto &t = c.s; t.now.resample = true; t.now.autoPace = .7f; plexusAutoSet(t, true, 77); const double dt = 256.0 / PlexusRate; int layers = 0, last = -1; float peak = 0; double loud = 0; int n = 0;
    for (int k = 0; k < int(150 / dt); ++k) {
      const bool plays = k * dt < 12; c.amp = .35f * float(1 - std::fmod(k * dt, .5) * 1.6); c.hz = 110 * float(1 + (k / 86) % 5); c.run(1, plays); plexusAutoTick(t, dt);
      for (float v : c.loop) peak = std::max(peak, std::fabs(v)); loud += c.loud(); ++n;
      if (t.self.move != last) { last = t.self.move; layers += k * dt > 20 && (last == MvLayer || last == MvHalf || last == MvStack || last == MvSwell || last == MvInsert || last == MvReplace); }
    }
    check(layers >= 4, "AUTO layers its own material: " + std::to_string(layers)); check(peak < 1.f && loud / n > .01, "and stays in bounds: " + std::to_string(peak));
  }
  // ---- AUTO records only where there is a signal: no loop of silence, of hum or of a knock, and no holes in the loop
  {
    const double dt = 256.0 / PlexusRate;
    struct Player {   // notes at a level, over a hum
      Bench b; uint32_t r = 7; double t = 0;
      void step(double level, double hum, double hz = 220) {
        auto &s = b.s; float x[512], d[512], l[512];
        for (int i = 0; i < 256; ++i) { r ^= r << 13; r ^= r >> 17; r ^= r << 5; const double at = t + double(i) / PlexusRate, beat = std::fmod(at, .4); x[2 * i] = x[2 * i + 1] = float(level * std::exp(-beat * 2.5) * std::sin(6.283185307 * hz * at) + hum * (double(r >> 8) / 8388608 - 1)); }
        t += 256.0 / PlexusRate; b.u.submit(s); b.u.run(x, d, l, 256, true); b.loop.assign(l, l + 512); b.u.report(s); plexusAutoTick(s, 256.0 / PlexusRate);
      }
    };
    for (double hum : {0., .002, .011}) {
      Player p; auto &s = p.b.s; plexusAutoSet(s, true, 11);
      for (int k = 0; k < int(40 / dt); ++k) { p.step(0, hum); check(s.report.recorded == 0 && s.report.length == 0, "no signal: nothing is recorded, hum " + std::to_string(hum)); }
      check(std::string(plexusAutoWord(s)) == "NO SIGNAL", "and it says so");
      for (int k = 0; k < int(25 / dt); ++k) p.step(.3, hum);
      check(s.report.length > 0, "then someone plays: a loop, hum " + std::to_string(hum));
    }
    { Player p; auto &s = p.b.s; plexusAutoSet(s, true, 12); for (int k = 0; k < int(20 / dt); ++k) p.step(k > 400 && k < 404 ? .5 : 0, 0); check(s.report.length == 0 && s.report.recorded == 0, "a knock is no loop"); }
    // the player stops at any moment: the loop has no holes afterwards, and no silent stretch is put in
    int moved = 0, played = 0;
    for (uint32_t seed = 1; seed <= 6; ++seed) {
      Player p; auto &s = p.b.s; s.now.autoPace = .75f; plexusAutoSet(s, true, seed * 977); uint32_t r = seed * 33331; auto rnd = [&] { r ^= r << 13; r ^= r >> 17; r ^= r << 5; return int(r >> 8); };
      double left = 8, quiet = 0; bool on = true; int last = -1; double longest = 0;
      for (int k = 0; k < int(150 / dt); ++k) {
        if ((left -= dt) <= 0) { on = !on; left = on ? .6 + rnd() % 500 / 100. : 1 + rnd() % 600 / 100.; }
        p.step(on ? .3 : 0, .001); quiet = on ? 0 : quiet + dt;
        const int f = s.report.func; const bool hole = s.report.length > 0 && s.report.mode == PmFunction && (f == PfInsert || f == PfReplace || f == PfSubstitute || f == PfRecord);
        if (s.self.move != last) { last = s.self.move; moved += quiet > 2 && last != MvRest; played += last == MvInsert || last == MvReplace; }
        if (hole) longest = std::max(longest, quiet);
      }
      check(longest < 1.3, "it does not go on recording a pause: " + std::to_string(longest));
      plexusAutoSet(s, false); p.b.run(700); s.now.knob[PkDryLoop] = .5f; const auto is = p.b.read(); check(is && is->frames() > 0, "a loop");
      double gap = 0, worst = 0; for (int64_t i = 0; i < is->frames(); i += 64) { const bool still = std::abs(is->audio[size_t(i) * 2]) < 160 && std::abs(is->audio[size_t(i) * 2 + 1]) < 160; gap = still ? gap + 64. / PlexusRate : 0; worst = std::max(worst, gap); }
      check(worst < 1.6, "no hole in the loop: " + std::to_string(worst) + " s, seed " + std::to_string(seed));
    }
    check(moved > 20 && played > 8, "and it goes on playing with the loop in the pauses: " + std::to_string(moved) + " " + std::to_string(played));
  }
  // ---- X held in AUTO: the move is dropped at once, whatever it is, and another comes
  {
    Bench b; auto &s = b.s; const double dt = 256.0 / PlexusRate; uint32_t r = 5; auto rnd = [&] { r ^= r << 13; r ^= r >> 17; r ^= r << 5; return int(r >> 8); };
    auto step = [&] { b.run(1, rnd() % 500 > 100); plexusAutoTick(s, dt); };
    s.now.autoPace = .5f; plexusAutoSet(s, true, 99); for (int k = 0; k < int(30 / dt); ++k) step();
    std::array<int, PlexusMoves> during{}; std::set<int> after; int tries = 0, cut = 0;
    for (int k = 0; k < 220; ++k) {
      for (int q = rnd() % int(6 / dt); q > 0; --q) step();
      if (s.report.length <= 0 || s.self.move == MvRest) continue;
      const int was = s.self.move; ++during[size_t(was)]; ++tries; const auto len = s.report.length; const bool recording = s.report.recorded > 0; const auto undo = s.report.undo;
      plexusAutoShake(s); b.run(2, true);
      check(s.report.recorded == 0 && !s.report.overdub && !s.report.scrolling && s.report.mode != PmFunction && s.report.mode != PmPaused, std::string("dropped at once: ") + plexusMoveName(was));
      check(s.report.length == len, "the loop is still there"); if (recording) { ++cut; check(s.report.undo == undo - 1, "what was being recorded is not kept"); }
      check(s.now.knob[PkDecay] == 1.f && s.now.game.p.exp == PeOff, "nothing is left turned");
      double wait = 0; while (s.self.move == MvRest && wait < 3) { step(); wait += dt; }
      check(wait < .5 && s.self.move != was, std::string("something else, soon, after ") + plexusMoveName(was)); after.insert(s.self.move);
    }
    int kinds = 0; for (int n : during) kinds += n > 0; check(tries > 60 && cut > 8 && kinds >= 9 && after.size() >= 10, "X in many moves: " + std::to_string(tries) + " " + std::to_string(cut) + " " + std::to_string(kinds) + " " + std::to_string(after.size()));
    // the player's own OVERDUB goes on
    for (int k = 0; k < 40 && s.report.hand != PfOverdub; ++k) { plexusAutoHands(s, PfOverdub); plexusSend(s, PcHand, PfOverdub); for (int q = 0; q < 4; ++q) step(); }
    plexusAutoShake(s); for (int q = 0; q < 20; ++q) step(); check(s.report.hand == PfOverdub && s.report.overdub, "the player's OVERDUB is the player's");
  }
  // ---- the player's hands in AUTO: every switch, at any moment of any move, in any Game AUTO has loaded
  {
    Bench b; auto &s = b.s; uint32_t r = 99; auto rnd = [&] { r ^= r << 13; r ^= r >> 17; r ^= r << 5; return int(r >> 8); };
    std::array<int, PlexusMoves> during{}; double worst[PlexusFuncs] = {};
    const double dt = 256.0 / PlexusRate;
    auto run = [&](double secs, auto until) { for (double t = 0; t < secs; t += dt) { if (until()) return t; b.run(1, rnd() % 500 > 100); plexusAutoTick(s, dt); } return until() ? secs : -1.; };
    auto never = [] { return false; };
    s.now.autoPace = .8f; plexusAutoSet(s, true, 4242); run(30, never); check(s.report.length > 0, "AUTO has a loop");
    for (int k = 0; k < 260; ++k) {
      run(.3 + rnd() % 300 / 100., never);
      if (s.report.hand != PfNone || s.report.length <= 0) { check(s.report.hand == PfNone, "nothing is the player's that the player has not begun"); continue; }
      ++during[s.self.move];
      const int f = std::array<int, 6>{PfOverdub, PfOverdub, PfReplace, PfInsert, PfMultiply, PfRecord}[size_t(k % 13 == 12 ? 5 : k % 5)];
      const double bar = double(s.report.bar) / PlexusRate; const int undo = s.report.undo;
      plexusAutoHands(s, f); plexusSend(s, PcHand, f);
      const bool wasRecord = f == PfRecord && s.report.func == PfRecord;
      if (wasRecord) { run(1, never); continue; }
      const double in = run(bar * 2 + 2, [&] { return f == PfOverdub ? s.report.overdub && s.report.hand == f : s.report.func == f && s.report.hand == f; });
      check(in >= 0, std::string("in: ") + plexusFuncName(f) + " during " + plexusMoveName(s.self.move)); worst[f] = std::max(worst[f], in);
      if (f == PfOverdub) check(in < .05, "OVERDUB is in at once");
      for (int q = 0; q < int((.5 + rnd() % 400 / 100.) / dt); ++q) { b.run(1, true); plexusAutoTick(s, dt); check(s.report.hand == f, std::string("AUTO does not end the player's ") + plexusFuncName(f)); }
      (void)undo; plexusSend(s, PcHand, f);
      const double out = run(double(std::max(s.report.bar, int64_t(1))) / PlexusRate * 2 + 2, [&] { return s.report.hand == PfNone && s.report.func != f; });
      check(out >= 0, std::string("out: ") + plexusFuncName(f)); if (f == PfOverdub) check(out < .05, "and out at once");
      if (s.report.length > 40ll * PlexusRate) { plexusSend(s, PcReset); run(25, never); }
    }
    int kinds = 0; for (int n : during) kinds += n > 0; check(kinds >= 9, "pressed during many of its moves: " + std::to_string(kinds));
    // in over AUTO's own OVERDUB: in, not out; and what was added is not undone by AUTO
    Bench c; auto &t = c.s; c.tap(PsRecord); c.run(60, true); c.tap(PsRecord); c.run(2); t.now.autoOn = true; plexusSend(t, PcAct, PfOverdub); c.run(4, true); check(t.report.overdub && t.report.hand == PfNone, "AUTO overdubs");
    plexusSend(t, PcHand, PfOverdub); c.run(2, true); check(t.report.overdub && t.report.hand == PfOverdub, "B: in"); plexusSend(t, PcStop, PfOverdub); c.run(2, true); check(t.report.overdub, "AUTO cannot end it");
    plexusSend(t, PcHand, PfOverdub); c.run(2); check(!t.report.overdub, "B: out");
    // no loop: B records, B again goes on over it, B ends
    Bench d; auto &u = d.s; u.now.autoOn = true; plexusSend(u, PcHand, PfOverdub); d.run(60, true); check(u.report.recorded > 0 && u.report.hand == PfRecord, "B with no loop records"); plexusSend(u, PcHand, PfOverdub); d.run(2, true); check(u.report.length == 60 * 256 && u.report.hand == PfOverdub, "B: and over it"); plexusSend(u, PcHand, PfOverdub); d.run(2); check(u.report.hand == PfNone, "B: out");
  }
  // the pads in AUTO do what the panel says, in a Game that has ReadFX on all of them
  {
    Editor e = opened(); auto &g = *e.plexus; plexusTakeGame(g, 10); g.now.playing = true; g.report.length = 88200; g.now.autoOn = true; g.commands.clear();
    { const auto was = g.now.game.name; g.spot = SpGame; e.action(Action::RandomizeColumn); check(g.commands.back().kind == PcShake && g.now.gameNumber == 10 && g.self.shaken, "X held in AUTO"); (void)was; }
    const std::pair<Action, int> pads[] = {{Action::PerfBDown, PfOverdub}, {Action::PerfYDown, PfMultiply}};
    for (auto [a, f] : pads) { g.commands.clear(); e.action(a); check(g.commands.back().kind == PcHand && g.commands.back().a == f, std::string("the pad is ") + plexusFuncName(f)); e.action(Action(int(a) + 1)); }
    g.commands.clear(); e.action(Action::PerfADown); e.action(Action::PerfAUp); check(g.commands.back().kind == PcHand && g.commands.back().a == (PfRecord | 64), "A tapped: RECORD");
    g.commands.clear(); e.action(Action::Shift2Down); e.action(Action::PerfYDown); check(g.commands.back().a == PfMutrig, "MUTRIG"); e.action(Action::PerfYUp); check(g.commands.back().a == (PfMutrig | 32), "while it is held"); e.action(Action::Shift2Up);
    e.action(Action::ShiftDown); e.action(Action::PerfYDown); check(g.commands.back().kind == PcFx && g.commands.back().a & 256 && g.handFx >= 0, "READ FX"); e.action(Action::PerfYUp); check(g.commands.back().kind == PcFx && !(g.commands.back().a & 256) && g.handFx < 0, "while it is held"); e.action(Action::ShiftUp);
    g.now.autoOn = false; g.report.hand = PfNone; g.commands.clear(); e.action(Action::PerfBDown); check(g.commands.back().kind == PcPress, "AUTO off: the Game's own"); e.action(Action::PerfBUp);
    g.report.hand = PfOverdub; g.report.byHand = true; e.action(Action::PerfBDown); check(g.commands.back().kind == PcHand, "but what was begun so ends so"); e.action(Action::PerfBUp);
  }
  // ---- AUTO in a host's time (PARLIAMENT): its loop is whole bars, begun on one
  for (uint32_t seed = 1; seed <= 3; ++seed) {
    PlexusUnit u; PlexusState s; plexusBlank(s, seed); u.restart(); s.now.playing = true; plexusSend(s, PcPlay, 1); plexusAutoSet(s, true, seed * 77);
    const int64_t bar = 88200; bool got = false; double ph = 0;
    for (int k = 0; k < 9000 && !got; ++k) {
      float x[512], d[512], l[512]; const bool on = k > 100 && (k / 60) % 8 < 6;
      for (int i = 0; i < 256; ++i) { ph += .03; x[2 * i] = x[2 * i + 1] = on ? float(.3 * std::sin(ph) * (1 - ((k % 60) * 256 + i) / 15360.0)) : 0.f; }
      u.submit(s); u.engine().hostClock(bar, int64_t(k) * 256 % bar, 2205); u.run(x, d, l, 256, false); u.report(s); plexusAutoTick(s, 256.0 / PlexusRate);
      if (s.report.length > 0) { got = true; check(s.report.length % bar == 0 && s.report.bar == bar, "whole bars of the host's: " + std::to_string(s.report.length)); }
    }
    check(got, "AUTO records on a host's bars");
  }
  // ---- AUTO's hands off when the player's are on; A tapped, A held, the switch on the panel
  {
    Editor e = opened(); auto &g = *e.plexus; g.commands.clear();
    e.action(Action::PerfADown); check(g.commands.size() == 1 && g.commands[0].kind == PcMark, "A down: the moment is noted"); check(!e.plexusHold(10) && !e.plexusHold(10.3), "not long yet");
    e.action(Action::PerfAUp); check(g.commands.back().kind == PcRelease && g.commands[g.commands.size() - 2].kind == PcPressLate && g.now.playing && !g.now.autoOn, "A tapped: RECORD, from that moment");
    g.commands.clear(); e.action(Action::PerfADown); e.plexusHold(20); check(e.plexusHold(20.7) && g.now.autoOn, "A held: AUTO"); e.action(Action::PerfAUp);
    for (auto &c : g.commands) check(c.kind != PcPressLate && c.kind != PcPress, "and RECORD is not pressed");
    g.report.recorded = 100; g.report.func = PfRecord; g.commands.clear(); e.action(Action::PerfADown); check(g.commands.back().kind == PcHand, "what ends, ends at once"); e.action(Action::PerfAUp); g.report.recorded = 0; g.report.func = PfNone;
    g.self.move = MvFx; g.self.func = PfMultiply; g.commands.clear(); e.action(Action::PerfBDown); check(g.self.move == MvRest && g.commands.back().kind == PcHand && g.commands.front().kind == PcStop, "a switch pressed: AUTO lets go and waits"); e.action(Action::PerfBUp);
    plexusSend(g, PcPlay, 1); g.store.clear(); check(plexusStore(g, 3, nullptr), "stored");
    e.action(Action::PerfADown); e.plexusHold(30); e.plexusHold(30.7); e.action(Action::PerfAUp); check(!g.now.autoOn, "held again: off");
    check(plexusRecall(g, 3) && g.now.autoOn, "a snapshot has AUTO in it");
    g.spot = SpResample; e.action(Action::Enter); e.action(Action::Right); check(g.now.resample, "RESAMPLE on"); e.action(Action::Enter); g.spot = SpLayerPan; e.action(Action::Enter); e.action(Action::Right); e.action(Action::Right); check(std::fabs(g.now.layerPan - .1f) < 1e-5f && g.self.panSet, "PAN turned by hand"); e.action(Action::Enter); g.spot = SpAuto; e.action(Action::Enter); check(g.grab, "ENTER takes hold of the switch"); e.action(Action::Left); check(!g.now.autoOn, "LEFT: off"); e.action(Action::Right); check(g.now.autoOn, "RIGHT: on"); e.action(Action::Enter); check(!g.grab, "let go");
    const std::string root = "/tmp/amalthea-plexus-auto-" + std::to_string(getpid()); g.now.autoPace = .8f; std::string why; check(savePlexus(g, root, 0, why), why); PlexusState back; check(loadPlexus(back, root, 0, why) && back.now.autoOn && std::fabs(back.now.autoPace - .8f) < 1e-5f && std::fabs(back.now.layerPan - .1f) < 1e-5f && back.now.resample && !back.now.playing, "a session too"); std::filesystem::remove_all(root);
  }
  // ---- 300 seconds: a loop that long, its takes behind it, and the memory gone round
  {
    const double per = PlexusRate / 256.0;
    auto heard = [](const std::vector<float> &l, double hz) { double a = 0, b = 0; const size_t n = l.size() / 2; for (size_t i = 0; i < n; ++i) { const double p = 6.283185307 * hz * double(i) / PlexusRate; a += l[2 * i] * std::cos(p); b += l[2 * i] * std::sin(p); } return 2 * std::sqrt(a * a + b * b) / double(n); };
    Bench b; b.amp = .2f;
    auto seconds = [&](double n, bool in) { float x[512], d[512], l[512]; const int blocks = int(n * per);
      for (int k = 0; k < blocks; ++k) { b.u.submit(b.s); for (int i = 0; i < 256; ++i) { x[2 * i] = x[2 * i + 1] = in ? b.amp * float(std::sin(b.t)) : 0.f; b.t += 6.283185307 * b.hz / PlexusRate; } b.u.run(x, d, l, 256, true); }
      b.u.report(b.s); };
    b.hz = 220; b.tap(PsRecord); seconds(200, true); check(b.s.report.recorded > 190ll * PlexusRate, "past the pedal's 43 seconds");
    seconds(105, true); check(b.s.report.recorded == 0 && b.s.report.length > 299ll * PlexusRate && b.s.report.length <= PlexusMaxFrames, "300 seconds, and no more");
    check(b.s.report.scrollMost == 0 && b.s.report.unwritten > 0, "one recording: nothing earlier, memory to spare");
    b.hz = 500; b.tap(PsOverdub); seconds(301, true); b.tap(PsOverdub); b.run(80);
    check(b.s.report.scrollMost == 1 && heard(b.loop, 500) > .15 && heard(b.loop, 220) > .15, "a layer over 300 seconds");
    plexusSend(b.s, PcScroll, -1); b.run(80); check(b.s.report.scroll == 1 && heard(b.loop, 500) < .03 && heard(b.loop, 220) > .15, "SCROLL: the 300 seconds before it");
    plexusSend(b.s, PcScroll, 10000); b.run(80);
    b.hz = 900; b.tap(PsOverdub); seconds(301, true); b.tap(PsOverdub); b.run(80);
    check(b.s.report.unwritten == 0 && b.s.report.scrollMost == 1, "the memory gone round: still the take before");
    check(heard(b.loop, 220) > .15 && heard(b.loop, 500) > .15 && heard(b.loop, 900) > .15, "and every layer there");
    // left alone, it stays as it is
    const auto was = b.read(); check(was && was->frames() == b.s.report.length, "read out whole");
    seconds(40, false); const auto is = b.read(); check(is && difference(*was, *is) == 0, "bit for bit the same later");
  }
  // ---- DECAY: a loop dying away reaches silence
  {
    Bench b; b.amp = .01f; b.tap(PsRecord); b.run(20, true); b.tap(PsRecord); b.run(4); b.s.now.knob[PkDecay] = .9f; ++b.s.decayMoves; ++b.s.revision; b.run(20 * 200);
    b.run(40); check(b.loud() < 1e-5, "DECAY ends in silence");
  }
  // ---- SCROLL: back through the loop's takes, each a layer less; kept, or back to now
  {
    auto tone = [](const std::vector<float> &l, double hz) { double a = 0, b = 0; const size_t n = l.size() / 2; for (size_t i = 0; i < n; ++i) { const double p = 6.283185307 * hz * double(i) / PlexusRate; a += l[2 * i] * std::cos(p); b += l[2 * i] * std::sin(p); } return 2 * std::sqrt(a * a + b * b) / double(n); };
    auto layered = [](Bench &b) {
      b.amp = .2f; b.hz = 220; b.tap(PsRecord); b.run(80, true); b.tap(PsRecord); b.run(80);
      check(b.s.report.scrollMost == 0, "one recording: nothing earlier");
      for (float hz : {500.f, 900.f}) { b.hz = hz; b.tap(PsOverdub); b.run(80, true); b.tap(PsOverdub); b.run(80); }
    };
    Bench b; layered(b);
    check(b.s.report.scrollMost == 2 && b.s.report.scroll == 0, "two overdubs: two takes back");
    check(tone(b.loop, 900) > .15, "both overdubs sound");
    plexusSend(b.s, PcScroll, -1); b.run(80); check(b.s.report.scroll == 1 && tone(b.loop, 900) < .03 && tone(b.loop, 500) > .15, "one back: without the last");
    plexusSend(b.s, PcScroll, -1); b.run(80); check(b.s.report.scroll == 2 && tone(b.loop, 500) < .03 && tone(b.loop, 220) > .15, "two back: the first recording");
    plexusSend(b.s, PcScroll, -1); b.run(80); check(b.s.report.scroll == 2, "no further");
    plexusSend(b.s, PcScroll, 10000); b.run(80); check(!b.s.report.scrolling && tone(b.loop, 900) > .15, "back to now, nothing lost");
    plexusSend(b.s, PcScroll, -1); b.run(80); plexusSend(b.s, PcScrollApply); b.run(80);
    check(!b.s.report.scrolling && tone(b.loop, 900) < .03 && tone(b.loop, 500) > .15, "kept: the take heard is the loop");
    // ENTER takes hold, LEFT goes back, ENTER keeps; L2 goes back to now
    Editor e = opened(); auto &g = *e.plexus; g.spot = SpScroll; g.commands.clear();
    e.action(Action::Enter); check(g.grab && g.commands.empty(), "ENTER takes hold of SCROLL");
    e.action(Action::Left); check(g.commands.size() == 1 && g.commands[0].kind == PcScroll && g.commands[0].a == -1, "LEFT: one take back");
    e.action(Action::Right); check(g.commands.size() == 2 && g.commands[1].a == 1, "RIGHT: one forward");
    g.report.scrolling = true; g.report.scroll = 1; g.report.scrollMost = 2; g.commands.clear();
    e.action(Action::Enter); check(!g.grab && g.commands.size() == 1 && g.commands[0].kind == PcScrollApply, "ENTER again keeps it");
    g.commands.clear(); e.action(Action::Enter); check(g.grab && g.commands.empty(), "scrolling but not held: ENTER only takes hold");
    e.action(Action::Back); check(!g.grab && g.commands.size() == 1 && g.commands[0].kind == PcScroll && g.commands[0].a > 1000, "L2: back to now");
  }
  // ---- home
  {
    Editor e;
    check(e.homeList().size() == HomeAppliances && e.homeList()[10] == 10, "PLEXUS: the eleventh appliance");
    check(parseAppliances("tracker\n!attic\n!parliament\n!plexus\n!universe\n!vault\n!orchestra\n!fireflies\n!seance\n") == 1u, "declined: hidden");
    check(parseAppliances("tracker\n") >> 10 & 1, "a file from before PLEXUS: it shows");
    check(fm1Firmware("Amalthea Audio") == UsbBrick, "another Brick, by its USB name");
  }
  // ---- the Games and the recipes
  for (int n = 1; n <= PlexusFactoryGames; ++n) { PlexusGame g = plexusFactory(n), c = g; plexusCheck(c); check(!g.name.empty(), "a Game has a name");
    for (int k = 0; k < PlexusSwitches; ++k) check(g.sw[size_t(k)].func == c.sw[size_t(k)].func && g.sw[size_t(k)].when == c.sw[size_t(k)].when && g.sw[size_t(k)].fx == c.sw[size_t(k)].fx, "Game " + std::to_string(n) + " is within its ranges"); }
  for (int r = 0; r < PlexusRecipes; ++r) for (uint32_t s = 1; s <= 20; ++s) {
    PlexusGame g; plexusDrawGame(g, r, s * 7919); plexusCheck(g);
    bool records = false; for (const auto &w : g.sw) records = records || w.func == PfRecord;
    check(records && g.recipe == r, std::string("a drawn Game records: ") + plexusRecipeName(r));
    plexusVaryGame(g, s); check(g.recipe == r, "a variation stays in its recipe");
  }
  for (int w = 1; w <= 100; ++w) for (int k = 0; k < 16; ++k) for (float x : {0.f, .5f, 1.f}) { const float v = plexusStepValue(plexusWave(w).step[size_t(k)], x); check(std::isfinite(v) && v >= 0, "an LFO's step"); }
  // ---- RECORD, OVERDUB, UNDO, MULTIPLY, RESET
  {
    Bench b;
    check(b.s.report.mode == PmReset && b.s.report.length == 0, "a blank looper is empty");
    b.tap(PsRecord); b.run(100, true); b.tap(PsRecord); b.run(120);
    check(b.s.report.length == 100 * 256, "the loop is as long as it was played: " + std::to_string(b.s.report.length));
    check(b.loud() > .03, "it plays back"); const auto first = b.read();
    check(first && first->frames() == b.s.report.length, "read out whole");
    b.hz = 330; b.tap(PsOverdub); b.run(100, true); b.tap(PsOverdub); b.run(8);
    const auto second = b.read();
    check(second && second->frames() == first->frames() && difference(*first, *second) > .1, "OVERDUB adds to it");
    plexusSend(b.s, PcUndo); b.run(110);
    const auto back = b.read();
    check(back && difference(*first, *back) < .01, "UNDO brings the loop before it back");
    const auto length = b.s.report.length;
    b.tap(PsMultiply); b.run(150); b.tap(PsMultiply); b.run(250);
    check(b.s.report.length > length, "MULTIPLY lengthens it");
    plexusSend(b.s, PcReset); b.run(8);
    check(b.s.report.length == 0 && !b.read(), "RESET empties it");
    b.run(20); check(b.loud() < .001, "and nothing plays");
  }
  // ---- a sample as the loop, a ReadFX on it, PLAY off
  {
    Bench b;
    auto l = std::make_shared<PlexusLoop>(); l->audio.resize(size_t(PlexusRate) * 2); l->bar = PlexusRate; l->id = plexusNewId();
    for (int i = 0; i < PlexusRate; ++i) l->audio[size_t(i) * 2] = l->audio[size_t(i) * 2 + 1] = int16_t(12000 * std::sin(6.2831853 * 110 * i / PlexusRate));
    plexusSend(b.s, PcLoop, 0, l); b.run(200);
    check(b.s.report.length == PlexusRate && b.loud() > .03, "a loaded sample is the loop");
    check(difference(*b.read(), *l) < .001, "as it was in the file");
    auto &fx = b.s.now.game.sw[PsReadFx]; fx.func = PfReadFx; fx.when = PwNow; fx.sustain = false; fx.fx = PlexusFx(); fx.fx.pitch = 12; ++b.s.revision;
    b.run(4); b.tap(PsReadFx); b.run(200);
    check(b.s.report.fxSwitch == PsReadFx && b.s.report.fxPhase >= 0, "READ FX sounds");
    b.tap(PsReadFx); b.run(50); check(b.s.report.fxSwitch < 0, "and lets go");
    plexusSend(b.s, PcPlay, 0); b.run(200); b.run(50); check(b.loud() < .001, "STOP: silence");
    // every ReadFX drawn, over it
    plexusSend(b.s, PcPlay, 1);
    for (uint32_t k = 1; k < 200; ++k) { plexusDrawFx(fx.fx, k * 977); ++b.s.revision; b.run(2); b.tap(PsReadFx); b.run(6, true); }
  }
  // ---- what is sent after a restart is not lost with what came before it
  {
    Bench b; b.tap(PsRecord); b.run(20, true); b.tap(PsRecord); b.run(5);
    b.u.restart(); PlexusState n; plexusBlank(n, 2); b.s = n; b.s.now.playing = true; plexusSend(b.s, PcPlay, 1); b.run(4);
    check(b.s.report.length == 0, "a new PLEXUS is empty");
    b.tap(PsRecord); b.run(20, true); b.tap(PsRecord); b.run(5); check(b.s.report.length == 20 * 256, "and plays");
  }
  // ---- snapshots and sessions hold the loop
  {
    Bench b; b.tap(PsRecord); b.run(80, true); b.tap(PsRecord); b.run(90);
    const auto loop = b.read();
    b.s.now.knob[PkDryLoop] = .7f; check(plexusStore(b.s, 5, loop), "a snapshot stored");
    plexusSend(b.s, PcReset); b.s.now.knob[PkDryLoop] = .5f; b.run(8);
    check(plexusRecall(b.s, 5) && b.s.now.knob[PkDryLoop] == .7f && b.s.now.playing, "recalled: the knobs and PLAY");
    b.run(200); check(b.s.report.length == loop->frames() && difference(*b.read(), *loop) < .001, "... and the loop");
    check(!plexusRecall(b.s, 6), "an empty one does nothing");
    const auto root = (std::filesystem::temp_directory_path() / ("plexus-test-" + std::to_string(getpid()))).string(); std::string why;
    b.s.user[3] = std::make_shared<PlexusGame>(plexusFactory(7)); b.s.now.input.mask = 5; b.s.now.loop = loop;
    check(savePlexus(b.s, root, 2, why), "session saved " + why); b.s.now.loop = nullptr;
    check(savePlexus(b.s, root, 2, why) && scanPlexus(root)[2] == 1, "and over itself");
    PlexusState r; check(loadPlexus(r, root, 2, why), "session loaded " + why);
    check(!r.now.playing && r.now.input.mask == 5 && r.user[3] && r.user[3]->name == plexusFactory(7).name && r.stored[5], "as it was, stopped");
    const auto &kept = std::as_const(r.snapshots)[5];
    check(kept.loop && difference(*kept.loop, *loop) < .001 && kept.loop->bar == loop->bar, "its snapshot's loop too");
    check(!loadPlexus(r, root, 3, why), "an empty slot"); std::filesystem::remove_all(root);
  }
  // ---- the editor: entry, the switches, the knobs, the gestures, the undo history
  {
    Editor e = opened();
    check(e.plexusMode && e.plexus && e.page == Page::PlexusPanel && !e.plexus->now.playing, "ENTER opens PLEXUS, stopped");
    check(e.recordSource() == int(StudioSource::Plexus), "SHIFT + A records PLEXUS");
    auto &g = *e.plexus; g.commands.clear();
    g.spot = SpRecord; e.action(Action::Enter); check(g.enterSwitch == PsRecord && g.now.playing && g.commands.back().kind == PcPress, "ENTER presses a switch and starts it");
    e.action(Action::EnterUp); check(g.enterSwitch < 0 && g.commands.back().kind == PcRelease, "let go");
    e.action(Action::PerfBDown); check(g.commands.back().kind == PcPress && g.commands.back().a == PsOverdub, "B: OVERDUB"); e.action(Action::PerfBUp);
    g.spot = SpDryLoop; e.action(Action::Enter); const float v = g.now.knob[PkDryLoop]; e.action(Action::Right); check(g.now.knob[PkDryLoop] > v, "a knob held turns"); e.action(Action::Enter);
    const int spot = g.spot; e.action(Action::Right); check(g.spot != spot, "let go, the cursor moves");
    undo(e); check(std::fabs(g.now.knob[PkDryLoop] - v) < 1e-4f, "undo: the knob as it was");
    for (int from = 0; from < PlexusSpots; ++from) {   // every control reached
      std::vector<bool> seen(PlexusSpots); std::vector<int> todo{from}; seen[size_t(from)] = true;
      while (!todo.empty()) { const int s = todo.back(); todo.pop_back(); for (int d = 0; d < 4; ++d) { const int to = plexusSpotMove(s, d == 0 ? 1 : d == 1 ? -1 : 0, d == 2 ? 1 : d == 3 ? -1 : 0); check(to >= 0 && to < PlexusSpots, "a control"); if (!seen[size_t(to)]) { seen[size_t(to)] = true; todo.push_back(to); } } }
      for (int k = 0; k < PlexusSpots; ++k) check(seen[size_t(k)], std::string("the cursor reaches ") + plexusSpotName(k));
    }
    const int recipe = g.now.game.recipe; e.action(Action::ShiftDown); e.action(Action::RandomizeColumn); e.action(Action::ShiftUp);
    check(g.now.game.recipe >= 0 && g.now.game.recipe != recipe, "SHIFT + X: a new Game of a recipe");
    const int drawn = g.now.game.recipe; e.action(Action::Shift2Down); e.action(Action::RandomizeColumn); e.action(Action::Shift2Up); check(g.now.game.recipe == drawn, "FUNC + X: a variation");
    check(g.now.gameNumber == 0 && g.now.game.name == plexusRecipeName(drawn), "a drawn Game has no number, and its recipe's name");
    { const int at = g.spot; g.spot = SpGame; e.action(Action::NextTrack); check(g.turnGame == 1, "GAME turned on from a drawn one: 1"); g.turnGame = 0; e.action(Action::PrevTrack); check(g.turnGame == PlexusGames, "and back: 99"); g.turnGame = 0; g.spot = at; }
    undo(e); undo(e); check(g.now.game.recipe == recipe, "undone");
    // GAME EDIT changed, and kept as a Game
    g.spot = SpGameEdit; e.action(Action::Enter); check(e.page == Page::PlexusGame, "GAME EDIT");
    g.gameCol = 2; e.action(Action::Enter); e.action(Action::Right); e.action(Action::Enter); e.action(Action::Home);
    check(g.saving, "left with a change: where to keep it"); const int n = g.saveNumber; e.action(Action::Enter);
    check(!g.saving && e.page == Page::PlexusPanel && g.user[size_t(n - PlexusFactoryGames - 1)] && g.now.gameNumber == n, "kept");
    e.action(Action::Patterns); check(e.page == Page::PlexusSnapshots, "SNAPSHOTS"); e.action(Action::SavePattern); check(g.store.size() == 1, "a snapshot asked for");
    e.action(Action::Session); check(e.page == Page::PlexusSessions, "SESSIONS"); e.action(Action::Up);
    const auto born = g.born; e.action(Action::Enter); check(e.plexus && e.plexus->born != born && !e.plexus->now.playing, "+: a blank session");
    e.leaveAppliance(); check(!e.plexus && !e.plexusMode, "leaving forgets it");
  }
  // ---- a seat in PARLIAMENT: it hears the others, not itself
  {
    Editor e; e.entropy = 99; e.openParliament(); auto &p = *e.parliament; int seat = -1;
    for (int k = 0; k < ParliamentSeats; ++k) if (p.seat[size_t(k)].kind == PkEmpty) { seat = k; break; }
    if (seat >= 0) {
      check(parliamentAddSeat(e, seat, PkPlexus, 5), "a PLEXUS seated");
      const auto &a = *p.plexus[size_t(p.seat[size_t(seat)].index)];
      check(!(a.now.input.mask >> seat & 1) && (a.now.input.mask & 0xff) == (0xff & ~(1 << seat)), "it hears every other seat");
      parliamentStoreSnapshot(e, 0); check(!a.store.empty(), "PARLIAMENT's snapshot asks for its loop");
    }
  }
  // ---- every page draws
  {
    Editor e = opened(7); auto &g = *e.plexus; Canvas c(1024, 768); AudioStats stats; const char *dir = getenv("PLEXUS_SCREENSHOTS");
    auto shot = [&](const std::string &name) { drawUI(c, e, stats); if (dir) writePPM(c, std::string(dir) + "/plexus-" + name + ".ppm"); };
    g.report.length = 8 * PlexusRate; g.report.bar = 2 * PlexusRate; g.report.phase = 3 * PlexusRate; g.report.mode = PmOverdub; g.report.cycles = 12;
    g.report.led = {1, 1, 1, 3, 1}; for (size_t k = 0; k < g.report.picture.size(); ++k) g.report.picture[k] = uint8_t(40 + 200 * std::fabs(std::sin(double(k) * .13)));
    e.notice.clear();
    for (int s = 0; s < PlexusSpots; ++s) { g.spot = s; shot("panel-" + std::to_string(s)); }
    g.spot = SpReplace; g.now.playing = true; plexusDrawGame(g.now.game, 28, 5); shot("drawn"); e.notice = "DECAY"; e.noticeDetail = "80%"; e.noticeDetailSerial = e.noticeSerial; shot("popup"); e.notice.clear(); g.now.game = plexusFactory(1); g.now.playing = false;
    { const auto was = g.report; const int at = g.spot; g.spot = SpScroll; g.grab = true; g.report.scrolling = true; g.report.mode = PmScroll; g.report.scroll = 2; g.report.scrollMost = 5; shot("scroll"); g.report.scrolling = false; g.report.scroll = g.report.scrollMost = 0; shot("scroll-none"); g.report = was; g.spot = at; g.grab = false; }
    { const auto was = g.report; const auto name = g.now.game.name; const int at = g.now.gameNumber; g.report.length = PlexusMaxFrames; g.now.gameNumber = 0; g.now.game.name = "STUTTER ON THE GRID"; shot("drawn"); g.report = was; g.now.game.name = name; g.now.gameNumber = at; }
    { const auto was = g.report; g.report.length = 0; shot("no-loop"); g.report = was; }
    { const auto was = g.report; const int at = g.spot; g.now.autoOn = true; g.self.move = MvStretch; g.now.playing = true; g.spot = SpAuto; shot("auto"); g.spot = SpResample; g.now.resample = true; g.report.layers = 5; g.report.feeding = 2; shot("resample"); g.spot = SpLayerPan; g.now.layerPan = -.6f; plexusTakeGame(g, 10); shot("pan"); g.report.scrolling = true; g.report.scroll = 3; g.report.takePan = .4f; g.grab = true; shot("take-pan"); g.grab = false; g.report.scrolling = false; g.report.scroll = 0; g.now.layerPan = 0; plexusTakeGame(g, 1); g.spot = SpAuto; g.report.hand = PfOverdub; shot("auto-you"); g.report.hand = PfNone; g.grab = true; g.now.autoOn = false; shot("auto-held"); g.grab = false; g.report = was; g.spot = at; }
    g.turnGame = 42; shot("game-turn"); g.turnGame = 0;
    e.page = Page::PlexusGame; shot("game"); g.gameParams = true; shot("params"); g.saving = true; shot("save"); g.saving = false;
    e.page = Page::PlexusFx; g.now.game.sw[size_t(g.editSwitch)].fx.wave = 12; shot("fx");
    plexusStore(g, 3, nullptr); e.page = Page::PlexusSnapshots; shot("snapshots"); e.page = Page::PlexusSessions; shot("sessions");
    e.page = Page::PlexusSettings; for (int t = 0; t < PlexusSettingsTabs; ++t) { g.settingsTab = t; shot("settings-" + std::to_string(t)); }
    g.settingsTab = PstInput; g.inputTracks = 8; g.inputName = "LILLIPUT"; g.inputStereo = false; shot("input");
    e.page = Page::Appliances; e.plexusMode = false; e.applianceItem = 10; shot("home");
  }
  puts("plexus: ok");
}
