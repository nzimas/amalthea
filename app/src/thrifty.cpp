// THRIFTY's controls, recipes and draws (thrifty.hpp; docs/DRUMATIC.md). The circuit is in thrifty_kit.hpp, the row's
// clock in thrifty_dsp.cpp.
#include "thrifty.hpp"
#include <istream>
#include <ostream>
#include "rhythm_distance.hpp"
#include "rhythm_shape.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <numeric>
namespace amalthea {
namespace {
uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x85ebca6bu; h ^= h >> 13; h *= 0xc2b2ae35u; h ^= h >> 16; return h; }
uint32_t next(uint32_t &s) { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
float uni(uint32_t &s) { return float(next(s) >> 8) * (1.f / 16777216.f); }
int pick(uint32_t &s, int n) { return n > 0 ? int((uint64_t(next(s)) * uint32_t(n)) >> 32) : 0; }
int within(uint32_t &s, int a, int b) { return a + pick(s, b - a + 1); }

const char *const VoiceNames[ThriftyVoices] = {"KICK", "HAT", "SNARE", "BLIP", "BASS"};
const char *const ClockNames[ThriftyClocks] = {"1/2X", "2/3X", "3/4X", "1X", "5/4X", "4/3X", "3/2X", "2X"};
const float ClockRatios[ThriftyClocks] = {.5f, 2 / 3.f, .75f, 1, 1.25f, 4 / 3.f, 1.5f, 2};
// COLOUR is each voice's own: how much of the kick is its struck body; how far apart the hat's six are; how much of the
// snare rattles; how fast the blip is chopped; how open the bass is.
const char *const Colours[ThriftyVoices] = {"BODY", "METAL", "RATTLE", "FLUTTER", "BITE"};
struct Control { const char *name; int16_t lo, hi; };
const Control RowControls[ThriftyRowParams] = {{"THRIFT", 0, 127}, {"TANK", 0, 127}, {"SPREAD", 0, 127}, {"CLOCK", 0, ThriftyClocks - 1}, {"VOLUME", 0, 127}};
const Control VoiceControls[ThriftyVoiceParams] = {
  {"ON", 0, 1}, {"TUNE", -24, 24}, {"COLOUR", 0, 127}, {"GATE", 1, 255}, {"TILT", 0, 255}, {"POKE", 0, 255}, {"MELT", 0, 255}, {"CHOP", 0, 255},
  {"LEVEL", 0, 127}, {"THIRST", 0, 127}, {"STEPS", 0, ThriftyLoopMax - 1}, {"HITS", 0, ThriftyLoopMax}, {"ROTATE", 0, ThriftyLoopMax - 1}, {"TIME", 0, 255}, {"CHANCE", 0, 255}};
const Control &controlOf(int k) { k = std::clamp(k, 0, ThriftyParams - 1); return thriftyParamVoice(k) < 0 ? RowControls[k] : VoiceControls[thriftyParamKind(k)]; }

// ---------------------------------------------------------------- recipes
// A recipe says what differs from each voice's own ground, and which voices play: a voice named plays, the others do
// not. F THRIFT, T TANK, R SPREAD; then K H S P L (kick, hat, snare, blip, bass), each with g GATE, p POKE, t TILT,
// m MELT, c CHOP, n TUNE, o COLOUR, d THIRST, l LEVEL, w TIME, h CHANCE. A value, or a range (30:50) drawn from.
// A kick's recipes are whole kits; the others leave room for the rows beside them.
struct Recipe { const char *name; uint8_t role; const char *spec; };
const char *const Grounds[ThriftyVoices] = {
  "g30:46 p248:255 t205:225 m0 c0 n-3:3 o45:85 d56:80 l100",
  "g8:18 p240:255 t185:225 m0 c0 n-4:4 o40:90 d44:76 l96",
  "g26:40 p244:255 t195:215 m0 c0 n-3:3 o44:84 d56:76 l98",
  "g14:24 p236:252 t145:182 m0 c0 n-7:7 o40:88 d50:76 l90",
  "g40:74 p230:248 t160:182 m0 c0 n-5:5 o44:80 d54:80 l96"};
const Recipe Recipes[] = {
  // ---- whole kits
  {"POOR HOUSE", DrumKick, "F92:100 T58:68 R30:60 K H S P L"},
  {"LAST COIN", DrumKick, "F98:110 T40:54 R30:60 Kg40:56 H Sg30:44 L"},
  {"PENNY PINCHER", DrumKick, "F90:98 T50:62 R40:70 Kg18:28 Hg6:12 Sg14:24 Pg8:14"},
  {"COLD RADIATOR", DrumKick, "F94:104 T54:66 R50:80 Kn-7:-3 Hm20:80o70:110 So90:118 Ln-10:-5"},
  {"CANDLE END", DrumKick, "F100:112 T60:76 R40:80 Kg44:70 Hg18:34 Sg34:52 Lg70:110"},
  {"DRIPPING TAP", DrumKick, "F88:98 T48:64 R50:90 Kg22:34 Hg5:10 Pn5:14g6:14 Lg26:44"},
  {"BREADLINE", DrumKick, "F96:106 T44:58 R30:60 Kd90:112 H S P"},
  {"SHORT CHANGE", DrumKick, "F84:94 T30:46 R30:70 Kg24:36 Hg6:14 Sg18:28 Pg8:18 Lg24:40"},
  {"LEAN YEARS", DrumKick, "F104:114 T64:84 R30:60 K Hg12:26 L"},
  {"PAWN SHOP", DrumKick, "F90:100 T50:64 R60:100 Km8:40 Hm40:120 Sm20:90 Pm60:160"},
  {"METER RUNNING", DrumKick, "F92:102 T52:66 R20:50 Kg28:40 Ho60:100 Sg22:34 Lc4:12"},
  {"RED LETTER", DrumKick, "F80:92 T44:60 R40:80 Ko20:50 H So70:100 Po30:64 L"},
  {"TWO SHILLINGS", DrumKick, "F86:98 T56:72 R30:60 K Hg8:16 Lg44:76"},
  {"TIGHT FIST", DrumKick, "F98:108 T36:50 R30:60 Kg14:24 Hg4:9 Sg10:18 Pg6:12 Lg16:28"},
  // ---- snares
  {"RATTLE TIN", DrumSnare, "F84:96 T44:60 R40:70 So94:120"},
  {"THIN WALL", DrumSnare, "F90:102 T36:52 R40:80 Sg16:26 Pg6:12l70"},
  {"DRY CUPBOARD", DrumSnare, "F80:92 T50:66 R30:60 Sg12:20o30:60n2:8"},
  {"PAPER BAG", DrumSnare, "F88:100 T46:60 R50:90 Sm30:110o80:112"},
  {"WET COAL", DrumSnare, "F94:104 T50:64 R40:80 Sg40:60n-9:-4 Hg6:12l70"},
  // ---- hats
  {"LOOSE CHANGE", DrumHats, "F90:104 T26:42 R50:90 H"},
  {"CHAIN PURSE", DrumHats, "F88:100 T30:46 R60:100 Ho80:118g10:20"},
  {"NICKEL", DrumHats, "F84:96 T34:50 R40:70 Ho16:44g5:10"},
  {"TIN ROOF", DrumHats, "F94:106 T30:44 R60:100 Hg16:36t160:200 Pg5:10n6:14l66"},
  {"MOTH WINGS", DrumHats, "F92:104 T28:42 R70:110 Hm40:170g12:24"},
  // ---- metal
  {"RADIATOR PIPE", DrumMetal, "F92:104 T36:52 R50:90 Hn-20:-12g26:50o20:50 Pn-9:0"},
  {"GATE HINGE", DrumMetal, "F96:108 T40:56 R50:90 Po80:120g30:52m10:60"},
  {"COAL SCUTTLE", DrumMetal, "F90:102 T40:56 R50:90 Hn-24:-16g18:34 So20:44n5:12"},
  {"SPOON DRAWER", DrumMetal, "F88:100 T30:46 R70:110 Hn-10:-4g8:20 Pn9:18g6:14"},
  // ---- noise
  {"BAD WIRE", DrumNoise, "F94:106 T34:50 R60:110 Hm90:220g20:44 Sm60:180o100:124"},
  {"DAMP SOCKET", DrumNoise, "F98:110 T40:54 R60:100 Sm40:160g36:64o96:122"},
  {"BROWNOUT", DrumNoise, "F88:102 T36:54 R50:90 Hg36:64m20:90 Lg60:110m20:120"},
  {"FUSE BOX", DrumNoise, "F90:102 T36:50 R60:110 Hc3:11g16:36 Pm80:200"},
  // ---- percussion
  {"COUNTING FRAME", DrumPerc, "F88:100 T36:54 R60:100 Pg6:14n-5:9 Kg8:14n9:16l80"},
  {"WOODEN LEG", DrumPerc, "F86:98 T44:60 R50:90 Kg10:20n5:12o84:116"},
  {"DOOR KNOCKER", DrumPerc, "F92:102 T44:58 R50:90 Kg16:28n2:8 So10:36g12:22n-8:-2"},
  {"MATCHBOX", DrumPerc, "F84:98 T30:46 R60:100 Pn7:19g5:10 Hg4:8l76"},
  {"CLOGS", DrumPerc, "F90:102 T40:56 R50:90 So14:40g10:20n-5:5 Pn-12:-3g8:16"},
  // ---- texture
  {"FOG MONEY", DrumTexture, "F104:114 T70:96 R40:80 Lg130:220t60:120m0:40 Hg90:170t50:110l70"},
  {"LONG WINTER", DrumTexture, "F108:116 T76:100 R40:80 Lg150:240t90:150 Sg100:180t40:100o90:120l76"},
  {"FLICKERING LAMP", DrumTexture, "F100:112 T56:80 R50:90 Hg110:200m8:60t70:130 Pg90:170t60:120n-12:0"},
  {"EMPTY SAFE", DrumTexture, "F100:112 T60:84 R40:80 Kg110:190o10:36t60:120 Lg100:180c3:9l80"},
  // ---- pulse
  {"NIGHT WATCH", DrumPulse, "F90:102 T50:66 R30:60 Lg26:46o40:70"},
  {"DEBT COLLECTOR", DrumPulse, "F94:106 T44:58 R30:60 Lg40:64c3:12 Kg14:24l84"},
  {"TREADMILL", DrumPulse, "F86:98 T40:56 R40:70 Lg14:28o60:96 Pg8:16n-12:-5"},
  {"GAS METER", DrumPulse, "F96:106 T46:60 R40:80 Lm10:70g36:60 Hg5:10l66"},
};
constexpr int RecipeCount = int(sizeof Recipes / sizeof *Recipes);
const Recipe &recipeOf(const ThriftyPatch &p) { return Recipes[std::clamp(int(p.recipe), 0, RecipeCount - 1)]; }
int kindOf(char c) {
  switch (c) { case 'g': return TvGate; case 'p': return TvPoke; case 't': return TvTilt; case 'm': return TvMelt; case 'c': return TvChop; case 'n': return TvTune; case 'o': return TvColour;
    case 'd': return TvThirst; case 'l': return TvLevel; case 'w': return TvTime; case 'h': return TvChance; default: return -1; }
}
void apply(ThriftyPatch &p, const char *spec, uint32_t &s, int voice = -1) {
  static const char voices[] = "KHSPL";
  for (const char *c = spec; *c;) {
    const char key = *c++;
    if (key == ' ') continue;
    int voiceAt = -1; for (int k = 0; k < ThriftyVoices; ++k) if (voices[k] == key) voiceAt = k;
    if (voiceAt >= 0) { voice = voiceAt; p.of(voice, TvOn) = 1; continue; }
    char *end; int a = int(std::strtol(c, &end, 10)), b = a; c = end;
    if (*c == ':') { b = int(std::strtol(c + 1, &end, 10)); c = end; }
    const int x = within(s, a, b);
    if (key == 'F') p.v[TqThrift] = int16_t(x); else if (key == 'T') p.v[TqTank] = int16_t(x); else if (key == 'R') p.v[TqSpread] = int16_t(x);
    else if (voice >= 0 && kindOf(key) >= 0) p.of(voice, kindOf(key)) = int16_t(x);
  }
}
int figureOf(int voice, int role) {
  if (role == DrumTexture) return RfLong;
  return voice == TkKick ? RfGround : voice == TkHat ? RfSteady : voice == TkSnare ? RfAnswer : voice == TkBlip ? RfMotif : role == DrumPulse ? RfSteady : RfGround;
}
int drawLength(uint32_t &s) { static const int l[] = {16, 16, 16, 16, 16, 16, 32, 32, 8, 12, 14, 24}; return l[pick(s, int(sizeof l / sizeof *l))]; }
// Every voice's steps: a rank each, the strongest an accent; how each differs; the bass's and the blip's notes, a figure
// of few that comes back each half.
void drawSteps(ThriftyPatch &p, uint32_t &s, const Recipe &r, bool structured, int loose) {
  for (int v = 0; v < ThriftyVoices; ++v) {
    const int len = thriftyLength(p, v), figure = loose && v != TkKick ? pick(s, RfLong) : figureOf(v, r.role);
    const RhythmShape shape = rhythmShape(next(s), figure, len, structured ? 4 : 3 + pick(s, 3));
    int order[ThriftyLoopMax]; std::copy(shape.order, shape.order + len, order);
    if (!structured) for (int k = 1 + pick(s, 3); k > 0; --k) std::swap(order[pick(s, len)], order[pick(s, std::max(1, len / 2))]);
    if (loose > 1) for (int k = 0; k < len; ++k) order[k] = (order[k] + (order[k] & 1 ? loose : 0)) % len;
    bool taken[ThriftyLoopMax]{}; int n = 0;
    for (int k = 0; k < len; ++k) if (!taken[order[k]]) { taken[order[k]] = true; order[n++] = order[k]; }
    for (int k = 0; k < len; ++k) if (!taken[k]) order[n++] = k;
    static const int8_t low[] = {0, 0, 0, 0, 7, -5, 12, 3}, high[] = {0, 0, 0, 5, 7, -5, -7, 12};
    int8_t motif[4]; for (auto &m : motif) m = v == TkBass ? low[pick(s, int(sizeof low))] : v == TkBlip ? high[pick(s, int(sizeof high))] : int8_t(0);
    motif[0] = 0;
    auto by = [&] { return int8_t(std::clamp(int(std::lround((uni(s) + uni(s) - 1) * 64)), -64, 63)); };
    for (int k = 0; k < ThriftyLoopMax; ++k) { ThriftyStep q; q.rank = int8_t(k); q.note = motif[(k % 8 * 2 + 1) / 4 % 4]; q.gate = by(); q.tilt = by(); q.melt = by(); p.step[size_t(v)][size_t(k)] = q; }
    for (int k = 0; k < len; ++k) { auto &q = p.step[size_t(v)][size_t(order[k])]; q.rank = int8_t(k); q.accent = shape.accent[order[k]] > .8f && k < 1 + len / 4 && uni(s) < .75f; }
  }
}
void drawLengths(ThriftyPatch &p, uint32_t &s) {   // one loop for the kit; the blip's or the bass's its own now and then
  const int len = drawLength(s);
  for (int v = 0; v < ThriftyVoices; ++v) p.of(v, TvSteps) = int16_t((v >= TkBlip && uni(s) < .25f ? drawLength(s) : len) - 1);
}
// The row as loud as its role asks: played to itself, at 120. (Only a new sound: a new rhythm leaves VOLUME alone.)
void level(ThriftyPatch &p) {
  static const float want[DrumRoles] = {.17f, .11f, .07f, .08f, .08f, .09f, .08f, .11f};
  const auto &r = recipeOf(p);
  p.v[TqVolume] = 52;   // (a gain of 1)
  ThriftyKit kit; thriftyTell(p, kit);
  constexpr int Step = 5512; constexpr float Per = 86;   // frames and blocks of four to a tick
  struct { int at = -1; int from = 0; } now[ThriftyVoices];
  float sum[8]{}, all = 0, loud = 0, peak = 0; int w = 0, many = 0; double ticks = 0; float out[ThriftyKit::Frames * 2];
  int first = 0; const uint32_t hits = thriftyHitsOf(p).hits; while (first < ThriftyLoopMax - 1 && !(hits >> first & 1)) ++first;   // (from its first hit on)
  for (int f = 0, seen = -1; f < Step * (r.role == DrumTexture ? 32 : 12); f += ThriftyKit::Frames) {
    ticks = f * 256. / Step; const int st = first + f / Step;
    if (st != seen) { seen = st; for (int v = 0; v < ThriftyVoices; ++v) if (p.of(v, TvOn) && thriftyPlays(p, v, st % thriftyLength(p, v))) { now[v].at = st % thriftyLength(p, v); now[v].from = f; } }
    if (f / 4 % 4 == 0) for (int v = 0; v < ThriftyVoices; ++v) if (now[v].at >= 0) {
      const auto q = thriftyPlay(p, v, now[v].at, thriftyStepAt(p, v, now[v].at).accent ? 1.f : .72f);
      kit.ask[size_t(v)] = thriftyCurve(int(ticks - now[v].from * 256. / Step), q.gate, q.poke, q.tilt, q.melt, q.chop) * (ThriftyKit::Top / 255);
    }
    kit.block(out);
    for (int k = 0; k < ThriftyKit::Frames; ++k) { const float x = .5f * (out[k * 2] + out[k * 2 + 1]); all += x * x; peak = std::max(peak, std::max(std::fabs(out[k * 2]), std::fabs(out[k * 2 + 1]))); }
    if (++many >= int(Per) * 2) { sum[w++ % 8] = all; all = 0; many = 0; float t = 0; for (float x : sum) t += x; loud = std::max(loud, std::sqrt(t / (8 * 2 * Per * ThriftyKit::Frames))); }
  }
  if (!std::isfinite(loud) || loud < 1e-5f) return;
  const float gain = std::min(want[std::clamp(int(r.role), 0, int(DrumRoles) - 1)] / loud, .8f / std::max(.01f, peak));
  p.v[TqVolume] = int16_t(std::clamp(int(std::lround(52 * std::sqrt(gain))), 8, 127));
}
void drawVoice(ThriftyPatch &p, uint32_t &s, int v) { apply(p, Grounds[v], s, v); p.of(v, TvTime) = 0; p.of(v, TvChance) = 255; }
} // namespace

// ---------------------------------------------------------------- the controls
const char *thriftyVoiceName(int v) { return VoiceNames[std::clamp(v, 0, ThriftyVoices - 1)]; }
const char *thriftyParamLabel(int k) { const int v = thriftyParamVoice(k); return v >= 0 && thriftyParamKind(k) == TvColour ? Colours[v] : controlOf(k).name; }
std::string thriftyParamName(int k) { const int v = thriftyParamVoice(k); return v < 0 ? std::string(thriftyParamLabel(k)) : std::string(VoiceNames[v]) + " " + thriftyParamLabel(k); }
int thriftyParamMin(int k) { return controlOf(k).lo; }
int thriftyParamMax(int k) { return controlOf(k).hi; }
bool thriftyParamListed(int k) { return thriftyParamVoice(k) < 0 ? k == TqClock : thriftyParamKind(k) == TvOn; }
bool thriftyParamCentred(int k) { return controlOf(k).lo < 0; }
std::string thriftyParamText(const ThriftyPatch &p, int k) {
  if (k < 0 || k >= ThriftyParams) return "";
  const int x = p.v[size_t(k)], voice = thriftyParamVoice(k);
  if (voice < 0) return k == TqClock ? ClockNames[std::clamp(x, 0, ThriftyClocks - 1)] : std::to_string(x);
  switch (thriftyParamKind(k)) {
  case TvOn: return x ? "ON" : "OFF";
  case TvTune: return (x > 0 ? "+" : "") + std::to_string(x);
  case TvChop: return x ? std::to_string(x) : "OFF";
  case TvSteps: return std::to_string(x + 1);
  case TvTime: case TvChance: return std::to_string((x * 100 + 127) / 255) + "%";
  default: return std::to_string(x);
  }
}
float thriftyBar(const ThriftyPatch &p, int k) {
  k = std::clamp(k, 0, ThriftyParams - 1);
  const int v = thriftyParamVoice(k);
  if (v >= 0 && thriftyParamKind(k) == TvHits) return thriftyHits(p, v) / float(thriftyLength(p, v));
  if (v >= 0 && thriftyParamKind(k) == TvRotate) { const int len = thriftyLength(p, v); return len > 1 ? p.v[size_t(k)] % len / float(len - 1) : 0.f; }
  const auto &c = controlOf(k);
  return std::clamp((p.v[size_t(k)] - c.lo) / float(c.hi - c.lo), 0.f, 1.f);
}
void thriftySet(ThriftyPatch &p, int k, int x) {
  if (k < 0 || k >= ThriftyParams) return;
  const int v = thriftyParamVoice(k), kind = thriftyParamKind(k); int lo = controlOf(k).lo, hi = controlOf(k).hi;
  if (v >= 0) {
    const int len = thriftyLength(p, v);
    if (kind == TvHits) { lo = 1; hi = len; } else if (kind == TvRotate) hi = len - 1;
    if (kind == TvOn && !x) { int on = 0; for (int i = 0; i < ThriftyVoices; ++i) on += i != v && p.of(i, TvOn); if (!on) return; }   // (one voice plays at least)
  }
  p.v[size_t(k)] = int16_t(std::clamp(x, lo, hi));
  if (v >= 0 && kind == TvSteps) { const int len = thriftyLength(p, v); p.of(v, TvHits) = int16_t(std::clamp<int>(p.of(v, TvHits), 1, len)); p.of(v, TvRotate) = int16_t(p.of(v, TvRotate) % len); }
}
void thriftyStep(ThriftyPatch &p, int k, int dir, bool coarse) {
  if (!dir || k < 0 || k >= ThriftyParams) return;
  const int v = thriftyParamVoice(k), kind = thriftyParamKind(k), span = controlOf(k).hi - controlOf(k).lo;
  const bool fine = v >= 0 && (kind == TvChop || kind == TvTune);   // (each click of them is heard)
  thriftySet(p, k, p.v[size_t(k)] + dir * (fine ? (coarse ? 12 : 1) : span > 200 ? (coarse ? 20 : 4) : span > 100 ? (coarse ? 10 : 2) : coarse && span > 16 ? 4 : 1));
}
void thriftyCheck(ThriftyPatch &p) {
  p.recipe = int16_t(std::clamp(int(p.recipe), 0, RecipeCount - 1));
  bool on = false;
  for (int k = 0; k < ThriftyParams; ++k) p.v[size_t(k)] = int16_t(std::clamp(p.v[size_t(k)], controlOf(k).lo, controlOf(k).hi));
  for (int v = 0; v < ThriftyVoices; ++v) {
    const int len = thriftyLength(p, v); on |= p.of(v, TvOn) != 0;
    p.of(v, TvHits) = int16_t(std::clamp<int>(p.of(v, TvHits), 1, len)); p.of(v, TvRotate) = int16_t(p.of(v, TvRotate) % len);
  }
  if (!on) p.of(TkKick, TvOn) = 1;
}
float thriftyClockRatio(int c) { return ClockRatios[std::clamp(c, 0, ThriftyClocks - 1)]; }
int thriftyLength(const ThriftyPatch &p, int v) { return std::clamp(p.of(v, TvSteps) + 1, 1, ThriftyLoopMax); }
int thriftyHits(const ThriftyPatch &p, int v) { return p.of(v, TvOn) ? std::clamp(p.of(v, TvHits), 0, thriftyLength(p, v)) : 0; }
int thriftyLongest(const ThriftyPatch &p) { int n = 1; for (int v = 0; v < ThriftyVoices; ++v) if (p.of(v, TvOn)) n = std::max(n, thriftyLength(p, v)); return n; }
int thriftyWhole(const ThriftyPatch &p) { int n = 1; for (int v = 0; v < ThriftyVoices; ++v) if (p.of(v, TvOn)) n = std::lcm(n, thriftyLength(p, v)); return n <= 64 ? n : thriftyLongest(p); }
void thriftyLengthen(ThriftyPatch &p, int dir, bool coarse) {
  const int to = std::clamp(thriftyLongest(p) + dir * (coarse ? 4 : 1), 1, ThriftyLoopMax);
  for (int v = 0; v < ThriftyVoices; ++v) thriftySet(p, thriftyParam(v, TvSteps), to - 1);
}
void thriftyTurn(ThriftyPatch &p, int dir) { for (int v = 0; v < ThriftyVoices; ++v) { const int len = thriftyLength(p, v); p.of(v, TvRotate) = int16_t(((p.of(v, TvRotate) + dir) % len + len) % len); } }
const char *thriftyMacroName(int m) {
  static const char *const n[ThriftyMacros] = {"THRIFT", "TANK", "TUNE", "GATE", "POKE", "TILT", "MELT", "COLOUR", "THIRST"};
  return n[std::clamp(m, 0, ThriftyMacros - 1)];
}
void thriftyMacro(ThriftyPatch &p, const std::array<float, ThriftyMacros> &m) {   // (a full swing: half a control's travel each way)
  auto move = [&](int k, float by) { const auto &c = controlOf(k); p.v[size_t(k)] = int16_t(std::clamp(int(std::lround(p.v[size_t(k)] + by)), int(c.lo), int(c.hi))); };
  if (m[0]) move(TqThrift, m[0] * 63.5f);
  if (m[1]) move(TqTank, m[1] * 63.5f);
  static const int to[] = {TvTune, TvGate, TvPoke, TvTilt, TvMelt, TvColour, TvThirst};
  static const float reach[] = {12, 0, 127, 127, 127, 63.5f, 63.5f};
  for (int i = 0; i < 7; ++i) if (const float x = m[size_t(2 + i)]) for (int v = 0; v < ThriftyVoices; ++v) {
    if (to[i] == TvGate) move(thriftyParam(v, TvGate), p.of(v, TvGate) * (std::exp2(x * 2) - 1)); else move(thriftyParam(v, to[i]), x * reach[i]);
  }
}
const char *thriftySectionName(int q) { return q <= 0 ? "SUPPLY" : VoiceNames[std::clamp(q - 1, 0, ThriftyVoices - 1)]; }
int thriftySectionControls(int section, int *list) {
  if (section <= 0) { for (int k = 0; k < ThriftyRowParams; ++k) list[k] = k; return ThriftyRowParams; }
  // the sound in two lines, the rhythm beneath
  static const int order[ThriftyCells] = {TvOn, TvTune, TvColour, TvLevel, TvThirst, TvGate, TvTilt, TvPoke, TvMelt, TvChop, TvSteps, TvHits, TvRotate, TvTime, TvChance};
  for (int k = 0; k < ThriftyCells; ++k) list[k] = thriftyParam(std::min(section, ThriftyVoices) - 1, order[k]);
  return ThriftyCells;
}
void thriftyTell(const ThriftyPatch &p, ThriftyKit &kit) {
  static const float pan[ThriftyVoices] = {0, .35f, -.12f, -.4f, 0};
  const float f = p.v[TqThrift];
  kit.refill = f <= 96 ? .0008f * std::pow(425.f, f / 96) : .34f * std::pow(3.f, (f - 96) / 31);   // 0: as good as a strong supply; 96: a third of a second; 127: a second
  kit.hunger = 5 * std::exp2((64 - p.v[TqTank]) / 32.f);
  const float gain = p.v[TqVolume] / 52.f, all = gain * gain;
  for (int v = 0; v < ThriftyVoices; ++v) {
    auto &q = kit.voice[size_t(v)]; const float d = p.of(v, TvThirst) / 64.f, l = p.of(v, TvLevel) / 100.f;
    q.tune = std::exp2(p.of(v, TvTune) / 12.f); q.colour = p.of(v, TvColour) / 127.f; q.thirst = d * d; q.level = l * l * all; q.pan = pan[v];
  }
}
ThriftyPlay thriftyPlay(const ThriftyPatch &p, int v, int slot, float velocity) {
  ThriftyPlay q{p.of(v, TvGate), p.of(v, TvPoke), p.of(v, TvTilt), p.of(v, TvMelt), p.of(v, TvChop)};
  if (slot >= 0) {
    const auto &st = thriftyStepAt(p, v, slot); const float s = p.v[TqSpread] / 127.f;
    q.gate = int(std::lround(float(q.gate) * std::exp2(float(st.gate) / 64 * s)));
    q.tilt += int(std::lround(float(st.tilt) * s * .8f));
    if (q.melt || (s > .6f && st.melt > 40)) q.melt += int(std::lround(float(st.melt) * s));   // (a clean voice breaks up only on a step or two, with much SPREAD)
  }
  velocity = std::clamp(velocity, 0.f, 1.f);
  q.gate = std::clamp(int(std::lround(float(q.gate) * std::max(.3f, 1.6f * velocity - .6f))), 1, 255);
  q.poke = std::clamp(int(std::lround(float(q.poke) * (.58f + .42f * velocity))), 0, 255);
  q.tilt = std::clamp(q.tilt, 0, 255); q.melt = std::clamp(q.melt, 0, 255);
  return q;
}

// ---------------------------------------------------------------- recipes and draws
int thriftyRecipes() { return RecipeCount; }
const char *thriftyRecipeName(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].name; }
int thriftyRecipeRole(int r) { return Recipes[std::clamp(r, 0, RecipeCount - 1)].role; }
int thriftyRecipeOfRole(int role, uint32_t seed) {
  int n = 0; for (const auto &r : Recipes) n += r.role == role;
  if (!n) return int(mix32(seed) % uint32_t(RecipeCount));
  int k = int(mix32(seed ^ 0x51ed270bu) % uint32_t(n));
  for (int i = 0; i < RecipeCount; ++i) if (Recipes[i].role == role && k-- == 0) return i;
  return 0;
}
void thriftyDraw(ThriftyPatch &p, uint32_t seed, int recipe) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  ThriftyPatch o;
  o.recipe = int16_t(recipe < 0 ? pick(s, RecipeCount) : std::clamp(recipe, 0, RecipeCount - 1));
  const Recipe &r = recipeOf(o);
  o.v[TqThrift] = 96; o.v[TqTank] = 64; o.v[TqSpread] = 40;
  for (int v = 0; v < ThriftyVoices; ++v) drawVoice(o, s, v);
  apply(o, r.spec, s);
  o.v[TqClock] = int16_t(uni(s) < .8f ? 3 : pick(s, ThriftyClocks));
  drawLengths(o, s);
  drawSteps(o, s, r, true, 0);
  o.seed = next(s) | 1;
  thriftyCheck(o); thriftyApplyFeel(o, HolosFeel{}); level(o);
  p = o;
}
void thriftyCalm(ThriftyPatch &p) { p.v[TqClock] = 3; }
void thriftyApplyFeel(ThriftyPatch &p, const HolosFeel &f) {
  const int role = recipeOf(p).role;
  for (int v = 0; v < ThriftyVoices; ++v) {
    const int len = thriftyLength(p, v);
    p.of(v, TvHits) = int16_t(std::clamp(int(std::lround(feelShareOf(f.density, figureOf(v, role), thriftyClockRatio(p.v[TqClock])) * float(len))), 1, len));
  }
}
float thriftyNew(const ThriftyPatch &a, const ThriftyPatch &b) {
  RhythmCount c;
  for (int v = 0; v < ThriftyVoices; ++v) { int la = 0, lb = 0; const uint32_t x = thriftyVoiceHits(a, v, &la), y = thriftyVoiceHits(b, v, &lb); rhythmCount(c, x, la, y, lb); }
  return rhythmDistance(c);
}
void thriftyDrawRhythm(ThriftyPatch &p, uint32_t seed, const HolosFeel *feel) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  const Recipe &r = recipeOf(p);
  const ThriftyHits before = thriftyHitsOf(p);
  const bool structured = !feel || feelStructured(feel->complexity, seed);
  ThriftyPatch best = p; float bestD = -1;
  for (int tries = 0; tries < 64; ++tries) {
    ThriftyPatch o = p;
    if (uni(s) < .35f) drawLengths(o, s);
    drawSteps(o, s, r, structured, tries < 24 ? 0 : 1 + pick(s, 3));   // (past the first tries any figure, then its off beats moved)
    for (int v = 0; v < ThriftyVoices; ++v) {
      const int len = thriftyLength(o, v), was = thriftyLength(p, v);
      o.of(v, TvRotate) = int16_t(structured && tries < 40 ? 0 : uni(s) < .5f ? 0 : pick(s, len));
      o.of(v, TvHits) = int16_t(std::clamp(int(std::lround(p.of(v, TvHits) * float(len) / float(was))), 1, len));
    }
    if (feel) thriftyApplyFeel(o, *feel);
    if (tries >= 24) for (int v = 0; v < ThriftyVoices; ++v) o.of(v, TvHits) = int16_t(std::clamp(o.of(v, TvHits) + pick(s, 3) - 1, 1, thriftyLength(o, v)));
    o.seed = next(s) | 1;
    // new voice by voice, and as it is heard: all of them together, which a kit's busy hats could hide
    const ThriftyHits now = thriftyHitsOf(o);
    const float each = thriftyNew(p, o), heard = rhythmHeard({before.hits, before.length, before.step}, {now.hits, now.length, now.step}), d = std::min(each, heard * 2);
    if (d >= RhythmNew) { p = o; return; }
    if (d > bestD) { bestD = d; best = o; }
  }
  p = best;
}
void thriftyVary(ThriftyPatch &p, uint32_t seed, float amount) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  amount = std::clamp(amount, 0.f, 1.f);
  auto move = [&](int k, float reach) { const auto &c = controlOf(k); p.v[size_t(k)] = int16_t(std::clamp(int(std::lround(p.v[size_t(k)] + (uni(s) * 2 - 1) * reach * amount)), int(c.lo), int(c.hi))); };
  move(TqThrift, 14); move(TqTank, 20); move(TqSpread, 24);
  for (int v = 0; v < ThriftyVoices; ++v) {
    move(thriftyParam(v, TvTune), 4); move(thriftyParam(v, TvColour), 30); move(thriftyParam(v, TvGate), p.of(v, TvGate) * .4f); move(thriftyParam(v, TvTilt), 28); move(thriftyParam(v, TvPoke), 12);
    if (p.of(v, TvMelt) || uni(s) < amount * .2f) move(thriftyParam(v, TvMelt), 50);
    if (p.of(v, TvChop)) p.of(v, TvChop) = int16_t(std::clamp(p.of(v, TvChop) + pick(s, 7) - 3, 2, 16));   // (slower it would be a ratchet)
    move(thriftyParam(v, TvThirst), 20);
  }
  p.v[TqThrift] = std::min<int16_t>(p.v[TqThrift], 116); p.v[TqTank] = std::max<int16_t>(p.v[TqTank], 20);
  thriftyCheck(p); level(p);
}
void thriftyDrawSection(ThriftyPatch &p, int section, uint32_t seed) {
  uint32_t s = mix32(seed ? seed : 1) | 1;
  section = std::clamp(section, 0, ThriftySections - 1);
  const ThriftyPatch was = p;
  for (int tries = 0; tries < 8 && p == was; ++tries) {
    if (!section) { p.v[TqThrift] = int16_t(within(s, 40, 114)); p.v[TqTank] = int16_t(within(s, 28, 96)); p.v[TqSpread] = int16_t(within(s, 10, 110)); continue; }
    const int v = section - 1;
    ThriftyPatch o; drawVoice(o, s, v);   // its ground, then away from it
    o.of(v, TvTune) = int16_t(within(s, -14, 14)); o.of(v, TvColour) = int16_t(within(s, 10, 120)); o.of(v, TvThirst) = int16_t(within(s, 36, 104));
    o.of(v, TvGate) = int16_t(std::clamp(int(std::lround(o.of(v, TvGate) * std::exp2(uni(s) * 2 - 1))), 3, 255));
    if (uni(s) < .35f) o.of(v, TvMelt) = int16_t(within(s, 8, 200));
    if (uni(s) < .2f) o.of(v, TvChop) = int16_t(within(s, 2, 14));
    for (int k : {TvTune, TvColour, TvGate, TvTilt, TvPoke, TvMelt, TvChop, TvThirst}) p.of(v, k) = o.of(v, k);
    p.of(v, TvOn) = 1; if (p.of(v, TvLevel) < 40) p.of(v, TvLevel) = 96;
  }
  thriftyCheck(p); level(p);
}
const ThriftyStep &thriftyStepAt(const ThriftyPatch &p, int v, int slot) { const int len = thriftyLength(p, v); return p.step[size_t(v)][size_t(((slot - p.of(v, TvRotate)) % len + len) % len)]; }
bool thriftyPlays(const ThriftyPatch &p, int v, int slot) { return thriftyStepAt(p, v, slot).rank < thriftyHits(p, v); }
uint32_t thriftyVoiceHits(const ThriftyPatch &p, int v, int *length) {
  const int len = thriftyLength(p, v); uint32_t m = 0;
  for (int i = 0; i < len; ++i) if (thriftyPlays(p, v, i)) m |= 1u << i;
  if (length) *length = len;
  return m;
}
ThriftyHits thriftyHitsOf(const ThriftyPatch &p) {
  ThriftyHits h; h.length = thriftyLongest(p); h.step = 1 / thriftyClockRatio(p.v[TqClock]);
  for (int v = 0; v < ThriftyVoices; ++v) for (int i = 0; i < h.length; ++i) if (const int at = i % thriftyLength(p, v); thriftyPlays(p, v, at)) { h.hits |= 1u << i; if (v != TkHat && thriftyStepAt(p, v, at).accent) h.accents |= 1u << i; }
  return h;
}
float thriftyPlayedShare(const ThriftyPatch &p) { float sum = 0; int n = 0; for (int v = 0; v < ThriftyVoices; ++v) if (p.of(v, TvOn)) { sum += thriftyHits(p, v) / float(thriftyLength(p, v)); ++n; } return n ? sum / float(n) : 0; }

// ---------------------------------------------------------------- in a session
void thriftyWrite(std::ostream &o, const ThriftyPatch &p) {
  o << ' ' << p.recipe << ' ' << p.seed << ' ' << ThriftyRowParams;
  for (int k = 0; k < ThriftyRowParams; ++k) o << ' ' << p.v[size_t(k)];
  o << ' ' << ThriftyVoices << ' ' << ThriftyVoiceParams << ' ' << ThriftyLoopMax;
  for (int v = 0; v < ThriftyVoices; ++v) {
    for (int k = 0; k < ThriftyVoiceParams; ++k) o << ' ' << p.of(v, k);
    for (const auto &st : p.step[size_t(v)]) o << ' ' << int(st.rank) << ' ' << int(st.note) << ' ' << int(st.gate) << ' ' << int(st.tilt) << ' ' << int(st.melt) << ' ' << int(st.accent);
  }
}
bool thriftyRead(std::istream &l, ThriftyPatch &out) {
  ThriftyPatch p; int recipe = 0, n = 0, voices = 0, values = 0, steps = 0;
  auto small = [&](int lo, int hi) { int x = 0; l >> x; return int8_t(std::clamp(x, lo, hi)); };
  l >> recipe >> p.seed >> n;
  if (!l || n < 0 || n > 64) return false;
  for (int k = 0; k < n; ++k) { int x = 0; l >> x; if (k < ThriftyRowParams) p.v[size_t(k)] = int16_t(std::clamp(x, -32768, 32767)); }
  l >> voices >> values >> steps;
  if (!l || voices < 0 || voices > 16 || values < 0 || values > 64 || steps < 0 || steps > 64) return false;
  for (int v = 0; v < voices; ++v) {
    for (int k = 0; k < values; ++k) { int x = 0; l >> x; if (v < ThriftyVoices && k < ThriftyVoiceParams) p.of(v, k) = int16_t(std::clamp(x, -32768, 32767)); }
    for (int i = 0; i < steps; ++i) {
      ThriftyStep st; st.rank = small(0, ThriftyLoopMax - 1); st.note = small(-36, 36); st.gate = small(-64, 63); st.tilt = small(-64, 63); st.melt = small(-64, 63); st.accent = small(0, 1) == 1;
      if (v < ThriftyVoices && i < ThriftyLoopMax) p.step[size_t(v)][size_t(i)] = st;
    }
  }
  if (!l) return false;
  p.recipe = int16_t(std::clamp(recipe, 0, 32767));
  thriftyCheck(p);
  out = p;
  return true;
}
} // namespace amalthea
