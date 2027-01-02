// SPDX-License-Identifier: GPL-3.0-or-later
// ATTIC's controls (docs/ATTIC.md, the CHAIN layout).
//   CHAIN page   the chain as tiles across the top, the selected processor's units below as discs.
//                UP / DOWN: the chain, the processor's GLOBAL values, each unit switched on (SHIFT + UP / DOWN: every
//                unit, off ones too). On the chain LEFT / RIGHT choose a processor (F1 / F2 anywhere). Elsewhere LEFT /
//                RIGHT change the value chosen in the strip (FUNC: further); SHIFT + LEFT / RIGHT or B (SHIFT + B
//                back) choose another value. ENTER on a unit: on or off. Y: the processor bypassed or not.
//   A            the MODULATORS page (A again: the chain): UP / DOWN (F1 / F2) a modulator, its values as above.
//   X held       the processor (or, on MODULATORS, the modulator) drawn anew in its kind.
//   SHIFT + B held  (CHAIN) the processor replaced by another kind, chosen in the kind picker.
//   B              (CHAIN) the module's LEVEL (GEN, PLAY, GAIN) or MIX (the effects): one big slider (FUNC: coarse).
//   SHIFT + F1 / F2  (CHAIN) the selected module moved one place along the chain, its wires with it.
//   - + CLEAR (CHAIN, after the modules): - removes the module the cursor came from (SHIFT + ENTER too), + adds a kind
//                   from the picker (up to six), CLEAR empties the chain (modulators and wires too) to start from scratch.
//   - + (MODULATORS, top right): - removes the modulator left, + adds one, its threads into the module chosen on CHAIN.
//   SHIFT + X held  a whole new patch from any recipe.   FUNC + X held  a variation inside the recipe (on MODULATORS:
//                   the modulators and their depths only).
//   PLAY         start / stop (stop lets the tails ring: the audio fades them over a few seconds).
//   Bottom-middle  SNAPSHOTS: hold keeps the whole machine; tap (or ENTER) recalls it over MORPH's SNAPSHOTS time.
//   SHIFT + bottom-middle  SESSIONS (tap loads, hold saves; + above them: a blank session; ENTER: SETTINGS).
//   FUNC + bottom-middle  SETTINGS: SESSION (OUTPUT, ROUTING), MORPH (SNAPSHOTS, RANDOMIZATION), REVERB, SPEAKERS.
#include "core.hpp"
#include "attic.hpp"
#include "attic_perf.hpp"
#include "biofield_reverb.hpp"
#include "space/space_data.hpp"
#include <cctype>
#include <algorithm>
#include <atomic>
#include <thread>
#include <cmath>
#include <cstdio>
#include <cstring>
namespace amalthea {

// ---------------------------------------------------------------------------------------------- the helpers
namespace {
bool startsWith(const char *s, const char *p) { return std::strncmp(s, p, std::strlen(p)) == 0; }
} // namespace
// PLAY's sample as LOAD names it: the file's name without its folder or extension, in capitals (NO SAMPLE: none)
std::string atticSoundShown(const std::string &path) {
  if (path.empty()) return "NO SAMPLE";
  const size_t slash = path.find_last_of('/'), from = slash == std::string::npos ? 0 : slash + 1, dot = path.rfind('.');
  std::string s = path.substr(from, dot != std::string::npos && dot > from ? dot - from : std::string::npos);
  for (auto &c : s) c = char(std::toupper(static_cast<unsigned char>(c)));
  return s;
}

AtticFieldParams atticFieldParams(int kind) {
  AtticFieldParams f;
  const auto &d = atticKind(kind);
  for (int i = 0; i < d.count; ++i) {
    const auto &p = d.params[i];
    if (!(p.flags & ApfUnit)) continue;
    const char *id = p.id;
    if (p.flags & ApfBool) { if (startsWith(id, "active")) f.active = i; continue; }
    if (f.x < 0 && (startsWith(id, "freq") || startsWith(id, "pitch") || startsWith(id, "delay") || startsWith(id, "start"))) f.x = i;
    else if (f.y < 0 && startsWith(id, "gain")) f.y = i;
    else if (f.size < 0 && (startsWith(id, "decay") || startsWith(id, "width"))) f.size = i;
    else if (f.spread < 0 && startsWith(id, "spread")) f.spread = i;
  }
  if (kind == AkClone) {   // CLONE: across, the slice (LOOP SIZE); the dot, its repeats
    f.x = atticParamIndex(d, "size_");
    f.size = atticParamIndex(d, "repeats_");
  }
  if (kind == AkPhase) {   // PHASE: across, Gen1's rate; the dot, A's depth
    f.x = atticParamIndex(d, "gen1_rate_");
    f.size = atticParamIndex(d, "depth_a_");
  }
  if (kind == AkSpace) {   // SPACE: across, the first head's pitch; the dot, its reverb send
    f.x = atticParamIndex(d, "pitch1_");
    f.size = atticParamIndex(d, "reverb_mix_");
  }
  if (kind == AkFilter) f.size = atticParamIndex(d, "res_");     // FILTER: across, its cutoff; the dot, its resonance
  if (kind == AkShift) { f.x = atticParamIndex(d, "hz_"); f.size = atticParamIndex(d, "side_"); }   // SHIFT: its shift; the sideband
  if (kind == AkFreeze) { f.x = atticParamIndex(d, "shift_"); f.size = atticParamIndex(d, "smear_"); }   // FREEZE: its shift; its smear
  if (kind == AkRings) f.size = atticParamIndex(d, "damping_");  // RINGS: its pitch; how long it rings
  if (kind == AkWarps) { f.x = atticParamIndex(d, "algo_"); f.size = atticParamIndex(d, "timbre_"); }   // WARPS: its algorithm; its timbre
  if (kind == AkXr) { f.x = atticParamIndex(d, "time_"); f.y = atticParamIndex(d, "mix_"); f.size = atticParamIndex(d, "regen_"); f.spread = atticParamIndex(d, "density_"); }   // XR: across its TIME, up its MIX; REGEN its size, DENSITY its halo
  if (kind == AkMelt) { f.x = atticParamIndex(d, "delay_"); f.y = atticParamIndex(d, "freq_"); f.size = atticParamIndex(d, "length_"); f.spread = -1; }   // MELT: the plug-in's plane, time across and frequency up (attic_ui.cpp draws its lines)
  if (kind == AkMince) { f.x = atticParamIndex(d, "freq_"); f.y = atticParamIndex(d, "amp_"); f.size = atticParamIndex(d, "size_"); }   // MINCE: the plug-in's square, the frequencies held across, the amplitudes up; its frames
  if (kind == AkVibra) f.size = atticParamIndex(d, "decay_");   // VIBRA: across, its pitch; the dot, how long it rings
  if (kind == AkDist) f.size = atticParamIndex(d, "drive_");   // DIST: across, its band's pitch; the dot, its drive
  if (kind == AkCrush) {   // CRUSH: across, its hold rate; the dot, its bits
    f.x = atticParamIndex(d, "rate_");
    f.size = atticParamIndex(d, "bits_");
  }
  // a kind whose names say nothing: its first two values
  for (int i = 0; i < d.count && (f.x < 0 || f.y < 0); ++i) {
    const auto &p = d.params[i];
    if (!(p.flags & ApfUnit) || (p.flags & ApfBool) || i == f.x || i == f.y || i == f.size || i == f.spread) continue;
    if (f.x < 0) f.x = i; else f.y = i;
  }
  if (kind == Ak914) { f.x = -1; f.y = atticParamIndex(d, "gain_"); }   // 914: a band stands in its place (attic_ui.cpp), up its level
  if (kind == AkGong) { f.x = atticParamIndex(d, "drive_"); f.y = atticParamIndex(d, "wet_"); f.size = atticParamIndex(d, "modulation_"); f.spread = -1; }   // GONG: across its DRIVE, up its WET; MODULATION its size
  return f;
}
bool atticUnitOn(const AtticProcessor &p, int unit) {
  const auto &d = atticKind(p.kind);
  if (unit < 0 || unit >= d.units) return false;
  const int a = atticFieldParams(p.kind).active;
  return a < 0 || p.v[size_t(atticSlot(d, a, unit))] > 0;
}
int atticUnitsUsed(const AtticProcessor &p) {
  int n = 0;
  for (int u = 0; u < atticKind(p.kind).units; ++u) n += atticUnitOn(p, u);
  return n;
}
// HOLE shows only what its algorithm uses (ODC's panels), VIBRA what its units' models use: every other kind, everything.
namespace {
bool vibraShows(const AtticProcessor &q, const char *id) {
  const bool string = std::strcmp(id, "stiffness") == 0 || std::strcmp(id, "position") == 0, body = std::strcmp(id, "bandwidth") == 0;
  if (!string && !body) return true;
  const auto &d = atticKind(AkVibra);
  const int m = atticParamIndex(d, "model_");
  for (int u = 0; u < d.units; ++u)
    if (atticUnitOn(q, u)) { const long k = std::lround(q.v[size_t(atticSlot(d, m, u))]); if (string ? k == 1 : k >= 2) return true; }
  return false;
}
bool shows(const AtticProcessor *q, const char *id) {
  if (q && q->kind == AkVibra) return vibraShows(*q, id);
  if (!q || q->kind != AkHole) return true;
  const auto &d = atticKind(AkHole);
  const int alg = int(std::lround(q->v[size_t(atticSlot(d, atticParamIndex(d, "algorithm")))]));
  auto is = [&](const char *x) { return std::strcmp(id, x) == 0; };
  auto any = [&](std::initializer_list<int> a) { for (int k : a) if (k == alg) return true; return false; };
  if (is("low_cut") || is("high_cut")) return any({0, 1, 3, 5});
  if (is("saturation")) return alg == 0;
  if (is("spread")) return any({0, 3});
  if (is("crossfeed")) return any({0, 1, 2, 3});
  if (is("smoothing")) return any({1, 2});
  if (is("reflect")) return alg == 1;
  if (is("color")) return any({2, 4});
  if (is("random") || is("regen_pre")) return alg == 2;
  if (is("quantize")) return any({2, 4, 5});
  if (is("window") || is("heads") || is("repitch")) return alg == 4;
  if (is("grain_pitch") || is("pitch_random") || is("grain_size") || is("scatter") || is("regrain")) return alg == 5;
  if (is("speed_")) return any({2, 4});
  if (is("taps_")) return alg == 3;
  if (startsWith(id, "tap")) {   // tapK_: as many as the longer line uses
    if (alg != 3) return false;
    const int t = atticParamIndex(d, "taps_");
    float most = 1;
    for (int u = 0; u < d.units; ++u) if (atticUnitOn(*q, u)) most = std::max(most, q->v[size_t(atticSlot(d, t, u))]);
    return std::atoi(id + 3) <= int(std::lround(most));
  }
  return true;
}
} // namespace
int atticGlobalParams(int kind, int *params, const AtticProcessor *q) {
  const auto &d = atticKind(kind);
  int n = 0;
  for (int i = 0; i < d.count && n < 64; ++i) if (!(d.params[i].flags & ApfUnit) && shows(q, d.params[i].id)) params[n++] = i;
  return n;
}
int atticUnitParams(int kind, int *params, const AtticProcessor *q) {
  const auto &d = atticKind(kind);
  const int a = atticFieldParams(kind).active;
  int n = 0;
  for (int i = 0; i < d.count && n < 64; ++i) if ((d.params[i].flags & ApfUnit) && i != a && shows(q, d.params[i].id)) params[n++] = i;
  return n;
}
std::string atticParamName(const AtticParamDef &p) {
  std::string s = p.id;
  while (!s.empty() && s.back() == '_') s.pop_back();
  for (auto &c : s) c = c == '_' ? ' ' : char(std::toupper(static_cast<unsigned char>(c)));
  if (s == "DRYWET") s = "MIX";
  if (s == "FREQ") s = p.max == 1 ? "FREQUENCY" : "PITCH";   // (MELT's and MINCE's are no notes)
  if (s == "AMP" && (p.flags & ApfUnit)) s = "AMPLITUDE";
  if (s == "LOFI") s = "LO-FI";   // (XR, as AuDelay names it)
  if (s == "CHAIN1" || s == "CHAIN2") s = std::string("CHAIN ") + s.back();   // (GONG's, as Gong Amp names them)
  if (s == "MONO ON" || s == "STEREO ON" || s == "RESONATE ON") s.resize(s.size() - 3);   // (GONG's microphone switches: ON or OFF is the value)
  return s;
}
std::string atticValueText(const AtticParamDef &p, float v) {
  char b[48];
  const char *id = p.id;
  if (p.flags & ApfBool) return v > 0.5f ? "ON" : "OFF";
  // (the modulators from Attic for iOS: LFO's WAVE, FOLLOW's FLOOR, CHAOS's SPEED)
  if (std::strcmp(id, "wave") == 0) { static const char *n[] = {"SINE", "TRIANGLE", "SQUARE", "SAW UP", "SAW DOWN"}; return n[std::clamp(int(std::lround(v)), 0, 4)]; }
  if (std::strcmp(id, "floor") == 0) { std::snprintf(b, sizeof b, "%.0f DB", double(v)); return b; }
  if (std::strcmp(id, "speed") == 0) { std::snprintf(b, sizeof b, "X%.2f", double(v)); return b; }
  if (std::strcmp(id, "algorithm") == 0) {   // HOLE's, as ODC names them
    static const char *n[] = {"SHORES", "MECCA", "CACTUS", "THERMAL", "MIRAGE", "SKY VALLEY"};
    return n[std::clamp(int(std::lround(v)), 0, 5)];
  }
  // MELT's and MINCE's (GRM's units)
  if (std::strcmp(id, "size") == 0) { std::snprintf(b, sizeof b, "%d", 256 << std::clamp(int(std::lround(v)), 0, 9)); return b; }
  if (std::strcmp(id, "size_") == 0 && p.max == 11) { std::snprintf(b, sizeof b, "%d", 4 << std::clamp(int(std::lround(v)), 0, 11)); return b; }
  if (std::strcmp(id, "freq_") == 0 && p.max == 1) {
    if (!(p.flags & ApfHz)) { std::snprintf(b, sizeof b, "%d%%", int(std::lround(v * 100))); return b; }
    const double hz = double(v) * v * 22050;
    if (hz >= 1000) std::snprintf(b, sizeof b, "%.1f KHZ", hz / 1000);
    else std::snprintf(b, sizeof b, "%.0f HZ", hz);
    return b;
  }
  if (std::strcmp(id, "angle_") == 0) { std::snprintf(b, sizeof b, std::fabs(v) < 0.5f ? "0 DEG" : "%+.0f DEG", double(v)); return b; }
  if (std::strcmp(id, "aux_") == 0) { static const char *n[] = {"OFF", "SOUND", "CHANNEL"}; return n[std::clamp(int(std::lround(v)), 0, 2)]; }
  if (std::strcmp(id, "next_") == 0) { std::snprintf(b, sizeof b, "+%d CH", int(std::lround(v))); return b; }
  // CLONE's (Replicant's names)
  if (std::strcmp(id, "size_") == 0) { const int k = std::clamp(int(std::lround(v)), 0, 7); std::snprintf(b, sizeof b, "1/%d", 1 << (7 - k)); return b; }
  if (std::strcmp(id, "size_mode_") == 0) {
    static const char *n[] = {"NORMAL", "DOTTED", "TRIPLET", "QUARTER", "QUINTUPLET", "SEXTUPLET", "SEPTUPLET", "OCTUPLET", "NONTUPLET"};
    return n[std::clamp(int(std::lround(v)), 0, 8)];
  }
  if (std::strcmp(id, "stutter_division") == 0) { std::snprintf(b, sizeof b, "1/%d", 1 << (7 - std::clamp(int(std::lround(v)), 0, 6))); return b; }
  if (std::strcmp(id, "delay_time") == 0) {
    static const char *n[] = {"1/64", "1/32", "1/24", "1/16", "1/12", "3/32", "1/8", "1/6", "3/16", "1/4", "1/3", "3/8", "1/2"};
    return n[std::clamp(int(std::lround(v)), 0, 12)];
  }
  // PHASE's switches (PhaseThree's names)
  {
    struct Names { const char *id; const char *n[3]; };
    static const Names sw[] = {{"gen1_ctrl", {"MOD", "MAN", ""}}, {"gen1_shape", {"SQUARE", "SINE", ""}}, {"gen2_shape", {"SQUARE", "SINE", ""}},
                               {"a_stages", {"SIX", "TWELVE", ""}}, {"b_stages", {"SIX", "TWELVE", ""}}, {"a_sweep", {"MOD", "GEN1", ""}},
                               {"b_input", {"IN A", "OUT A", "IN B"}}, {"b_sweep", {"GEN 1", "GEN 2", "MOD"}}, {"b_dir", {"REVERSE", "NORMAL", ""}}};
    for (const auto &s : sw) if (std::strcmp(id, s.id) == 0) return s.n[std::clamp(int(std::lround(v)), 0, s.n[2][0] ? 2 : 1)];
  }
  // DIST's (Biztortion's units) and CRUSH's
  if (std::strcmp(id, "width_") == 0 && p.max == 120) { std::snprintf(b, sizeof b, "%.0f ST", double(v)); return b; }
  // FILTER's, SHIFT's, FREEZE's, RINGS', WARPS', XR's
  if (std::strcmp(id, "out") == 0) { std::snprintf(b, sizeof b, "%+.1f DB", double(v)); return b; }
  if (std::strcmp(id, "mode_") == 0) { static const char *n[] = {"LOW PASS", "BAND PASS", "HIGH PASS", "NOTCH", "ALL PASS", "PEAK"}; return n[std::clamp(int(std::lround(v)), 0, 5)]; }
  if (std::strcmp(id, "res_") == 0) { std::snprintf(b, sizeof b, "Q %.2f", double(v)); return b; }
  if (std::strcmp(id, "side_") == 0) {
    if (v > 0.98f) return "UP";
    if (v < -0.98f) return "DOWN";
    if (std::fabs(v) < 0.02f) return "RING";
    std::snprintf(b, sizeof b, "%s %d%%", v > 0 ? "UP" : "DOWN", int(std::lround(std::fabs(v) * 100))); return b;
  }
  if (std::strcmp(id, "shift_") == 0) { std::snprintf(b, sizeof b, "%+.1f ST", double(v)); return b; }
  if (std::strcmp(id, "model_") == 0 && p.max == 23) {   // PLAITS', in the module's order
    static const char *n[] = {"VA VCF", "PHASE DIST", "SIX-OP A", "SIX-OP B", "SIX-OP C", "TERRAIN", "STRINGS", "CHIPTUNE", "VA PAIR", "FOLDER", "FM", "FORMANT",
                              "HARMONIC", "WAVETABLE", "CHORDS", "SPEECH", "SWARM", "NOISE", "PARTICLE", "STRING", "MODAL", "KICK", "SNARE", "HI-HAT"};
    return n[std::clamp(int(std::lround(v)), 0, 23)];
  }
  if (std::strcmp(id, "patch_") == 0) return atticVaultPatch(p.max == AtticGendynPatches - 1 ? AkGendyn : AkSyncla, int(std::lround(v)));
  if (std::strcmp(id, "variant_") == 0) { const int k = int(std::lround(v)); return k <= 0 ? "OFF" : std::to_string(k); }
  if (std::strcmp(id, "output_") == 0) {   // PLAITS' two jacks, and between them
    if (v < 0.01f) return "OUT";
    if (v > 0.99f) return "AUX";
    std::snprintf(b, sizeof b, "AUX %d%%", int(std::lround(v * 100))); return b;
  }
  if (std::strcmp(id, "decay_") == 0 && p.max == 1) { std::snprintf(b, sizeof b, "%d%%", int(std::lround(v * 100))); return b; }   // (PLAITS', SYNCLA's and GENDYN's: a knob, no time)
  if (std::strcmp(id, "model_") == 0) {   // VIBRA's
    static const char *n[] = {"KARPLUS", "STRING", "BAR", "TUNED BAR", "GLASS", "BOWL", "MEMBRANE", "BELL", "PLATE", "CLAMPED", "TUBE"};
    return n[std::clamp(int(std::lround(v)), 0, 10)];
  }
  if (std::strcmp(id, "bandwidth") == 0 && p.max == 1) { std::snprintf(b, sizeof b, "%.2f OCT", double(v)); return b; }   // 914's
  // GONG's (Gong Amp's names and laws)
  if (std::strcmp(id, "pitch") == 0 && (p.flags & ApfInt)) { static const char *n[] = {"LOW", "NORMAL", "HIGH"}; return n[std::clamp(int(std::lround(v)), 0, 2)]; }
  if (std::strcmp(id, "dynamic") == 0) return std::lround(v) >= 1 ? "HI" : "LO";
  if ((std::strcmp(id, "wet_") == 0 || std::strcmp(id, "dry") == 0) && p.max == 1) {   // 4 x^2 to unity at the middle, then 1 + 6 (x - 0.5)
    const float g = v <= 0.5f ? 4 * v * v : 1 + 6 * (v - 0.5f);
    if (g < 0.001f) return "-INF";
    std::snprintf(b, sizeof b, "%+.1f DB", double(20 * std::log10(g))); return b;
  }
  if (std::strcmp(id, "trip_speed_") == 0) { std::snprintf(b, sizeof b, "%.2f HZ", double(std::exp(v * 7.6009026f - 4.6051702f))); return b; }   // (free; with SYNC a division of the bar)
  if (std::strcmp(id, "tail") == 0 && v >= 63.99f) return "FULL";
  if (std::strcmp(id, "model") == 0) return v >= 0.5f ? "STRING" : "MODAL";
  if (std::strcmp(id, "modes") == 0) { std::snprintf(b, sizeof b, "%d MODES", int(std::lround(v))); return b; }
  if (std::strcmp(id, "input") == 0) { std::snprintf(b, sizeof b, "%+.1f DB", double(v)); return b; }
  if (std::strcmp(id, "algo_") == 0) {   // Warps' six, and the blend between two neighbours
    static const char *n[] = {"XFADE", "FOLD", "DIODE", "RING", "XOR", "COMPARE"};
    const float a = std::clamp(v, 0.f, 1.f) * 5.f;
    const int i = std::clamp(int(std::lround(a)), 0, 5);
    if (std::fabs(a - float(i)) < 0.1f) return n[i];
    const int lo = std::min(int(a), 4);
    std::snprintf(b, sizeof b, "%s>%s", n[lo], n[lo + 1]); return b;
  }
  if (std::strcmp(id, "partner_") == 0) { std::snprintf(b, sizeof b, "+%d CH", int(std::lround(v))); return b; }
  if (std::strcmp(id, "left") == 0 || std::strcmp(id, "right") == 0) { std::snprintf(b, sizeof b, "CH %d", int(std::lround(v))); return b; }
  if (std::strcmp(id, "drive_") == 0 || (std::strcmp(id, "drive") == 0 && p.max > 1) || std::strcmp(id, "peak") == 0) { std::snprintf(b, sizeof b, "%+.1f DB", double(v)); return b; }
  if (std::strcmp(id, "sine_freq_") == 0 || std::strcmp(id, "tanh_slope") == 0) { std::snprintf(b, sizeof b, "X%.2f", double(v)); return b; }
  if (std::strcmp(id, "symmetry") == 0) { std::snprintf(b, sizeof b, "%+d%%", int(std::lround(v))); return b; }
  if (std::strcmp(id, "peak_q") == 0) { std::snprintf(b, sizeof b, "Q %.2f", double(v)); return b; }
  if (std::strcmp(id, "slope") == 0 && (p.flags & ApfInt)) { std::snprintf(b, sizeof b, "%d DB", 12 * (std::clamp(int(std::lround(v)), 0, 3) + 1)); return b; }
  if (std::strcmp(id, "bits_") == 0) { std::snprintf(b, sizeof b, "%.1f BITS", double(v)); return b; }
  // SPACE's (SpaceFields' names)
  if (std::strcmp(id, "ir") == 0) {
    std::string n = sf::irName(std::clamp(int(std::lround(v)), 0, sf::kIrCount - 1));
    for (char &ch : n) ch = char(std::toupper(static_cast<unsigned char>(ch)));
    return n;
  }
  if (std::strcmp(id, "rec_mode") == 0) {
    static const char *n[] = {"AUTO", "SIGNAL", "READY", "FIXED", "MANUAL", "DIRECT"};
    return n[std::clamp(int(std::lround(v)), 0, 5)];
  }
  if (std::strcmp(id, "reverse") == 0) return v > 0.5f ? "ON" : "OFF";
  if (std::strcmp(id, "mode") == 0) { static const char *n[] = {"MIX", "DUCK", "SEND"}; return n[std::clamp(int(std::lround(v)), 0, 2)]; }
  if (std::strcmp(id, "tempo") == 0) { std::snprintf(b, sizeof b, "%d BPM", int(std::lround(v))); return b; }
  if (std::strcmp(id, "repeat_decay") == 0) { std::snprintf(b, sizeof b, "-%.1f DB", double(v)); return b; }
  if (std::strcmp(id, "stutter_pitch") == 0) { std::snprintf(b, sizeof b, "%+.1f ST", double(v)); return b; }
  if (std::strcmp(id, "redukt_bits") == 0) { std::snprintf(b, sizeof b, "%.1f BITS", double(v)); return b; }
  if (std::strcmp(id, "level") == 0 || (p.min == -40 && p.max == 6)) {
    if (v <= -40 + 0.01f) return "-INF";
    std::snprintf(b, sizeof b, "%+.1f DB", double(v)); return b;
  }
  if (p.min == 0 && p.max == 100) { std::snprintf(b, sizeof b, "%d%%", int(std::lround(v))); return b; }
  if (std::strcmp(id, "quantize") == 0) {
    static const char *n[] = {"FREE", "SEMITONE", "FIFTH", "OCTAVE"};
    return n[std::clamp(int(std::lround(v)), 0, 3)];
  }
  if (p.flags & ApfHz) {
    if (v >= 1000) std::snprintf(b, sizeof b, "%.1f KHZ", double(v / 1000));
    else std::snprintf(b, sizeof b, v < 10 ? "%.2f HZ" : "%.0f HZ", double(v));
    return b;
  }
  if (p.flags & ApfSec) { std::snprintf(b, sizeof b, v < 1 ? "%.0f MS" : "%.2f S", double(v < 1 ? v * 1000 : v)); return b; }
  if (std::strcmp(id, "speed_") == 0) { std::snprintf(b, sizeof b, "X%.2f", double(v)); return b; }
  if (std::strcmp(id, "grain_pitch") == 0) { std::snprintf(b, sizeof b, "%+.1f ST", double(v)); return b; }
  if (std::strcmp(id, "heads") == 0) { std::snprintf(b, sizeof b, "%.1f", double(v)); return b; }
  if (p.flags & ApfInt) { std::snprintf(b, sizeof b, "%d", int(std::lround(v))); return b; }
  if (std::strstr(id, "gain") || std::strcmp(id, "trim") == 0) {
    if (v <= p.min + 0.01f && p.min <= -100) return "-INF";
    std::snprintf(b, sizeof b, "%.1f DB", double(v)); return b;
  }
  if (startsWith(id, "freq") || startsWith(id, "pitch")) {   // MIDI note numbers: the note and its cents
    static const char *names[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
    const int n = int(std::lround(v)), cents = int(std::lround((v - float(n)) * 100));
    std::snprintf(b, sizeof b, "%s%d%s%+d", names[((n % 12) + 12) % 12], n / 12 - 1, cents ? " " : "", cents);
    if (!cents) std::snprintf(b, sizeof b, "%s%d", names[((n % 12) + 12) % 12], n / 12 - 1);
    return b;
  }
  if (std::strstr(id, "decay") == id || std::strcmp(id, "time") == 0 || std::strcmp(id, "delay") == 0 || std::strcmp(id, "smooth") == 0 || std::strcmp(id, "predelay") == 0) {
    std::snprintf(b, sizeof b, v < 1 ? "%.0f MS" : "%.2f S", double(v < 1 ? v * 1000 : v)); return b;
  }
  if (std::strcmp(id, "freq") == 0) { std::snprintf(b, sizeof b, "%.2f HZ", double(v)); return b; }
  if (std::strcmp(id, "transpose") == 0) { std::snprintf(b, sizeof b, "%+.1f ST", double(v)); return b; }
  if (std::strcmp(id, "ratio") == 0) { std::snprintf(b, sizeof b, "X%.3f", double(v)); return b; }
  if (p.min >= 0 && p.max <= 1) { std::snprintf(b, sizeof b, "%d%%", int(std::lround(v * 100))); return b; }
  if (p.min >= -1 && p.max <= 1) { std::snprintf(b, sizeof b, "%+d%%", int(std::lround(v * 100))); return b; }
  std::snprintf(b, sizeof b, "%.2f", double(v));
  return b;
}
float atticStepValue(const AtticParamDef &p, float v, int d, bool coarse) {
  if (p.flags & ApfBool) return v > 0.5f ? 0.f : 1.f;
  if (p.flags & ApfInt) return std::clamp(std::round(v) + float(d * (coarse ? 4 : 1)), p.min, p.max);
  const float n = std::clamp(atticToNorm(p, v) + float(d) * (coarse ? 0.1f : 0.01f), 0.f, 1.f);
  return atticFromNorm(p, n);
}
namespace {
const AtticParamDef MorphDef{"morph", 0, AtticMorphMax, 1, 0.25f, 0};
constexpr float MorphLeast = 0.05f;   // (under it nothing is heard to morph: OFF is the next step down)
} // namespace
float atticMorphNorm(float seconds) { return std::clamp(atticToNorm(MorphDef, seconds), 0.f, 1.f); }
float atticMorphStep(float seconds, int d, bool coarse) {
  if (seconds < MorphLeast && d > 0) return MorphLeast;
  const float v = atticFromNorm(MorphDef, std::clamp(atticToNorm(MorphDef, seconds) + float(d) * (coarse ? 0.1f : 0.02f), 0.f, 1.f));
  return v < MorphLeast ? 0.f : v;
}
std::string atticMorphText(float seconds) {
  if (seconds <= 0) return "OFF";
  char b[32];
  std::snprintf(b, sizeof b, seconds < 10 ? "%.2f S" : "%.1f S", double(seconds));
  return b;
}
const char *atticMorphName(int what) { static const char *n[] = {"SNAPSHOTS", "RANDOMIZATION"}; return n[std::clamp(what, 0, AtticMorphs - 1)]; }
float &atticMorphTime(AtticState &s, int what) { return what == AmtRandom ? s.randomMorph : s.morph; }
void atticMorphTo(AtticState &s, int what) { s.morphWhat = what; ++s.morphSerial; }

int atticModuleSetting(int kind, const char **name) {
  const char *id = "mix";
  const char *word = "MIX";
  switch (kind) {
    case AkGen: case AkPlay: case AkPlaits: case AkSyncla: case AkGendyn: id = "global_gain"; word = "LEVEL"; break;
    case AkGain: id = "gain"; word = "LEVEL"; break;
    case AkComb: id = "drywet"; break;
    case AkClone: case AkPhase: case AkSpace: id = "level"; word = "LEVEL"; break;
    default: break;
  }
  if (name) *name = word;
  return atticParamIndex(atticKind(kind), id);
}

int atticModuleSend(int kind) { return atticIsSource(kind) ? atticParamIndex(atticKind(kind), "send") : -1; }

void atticLoadCancel(AtticState &g) {
  if (!g.loading) return;
  g.loading = false;
  if (g.loadIndex < int(g.patch.chain.size())) {
    auto &q = g.patch.chain[size_t(g.loadIndex)];
    if (q.kind == AkPlay && q.source != g.loadWas) { q.source = g.loadWas; ++g.audition; }
  }
}
std::vector<std::pair<std::string, int>> atticShelfGroups(const std::vector<AtticShelf> &shelves) {
  std::vector<std::pair<std::string, int>> groups;
  for (int k = 0; k < int(shelves.size()); ++k)
    if (groups.empty() || groups.back().first != shelves[size_t(k)].group) groups.push_back({shelves[size_t(k)].group, k});
  return groups;
}

int atticPickerKinds(bool mods, int *kinds) {
  int n = 0;
  if (mods) { for (int k = 0; k < AtticModKinds; ++k) kinds[n++] = k; return n; }
  for (int g = 0; g < AtticGroups; ++g)
    for (int k = 0; k < AtticKinds; ++k) if (atticKindGroup(k) == g && (k != AkSpace || atticSpaceAvailable())) kinds[n++] = k;
  return n;
}
int atticKindGroup(int kind) {
  switch (kind) {
    case AkGen: case AkPlaits: case AkSyncla: case AkGendyn: return AgGens;
    case AkPlay: case AkHole: case AkFreeze: case AkMince: return AgHybrid;   // (PLAY: a sound from the card, or a take of what reaches it. MINCE: what reaches it, a sound from the card, or both. HOLE and FREEZE: what they hold goes on by itself)
    default: return AgFx;
  }
}
const char *atticGroupName(int group) { static const char *n[] = {"GENS", "FX", "HYBRID"}; return n[std::clamp(group, 0, AtticGroups - 1)]; }

int atticSettingFields(bool hosted, int *f) {
  if (hosted) { f[0] = AsfOutput; f[1] = AsfPan; f[2] = AsfDelay; f[3] = AsfReverb; f[4] = AsfMorph; f[5] = AsfRandomMorph; f[6] = AsfPitchGlide; f[7] = AsfRouting; return 8; }
  f[0] = AsfOutput; f[1] = AsfRouting; return 2;
}

const char *atticReverbFieldName(int f) { static const char *n[] = {"DECAY", "PREDELAY", "WIDTH", "LOW", "HIGH", "LEVEL"}; return n[std::clamp(f, 0, AtticReverbFields - 1)]; }
int &atticReverbField(AtticReverb &r, int f) {
  int *v[] = {&r.decay, &r.predelay, &r.width, &r.low, &r.high, &r.level};
  return *v[std::clamp(f, 0, AtticReverbFields - 1)];
}
float atticReverbTail(const AtticReverb &r) { return .15f + masterReverbSeconds(r.decay) / 6.9f; }   // (GRANOLA's)

void atticBlank(AtticState &s, uint32_t seed, AtticBudget b) {
  s = AtticState{};
  s.seed = seed ? seed : 1;
  s.budget = b;
  int r = -1;
  s.patch = atticDrawPatch(r, s.seed, b);
  s.recipe = std::max(0, r);
  atticDrawRoutes(s.patch, s.routing, s.routeChannels, s.seed ^ 0x2f6b1d3u);
}

void AtticDrawJob::run() {
  budget.speakers = channels;   // (the draws give the speakers there are a unit each: atticCoverSpeakers)
  switch (kind) {
    case AdNew: {
      if (!kinds.empty()) { int r = -1; patch = atticDrawPatchKinds(r, seed, kinds, budget); recipe = std::max(0, r); break; }
      // AUTO: another kind of patch, of other modules than the one there is, as far as chance allows
      AtticPast past;
      past.recipes = drawn;
      for (const auto &q : patch.chain) past.kinds.push_back(q.kind);
      int r = -1;
      patch = atticDrawPatch(r, seed, budget, past); recipe = std::max(0, r);
      break;
    }
    case AdVary: patch = atticVary(patch, recipe, seed); break;
    case AdModulators: patch = atticVaryModulators(patch, recipe, seed); break;
    case AdReplace: atticReplaceProcessor(patch, recipe, index, seed, budget, choice); break;
    case AdAdd: atticAddProcessor(patch, recipe, choice, seed, budget); break;
    case AdRemove: atticRemoveProcessor(patch, index); break;
    case AdAddMod: atticAddModulator(patch, recipe, choice, index, seed); break;
    case AdRemoveMod: atticRemoveModulator(patch, index); break;
    case AdAddUnit: choice = atticAddUnit(patch, recipe, index, seed, budget) ? 1 : 0; break;
    case AdRemoveUnit: choice = atticRemoveUnit(patch, index, seed) ? 1 : 0; break;
    case AdModulator: atticRedrawModulator(patch, recipe, index, seed); break;
    case AdProcessor: atticRedrawProcessor(patch, recipe, index, seed, budget); break;
  }
  // ROUTING: whatever was drawn anew sends its channels to the speakers as the session's ROUTING draws them
  const uint32_t rs = seed ^ 0x51ed27u;
  const int last = int(patch.chain.size()) - 1;
  if (kind == AdNew || kind == AdVary) atticDrawRoutes(patch, routing, channels, rs);
  else if ((kind == AdProcessor || kind == AdReplace) && index >= 0 && index <= last) atticDrawRoute(patch.chain[size_t(index)], routing, channels, rs);
  else if (kind == AdAdd && last >= 0) atticDrawRoute(patch.chain[size_t(last)], routing, channels, rs);
  done.store(true, std::memory_order_release);
}

// ---------------------------------------------------------------------------------------------- the editor
bool Editor::atticPoll() {
  if (!atticDrawing || !atticDrawing->done.load(std::memory_order_acquire)) return false;
  if (undoDepth > 0) return atticLand();   // (drawn within the action itself: its step)
  bool landed = false;
  ++undoDepth;
  recorded(Action::RandomizeColumn, [&] { landed = atticLand(); });
  --undoDepth;
  return landed;
}
bool Editor::atticLand() {
  auto job = std::move(atticDrawing);
  if (job->thread.joinable()) job->thread.join();
  if (job->dropped || !attic || !atticMode || attic->born != job->born) return false;   // (undone while it drew; left, or another ATTIC since)
  auto &g = *attic;
  const float stickTurn = g.patch.stickTurn;   // (the right stick may have turned while it drew)
  const int keptKind = job->kind == AdReplace && job->index < int(g.patch.chain.size()) ? g.patch.chain[size_t(job->index)].kind : -1;
  g.patch = std::move(job->patch);
  atticStickTo(g.patch, stickTurn);
  g.recipe = job->recipe;
  g.selected = std::clamp(g.selected, 0, std::max(0, int(g.patch.chain.size()) - 1));
  g.modSelected = std::clamp(g.modSelected, 0, std::max(0, int(g.patch.mods.size()) - 1));
  if (job->kind == AdNew) {
    g.row = std::min(g.row, 0); g.focus = 0;
    g.drawn.push_back(g.recipe);
    if (g.drawn.size() > AtticPastRecipes) g.drawn.erase(g.drawn.begin());
  }
  if (job->kind == AdNew || job->kind == AdVary) { g.row = std::min(g.row, 0); g.activeSnap = -1; }
  if (job->kind == AdModulators) g.activeSnap = -1;
  if (job->kind == AdAdd) { g.selected = std::max(0, int(g.patch.chain.size()) - 1); g.row = -1; }
  if (job->kind == AdRemove) { g.selected = std::clamp(job->index, 0, std::max(0, int(g.patch.chain.size()) - 1)); g.row = -1; }
  if (job->kind == AdAddMod) g.modSelected = std::max(0, int(g.patch.mods.size()) - 1);
  if (job->kind == AdRemoveMod) g.modSelected = std::clamp(job->index, 0, std::max(0, int(g.patch.mods.size()) - 1));
  if (job->kind == AdProcessor && g.row > 0 && !g.patch.chain.empty() && !atticUnitOn(g.patch.chain[size_t(g.selected)], g.row - 1)) g.row = 0;
  // the X gestures go over MORPH's RANDOMIZATION time (a module, unit or modulator added, removed or replaced: at once)
  if (job->kind == AdNew || job->kind == AdVary || job->kind == AdModulators || job->kind == AdModulator || job->kind == AdProcessor) atticMorphTo(g, AmtRandom);
  ++g.revision; revision++;
  notice = job->kind == AdNew ? "NEW PATCH" : job->kind == AdVary ? atticRecipeName(g.recipe) : job->kind == AdModulators ? "MODULATORS"
         : job->kind == AdModulator ? std::string(atticModName(g.patch.mods[size_t(g.modSelected)].kind)) + " " + std::to_string(g.modSelected + 1)
         : std::string(atticKindName(g.patch.chain[size_t(g.selected)].kind)) + " " + std::to_string(g.selected + 1);
  noticeDetail = job->kind == AdNew ? atticRecipeName(g.recipe) : job->kind == AdVary || job->kind == AdModulators ? "VARIATION" : "NEW";
  if (job->kind == AdReplace) noticeDetail = keptKind >= 0 && g.patch.chain[size_t(g.selected)].kind == keptKind ? "KEPT" : "REPLACED";
  if (job->kind == AdAdd) noticeDetail = "ADDED";
  if (job->kind == AdRemove) { notice = "MODULE " + std::to_string(job->index + 1); noticeDetail = "REMOVED"; }
  if (job->kind == AdAddMod && !g.patch.mods.empty()) { notice = std::string(atticModName(g.patch.mods.back().kind)) + " " + std::to_string(g.patch.mods.size()); noticeDetail = "ADDED"; }
  if (job->kind == AdRemoveMod) { notice = "MODULATOR " + std::to_string(job->index + 1); noticeDetail = "REMOVED"; }
  if (job->kind == AdAddUnit || job->kind == AdRemoveUnit) {
    const auto &q = g.patch.chain[size_t(g.selected)];
    if (g.row > 0 && !atticUnitOn(q, g.row - 1)) g.row = 0;
    notice = std::string(atticKindName(q.kind)) + " " + std::to_string(g.selected + 1);
    noticeDetail = job->choice ? std::to_string(atticUnitsUsed(q)) + " UNITS" : job->kind == AdAddUnit ? "FULL" : "LAST ONE";
  }
  noticeMs = 900; noticeDetailSerial = ++noticeSerial;
  return true;
}

// ---------------------------------------------------------------------------------------------- the right stick
bool Editor::atticStickHere() const { return atticMode && attic && !inLifeblood() && ((int(page) >= int(Page::AtticChain) && int(page) <= int(Page::AtticSettings)) || page == Page::AtticPerf); }

// ---------------------------------------------------------------------------------------------- PERFORMANCE
bool Editor::atticPerfHere() const { return atticMode && attic && !parliamentMode && !inLifeblood() && exitStage == ExitStage::None; }
bool Editor::atticPerfOn() const { return atticPerf && atticPerf->on; }
void Editor::atticPerfHold() {
  if (!atticPerfHere()) return;
  if (!atticPerf) atticPerf = std::make_shared<AtticPerf>();
  auto &g = *attic;
  g.picking = g.confirmRemove = g.moduleOpen = false;
  if (!atticPerf->on) {
    atticLoadCancel(g);   // (PERF keeps the machine as it was, not a sample being auditioned)
    atticPerfStart(*atticPerf, g);
    atticPerfBack = page == Page::AtticPerf ? Page::AtticChain : page;
    page = Page::AtticPerf;
    notice = "PERFORMANCE ON"; noticeDetail.clear(); noticeMs = 900; ++noticeSerial;
  } else {
    atticPerfEnd();
    notice = "PERFORMANCE OFF"; noticeDetail.clear(); noticeMs = 900; ++noticeSerial;
  }
  revision++;
}
void Editor::atticPerfTap() {
  if (!atticPerfHere()) return;
  if (!atticPerfOn()) { notice = "HOLD FOR PERFORMANCE"; noticeDetail.clear(); noticeMs = 900; ++noticeSerial; revision++; return; }
  auto &g = *attic;
  g.picking = g.confirmRemove = g.moduleOpen = false;
  atticLoadCancel(g);
  if (page == Page::AtticPerf) page = atticPerfBack;
  else { atticPerfBack = page; page = Page::AtticPerf; }
  revision++;
}
void Editor::atticPerfEnd() {
  if (!atticPerfOn()) return;
  auto &p = *atticPerf;
  if (attic && p.base) {   // (the machine as it was; PLAY as the performer left it)
    atticPerfRestore(*attic, *p.base);
    ++attic->revision;
  }
  p.on = false; p.base.reset(); p.mode = -1; p.held = 0; ++p.serial;
  if (page == Page::AtticPerf) page = atticPerfBack;
  forgetUndo();   // (no step back into what the performance did)
}
bool Editor::atticStickTurn(float turns) {
  if (!atticStickHere() || !atticStickTo(attic->patch, attic->patch.stickTurn + turns)) return false;
  ++attic->revision; revision++;
  return true;
}
void Editor::atticStickClick() {
  if (!atticStickHere()) return;
  auto &g = *attic;
  auto say = [&](const std::string &value) { notice = "STICK"; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; revision++; };
  if (atticDrawing) { notice = "DRAWING"; noticeDetail.clear(); noticeMs = 600; ++noticeSerial; return; }   // (what it draws keeps off the targets there are)
  const bool clear = shift;
  if (clear && g.patch.stick.empty()) { say("NO TARGETS"); return; }
  uint32_t seed = project.seed ^ g.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ 0x5bd1e995u;
  if (entropy) seed ^= randomNext(entropy);
  ++undoDepth;   // (a step of the undo history, as a press)
  recorded(Action::RandomizeColumn, [&] {
    if (clear) { atticClearStick(g.patch); ++g.revision; say("CLEARED"); return; }
    const int n = atticDrawStick(g.patch, seed ? seed : 1);
    ++g.revision;
    say(n ? std::to_string(n) + (n == 1 ? " TARGET" : " TARGETS") : "NOTHING FREE");
  });
  --undoDepth;
}

void Editor::openAttic() {
  static uint64_t births = 0;
  if (!attic) {
    attic = std::make_shared<AtticState>();
    uint32_t s = project.seed ^ 0x47524d41u;
    if (entropy) s ^= randomNext(entropy);
    if (!s) s = 1;
    atticBlank(*attic, s);
    attic->born = ++births;
  }
  atticMode = true;
  page = Page::AtticChain;
  attic->playing = false;
  ++attic->revision;
}

// F1 / F2 alone go from module to module (modulators on their page); SHIFT + F1 / F2 move the module along the chain.
void Editor::atticAction(Action a) {
  if (!attic) openAttic();
  auto &g = *attic;
  auto say = [&](const std::string &name, const std::string &value) { notice = name; noticeDetail = value; noticeMs = 900; noticeDetailSerial = ++noticeSerial; };
  auto plain = [&](const std::string &text, int ms = 1100) { notice = text; noticeDetail.clear(); noticeMs = ms; ++noticeSerial; };
  auto changed = [&] { ++g.revision; revision++; };
  auto fresh = [&](uint32_t salt) {
    uint32_t seed = project.seed ^ uint32_t(g.revision * 0x9e3779b9u) ^ uint32_t((g.selected + 1) * salt) ^ g.seed;
    if (entropy) seed ^= randomNext(entropy);
    return seed ? seed : 1u;
  };
  const int procs = int(g.patch.chain.size()), mods = int(g.patch.mods.size());
  // after the chain: CLEAR (FUNC + UP adds a module, FUNC + DOWN removes one); after the modulators - and (under
  // twelve) +
  const int clearAt = procs, tiles = clearAt + 1;
  const int modMinusAt = mods, modPlusAt = mods < AtticModsMax ? mods + 1 : -1;
  const int modRows = mods + (modPlusAt >= 0 ? 2 : 1);
  g.selected = std::clamp(g.selected, 0, std::max(0, tiles - 1));
  g.modSelected = std::clamp(g.modSelected, 0, std::max(0, modRows - 1));
  g.removeTarget = std::clamp(g.removeTarget, 0, std::max(0, procs - 1));
  g.modRemoveTarget = std::clamp(g.modRemoveTarget, 0, std::max(0, mods - 1));
  auto toChain = [&] { page = Page::AtticChain; g.sessionNew = false; };

  if (a == Action::ShiftDown || a == Action::ShiftUp) { shift = a == Action::ShiftDown; revision++; return; }
  if (a == Action::Shift2Down || a == Action::Shift2Up) { shift2 = a == Action::Shift2Down; return; }
  // ---- PLAY's LOAD: the folders (the groups LEFT / RIGHT, their folders UP / DOWN, ENTER opens one; NONE: no sample),
  //      then a folder's samples (UP / DOWN, SHIFT by five; LEFT / RIGHT the folder before or after), each heard in the
  //      module as the cursor reaches it. ENTER keeps it; R2 (or B) goes back up to the folders, then closes; L2 closes.
  //      Closed without ENTER, the module has its sample again. PLAY still starts and stops; nothing else is taken.
  if (g.loading) {
    const auto &shelves = atticShelves ? *atticShelves : std::vector<AtticShelf>{};
    const int ns = int(shelves.size());
    if (page != Page::AtticChain || g.loadIndex >= procs || g.patch.chain[size_t(g.loadIndex)].kind != AkPlay || !ns) {
      atticLoadCancel(g); atticShelves.reset(); revision++;   // (left by another way: its sample again, if it is still there)
    } else if (a != Action::Play) {
      auto &q = g.patch.chain[size_t(g.loadIndex)];
      auto hear = [&](const std::string &path) { if (q.source != path) { q.source = path; ++g.audition; } };
      auto entryAt = [&] { const auto &e = shelves[size_t(g.loadShelf)].entries; return g.loadEntry < int(e.size()) ? e[size_t(g.loadEntry)].path : std::string(); };
      auto close = [&](bool keep) {
        if (!keep) hear(g.loadWas);
        else {
          if (q.source != g.loadWas) { g.activeSnap = -1; changed(); }   // (one step of the undo history: the sample it had before LOAD)
          say(std::string(atticKindName(AkPlay)) + " " + std::to_string(g.loadIndex + 1), atticSoundShown(q.source));
        }
        g.loading = false; atticShelves.reset(); revision++;
      };
      g.loadShelf = std::clamp(g.loadShelf, 0, ns - 1);
      if (a == Action::Back) { close(false); return; }
      if (a == Action::Home || a == Action::Cancel || a == Action::TrackSettings) {
        if (!g.loadFolder) { g.loadFolder = true; hear(g.loadWas); revision++; }
        else close(false);
        return;
      }
      if (g.loadFolder) {
        const auto groups = atticShelfGroups(shelves);
        int gi = 0;
        while (gi + 1 < int(groups.size()) && groups[size_t(gi + 1)].second <= g.loadShelf) ++gi;
        const int first = groups[size_t(gi)].second, end = gi + 1 < int(groups.size()) ? groups[size_t(gi + 1)].second : ns;
        if (a == Action::Left || a == Action::Right) {
          const int n = int(groups.size());
          gi = (gi + (a == Action::Right ? 1 : n - 1)) % n;
          g.loadShelf = groups[size_t(gi)].second; revision++; return;
        }
        if (a == Action::Up || a == Action::Down) { g.loadShelf = std::clamp(g.loadShelf + (a == Action::Down ? 1 : -1) * (shift ? 5 : 1), first, end - 1); revision++; return; }
        if (a == Action::Enter) {
          if (shelves[size_t(g.loadShelf)].entries.empty()) { if (g.loadShelf == 0) { hear(""); close(true); } return; }   // (NONE: no sample)
          g.loadFolder = false; g.loadEntry = 0; hear(entryAt()); revision++;
        }
        return;
      }
      const int n = int(shelves[size_t(g.loadShelf)].entries.size());
      if (a == Action::Left || a == Action::Right) {   // the folder before or after (never NONE)
        for (int k = 0; k < ns; ++k) {
          g.loadShelf = (g.loadShelf + (a == Action::Right ? 1 : ns - 1)) % ns;
          if (!shelves[size_t(g.loadShelf)].entries.empty()) break;
        }
        g.loadEntry = 0; hear(entryAt()); revision++; return;
      }
      if (!n) return;
      g.loadEntry = std::clamp(g.loadEntry, 0, n - 1);
      if (a == Action::Up || a == Action::Down) { g.loadEntry = std::clamp(g.loadEntry + (a == Action::Down ? 1 : -1) * (shift ? 5 : 1), 0, n - 1); hear(entryAt()); revision++; return; }
      if (a == Action::Enter) { hear(entryAt()); close(true); }
      return;
    }
  }
  // L2 (beside SHIFT, Action::Back): the CHAIN view, whatever is open. R2 (beside FUNC, Action::Home): one step back:
  // a question, the picker, the module's panel, another page, then the strip's rows back up to the chain.
  if (a == Action::Back) {
    g.picking = g.confirmRemove = g.moduleOpen = false;
    toChain(); g.row = -1;
    revision++; return;
  }
  if (a == Action::Home) {
    if (g.confirmRemove) g.confirmRemove = false;
    else if (g.picking) g.picking = false;
    else if (g.moduleOpen) g.moduleOpen = false;
    else if (page != Page::AtticChain) toChain();
    else if (g.row > 0) g.row = 0;
    else g.row = -1;
    revision++; return;
  }
  if (a == Action::Play) { g.playing = !g.playing; plain(g.playing ? "PLAY" : "STOP", 600); revision++; return; }
  if (a == Action::Patterns) { if (page == Page::AtticSnapshots) toChain(); else page = Page::AtticSnapshots; revision++; return; }
  if (a == Action::Session) { if (page == Page::AtticSessions) toChain(); else page = Page::AtticSessions; revision++; return; }
  if (a == Action::Mixer) { if (page == Page::AtticSettings) toChain(); else { page = Page::AtticSettings; g.settingsField = 0; } revision++; return; }
  if (a == Action::ColumnSettings) { page = page == Page::AtticMods ? Page::AtticChain : Page::AtticMods; revision++; return; }

  // ---- PERFORMANCE's page: the channels (X mutes / unmutes one by hand), the MODE tiles (X starts one, again draws it
  //      anew; OPEN stops it and clears the hand mutes), PACE (LEFT / RIGHT, FUNC coarse). UP / DOWN between the rows.
  if (page == Page::AtticPerf) {
    if (!atticPerfOn()) { page = atticPerfBack; revision++; return; }
    auto &p = *atticPerf;
    const int lanes = atticPerfLanes(p);
    const int modeRows = (AtticPerfTiles + 2) / 3, paceRow = 1 + modeRows;
    auto cols = [&](int row) { return row == 0 ? lanes : row == paceRow ? 1 : std::min(3, AtticPerfTiles - (row - 1) * 3); };
    p.row = std::clamp(p.row, 0, paceRow);
    p.col = std::clamp(p.col, 0, cols(p.row) - 1);
    if (a == Action::Up || a == Action::Down) {
      const int was = p.row;
      p.row = std::clamp(p.row + (a == Action::Down ? 1 : -1), 0, paceRow);
      if (was == 0 && p.row == 1) p.col = std::min(2, p.col * 3 / std::max(1, lanes));        // (about below it)
      else if (was == 1 && p.row == 0) p.col = std::min(lanes - 1, (p.col * lanes + 1) / 3);
      p.col = std::clamp(p.col, 0, cols(p.row) - 1);
      revision++; return;
    }
    if (a == Action::Left || a == Action::Right) {
      const int d = a == Action::Right ? 1 : -1;
      if (p.row == paceRow) p.pace = std::clamp(p.pace + d * (shift2 ? .2f : .05f), 0.f, 1.f);
      else p.col = (p.col + d + cols(p.row)) % cols(p.row);
      revision++; return;
    }
    if (a == Action::RandomizerOptions || a == Action::RandomizeColumn || a == Action::Enter) {
      if (p.row == 0) p.held ^= uint16_t(1u << p.col);
      else if (p.row < paceRow) {
        const int tile = (p.row - 1) * 3 + p.col;
        if (tile >= AgmOpen) { p.mode = -1; p.held = 0; }
        else { p.mode = tile; ++p.serial; }
      }
      revision++; return;
    }
    if (a == Action::Cancel) { page = atticPerfBack; revision++; return; }
    return;
  }

  // ---- the three X gestures (on the CHAIN and MODULATORS pages), and SHIFT + B held (LockParams) on CHAIN: the
  //      selected processor replaced by another kind
  // a draw on the worker thread (one at a time); its result lands in atticPoll
  auto startJob = [&](AtticDrawKind kind, int index, int choice, uint32_t seed) {
    if (atticDrawing) { plain("DRAWING", 600); return; }
    auto job = std::make_shared<AtticDrawJob>();
    job->patch = g.patch; job->recipe = g.recipe; job->born = g.born; job->budget = g.budget;
    job->kind = kind; job->index = index; job->choice = choice; job->seed = seed;
    job->routing = g.routing; job->channels = g.routeChannels;
    atticDrawing = job;
    if (atticAsyncDraws) { plain("DRAWING", 2000); AtticDrawJob *j = job.get(); job->thread = std::thread([j] { j->run(); }); }   // (the editor owns the job and joins it)
    else { job->run(); atticPoll(); }
  };
  // FUNC + DOWN's question: ENTER removes the module, anything else keeps it
  if (g.confirmRemove) {
    if (a == Action::ShiftDown || a == Action::ShiftUp) return;
    g.confirmRemove = false;
    if (a == Action::Enter && page == Page::AtticChain && g.selected < procs) startJob(AdRemove, g.selected, -1, 1);
    revision++;
    return;
  }
  // the kind picker: three across (as the home screen); ENTER adds or replaces, CANCEL closes
  if (g.picking) {
    if (page != (g.pickMods ? Page::AtticMods : Page::AtticChain)) { g.picking = false; }
    else {
      int list[AtticKinds + AtticModKinds];
      const int kinds = atticPickerKinds(g.pickMods, list);   // (SPACE: the owner's Brick only)
      int at = 0;
      for (int k = 0; k < kinds; ++k) if (list[k] == g.pickItem) at = k;
      // the processors: GENS, FX and HYBRID, a tab each (F1 / F2). LEFT and RIGHT go on into the next one, UP and DOWN stay
      auto group = [&](int k) { return g.pickMods ? 0 : atticKindGroup(list[k]); };
      const int tab = group(at);
      int first = at, last = at;
      while (first > 0 && group(first - 1) == tab) --first;
      while (last + 1 < kinds && group(last + 1) == tab) ++last;
      if (a == Action::Left) at = (at + kinds - 1) % kinds;
      else if (a == Action::Right) at = (at + 1) % kinds;
      else if (a == Action::Up) { if (at - 3 >= first) at -= 3; }
      else if (a == Action::Down) { if (at + 3 <= last) at += 3; else if ((at - first) / 3 < (last - first) / 3) at = last; }
      else if (a == Action::NextTrack && !g.pickMods) at = (last + 1) % kinds;
      else if (a == Action::PrevTrack && !g.pickMods) { at = (first + kinds - 1) % kinds; const int to = group(at); while (at > 0 && group(at - 1) == to) --at; }
      g.pickItem = list[at];
      if (a == Action::Cancel) g.picking = false;
      else if (a == Action::Enter) {
        g.picking = false;
        if (g.pickMods) {   // a modulator of that kind, its threads into the module selected on the chain
          if (!procs) plain("NO MODULES", 700);
          else startJob(AdAddMod, g.selected < procs ? g.selected : g.removeTarget, g.pickItem, fresh(0x85ebca6bu));   // (into the module chosen on CHAIN)
        }
        else if (g.pickAdd) startJob(AdAdd, procs, g.pickItem, fresh(0x1b873593u));
        else if (procs && g.patch.chain[size_t(g.selected)].kind == g.pickItem) plain("SAME KIND", 700);
        else if (procs) startJob(AdReplace, g.selected, g.pickItem, fresh(0x3c6ef372u));
      }
      revision++;
      return;
    }
  }
  if (a == Action::LockParams && page == Page::AtticChain) {   // SHIFT + B held: the processor replaced by another kind
    if (!procs || g.selected >= procs) return;
    g.picking = true; g.pickAdd = false; g.pickMods = false; g.pickItem = g.patch.chain[size_t(g.selected)].kind; revision++;   // (the kind chosen)
    return;
  }
  if (a == Action::RandomizeColumn && (page == Page::AtticChain || page == Page::AtticMods)) {
    if (atticDrawing) { plain("DRAWING", 600); return; }   // (one at a time)
    auto job = std::make_shared<AtticDrawJob>();
    job->patch = g.patch; job->recipe = g.recipe; job->born = g.born; job->budget = g.budget;
    job->routing = g.routing; job->channels = g.routeChannels;   // (the routes and the units drawn for the speakers there are)
    if (shift && !shift2) { job->kind = AdNew; job->drawn = g.drawn; if (job->drawn.empty()) job->drawn.push_back(g.recipe); job->seed = fresh(0x6b43a9b5u); }   // SHIFT + X held: a whole new patch, any recipe
    else if (shift2 && !shift) { job->kind = page == Page::AtticMods ? AdModulators : AdVary; job->seed = fresh(0x7feb352du); }   // FUNC + X held: a variation (on MODULATORS: the modulators only)
    else if (page == Page::AtticMods) {
      if (!mods || g.modSelected >= mods) { plain("NO MODULATORS", 800); return; }
      job->kind = AdModulator; job->index = g.modSelected; job->seed = fresh(0x2545f491u);
    } else {
      if (!procs || g.selected >= procs) return;
      job->kind = AdProcessor; job->index = g.selected; job->seed = fresh(0x0b4e2f17u);
    }
    atticDrawing = job;
    if (atticAsyncDraws) { plain("DRAWING", 2000); AtticDrawJob *j = job.get(); job->thread = std::thread([j] { j->run(); }); }   // (the editor owns the job and joins it)
    else { job->run(); atticPoll(); }
    return;
  }

  // ---- SESSIONS (and SETTINGS behind ENTER)
  if (page == Page::AtticSessions) {
    int &slot = g.sessionSlot;
    const int count = AtticSessionSlots;
    if (g.sessionNew) {
      if (a == Action::Down || a == Action::Left || a == Action::Right) { g.sessionNew = false; revision++; }
      else if (a == Action::Cancel) toChain();
      else if (a == Action::Enter) { attic.reset(); openAttic(); plain("NEW SESSION", 1000); }
      return;
    }
    if (a == Action::Up && slot < 8) { g.sessionNew = true; revision++; return; }
    if (a == Action::Left) slot = (slot + count - 1) % count;
    if (a == Action::Right) slot = (slot + 1) % count;
    if (a == Action::Up) slot = (slot + count - 8) % count;
    if (a == Action::Down) slot = (slot + 8) % count;
    if (a == Action::Cancel) { toChain(); return; }
    if (a == Action::Enter) { page = Page::AtticSettings; g.settingsField = 0; revision++; return; }
    if (a == Action::LoadSession) g.sessionRequest = 1;
    if (a == Action::SaveSession) g.sessionRequest = 2;
    revision++;
    return;
  }
  if (page == Page::AtticSettings) {
    if (a == Action::Cancel || a == Action::Enter) { toChain(); revision++; return; }
    // Standalone: SESSION, MORPH, REVERB and SPEAKERS, F1 / F2 between them. A seat: its TRACK only (its MORPH times on it).
    const int tabs = parliamentMode ? 1 : int(AtticSettingsTabs);
    if (g.settingsTab >= tabs) g.settingsTab = 0;
    if ((a == Action::PrevTrack || a == Action::NextTrack) && tabs > 1) { g.settingsTab = (g.settingsTab + (a == Action::NextTrack ? 1 : tabs - 1)) % tabs; revision++; return; }
    auto morphStep = [&](int what, int d) {
      float &v = atticMorphTime(g, what);
      v = atticMorphStep(v, d, shift || shift2);
      changed(); say(parliamentMode ? (what == AmtRandom ? "RANDOM MORPH" : "SNAP MORPH") : atticMorphName(what), atticMorphText(v));
    };
    auto glideStep = [&](int d) { g.pitchGlide = d > 0; changed(); say("PITCH GLIDE", g.pitchGlide ? "ON" : "OFF"); };
    if (g.settingsTab == AtbMorph) {   // MORPH: UP / DOWN what morphs, LEFT / RIGHT how long (SHIFT: further); PITCH GLIDE off / on
      int &f = g.morphField;
      f = std::clamp(f, 0, AtticMorphRows - 1);
      if (a == Action::Up || a == Action::Down) { f = (f + (a == Action::Down ? 1 : AtticMorphRows - 1)) % AtticMorphRows; revision++; return; }
      if (a == Action::Left || a == Action::Right) { const int d = a == Action::Right ? 1 : -1; if (f == AtticMorphGlideRow) glideStep(d); else morphStep(f, d); }
      return;
    }
    if (g.settingsTab == AtbReverb) {   // REVERB: UP / DOWN a field, LEFT / RIGHT its value (SHIFT: by ten)
      int &f = g.reverbField;
      f = std::clamp(f, 0, AtticReverbFields - 1);
      if (a == Action::Up || a == Action::Down) { f = (f + (a == Action::Down ? 1 : AtticReverbFields - 1)) % AtticReverbFields; revision++; return; }
      if (a != Action::Left && a != Action::Right) return;
      int &v = atticReverbField(g.reverb, f);
      v = std::clamp(v + (a == Action::Right ? 1 : -1) * (shift || shift2 ? 10 : 1), 0, 100);
      changed(); say(atticReverbFieldName(f), std::to_string(v) + "%");
      return;
    }
    if (g.settingsTab == AtbSpeakers) { bool moved = false; if (speakersAction(g.speakers, g.outboxField, a, moved) && moved) { revision++; } return; }   // SPEAKERS
    int fields[8];
    const int nf = atticSettingFields(parliamentMode, fields);   // (a PARLIAMENT seat: its track settings, no MODE)
    g.settingsField = std::clamp(g.settingsField, 0, nf - 1);
    if (a == Action::Up || a == Action::Down) { g.settingsField = (g.settingsField + (a == Action::Down ? 1 : nf - 1)) % nf; revision++; return; }
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (!d) return;
    const bool coarse = shift || shift2;
    switch (fields[g.settingsField]) {
      case AsfMorph: morphStep(AmtSnapshots, d); break;
      case AsfRandomMorph: morphStep(AmtRandom, d); break;
      case AsfPitchGlide: glideStep(d); break;
      case AsfOutput:
        g.level = std::clamp(std::round((g.level + float(d) * (coarse ? 0.1f : 0.01f)) * 100) / 100, 0.f, 1.f);
        changed(); say(parliamentMode ? "LEVEL" : "OUTPUT", std::to_string(int(std::lround(g.level * 100))) + "%");
        break;
      case AsfPan: {
        g.pan = std::clamp(std::round((g.pan + float(d) * (coarse ? 0.1f : 0.02f)) * 100) / 100, -1.f, 1.f);
        const int q = int(std::lround(g.pan * 100));
        changed(); say("PAN", q == 0 ? "CENTRE" : (q < 0 ? "L " : "R ") + std::to_string(std::abs(q)));
        break;
      }
      case AsfRouting: {   // every processor's route drawn again the new way
        const int r = std::clamp(g.routing + d, 0, AtticRoutings - 1);
        if (r != g.routing) { g.routing = r; atticDrawRoutes(g.patch, g.routing, g.routeChannels, g.seed ^ uint32_t(++g.revision * 0x9e3779b1u)); changed(); }
        say("ROUTING", atticRoutingName(g.routing));
        break;
      }
      case AsfDelay: case AsfReverb: {
        float &v = fields[g.settingsField] == AsfDelay ? g.delaySend : g.reverbSend;
        v = std::clamp(std::round((v + float(d) * (coarse ? 0.1f : 0.01f)) * 100) / 100, 0.f, 1.f);
        changed(); say(fields[g.settingsField] == AsfDelay ? "DELAY" : "REVERB", std::to_string(int(std::lround(v * 100))) + "%");
        break;
      }
      default: break;
    }
    return;
  }

  // ---- SNAPSHOTS: the whole machine, sixty-four times (eight a row)
  if (page == Page::AtticSnapshots) {
    int &slot = g.snapSlot;
    slot = std::clamp(slot, 0, AtticSnapshots - 1);
    if (a == Action::Left) slot = (slot + AtticSnapshots - 1) % AtticSnapshots;
    if (a == Action::Right) slot = (slot + 1) % AtticSnapshots;
    if (a == Action::Up) slot = (slot + AtticSnapshots - 8) % AtticSnapshots;
    if (a == Action::Down) slot = (slot + 8) % AtticSnapshots;
    if (a == Action::Cancel) { toChain(); return; }
    if (a == Action::SavePattern) {   // hold: kept
      auto c = std::make_shared<AtticState>();
      c->patch = g.patch; c->recipe = g.recipe; c->level = g.level; c->playing = g.playing; c->seed = g.seed; c->morph = g.morph; c->randomMorph = g.randomMorph;
      c->routing = g.routing; c->routeChannels = g.routeChannels; c->reverb = g.reverb;
      g.snap[size_t(slot)] = c; g.activeSnap = slot;
      changed(); say("SNAPSHOT " + std::to_string(slot + 1), "STORED");
      return;
    }
    if (a == Action::LoadPattern || a == Action::Enter) {   // tap: recalled over MORPH's SNAPSHOTS time (this session's, not the one stored)
      const auto sn = g.snap[size_t(slot)];
      if (!sn) { plain("EMPTY SNAPSHOT", 800); return; }
      const bool wasPlaying = g.playing;
      g.patch = sn->patch; g.recipe = sn->recipe; g.level = sn->level; g.playing = sn->playing;
      g.reverb = sn->reverb;
      g.routing = sn->routing; g.routeChannels = sn->routeChannels;   // (another count of speakers: the main loop draws the routes again)
      atticMorphTo(g, AmtSnapshots);   // (other modules: the audio crossfades to them as long)
      g.selected = std::clamp(g.selected, 0, std::max(0, int(g.patch.chain.size()) - 1));
      g.modSelected = std::clamp(g.modSelected, 0, std::max(0, int(g.patch.mods.size()) - 1));
      g.morphFromSnap = g.activeSnap; g.morphToSnap = slot;
      g.row = std::min(g.row, 0); g.activeSnap = slot;
      changed();
      if (g.morph > 0 && wasPlaying) notice.clear();   // (SNAPSHOTS' overlay shows it going there, where the notice would be)
      else say("SNAPSHOT " + std::to_string(slot + 1), "RECALLED");
      return;
    }
    revision++;
    return;
  }

  // a value strip: params (indices into def), the focus, the value array; LEFT / RIGHT change, SHIFT moves the focus
  auto strip = [&](const AtticKindDef &def, const int *params, int n, int unit, float *values, const std::string &who) -> bool {
    int &focus = page == Page::AtticMods ? g.modFocus : g.focus;
    if (n <= 0) return false;
    focus = std::clamp(focus, 0, n - 1);
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (a == Action::TrackSettings || (shift && d)) {
      const int step = a == Action::TrackSettings ? (shift ? -1 : 1) : d;
      focus = (focus + step + n) % n;
      const auto &p = def.params[params[focus]];
      if (&def == &atticKind(AkPlay) && std::strcmp(p.id, "global_play") == 0 && g.selected < procs) { say(who + " LOAD", atticSoundShown(g.patch.chain[size_t(g.selected)].source)); return true; }   // (LOAD, in its place)
      say(who + " " + atticParamName(p), atticValueText(p, values[atticSlot(def, params[focus], unit)]));
      return true;
    }
    if (!d) return false;
    const auto &p = def.params[params[focus]];
    float &v = values[atticSlot(def, params[focus], unit)];
    v = atticStepValue(p, v, d, shift2);
    changed(); say(who + " " + atticParamName(p), atticValueText(p, v));
    return true;
  };

  // ---- MODULATORS
  if (page == Page::AtticMods) {
    if (a == Action::Cancel) { toChain(); revision++; return; }
    if (modRows <= 0) return;
    if (a == Action::Up || a == Action::Down || a == Action::PrevTrack || a == Action::NextTrack) {
      const bool down = a == Action::Down || a == Action::NextTrack;
      if (g.modSelected < mods) g.modRemoveTarget = g.modSelected;   // (the - tile removes the one left)
      g.modSelected = (g.modSelected + (down ? 1 : modRows - 1)) % modRows; revision++;
      return;
    }
    if (g.modSelected >= mods) {   // the - and + tiles: LEFT / RIGHT between them, ENTER
      if ((a == Action::Left || a == Action::Right) && modPlusAt >= 0) { g.modSelected = g.modSelected == modMinusAt ? modPlusAt : modMinusAt; revision++; }
      else if (a == Action::Enter && g.modSelected == modMinusAt) {
        if (!mods) plain("NONE", 700);
        else startJob(AdRemoveMod, g.modRemoveTarget, -1, 1);
      } else if (a == Action::Enter) { g.picking = true; g.pickMods = true; g.pickAdd = true; g.pickItem = AmAgitation; revision++; }
      return;
    }
    if (!mods) return;
    auto &m = g.patch.mods[size_t(g.modSelected)];
    const auto &def = atticModKindDef(m.kind);
    int params[64], n = 0;
    for (int i = 0; i < def.count && n < 64; ++i) params[n++] = i;
    strip(def, params, n, 0, m.v.data(), atticModName(m.kind));
    return;
  }

  // ---- the CHAIN
  if (page != Page::AtticChain) { g.moduleOpen = false; return; }
  // B: the selected module's one setting (LEVEL for a source, MIX for an effect); LEFT / RIGHT, B / ENTER / CANCEL close
  if (g.moduleOpen) {
    if (!procs || g.selected >= procs) { g.moduleOpen = false; revision++; return; }
    auto &q = g.patch.chain[size_t(g.selected)];
    const char *word = "";
    const int pi = atticModuleSetting(q.kind, &word);
    if (a == Action::TrackSettings || a == Action::Enter || a == Action::Cancel || pi < 0) { g.moduleOpen = false; revision++; return; }
    const int si = atticModuleSend(q.kind);   // (a source: LEVEL and SEND, UP / DOWN between them; PLAY: SAMPLE too)
    const int rows = si < 0 ? 1 : q.kind == AkPlay && atticSounds && !atticSounds->empty() ? 3 : 2;
    g.moduleRow = std::clamp(g.moduleRow, 0, rows - 1);
    if ((a == Action::Up || a == Action::Down) && rows > 1) { g.moduleRow = (g.moduleRow + (a == Action::Down ? 1 : rows - 1)) % rows; revision++; return; }
    const int d = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (!d) return;
    if (g.moduleRow == 2) {   // SAMPLE: the next or previous sound of the library (FUNC: ten at a time), heard at once
      const auto &list = *atticSounds;
      const int n = int(list.size());
      int at = -1;
      for (int k = 0; k < n; ++k) if (list[size_t(k)].path == q.source) { at = k; break; }
      const int step = shift2 ? 10 : 1;
      at = at < 0 ? (d > 0 ? 0 : n - 1) : ((at + d * step) % n + n) % n;
      q.source = list[size_t(at)].path;
      changed();   // (the panel shows its name and shape: no popup over it)
      return;
    }
    const auto &def = atticKind(q.kind);
    const int p = g.moduleRow == 1 && si >= 0 ? si : pi;
    float &v = q.v[size_t(atticSlot(def, p))];
    v = atticStepValue(def.params[p], v, d, shift2);   // (FUNC: coarse, as the value strip)
    changed(); say(std::string(atticKindName(q.kind)) + " " + std::to_string(g.selected + 1) + " " + (p == si ? "SEND" : word), atticValueText(def.params[p], v));
    return;
  }
  // FUNC + UP: a module added (the kind picker); FUNC + DOWN: the selected module removed, after a question
  if (shift2 && !shift && (a == Action::Up || a == Action::Down)) {
    if (a == Action::Up) {
      if (procs >= AtticManualMax) { plain("CHAIN FULL", 800); return; }
      g.picking = true; g.pickAdd = true; g.pickMods = false; g.pickItem = procs ? AkComb : AkGen; revision++;
    } else if (!procs || g.selected >= procs) plain("NO MODULE", 700);
    else { g.confirmRemove = true; revision++; }
    return;
  }
  // FUNC + RIGHT / LEFT on a module (its tile or its field): a unit added, drawn in the recipe; a unit removed at random
  if (shift2 && !shift && (a == Action::Left || a == Action::Right) && g.row <= 0 && g.selected < procs) {
    if (atticKind(g.patch.chain[size_t(g.selected)].kind).units <= 0) { plain("NO UNITS", 700); return; }
    startJob(a == Action::Right ? AdAddUnit : AdRemoveUnit, g.selected, -1, fresh(a == Action::Right ? 0x27d4eb2fu : 0x165667b1u));
    return;
  }
  if (a == Action::TrackSettings && !shift && !shift2 && g.selected < procs && procs) {
    g.moduleOpen = true; g.moduleRow = 0; revision++;
    if (g.patch.chain[size_t(g.selected)].kind == AkPlay) atticSounds = std::make_shared<const std::vector<AtticSoundEntry>>(atticSoundList());   // (SAMPLE: the card as it is now)
    return;
  }
  if (a == Action::Cancel) { if (g.row >= 0) { g.row = -1; revision++; } return; }
  // CLEAR (empties the chain): a stop on the chain row
  if (g.selected >= procs) {
    g.row = -1;
    if (a == Action::Left || a == Action::Right || a == Action::PrevTrack || a == Action::NextTrack) {
      const bool right = a == Action::Right || a == Action::NextTrack;
      g.selected = (g.selected + (right ? 1 : tiles - 1)) % tiles;
      if (g.selected < procs) { const auto &q = g.patch.chain[size_t(g.selected)]; say(std::string(atticKindName(q.kind)) + " " + std::to_string(g.selected + 1), std::to_string(atticUnitsUsed(q)) + " UNITS"); }
      revision++;
    } else if (a == Action::Enter && g.selected == clearAt) {   // CLEAR: nothing left; FUNC + UP builds it again, SHIFT + X draws one
      if (!procs && g.patch.mods.empty()) { plain("EMPTY", 700); return; }
      const float in = g.patch.inputGain, out = g.patch.outputGain;
      g.patch = AtticPatch{}; g.patch.inputGain = in; g.patch.outputGain = out;
      g.selected = 0; g.modSelected = 0; g.row = -1; g.removeTarget = g.modRemoveTarget = 0; g.activeSnap = -1;
      changed(); say("CHAIN", "CLEARED");
    }
    return;
  }
  if (!procs) return;
  if (g.row < 0 && a == Action::Enter && shift) {   // SHIFT + ENTER: the module removed
    startJob(AdRemove, g.selected, -1, 1);
    return;
  }
  auto &p = g.patch.chain[size_t(g.selected)];
  const auto &def = atticKind(p.kind);
  auto choose = [&](int to) {
    if (g.selected < procs) g.removeTarget = g.selected;   // (the - tile removes the one left)
    g.selected = (to + tiles) % tiles;
    if (g.selected >= procs) { revision++; return; }   // (the - and + tiles)
    const auto &q = g.patch.chain[size_t(g.selected)];
    if (g.row > 0 && !atticUnitOn(q, g.row - 1)) g.row = 0;
    if (g.row > atticKind(q.kind).units) g.row = 0;
    say(std::string(atticKindName(q.kind)) + " " + std::to_string(g.selected + 1), q.bypass ? "BYPASS" : std::to_string(atticUnitsUsed(q)) + " UNITS");
  };
  if ((a == Action::PrevTrack || a == Action::NextTrack) && shift && !shift2) {   // SHIFT + F1 / F2: the module moved along the chain
    const int to = g.selected + (a == Action::NextTrack ? 1 : -1);
    if (to < 0 || to >= procs) { plain(to < 0 ? "FIRST" : "LAST", 600); return; }
    atticMoveProcessor(g.patch, g.selected, to);
    g.selected = to; g.activeSnap = -1;
    const auto &q = g.patch.chain[size_t(to)];
    changed(); say(std::string(atticKindName(q.kind)) + " " + std::to_string(to + 1), "MOVED");
    return;
  }
  if (a == Action::PrevTrack || a == Action::NextTrack) { choose(g.selected + (a == Action::NextTrack ? 1 : -1)); return; }
  if (a == Action::Master) { p.bypass = !p.bypass; changed(); say(std::string(atticKindName(p.kind)) + " " + std::to_string(g.selected + 1), p.bypass ? "BYPASS" : "ON"); return; }
  // the rows: -1 the chain, 0 GLOBAL, then the units (on ones; SHIFT: every one)
  if (a == Action::Up || a == Action::Down) {
    const int dir = a == Action::Down ? 1 : -1;
    const int last = def.units;   // rows -1 .. last
    int r = g.row;
    for (int k = 0; k < last + 2; ++k) {
      r += dir;
      if (r > last) r = -1;
      if (r < -1) r = last;
      if (r <= 0 || shift || atticUnitOn(p, r - 1)) break;
    }
    if (r != g.row) { if ((g.row > 0) != (r > 0)) g.focus = 0; g.row = r; }
    revision++;
    return;
  }
  if (g.row < 0) {
    if (a == Action::Left || a == Action::Right) { choose(g.selected + (a == Action::Right ? 1 : -1)); return; }
    if (a == Action::Enter) { g.row = 0; revision++; }
    return;
  }
  const std::string who = std::string(atticKindName(p.kind)) + (g.row > 0 ? " " + std::to_string(g.row) : "");
  if (g.row > 0 && a == Action::Enter) {   // a unit on or off
    const int act = atticFieldParams(p.kind).active;
    if (act < 0) return;
    float &v = p.v[size_t(atticSlot(def, act, g.row - 1))];
    v = v > 0 ? 0.f : 1.f;
    changed(); say(who, v > 0 ? "ON" : "OFF");
    return;
  }
  int params[64];
  const int n = g.row > 0 ? atticUnitParams(p.kind, params, &p) : atticGlobalParams(p.kind, params, &p);
  // PLAY's RECORD: a button. ENTER, LEFT or RIGHT starts a take (any other PLAY's ends), again ends it.
  if (g.row == 0 && p.kind == AkPlay && n > 0 && !shift && !shift2 && (a == Action::Enter || a == Action::Left || a == Action::Right)) {
    const int f = std::clamp(g.focus, 0, n - 1);
    if (std::strcmp(def.params[params[f]].id, "record") == 0) {
      const int rs = atticSlot(def, params[f]);
      const bool on = p.v[size_t(rs)] <= 0.5f;
      for (auto &q : g.patch.chain) if (q.kind == AkPlay) q.v[size_t(rs)] = 0;
      p.v[size_t(rs)] = on ? 1.f : 0.f;
      if (on) { g.takeIndex = g.selected; ++g.takeAsk; }
      g.activeSnap = -1;
      changed(); say(who + " RECORD", on ? "RECORDING" : "STOPPED");
      return;
    }
  }
  // PLAY's first value is LOAD, in GLOBAL PLAY's place (GLOBAL PLAY stays as drawn): ENTER, LEFT or RIGHT opens it
  if (g.row == 0 && p.kind == AkPlay && n > 0 && !shift && !shift2 && (a == Action::Enter || a == Action::Left || a == Action::Right)) {
    const int f = std::clamp(g.focus, 0, n - 1);
    if (std::strcmp(def.params[params[f]].id, "global_play") == 0) {
      auto shelves = std::make_shared<std::vector<AtticShelf>>();
      shelves->push_back({"NO SAMPLE", "NONE", {}});
      for (auto &s : atticShelfList()) shelves->push_back(std::move(s));
      g.loading = true; g.loadIndex = g.selected; g.loadWas = p.source; g.loadFolder = true; g.loadShelf = 0; g.loadEntry = 0;
      for (int s = 1; s < int(shelves->size()) && !p.source.empty(); ++s)   // (it opens on the module's own sample)
        for (int k = 0; k < int((*shelves)[size_t(s)].entries.size()); ++k)
          if ((*shelves)[size_t(s)].entries[size_t(k)].path == p.source) { g.loadShelf = s; g.loadEntry = k; g.loadFolder = false; }
      if (g.loadFolder && !p.source.empty() && shelves->size() > 1) g.loadShelf = 1;
      atticShelves = shelves;
      revision++;
      return;
    }
  }
  strip(def, params, n, std::max(0, g.row - 1), p.v.data(), who);
}
} // namespace amalthea
