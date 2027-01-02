// SPDX-License-Identifier: GPL-3.0-only
// DRUMATIC as it is heard: X held on a row that plays gives another rhythm in the audio (not only in the patch) with the
// same sound, UNDO gives the last one back, and SHIFT + X held another of both. drumatic_heard_tests ENGINE (0 .. 7).
#include "morphine_waves.hpp"
#include "core.hpp"
#include "drumatic.hpp"
#include "drumatic_dsp.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>
#include <thread>
#include <vector>
using namespace amalthea;
static void check(bool b, const std::string &m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m.c_str()); exit(1); } }
namespace {
// The row played as the application plays it: a HOLOS rack is made again only when the row asks for one.
struct Player {
  Editor &e;DrumaticState &d;std::unique_ptr<DrumaticAudio> live = std::make_unique<DrumaticAudio>();std::array<std::shared_ptr<HolosRack>, DrumaticRows> racks{};uint64_t built = ~0ull, serial = 0;int64_t frame = 0;
  explicit Player(Editor &ed) : e(ed), d(*ed.drumatic) { live->activate(true); }
  void send(DrumaticAudio &audio) { auto &r = d.row[0]; if (r.seed && built != r.build) { racks[0] = HolosRack::make(r.hol, d.root, d.scale, ++serial); built = r.build; } audio.submit(d, racks); }
  // Two whole bars at 120, a mark on every sixteenth that begins a hit: as the row goes on playing, or `anew`, from the
  // transport's start (a loop that is not a part of two bars begins elsewhere in each pair), the same racks going on.
  std::string bars(bool anew = false) {
    std::unique_ptr<DrumaticAudio> own; if (anew) { own = std::make_unique<DrumaticAudio>(); own->activate(true); }
    auto &audio = anew ? *own : *live; int64_t start = 0, &frame = anew ? start : this->frame;
    send(audio); do { std::this_thread::sleep_for(std::chrono::milliseconds(1)); audio.report(d); } while (audio.making()); send(audio);
    const int64_t len = 4 * 44100; std::string s(32, '.'); const int64_t from = (frame / len + 1) * len - 300, to = from + len; float o[128];
    while (frame < to) { const auto h = audio.hits(); audio.render(o, 64); if (frame >= from && audio.hits() != h) s[size_t(((frame + 300) % len) * 32 / len)] = 'x'; frame += 64; }
    return s;
  }
};
bool sameModule(const HolosModule &a, const HolosModule &b) { return a.kind == b.kind && a.seed == b.seed && a.sub == b.sub && a.sub2 == b.sub2 && a.v == b.v; }
std::string soundMoved(const DrumaticRow &a, const DrumaticRow &b) {   // what of the sound is not as it was; "" : nothing
  switch (a.engine) {
  case DeHolos:
    if (a.build != b.build) return "its rack";
    for (int u = 0; u < HolosUnits; ++u) if (u != HuSeq && !sameModule(a.hol.unit[size_t(u)], b.hol.unit[size_t(u)])) return "unit " + std::to_string(u);
    return a.hol.unit[HuSeq].v[8] != b.hol.unit[HuSeq].v[8] ? "its note" : a.hol.unit[HuSeq].v[9] != b.hol.unit[HuSeq].v[9] ? "its gate" : "";
  case DeBdsm:
    for (int k : {BpWave, BpPitch, BpPitchDecay, BpPitchAmount, BpNoise, BpFilter, BpCutoff, BpResonance, BpCutoffDecay, BpCutoffAmount, BpDecay, BpVolume, BpFxMode, BpFxAmount, BpEffect, BpModDest, BpModAmount}) if (a.bd.v[size_t(k)] != b.bd.v[size_t(k)]) return bdsmParamName(k);
    return "";
  case DeGleetch:
    for (int k = 0; k < GleetchParams; ++k) if (k != GpSteps && k != GpPulses && k != GpRotate && k != GpAccents && a.gl.v[size_t(k)] != b.gl.v[size_t(k)]) return gleetchParamName(k);
    return a.gl.range == b.gl.range ? "" : "a range";
  case DeNeural: return a.ne.v == b.ne.v && a.ne.role == b.ne.role ? "" : "a voice";
  case DeByteme: return a.bt.code == b.bt.code && a.bt.lockCode == b.bt.lockCode && a.bt.st == b.bt.st ? "" : "its sounds";
  case DeThrifty:
    for (int k = 0; k < ThriftyParams; ++k) { const int kind = thriftyParamKind(k); if ((thriftyParamVoice(k) < 0 || (kind != TvSteps && kind != TvHits && kind != TvRotate)) && a.th.v[size_t(k)] != b.th.v[size_t(k)]) return thriftyParamName(k); }
    return "";
  case DeMorphine: return std::equal(a.mo.v.begin(), a.mo.v.begin() + MorphineValues, b.mo.v.begin()) && a.mo.v[MqGate] == b.mo.v[MqGate] ? "" : "its voice";
  default:
    if (a.mk.kit != b.mk.kit || a.mk.sounds != b.mk.sounds || !(a.mk.bent == b.mk.bent)) return "its kit";
    for (const auto &s : b.mk.step) {   // a step's touch is its sound's own, or one that sound had before
      bool known = s.decay < 0 && s.timbre < 0 && s.color < 0 && s.pitch < 0 && s.model < 0 && !s.note;
      for (const auto &o : a.mk.step) known |= o.sound == s.sound && o.decay == s.decay && o.timbre == s.timbre && o.color == s.color && o.pitch == s.pitch && o.model == s.model && o.note == s.note;
      if (!known) return "a step's touch";
    }
    return "";
  }
}
// The one is the other a little later or earlier: a row by itself sounds the same.
bool shifted(const std::string &a, const std::string &b) {
  for (size_t r = 0; r <= 16; ++r) if (a.substr(r) == b.substr(0, 32 - r) || b.substr(r) == a.substr(0, 32 - r)) return true;
  return false;
}
} // namespace
int main(int argc, char **argv) {
  const int engine = argc > 1 ? std::atoi(argv[1]) : 0; const std::string name = drumaticEngineName(engine);
  int presses = 0, same = 0, sameNew = 0, news = 0;
  for (int run = 0; run < 4; ++run) {
    Editor e; e.splash = false; e.entropy = 0x1234567u + uint32_t(engine * 77 + run * 991); e.openDrumatic(); auto &d = *e.drumatic;
    if (engine) drumaticSetRowEngine(d, 0, engine, 555u + uint32_t(run) * 91);
    d.tempo = 120; e.action(Action::Play); Player p(e);
    if (run) { e.action(Action::ShiftDown); e.action(Action::RandomizeColumn); e.action(Action::ShiftUp); }   // (another recipe each run)
    std::string was = p.bars(true), now = p.bars(), before; check(was.find('x') != std::string::npos, name + ": it plays");
    for (int k = 0; k < 5; ++k) {
      const DrumaticRow row = d.row[0]; before = was; const std::string played = now; e.action(Action::RandomizeColumn);
      const std::string moved = soundMoved(row, d.row[0]); check(moved.empty(), name + " " + drumaticRowName(d.row[0]) + ": X held leaves the sound, but moved " + moved);
      now = p.bars(); was = p.bars(true); const bool as = was == before || now == played || shifted(before, was); ++presses; same += as;   // (played on, then from the start)
      printf("%s %s %s %s%s\n", name.c_str(), now.c_str(), was.c_str(), drumaticRowName(d.row[0]).c_str(), as ? "  THE SAME" : "");
    }
    e.action(Action::Undo); const std::string back = p.bars(true); check(back == before, name + " " + drumaticRowName(d.row[0]) + ": UNDO plays the rhythm before again: " + back + " for " + before);
    const auto sound = d.row[0]; e.action(Action::ShiftDown); e.action(Action::RandomizeColumn); e.action(Action::ShiftUp);
    check(!soundMoved(sound, d.row[0]).empty(), name + ": SHIFT + X held is another sound"); ++news; sameNew += p.bars(true) == before;
  }
  printf("%s: %d of %d presses played the same rhythm\n", name.c_str(), same, presses);
  check(same * 10 <= presses, name + ": X held is heard as another rhythm"); check(sameNew * 2 <= news, name + ": and SHIFT + X held");
  puts("DRUMATIC as heard: ok");
}
