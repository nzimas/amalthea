// SPDX-License-Identifier: GPL-3.0-or-later
// FIREFLIES' controls (docs/FIREFLIES.md).
//   RING    LEFT / RIGHT  apart, free, together.    UP / DOWN  what they agree on, a step at a time.    ENTER  scatters them.
//           SHIFT + LEFT / RIGHT  tick or tone.    SHIFT + UP / DOWN  SHAPE, how far the group shapes the sound.    SHIFT + ENTER  new
//           sounds, the rhythm kept.
//           F1 / F2 (or FUNC + LEFT / RIGHT)  chooses a pulse.    FUNC + UP / DOWN  a pulse more, or the chosen one gone.
//           A held (from any page)  FREEZE: what plays goes round and round; held again, it goes on from there.
//           A  where they gather: one place, two camps, three, four.    FUNC + A  the object they strike.    B  SETTINGS: PULSE and STAGES (the chosen one; FUNC + LEFT / RIGHT another), PLAY, GROUP, SOUND, FX, SPKR; F1 / F2 between them.
//           X held  the chosen pulse anew.    SHIFT + X held  a new system.    FUNC + X held  a variation.    FUNC + F1 / F2  undo, redo.
//   Sticks (Brick Pro)   left: apart and together, flicked up or down what they agree on; its click scatters. Right: tick and
//           tone, SHAPE; its click draws new sounds. Let go, all stays where it was. With SHIFT the left one is the DJ filter, and the
//           right one, turned like a knob, slows them down to a halt (anticlockwise) and speeds them up (FREE, not CLOCK).
//   MIXER   (FUNC + bottom-middle)  LEFT / RIGHT a pulse, UP / DOWN its value, ENTER LEVEL, PAN, DELAY, REVERB, OUT. X: the pulses shared out among the speakers.
//   Y       LIFEBLOOD over the group (standalone; in a seat it is PARLIAMENT's); BACK or F1 returns.
//   Bottom-middle    SNAPSHOTS, with SHIFT SESSIONS.
#include "core.hpp"
#include "fireflies.hpp"
#include "habits.hpp"
#include "fireflies_group.hpp"
#include "fireflies_sound.hpp"
#include "lifeblood.hpp"
#include "parliament.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
namespace amalthea {
namespace {
double clockNow() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
std::string percent(float v) { return std::to_string(int(std::lround(v * 100))) + "%"; }
std::string panText(float v) { const int q = int(std::lround(v * 100)); return q == 0 ? "CENTRE" : (q < 0 ? "L " : "R ") + std::to_string(std::abs(q)); }
bool own(Page p) { return int(p) >= int(Page::FirefliesRing) && int(p) <= int(Page::FirefliesSettings); }
void hundredth(float &v, float by, float lo, float hi) { v = std::clamp(std::round((v + by) * 100) / 100, lo, hi); }
}

void Editor::openFireflies() {
  static uint64_t births = 0;
  if (!fireflies) { fireflies = std::make_shared<FirefliesState>(); fireflies->born = ++births; uint32_t s = project.seed ^ 0x46495245u ^ uint32_t(births * 0x9e3779b9u); if (entropy) s ^= randomNext(entropy); firefliesBlank(*fireflies, s ? s : 1); firefliesLifeblood.reset(); }
  if (!parliamentMode) firefliesNetwork();
  firefliesMode = true; page = Page::FirefliesRing; fireflies->playing = false; ++fireflies->revision;
}
void Editor::firefliesNetwork() {
  if (!firefliesLifeblood) { firefliesLifeblood = std::make_shared<LifebloodSession>(); lbBypass = false; lbVertex = LifebloodTrackBase; }
  lifeblood = firefliesLifeblood; if (!lifeblood->network.generation) lifeblood->network.generation = ++lbGeneration; firefliesInputs();
}
// LIFEBLOOD has an input a pulse. Its vessels stay as they are when a pulse comes or goes (gone: the one taken away), and a
// network of build 262's, with one IN for the group, gives every pulse all that IN had.
void Editor::firefliesInputs(int gone) {
  if (parliamentMode || !fireflies || !firefliesLifeblood) return; auto &s = *firefliesLifeblood; auto &n = s.network; const int many = fireflies->patch.bodies; if (lifeblood == firefliesLifeblood) lbInputs = many;
  if (n.inputs != many || gone >= 0) { lifebloodMoveInputs(n, many, s.seed, gone); lifebloodInputLanes(n, s.seed); revision++; } if (!n.live(lbVertex)) lbVertex = LifebloodTrackBase + std::clamp(fireflies->selected, 0, many - 1);
}
std::shared_ptr<const FirefliesState> Editor::firefliesStore() const {
  auto k = firefliesKeep(*fireflies); if (!parliamentMode && firefliesLifeblood) { k->network = std::make_shared<const LifebloodState>(lifebloodState(*firefliesLifeblood)); k->bypass = lbBypass; } return k;
}
void Editor::firefliesRecallSnapshot(const FirefliesState &k) {
  firefliesTake(*fireflies, k); if (parliamentMode || !k.network || !firefliesLifeblood) return;
  lifebloodApply(*firefliesLifeblood, *k.network); firefliesLifeblood->network.generation = ++lbGeneration; lbBypass = k.bypass; firefliesInputs();
}
// ---- the sticks. How far one is pushed is how fast its value moves.
bool Editor::firefliesSticksHere() const { return firefliesMode && fireflies && page == Page::FirefliesRing && !inLifeblood() && !(shift && shift2) && exitStage == ExitStage::None && !powerPrompt; }
bool Editor::firefliesSticks(const std::array<float, 4> &s, double dt) {
  static float flicked = 0; static double again = 0;
  if (!firefliesSticksHere()) { flicked = 0; return false; }
  auto &g = *fireflies; auto &p = g.patch; const double now = clockNow(); bool moved = false; auto push = [](float v) { const float a = std::fabs(v), q = std::clamp((a - .22f) / .78f, 0.f, 1.f); return (v < 0 ? -1.f : 1.f) * q * (.35f + .65f * q); };
  auto turn = [&](float &v, float by, float lo, float hi, int what) { if (by == 0) return; const float to = std::clamp(v + by, lo, hi); g.touched = what; g.touchedAt = now; if (to != v) { v = to; moved = true; } };
  if (!shift) {   // (with SHIFT the left one is the DJ filter)
    if (std::fabs(s[0]) > std::fabs(s[1]) * .8f) turn(p.pull, push(s[0]) * float(dt) * 1.3f, -1, 1, PtPull);
    const float y = std::fabs(s[1]) > .62f && std::fabs(s[1]) > std::fabs(s[0]) * 1.2f ? (s[1] > 0 ? 1.f : -1.f) : std::fabs(s[1]) < .35f ? 0.f : flicked;
    if (y != 0 && (y != flicked || now >= again)) { again = now + (y != flicked ? .45 : .28); const int to = std::clamp(p.agreement + int(y), 0, PulseAgreements - 1); g.touched = PtAgreement; g.touchedAt = now; if (to != p.agreement) { p.agreement = to; moved = true; } }
    flicked = y;
  } else flicked = 0;
  static float last = 0; static bool turning = false;
  if (shift) {   // the right one as a knob: a turn is an octave and a half, three where it is slow already; clockwise quicker
    if (std::hypot(s[2], s[3]) < .55f) { turning = false; return false; }
    const float a = std::atan2(s[3], s[2]); float by = turning ? last - a : 0; if (by > 3.14159265f) by -= 6.2831853f; if (by < -3.14159265f) by += 6.2831853f; last = a; turning = true; if (std::fabs(by) < 1e-4f) return false;
    if (g.clock) { if (std::fabs(by) > .05f) { notice = "CLOCK IS ON"; noticeDetail.clear(); noticeMs = 900; ++noticeSerial; } return false; }
    g.touched = PtSpeed; g.touchedAt = now; if (!firefliesSpeedBy(p, by / 6.2831853f * (p.speed < .2f ? 3.f : 1.5f))) return true; ++g.revision; revision++; return true;
  } turning = false;
  if (std::fabs(s[2]) > std::fabs(s[3]) * .6f) turn(p.open, push(s[2]) * float(dt) * .65f, 0, 1, PtOpen);
  if (std::fabs(s[3]) > std::fabs(s[2]) * .6f) turn(p.shape, push(s[3]) * float(dt) * .65f, 0, 1, PtShape);
  if (moved) { ++g.revision; revision++; } return moved;
}
void Editor::firefliesStickClick(int stick) { if (!firefliesSticksHere()) return; const bool was = shift, too = shift2; shift = stick == 1; shift2 = false; action(Action::Enter); shift = was; shift2 = too; }

void Editor::firefliesAction(Action a) {
  if (!fireflies) openFireflies();
  struct Follow { Editor &e; ~Follow() { e.firefliesInputs(); } } follow{*this};   // (however many pulses there are now, LIFEBLOOD has an input for each)
  auto &g = *fireflies; auto &p = g.patch; const bool hosted = parliamentMode;
  auto say = [&](const std::string &name, const std::string &value) { notice = name; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; };
  auto plain = [&](const std::string &text, int ms = 1100) { notice = text; noticeDetail.clear(); noticeMs = ms; ++noticeSerial; };
  auto changed = [&] { ++g.revision; revision++; };
  auto touch = [&](int what) { g.touched = what; g.touchedAt = clockNow(); };
  auto fresh = [&](uint32_t salt) { uint32_t s = g.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ salt; if (entropy) { const uint64_t now = uint64_t(std::chrono::steady_clock::now().time_since_epoch().count()); entropy ^= uint32_t(now ^ now >> 32); if (!entropy) entropy = 0x6d2b79f5u; s ^= randomNext(entropy); } return s ? s : 1u; };   // (and the moment of the press)
  auto home = [&] { page = Page::FirefliesRing; g.sessionNew = false; }; auto pulse = [&](int b) { return "PULSE " + std::to_string(b + 1); };
  g.selected = std::clamp(g.selected, 0, p.bodies - 1);
  const int keyRoot = hosted && parliament ? parliament->root : g.root; const uint16_t keyMask = scaleMask(hosted && parliament ? parliament->scale : g.scale);
  auto more = [&](uint32_t s) { if (!firefliesAdd(p, s)) { plain("EIGHT PULSES", 700); return; } g.selected = p.bodies - 1; firefliesTune(p, g.selected, keyMask, keyRoot); say(pulse(g.selected), pulseTimbre(p.body[size_t(g.selected)].voice).name); changed(); };
  // UP and DOWN on a pulse's own: the MIXER's fields, and the same in SETTINGS
  auto send = [&](int b, bool wet) { const bool off = wet ? g.reverb.level == 0 || g.reverb.mix == 0 : g.delay.mix == 0; const float v = wet ? p.body[size_t(b)].reverb : p.body[size_t(b)].delay; say(pulse(b) + (wet ? " REVERB" : " DELAY"), !hosted && off && v > 0 ? "MASTER IS AT 0" : percent(v)); };
  if (a == Action::ShiftDown || a == Action::ShiftUp) { shift = a == Action::ShiftDown; revision++; return; }
  if (a == Action::Shift2Down || a == Action::Shift2Up) { shift2 = a == Action::Shift2Down; revision++; return; }
  if (a == Action::LockFxLfos) {   // A held: FREEZE
    if (!g.frozen && !g.playing && !hosted) { plain("NOTHING PLAYS", 800); return; } g.frozen = !g.frozen; g.loop = nullptr; ++g.freezes; changed(); plain(g.frozen ? "FROZEN" : "RELEASED", 1000); return;
  }
  if (a == Action::Play) { g.playing = !g.playing; ++g.revision; plain(g.playing ? "PLAY" : "STOP", 600); revision++; return; }
  if ((a == Action::Back || a == Action::Home) && inLifeblood()) { if (page == Page::LifebloodField) home(); else page = Page::LifebloodField; revision++; return; }
  if (a == Action::Back || a == Action::Home) { home(); revision++; return; }
  if (!own(page)) page = Page::FirefliesRing;
  auto toggle = [&](Page to) { const bool in = page == to; home(); if (!in) page = to; revision++; };
  if (a == Action::Session) { toggle(Page::FirefliesSessions); return; } if (a == Action::Patterns) { toggle(Page::FirefliesSnapshots); return; } if (a == Action::Mixer) { toggle(Page::FirefliesMixer); return; }
  if (a == Action::Master) { if (hosted) return; firefliesNetwork(); if (!g.lifeblood) { g.lifeblood = true; changed(); } page = Page::LifebloodField; lbVertex = LifebloodTrackBase + g.selected; revision++; return; }
  const int dx = a == Action::Right ? 1 : a == Action::Left ? -1 : 0, dy = a == Action::Down ? 1 : a == Action::Up ? -1 : 0, wheel = a == Action::NextTrack ? 1 : a == Action::PrevTrack ? -1 : 0;

  // ---- the draws, from every page of its own. None touches a LEVEL, an OUT, the key, the tempo or the effects.
  if (a == Action::RandomizeColumn) {
    if (shift && shift2) return; const uint32_t s = fresh(0x5a17c3e9u);
    if (shift) { int r = -1; const auto was = p; g.seed = s; p = firefliesDraw(r, s); firefliesMixerKept(p, was); g.frozen = false; g.loop = nullptr; g.selected = 0; page = Page::FirefliesRing; changed(); plain(firefliesRecipeName(p.recipe), 1100); return; }
    if (shift2) { firefliesVary(p, s); page = Page::FirefliesRing; changed(); say("VARIATION", firefliesSystemName(p)); return; }
    if (page != Page::FirefliesRing && page != Page::FirefliesMixer && page != Page::FirefliesSettings) return; firefliesDrawBody(p, g.selected, s); firefliesTune(p, g.selected, keyMask, keyRoot); changed(); say(pulse(g.selected), pulseTimbre(p.body[size_t(g.selected)].voice).name); return;
  }
  if (page == Page::FirefliesSessions) {
    int &slot = g.sessionSlot;
    if (g.sessionNew) { if (dy > 0 || dx) { g.sessionNew = false; revision++; } else if (a == Action::Cancel) { home(); revision++; } else if (a == Action::Enter) { fireflies.reset(); openFireflies(); plain("NEW SESSION", 1000); revision++; } return; }
    if (dy < 0 && slot < 8) { g.sessionNew = true; revision++; return; }
    if (dx) slot = (slot + dx + FirefliesSessionSlots) % FirefliesSessionSlots; if (dy) slot = (slot + dy * 8 + FirefliesSessionSlots) % FirefliesSessionSlots;
    if (a == Action::Cancel) home(); if (a == Action::Enter || a == Action::TrackSettings) { page = Page::FirefliesSettings; g.settingsTab = PtabPlay; g.settingsField = 0; } if (a == Action::LoadSession) g.sessionRequest = 1; if (a == Action::SaveSession) g.sessionRequest = 2; revision++; return;
  }
  if (page == Page::FirefliesSnapshots) {
    int &slot = g.snapSlot; if (dx) slot = (slot + dx + FirefliesSnapshots) % FirefliesSnapshots; if (dy) slot = (slot + dy * 8 + FirefliesSnapshots) % FirefliesSnapshots;
    if (a == Action::Cancel || a == Action::TrackSettings) home();
    if (a == Action::SavePattern) { g.snap[size_t(slot)] = firefliesStore(); g.activeSnap = slot; say("SNAPSHOT " + std::to_string(slot + 1), "STORED"); }
    if (a == Action::LoadPattern || a == Action::Enter) { if (!g.snap[size_t(slot)]) { plain("EMPTY SNAPSHOT", 800); return; } const auto keep = g.snap[size_t(slot)]; firefliesRecallSnapshot(*keep); g.activeSnap = slot; changed(); say("SNAPSHOT " + std::to_string(slot + 1), "RECALLED"); }
    revision++; return;
  }
  if (page == Page::FirefliesMixer) {
    if (a == Action::Cancel || a == Action::TrackSettings) { home(); revision++; return; }
    if (dx || wheel) { g.selected = (g.selected + dx + wheel + p.bodies) % p.bodies; revision++; return; }
    auto &b = p.body[size_t(g.selected)];
    if (a == Action::Enter) { g.mixerField = (g.mixerField + 1) % (hosted ? 4 : 5); revision++; return; }
    if (hosted) g.mixerField = std::min(g.mixerField, 3);   // (a seat is one input of PARLIAMENT's, on the seat's OUT)
    if (a == Action::RandomizerOptions) { if (hosted) return;   // the pulses shared out among the pairs of speakers there are
      std::vector<int> outs{0}; for (int o = trackOutStep(0, 1, speakerMap.present); o != 0 && outs.size() < 32; o = trackOutStep(o, 1, speakerMap.present)) if (o < TrackOutPairs) outs.push_back(o);
      if (outs.size() < 2) { plain("ONE PAIR OF SPEAKERS", 1000); return; } for (int k = 0; k < p.bodies; ++k) p.body[size_t(k)].out = uint8_t(outs[size_t(k) % outs.size()]); changed(); plain("PULSES ON THEIR SPEAKERS", 1100); return;
    }
    if (!dy) return; const float by = (dy < 0 ? 1.f : -1.f) * (shift || shift2 ? .1f : .02f);
    if (g.mixerField == 0) { hundredth(b.level, by, 0, 1); say(pulse(g.selected) + " LEVEL", percent(b.level)); } else if (g.mixerField == 1) { hundredth(b.pan, by * 2, -1, 1); say(pulse(g.selected) + " PAN", panText(b.pan)); } else if (g.mixerField < 4) { const bool wet = g.mixerField == 3; hundredth(wet ? b.reverb : b.delay, by, 0, 1); send(g.selected, wet); } else { b.out = uint8_t(trackOutStep(b.out, -dy, speakerMap.present)); say(pulse(g.selected) + " OUT", trackOutName(b.out)); }
    changed(); return;
  }
  if (page == Page::FirefliesSettings) {
    const int tabs = hosted ? 5 : int(FirefliesTabs); g.settingsTab = std::clamp(g.settingsTab, 0, tabs - 1);
    if (wheel && shift && g.settingsTab == PtabFx) { g.fxField = g.fxField < FirefliesReverbFields ? FirefliesReverbFields : 0; revision++; return; }
    if (wheel) { g.settingsTab = (g.settingsTab + wheel + tabs) % tabs; g.settingsField = 0; revision++; return; }
    if (a == Action::Cancel || a == Action::TrackSettings) { home(); revision++; return; }
    if (g.settingsTab == PtabSpeakers) { if (a == Action::Enter) { home(); revision++; return; } bool moved = false; if (speakersAction(g.speakers, g.outboxField, a, moved) && moved) revision++; return; }
    if (g.settingsTab == PtabFx) {   // REVERB, then DELAY: UP / DOWN a field, LEFT / RIGHT its value (SHIFT or FUNC: by ten)
      int &f = g.fxField; f = std::clamp(f, 0, FirefliesFxFields - 1); if (dy) { f = (f + dy + FirefliesFxFields) % FirefliesFxFields; revision++; return; }
      if (a == Action::Enter) { home(); revision++; return; } if (!dx) return; int &v = firefliesFxField(g.reverb, g.delay, f); v = std::clamp(v + dx * (shift || shift2 ? 10 : 1), 0, 100); changed(); return;
    }
    int f[12]; const int nf = firefliesSettingFields(g.settingsTab, hosted, g.clock, f); g.settingsField = std::clamp(g.settingsField, 0, nf - 1); const int at = f[g.settingsField]; const bool far = shift || (shift2 && g.settingsTab != PtabPulse && g.settingsTab != PtabStages);
    if ((g.settingsTab == PtabPulse || g.settingsTab == PtabStages) && shift2 && dx) { g.selected = (g.selected + dx + p.bodies) % p.bodies; revision++; return; }
    auto &own = p.body[size_t(g.selected)];
    if (dy) { g.settingsField = (g.settingsField + dy + nf) % nf; revision++; return; }
    const bool turns = at == PsClock || at == PsMidi || at == PsNet || at == PsStand || at == PsObject || at == PsNote || at == PsFilter || at == PsDrive; if (a == Action::Enter && !turns) { home(); revision++; return; } if (!dx && a != Action::Enter) return; const int d = dx ? dx : 1; const float by = float(d) * (far ? .1f : .01f);
    switch (at) {
      case PsClock: g.clock = !g.clock; say("CLOCK", g.clock ? hosted ? "PARLIAMENT'S" : "ON" : "FREE"); break;
      case PsTempo: g.tempo = std::clamp(g.tempo + d * (far ? 10 : 1), 20, 300); say("TEMPO", std::to_string(g.tempo)); break;
      case PsRound: if (g.clock) { p.beats = std::clamp(p.beats + d, 0, PulseBeats - 1); say("ROUND", pulseBeatsName(p.beats)); } else { firefliesSpeedBy(p, -float(d) * (far ? .5f : .05f)); say("ROUND", firefliesRoundText(p.speed)); } break;
      case PsRoot: g.root = (g.root + d + 12) % 12; say("ROOT", noteName(60 + g.root).substr(0, 2)); break;
      case PsScale: g.scale = (g.scale + d + Scales) % Scales; say("SCALE", scaleName(g.scale)); break;
      case PsBreath: hundredth(p.breath, by * (far ? 1 : 5), 0, 1); say("BREATH", p.breath > 0 ? percent(p.breath) : "OFF"); break;
      case PsBars: p.bars = std::clamp(p.bars + d, 0, PulseBarsMany - 1); say("BREATH OVER", std::to_string(PulseBars[p.bars]) + " BARS"); break;
      case PsNet: p.net = (p.net + d + PulseNets) % PulseNets; say("HEARS", pulseNetName(p.net)); break;
      case PsStand: p.stands = (p.stands - 1 + d + PulseStands) % PulseStands + 1; say("GATHER", pulseStandName(p.stands)); break;
      case PsObject: p.object = (p.object + d + PulseObjects) % PulseObjects; say("OBJECT", pulseObjectName(p.object)); break;
      case PsShape: hundredth(p.shape, by * (far ? 1 : 5), 0, 1); say("SHAPE", percent(p.shape)); break;
      case PsColour: hundredth(p.colour, by * (far ? 1 : 5), -1, 1); say("COLOUR", percent(p.colour)); break;
      case PsMemory: hundredth(p.memory, by * (far ? 1 : 5), 0, .9f); say("MEMORY", percent(p.memory)); break;
      case PsShare: hundredth(p.share, by * (far ? 1 : 5), 0, 1); say("SHARE", percent(p.share)); break;
      case PsThird: hundredth(p.third, by * (far ? 1 : 5), 0, 1); say("THIRD", percent(p.third)); break;
      case PsAir: hundredth(p.air, by * (far ? 1 : 5), 0, 1); say("AIR", percent(p.air)); break;
      case PsBloom: hundredth(p.bloom, by * (far ? 1 : 5), 0, 1); say("BLOOM", percent(p.bloom)); break;
      case PsGrowth: p.growth = (p.growth + d + Growths) % Growths; say("GROWTH", growthName(p.growth)); break;
      case PsHabit: hundredth(p.habit, by * (far ? 1 : 5), 0, 1); say("HABIT", percent(p.habit)); break;
      case PsSwell: hundredth(p.swell, by * (far ? 1 : 5), 0, 1); say("SWELL", percent(p.swell)); break;
      case PsChords: p.chords = (p.chords + d + PulseChordSets) % PulseChordSets; say("CHORDS", firefliesChordsText(p.chords)); break;
      case PsVoice: { auto &b = p.body[size_t(g.selected)]; firefliesVoice(b, (b.voice + d * (far ? 8 : 1) + pulseTimbres()) % pulseTimbres()); const auto &t = pulseTimbre(b.voice); if (!b.own) b.note = int8_t(std::clamp<int>(b.note, t.low, t.high)); say(pulse(g.selected), t.name); break; }
      case PsNote:   // LEFT / RIGHT a note of the scale, SHIFT an octave, ENTER: its own note, or what the group's chord gives it
        if (a == Action::Enter) { own.own = !own.own; if (own.own) own.note = int8_t(pulseStep(own.note, 0, keyMask, keyRoot)); } else { if (!own.own) { own.own = true; own.note = int8_t(pulseStep(own.note, 0, keyMask, keyRoot)); } const int to = far ? own.note + 12 * d : pulseStep(own.note, d, keyMask, keyRoot); if (to >= 24 && to <= 103) own.note = int8_t(to); }
        say(pulse(g.selected) + " NOTE", own.own ? noteName(own.note) : "FROM THE CHORD"); break;
      case PsSpeed: {   // against the group's; SHIFT: from one simple ratio to the next
        static const float steps[] = {0, .125f, .25f, 1 / 3.f, .5f, 2 / 3.f, .75f, 1, 4 / 3.f, 1.5f, 2}; float v = own.drift <= PulseHalt ? 0.f : std::exp2(own.drift); if (far) { float to = v; if (d > 0) { for (float s : steps) if (s > v * 1.005f) { to = s; break; } } else for (float s : steps) if (s < v * .995f) to = s; v = to; } else v = std::round(v * 100 + float(d)) / 100; own.drift = v < .005f ? PulseHalt : std::log2(std::min(v, 2.f)); char t[16]; std::snprintf(t, sizeof t, "x %.2f", double(std::exp2(own.drift))); say(pulse(g.selected) + " SPEED", t); break; }
      case PsFilter: { auto &k = own.stages; const bool comb = k.filter >= PfCombPlus; k.filter = uint8_t((k.filter + d + PulseFilters) % PulseFilters); if (comb != (k.filter >= PfCombPlus)) { k.sweep = 0; if (!comb) k.reso = std::max(k.reso, .6f); else k.reso = std::min(k.reso, .3f); } say(pulse(g.selected) + " FILTER", pulseFilterName(k.filter)); break; }
      case PsDrive: { auto &k = own.stages; if (a == Action::Enter) { if (k.drive) k.after = !k.after; } else k.drive = uint8_t((k.drive + d + PulseDrives) % PulseDrives); say(pulse(g.selected) + " DRIVE", std::string(pulseDriveName(k.drive)) + (k.drive && k.after ? ", AFTER FILTER" : "")); break; }
      case PsCutoff: case PsReso: case PsSweep: { auto &k = own.stages; if (!k.filter) { plain("FILTER IS OFF", 700); return; } if (at == PsCutoff) hundredth(k.cutoff, by, 0, 1); else if (at == PsReso) hundredth(k.reso, by, 0, 1); else if (k.filter >= PfCombPlus) k.sweep = std::clamp((std::round(k.sweep * 4) + float(d)) * .25f, -1.f, 1.f); else hundredth(k.sweep, by, -1, 1); say(pulse(g.selected) + " " + firefliesStageName(k, at), firefliesStageText(k, at)); break; }
      case PsAmount: if (!own.stages.drive) { plain("DRIVE IS OFF", 700); return; } hundredth(own.stages.amount, by, 0, 1); say(pulse(g.selected) + " AMOUNT", percent(own.stages.amount)); break;
      case PsBits: hundredth(own.stages.bits, by, 0, 1); say(pulse(g.selected) + " BITS", firefliesStageText(own.stages, at)); break;
      case PsRate: hundredth(own.stages.rate, by, 0, 1); say(pulse(g.selected) + " RATE", firefliesStageText(own.stages, at)); break;
      case PsChorus: hundredth(own.stages.chorus, by, 0, 1); say(pulse(g.selected) + " CHORUS", firefliesStageText(own.stages, at)); break;
      case PsTone: hundredth(own.tone, by * (far ? 1 : 5), -1, 1); say(pulse(g.selected) + " TONE", percent(own.tone)); break;
      case PsLength: hundredth(own.length, by * (far ? 1 : 5), 0, 1); say(pulse(g.selected) + " LENGTH", percent(own.length)); break;
      case PsPulseLevel: hundredth(own.level, by, 0, 1); say(pulse(g.selected) + " LEVEL", percent(own.level)); break;
      case PsPulsePan: hundredth(own.pan, by, -1, 1); say(pulse(g.selected) + " PAN", panText(own.pan)); break;
      case PsPulseDelay: hundredth(own.delay, by, 0, 1); send(g.selected, false); break;
      case PsPulseReverb: hundredth(own.reverb, by, 0, 1); send(g.selected, true); break;
      case PsLevel: hundredth(g.level, by, 0, 1); say("LEVEL", percent(g.level)); break;
      case PsPan: hundredth(g.pan, by, -1, 1); say("PAN", panText(g.pan)); break;
      case PsDelay: hundredth(g.delaySend, by, 0, 1); say("DELAY", percent(g.delaySend)); break;
      case PsReverb: hundredth(g.reverbSend, by, 0, 1); say("REVERB", percent(g.reverbSend)); break;
      case PsEcho: g.delay.mix = std::clamp(g.delay.mix + d * (far ? 10 : 1), 0, 100); say("DELAY", std::to_string(g.delay.mix) + "%"); break;
      case PsVerb: g.reverb.level = std::clamp(g.reverb.level + d * (far ? 10 : 1), 0, 100); say("REVERB", std::to_string(g.reverb.level) + "%"); break;
      case PsMidi: g.midiOut = !g.midiOut; say("MIDI OUT", g.midiOut ? "ON" : "OFF"); break;
    }
    changed(); return;
  }

  // ---- the ring
  if (a == Action::TrackSettings) { page = Page::FirefliesSettings; g.settingsField = 0; revision++; return; }
  if (a == Action::ColumnSettings) { if (shift) return; if (shift2) { p.object = (p.object + 1) % PulseObjects; say("OBJECT", pulseObjectName(p.object)); } else { p.stands = p.stands % PulseStands + 1; say("GATHER", pulseStandName(p.stands)); } changed(); return; }
  if (wheel || (shift2 && dx)) { g.selected = (g.selected + (wheel ? wheel : dx) + p.bodies) % p.bodies; revision++; return; }
  if (shift2 && dy) {
    if (dy < 0) { more(fresh(0x2f19u)); return; }
    else { if (!firefliesRemove(p, g.selected)) { plain("ONE PULSE", 700); return; } if (g.loop) { auto k = std::make_shared<PulseLoop>(*g.loop); pulseLoopWithout(*k, g.selected); g.loop = k; if (!k->many) { g.frozen = false; g.loop = nullptr; } } firefliesInputs(g.selected); g.selected = std::min(g.selected, p.bodies - 1); plain(p.bodies == 1 ? "ONE PULSE" : std::to_string(p.bodies) + " PULSES", 700); } changed(); return;
  }
  if (a == Action::Enter) {
    if (shift2) return; if (shift) { firefliesDrawSound(p, fresh(0x3c6ef372u)); changed(); plain("NEW SOUNDS", 900); return; }
    if (g.frozen) { plain("FROZEN", 700); return; } g.scatterSeed = fresh(0x7a31u); ++g.scatters; undoQuiet = true; plain("SCATTER", 500); revision++; return;   // (a gesture, not a change: no step of the history)
  }
  if (dx) { if (shift) { hundredth(p.open, float(dx) * .04f, 0, 1); touch(PtOpen); } else { hundredth(p.pull, float(dx) * .05f, -1, 1); touch(PtPull); } changed(); return; }
  if (dy) { if (shift) { hundredth(p.shape, -float(dy) * .05f, 0, 1); touch(PtShape); } else { const int to = std::clamp(p.agreement - dy, 0, PulseAgreements - 1); touch(PtAgreement); if (to == p.agreement) { revision++; return; } p.agreement = to; } changed(); return; }
}
} // namespace amalthea
