// SPDX-License-Identifier: GPL-3.0-or-later
// ARSONIST's session files (arsonist.hpp). Plain text, one fact a line, each led by its word, written to a temporary
// file and renamed into place, so a session on the card is always whole. A line a reader does not know is skipped (a
// newer build's), a value out of range is clamped.
#include "arsonist.hpp"
#include "arsonist_gen.hpp"
#include "core.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
namespace amalthea {
namespace {
constexpr const char *Magic = "AMALTHEA ARSONIST 1";
float c01(float v) { return std::clamp(v, 0.f, 1.f); }
} // namespace

std::string arsonistSessionPath(const std::string &root, int slot) { char b[32]; std::snprintf(b, sizeof b, "/slot-%02d.arsonist", slot + 1); return root + b; }

namespace {
// The music and the sounds (a session's, a snapshot's).
void writeBody(std::ostream &o, const ArsonistState &s) {
    o << "key " << s.keyRoot << ' ' << s.keyScale << '\n';
    o << "fx";
    for (int v : {s.fx.delayTime, s.fx.delayFeedback, s.fx.delayTone, s.fx.delayLevel, s.fx.reverbDecay, s.fx.reverbPredelay, s.fx.reverbWidth, s.fx.reverbLow, s.fx.reverbHigh, s.fx.reverbLevel,
                  s.fx.compThreshold, s.fx.compRatio, s.fx.compAttack, s.fx.compRelease, s.fx.compMakeup, int(s.fx.compOn)}) o << ' ' << v;
    o << '\n';
    o << "state " << s.style << ' ' << s.tuning << ' ' << int(s.loop) << ' ' << s.master << ' ' << 0.7f << ' ' << 0.5f << ' ' << s.seed << ' ' << s.riffSelected << ' ' << s.selected << ' ' << s.any << ' ' << s.mode << '\n';
    for (int k = 0; k < ArsonistTracks; ++k) {
      const ArsTrack &t = s.track[size_t(k)];
      o << "track " << k << ' ' << t.engine << ' ' << t.seed << ' ' << int(t.doubled) << ' ' << t.tightness << ' ' << t.dynamics << ' ' << t.mute << ' ' << t.kit << ' ' << t.room << ' ' << t.recipe << ' ' << t.synthSeed
        << ' ' << t.level << ' ' << t.pan << ' ' << t.width << ' ' << t.delay << ' ' << t.reverb << ' ' << int(t.mute_) << ' ' << int(t.solo) << ' ' << int(t.playing);
      o << ' ' << int(t.granular);for (float v : t.grain) o << ' ' << v;   // (build 153: PLAY MODE and the GRAINS)
      o << ' ' << t.style;   // (build 154: ANY, the member's style)
      o << ' ' << t.clock;   // (build 155: CLOCK)
      o << ' ' << int(t.out);   // (build 189: OUT)
      if (t.own) o << " 1";   // (a STYLE of its own, beside the session's; a member without one writes nothing)
      o << '\n';
      const RigPatch &r = t.rig;
      o << "rig " << k << ' ' << int(r.amp) << ' ' << int(r.tube) << ' ' << int(r.stack) << ' ' << int(r.cab) << ' ' << r.cabMix << ' ' << r.lowCut << ' ' << r.highCut << ' ' << r.level;
      for (float v : r.ampKnob) o << ' ' << v;
      for (const auto &p : r.pedal) { o << ' ' << int(p.kind) << ' ' << int(p.on); for (float v : p.knob) o << ' ' << v; }
      o << '\n';
      // (build 163) LFOS: switched off, each LFO's RATE (a division), SHAPE and PHASE; a route a line, by its
      // destination's id (ArsLfoDest: append only), its LFO and depth. A member without any writes none.
      bool any = t.lfoOff;for (const auto &l : t.lfo) any |= l.shape != GLfoOff;
      for (const auto &row : t.mod) for (auto a : row) any |= a != 0;
      if (any) {
        o << "lfo " << k << ' ' << int(t.lfoOff);
        for (int i = 0; i < ArsLfos; ++i) o << ' ' << int(t.lfoDiv[size_t(i)]) << ' ' << int(t.lfo[size_t(i)].shape) << ' ' << t.lfo[size_t(i)].phase;
        o << '\n';
        for (int d = 0; d < ArsLfoDests; ++d)
          for (int i = 0; i < ArsLfos; ++i) if (t.mod[size_t(d)][size_t(i)]) o << "route " << k << ' ' << d << ' ' << i << ' ' << int(t.mod[size_t(d)][size_t(i)]) << '\n';
      }
    }
    for (int k = 0; k < ArsonistRiffs; ++k) {
      const ArsRiff &rf = s.riff[size_t(k)];
      if (!rf.drawn) continue;
      o << "riff " << k << ' ' << rf.seed << ' ' << rf.bars << ' ' << rf.beats << ' ' << rf.tempo << ' ' << rf.feel << ' ' << rf.root << ' ' << rf.scale << ' ' << int(rf.lineup) << ' ' << rf.unit << ' ' << int(rf.style) << '\n';
      for (const auto &c : rf.chords) o << "chord " << c.start << ' ' << c.length << ' ' << int(c.root) << ' ' << int(c.quality) << '\n';
      for (int t = 0; t < ArsonistTracks; ++t) {
        const ArsPart &p = rf.part[size_t(t)];
        o << "part " << t << ' ' << int(p.kind) << ' ' << p.notes.size() << ' ' << p.speed << '\n';
        for (const auto &n : p.notes)
          o << "n " << n.start << ' ' << n.length << ' ' << int(n.note) << ' ' << int(n.vel) << ' ' << int(n.string) << ' ' << int(n.fret) << ' ' << int(n.artic) << ' ' << int(n.flags) << ' ' << int(n.bend) << ' ' << int(n.strum) << '\n';
      }
    }
    for (int k = 0; k < ArsonistArrangement; ++k) {
      const ArsSection &sec = s.song[size_t(k)];
      if (sec.riff < 0) break;
      o << "song " << k << ' ' << int(sec.riff) << ' ' << int(sec.repeats) << ' ' << int(sec.transition) << '\n';
    }
    for (int k = 0; k < s.planSections(); ++k)   // (build 155: MANUAL's song of snapshots)
      o << "plan " << k << ' ' << int(s.plan[size_t(k)].riff) << ' ' << int(s.plan[size_t(k)].repeats) << ' ' << int(s.plan[size_t(k)].transition) << '\n';
}
} // namespace

bool saveArsonist(const ArsonistState &s, const std::string &root, int slot, std::string &error) {
  std::error_code ec;
  std::filesystem::create_directories(root, ec);
  const std::string path = arsonistSessionPath(root, slot), tmp = path + ".tmp";
  {
    std::ofstream o(tmp, std::ios::trunc);
    if (!o) { error = "CANNOT WRITE SESSION"; return false; }
    o.precision(9);   // (every float comes back exactly)
    o << Magic << '\n';
    o << speakerSettingsLine(s.speakers) << '\n';   // SPEAKERS (build 189; the session's, not a snapshot's)
    writeBody(o, s);
    for (int k = 0; k < ArsonistSnapshots; ++k) {   // the SNAPSHOTS, each the whole machine and its part
      if (!s.snap[size_t(k)]) continue;
      o << "snap " << k << ' ' << s.snap[size_t(k)]->songRow << '\n';
      writeBody(o, *s.snap[size_t(k)]);
      o << "snapend\n";
    }
    o << "end\n";
    if (!o) { error = "CANNOT WRITE SESSION"; return false; }
  }
  std::filesystem::rename(tmp, path, ec);
  if (ec) { error = "CANNOT WRITE SESSION"; return false; }
  return true;
}

namespace {
// A body (the music and the sounds) up to `endWord`; snapshots inside it into `snaps` (a session's, not a snapshot's).
bool parseBody(std::istream &in, ArsonistState &s, const std::string &endWord, std::array<std::shared_ptr<const ArsonistState>, ArsonistSnapshots> *snaps) {
  std::string line;
  for (auto &r : s.riff) r = ArsRiff{};
  for (auto &sec : s.song) sec = ArsSection{};
  s.fx.setComp({52, 11, 67, 61, 0});s.fx.compOn = true;   // (before build 274 a compressor of its own, always on: BAND)
  ArsRiff *riff = nullptr;ArsPart *part = nullptr;
  bool ended = false, keyed = false;
  // (sessions before build 148: six tracks, the last two now OFF; their riffs' modes become scales below)
  for (int k = 6; k < ArsonistTracks; ++k) s.track[size_t(k)].engine = AeOff;
  while (std::getline(in, line)) {
    std::istringstream l(line);
    std::string word;l >> word;
    if (word == endWord) { ended = true; break; }
    if (word == "snap" && snaps) {   // a snapshot: its own body, to snapend
      int k = -1, row = 0;l >> k >> row;
      auto t = std::make_shared<ArsonistState>();
      if (!parseBody(in, *t, "snapend", nullptr)) return false;
      t->songRow = std::clamp(row, 0, std::max(0, t->sections() - 1));
      if (k >= 0 && k < ArsonistSnapshots) (*snaps)[size_t(k)] = t;
      continue;
    }
    if (word == "fx") {
      GranolaFx x = s.fx;
      for (int *v : {&x.delayTime, &x.delayFeedback, &x.delayTone, &x.delayLevel, &x.reverbDecay, &x.reverbPredelay, &x.reverbWidth, &x.reverbLow, &x.reverbHigh, &x.reverbLevel}) { l >> *v; *v = std::clamp(*v, 0, 100); }
      if (l) {
        McValues c;int on = 0;   // the COMPRESSOR (build 274)
        if (l >> c.threshold >> c.ratio >> c.attack >> c.release >> c.makeup >> on) {
          for (int *v : {&c.threshold, &c.ratio, &c.attack, &c.release, &c.makeup}) *v = std::clamp(*v, 0, 100);
          x.setComp(c);x.compOn = on == 1;
        }
        s.fx = x;
      }
    } else if (word == "speakers") {
      std::string rest;std::getline(l, rest);speakerSettingsParse(rest, s.speakers);
    } else if (word == "key") {
      l >> s.keyRoot >> s.keyScale;
      s.keyRoot = ((s.keyRoot % 12) + 12) % 12;s.keyScale = std::clamp(s.keyScale, 0, Scales - 1);keyed = true;
    } else if (word == "state") {
      int loop = 1;
      float oldSize = 0, oldTime = 0;   // (the room size and echo time before build 150: the master effects are GRANOLA's now)
      l >> s.style >> s.tuning >> loop >> s.master >> oldSize >> oldTime >> s.seed >> s.riffSelected >> s.selected;
      int any = 0;if (l >> any) s.any = std::clamp(any, 0, 2);   // (build 154)
      int mode = 0;if (l >> mode) s.mode = std::clamp(mode, 0, 1);   // (build 155)
      s.style = std::clamp(s.style, 0, ArsonistStyles - 1);s.tuning = std::clamp(s.tuning, 0, ArsonistTunings - 1);s.loop = loop != 0;
      s.master = c01(s.master);
      s.riffSelected = std::clamp(s.riffSelected, 0, ArsonistRiffs - 1);s.selected = std::clamp(s.selected, 0, ArsonistTracks - 1);
    } else if (word == "track") {
      int k = -1;l >> k;
      if (k < 0 || k >= ArsonistTracks) continue;
      ArsTrack &t = s.track[size_t(k)];
      int doubled = 1, m = 0, solo = 0, playing = 1;
      l >> t.engine >> t.seed >> doubled >> t.tightness >> t.dynamics >> t.mute >> t.kit >> t.room >> t.recipe >> t.synthSeed >> t.level >> t.pan >> t.width >> t.delay >> t.reverb >> m >> solo >> playing;
      t.engine = std::clamp(t.engine, 0, ArsonistEngines - 1);t.doubled = doubled != 0;t.mute_ = m != 0;t.solo = solo != 0;t.playing = playing != 0;
      t.kit = std::clamp(t.kit, 0, ArsonistKits - 1);t.recipe = std::max(0, t.recipe);if (!t.synthSeed) t.synthSeed = 1;
      for (float *v : {&t.tightness, &t.dynamics, &t.mute, &t.room, &t.level, &t.width, &t.delay, &t.reverb}) *v = c01(*v);
      t.pan = std::clamp(t.pan, -1.f, 1.f);
      int gran = 0;
      if (l >> gran) { t.granular = gran != 0; for (float &v : t.grain) { float x = v; if (l >> x) v = c01(x); } }
      int style = -1;if (l >> style) t.style = std::clamp(style, -1, ArsonistStyles - 1);
      int clock = ArsClockOne;if (l >> clock) t.clock = std::clamp(clock, 0, ArsClocks - 1);
      int outV = 0;if (l >> outV) t.out = uint8_t(std::clamp(outV, 0, TrackOutValues - 1));
      int own = 0;if (l >> own) t.own = own != 0;
    } else if (word == "rig") {
      int k = -1;l >> k;
      if (k < 0 || k >= ArsonistTracks) continue;
      RigPatch &r = s.track[size_t(k)].rig;
      int amp = 0, tube = 0, stack = 0, cab = 0;
      l >> amp >> tube >> stack >> cab >> r.cabMix >> r.lowCut >> r.highCut >> r.level;
      r.amp = uint8_t(std::clamp(amp, 0, RigAmpKinds - 1));r.tube = uint8_t(std::clamp(tube, 0, RigTubes - 1));
      r.stack = uint8_t(std::clamp(stack, 0, RigStacks - 1));r.cab = uint8_t(std::clamp(cab, 0, RigCabs - 1));
      r.cabMix = c01(r.cabMix);r.lowCut = c01(r.lowCut);r.highCut = c01(r.highCut);r.level = c01(r.level);
      for (float &v : r.ampKnob) { l >> v; v = c01(v); }
      for (auto &p : r.pedal) {
        int kind = 0, on = 1;l >> kind >> on;
        p.kind = uint8_t(std::clamp(kind, 0, RigPedalKinds - 1));p.on = on != 0;
        for (float &v : p.knob) { l >> v; v = c01(v); }
      }
    } else if (word == "lfo") {   // (build 163)
      int k = -1, off = 0;l >> k >> off;
      if (k < 0 || k >= ArsonistTracks || !l) continue;
      ArsTrack &t = s.track[size_t(k)];
      t.lfoOff = off != 0;
      for (int i = 0; i < ArsLfos; ++i) {
        int div = 2, shape = 0;float phase = 0;
        if (!(l >> div >> shape >> phase)) break;
        t.lfoDiv[size_t(i)] = uint8_t(std::clamp(div, 0, HolosSyncDivisions - 1));
        t.lfo[size_t(i)].shape = uint8_t(std::clamp(shape, 0, GranolaLfoShapes - 1));
        t.lfo[size_t(i)].phase = std::isfinite(phase) ? phase - std::floor(phase) : 0.f;
      }
    } else if (word == "route") {   // (a destination a later build added is skipped)
      int k = -1, d = -1, i = -1, a = 0;l >> k >> d >> i >> a;
      if (!l || k < 0 || k >= ArsonistTracks || d < 0 || d >= ArsLfoDests || i < 0 || i >= ArsLfos) continue;
      s.track[size_t(k)].mod[size_t(d)][size_t(i)] = int8_t(std::clamp(a, -100, 100));
    } else if (word == "riff") {
      int k = -1;l >> k;
      if (k < 0 || k >= ArsonistRiffs) { riff = nullptr; continue; }
      riff = &s.riff[size_t(k)];*riff = ArsRiff{};
      int lineup = 0xff;
      l >> riff->seed >> riff->bars >> riff->beats >> riff->tempo >> riff->feel >> riff->root >> riff->scale;
      if (l >> lineup) riff->lineup = uint8_t(lineup & 0xff);   // (older sessions: every track)
      int unit = 4, style = -1;
      if (l >> unit) riff->unit = unit == 2 ? 2 : 4;   // (build 154: the odd metres in eighths)
      if (l >> style) riff->style = int8_t(std::clamp(style, -1, ArsonistStyles - 1));
      riff->feel = std::clamp(riff->feel, 0, ArsFeels - 1);riff->scale = std::clamp(riff->scale, 0, Scales - 1);
      riff->bars = std::clamp(riff->bars, 1, 16);riff->beats = std::clamp(riff->beats, 2, 15);riff->tempo = std::clamp(riff->tempo, 40, 300);
      riff->root = std::clamp(riff->root, 24, 72);riff->drawn = true;part = nullptr;
    } else if (word == "chord" && riff) {
      ArsChord c;int root = 40, q = 0;
      l >> c.start >> c.length >> root >> q;
      c.root = uint8_t(std::clamp(root, 0, 127));c.quality = uint8_t(std::clamp(q, 0, ArsChordQualities - 1));
      riff->chords.push_back(c);
    } else if (word == "part" && riff) {
      int t = -1, kind = 0;size_t n = 0;l >> t >> kind >> n;
      if (t < 0 || t >= ArsonistTracks) { part = nullptr; continue; }
      part = &riff->part[size_t(t)];part->kind = uint8_t(std::clamp(kind, 0, ArsPartKinds - 1));part->notes.clear();part->notes.reserve(std::min<size_t>(n, 4096));
      float speed = 1;if (!(l >> speed)) speed = 1;   // (before build 151: the part's own pace)
      part->speed = speed > 3 ? 4.f : speed > 1.5f ? 2.f : speed < 0.75f ? 0.5f : 1.f;
    } else if (word == "n" && part) {
      ArsNote n;int note = 60, vel = 100, string = -1, fret = 0, artic = 0, flags = 0, bend = 0, strum = 0;
      l >> n.start >> n.length >> note >> vel >> string >> fret >> artic >> flags >> bend >> strum;
      if (!l) continue;
      n.note = uint8_t(std::clamp(note, 0, 127));n.vel = uint8_t(std::clamp(vel, 1, 127));n.string = int8_t(std::clamp(string, -1, 5));
      n.fret = int8_t(std::clamp(fret, 0, 30));n.artic = uint8_t(std::clamp(artic, 0, int(AaDead)));n.flags = uint8_t(flags & 255);
      n.bend = int8_t(std::clamp(bend, -12, 12));n.strum = uint8_t(std::clamp(strum, 0, 5));
      n.start = std::max(0.f, n.start);n.length = std::max(0.05f, n.length);
      part->notes.push_back(n);
    } else if (word == "plan") {
      int k = -1, r = -1, reps = 4, tr = 0;l >> k >> r >> reps >> tr;
      if (k < 0 || k >= ArsonistArrangement) continue;
      ArsSection &sec = s.plan[size_t(k)];
      sec.riff = int8_t(std::clamp(r, -1, ArsonistSnapshots - 1));sec.repeats = uint8_t(std::clamp(reps, 1, 16));sec.transition = uint8_t(std::clamp(tr, 0, ArsTransitions - 1));
    } else if (word == "song") {
      int k = -1, r = -1, reps = 4, tr = 0;l >> k >> r >> reps >> tr;
      if (k < 0 || k >= ArsonistArrangement) continue;
      ArsSection &sec = s.song[size_t(k)];
      sec.riff = int8_t(std::clamp(r, -1, ArsonistRiffs - 1));sec.repeats = uint8_t(std::clamp(reps, 1, 16));sec.transition = uint8_t(std::clamp(tr, 0, ArsTransitions - 1));
    }
  }
  if (!ended) return false;
  if (!keyed) {   // an older session: its riffs' modes (AEOLIAN, PHRYGIAN, HARMONIC, LOCRIAN, DORIAN) as scales, the key the first riff's
    static const int ModeScale[5] = {2, 4, 6, 10, 1};
    bool first = true;
    for (auto &rf : s.riff) {
      if (!rf.drawn) continue;
      rf.scale = ModeScale[std::clamp(rf.scale, 0, 4)];
      if (first) { s.keyScale = rf.scale; s.keyRoot = ((rf.root + arsonistTuningShift(s.tuning)) % 12 + 12) % 12; first = false; }
    }
  }
  // The arrangement plays drawn riffs only, without gaps.
  int n = 0;
  for (int k = 0; k < ArsonistArrangement; ++k) {
    ArsSection sec = s.song[size_t(k)];
    if (sec.riff >= 0 && s.riff[size_t(sec.riff)].drawn) s.song[size_t(n++)] = sec;
  }
  for (int k = n; k < ArsonistArrangement; ++k) s.song[size_t(k)] = ArsSection{};
  if (!n) return false;
  for (auto &rf : s.riff) for (auto &p : rf.part) std::stable_sort(p.notes.begin(), p.notes.end(), [](const ArsNote &a, const ArsNote &b) { return a.start < b.start; });
  return true;
}
} // namespace

bool loadArsonist(ArsonistState &out, const std::string &root, int slot, std::string &error) {
  std::ifstream in(arsonistSessionPath(root, slot));
  if (!in) { error = "EMPTY SESSION"; return false; }
  std::string line;
  if (!std::getline(in, line) || line != Magic) { error = "NOT AN ARSONIST SESSION"; return false; }
  ArsonistState s;   // the editor's cursors and the main loop's fields are set by the caller
  if (!parseBody(in, s, "end", &s.snap)) { error = "SESSION IS DAMAGED"; return false; }
  out = s;
  return true;
}

std::array<uint8_t, ArsonistSessionSlots> scanArsonist(const std::string &root) {
  std::array<uint8_t, ArsonistSessionSlots> state{};
  for (int k = 0; k < ArsonistSessionSlots; ++k) {
    std::error_code ec;
    if (std::filesystem::exists(arsonistSessionPath(root, k), ec)) state[size_t(k)] = 1;
  }
  return state;
}
} // namespace amalthea
