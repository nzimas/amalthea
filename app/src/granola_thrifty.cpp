// GRANOLA's THRIFTY source: the track's side of it (thrifty.hpp has the kit, docs/DRUMATIC.md describes it).
#include "granola_thrifty.hpp"
#include "rhythm_distance.hpp"
#include <algorithm>
#include <cmath>
#include <string>
namespace amalthea {
namespace {
// The MOD MATRIX's first nine. No TUNE among them: nothing slides a pitch.
constexpr int Row[3] = {TqThrift, TqTank, TqSpread}, Kind[6] = {TvGate, TvPoke, TvTilt, TvMelt, TvColour, TvThirst};
uint32_t salted(uint32_t s, uint32_t by) { s = (s ^ by) * 2654435761u; s ^= s >> 15; return s ? s : 1; }
void takeLoop(ThriftyPatch &p, const ThriftyPatch &from, int v) { p.step[size_t(v)] = from.step[size_t(v)]; for (int k : {TvSteps, TvHits, TvRotate}) p.of(v, k) = from.of(v, k); }
int recipeIn(int family, int was, uint32_t seed) {   // any of it but the one there
  int n = 0; for (int r = 0; r < thriftyRecipes(); ++r) n += r != was && (family < 0 || thriftyRecipeRole(r) == family);
  if (!n) return std::max(0, was);
  int k = int(salted(seed, 0x51ed270bu) % uint32_t(n));
  for (int r = 0; r < thriftyRecipes(); ++r) if (r != was && (family < 0 || thriftyRecipeRole(r) == family) && k-- == 0) return r;
  return 0;
}
}
const char *granolaThriftyMacroName(int m) { static const char *const n[GranolaThriftyDests] = {"THRIFT", "TANK", "SPREAD", "GATE", "POKE", "TILT", "MELT", "COLOUR", "THIRST"}; return n[std::clamp(m, 0, GranolaThriftyDests - 1)]; }
int granolaThriftyDestOfValue(int k) {
  if (k < 0 || k >= ThriftyParams) return -1;
  if (thriftyParamVoice(k) < 0) { for (int m = 0; m < 3; ++m) if (Row[m] == k) return GdPosition + m; return -1; }
  for (int m = 0; m < 6; ++m) if (Kind[m] == thriftyParamKind(k)) return GdPosition + 3 + m;
  return -1;
}
std::string granolaThriftyFamily(int family) { return family == DrumKick ? "KITS" : holosDrumRoleName(family); }
std::string granolaThriftyName(const GranolaTrackState &t) { return granolaThriftyFamily(thriftyRecipeRole(t.thr.recipe)) + " / " + thriftyRecipeName(t.thr.recipe); }
void granolaThriftyDraw(GranolaTrackState &t, int family, uint32_t seed) {
  thriftyDraw(t.thr, seed, recipeIn(family, t.thrSeed ? t.thr.recipe : -1, seed));
  t.thrSeed = seed ? seed : 1; t.name = granolaThriftyName(t);
}
void granolaThriftyStep(GranolaTrackState &t, int dir, uint32_t seed) { granolaThriftyDraw(t, (thriftyRecipeRole(t.thr.recipe) + dir + DrumRoles) % DrumRoles, seed); }
void granolaThriftyPart(GranolaTrackState &t, int section, uint32_t seed) {
  auto &p = t.thr; const ThriftyPatch was = p;
  thriftyDrawSection(p, section, seed);
  if (section <= 0) thriftyDrawRhythm(p, salted(seed, 0x2545f491u));   // the SUPPLY is the whole kit's: its rhythm too, the sounds kept
  else {   // a voice: its sound, and its own loop among the others'
    const int v = section - 1; int a = 0; const uint32_t old = thriftyVoiceHits(was, v, &a); ThriftyPatch best = p; float most = -1;
    for (uint32_t k = 0; k < 24 && most < RhythmNew; ++k) {
      ThriftyPatch o = p; thriftyDrawRhythm(o, salted(seed, 0x9e3779b9u * (k + 1)));
      int b = 0; const uint32_t now = thriftyVoiceHits(o, v, &b); if (const float d = rhythmDistance(old, a, now, b); d > most) { most = d; best = o; }
    }
    takeLoop(p, best, v);
  }
  t.name = granolaThriftyName(t);
}
void granolaThriftyVary(GranolaTrackState &t, uint32_t seed, float amount) { thriftyVary(t.thr, seed, amount); if (amount > .6f) thriftyDrawRhythm(t.thr, salted(seed, 0x6d2b79f5u)); t.name = granolaThriftyName(t); }
void granolaThriftyKeep(GranolaTrackState &t, const GranolaTrackState &was, const std::vector<int> &cells) {
  if (cells.empty() || !was.thrSeed) return;
  for (int k : cells) {
    if (k < 0 || k >= ThriftyParams) continue;
    const int v = thriftyParamVoice(k), kind = thriftyParamKind(k);
    t.thr.v[size_t(k)] = was.thr.v[size_t(k)];
    if (v < 0) continue;
    if (kind == TvHits) { takeLoop(t.thr, was.thr, v); t.thr.of(v, TvOn) = was.thr.of(v, TvOn); }   // (the hits themselves, not only how many: the loop as it was, and heard)
    if (kind == TvRotate) t.thr.of(v, TvSteps) = was.thr.of(v, TvSteps);   // (a shorter loop could not hold it)
  }
  thriftyCheck(t.thr);
}

// ---------------------------------------------------------------- the voice
void GranolaThriftyVoice::reset(uint32_t strikes) { voice.reset(strikes); given = -1; tempo = 0; clock = 0; }
void GranolaThriftyVoice::render(const ThriftyPatch &p0, const GranolaThriftyCtx &x, float *out, int n) {
  ThriftyPatch p = p0; ThriftyCtx c;
  // (GRANOLA's clock in frames, whole ones, on from where the last block ended; it stands still while a track only fades out: then this one goes on by itself)
  const double at = x.beat * 60 / std::max(1., x.tempo) * 44100;
  if (x.tempo != tempo || (x.beat != given && std::fabs(at - double(clock)) > 2)) { clock = (long long)std::llround(at); tempo = x.tempo; }
  given = x.beat;
  c.frame = double(clock); c.bpm = float(x.tempo); c.running = x.running; c.transpose = x.transpose; c.root = x.root; c.scale = x.scale;
  c.trigger = x.stick.strikes; c.triggerVoice = x.stick.voice;
  auto push = x.macro; if (x.stick.on) { push[0] += x.stick.x * .8f; push[3] += x.stick.y * .8f; }
  for (float &m : push) m = std::clamp(m, -1.f, 1.f);
  if (push[2] != 0) p.v[TqSpread] = int16_t(std::clamp(int(std::lround(p.v[TqSpread] + push[2] * 63.5f)), 0, 127));
  c.macro = {push[0], push[1], 0, push[3], push[4], push[5], push[6], push[7], push[8]};
  voice.render(p, c, out, n);
  clock += n;
}
} // namespace amalthea
