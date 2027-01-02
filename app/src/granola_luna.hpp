#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// LUNA as a SOURCE of GRANOLA, its seventeenth (docs/LUNA.md): the voice a track has. The instrument is VAULT's, whole: one sound, one table, one panel.
#include "granola.hpp"
#include "vault_dsp.hpp"
#include "vault_luna.hpp"
#include <array>
#include <memory>
namespace amalthea {
using GranolaLunaValues = std::array<float, LunaParams>;
struct GranolaLunaCtx { double tempo = 120, beat = 0; bool running = true; int root = 0; std::array<float, GranolaLunaDests> macro{}; LunaStick stick{}; };
// A track that plays has a finger on LUNA: on a recipe that goes by itself it stays down, on one made for keys it plays that recipe's phrase, round and round.
class GranolaLunaVoice {
 public:
  GranolaLunaVoice() : engine(vaultLunaEngine()) { sent.fill(-1); }   // (made off the audio thread)
  void reset();
  void render(const GranolaLunaValues &, int recipe, const GranolaLunaCtx &, float *out, int n);   // n stereo frames at 44.1 kHz
  LunaGlance view() const;
 private:
  struct Key { int id = -1; double until = 0; };
  void play(int recipe, int root, double from, double to);
  std::unique_ptr<VaultEngine> engine; GranolaLunaValues sent{}; std::array<Key, 8> key{}; int next = 0, spare = 0, held = -1, phrase = -1; bool playing = false, sounding = false; double last = -1, given = -1, clock = 0, reach = -1; uint32_t serial = 0; float left[VaultBlock]{}, right[VaultBlock]{};
};
// its page (granola_luna_ui.cpp): `high` rows of the panel from `top`, sliding under the hand both ways
void granolaLunaPanel(Canvas &, const Editor &, GranolaState &, int track, int top, int high);
bool granolaLunaLow(const GranolaState &, int track);   // the hand is in its lower half
} // namespace amalthea
