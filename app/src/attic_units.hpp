#pragma once
// ATTIC's effect units on their channels (docs/ATTIC.md): the rule DIST and CRUSH follow, shared by FILTER, SHIFT,
// RINGS, WARPS and VIBRA (attic_units.cpp).
//   unit k of A sounding plays every channel c with (k mod C) == (c mod A) (gen.md §4), each with its own state: one
//   unit in stereo works on both channels; two are a channel each; more than the channels stack on a channel.
//   SPREAD sends what a unit makes to the other channels (spread^2, its power kept); GAIN is the unit's, faded in
//   and out (~0.8 ms) when it is switched on and off; LEVEL on the wet, then MIX (the shared dry / wet law).
// A module says what a unit does to one channel (cell); it may read the dry block of any channel (WARPS) and take
// the wet before LEVEL (SHIFT's feedback).
#include "attic_internal.hpp"
namespace amalthea {
namespace attic {

constexpr int EffectUnits = 8;

class UnitEffect : public Module {
public:
  void prepare(double rate, int channels) override;
  void block(ParamSource &P, Bus &io) final;

protected:
  explicit UnitEffect(int kind);
  int slot(int param, int unit = 0) const { return atticSlot(*def, param, unit); }
  int index(const char *id) const { return atticParamIndex(*def, id); }
  // The module's own: once prepared; a block begun (dry filled); a unit's values this block (before its cells; it
  // just came on: fresh); unit u's wet on channel c from `in`; the wet summed (before LEVEL); a unit gone quiet.
  virtual void prepared() {}
  virtual void begin(ParamSource &, int n) { (void)n; }
  virtual void unit(ParamSource &, int u, bool fresh) { (void)u; (void)fresh; }
  virtual void cell(int u, int c, const float *in, float *out, int n) = 0;
  virtual const float *input(int c) { return dry[c]; }
  virtual void end(float (*wet)[Block], int n) { (void)wet; (void)n; }
  virtual void clearUnit(int u) { (void)u; }
  float sr = 44100;
  int C = 2;
  const int kind;
  const AtticKindDef *def;
  float dry[MaxChannels][Block] = {};
  int owners[MaxChannels] = {};   // the units sounding on each channel this block

private:
  struct Track { bool on = false; float fade = 0, gain = -1; };
  Track track[EffectUnits];
  float mixPrev = -1;
  int pActive, pGain, pSpread, pLevel, pMix;
};

} // namespace attic
} // namespace amalthea
