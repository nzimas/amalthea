#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// What VAULT's screens share, and what a machine draws of itself.
#include "core.hpp"
#include "smooth.hpp"
#include "vault.hpp"
#include <algorithm>
#include <cmath>
#include <string>
namespace amalthea {
void vaultPanel(Canvas &, const Editor &, VaultState &);                          // the machine's panel, below the strip
void drawVaultPage(Canvas &, const Editor &, VaultState &, Page);                  // one of VAULT's pages
void vaultPortrait(Canvas &, int machine, float x, float y, float w, float h);    // the whole of it, small, on the SHELF
void vaultThumb(Canvas &, const VaultPatch &, float x, float y, float w, float h); // its settings as a little picture
struct VaultLook { void (*panel)(Canvas &, const Editor &, VaultState &); void (*portrait)(Canvas &, float x, float y, float w, float h); void (*thumb)(Canvas &, const VaultPatch &, float x, float y, float w, float h); };
extern const VaultLook vaultCs80Look, vaultArp2600Look, vaultBiofieldLook, vaultSynclavierLook;
namespace vault_look {
constexpr uint32_t Ink = 0x050607, Panel = 0x12161c, Lit = 0x1a212b, Well = 0x0b0e12, Line = 0x262c35, Ash = 0x8a929c, Pale = 0xb4bac2, Bone = 0xeef0f2;
constexpr int Wide = 1024, High = 768;
constexpr float Pi = 3.14159265f;
inline uint32_t dimmed(uint32_t c, float f) { f = std::clamp(f, 0.f, 1.f); return uint32_t(float(c >> 16 & 255) * f) << 16 | uint32_t(float(c >> 8 & 255) * f) << 8 | uint32_t(float(c & 255) * f); }
inline uint32_t blend(uint32_t a, uint32_t b, float t) { auto m = [&](int s) { return uint32_t(float(a >> s & 255) + (float(b >> s & 255) - float(a >> s & 255)) * t) << s; }; return m(16) | m(8) | m(0); }
inline float fitted(const std::string &s, float size, float w) { const float is = smoothWidth(s, size); return is > w ? size * w / is : size; }
inline void text(Canvas &c, float x, float base, float w, const std::string &s, float size, uint32_t col) { smoothText(c, x, base, s, fitted(s, size, w), col); }
inline void centre(Canvas &c, float mid, float base, float w, const std::string &s, float size, uint32_t col) { size = fitted(s, size, w); smoothText(c, mid - smoothWidth(s, size) / 2, base, s, size, col); }
inline void ending(Canvas &c, float x, float base, float w, const std::string &s, float size, uint32_t col) { size = fitted(s, size, w); smoothText(c, x - smoothWidth(s, size), base, s, size, col); }
} // namespace vault_look
} // namespace amalthea
