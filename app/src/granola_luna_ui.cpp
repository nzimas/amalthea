// SPDX-License-Identifier: GPL-3.0-or-later
// LUNA's page in GRANOLA: VAULT's own drawing of the panel, as tall as the page leaves room for. It slides to the hand, sideways and up and down.
#include "granola_luna.hpp"
#include "ui.hpp"
#include "vault_ui.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr int First = 46, Last = 722, Wide = 1024, High = 768;   // (the rows of the drawing that are the panel; beneath them is VAULT's own strip)
float handAt(const GranolaState &g, int track) { const auto &m = vaultLuna(); return g.lunCable >= 0 ? m.source[std::clamp(g.lunCableAt, 0, m.sources - 1)].y : lnSpot(std::clamp(int(g.lunAt[size_t(track)]), 0, LunaParams - 1)).y; }
}
bool granolaLunaLow(const GranolaState &g, int track) { return handAt(g, track) > float(First + Last) / 2; }
void granolaLunaPanel(Canvas &c, const Editor &e, GranolaState &g, int track, int top, int high) {
  static Canvas page(Wide, High); static VaultState desk; static float down = 0; static int whose = -1; const auto &t = g.track[size_t(track)]; if (!t.lun) return;
  desk.patch = *t.lun; desk.at = std::clamp(int(g.lunAt[size_t(track)]), 0, LunaParams - 1); desk.cable = g.lunCable; desk.cableAt = g.lunCableAt; desk.born = 0x4c554e4100ull + uint64_t(track);
  desk.patch.stick.clear(); for (int k = 0; k < LnStep; ++k) if (const int d = granolaLunaDestOfValue(k); d >= 0 && t.stick[size_t(d)]) { VaultStick s; s.param = k; desk.patch.stick.push_back(s); }   // (ringed: what the right stick turns)
  const auto &w = g.lunView[size_t(track)]; desk.view = VaultState::View{}; for (int k = 0; k < 3; ++k) desk.view.voice[size_t(k)] = w.gate[size_t(k)]; std::copy(w.form.begin(), w.form.end(), desk.view.form.begin());
  vaultLunaLook.panel(page, e, desk);
  const int rows = std::min(high, Last - First); const float want = std::clamp(handAt(g, track) - float(First) - float(rows) / 2, 0.f, float(Last - First - rows)); if (whose != track) { down = want; whose = track; } down += (want - down) * .45f; if (std::fabs(want - down) < 1.5f) down = want; const int from = First + int(std::lround(down));
  const float S = float(c.w) / Wide; const int y0 = int(float(top) * S), y1 = std::min(c.h, int(float(top + rows) * S));
  for (int y = y0; y < y1; ++y) { const uint32_t *row = &page.pixels[size_t(std::min(High - 1, from + int(float(y - y0) / S))) * Wide]; uint32_t *to = &c.pixels[size_t(y) * size_t(c.w)]; if (c.w == Wide) std::memcpy(to, row, Wide * 4); else for (int x = 0; x < c.w; ++x) to[x] = row[std::min(Wide - 1, int(float(x) / S))]; }
}
} // namespace amalthea
