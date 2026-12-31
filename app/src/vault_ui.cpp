// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's screen (docs/VAULT.md): the shelf, the banks, the settings. A machine's panel is the machine's own drawing
// (vault_cs80_ui.cpp); the strip on top, with what is chosen and where it stands, is every machine's.
#include "core.hpp"
#include "kept_canvas.hpp"
#include "smooth.hpp"
#include "ui.hpp"
#include "vault.hpp"
#include "vault_ui.hpp"
#include "vault_dsp.hpp"
#include "parliament.hpp"
namespace amalthea {
using namespace vault_look;
void drawVaultMark(Canvas &c, int x, int y, int size, uint32_t accent) {   // a vault's door: its wheel, and three levers for spokes
  const float u = float(size) / 128, X = float(x), Y = float(y); smoothRing(c, X + 64 * u, Y + 64 * u, 58 * u, 10 * u, accent);
  for (int k = 0; k < 3; ++k) { const float lx = X + (40 + 24 * float(k)) * u, cap = Y + (k == 0 ? 50.f : k == 1 ? 78.f : 60.f) * u; smoothBox(c, lx - 2.5f * u, Y + 36 * u, 5 * u, 56 * u, 2 * u, dimmed(accent, .5f)); smoothBox(c, lx - 9 * u, cap - 7 * u, 18 * u, 14 * u, 3 * u, k == 1 ? accent : Bone); }
}
namespace { const VaultLook &look(int machine) { return machine >= VmMore && vaultMore(machine - VmMore) ? *vaultMore(machine - VmMore)->look : machine == VmSynclavier ? vaultSynclavierLook : machine == VmBiofield ? vaultBiofieldLook : machine == VmArp2600 ? vaultArp2600Look : vaultCs80Look; } }
void vaultPanel(Canvas &c, const Editor &e, VaultState &g) { look(g.patch.machine).panel(c, e, g); }
void vaultPortrait(Canvas &c, int machine, float x, float y, float w, float h) { look(machine).portrait(c, x, y, w, h); }
void vaultThumb(Canvas &c, const VaultPatch &p, float x, float y, float w, float h) { look(p.machine).thumb(c, p, x, y, w, h); }
namespace {
void drawShelf(Canvas &c, const VaultState &g) {
  const auto &m = vaultMachine(g.shelf); text(c, 40, 78, 500, "VAULT", 46, VaultAccent); if (vaultMachines() > 1) ending(c, 984, 78, 300, std::to_string(g.shelf + 1) + " / " + std::to_string(vaultMachines()), 40, Ash);
  vaultPortrait(c, g.shelf, 40, 130, 944, 330);
  const bool in = g.patch.machine == g.shelf; smoothFrame(c, 32, 122, 960, 346, 10, 5, VaultAccent);
  text(c, 40, 600, 640, m.name, 130, Bone); ending(c, 984, 560, 320, std::string(m.maker) + " " + m.years, 40, Pale); ending(c, 984, 612, 320, m.voices, 40, Pale);
  if (in) { smoothBox(c, 40, 660, 944, 70, 8, dimmed(VaultAccent, .3f)); text(c, 64, 708, 890, vaultRecipeName(g.patch), 38, Bone); }
  if (vaultMachines() > 1) for (int k = 0; k < vaultMachines(); ++k) smoothDisc(c, 512 + (float(k) - float(vaultMachines() - 1) / 2) * 34, 490, k == g.shelf ? 9 : 6, k == g.shelf ? VaultAccent : Line);
}
void drawBank(Canvas &c, const VaultState &g, bool snaps) {
  const uint32_t accent = VaultAccent; text(c, 24, 64, 600, snaps ? "SNAPSHOTS" : "SESSIONS", 46, accent); const int active = snaps ? g.activeSnap : g.activeSession; if (active >= 0) ending(c, snaps ? 1000 : 850, 64, 240, std::to_string(active + 1), 46, Bone);
  if (!snaps) { smoothBox(c, 885, 18, 115, 72, 6, g.sessionNew ? dimmed(accent, .35f) : Panel); smoothLine(c, 924, 54, 960, 54, 6, g.sessionNew ? Bone : accent); smoothLine(c, 942, 36, 942, 72, 6, g.sessionNew ? Bone : accent); if (g.sessionNew) smoothFrame(c, 885, 18, 115, 72, 6, 4, accent); }
  for (int k = 0; k < 64; ++k) {
    const float x = 24 + float(k % 8) * 123, y = 106 + float(k / 8) * 82, w = 115, h = 74; const bool on = k == (snaps ? g.snapSlot : g.sessionSlot) && !(g.sessionNew && !snaps), full = snaps ? bool(g.snap[size_t(k)]) : g.sessionState[size_t(k)] == 1, now = full && k == active;
    smoothBox(c, x, y, w, h, 6, full ? now || !snaps ? dimmed(accent, .32f) : Panel : Well); if (on) smoothFrame(c, x, y, w, h, 6, 4, accent); const bool map = snaps && full;
    centre(c, x + w / 2, map ? y + 30 : y + h / 2 + 11, w - 8, std::to_string(k + 1), map ? 28 : 32, on ? Bone : full ? 0xd8dcdf : 0x3a4048);
    if (map) { vaultThumb(c, g.snap[size_t(k)]->patch, x + 8, y + 38, w - 16, 26); if (g.snap[size_t(k)]->playing) smoothBox(c, x + 10, y + h - 6, w - 20, 4, 2, Bone); }   // (its levers, small)
  }
}
const char *const MidiNames[] = {"CHANNEL", "BEND", "PRESSURE", "TOUCH CC", "PROGRAM", "MPE", "PICKUP", "USB", "KEEP"};
void row(Canvas &c, float y, float h, bool on, const std::string &name, const std::string &v, float size = 40) {
  smoothBox(c, 24, y, 976, h, 6, on ? Lit : Panel); if (on) smoothFrame(c, 24, y, 976, h, 6, 3, VaultAccent); const float b = y + h / 2 + 13; text(c, 56, b, 470, name, 33, on ? VaultAccent : Ash); ending(c, 968, b + 2, 520, v, size, on ? Bone : Pale);
}
// ---- SEQ: the side chosen, its die, what it makes (the very cycle that is heard), its settings
void die(Canvas &c, float x, float y, float s, uint32_t face, uint32_t pip, uint32_t seed) {
  smoothBox(c, x, y, s, s, s * .16f, face); const int n = 1 + int(seed % 6), r = int(s * .085f); const float a = x + s * .27f, b = x + s * .5f, d = x + s * .73f, u = y + s * .27f, v = y + s * .5f, w = y + s * .73f; auto dot = [&](float px, float py) { smoothDisc(c, px, py, float(r), pip); };
  if (n & 1) dot(b, v); if (n > 1) { dot(a, u); dot(d, w); } if (n > 3) { dot(d, u); dot(a, w); } if (n == 6) { dot(a, v); dot(d, v); }
}
void drawSequence(Canvas &c, const Editor &e, const VaultState &g, bool hosted) {
  const auto &q = g.seq; const uint32_t accent = VaultAccent; const int side = std::clamp(g.seqSide, 0, int(VaultSeqSides) - 1); int f[16]; const int nf = vaultSeqFields(side, hosted, f), at = std::clamp(g.seqField, 0, nf - 1);
  static const char *const sides[] = {"PITCH", "RHYTHM", "MODULATION"}; for (int k = 0; k < VaultSeqSides; ++k) { const float x = 24 + float(k) * 328, w = 320; const bool on = k == side; smoothBox(c, x, 106, w, 58, 6, on ? f[at] == VfSide ? accent : Lit : Panel); if (on) smoothFrame(c, x, 106, w, 58, 6, 3, accent); centre(c, x + w / 2, 146, w - 20, sides[k], 32, on ? f[at] == VfSide ? 0x0b0d11 : Bone : Ash); }
  const bool rolling = f[at] == VfDie; const uint32_t seed = side == VsPitch ? q.pitchSeed : side == VsRhythm ? q.rhythmSeed : q.modSeed; smoothBox(c, 24, 176, 196, 196, 6, rolling ? Lit : Panel); if (rolling) smoothFrame(c, 24, 176, 196, 196, 6, 3, accent); die(c, 64, 216, 116, rolling ? accent : dimmed(accent, .45f), 0x0b0d11, seed >> 3);

  const float px = 232, py = 176, pw = 768, ph = 196; smoothBox(c, px, py, pw, ph, 6, Well); const double step = g.view.step; const int length = std::max<int>(1, q.length); const int64_t cycle = step >= 0 ? int64_t(step / length) : 0; const float now = step >= 0 ? float(step - double(cycle) * length) : -1, x0 = px + 14, wide = pw - 28, one = wide / float(length); const double per = vaultSeqStepsPerBeat(q.clock);
  if (side != VsModulation) {
    for (int s = 0; s <= length; ++s) { const double beat = s / per; const bool bar = std::fabs(beat / 4 - std::round(beat / 4)) < 1e-6, on = std::fabs(beat - std::round(beat)) < 1e-6; if (on) c.rect(int(x0 + float(s) * one), int(py + 10), bar ? 2 : 1, int(ph - 20), bar ? 0x39424e : 0x1d232b); }
    if (!q.on) centre(c, px + pw / 2, py + ph / 2 + 14, pw - 60, "THE RECIPE'S PHRASE", 40, Ash);
    else {
      const bool own = g.scale < 0; const int scale = !own ? hosted && e.parliament ? e.parliament->scale : g.scale : hosted && e.parliament ? e.parliament->scale : int(q.scale), root = hosted && e.parliament ? e.parliament->root : own ? int(q.root) : g.root; static VaultSeqPart part; vaultSeqPart(q, scale, root, cycle, part); int lo = 127, hi = 0; for (int k = 0; k < part.notes; ++k) { lo = std::min<int>(lo, part.note[size_t(k)].note); hi = std::max<int>(hi, part.note[size_t(k)].note); } const int mid = (lo + hi) / 2, span = std::max(14, hi - lo + 2);
      for (int k = 0; k < part.notes; ++k) {
        const auto &n = part.note[size_t(k)]; const float x = x0 + n.at * one, w = std::max(5.f, std::min(n.length, float(length) - n.at) * one - 2); const bool lit = now >= n.at && now < n.at + n.length; const float v = float(n.velocity) / 127.f; const uint32_t col = lit ? Bone : blend(dimmed(accent, .35f), accent, std::clamp((v - .3f) * 1.5f, 0.f, 1.f));
        if (side == VsPitch) { const float h = std::clamp((ph - 24) / float(span), 5.f, 12.f), y = py + ph / 2 - (float(n.note - mid)) * (ph - 24 - h) / float(span) - h / 2; smoothBox(c, x, y, w, h, h / 2, col); } else { const float h = std::max(8.f, (ph - 30) * v * v * 1.1f); smoothBox(c, x, py + ph - 14 - std::min(h, ph - 24), w, std::min(h, ph - 24), 3, dimmed(col, .45f)); smoothBox(c, x, py + ph - 14 - std::min(h, ph - 24), std::min(w, std::max(6.f, one * .5f)), std::min(h, ph - 24), 3, col); }
      }
    }
    if (now >= 0 && q.on) c.rect(int(x0 + now * one), int(py + 6), 3, int(ph - 12), Bone);
  } else {
    static std::array<VaultSeqLane, VaultSeqLanesMax> lane; const double t = std::max(0., step); const int n = q.on ? vaultSeqLanes(q, g.patch.machine, vaultSeqModEpoch(q, t), lane, g.patch.v.data()) : 0; if (!n) centre(c, px + pw / 2, py + ph / 2 + 14, pw - 60, "OFF", 40, Ash);
    const auto &m = vaultMachine(g.patch.machine); const int rows = n > 8 ? 8 : std::max(1, n), columns = n <= 8 ? 1 : n <= 32 ? 4 : 8; const double view = std::max(16., per * 8), from = std::floor(t / view) * view;   // up to eight with their names; more as a wall of them
    if (n && n <= 8) for (int k = 0; k < n; ++k) {
      const auto &l = lane[size_t(k)]; const float h = (ph - 16) / float(rows), y = py + 8 + float(k) * h, size = std::min(24.f, h * .8f); const uint32_t col = k % 2 ? accent : blend(accent, Bone, .4f); text(c, px + 14, y + h / 2 + size * .35f, 220, l.param == VaultSeqTouch ? "TOUCH" : vaultListName(g.patch.machine, l.param), size, Pale);
      const float gx = px + 246, gw = pw - 262; float was = 0; for (int s = 0; s <= int(gw); s += 2) { const double then = from + view * s / gw; const float way = vaultSeqAt(l, then), v = .5f + .46f * (l.depth < 0 && !l.steps ? -way : way), yy = y + h - 4 - v * (h - 8); const float a = s ? std::min(was, yy) : yy, b = s ? std::max(was, yy) : yy; c.rect(int(gx) + s, int(a), 2, std::max(2, int(b - a) + 2), col); was = yy; }
      if (step >= 0) c.rect(int(gx + (t - from) / view * gw), int(y + 2), 3, int(h - 4), Bone);
    }
    else if (n) { const int lines = (n + columns - 1) / columns; const float cw = (pw - 20) / float(columns), ch = (ph - 16) / float(lines); for (int k = 0; k < n; ++k) { const auto &l = lane[size_t(k)]; const float x = px + 10 + float(k % columns) * cw, y = py + 8 + float(k / columns) * ch, v = vaultSeqMoved(l, l.param == VaultSeqTouch ? 0 : g.patch.v[l.param], t); smoothBox(c, x + 2, y + 2, cw - 4, ch - 4, 2, Panel); smoothBox(c, x + 2, y + 2, std::max(4.f, (cw - 4) * v), ch - 4, 2, dimmed(accent, .55f)); if (ch >= 17) text(c, x + 8, y + ch / 2 + std::min(18.f, ch * .7f) * .35f, cw - 16, l.param == VaultSeqTouch ? "TOUCH" : vaultListName(g.patch.machine, l.param), std::min(18.f, ch * .7f), Bone); } }
  }
  const int tiles = nf - 2, left = (tiles + 1) / 2; const float gap = 6, h = std::min(69.f, 375 / float(left) - gap), w = 484;
  for (int k = 0; k < tiles; ++k) {
    const int field = f[k + 2]; const bool on = k + 2 == at, dead = !q.on && field != VfScope && field != VfTempo; const float x = k < left ? 24 : 516, y = 384 + float(k < left ? k : k - left) * (h + gap), b = y + h / 2 + 11; smoothBox(c, x, y, w, h, 6, on ? Lit : Panel); if (on) smoothFrame(c, x, y, w, h, 6, 3, accent);
    const std::string name = vaultSeqFieldName(field), v = vaultSeqFieldText(g, field); const float room = smoothWidth(name, 25) + 18; text(c, x + 18, b, 170, name, 25, on ? accent : Ash); ending(c, x + w - 18, b + 2, w - 36 - std::min(188.f, room), v, 34, dead ? 0x4a525c : on ? Bone : Pale);
  }
}
void drawSettings(Canvas &c, const Editor &e, const VaultState &g) {
  const uint32_t accent = VaultAccent; const bool hosted = e.inParliament(); const int tabs = hosted ? 4 : int(VaultSettingsTabs), tab = std::clamp(g.settingsTab, 0, tabs - 1); static const char *const titles[] = {"SETTINGS", "SEQUENCE", "MIDI", "CONTROLS", "FX", "SPEAKERS"}; text(c, 24, 78, hosted ? 460.f : 250.f, titles[tab], 44, accent);
  for (int t = 0; t < tabs; ++t) { const float w = 112, x = 1000 - float(tabs - t) * (w + 8) + 8; static const char *const n[] = {"SETUP", "SEQ", "MIDI", "CC", "FX", "SPKR"}; smoothBox(c, x, 34, w, 56, 6, t == tab ? accent : Panel); centre(c, x + w / 2, 71, w - 10, n[t], 26, t == tab ? 0x0b0d11 : Ash); }
  if (tab == VtSeq) { drawSequence(c, e, g, hosted); return; }
  if (tab == VtSpeakers) { float meters[SpeakerOutputs]; for (int k = 0; k < SpeakerOutputs; ++k) meters[k] = speakerMeters()[size_t(k)].load(std::memory_order_relaxed); drawSpeakersTab(c, e.speakerMap, g.outboxField, accent, meters, 112, true); return; }
  if (tab == VtCc) {   // eight controls at a time, the chosen one in the middle
    const auto &m = vaultMachine(g.patch.machine); const auto &order = vaultListOrder(g.patch.machine); const int lines = int(order.size()), f = std::clamp(g.ccField, 0, lines - 1), shown = 8, first = std::clamp(f - 3, 0, std::max(0, lines - shown)); const float h = 72;
    for (int k = 0; k < shown && first + k < lines; ++k) {
      const int p = order[size_t(first + k)]; const bool on = first + k == f; const float y = 112 + float(k) * (h + 9); const int cc = g.midi.cc[size_t(p)]; row(c, y, h, on, vaultListName(g.patch.machine, p), on && g.learning ? "LEARN" : cc < 0 ? "NONE" : std::to_string(cc));
      smoothBox(c, 34, y + 12, 8, h - 24, 4, m.param[p].colour == 0x23262a ? 0x4a5058 : m.param[p].colour); if (g.lit[size_t(p)] > 0) smoothDisc(c, 800, y + h / 2, 10, blend(Panel, accent, g.lit[size_t(p)]));
    }
    const float at = float(f) / float(std::max(1, lines - 1)); smoothBox(c, 1008, 112 + at * 590, 8, 48, 4, accent); return;
  }
  if (tab == VtMidi) {
    const auto &m = g.midi; const float h = 63; static const char *const pressure[] = {"ALL NOTES", "LAST NOTE", "EACH NOTE ONLY"}, *const program[] = {"OFF", "SNAPSHOTS", "RECIPES"};
    for (int k = 0; k < VaultMidiSettings; ++k) {
      std::string v; switch (k) {
        case VmChannel: v = m.channel ? std::to_string(int(m.channel)) : "ALL"; break; case VmBend: v = std::to_string(int(m.bend)) + (m.bend == 1 ? " SEMITONE" : " SEMITONES"); break; case VmPressure: v = pressure[m.pressure % VaultPressures]; break;
        case VmTouch: v = g.learning && g.learnFor == VaultParamsMax ? "LEARN" : vaultCcName(m.touchCc); break; case VmProgram: v = program[m.program % VaultPrograms]; break; case VmMpe: v = m.mpe ? "ON" : "OFF"; break; case VmPickup: v = m.pickup ? "ON" : "OFF"; break;
        case VmUsb: v = !e.device.usbAudio ? "OFF" : e.vaultUsb.empty() ? "ON" : e.vaultUsb; break; default: v = ""; }
      const float y = 112 + float(k) * (h + 8); row(c, y, h, k == g.midiField, MidiNames[k], v, 38);
      if (k == VmChannel) { const bool live = g.view.events != 0; smoothDisc(c, 470, y + h / 2, 10, live ? accent : Line); if (live && g.view.lastChannel) text(c, 492, y + h / 2 + 11, 200, std::to_string(g.view.lastChannel) + "  " + (g.view.lastNote >= 0 ? noteName(g.view.lastNote) : ""), 30, Ash); }   // (what came in last: its channel, its note)
    }
    return;
  }
  if (tab == VtFx) {   // REVERB on the left, DELAY on the right
    for (int side = 0; side < 2; ++side) {
      const int first = side ? VaultReverbFields : 0, n = side ? VaultDelayFields : VaultReverbFields; const float x = side ? 520 : 24, w = 480, h = 78; const bool here = (g.fxField >= VaultReverbFields) == (side == 1), live = side ? g.delay.mix > 0 : g.reverb.level > 0 && g.reverb.mix > 0;
      text(c, x + 8, 148, 300, side ? "DELAY" : "REVERB", 38, here ? accent : Ash); smoothDisc(c, x + w - 20, 135, 9, live ? accent : Line);
      for (int k = 0; k < n; ++k) {
        const int field = first + k; const bool on = field == std::clamp(g.fxField, 0, VaultFxFields - 1); const float y = 166 + float(k) * (h + 6), q = float(vaultFxField(const_cast<VaultState &>(g), field)) * .01f; smoothBox(c, x, y, w, h, 6, on ? Lit : Panel); if (on) smoothFrame(c, x, y, w, h, 6, 3, accent);
        text(c, x + 22, y + 44, 210, side || k ? vaultFxName(field) : "LEVEL", 31, on ? accent : Ash); ending(c, x + w - 22, y + 45, 230, vaultFxText(g, field), 36, on ? Bone : Pale); const uint32_t col = on ? accent : dimmed(accent, .5f); const float bx = x + 22, bw = w - 44; smoothBox(c, bx, y + 58, bw, 9, 4, Line);
        if (side && k == VdTone) { const float mid = bx + bw / 2, to = bx + bw * q; if (std::fabs(to - mid) > 2) smoothBox(c, std::min(mid, to), y + 58, std::fabs(to - mid), 9, 4, col); c.rect(int(mid) - 1, int(y + 54), 3, 17, Bone); } else if (q > 0) smoothBox(c, bx, y + 58, std::max(9.f, bw * q), 9, 4, col);
      }
    }
    return;
  }
  int f[12]{}; const int n = vaultSettingFields(hosted, f); const float h = (636 - 12 * float(n - 1)) / float(n); static const char *const names[] = {"RECIPE", "LEVEL", "SCALE", "ROOT", "TEMPO", "REVERB", "PAN", "DELAY", "REVERB", "DELAY", "SYNTH"};
  for (int k = 0; k < n; ++k) {
    const bool on = k == std::clamp(g.settingsField, 0, n - 1); const float y = 120 + float(k) * (h + 12), b = y + h / 2 + 13; std::string v; float q = -9; bool bi = false;
    switch (f[k]) { case VsSynth: v = vaultMachineName(g.patch.machine); break; case VsRecipe: v = vaultRecipeName(g.patch); break; case VsLevel: q = g.level; break; case VsScale: v = g.scale < 0 ? "OFF" : hosted ? "PARLIAMENT'S" : scaleName(g.scale); break; case VsRoot: v = g.scale < 0 ? "" : noteName(60 + g.root).substr(0, 2); break; case VsTempo: v = std::to_string(g.tempo); break; case VsReverb: q = float(g.reverb.level) * .01f; break; case VsEcho: q = float(g.delay.mix) * .01f; break; case VsPan: q = g.pan; bi = true; break; case VsDelay: q = g.delaySend; break; default: q = g.reverbSend; }
    const std::string name = names[f[k]]; if (q < -5) { row(c, y, h, on, name, v, 42); continue; } row(c, y, h, on, name, "", 42);
    const int z = int(std::lround(q * 100)); ending(c, 540, b + 3, 150, bi ? z == 0 ? "CENTRE" : (z < 0 ? "L " : "R ") + std::to_string(std::abs(z)) : std::to_string(z) + "%", 42, on ? Bone : Pale); const uint32_t col = on ? accent : dimmed(accent, .5f); smoothBox(c, 570, y + h / 2 - 9, 400, 18, 9, Line); if (bi) { const float mid = 770, to = mid + 200 * q; if (std::fabs(q) > .01f) smoothBox(c, std::min(mid, to), y + h / 2 - 9, std::fabs(to - mid), 18, 4, col); c.rect(769, int(y + h / 2 - 13), 3, 26, Bone); } else if (q > 0) smoothBox(c, 570, y + h / 2 - 9, std::max(18.f, 400 * q), 18, 9, col);
  }
}
void drawRecipes(Canvas &c, const VaultState &g) {   // families on the left, the one chosen on the right, its levers small beside each
  const auto &f = vaultFamilies(g.patch.machine); if (f.empty()) return; const int n = int(f.size()), fam = std::clamp(g.browseFamily, 0, n - 1), m = int(f[size_t(fam)].recipe.size()), at = std::clamp(g.browseAt, 0, m - 1); const uint32_t accent = VaultAccent;
  text(c, 24, 64, 400, "RECIPES", 46, accent); ending(c, 1000, 64, 200, std::to_string(at + 1) + " / " + std::to_string(m), 40, Pale);
  auto from = [](int k, int count, int shown) { return std::clamp(k - shown / 2, 0, std::max(0, count - shown)); }; auto bar = [&](float x, int first, int shown, int count) { if (count <= shown) return; const float h = 652, y = 100; smoothBox(c, x, y, 6, h, 3, Panel); smoothBox(c, x, y + h * float(first) / float(count), 6, h * float(shown) / float(count), 3, Ash); };
  constexpr int Families = 10, Rows = 7; const int a = from(fam, n, Families), b = from(at, m, Rows);
  for (int k = 0; k < std::min(Families, n); ++k) { const int i = a + k; const float y = 100 + float(k) * 65.2f; const bool on = i == fam; smoothBox(c, 24, y, 312, 59, 6, on ? accent : Panel); text(c, 44, y + 41, 226, f[size_t(i)].name, 31, on ? 0x0b0d11 : Pale); ending(c, 324, y + 40, 50, std::to_string(f[size_t(i)].recipe.size()), 24, on ? 0x2b3340 : Ash); } bar(342, a, Families, n);
  for (int k = 0; k < std::min(Rows, m); ++k) {
    const int i = b + k, r = f[size_t(fam)].recipe[size_t(i)]; const float y = 100 + float(k) * 93.1f; const bool on = i == at, now = r == g.patch.recipe && !g.patch.made; smoothBox(c, 360, y, 628, 87, 6, on ? Lit : Panel); if (on) smoothFrame(c, 360, y, 628, 87, 6, 4, accent);
    VaultPatch p; vaultRecall(p, g.patch.machine, r); smoothBox(c, 374, y + 11, 150, 65, 5, Well); vaultThumb(c, p, 380, y + 15, 138, 58); text(c, 544, y + 57, now ? 396 : 430, vaultRecipeNameOf(g.patch.machine, r), 36, on ? Bone : Pale); if (now) smoothDisc(c, 964, y + 43, 8, accent);
  } bar(996, b, Rows, m);
}
void drawTaking(Canvas &c, const VaultState &g) {   // the card's samples: folders on the left, what is in the one chosen on the right
  const auto &f = *g.shelves; const int n = int(f.size()), at = std::clamp(g.takeShelf, 0, n - 1), m = int(f[size_t(at)].entries.size()), e = std::clamp(g.takeAt, 0, std::max(0, m - 1)); const uint32_t accent = VaultAccent; const auto &k = vaultMachine(g.patch.machine);
  text(c, 24, 64, 600, k.param[std::clamp(g.takeParam, 0, std::max(0, k.params - 1))].name, 46, accent); ending(c, 1000, 64, 260, std::to_string(m ? e + 1 : 0) + " / " + std::to_string(m), 40, Pale); constexpr int Shown = 9; constexpr float High_ = 72.4f; auto from = [](int q, int count) { return std::clamp(q - Shown / 2, 0, std::max(0, count - Shown)); };
  for (int r = 0, a = from(at, n); r < std::min(Shown, n); ++r) { const bool on = a + r == at; const float y = 100 + float(r) * High_; smoothBox(c, 24, y, 352, 66, 6, on ? accent : Panel); text(c, 42, y + 44, 316, f[size_t(a + r)].name, 30, on ? 0x0b0d11 : Pale); }
  for (int r = 0, b = from(e, m); r < std::min(Shown, m); ++r) { const bool on = b + r == e; const float y = 100 + float(r) * High_; smoothBox(c, 392, y, 608, 66, 6, on ? Lit : Panel); if (on) smoothFrame(c, 392, y, 608, 66, 6, 4, accent); text(c, 414, y + 45, 564, f[size_t(at)].entries[size_t(b + r)].name, 33, on ? Bone : Pale); }
}
void drawStrip(Canvas &c, const VaultState &g) {   // what plays, the recipe; the control chosen and where it stands
  const auto &m = vaultMachine(g.patch.machine); c.rect(0, 0, Wide, 46, 0x000000); if (g.playing) smoothShape(c, {{14, 10}, {14, 36}, {38, 23}}, VaultAccent); else smoothBox(c, 14, 12, 22, 22, 3, Ash);
  text(c, 52, 33, 400, vaultRecipeName(g.patch), 28, Bone); const auto &q = m.param[std::clamp(g.at, 0, std::max(0, m.params - 1))];
  if (g.learning) { smoothBox(c, 470, 4, 544, 38, 6, VaultAccent); centre(c, 742, 34, 520, std::string("LEARN  ") + q.name, 29, 0x0b0d11); return; }
  const std::string v = g.cable >= 0 && g.cableAt < m.sources ? m.source[g.cableAt].name : vaultValueText(g.patch, g.at); const float w = std::min(230.f, smoothWidth(v, 31)); ending(c, 1010, 34, 230, v, 31, Bone); ending(c, 1010 - w - 18, 33, 520 - w - 18, q.name, 27, VaultAccent);
}
} // namespace

void drawVaultUI(Canvas &screen, const Editor &e) { if (e.vault) drawVaultPage(screen, e, *e.vault, e.page); else screen.rect(0, 0, screen.w, screen.h, Ink); }
void drawVaultPage(Canvas &screen, const Editor &e, VaultState &g, Page page) {
  static KeptCanvas sheet; const bool same = screen.w == Wide && screen.h == High; Canvas &own = same ? sheet.c : sheet.sized(Wide, High); Canvas &c = same ? screen : own; const bool taking = page == Page::VaultPanel && g.patch.machine >= 0 && g.taking >= 0 && g.shelves && !g.shelves->empty(), panel = page == Page::VaultPanel && g.patch.machine >= 0 && !taking;
  if (panel) { vaultPanel(c, e, g); drawStrip(c, g); } else { c.rect(0, 0, Wide, High, 0x07090c); if (taking) drawTaking(c, g); else if (page == Page::VaultSettings && g.patch.machine >= 0) drawSettings(c, e, g); else if (page == Page::VaultRecipes && g.patch.machine >= 0) drawRecipes(c, g); else if (page == Page::VaultSnapshots || page == Page::VaultSessions) drawBank(c, g, page == Page::VaultSnapshots); else drawShelf(c, g); }
  for (float &l : g.lit) l = std::max(0.f, l - .06f);
  const bool moving = panel && e.noticeDetailSerial == e.noticeSerial && g.patch.machine >= 0 && e.notice == vaultMachine(g.patch.machine).param[std::clamp(g.at, 0, vaultMachine(g.patch.machine).params - 1)].name;   // (the strip says it already; the lever is under the eye)
  if (e.vaultStickBig && g.patch.machine >= 0 && !g.patch.stick.empty()) {   // the right stick being turned: its knob, big, over the half the cursor is not on
    float px = 0, py = 151; if (panel && vaultMachine(g.patch.machine).place) vaultMachine(g.patch.machine).place(g.at, px, py); constexpr float x = 512, r = 138, reach = 2.4f; const float y = panel ? (py > 400 ? 250.f : 560.f) : 384, turn = std::clamp(g.patch.stickTurn, -1.f, 1.f), a = turn * reach;
    auto arc = [&](float from, float to, float thick, uint32_t col) { const int n = std::max(1, int(std::fabs(to - from) * 24)); for (int k = 0; k < n; ++k) { const float a0 = from + (to - from) * float(k) / float(n), a1 = from + (to - from) * float(k + 1) / float(n); smoothLine(c, x + std::sin(a0) * (r - 8), y - std::cos(a0) * (r - 8), x + std::sin(a1) * (r - 8), y - std::cos(a1) * (r - 8), thick, col); } };
    smoothDisc(c, x, y, r + 24, 0x0b0d10); smoothRing(c, x, y, r + 24, 4, VaultAccent); arc(-reach, reach, 10, 0x2b2f34); if (std::fabs(turn) > .001f) arc(0, a, 14, Bone); smoothDisc(c, x, y, r - 32, 0x16191d); smoothLine(c, x + std::sin(a) * 18, y - std::cos(a) * 18, x + std::sin(a) * (r - 48), y - std::cos(a) * (r - 48), 14, Bone); smoothDisc(c, x, y, 12, Bone);
  } else if (!e.notice.empty() && !moving) {
    const bool detail = e.noticeDetailSerial == e.noticeSerial && !e.noticeDetail.empty(); const float h = detail ? 170 : 108, w = panel ? 720 : 976, x = (Wide - w) / 2; float px = 0, py = 151; if (panel && vaultMachine(g.patch.machine).place) vaultMachine(g.patch.machine).place(g.at, px, py);
    const float y = panel ? (py > 400 ? 160.f : 530.f) : High - h - 14;
    smoothBox(c, x, y, w, h, 8, 0x0b0d10); smoothFrame(c, x, y, w, h, 8, 4, VaultAccent); if (detail) { text(c, x + 34, y + 54, w - 68, e.notice, 34, Ash); text(c, x + 34, y + 136, w - 68, e.noticeDetail, 72, Bone); } else centre(c, 512, y + h / 2 + 20, w - 40, e.notice, 56, Bone);
  }
  if (!same) for (int y = 0; y < screen.h; ++y) for (int x = 0; x < screen.w; ++x) screen.pixels[size_t(y) * size_t(screen.w) + size_t(x)] = own.pixels[size_t(y * High / screen.h) * Wide + size_t(x * Wide / screen.w)];
}
} // namespace amalthea
