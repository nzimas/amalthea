// SPDX-License-Identifier: GPL-3.0-or-later
// ARSONIST: the generators (deterministic, in the genre's bounds), the session files, the editor's gestures, and the
// band's audio (it plays with the packs, and stays quiet, without crashing, without them).
#include "arsonist.hpp"
#include "arsonist_gen.hpp"
#include "arsonist_synth.hpp"
#include "arsonist_rig.hpp"
#include "granola_synth.h"
#include "arsonist_dsp.hpp"
#include "core.hpp"
#include "ui.hpp"
#include <cmath>
#include <unistd.h>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <set>
#include <string>
#include <vector>
using namespace amalthea;

static void check(bool b, const std::string &m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m.c_str()); exit(1); } }

static bool sameSong(const ArsonistState &a, const ArsonistState &b) {
  if (a.style != b.style || a.tuning != b.tuning || a.any != b.any) return false;
  for (int k = 0; k < ArsonistTracks; ++k) if (!(a.track[size_t(k)] == b.track[size_t(k)])) return false;
  for (int k = 0; k < ArsonistRiffs; ++k) {
    const ArsRiff &x = a.riff[size_t(k)], &y = b.riff[size_t(k)];
    if (x.drawn != y.drawn) return false;
    if (!x.drawn) continue;
    if (x.bars != y.bars || x.beats != y.beats || x.unit != y.unit || x.style != y.style || x.tempo != y.tempo || x.root != y.root || x.scale != y.scale || x.chords.size() != y.chords.size()) return false;
    for (int t = 0; t < ArsonistTracks; ++t) if (!(x.part[size_t(t)] == y.part[size_t(t)])) return false;
  }
  for (int k = 0; k < ArsonistArrangement; ++k)
    if (a.song[size_t(k)].riff != b.song[size_t(k)].riff || a.song[size_t(k)].repeats != b.song[size_t(k)].repeats || a.song[size_t(k)].transition != b.song[size_t(k)].transition) return false;
  return true;
}

int main() {
  // ---- the generators: a seed is a song, the same every time; another seed, another song
  for (int style = 0; style < ArsonistStyles; ++style) {
    ArsonistState a, b, c;a.style = b.style = c.style = style;
    arsDrawSong(a, 1234 + uint32_t(style));arsDrawSong(b, 1234 + uint32_t(style));arsDrawSong(c, 98765 + uint32_t(style));
    const std::string name = arsonistStyleName(style);
    check(sameSong(a, b), name + ": the same seed draws the same song");
    check(!sameSong(a, c), name + ": another seed, another song");
    const int n = a.sections();
    std::set<int> riffs;for (int k = 0; k < n; ++k) riffs.insert(a.song[size_t(k)].riff);
    check(riffs.size() >= 2 && riffs.size() <= 7, name + ": a song of 2 to 7 riffs");
    for (int k = 1; k < n; ++k) check(a.song[size_t(k)].riff != a.song[size_t(k - 1)].riff, name + ": no riff follows itself");
    for (uint32_t sd = 1; sd < 200; ++sd) {
      ArsonistState x = a;arsDrawArrangement(x, sd);
      for (int k = 1; k < x.sections(); ++k) check(x.song[size_t(k)].riff != x.song[size_t(k - 1)].riff, name + ": a new arrangement never repeats a riff back to back");
    }
    for (int r : riffs) {
      const ArsRiff &rf = a.riff[size_t(r)];
      check(rf.drawn && rf.tempo >= 40 && rf.tempo <= 300, name + ": a drawn riff in tempo");
      int guitars = 0;
      for (int t = 0; t < ArsonistTracks; ++t) {
        const ArsPart &p = rf.part[size_t(t)];
        for (size_t i = 0; i < p.notes.size(); ++i) {
          const ArsNote &x = p.notes[i];
          if (!(x.start >= 0 && x.start < rf.steps() + .01f && x.length > 0)) printf("  track %d kind %s feel %s: note at %.2f len %.2f of %d steps\n", t, arsonistPartName(p.kind), arsonistFeelName(rf.feel), x.start, x.length, rf.steps());
          check(x.start >= 0 && x.start < rf.steps() + .01f && x.length > 0, name + ": notes inside the riff");
          if (i) check(p.notes[i - 1].start <= x.start, name + ": notes in order");
          const int e = a.track[size_t(t)].engine;
          if ((e == AeRhythm || e == AeLead) && x.string >= 0) {
            check(x.fret >= 0 && x.fret <= ArsFrets, name + ": frets on the neck");
            check(x.note == ArsGuitarOpen[x.string] + x.fret, name + ": a guitar note is its string and fret");
          }
        }
        if (a.track[size_t(t)].engine == AeRhythm && !p.notes.empty()) ++guitars;
      }
      check(guitars > 0 || rf.part[0].kind == ApTacet, name + ": the rhythm guitar plays");
    }
    // the riff's guitar notes stay in its key (chromatic passing notes of the dissonant styles aside)
    int in = 0, all = 0;
    for (int r : riffs) {
      const ArsRiff &rf = a.riff[size_t(r)];
      for (const auto &x : rf.part[0].notes) { ++all; in += arsInScale(rf.root, rf.scale, x.note); }
    }
    check(all == 0 || in * 100 >= all * 60, name + ": the guitar stays mostly in the key");
  }
  // a part, a variation and a sound drawn again are each deterministic, and change something
  {
    ArsonistState a;arsDrawSong(a, 777);
    const int r = a.song[0].riff;
    ArsonistState b = a, c = a;
    arsDrawPart(b, r, 0, 5);arsDrawPart(c, r, 0, 5);
    check(b.riff[size_t(r)].part[0] == c.riff[size_t(r)].part[0], "a part drawn from a seed: the same each time");
    ArsonistState v = a;arsVaryPart(v, r, 0, 11);
    check(!(v.riff[size_t(r)].part[0] == a.riff[size_t(r)].part[0]) || a.riff[size_t(r)].part[0].notes.empty(), "a variation changes the part");
    ArsonistState s = a;arsDrawSound(s, 0, 99);
    check(!(s.track[0] == a.track[0]), "a new sound changes the track");
    ArsonistState e = a;arsSetEngine(e, 4, AeLead, 3);
    check(e.track[4].engine == AeLead, "any engine on any track");
  }
  // a blank session: a song ready to play
  {
    ArsonistState a;arsBlank(a, 42);
    check(a.sections() == 1 && a.riff[size_t(a.song[0].riff)].feel == AfIntro, "a blank session: one part, an INTRO");
    const ArsRiff &in = a.riff[size_t(a.song[0].riff)];
    check(in.tempo >= 60 && in.tempo <= 120, "an intro's tempo proposed slow");
    for (int t = 0; t < ArsonistTracks; ++t) {
      const int e = a.track[size_t(t)].engine;
      if (!arsDrumEngine(e) && e != AeBass) check(in.lineup >> t & 1, "an intro: the guitars and synths play");
    }
    check(in.lineup == arsDefaultLineup(a, AfIntro, in.seed), "an intro's lineup: its own");
    // intros: the drums now and then in, and many grooves, guitar parts and picking patterns
    {
      int drumsIn = 0, n = 0;std::set<std::string> grooves;std::set<int> guitars;
      for (uint32_t sd = 1; sd <= 60; ++sd) {
        ArsonistState b;arsBlank(b, sd * 17);const ArsRiff &x = b.riff[size_t(b.song[0].riff)];++n;
        for (int t = 0; t < ArsonistTracks; ++t) {
          const int e = b.track[size_t(t)].engine;
          if (arsDrumEngine(e)) {
            if (x.lineup >> t & 1) ++drumsIn;
            std::string sig;for (const auto &m : x.part[size_t(t)].notes) if (m.start < 16) sig += char('a' + m.note) + std::to_string(int(m.start));
            grooves.insert(sig);
            break;
          }
        }
        for (int t = 0; t < ArsonistTracks; ++t) if (b.track[size_t(t)].engine == AeRhythm) guitars.insert(x.part[size_t(t)].kind);
      }
      check(drumsIn * 5 >= n && drumsIn * 5 <= n * 3, "intros: the drums in now and then, not always");
      check(grooves.size() >= 30, "intros: many drum grooves");
      check(guitars.size() >= 5, "intros: many guitar parts");
      printf("intros: drums in %d of %d, %zu grooves, %zu guitar parts\n", drumsIn, n, grooves.size(), guitars.size());
    }
    // the song built part by part
    const int r1 = arsAddPart(a, 1, AfBlast, 99);
    check(r1 == 1 && a.sections() == 2 && arsPartLabel(a, 1) == "BLAST", "+ NEW: a BLAST after the intro");
    check(a.riff[size_t(a.song[1].riff)].lineup == 0xff, "a new part: every track");
    const int blastTempo = a.riff[size_t(a.song[1].riff)].tempo;
    check(blastTempo >= 170 && blastTempo <= 260, "a blast's tempo proposed fast");
    check(a.riff[size_t(a.song[1].riff)].root == in.root, "a new part in the song's key");
    const int r2 = arsDuplicatePart(a, 0);
    check(r2 == 1 && a.sections() == 3 && a.song[1].riff != a.song[0].riff && arsPartLabel(a, 1) == "INTRO B", "DUPLICATE: INTRO B, its own riff");
    check(a.riff[size_t(a.song[1].riff)].part[0] == in.part[0] && a.riff[size_t(a.song[1].riff)].lineup == in.lineup, "a duplicate keeps the parts and the lineup");
    arsDrawPartType(a, a.song[1].riff, AfDoom, 5);
    check(arsPartLabel(a, 1) == "DOOM" && a.riff[size_t(a.song[1].riff)].tempo <= 90, "a type chosen: drawn anew at its tempo");
    check(a.riff[size_t(a.song[1].riff)].lineup == 0xff, "out of an intro: the drums and bass come in");
    const int freed = a.song[1].riff;
    arsRemovePart(a, 1);
    check(a.sections() == 2 && !a.riff[size_t(freed)].drawn, "a part removed frees its riff");
    for (int k = 0; k < 40; ++k) arsAddPart(a, a.sections(), -1, 1000 + uint32_t(k));
    check(a.sections() == ArsonistRiffs, "parts up to the riffs there are");
    check(arsAddPart(a, 0, -1, 7) < 0 && arsDuplicatePart(a, 0) < 0, "then NO ROOM");
  }

  // ---- the genres: each new type at its pace, the FM machine only in the industrial ones
  {
    const int feels[] = {AfSludge, AfDirge, AfSpiral, AfMotorik, AfSwell, AfStomp, AfMachine};
    const int lo[] = {65, 40, 140, 110, 110, 100, 125}, hi[] = {110, 65, 220, 150, 190, 135, 170};
    for (int k = 0; k < 7; ++k)
      for (uint32_t sd = 1; sd <= 6; ++sd) {
        ArsonistState a;arsBlank(a, sd);const int r = arsAddPart(a, 1, feels[k], sd * 17);
        check(r == 1, "a new part of every type");
        const ArsRiff &rf = a.riff[size_t(a.song[1].riff)];
        check(rf.feel == feels[k] && arsPartLabel(a, 1) == arsonistFeelName(feels[k]), "the part is the type asked");
        check(rf.tempo >= lo[k] && rf.tempo <= hi[k], std::string(arsonistFeelName(feels[k])) + ": in its tempo");
        check(arsIndustrial(rf.feel) == (feels[k] == AfStomp || feels[k] == AfMachine), "industrial: STOMP and MACHINE");
      }
    int seen = 0;for (int f = 0, k = 0; k < ArsFeels; ++k) { f = arsNextFeel(f, 1); seen |= 1 << f; }
    check(seen == (1 << ArsFeels) - 1, "SHIFT + UP walks every type");
  }
  // ---- VAP and the FM kit: they sound, finite, and stop
  for (int r = 0; r < arsVapRecipes(); ++r) {
    ArsVap *v = arsVapNew(r, 99);float buf[64];double sum = 0;bool finite = true;
    arsVapNote(v, 0, 44100 / 4, 40 + 12 * (arsVapRecipeRole(r) != AvBass), 100);
    for (int b = 0; b < 44100 / 32 / 2; ++b) { arsVapBlock(v, buf); for (float x : buf) { finite &= std::isfinite(x) && std::fabs(x) < 4; sum += double(x) * x; } }
    check(finite && sum > 1e-3, std::string("VAP ") + arsVapRecipeName(r) + ": sounds, finite");
    arsVapRelease(v);double tail = 0;
    for (int b = 0; b < 44100 * 3 / 32; ++b) arsVapBlock(v, buf);
    for (int b = 0; b < 100; ++b) { arsVapBlock(v, buf); for (float x : buf) tail += double(x) * x; }
    check(tail < 1e-4, std::string("VAP ") + arsVapRecipeName(r) + ": silent after STOP");
    arsVapFree(v);
  }
  for (int piece = 0; piece < ArsDrums; ++piece) {
    ArsFmKit *k = arsFmKitNew(5);float buf[64];double sum = 0;bool finite = true;
    arsFmKitHit(k, piece, 0, 110);
    for (int b = 0; b < 44100 / 32 / 4; ++b) { arsFmKitBlock(k, buf); for (float x : buf) { finite &= std::isfinite(x) && std::fabs(x) < 4; sum += double(x) * x; } }
    check(finite && sum > 1e-4, std::string("an FM ") + arsonistDrumName(piece) + " sounds");
    arsFmKitFree(k);
  }

  // ---- nothing left humming after STOP: a mono VAP gliding between overlapping notes lets go of all of them, and
  // whole bands (the synths, the FM machine and the rigs; sends at 0) are silent a few seconds after STOP
  {
    int mono = -1;for (int k = 0; k < arsVapRecipes(); ++k) if (std::string(arsVapRecipeName(k)) == "ACID") mono = k;
    ArsVap *v = arsVapNew(mono, 5);float buf[64];
    arsVapNote(v, 0, 20000, 40, 110);arsVapNote(v, 10000, 20000, 43, 110);   // (overlapping: a glide, the first still held)
    for (int b = 0; b < 15000 / 32; ++b) arsVapBlock(v, buf);
    arsVapRelease(v);   // STOP: the queued note-offs dropped
    for (int b = 0; b < 44100 * 2 / 32; ++b) arsVapBlock(v, buf);
    float pk = 0;for (int b = 0; b < 44100 / 32; ++b) { arsVapBlock(v, buf); for (float x : buf) pk = std::max(pk, std::fabs(x)); }
    arsVapFree(v);
    check(pk < 1e-6f, "STOP lets go of every note a gliding VAP holds");
    for (int st : {AsMire, AsNightside, AsOrbit, AsPyre, AsFuneral})
      for (uint32_t sd : {5u, 9u}) {
        ArsonistState a;arsBlank(a, sd);a.style = st;arsDrawSong(a, sd, true);
        for (auto &t : a.track) { t.delay = 0; t.reverb = 0; }
        ArsonistAudio au;au.setPacks(arsonistLoadPacks("/nonexistent"));std::vector<float> blk(512);
        a.playing = true;au.submit(a);for (int k = 0; k < 44100 * 12 / 256; ++k) au.render(blk.data(), 256);
        a.playing = false;au.submit(a);for (int k = 0; k < 44100 * 8 / 256; ++k) au.render(blk.data(), 256);   // (the synths: 3 s ring, 4 s fade)
        float tail = 0;for (int k = 0; k < 44100 * 2 / 256; ++k) { au.render(blk.data(), 256); for (float x : blk) tail = std::max(tail, std::fabs(x)); }
        if (tail >= 1e-5f) std::printf("%s seed %u: %.1f dB after STOP\n", arsonistStyleName(st), sd, 20 * std::log10(tail));
        check(tail < 1e-5f, "a band falls silent after STOP");
      }
  }
  // ---- every rig falls silent once its input does (a unit left ringing is the faint whistle or static after STOP)
  {
    int ringing = 0, tried = 0;
    auto tail = [](const RigPatch &p) {
      Rig rg;rg.set(p);
      std::vector<float> buf(256);uint32_t h = 1;
      for (int b = 0; b < 44100 / 256; ++b) { for (auto &x : buf) { h ^= h << 13; h ^= h >> 17; h ^= h << 5; x = 0.6f * (float(h & 0xffff) / 32768.f - 1); } rg.process(buf.data(), buf.data(), 256); }
      for (int b = 0; b < 44100 * 3 / 256; ++b) { std::fill(buf.begin(), buf.end(), 0.f); rg.process(buf.data(), buf.data(), 256); }
      float pk = 0;
      for (int b = 0; b < 44100 / 256; ++b) { std::fill(buf.begin(), buf.end(), 0.f); rg.process(buf.data(), buf.data(), 256); for (float x : buf) pk = std::max(pk, std::fabs(x)); }
      return pk;
    };
    for (int role = 0; role < 4; ++role)
      for (int st = 0; st < ArsonistStyles; ++st)
        for (uint32_t sd = 1; sd <= 6; ++sd) {
          const RigPatch p = rigDraw(role, st, sd * 7717 + uint32_t(st * 31 + role));
          const float pk = tail(p);++tried;
          if (pk > 1e-5f) {
            ++ringing;
            if (ringing <= 12) {
              std::printf("rig rings %.1f dB (role %d style %d):", 20 * std::log10(pk), role, st);
              for (const auto &pd : p.pedal) if (pd.kind != RpNone && pd.on) std::printf(" %s", rigPedalName(pd.kind));
              std::printf(" | %s %s %s\n", rigAmpName(p.amp), rigStackName(p.stack), rigCabName(p.cab));
              // which unit: each pedal alone, then the amp alone
              for (const auto &pd : p.pedal) if (pd.kind != RpNone && pd.on) { RigPatch q;q.amp = RaNone;q.cabMix = 0;q.pedal[0] = pd; std::printf("    %s alone: %.1f dB\n", rigPedalName(pd.kind), 20 * std::log10(tail(q) + 1e-12f)); }
              { RigPatch q = p;for (auto &pd : q.pedal) pd.on = false; std::printf("    amp+cab alone: %.1f dB\n", 20 * std::log10(tail(q) + 1e-12f)); }
            }
          }
        }
    std::printf("rigs ringing after their input: %d of %d\n", ringing, tried);
    check(ringing == 0, "every rig falls silent after its input");
  }
  // ---- the session file: what was saved is what comes back
  {
    const std::string root = (std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-arsonist-tests")).string();
    std::filesystem::remove_all(root);
    ArsonistState a;a.style = AsNightside;a.tuning = AtD;arsDrawSong(a, 31337);a.master = .6f;a.track[2].pan = -.4f;a.track[1].mute_ = true;a.fx.reverbDecay = 77;a.fx.delayTone = 20;a.track[3].reverb = .3f;a.track[4].delay = .2f;a.track[5].granular = true;a.track[5].grain[AgrHarmony] = .66f;
    a.riff[size_t(a.song[0].riff)].lineup = 0x15;
    a.riff[size_t(a.song[0].riff)].part[0].speed = 2;   // (a drum feel at its own pace)
    { auto sn = std::make_shared<ArsonistState>(a);sn->songRow = 1;sn->riff[size_t(a.song[1].riff)].tempo = 77;a.snap[4] = sn;a.snap[63] = sn; }
    a.mode = 1;a.plan[0] = ArsSection{4, 3, AxBreak};a.plan[1] = ArsSection{4, 1, AxNone};a.track[6].clock = 2;   // (build 155: MANUAL, CLOCK)
    std::string err;
    check(saveArsonist(a, root, 3, err), "save: " + err);
    check(scanArsonist(root)[3] == 1 && scanArsonist(root)[2] == 0, "scan: the slot saved, the others empty");
    ArsonistState b;
    check(loadArsonist(b, root, 3, err), "load: " + err);
    check(sameSong(a, b), "a session comes back whole");
    check(b.mode == 1 && b.planSections() == 2 && b.plan[0].riff == 4 && b.plan[0].repeats == 3 && b.plan[0].transition == AxBreak && b.track[6].clock == 2,
          "MODE, the song of snapshots and CLOCK come back");
    check(b.riff[size_t(b.song[0].riff)].lineup == 0x15, "a part's lineup comes back");
    check(b.snap[4] && !b.snap[3] && b.snap[63] && sameSong(*a.snap[63], *b.snap[63]) && b.snap[4]->songRow == 1 && sameSong(*a.snap[4], *b.snap[4]), "a snapshot comes back whole, with its part");
    check(std::fabs(b.master - .6f) < 1e-4f && b.track[1].mute_ && std::fabs(b.track[2].pan + .4f) < 1e-4f, "the mix comes back");
    check(b.keyRoot == a.keyRoot && b.keyScale == a.keyScale, "the key comes back");
    check(b.fx == a.fx && std::fabs(b.track[3].reverb - .3f) < 1e-4f && std::fabs(b.track[4].delay - .2f) < 1e-4f, "the master DELAY and REVERB and the sends come back");
    {   // a session from before build 148: no key line, six tracks, its riffs' modes (1: PHRYGIAN)
      std::ifstream in(arsonistSessionPath(root, 3));std::string line, old;
      while (std::getline(in, line)) {
        if (line.rfind("key ", 0) == 0) continue;
        if (line.rfind("track 6", 0) == 0 || line.rfind("track 7", 0) == 0 || line.rfind("rig 6", 0) == 0 || line.rfind("rig 7", 0) == 0) continue;
        if (line.rfind("riff ", 0) == 0) { std::istringstream l(line); std::string w[10]; for (auto &x : w) l >> x; w[8] = "1"; line.clear(); for (auto &x : w) line += x + " "; }
        old += line + "\n";
      }
      std::ofstream(arsonistSessionPath(root, 6)) << old;
      ArsonistState c;
      check(loadArsonist(c, root, 6, err), "an older session loads: " + err);
      bool phrygian = true;for (const auto &rf : c.riff) if (rf.drawn) phrygian &= rf.scale == 4;
      check(phrygian && c.keyScale == 4, "an older session: its modes become scales");
      check(c.track[6].engine == AeOff && c.track[7].engine == AeOff, "an older session: the two new tracks OFF");
    }
    check(!loadArsonist(b, root, 4, err), "an empty slot loads nothing");
    { FILE *f = fopen(arsonistSessionPath(root, 5).c_str(), "w");fputs("AMALTHEA ARSONIST 1\nstate 0 0 1\n", f);fclose(f); }
    check(!loadArsonist(b, root, 5, err), "a cut-off session is refused");
    std::filesystem::remove_all(root);
  }

  // ---- the editor: ENTER on the home tile, the pages, the X gestures
  {
    Editor e;e.page = Page::Appliances;e.applianceItem = 7;e.action(Action::Enter);
    check(e.arsonistMode && e.page == Page::ArsonistBand && e.arsonist, "ENTER opens ARSONIST");
    auto &g = *e.arsonist;
    check(g.sections() > 0 && !g.playing, "it opens on a blank, stopped song");
    e.action(Action::Play);check(g.playing, "PLAY");
    e.action(Action::Play);check(!g.playing, "and STOP");
    const int r = g.song[0].riff;g.riffSelected = r;
    const ArsPart before = g.riff[size_t(r)].part[size_t(g.selected)];
    const ArsTrack sound = g.track[size_t(g.selected)];
    bool moved = false;
    for (int k = 0; k < 4 && !moved; ++k) { e.action(Action::RandomizeColumn); moved = !(g.riff[size_t(r)].part[size_t(g.selected)] == before); }
    check(moved, "X held: a new part");
    e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);
    check(!(g.track[size_t(g.selected)] == sound), "SHIFT + X: a new sound");
    { const int rr = arsRiffShown(g); const uint8_t was = g.riff[size_t(rr)].lineup;
      e.action(Action::ShiftDown);e.action(Action::Enter);e.action(Action::ShiftUp);
      check(e.page == Page::ArsonistBand && g.riff[size_t(rr)].lineup == (was ^ (1 << g.selected)), "SHIFT + ENTER: the member out of the part");
      e.action(Action::ShiftDown);e.action(Action::Enter);e.action(Action::ShiftUp);
      check(g.riff[size_t(rr)].lineup == was, "and back in"); }
    e.action(Action::NextTrack);check(g.selected == 1, "F2: the next member");
    e.action(Action::Master);check(e.page == Page::ArsonistTrack, "Y: the track's board");
    const ArsTrack t0 = g.track[1];
    e.action(Action::Right);
    check(!(g.track[1] == t0), "RIGHT turns the knob");
    e.action(Action::LockParams);
    e.action(Action::Master);check(e.page == Page::ArsonistBand, "Y again: the band");
    { const int rr = arsRiffShown(g);const ArsPart was = g.riff[size_t(rr)].part[size_t(g.selected)];bool moved = false;
      for (int k = 0; k < 4 && !moved; ++k) { e.action(Action::LockParams); moved = !(g.riff[size_t(rr)].part[size_t(g.selected)] == was); }
      check(moved && e.page == Page::ArsonistBand, "SHIFT + B held on the BAND page: a part of any kind"); }
    { const auto before = e.recordRequests; e.action(Action::ShiftDown); e.action(Action::ColumnSettings); e.action(Action::ShiftUp);
      check(e.recordRequests == before + 1 && e.page == Page::ArsonistBand, "SHIFT + A arms the STUDIO recorder"); }
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistSong, "the SONG page");
    check(g.sections() == 1 && arsPartLabel(g, 0) == "INTRO", "the song: one INTRO");
    // SHIFT + UP: the part's type
    e.action(Action::ShiftDown);e.action(Action::Up);e.action(Action::ShiftUp);
    check(arsPartLabel(g, 0) == "BLAST", "SHIFT + UP: the next type (INTRO > BLAST)");
    // UP from the first part: the +; ENTER asks; RIGHT: DUPLICATE; ENTER: the lineup opens
    e.action(Action::Up);check(g.songPlus, "UP from the first part: the +");
    e.action(Action::Enter);check(g.songAsk == 1, "+ asks: NEW first");
    e.action(Action::Right);check(g.songAsk == 2, "RIGHT: DUPLICATE");
    e.action(Action::Enter);
    check(g.sections() == 2 && g.songRow == 1 && g.lineupOpen && arsPartLabel(g, 1) == "BLAST B", "a duplicate, its lineup shown");
    { const int tile = g.lineupTile; const uint8_t was = g.riff[size_t(g.song[1].riff)].lineup;
      e.action(Action::Enter);check(g.riff[size_t(g.song[1].riff)].lineup == (was ^ (1 << tile)), "ENTER takes a track out of the part"); }
    e.action(Action::Cancel);check(!g.lineupOpen && e.page == Page::ArsonistSong, "the lineup closes");
    e.action(Action::Up);e.action(Action::Up);e.action(Action::Enter);e.action(Action::Enter);   // + : NEW
    check(g.sections() == 3 && g.songRow == 1 && g.lineupOpen, "+ NEW after the part chosen");
    e.action(Action::Cancel);
    e.action(Action::Down);e.action(Action::NextTrack);check(g.songPlus && g.songRow == 2, "F2: the + from the last part");
    e.action(Action::Enter);e.action(Action::Enter);e.action(Action::Cancel);
    check(g.sections() == 4 && g.songRow == 3, "+ from the last part: a part at the end");
    // F1: the -, ENTER asks, KEEP keeps, DELETE deletes the chosen part
    e.action(Action::Up);e.action(Action::PrevTrack);check(g.songMinus && !g.songPlus && g.songRow == 2, "F1: the - for the part chosen");
    e.action(Action::Enter);check(g.songDeleteAsk == 1, "- asks: DELETE first");
    e.action(Action::Right);e.action(Action::Enter);check(g.sections() == 4 && !g.songDeleteAsk, "KEEP: the part stays");
    e.action(Action::PrevTrack);e.action(Action::Enter);e.action(Action::Enter);
    check(g.sections() == 3 && !g.songDeleteAsk, "DELETE: the part goes");
    e.action(Action::PrevTrack);check(g.songMinus, "F1: the - again");e.action(Action::PrevTrack);check(!g.songMinus, "F1 again: the - closes");
    // (build 155) COPY and PASTE, left of the -: a part copied, pasted over another after OVERWRITE
    { const int r0 = g.songRow;
      auto sameRiff = [](const ArsRiff &x, const ArsRiff &y) { return x.feel == y.feel && x.tempo == y.tempo && x.bars == y.bars && x.lineup == y.lineup && x.part == y.part; };
      e.action(Action::PrevTrack);e.action(Action::Left);check(g.songPaste && !g.songMinus, "LEFT of the -: PASTE");
      e.action(Action::Enter);check(!g.songPasteAsk && g.songPaste, "PASTE with nothing copied: nothing asked");
      e.action(Action::Left);check(g.songCopy && !g.songPaste, "LEFT again: COPY");
      const ArsRiff src = g.riff[size_t(g.song[size_t(r0)].riff)];const ArsSection srcS = g.song[size_t(r0)];
      e.action(Action::Enter);check(g.clip && !g.songIcon() && g.clipName == arsPartLabel(g, r0), "COPY: on the clipboard, back to the parts");
      const int dst = r0 == 0 ? 1 : 0;g.songRow = dst;
      const ArsRiff before = g.riff[size_t(g.song[size_t(dst)].riff)];
      check(!sameRiff(before, src), "(the destination differs)");
      e.action(Action::PrevTrack);e.action(Action::Left);e.action(Action::Enter);check(g.songPasteAsk == 1, "PASTE asks: OVERWRITE first");
      e.action(Action::Right);e.action(Action::Enter);check(!g.songPasteAsk && sameRiff(g.riff[size_t(g.song[size_t(dst)].riff)], before), "KEEP: the part stays");
      e.action(Action::PrevTrack);e.action(Action::Left);e.action(Action::Enter);e.action(Action::Enter);
      check(!g.songPasteAsk && sameRiff(g.riff[size_t(g.song[size_t(dst)].riff)], src) && g.song[size_t(dst)].repeats == srcS.repeats, "OVERWRITE: the part copied in its place");
      check(g.song[size_t(dst)].riff != g.song[size_t(r0)].riff && g.sections() == 3, "a riff of its own, the song as long");
      // a riff two rows share: the pasted row gets its own, the other keeps it
      ArsonistState h;arsBlank(h, 9);arsAddPart(h, 1, AfBlast, 3);h.song[2] = h.song[0];
      const ArsRiff keep = h.riff[size_t(h.song[0].riff)];
      check(arsPastePart(h, 2, h.riff[size_t(h.song[1].riff)], h.song[1]), "PASTE over a shared riff");
      check(sameRiff(h.riff[size_t(h.song[0].riff)], keep) && h.song[2].riff != h.song[0].riff, "the other row keeps the shared riff");
      g.songRow = r0; }
    // (build 155) CLEAR ALL, left of COPY: asked, KEEP keeps, CLEAR leaves one INTRO (the band kept)
    { const int parts = g.sections();const auto band = g.track;
      e.action(Action::PrevTrack);e.action(Action::Left);e.action(Action::Left);e.action(Action::Left);check(g.songClear && !g.songCopy, "LEFT of COPY: CLEAR ALL");
      e.action(Action::Right);check(g.songCopy && !g.songClear, "RIGHT: back to COPY");e.action(Action::Left);
      e.action(Action::Enter);check(g.songClearAsk == 1, "CLEAR ALL asks: CLEAR first");
      e.action(Action::Right);e.action(Action::Enter);check(!g.songClearAsk && g.sections() == parts, "KEEP: the song stays");
      ArsonistState saved = g;
      e.action(Action::PrevTrack);e.action(Action::Left);e.action(Action::Left);e.action(Action::Left);e.action(Action::Enter);e.action(Action::Enter);
      check(g.sections() == 1 && arsPartLabel(g, 0) == "INTRO" && g.songRow == 0 && g.track == band, "CLEAR: one INTRO, the band kept");
      int drawn = 0;for (const auto &rf : g.riff) drawn += rf.drawn;check(drawn == 1, "every other riff gone");
      g = saved; }
    e.action(Action::Up);
    // TEMPO: the fourth column
    e.action(Action::ShiftDown);e.action(Action::Left);e.action(Action::ShiftUp);
    check(g.songColumn == 4, "SHIFT + LEFT: the part's number (ORDER)");
    { const ArsSection a1 = g.song[1], a2 = g.song[2];
      e.action(Action::Right);check(g.songRow == 2 && g.song[2].riff == a1.riff && g.song[1].riff == a2.riff, "RIGHT: the part moved down");
      e.action(Action::Left);check(g.songRow == 1 && g.song[1].riff == a1.riff && g.song[2].riff == a2.riff, "LEFT: and back up");
      const ArsSection top = g.song[0];e.action(Action::Up);e.action(Action::Left);check(g.song[0].riff == top.riff && g.songRow == 0, "LEFT at the top: nowhere to go");
      e.action(Action::Down); }
    e.action(Action::ShiftDown);e.action(Action::Left);e.action(Action::ShiftUp);
    check(g.songColumn == 3, "SHIFT + LEFT again: TEMPO");
    { const int t = g.riff[size_t(g.song[1].riff)].tempo; e.action(Action::Right); check(g.riff[size_t(g.song[1].riff)].tempo == std::min(290, t + 1), "RIGHT: a beat faster"); }
    // SNAPSHOTS: hold keeps, tap recalls (the part looping)
    e.action(Action::Patterns);check(e.page == Page::ArsonistSnapshots, "the SNAPSHOTS page");
    e.action(Action::Enter);check(!g.playing, "an empty snapshot recalls nothing");
    e.action(Action::SavePattern);check(g.snap[0] && g.snap[0]->songRow == 1, "hold: the machine kept, with the part chosen");
    const int its = g.snap[0]->song[1].riff;const ArsRiff itsPart = g.snap[0]->riff[size_t(its)];
    e.action(Action::ColumnSettings);e.action(Action::Down);e.action(Action::ShiftDown);e.action(Action::RandomizeColumn);e.action(Action::ShiftUp);   // a whole new song
    const auto newSong = g.song;
    e.action(Action::Patterns);e.action(Action::Enter);
    check(g.loopRiff && g.playing && g.riffSelected == its && !g.cueAtBar, "tap: the snapshot plays, its part looping");
    check(g.riff[size_t(its)].part[0] == itsPart.part[0] && g.riff[size_t(its)].tempo == itsPart.tempo, "its own part comes back");
    bool same = true;for (int k = 0; k < ArsonistArrangement; ++k) same &= newSong[size_t(k)].riff == g.song[size_t(k)].riff && newSong[size_t(k)].repeats == g.song[size_t(k)].repeats;
    check(same, "the song is left as it is (snapshots are not the song)");
    // the principle: the SONG starts only on the SONG page; elsewhere the part chosen there loops. A song playing when
    // the SONG is left plays on (owner); stopped, the part chosen there loops
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistSong && !g.loopRiff, "the SONG page: the song plays");
    { const uint32_t cue = g.cue;e.action(Action::Down);
      e.action(Action::ColumnSettings);check(e.page == Page::ArsonistBand && !g.loopRiff && g.cue == cue, "off the SONG while it plays: the song plays on");
      e.action(Action::Play);check(!g.playing && g.loopRiff, "PLAY stops; the part it stopped in loops"); }
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistSong, "the SONG again");
    e.action(Action::Down);const int chosen = g.songRow;
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistBand && g.loopRiff && g.riffSelected == g.song[size_t(chosen)].riff && !g.playing, "off the SONG stopped: the part chosen loops");
    e.action(Action::Play);check(g.playing && g.loopRiff && g.song[size_t(g.cueSection)].riff == g.song[size_t(chosen)].riff && !g.cueAtBar, "PLAY on the BAND: the part chosen loops");
    e.action(Action::Patterns);
    e.action(Action::Enter);check(g.cueAtBar, "recalled while playing: at the next bar");
    e.action(Action::Session);check(e.page == Page::ArsonistSessions, "the SESSIONS page");
    e.action(Action::Enter);check(e.page == Page::ArsonistSessionSettings && g.settingsTab == AstStyle, "ENTER: SESSION SETTINGS, the STYLE tab");
    { const int genre = arsonistGenreOf(g.style); e.action(Action::Right); check(arsonistGenreOf(g.style) == (genre + 1) % ArsonistGenres, "RIGHT: the next GENRE"); }
    e.action(Action::NextTrack);check(g.settingsTab == AstKey, "F2: the KEY tab");
    { bool changed = false; for (int k = 0; k < 6 && !changed; ++k) { const int r0 = g.keyRoot, s0 = g.keyScale; e.action(Action::RandomizeColumn); changed = g.keyRoot != r0 || g.keyScale != s0; }
      check(changed, "X held on KEY: a random key"); }
    { const int r0 = g.keyRoot; e.action(Action::Right); check(g.keyRoot == (r0 + 1) % 12, "RIGHT: the ROOT up"); }
    e.action(Action::Down);{ const int s0 = g.keyScale; e.action(Action::Right); check(g.keyScale == (s0 + 1) % Scales, "DOWN, RIGHT: the next SCALE"); }
    e.action(Action::PrevTrack);e.action(Action::PrevTrack);check(g.settingsTab == AstCredits, "F1 twice: CREDITS");
    e.action(Action::Enter);check(e.page == Page::ArsonistCredits, "ENTER: the credits");
    e.action(Action::Cancel);e.action(Action::Cancel);
    e.action(Action::Mixer);check(e.page == Page::ArsonistMixer, "the MIXER");
    // every page draws
    AudioStats st;
    for (Page p : {Page::ArsonistBand, Page::ArsonistTrack, Page::ArsonistSettings, Page::ArsonistSong, Page::ArsonistSnapshots, Page::ArsonistSessions, Page::ArsonistSessionSettings, Page::ArsonistMixer, Page::ArsonistCredits, Page::ArsonistLfo}) {
      e.page = p;Canvas c(1024, 768);drawUI(c, e, st);
    }
    for (int sel = 0; sel < ArsonistTracks; ++sel) { g.selected = sel;e.page = Page::ArsonistTrack;Canvas c(1024, 768);drawUI(c, e, st); }
    if (const char *dir = getenv("ARSONIST_SCREENSHOTS")) {
      auto shot = [&](Page p, const std::string &name) { e.page = p; e.notice.clear(); Canvas c(1024, 768); drawUI(c, e, st); writePPM(c, std::string(dir) + "/arsonist-" + name + ".ppm"); };
      g.selected = 0;shot(Page::ArsonistBand, "band");shot(Page::ArsonistTrack, "track-rhythm");g.selected = 3;shot(Page::ArsonistTrack, "track-drums");
      g.selected = 4;shot(Page::ArsonistTrack, "track-synth");shot(Page::ArsonistSong, "song");shot(Page::ArsonistSnapshots, "snapshots");
      g.lineupOpen = true;shot(Page::ArsonistSong, "song-lineup");g.lineupOpen = false;g.songAsk = 1;shot(Page::ArsonistSong, "song-ask");g.songAsk = 0;
      g.clip = std::make_shared<const ArsRiff>(g.riff[0]);g.clipName = "INTRO";g.songPaste = true;shot(Page::ArsonistSong, "song-paste");g.songPaste = false;
      g.songPasteAsk = 1;shot(Page::ArsonistSong, "song-paste-ask");g.songPasteAsk = 0;g.songClear = true;shot(Page::ArsonistSong, "song-clear");g.songClear = false;
      g.songClearAsk = 1;shot(Page::ArsonistSong, "song-clear-ask");g.songClearAsk = 0;g.clip.reset();shot(Page::ArsonistMixer, "mixer");
      { const auto keep = g.snap;g.snap[0] = std::make_shared<ArsonistState>(g);{ auto s3 = std::make_shared<ArsonistState>(g);s3->riff[size_t(arsSnapshotRiff(*s3))].tempo = 95;g.snap[3] = s3; }
        g.mode = 1;g.arranger = true;g.plan[0] = ArsSection{0, 4, AxFill};g.plan[1] = ArsSection{3, 2, AxBreak};g.plan[2] = ArsSection{0, 8, AxNone};g.planRow = 1;
        shot(Page::ArsonistSong, "arranger");g.arranger = false;shot(Page::ArsonistSong, "parts");
        for (int k : {5, 9, 17, 26, 31, 44, 58, 63}) g.snap[size_t(k)] = g.snap[3];g.activeSnap = 3;g.snapSlot = 17;shot(Page::ArsonistSnapshots, "snapshots-64");g.activeSnap = -1;
        g.mode = 0;g.plan = {};g.snap = keep;g.arranger = true; }
      g.setting = AsClock;shot(Page::ArsonistSettings, "settings-clock");
      {   // (build 164) TRACK SETTINGS in tabs: a doubled rhythm guitar's PLAY and MIX
        const ArsTrack keep = g.track[0];const int ks = g.selected;g.selected = 0;arsSetEngine(g, 0, AeRhythm, 3);g.track[0].doubled = true;
        g.setting = AsTight;shot(Page::ArsonistSettings, "settings-play");g.setting = AsReverb;shot(Page::ArsonistSettings, "settings-mix");
        g.track[0] = keep;g.selected = ks; }
      {   // (build 163) the LFOS: a HIVE member played as a cloud, its LFOs drawn; both tabs, OFF, the TRACK page's marks
        const ArsTrack keep = g.track[4];
        arsSetEngine(g, 4, AeHive, 77);g.track[4].granular = true;g.track[4].rig.pedal[0] = RigPedal{RpEq, true, {{.4f, .6f, .5f, .7f}}};
        uint32_t sd = 1234;arsRandomizeLfos(g.track[4], sd);g.track[4].mod[AlGrSize][0] = 60;g.track[4].mod[AlPedal1][1] = -40;
        g.lfoNow[4] = {{.6f, -.3f, .9f, 0}};g.selected = 4;g.lfoTab = 0;g.lfoRow = 4;shot(Page::ArsonistLfo, "lfo");
        g.lfoTab = 1;g.lfoRow = 2;g.lfoColumn = 1;shot(Page::ArsonistLfo, "lfo-matrix");g.lfoRow = 20;g.lfoEdit = true;shot(Page::ArsonistLfo, "lfo-matrix-scrolled");
        g.lfoEdit = false;g.lfoRow = -1;g.track[4].lfoOff = true;shot(Page::ArsonistLfo, "lfo-off");g.track[4].lfoOff = false;
        g.unit[4] = 1;g.knob[4][1] = 1;shot(Page::ArsonistTrack, "track-lfo-marks");
        g.track[4] = keep;g.lfoTab = 0;g.lfoRow = 0;
      }
      shot(Page::ArsonistSettings, "settings");for (int tb = 0; tb < ArsSettingsTabs; ++tb) { g.settingsTab = tb; g.settingsField = 0; shot(Page::ArsonistSessionSettings, std::string("session-") + arsSettingsTabName(tb)); }shot(Page::ArsonistCredits, "credits");
    }
    e.action(Action::Home);
  }

  // ---- (build 155) CLOCK: a member's part at a division or multiple of the part's tempo
  {
    ArsonistState a;a.style = AsGrey;arsDrawSong(a, 4242);
    const int rr = a.song[0].riff;ArsRiff &rf = a.riff[size_t(rr)];
    rf.lineup = 0xff;
    int t = -1;for (int k = 0; k < ArsonistTracks && t < 0; ++k) if (a.track[size_t(k)].engine == AeBass && !rf.part[size_t(k)].notes.empty()) t = k;
    check(t >= 0, "CLOCK: a bass part to clock");
    const size_t notes = rf.part[size_t(t)].notes.size();
    a.loopRiff = true;a.riffSelected = rr;
    const double pass = rf.steps() * 60.0 / (rf.tempo * 4.0);
    auto fired = [&](int clock) {
      ArsonistState st = a;st.track[size_t(t)].clock = clock;
      ArsonistAudio au;au.setPacks(arsonistLoadPacks("/nonexistent-arsonist-packs"));
      st.playing = false;au.submit(st);std::vector<float> block(512);au.render(block.data(), 256);
      st.playing = true;au.submit(st);
      const int chunks = int(pass * 4 * 44100 / 256);   // (four passes of the riff)
      for (int k = 0; k < chunks; ++k) au.render(block.data(), 256);
      return double(au.profile().fired[size_t(t)]);
    };
    const double one = fired(ArsClockOne), twice = fired(6), half = fired(2), three2 = fired(5), third = fired(1);
    printf("CLOCK: %zu notes a pass; x1 %.0f, x2 %.0f, /2 %.0f, 3/2 %.0f, /3 %.0f over four passes\n", notes, one, twice, half, three2, third);
    const double n = double(notes);
    check(std::abs(one - 4 * n) <= 2, "CLOCK x1: the part four times in four passes");
    check(std::abs(twice - 8 * n) <= 2, "CLOCK x2: eight times");
    check(std::abs(half - 2 * n) <= 2, "CLOCK /2: twice");
    check(std::abs(three2 - 6 * n) <= 2, "CLOCK 3/2: six times");
    check(third >= n && third <= 1.5 * n + 2, "CLOCK /3: once and a third");
    // the setting: shown, named, stepped, and kept by the session
    ArsTrack tr;check(arsSettingShown(tr, AsClock) && arsSettingText(tr, AsClock) == "x1", "CLOCK: shown, x1 at first");
    arsSettingStep(tr, AsClock, -1, false);check(arsSettingText(tr, AsClock) == "2/3", "LEFT: 2/3");
    for (int k = 0; k < 20; ++k) arsSettingStep(tr, AsClock, 1, false);check(arsSettingText(tr, AsClock) == "x4", "up to x4, no further");
  }
  // ---- (build 155) MANUAL: the song of snapshots, each row its snapshot's sound, swapped where the row starts
  {
    ArsonistState g;g.style = AsGrey;arsDrawSong(g, 777);
    const int rr = g.song[0].riff;
    int t = -1;for (int k = 0; k < ArsonistTracks && t < 0; ++k) if (g.track[size_t(k)].engine == AeBass && !g.riff[size_t(rr)].part[size_t(k)].notes.empty()) t = k;
    check(t >= 0, "MANUAL: a bass to follow");
    g.riff[size_t(rr)].lineup = 0xff;
    auto A = std::make_shared<ArsonistState>(g);A->songRow = 0;
    auto B = std::make_shared<ArsonistState>(g);B->songRow = 0;B->track[size_t(t)].mute_ = true;B->riff[size_t(rr)].tempo = g.riff[size_t(rr)].tempo / 2 + 20;
    g.snap[0] = A;g.snap[1] = B;
    g.mode = 1;g.arranger = true;g.loopRiff = false;
    g.plan[0] = ArsSection{0, 1, AxNone};g.plan[1] = ArsSection{1, 2, AxNone};
    check(arsManualSong(g), "MANUAL with rows: the song of snapshots");
    const ArsonistState perf = arsPerformance(g, 1, 1);
    check(perf.sections() == 2 && perf.song[1].riff == 1 && perf.riff[1].tempo == B->riff[size_t(rr)].tempo && perf.track[size_t(t)].mute_ && perf.trackSection == 1,
          "the performance: the plan as the song, each snapshot's part, the row's sound, waiting for its row");
    // (build 157) 64 snapshots, 16 riff slots: a plan of 20 different snapshots plays the rows about to play exactly
    {
      ArsonistState w = g;
      std::array<int, 20> tempo{};
      for (int k = 0; k < 20; ++k) {
        auto c = std::make_shared<ArsonistState>(g);c->songRow = 0;c->riff[size_t(rr)].tempo = 60 + k;tempo[size_t(k)] = 60 + k;
        w.snap[size_t(31 - k)] = c;w.plan[size_t(k)] = ArsSection{int8_t(31 - k), 1, AxNone};
      }
      check(ArsonistSnapshots == 64 && w.planSections() == 20, "64 snapshots; a plan of 20 rows, each its own snapshot");
      bool exact = true, safe = true;
      for (int at = 0; at < 20; ++at) {
        const ArsonistState q = arsPerformance(w, at, at + 1 < 20 ? at + 1 : -1);
        safe &= q.sections() == 20;
        for (int k = 0; k < 20; ++k) safe &= q.song[size_t(k)].riff >= 0 && q.song[size_t(k)].riff < ArsonistRiffs && q.riff[size_t(q.song[size_t(k)].riff)].drawn;
        for (int k : {at, at + 1}) if (k < 20) exact &= q.riff[size_t(q.song[size_t(k)].riff)].tempo == tempo[size_t(k)];
      }
      check(safe, "every row points at a drawn part in the 16 slots");
      check(exact, "the row playing and the next one play their own snapshots");
    }
    // played: row 1 (A, once) then row 2 (B, its member muted): the member plays A's part once, exactly
    ArsonistAudio au;au.setPacks(arsonistLoadPacks("/nonexistent-arsonist-packs"));ArsonistFeed f;
    std::vector<float> block(512);
    g.playing = false;arsonistFeed(au, g, f);au.render(block.data(), 256);au.report(g);
    g.playing = true;g.cueSection = 0;++g.cue;++g.revision;
    const size_t notes = A->riff[size_t(rr)].part[size_t(t)].notes.size();
    const double passA = A->riff[size_t(rr)].steps() * 60.0 / (A->riff[size_t(rr)].tempo * 4.0), passB = B->riff[size_t(rr)].steps() * 60.0 / (B->riff[size_t(rr)].tempo * 4.0);
    int reached = -1;uint64_t firedAtB = 0;
    const int chunks = int((passA + passB * 1.5) * 44100 / 256);
    for (int k = 0; k < chunks; ++k) {
      arsonistFeed(au, g, f);au.render(block.data(), 256);au.report(g);
      if (g.nowSection == 1 && reached < 0) { reached = k; firedAtB = au.profile().fired[size_t(t)]; }
    }
    const double at = reached * 256.0 / 44100;
    printf("MANUAL: row 2 at %.3f s (row 1 lasts %.3f s); the member fired %llu at the swap, %llu at the end (its part %zu notes)\n", at, passA,
           (unsigned long long)firedAtB, (unsigned long long)au.profile().fired[size_t(t)], notes);
    check(reached > 0 && std::fabs(at - passA) < 0.05, "row 2 starts when row 1 has played once");
    check(firedAtB == notes && au.profile().fired[size_t(t)] == notes, "row 2 plays its snapshot's sound from its first note (the member muted there)");
    // the editor: MODE on SESSION SETTINGS; A: the ARRANGER, then PARTS; + adds a row of a saved snapshot
    Editor e;e.openArsonist();auto &h = *e.arsonist;
    arsSessionSettingStep(h, AxsMode, 1, false);check(h.manual() && arsSessionSettingText(h, AxsMode) == "MANUAL", "MODE: MANUAL");
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistSong && h.arranging() && !h.loopRiff, "A: the ARRANGER, the song of snapshots plays there");
    e.action(Action::Up);check(h.songPlus, "UP: the +");
    e.action(Action::Enter);check(h.planSections() == 0, "+ with no snapshot saved: nothing");
    h.snap[2] = std::make_shared<ArsonistState>(h);h.snap[5] = std::make_shared<ArsonistState>(h);
    e.action(Action::Enter);check(h.planSections() == 1 && h.plan[0].riff == 2 && !h.songIcon(), "+: a row, the first snapshot saved");
    e.action(Action::Up);e.action(Action::Enter);check(h.planSections() == 2 && h.plan[1].riff == 5 && h.planRow == 1, "+ again: the next snapshot not in the song");
    e.action(Action::Right);check(h.plan[1].riff == 2, "RIGHT on SNAPSHOT: the next saved one");
    e.action(Action::Play);check(h.playing && !h.loopRiff && h.cueSection == 1 && arsManualSong(h), "PLAY: the song of snapshots from the row chosen");
    e.action(Action::Play);
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistSong && !h.arranging() && h.loopRiff, "A again: PARTS, the machine's parts, looping");
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistBand, "A again: the band");
    e.action(Action::ColumnSettings);check(h.arranging(), "and the ARRANGER first again");
    // the bar: COPY row 1, PASTE over row 2 (asked), CLEAR ALL (asked)
    h.planRow = 0;e.action(Action::PrevTrack);e.action(Action::Left);e.action(Action::Left);e.action(Action::Enter);
    check(h.planClipped && h.planClip.riff == 2, "COPY: the row");
    h.planRow = 1;h.plan[1].riff = 5;e.action(Action::PrevTrack);e.action(Action::Left);e.action(Action::Enter);check(h.songPasteAsk == 1, "PASTE asks");
    e.action(Action::Enter);check(h.plan[1].riff == 2, "OVERWRITE: the row replaced");
    e.action(Action::PrevTrack);for (int k = 0; k < 3; ++k) e.action(Action::Left);check(h.songClear, "CLEAR ALL");
    e.action(Action::Enter);e.action(Action::Enter);check(h.planSections() == 0, "CLEAR: no rows");
    e.action(Action::Home);
  }
  // ---- the audio: without packs, silence and no crash; with them (ARSONIST_PACKS), the band plays
  {
    ArsonistState a;arsDrawSong(a, 2024);a.playing = true;
    auto none = arsonistLoadPacks("/nonexistent-arsonist-packs");
    check(!none->any() && !none->missing.empty(), "no packs: they are named missing");
    std::vector<float> out;
    arsonistRenderOffline(a, none, 3, out);
    bool finite = true;for (float v : out) finite &= std::isfinite(v);
    check(finite && out.size() >= size_t(44100 * 3 * 2 * 0.9), "no packs: it renders, finite");
    if (const char *dir = getenv("ARSONIST_PACKS")) {
      auto packs = arsonistLoadPacks(dir);
      if (packs->any()) {
        arsonistRenderOffline(a, packs, 6, out);
        double sum = 0;float peak = 0;
        for (float v : out) { sum += double(v) * v; peak = std::max(peak, std::fabs(v)); finite &= std::isfinite(v); }
        const double rms = std::sqrt(sum / double(std::max<size_t>(1, out.size())));
        printf("6 s rendered: rms %.3f, peak %.3f\n", rms, peak);
        check(finite && rms > .01 && peak <= 1.f, "with packs: the band plays, under the limiter");
      }
    }
  }
  // ---- a member leaving (its PLAY off, a snapshot without it) lets its strings ring: never cut (owner, build 165)
  if (const char *dir = getenv("ARSONIST_PACKS")) {
    auto packs = arsonistLoadPacks(dir);
    if (packs->guitar) {
      double worst = 1;
      for (uint32_t sd : {11u, 23u, 37u, 51u}) {
        ArsonistState a;arsBlank(a, sd);a.style = AsMire;arsDrawSong(a, sd, true);a.loop = true;
        int g = -1;for (int t = 0; t < ArsonistTracks; ++t) if (a.track[size_t(t)].engine == AeRhythm && g < 0) g = t;
        if (g < 0) continue;
        for (int t = 0; t < ArsonistTracks; ++t) if (t != g) a.track[size_t(t)].engine = AeOff;
        for (auto &t : a.track) { t.delay = 0;t.reverb = 0; }
        ArsonistAudio au;au.setPacks(packs);au.activate(true);std::vector<float> blk(512);
        a.playing = true;au.submit(a);
        float before = 0;for (int k = 0; k < 44100 * 4 / 256; ++k) { au.render(blk.data(), 256); if (k > 44100 * 3 / 256) for (float x : blk) before = std::max(before, std::fabs(x)); }
        a.track[size_t(g)].playing = false;++a.revision;au.submit(a);
        for (int k = 0; k < 44100 / 4 / 256; ++k) au.render(blk.data(), 256);   // a quarter second on
        float after = 0;for (int k = 0; k < 44100 / 4 / 256; ++k) { au.render(blk.data(), 256); for (float x : blk) after = std::max(after, std::fabs(x)); }
        printf("seed %u: the guitar 0.25-0.5 s after it stopped: %.1f dB of its playing\n", sd, 20 * std::log10(std::max(1e-9f, after) / std::max(1e-9f, before)));
        worst = std::min(worst, double(after / std::max(1e-9f, before)));
      }
      check(worst > 0.03, "a member stopped: its strings ring on (no cut)");
      // a snapshot on the bar whose part leaves the guitar out: the strings ring past the bar line, never silenced
      double worstCue = 1;
      for (uint32_t sd : {11u, 23u, 37u, 51u}) {
        ArsonistState a;arsBlank(a, sd);a.style = AsMire;arsDrawSong(a, sd, true);a.loop = true;a.song[0].repeats = 8;
        int g = -1;for (int t = 0; t < ArsonistTracks; ++t) if (a.track[size_t(t)].engine == AeRhythm && g < 0) g = t;
        if (g < 0 || a.sections() < 2) continue;
        for (int t = 0; t < ArsonistTracks; ++t) if (t != g) a.track[size_t(t)].engine = AeOff;
        for (auto &t : a.track) { t.delay = 0;t.reverb = 0; }
        ArsonistAudio au;au.setPacks(packs);au.activate(true);std::vector<float> blk(512);ArsonistState r = a;
        a.playing = true;au.submit(a);
        for (int k = 0; k < 44100 * 3 / 256; ++k) au.render(blk.data(), 256);
        ArsonistState b = a;const int other = b.song[1].riff;b.riff[size_t(other)].lineup &= ~uint32_t(1u << g);
        b.loopRiff = true;b.riffSelected = other;b.cueSection = 1;++b.cue;b.cueAtBar = true;++b.revision;au.submit(b);
        float before = 0;int k = 0;
        for (; k < 44100 * 4 / 256; ++k) { au.render(blk.data(), 256);au.report(r); if (r.nowSection == 1) break; for (float x : blk) before = std::max(before, std::fabs(x)); }
        check(r.nowSection == 1, "the snapshot's part came in");
        for (int j = 0; j < 44100 / 4 / 256; ++j) au.render(blk.data(), 256);
        float after = 0;for (int j = 0; j < 44100 / 4 / 256; ++j) { au.render(blk.data(), 256); for (float x : blk) after = std::max(after, std::fabs(x)); }
        printf("seed %u: a snapshot without the guitar, 0.25-0.5 s past its bar: %.1f dB\n", sd, 20 * std::log10(std::max(1e-9f, after) / std::max(1e-9f, before)));
        worstCue = std::min(worstCue, double(after / std::max(1e-9f, before)));
      }
      check(worstCue > 0.03, "a snapshot's change: the strings ring past the bar (no cut)");
    }
  }
  // ---- a snapshot recalled while playing waits for the bar playing to end
  {
    ArsonistState a;arsBlank(a, 4242);arsAddPart(a, 1, AfBlast, 5);a.playing = true;a.loop = true;
    a.song[0].repeats = 8;
    ArsonistAudio au;au.activate(true);au.submit(a);
    std::vector<float> buf(256 * 2);
    ArsonistState r = a;
    for (int k = 0; k < 40; ++k) au.render(buf.data(), 256);   // into the intro's first bar
    au.report(r);
    const double barSteps = a.riff[size_t(a.song[0].riff)].beats * 4.0;
    check(r.nowSection == 0 && r.nowStep > 0.5 && r.nowStep < barSteps - 1, "playing the intro's first bar");
    ArsonistState b = a;b.loopRiff = true;b.riffSelected = b.song[1].riff;b.cueSection = 1;++b.cue;b.cueAtBar = true;++b.revision;
    au.submit(b);
    au.render(buf.data(), 256);au.report(r);
    check(r.nowSection == 0, "recalled: the bar plays on");
    bool moved = false;double before = 0;
    for (int k = 0; k < 3000 && !moved; ++k) { au.report(r); before = r.nowStep; au.render(buf.data(), 256); au.report(r); moved = r.nowSection == 1; }
    check(moved, "and the snapshot's part comes in");
    check(before > barSteps - 0.5, "at the bar's end");
    ArsonistState c = b;c.cueSection = 0;++c.cue;c.cueAtBar = false;++c.revision;
    au.submit(c);au.render(buf.data(), 256);au.report(r);
    check(r.nowSection == 0, "a cue not at the bar jumps at once");
  }
  // ---- The Brick has no CANCEL: L2 (BACK) closes the SONG's lineup first, then leaves for the BAND; the MIXER's
  // edit ends first
  {
    Editor e;e.openArsonist();auto &g = *e.arsonist;
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistSong, "A: the SONG");
    e.action(Action::Enter);check(g.lineupOpen, "ENTER: the lineup");
    e.action(Action::Back);check(!g.lineupOpen && e.page == Page::ArsonistSong, "L2 closes the lineup");
    e.action(Action::Back);check(e.page == Page::ArsonistBand && !g.lineupOpen, "L2 again: the BAND");
    e.action(Action::Mixer);e.action(Action::Enter);check(e.page == Page::ArsonistMixer && g.mixerEdit, "the MIXER, editing");
    e.action(Action::Back);check(e.page == Page::ArsonistMixer && !g.mixerEdit, "L2 ends the edit");
    e.action(Action::Back);check(e.page == Page::ArsonistBand, "L2 again: the BAND");
  }
  // ---- (owner) a song playing, left for the BAND and back: the BAND shows the part playing and follows
  // it; leaving the SONG never moves playback (the part chosen while stopped plays no part in it)
  {
    Editor e;e.openArsonist();auto &g = *e.arsonist;
    arsAddPart(g, 1, AfBlast, 5);arsAddPart(g, 2, AfBlast, 6);
    for (int k = 0; k < 3; ++k) g.song[size_t(k)].repeats = 1;
    check(g.sections() == 3 && g.song[1].riff != g.song[0].riff && g.song[2].riff != g.song[1].riff, "three parts, each its own");
    ArsonistAudio au;au.setPacks(arsonistLoadPacks("/nonexistent-arsonist-packs"));ArsonistFeed f;
    std::vector<float> block(512);
    auto run = [&](int chunks) { for (int k = 0; k < chunks; ++k) { arsonistFeed(au, g, f); au.render(block.data(), 256); au.report(g); } };
    auto until = [&](int section) { for (int k = 0; k < 44100 * 60 / 256 && g.nowSection != section; ++k) run(1); return g.nowSection == section; };
    // stopped: the last part chosen is the third (what the BAND showed before)
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistSong, "the SONG page");
    e.action(Action::Down);e.action(Action::Down);check(g.songRow == 2, "stopped: the third part chosen");
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistBand && arsRiffShown(g) == g.song[2].riff, "stopped: the BAND shows the part chosen");
    // the song from its start, on the SONG page
    e.action(Action::ColumnSettings);e.action(Action::Up);e.action(Action::Up);check(g.songRow == 0, "the first part");
    e.action(Action::Play);check(g.playing && !g.loopRiff && g.cueSection == 0, "PLAY on the SONG: the song from the first part");
    run(4);check(until(1), "the song reaches the second part");
    run(20);
    // to the BAND (and the MIXER, and back): the playing part shown, playback where it was
    const uint32_t cue = g.cue;const int section = g.nowSection;const double step = g.nowStep;
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistBand, "A: the BAND");
    check(!g.loopRiff && g.cue == cue, "the BAND: no cue, the song plays on");
    check(arsRiffShown(g) == g.song[1].riff, "the BAND shows the part playing, not the one chosen before");
    run(4);check(g.nowSection == section && g.nowStep > step, "the play position carries on");
    e.action(Action::Mixer);e.action(Action::Mixer);check(e.page == Page::ArsonistBand && !g.loopRiff && g.cue == cue, "the MIXER and back: still no cue");
    check(until(2), "the song moves on to the third part");
    check(arsRiffShown(g) == g.song[2].riff, "and the BAND follows it");
    e.action(Action::Play);check(!g.playing && g.songRow == 2 && arsRiffShown(g) == g.song[2].riff, "STOP on the BAND: the part it stopped in stays shown");
  }
  // ---- the master DELAY and REVERB (GRANOLA's, in SESSION SETTINGS) and each member's sends (TRACK SETTINGS); seeds
  // leave every send at 0 (owner, builds 149-150)
  {
    for (int st = 0; st < ArsonistStyles; ++st)
      for (uint32_t sd = 1; sd <= 3; ++sd) {
        ArsonistState a;a.style = st;arsDrawSong(a, sd * 6151 + uint32_t(st));
        for (int t = 0; t < ArsonistTracks; ++t) { arsDrawSound(a, t, sd * 31 + uint32_t(t)); check(a.track[size_t(t)].reverb == 0 && a.track[size_t(t)].delay == 0, "seeds: no sends"); }
      }
    bool delaySend = false, reverbSend = false;
    for (int k = 0; k < ArsSettings; ++k) { const std::string n = arsSettingName(k); delaySend |= n == "DELAY SEND"; reverbSend |= n == "REVERB SEND"; }
    check(delaySend && reverbSend, "TRACK SETTINGS: DELAY SEND and REVERB SEND");
    ArsTrack t;arsSettingStep(t, AsReverb, 1, false);arsSettingStep(t, AsDelay, 1, true);
    check(t.reverb > 0 && t.delay > t.reverb, "the sends step (SHIFT coarse)");
    check(std::string(arsSettingsTabName(AstDelay)) == "DELAY" && std::string(arsSettingsTabName(AstReverb)) == "REVERB", "SESSION SETTINGS: DELAY and REVERB tabs");
    ArsonistState a;const GranolaFx was = a.fx;
    for (int row = 0; row < arsSettingsTabFields(AstDelay); ++row) arsSessionSettingStep(a, arsSettingsTabField(AstDelay, row), 1, false);
    for (int row = 0; row < arsSettingsTabFields(AstReverb); ++row) arsSessionSettingStep(a, arsSettingsTabField(AstReverb, row), -1, false);
    check(a.fx.delayTime != was.delayTime && a.fx.delayLevel != was.delayLevel && a.fx.reverbDecay != was.reverbDecay && a.fx.reverbLevel != was.reverbLevel, "every DELAY and REVERB row moves its setting");
    check(arsSessionSettingText(a, AxsReverbDecay) == granolaFxValue(a.fx, GtReverb, 0) && std::string(arsSessionSettingName(AxsDelayTime)) == "TIME", "shown as GRANOLA shows them");
    check(!a.fx.compOn && arsSettingsTabFields(AstComp) == 7 && arsSessionSettingText(a, AxsCompOn) == "OFF", "the COMPRESSOR starts off");
    arsSessionSettingStep(a, AxsCompOn, 1, false);for (int k = 0; k < McGeneral; ++k) arsSessionSettingStep(a, AxsCompProfile, 1, false);
    check(a.fx.compOn && arsSessionSettingText(a, AxsCompProfile) == "BAND", "its own profiles after the general ones");
    // Heard: a member's REVERB SEND leaves a tail after STOP; without sends the band stops dry.
    auto tailAfterStop = [](float send) {
      ArsonistState s;s.style = AsRust;arsDrawSong(s, 99);
      for (auto &x : s.track) { x.solo = false; x.reverb = 0; x.delay = 0; }
      int fm = -1;for (int k = 0; k < ArsonistTracks; ++k) if (s.track[size_t(k)].engine == AeFmDrums) fm = k;
      if (fm < 0) return -1.f;
      s.track[size_t(fm)].solo = true;s.track[size_t(fm)].reverb = send;s.fx.reverbDecay = 80;
      ArsonistAudio au;au.setPacks(arsonistLoadPacks("/nonexistent"));
      std::vector<float> blk(512);
      s.playing = true;au.submit(s);for (int k = 0; k < 44100 * 4 / 256; ++k) au.render(blk.data(), 256);
      s.playing = false;au.submit(s);for (int k = 0; k < 44100 / 256; ++k) au.render(blk.data(), 256);
      float pk = 0;for (int k = 0; k < 44100 / 2 / 256; ++k) { au.render(blk.data(), 256); for (float v : blk) pk = std::max(pk, std::fabs(v)); }
      return pk;
    };
    const float wet = tailAfterStop(0.8f), dry = tailAfterStop(0.f);
    check(wet > 1e-3f && dry < wet * 0.01f, "a REVERB SEND rings on after STOP; no send, no tail");
  }
  // ---- genres: styles grouped, bands drawn per genre, industrial mechanical
  {
    int seen = 0;
    for (int g = 0; g < ArsonistGenres; ++g)
      for (int k = 0; k < arsonistGenreStyles(g); ++k) {
        const int st = arsonistGenreStyle(g, k);
        check(arsonistGenreOf(st) == g && arsonistStyleInGenre(st) == k, "a style in its genre, in its place");
        seen |= 1 << st;
      }
    check(seen == (1 << ArsonistStyles) - 1, "every style in a genre");
    for (int st : {AsFoundry, AsPiston, AsRust})
      for (uint32_t sd = 1; sd <= 12; ++sd) {
        ArsonistState a;a.style = st;arsDrawSong(a, sd * 7919);
        int leads = 0, fm = 0;
        for (const auto &t : a.track) {
          check(t.engine != AeOrchestra, "industrial: no orchestra");
          leads += t.engine == AeLead;fm += t.engine == AeFmDrums;
        }
        check(leads <= 1 && fm == 1, "industrial: a lead at most, the FM machine a member");
        for (const auto &rf : a.riff) {
          if (!rf.drawn || rf.feel == AfIntro) continue;
          for (int t = 0; t < ArsonistTracks; ++t)
            if (a.track[size_t(t)].engine == AeRhythm) { const int k = rf.part[size_t(t)].kind; check(k == ApChug || k == ApStaccato || k == ApDrone, "industrial: the guitars chug, chopped"); }
        }
      }
    // Industrial's synths: quirky noises, not arpeggios (owner, build 149); the FM machine ornaments off the beat.
    {
      int synthParts = 0, arps = 0, songs = 0, noisy = 0, ornamented = 0;
      for (int st : {AsFoundry, AsPiston, AsRust})
        for (uint32_t sd = 1; sd <= 16; ++sd) {
          ArsonistState a;a.style = st;arsDrawSong(a, sd * 104723 + uint32_t(st));
          ++songs;bool noise = false, orn = false;
          for (const auto &rf : a.riff) {
            if (!rf.drawn) continue;
            for (int t = 0; t < ArsonistTracks; ++t) {
              const int e = a.track[size_t(t)].engine, k = rf.part[size_t(t)].kind;
              if (e == AeVap || e == AeHive || e == AeObrador || e == AeOrchestra) { ++synthParts; arps += k == ApTwirl || k == ApArp; noise |= k == ApNoise; }
              if (e == AeFmDrums) for (const auto &n : rf.part[size_t(t)].notes) orn |= (n.note == AdChina || n.note == AdTom1 || n.note == AdRim) && int(n.start) % 2 == 1;
            }
          }
          noisy += noise;ornamented += orn;
        }
      std::printf("industrial: %d of %d synth parts arpeggios, %d of %d songs with noises, %d ornamented\n", arps, synthParts, noisy, songs, ornamented);
      check(arps * 100 <= synthParts * 12, "industrial: arpeggios now and then, not everywhere");
      check(noisy * 10 >= songs * 7, "industrial: quirky noises in most songs");
      check(ornamented * 10 >= songs * 7, "industrial: the FM machine ornaments");
      // Every VAP recipe falls silent once its note is over (a voice left ringing is the faint whistle after STOP).
      for (int k = 0; k < arsVapRecipes(); ++k) {
        ArsVap *v = arsVapNew(k, 1234);float buf[64];
        arsVapNote(v, 0, 22050, 64, 120);
        for (int b = 0; b < 44100 * 3 / 32; ++b) arsVapBlock(v, buf);
        float tailPeak = 0;
        for (int b = 0; b < 44100 * 2 / 32; ++b) { arsVapBlock(v, buf); for (float x : buf) tailPeak = std::max(tailPeak, std::fabs(x)); }
        arsVapFree(v);
        if (tailPeak > 1e-6f) std::printf("VAP %s rings on after its note: %.1f dB\n", arsVapRecipeName(k), 20 * std::log10(tailPeak));
        check(tailPeak <= 1e-6f, "a VAP falls silent after its note");
      }
      for (int k = 0; k < arsVapRecipes(); ++k) {
        if (arsVapRecipeRole(k) != AvNoise) continue;
        ArsVap *v = arsVapNew(k, 77);float buf[64], peak = 0;bool finite = true;
        arsVapNote(v, 0, 4000, 52, 110);
        for (int b = 0; b < 200; ++b) { arsVapBlock(v, buf); for (float x : buf) { finite &= std::isfinite(x); peak = std::max(peak, std::fabs(x)); } }
        arsVapFree(v);
        check(finite && peak > 0.01f && peak < 4.f, "a VAP noise sounds");
      }
    }
    for (uint32_t sd = 1; sd <= 8; ++sd) { ArsonistState a;a.style = AsMotor;arsDrawSong(a, sd * 104729); int o = 0; for (const auto &t : a.track) o += t.engine == AeOrchestra && t.recipe == AoOrgan; check(o >= 1, "krautrock: the organ"); }
    // GENRE stepped in SESSION SETTINGS: its first style, the band re-voiced, the song's parts kept
    ArsonistState a;arsBlank(a, 77);arsAddPart(a, 1, AfBlast, 3);
    const int parts = a.sections(), feel = a.riff[size_t(a.song[1].riff)].feel;
    do arsSessionSettingStep(a, AxsGenre, 1, false); while (arsonistGenreOf(a.style) != AgIndustrial);
    check(a.style == arsonistGenreStyle(AgIndustrial, 0) && a.sections() == parts && a.riff[size_t(a.song[1].riff)].feel == feel, "GENRE: its first style, the parts kept in their types");
    bool fmIn = false;for (const auto &t : a.track) fmIn |= t.engine == AeFmDrums;
    check(fmIn, "GENRE: the band re-voiced (the FM machine joins)");
  }
  // ---- the KEY: every part drawn in it, moved into a new one, random keys in the genre's scales
  {
    auto inKey = [](const ArsonistState &a) {
      int in = 0, all = 0;
      for (const auto &rf : a.riff) {
        if (!rf.drawn) continue;
        for (int t = 0; t < ArsonistTracks; ++t) {
          const int e = a.track[size_t(t)].engine;
          if (arsDrumEngine(e) || e == AeOff) continue;
          for (const auto &n : rf.part[size_t(t)].notes) { ++all; in += arsInScale(arsWrittenRoot(a), a.keyScale, n.note + ((n.flags & AfBend) ? 0 : 0)); }
        }
      }
      return all ? double(in) / all : 1.0;
    };
    auto fretted = [](const ArsonistState &a) {
      for (const auto &rf : a.riff) for (int t = 0; t < ArsonistTracks; ++t) {
        const int e = a.track[size_t(t)].engine;
        for (const auto &n : rf.part[size_t(t)].notes) {
          if (n.string < 0) continue;
          if (e == AeRhythm || e == AeLead) { if (n.note != ArsGuitarOpen[n.string] + n.fret || n.fret < 0 || n.fret > ArsFrets) return false; }
          if (e == AeBass) { if (n.note != ArsBassOpen[n.string] + n.fret) return false; }
        }
      }
      return true;
    };
    for (uint32_t sd = 1; sd <= 10; ++sd) {
      ArsonistState a;arsBlank(a, sd * 31);
      for (int k = 0; k < 4; ++k) arsAddPart(a, a.sections(), -1, sd * 100 + uint32_t(k));
      check(inKey(a) >= 0.8, "the parts drawn in the session's key");
      const double before = inKey(a);
      arsSetKey(a, (a.keyRoot + 5) % 12, (sd % 2) ? 12 : 9);   // (BLUES, MIXOLYDIAN)
      for (const auto &rf : a.riff) if (rf.drawn) check(rf.root == arsWrittenRoot(a) && rf.scale == a.keyScale, "a new key: every riff in it");
      check(inKey(a) >= std::min(before, 0.8) - 0.05, "a new key: the notes moved into it");
      check(fretted(a), "a new key: guitars and bass refingered");
      const auto keep = a.riff;const int root = a.keyRoot, wasShift = arsonistTuningShift(a.tuning);
      arsSessionSettingStep(a, AxsTuning, 1, false);
      const int want = ((root + arsonistTuningShift(a.tuning) - wasShift) % 12 + 12) % 12;
      bool same = true;for (int k = 0; k < ArsonistRiffs; ++k) for (int t = 0; t < ArsonistTracks; ++t) same &= keep[size_t(k)].part[size_t(t)] == a.riff[size_t(k)].part[size_t(t)];
      check(same && a.keyRoot == want, "TUNING: the riffs kept, the key moves with the strings");
      ArsonistState b = a;arsRandomKey(b, sd);
      check(b.keyRoot >= 0 && b.keyRoot < 12 && b.keyScale >= 0 && b.keyScale < Scales, "a random key");
    }
    std::set<int> scales;
    for (uint32_t sd = 1; sd <= 40; ++sd) { ArsonistState a;a.style = AsHunger;arsRandomKey(a, sd); scales.insert(a.keyScale); }
    check(!scales.count(3) && !scales.count(11) && scales.size() >= 3, "black metal's random keys: dark scales, several");
  }
  // ---- X held: a new part in the part's type, clearly not the one before (every feel, the drums too)
  {
    auto diff = [](const ArsPart &a, const ArsPart &b) {
      std::set<std::pair<int, int>> x, y;
      for (const auto &n : a.notes) x.insert({int(std::lround(n.start * 2)), n.note});
      for (const auto &n : b.notes) y.insert({int(std::lround(n.start * 2)), n.note});
      int both = 0;for (const auto &k : x) both += int(y.count(k));
      const int all = int(x.size() + y.size()) - both;
      return all ? double(all - both) / all : 0.0;
    };
    int weak = 0, n = 0;
    for (int feel = 0; feel < ArsFeels; ++feel)
      for (uint32_t sd = 1; sd <= 4; ++sd) {
        ArsonistState a;arsBlank(a, sd * 101 + uint32_t(feel));
        arsDrawPartType(a, 0, feel, sd * 7 + uint32_t(feel));
        for (int t = 0; t < ArsonistTracks; ++t) {
          const int e = a.track[size_t(t)].engine;
          if (e == AeOff) continue;
          const ArsPart was = a.riff[0].part[size_t(t)];
          if (was.notes.empty()) continue;
          arsDrawPart(a, 0, t, sd * 13 + uint32_t(t));
          const ArsPart &now = a.riff[0].part[size_t(t)];
          ++n;
          if (diff(now, was) < 0.3) { ++weak; if (arsDrumEngine(e)) check(false, std::string("X held: drums clearly changed in ") + arsonistPartName(was.kind)); }
          if (arsDrumEngine(e)) check(now.kind == was.kind, "X held: the drums keep the type");
        }
      }
    printf("X held: %d of %d parts barely changed\n", weak, n);
    check(weak * 10 <= n, "X held: nearly every part clearly changed");
  }
  // ---- SHIFT + B held on the BAND page: any part for the member, the drums at their own pace
  {
    std::set<int> kinds;int fast = 0, tries = 0;
    for (uint32_t sd = 1; sd <= 30; ++sd) {
      ArsonistState a;arsBlank(a, sd);
      const int r = a.song[0].riff;const ArsRiff before = a.riff[size_t(r)];
      int drums = -1;for (int t = 0; t < ArsonistTracks; ++t) if (arsDrumEngine(a.track[size_t(t)].engine)) { drums = t; break; }
      check(drums >= 0, "a band with drums");
      arsDrawAnyPart(a, r, drums, sd * 7);
      const ArsRiff &rf = a.riff[size_t(r)];const ArsPart &p = rf.part[size_t(drums)];
      kinds.insert(p.kind);++tries;
      if (p.speed > 1) ++fast;
      check(p.speed == .5f || p.speed == 1 || p.speed == 2 || p.speed == 4, "a speed of 0.5, 1, 2 or 4");
      check(rf.tempo * p.speed >= 40 && rf.tempo * p.speed <= 300 * 1.01f, "the drums' tempo in range");
      for (size_t i = 0; i < p.notes.size(); ++i) {
        check(p.notes[i].start >= 0 && p.notes[i].start < rf.steps(), "any part: notes inside the riff");
        if (i) check(p.notes[i - 1].start <= p.notes[i].start, "any part: notes in order");
      }
      check(rf.tempo == before.tempo && rf.bars == before.bars, "the part's tempo and length kept");
      for (int t = 0; t < ArsonistTracks; ++t) if (t != drums) check(rf.part[size_t(t)] == before.part[size_t(t)], "the other members untouched");
      check(rf.lineup >> drums & 1, "the member brought into the part");
      check(!arsPartText(p).empty(), "a name");
      const ArsPart was = p;
      arsVaryPart(a, r, drums, sd * 9);
      check(a.riff[size_t(r)].part[size_t(drums)].kind == was.kind && a.riff[size_t(r)].part[size_t(drums)].speed == was.speed, "a variation keeps the feel and the pace");
      for (int t = 0; t < ArsonistTracks; ++t) {
        const int e = a.track[size_t(t)].engine;
        if (e == AeOff || arsDrumEngine(e)) continue;
        arsDrawAnyPart(a, r, t, sd * 13 + uint32_t(t));
        kinds.insert(a.riff[size_t(r)].part[size_t(t)].kind);
        check(a.riff[size_t(r)].part[size_t(t)].speed == 1, "only the drums keep their own pace");
      }
    }
    check(fast * 3 >= tries, "over an intro, faster drums often (a blast at 2x)");
    check(kinds.size() >= 12, "any part: many kinds");
    ArsPart x;x.kind = ApTacet;x.speed = 2;check(arsPartText(x).find("2X") != std::string::npos, "the pace in the name");
  }
  // ---- PLAY MODE: OBRADOR and HIVE played LINEAR or GRANULAR (GRANOLA's cloud), drawn so now and then in every genre
  {
    ArsTrack t;t.engine = AeObrador;
    check(arsSettingShown(t, AsPlay) && arsSettingText(t, AsPlay) == "LINEAR", "PLAY MODE under ENGINE: LINEAR");
    const int before = arsUnits(t);
    arsSettingStep(t, AsPlay, 1, false);check(t.granular && arsSettingText(t, AsPlay) == "GRANULAR", "RIGHT: GRANULAR");
    check(arsUnits(t) == before + 1 && std::string(arsUnitName(t, 1)) == "GRAINS" && arsUnitKnobs(t, 1) == ArsGrains, "GRANULAR: a GRAINS panel after the VOICE");
    check(arsKnobName(t, 1, AgrPosition) == "POSITION" && arsKnobName(t, 1, AgrHarmony) == "HARMONY" && arsKnobName(t, 1, AgrDry) == "DRY", "the GRAINS knobs");
    check(arsKnobText(t, 1, AgrSize).find("MS") != std::string::npos || arsKnobText(t, 1, AgrSize) == "1 S", "SIZE as GRANOLA shows it");
    { const float g0 = t.grain[AgrDensity]; arsKnobStep(t, 1, AgrDensity, 1, false); check(t.grain[AgrDensity] > g0, "a GRAINS knob turns"); }
    arsSettingStep(t, AsPlay, -1, false);check(!t.granular && arsUnits(t) == before, "LEFT: LINEAR, no GRAINS");
    ArsTrack d;d.engine = AeDrums;check(!arsSettingShown(d, AsPlay), "no PLAY MODE for the drums");
    ArsTrack v;v.engine = AeVap;check(!arsSettingShown(v, AsPlay), "nor for the VAP");
    // drawn: some OBRADOR and HIVE granular in every genre, each genre its own cloud
    std::array<int, ArsonistGenres> gran{}, all{};
    for (int st = 0; st < ArsonistStyles; ++st)
      for (uint32_t sd = 1; sd <= 12; ++sd) {
        ArsonistState a;a.style = st;arsDrawBand(a, sd * 97 + uint32_t(st));
        for (int k = 0; k < ArsonistTracks; ++k) {
          const auto &x = a.track[size_t(k)];
          if (x.engine != AeObrador && x.engine != AeHive) { check(!x.granular, "only OBRADOR and HIVE granular"); continue; }
          ++all[size_t(arsonistGenreOf(st))];if (x.granular) ++gran[size_t(arsonistGenreOf(st))];
          for (float g : x.grain) check(g >= 0 && g <= 1, "grains in range");
        }
      }
    for (int g = 0; g < ArsonistGenres; ++g) if (all[size_t(g)] >= 6) check(gran[size_t(g)] > 0 && gran[size_t(g)] < all[size_t(g)], "granular now and then in every genre");
    // heard, and gone after STOP
    for (int engine : {AeObrador, AeHive}) {
      ArsonistState a;arsBlank(a, 21);arsAddPart(a, 1, AfDoom, 3);
      a.track[6] = ArsTrack{};arsSetEngine(a, 6, engine, 7);a.track[6].solo = true;a.track[6].granular = true;arsDrawGrains(a, 6, 5);
      a.riff[size_t(a.song[1].riff)].lineup |= 1 << 6;
      a.song[0].repeats = 1;a.playing = true;a.cueSection = 1;++a.cue;
      auto none = arsonistLoadPacks("/nonexistent-arsonist-packs");
      std::vector<float> out;arsonistRenderOffline(a, none, 6, out);
      double sum = 0;bool finite = true;for (float x : out) { sum += double(x) * x; finite &= std::isfinite(x); }
      check(finite && sum / double(out.size()) > 1e-6, std::string(engine == AeObrador ? "OBRADOR" : "HIVE") + " GRANULAR: heard");
      ArsonistAudio au;au.setPacks(none);a.playing = true;au.submit(a);
      std::vector<float> blk(512);double before = 0;for (int k = 0; k < 400; ++k) { au.render(blk.data(), 256); if (k >= 390) for (float x : blk) before = std::max(before, double(std::fabs(x))); }
      a.playing = false;++a.revision;au.submit(a);
      double ring = 0;for (int k = 0; k < 1400; ++k) { au.render(blk.data(), 256); if (k >= 4 && k < 12) for (float x : blk) ring = std::max(ring, double(std::fabs(x))); }   // (8 s: the stop's ring and fade)
      check(ring >= before * 0.1, std::string(engine == AeObrador ? "OBRADOR" : "HIVE") + ": STOP lets it release, never cut");
      double tail = 0;for (int k = 0; k < 200; ++k) { au.render(blk.data(), 256); for (float x : blk) tail = std::max(tail, double(std::fabs(x))); }
      check(tail < 1e-3, std::string(engine == AeObrador ? "OBRADOR" : "HIVE") + " GRANULAR: silent after STOP");
    }
  }
  // ---- (build 154) POST-METAL: odd metres, the cell cycling over the bar, the kick with it
  {
    std::set<std::string> metres;int odd = 0, polys = 0, crossing = 0, mathRiffs = 0, walls = 0;
    for (int st : {AsTide, AsMonolith, AsPrism, AsFracture})
      for (uint32_t sd = 1; sd <= 10; ++sd) {
        ArsonistState a;a.style = st;arsDrawSong(a, sd * 7919 + uint32_t(st));
        check(arsonistGenreOf(st) == AgPostMetal, "post-metal's styles");
        for (const auto &rf : a.riff) {
          if (!rf.drawn) continue;
          check(rf.steps() == rf.bars * rf.beats * rf.unit && (rf.unit == 4 || rf.unit == 2), "a metre: beats of quarters or eighths");
          if (rf.feel == AfMath) check(rf.bar() != 16 && rf.bar() != 12, "MATH: always an odd metre");
          if (rf.bar() != 16 && rf.bar() != 12) { ++odd; metres.insert(arsMeterName(rf)); }
          for (int t = 0; t < ArsonistTracks; ++t) {
            const auto &p = rf.part[size_t(t)];
            for (const auto &n : p.notes) check(n.start >= 0 && n.start < float(rf.steps()), "post-metal: every note in its part");
            mathRiffs += p.kind == ApMathRiff;walls += p.kind == ApWall;
            if (p.kind == ApPolyDrums) {   // the kick crossing the bar: not on the same steps every bar
              ++polys;
              std::set<int> bar0, bar1;
              for (const auto &n : p.notes) if (n.note == AdKick) { const int b = int(n.start) / rf.bar(); if (b == 0) bar0.insert(int(n.start) % rf.bar()); if (b == 1) bar1.insert(int(n.start) % rf.bar()); }
              crossing += bar0 != bar1;
            }
          }
        }
      }
    std::string all;for (const auto &m : metres) all += m + " ";
    printf("post-metal: %d odd parts (%s), %d POLY drums, %d crossing the bar, %d MATH riffs, %d WALLS\n", odd, all.c_str(), polys, crossing, mathRiffs, walls);
    check(odd >= 20 && metres.size() >= 4, "post-metal: odd metres, several of them");
    check(polys >= 5 && crossing * 2 >= polys, "POLY: the kick crosses the bar");
    check(mathRiffs >= 10 && walls >= 5, "post-metal: MATH riffs and WALLS");
    // a TYPE chosen: MATH in an odd metre in any style; its drums accent its groups
    ArsonistState a;arsBlank(a, 5);const int row = arsAddPart(a, 1, AfMath, 77);
    const ArsRiff &rf = a.riff[size_t(a.song[size_t(row)].riff)];
    check(rf.feel == AfMath && rf.bar() != 16 && rf.bar() != 12, "MATH chosen: an odd metre");
    check(arsPartLabel(a, row) == "MATH" && arsMeterName(rf).find('/') != std::string::npos, "MATH's name and metre");
    // played: the transport keeps the odd bar
    a.playing = true;a.cueSection = row;++a.cue;a.loopRiff = true;a.riffSelected = a.song[size_t(row)].riff;
    auto none = arsonistLoadPacks("/nonexistent-arsonist-packs");
    std::vector<float> out;arsonistRenderOffline(a, none, 2, out);
    bool finite = true;for (float x : out) finite &= std::isfinite(x);
    check(finite, "an odd metre plays");
  }
  // ---- (build 154) POST-PUNK: the chiming guitar, the bass up high, the sequence, the chorus and flanger
  {
    std::array<int, ArsPartKinds> kinds{};int chorus = 0, rigs = 0, cleanAmps = 0, guitars = 0;
    for (int st : {AsGrey, AsCrypt, AsStatic, AsSplinter})
      for (uint32_t sd = 1; sd <= 10; ++sd) {
        ArsonistState a;a.style = st;arsDrawSong(a, sd * 104729 + uint32_t(st));
        check(arsonistGenreOf(st) == AgPostPunk, "post-punk's styles");
        for (const auto &rf : a.riff) if (rf.drawn) { check(rf.bar() == 16 || rf.bar() == 12, "post-punk: 4/4 (now and then 3/4)"); for (const auto &p : rf.part) ++kinds[p.kind]; }
        for (const auto &t : a.track) {
          if (t.engine != AeRhythm && t.engine != AeLead && t.engine != AeBass && t.engine != AeObrador && t.engine != AeHive && t.engine != AeVap) continue;
          ++rigs;for (const auto &pd : t.rig.pedal) chorus += pd.kind == RpChorus || pd.kind == RpFlanger;
          if (t.engine == AeRhythm) { ++guitars; cleanAmps += t.rig.ampKnob[RkGain] < 0.35f; }
        }
      }
    printf("post-punk: %d LINE, %d RINGING, %d CHIME, %d SCRATCH, %d HIGH LINE, %d DUB, %d OCTAVES, %d ONE FINGER, %d SEQUENCE, %d DRIVE, %d TOMS, %d COLD; %d chorused of %d rigs, %d of %d guitars clean\n",
           kinds[ApLine], kinds[ApRinging], kinds[ApChime], kinds[ApScratch], kinds[ApBassHigh], kinds[ApBassDub], kinds[ApBassOctaves], kinds[ApOneFinger], kinds[ApSequence], kinds[ApDriveDrums], kinds[ApTomDrums], kinds[ApColdDrums], chorus, rigs, cleanAmps, guitars);
    check(kinds[ApLine] >= 10 && kinds[ApRinging] >= 5 && kinds[ApChime] >= 3 && kinds[ApScratch] >= 3 && kinds[ApBassHigh] >= 5 && kinds[ApBassDub] >= 2 && kinds[ApOneFinger] >= 3, "post-punk's parts");
    // (build 155) no arpeggios following the chords: not the guitars', not the synths' (krautrock's, synth-pop's habit)
    check(kinds[ApArpeggio] + kinds[ApArp] + kinds[ApTwirl] + kinds[ApMotorikDrums] == 0, "post-punk: no arpeggios, no motorik");
    check(kinds[ApDriveDrums] + kinds[ApTomDrums] + kinds[ApColdDrums] >= 20, "post-punk's drums");
    check(chorus * 4 >= rigs && cleanAmps * 2 >= guitars, "post-punk: chorused and clean");
    // the pedals: they change the note and stay finite
    for (int kind : {int(RpChorus), int(RpFlanger)}) {
      RigPatch p;p.amp = RaNone;p.cabMix = 0;p.pedal[0].kind = uint8_t(kind);p.pedal[0].knob = {{0.5f, 0.7f, 0.6f, 0.6f}};
      RigPatch q = p;q.pedal[0].on = false;
      Rig a, b;a.set(p);b.set(q);
      std::vector<float> x(256), ya(256), yb(256);double diff = 0;bool finite = true;
      for (int blk = 0; blk < 40; ++blk) {
        for (int i = 0; i < 256; ++i) x[size_t(i)] = 0.3f * std::sin(float(blk * 256 + i) * 0.031f);
        a.process(x.data(), ya.data(), 256);b.process(x.data(), yb.data(), 256);
        for (int i = 0; i < 256; ++i) { diff += std::fabs(double(ya[size_t(i)] - yb[size_t(i)])); finite &= std::isfinite(ya[size_t(i)]); }
      }
      check(finite && diff > 1.0, std::string(rigPedalName(kind)) + ": the note moved, finite");
    }
  }
  // ---- (build 154) ANY: GENRE and STYLE ANY; each member a style of its own, each part a style of the members'
  {
    ArsonistState a;arsBlank(a, 31);a.style = AsGrey;arsRestyle(a, 3);
    for (int k = 0; k < 40 && a.any < 2; ++k) arsSessionSettingStep(a, AxsGenre, 1, false);
    check(a.any == 2 && arsSessionSettingText(a, AxsGenre) == "ANY" && arsSessionSettingText(a, AxsStyle) == "ANY" && arsStyleTitle(a) == "ANY", "GENRE: after the last, ANY");
    std::set<int> styles, genres;
    for (uint32_t sd = 1; sd <= 6; ++sd) {
      arsDrawBand(a, sd * 13);
      for (int t = 0; t < ArsonistTracks; ++t) if (a.track[size_t(t)].engine != AeOff) { check(a.track[size_t(t)].style >= 0, "ANY: every member a style"); styles.insert(arsTrackStyle(a, t)); genres.insert(arsonistGenreOf(arsTrackStyle(a, t))); }
    }
    check(styles.size() >= 8 && genres.size() >= 4, "GENRE ANY: the members' styles from every genre");
    const int row = arsAddPart(a, 1, -1, 99);const ArsRiff &rf = a.riff[size_t(a.song[size_t(row)].riff)];
    bool member = false;for (int t = 0; t < ArsonistTracks; ++t) member |= a.track[size_t(t)].engine != AeOff && a.track[size_t(t)].style == rf.style;
    check(rf.style >= 0 && member, "ANY: a new part in one of the members' styles");
    check(a.keyScale == a.riff[size_t(a.song[0].riff)].scale && rf.scale == a.keyScale, "ANY: the KEY holds them together");
    { int t = 0;while (a.track[size_t(t)].engine == AeOff) ++t;
      std::set<int> seen;for (uint32_t sd = 1; sd <= 10; ++sd) { arsNewMemberStyle(a, t, sd); seen.insert(a.track[size_t(t)].style); }
      check(seen.size() >= 3, "SHIFT + X under ANY: the member a new style"); }
    // a session keeps ANY, the members' and the parts' styles, the metres
    const std::string root = std::filesystem::temp_directory_path().string() + "/arsonist-any-test";
    std::filesystem::remove_all(root);std::string err;
    arsAddPart(a, 2, AfMath, 5);
    check(saveArsonist(a, root, 1, err), "save ANY: " + err);
    ArsonistState b;check(loadArsonist(b, root, 1, err) && sameSong(a, b), "ANY comes back whole: " + err);
    std::filesystem::remove_all(root);
    // STYLE ANY within the genre: the members' styles all the genre's
    ArsonistState c;arsBlank(c, 8);c.style = AsHunger;arsRestyle(c, 4);
    for (int k = 0; k < 12 && c.any != 1; ++k) arsSessionSettingStep(c, AxsStyle, 1, false);
    check(c.any == 1 && arsSessionSettingText(c, AxsStyle) == "ANY" && arsSessionSettingText(c, AxsGenre) == "BLACK METAL", "STYLE: after the genre's last, ANY");
    for (int t = 0; t < ArsonistTracks; ++t) if (c.track[size_t(t)].engine != AeOff) check(arsonistGenreOf(arsTrackStyle(c, t)) == AgBlack, "STYLE ANY: the genre's styles only");
    arsSessionSettingStep(c, AxsStyle, 1, false);
    check(c.any == 0 && c.style == arsonistGenreStyle(AgBlack, 0), "and round to the genre's first");
    for (int t = 0; t < ArsonistTracks; ++t) check(arsTrackStyle(c, t) == c.style, "ANY off: every member the session's style");
  }
  // ---- FM DRUMS: a member of its own, heard without packs
  {
    ArsonistState a;arsBlank(a, 9);arsAddPart(a, 1, AfMachine, 4);
    a.track[7] = ArsTrack{};arsSetEngine(a, 7, AeFmDrums, 5);a.track[7].solo = true;
    a.song[0].repeats = 1;a.playing = true;a.cueSection = 1;++a.cue;
    auto none = arsonistLoadPacks("/nonexistent-arsonist-packs");
    std::vector<float> out;arsonistRenderOffline(a, none, 4, out);
    double sum = 0;for (float v : out) sum += double(v) * v;
    check(!a.riff[size_t(a.song[1].riff)].part[7].notes.empty(), "FM DRUMS: a part");
    check(sum / double(out.size()) > 1e-5, "FM DRUMS: heard (no packs needed)");
  }
  // ---- (build 163) LFOS: A on the TRACK page, the die over the member's own destinations (never a pitch), the
  // session, and the sound moved (each synth's own parameters, a pedal, PAN) -- finite, and not as it was
  {
    Editor e;e.page = Page::Appliances;e.applianceItem = 7;e.action(Action::Enter);
    auto &g = *e.arsonist;
    arsSetEngine(g, 0, AeObrador, 21);g.selected = 0;
    e.action(Action::Master);check(e.page == Page::ArsonistTrack, "LFOS: the TRACK page");
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistLfo, "A on the TRACK page: the LFOS");
    e.action(Action::ColumnSettings);check(e.page == Page::ArsonistTrack, "A again: the TRACK page");
    check(!g.track[0].hasLfos(), "a new member: no LFOS");
    e.action(Action::LockFxLfos);check(e.notice == "NO LFOS" && !g.track[0].lfoOff, "A held without LFOS: NO LFOS");
    e.action(Action::ColumnSettings);g.lfoRow = 0;
    e.action(Action::Up);check(g.lfoRow == -1, "UP from the first row: the die");
    e.action(Action::Enter);check(g.track[0].hasLfos() && !g.track[0].lfoOff, "ENTER on the die: LFOS drawn");
    e.action(Action::LockFxLfos);check(g.track[0].lfoOff && g.track[0].hasLfos() && e.notice == "LFOS OFF", "A held: LFOS OFF, kept");
    e.action(Action::LockFxLfos);check(!g.track[0].lfoOff && e.notice == "LFOS ON", "A held again: LFOS ON");
    e.action(Action::Cancel);check(e.page == Page::ArsonistTrack, "CANCEL on the LFOS: the TRACK page");
    e.action(Action::LockFxLfos);check(g.track[0].lfoOff, "A held on the TRACK page: LFOS OFF");
    e.action(Action::LockFxLfos);check(!g.track[0].lfoOff, "and ON");
    { const int rr = arsRiffShown(g);const ArsPart was = g.riff[size_t(rr)].part[0];const auto lfos = g.track[0].mod;bool moved = false;
      for (int k = 0; k < 6 && !moved; ++k) { e.action(Action::ShiftDown);e.action(Action::LockFxLfos);e.action(Action::ShiftUp); moved = !(g.riff[size_t(rr)].part[0] == was); }
      check(moved && g.track[0].mod == lfos && !g.track[0].lfoOff, "SHIFT + A held on the TRACK page: still a part of any type, the LFOS untouched"); }
    e.action(Action::ColumnSettings);
    e.action(Action::NextTrack);check(g.lfoTab == 1 && e.page == Page::ArsonistLfo, "F2 on the LFOS: the MATRIX");
    { std::array<int, ArsLfoDests> d{};const int n = arsLfoDests(g.track[0], d);
      g.lfoRow = 0;g.lfoColumn = 2;e.action(Action::Enter);check(g.lfoEdit, "ENTER: the cell edited");
      const int was = g.track[0].mod[size_t(d[0])][2];e.action(Action::Right);
      check(g.track[0].mod[size_t(d[0])][2] == std::min(100, was + 5), "RIGHT: the depth up");
      e.action(Action::Cancel);check(!g.lfoEdit && e.page == Page::ArsonistLfo, "CANCEL: the cell let go");
      for (int k = 0; k < n; ++k) e.action(Action::Down);
      check(g.lfoRow == -1, "DOWN through every destination, round to the die"); }
    { const auto lfos = g.track[0].lfo;e.action(Action::RandomizeColumn);
      bool same = true;for (int k = 0; k < ArsLfos; ++k) same &= lfos[size_t(k)].shape == g.track[0].lfo[size_t(k)].shape;
      check(same && e.notice == "NEW MATRIX", "X held on the MATRIX: the routes alone"); }
    e.action(Action::Back);check(e.page == Page::ArsonistTrack, "BACK on the LFOS: the TRACK page");
    { Canvas c(1024, 768);AudioStats st;e.page = Page::ArsonistLfo;drawUI(c, e, st);g.lfoTab = 0;drawUI(c, e, st);e.page = Page::ArsonistTrack;drawUI(c, e, st); }
    e.action(Action::Home);
  }
  {   // the die: only the member's own destinations, never a pitch; each engine's list
    const char *pitchy[] = {"TUNE", "FINE", "GLIDE", "PITCH", "RATIO", "SYNC", "KEY", "SPREAD", "INHARM", "ALGO", "TRACK"};
    std::set<int> seenHive, seenGuitar;
    for (int engine = 0; engine < ArsonistEngines; ++engine)
      for (uint32_t sd = 1; sd <= 25; ++sd) {
        ArsonistState a;arsBlank(a, 40 + sd);arsSetEngine(a, 1, engine, sd * 31);
        ArsTrack &t = a.track[1];
        if ((engine == AeObrador || engine == AeHive) && sd % 2) t.granular = true;
        check(!t.hasLfos(), "a new member starts without LFOS");
        std::array<int, ArsLfoDests> d{};const int n = arsLfoDests(t, d);
        for (int i = 0; i < n; ++i) {
          const std::string name = arsLfoDestName(t, d[size_t(i)]);
          check(!name.empty(), "every destination named");
          if (d[size_t(i)] < AlPedal1 || d[size_t(i)] > AlPedal6)
            for (const char *p : pitchy) check(name.find(p) == std::string::npos && name != "HARM", std::string(arsonistEngineName(engine)) + ": no pitch destination (" + name + ")");
        }
        uint32_t seed = sd * 7919;arsRandomizeLfos(t, seed);
        int routes = 0;
        for (int dest = 0; dest < ArsLfoDests; ++dest)
          for (int k = 0; k < ArsLfos; ++k) if (const int amt = t.mod[size_t(dest)][size_t(k)]) {
            ++routes;
            check(arsLfoDestValid(t, dest), std::string(arsonistEngineName(engine)) + ": the die routes the member's own destinations only");
            check(std::abs(amt) >= 15 && std::abs(amt) <= 70 && amt % 5 == 0, "a route 15 .. 70 %, in fives");
            check(t.lfo[size_t(k)].shape != GLfoOff, "a route from a running LFO");
            if (engine == AeHive) seenHive.insert(dest);
            if (engine == AeRhythm) seenGuitar.insert(dest);
          }
        if (engine == AeOff) check(n == 0 && routes == 0, "OFF: nothing to move");
        else check(routes >= 1 && routes <= 6, std::string(arsonistEngineName(engine)) + ": one to six routes");
        const bool guitar = engine == AeRhythm || engine == AeLead || engine == AeBass;
        for (int i = 0; i < n; ++i) {
          const int x = d[size_t(i)];
          if (guitar) check(x < AlHvFeedback || x > AlGrDry, "a guitar never reaches a synth's parameter");
          if (engine == AeDrums || engine == AeOrchestra || engine == AeFmDrums) check(x <= AlRoom, "drums, orchestra, FM: the effects alone");
          if (engine == AeHive) check(x < AlObCutoff || x > AlVpNoise, "HIVE: never OBRADOR's or VAP's");
          if (!t.granular) check(x < AlGrPosition, "no cloud, no GRAINS");
        }
        if (engine == AeHive) { bool cut = false;for (int i = 0; i < n; ++i) cut |= d[size_t(i)] == AlHvCutoff; check(cut, "HIVE: its CUTOFF"); }
        if (guitar && t.rig.amp != RaNone) { bool gain = false;for (int i = 0; i < n; ++i) gain |= d[size_t(i)] == AlAmpGain; check(gain, "a guitar: the amp's GAIN"); }
        if (engine == AeDrums) { bool room = false;for (int i = 0; i < n; ++i) room |= d[size_t(i)] == AlRoom; check(room, "DRUMS: ROOM"); }
        uint32_t s2 = seed;arsRandomizeLfoShapes(t, s2);
        for (int dest = 0; dest < ArsLfoDests; ++dest) for (int k = 0; k < ArsLfos; ++k) if (t.mod[size_t(dest)][size_t(k)]) check(t.lfo[size_t(k)].shape != GLfoOff, "new LFOS keep every routed one running");
      }
    check(seenHive.size() >= 10 && seenGuitar.size() >= 6, "the die reaches many destinations");
  }
  {   // the session: the LFOS come back (by destination id), in a snapshot too; an unknown destination skipped
    const std::string root = (std::filesystem::temp_directory_path() / (std::to_string(getpid()) + "-arsonist-lfo-tests")).string();
    std::filesystem::remove_all(root);
    ArsonistState a;arsBlank(a, 515);arsSetEngine(a, 2, AeHive, 3);arsSetEngine(a, 3, AeRhythm, 4);
    uint32_t sd = 99;arsRandomizeLfos(a.track[2], sd);arsRandomizeLfos(a.track[3], sd);a.track[3].lfoOff = true;
    a.track[2].lfoDiv[1] = 9;a.track[2].lfo[3] = GranolaLfo{GLfoDrift, .2f, .35f};a.track[2].mod[AlPan][3] = -100;
    { auto sn = std::make_shared<ArsonistState>(a);sn->track[2].mod[AlHvBlend][0] = 45;a.snap[1] = sn; }
    for (auto &t : a.track) for (auto &l : t.lfo) l.rate = .2f;   // (RATE is the division: Hz is not kept)
    for (auto &t : a.snap[1] ? std::const_pointer_cast<ArsonistState>(a.snap[1])->track : a.track) for (auto &l : t.lfo) l.rate = .2f;
    std::string err;
    check(saveArsonist(a, root, 0, err), "save LFOS: " + err);
    ArsonistState b;check(loadArsonist(b, root, 0, err), "load LFOS: " + err);
    for (int k = 0; k < ArsonistTracks; ++k) check(a.track[size_t(k)] == b.track[size_t(k)], "every member's LFOS come back (" + std::to_string(k + 1) + ")");
    check(b.track[3].lfoOff && b.track[2].mod[AlPan][3] == -100 && b.track[2].lfoDiv[1] == 9 && b.track[2].lfo[3].shape == GLfoDrift, "OFF, a route, a RATE, a SHAPE");
    check(b.snap[1] && b.snap[1]->track[2].mod[AlHvBlend][0] == 45 && b.snap[1]->track[2] == a.snap[1]->track[2], "a snapshot's LFOS come back");
    { std::ofstream(arsonistSessionPath(root, 0), std::ios::app); }
    { std::ifstream in(arsonistSessionPath(root, 0));std::string line, body;
      while (std::getline(in, line)) { if (line == "end") body += "route 2 999 0 50\nroute 2 1 7 50\n"; body += line + "\n"; }
      std::ofstream(arsonistSessionPath(root, 1)) << body; }
    ArsonistState c;check(loadArsonist(c, root, 1, err) && c.track[2] == a.track[2], "a route to a destination unknown here is skipped: " + err);
    std::filesystem::remove_all(root);
  }
  {   // the sound: each synth's own parameters, a synth's pedal, PAN -- finite, and moved
    auto none = arsonistLoadPacks("/nonexistent-arsonist-packs");
    auto render = [&](const ArsonistState &s, std::vector<float> &out, ArsonistState *rep) {
      ArsonistAudio au;au.setPacks(none);ArsonistState st = s;st.playing = false;au.submit(st);
      std::vector<float> blk(512);au.render(blk.data(), 256);
      st.playing = true;au.submit(st);out.clear();
      for (int k = 0; k < 44100 * 3 / 256; ++k) { au.render(blk.data(), 256); out.insert(out.end(), blk.begin(), blk.end()); }
      if (rep) au.report(*rep);
    };
    struct Case { int engine; std::vector<std::pair<int, int>> routes; const char *what; };
    const std::vector<Case> cases = {
        {AeObrador, {{AlObCutoff, 100}, {AlObResonance, 60}, {AlObMorph, -80}}, "OBRADOR's filter"},
        {AeHive, {{AlHvCutoff, 100}, {AlHvBlend, 80}, {AlHvModA, -100}}, "HIVE's sound"},
        {AeVap, {{AlVpCutoff, 100}, {AlVpMix, 80}, {AlVpShape1, -100}}, "VAP's sound"},
        {AeObrador, {{AlPedal1, 100}}, "a synth's pedal (the rig)"},
        {AeVap, {{AlPan, 100}, {AlDelay, 60}}, "PAN and DELAY SEND"},
    };
    for (const auto &cs : cases) {
      ArsonistState a;arsBlank(a, 2024);a.style = AsVoid;
      for (int t = 0; t < ArsonistTracks; ++t) a.track[size_t(t)].engine = AeOff;
      arsSetEngine(a, 0, cs.engine, 17);
      const int rr = a.song[0].riff;a.riff[size_t(rr)].lineup = 0xff;
      for (uint32_t k = 0; k < 8 && a.riff[size_t(rr)].part[0].notes.empty(); ++k) arsDrawPart(a, rr, 0, 300 + k);
      a.track[0].delay = a.track[0].reverb = 0;a.track[0].pan = 0;
      if (cs.routes[0].first == AlPedal1) { a.track[0].rig.pedal[0] = RigPedal{RpEq, true, {{.5f, .5f, .5f, .5f}}}; for (int k = 1; k < RigPedals; ++k) a.track[0].rig.pedal[size_t(k)].on = false; }
      a.loopRiff = true;a.riffSelected = rr;
      std::vector<float> plain, again, moved;
      render(a, plain, nullptr);render(a, again, nullptr);
      check(!a.riff[size_t(rr)].part[0].notes.empty(), std::string(cs.what) + ": a part to play");
      a.track[0].lfo[0] = GranolaLfo{GLfoSine, .2f, 0};a.track[0].lfoDiv[0] = 9;   // (an eighth: it moves within a second)
      for (auto r : cs.routes) a.track[0].mod[size_t(r.first)][0] = int8_t(r.second);
      ArsonistState rep = a;
      render(a, moved, &rep);
      double energy = 0, diff = 0, same = 0;bool finite = true;
      for (size_t i = 0; i < plain.size(); ++i) { energy += double(plain[i]) * plain[i]; diff += std::fabs(double(moved[i] - plain[i])); same += std::fabs(double(again[i] - plain[i])); finite &= std::isfinite(moved[i]); }
      std::printf("LFOS %s: energy %.3g, moved by %.3g (unmoved twice: %.3g)\n", cs.what, energy, diff, same);
      check(energy > 1e-4, std::string(cs.what) + ": it plays");
      check(finite, std::string(cs.what) + ": finite");
      check(same < 1e-6 * (1 + diff), std::string(cs.what) + ": the same state renders the same");
      check(diff > 1e-3 * plain.size() / 1000, std::string(cs.what) + ": the LFOS move the sound");
      check(std::fabs(rep.lfoNow[0][0]) > 1e-6f && std::fabs(rep.lfoNow[0][0]) <= 1 && rep.lfoNow[0][1] == 0, "the LFO's value reported (an LFO OFF: 0)");
      a.track[0].lfoOff = true;std::vector<float> off;render(a, off, nullptr);
      double offDiff = 0;for (size_t i = 0; i < plain.size(); ++i) offDiff += std::fabs(double(off[i] - plain[i]));
      check(offDiff <= same + 1e-6, std::string(cs.what) + ": LFOS OFF, the sound as it was");
    }
    if (const char *dir = getenv("ARSONIST_PACKS")) {   // a guitar (its amp and cabinet) and the drums' ROOM, with the packs
      auto packs = arsonistLoadPacks(dir);
      for (int engine : {AeRhythm, AeDrums}) {
        ArsonistState a;arsBlank(a, 77);for (int t = 0; t < ArsonistTracks; ++t) a.track[size_t(t)].engine = AeOff;
        arsSetEngine(a, 0, engine, 5);const int rr = a.song[0].riff;a.riff[size_t(rr)].lineup = 0xff;a.loopRiff = true;a.riffSelected = rr;
        for (uint32_t k = 0; k < 8 && a.riff[size_t(rr)].part[0].notes.empty(); ++k) arsDrawPart(a, rr, 0, 300 + k);
        std::vector<float> plain, moved;arsonistRenderOffline(a, packs, 3, plain);
        a.track[0].lfo[0] = GranolaLfo{GLfoSine, .2f, 0};a.track[0].lfoDiv[0] = 9;
        if (engine == AeDrums) a.track[0].mod[AlRoom][0] = 100; else { a.track[0].mod[AlAmpGain][0] = 100; a.track[0].mod[AlHighCut][0] = -100; }
        arsonistRenderOffline(a, packs, 3, moved);
        double diff = 0;bool finite = true;for (size_t i = 0; i < std::min(plain.size(), moved.size()); ++i) { diff += std::fabs(double(moved[i] - plain[i])); finite &= std::isfinite(moved[i]); }
        check(finite && diff > 1e-3, std::string(arsonistEngineName(engine)) + ": the LFOS move it, finite");
      }
    }
  }
  printf("arsonist tests passed\n");
  return 0;
}
