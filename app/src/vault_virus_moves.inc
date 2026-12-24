// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's controls: what is heard of them, how far the SEQUENCER and the draws take them, how each is written (vault_virus.cpp).
constexpr int16_t Aims[Dests] = {-1, 91, -1, 10, 93, 5, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 29, 30, 31, 33, 34, 36, 37, 40, 41, 42, 43, 44, 45, 46, 47, 48, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 67, 71, 74, 75, 76, 77, 78, 79, 83, 86, 87, 88, 89, 90, B + 7, B + 12, 98, 99, 100, 105, 106, 107, 108, 109, 113, 114, 115, 116, 117, B + 47, B + 48, B + 49, B + 50, B + 54, B + 55, B + 56, B + 57, B + 60, B + 61,
  B + 66, B + 69, B + 71, B + 74, B + 76, B + 78, B + 35, B + 36, 38, 39, 119, B + 97, B + 98, B + 101, -1, B + 42, B + 43, B + 44, B + 80, B + 82, B + 85, B + 86, B + 87, B + 88, B + 89, B + 90, 116, 118, 119, -1, -1, -1, -1, -1, -1, B + 92, B + 93, B + 94, B + 105, B + 108, B + 111};
struct Way { int source, dest, amount; };
constexpr Way Ways[] = {{B + 64, B + 65, B + 66}, {B + 67, B + 68, B + 69}, {B + 67, B + 70, B + 71}, {B + 72, B + 73, B + 74}, {B + 72, B + 75, B + 76}, {B + 72, B + 77, B + 78}, {B + 103, B + 104, B + 105}, {B + 106, B + 107, B + 108}, {B + 109, B + 110, B + 111}};
bool off(const float *v, int n) { return N(v, n) == 64; }                  // a bipolar one in its middle
bool lives(const float *v, const Way &w) { return N(v, w.source) && N(v, w.dest) && !off(v, w.amount); }
bool lfoLives(const float *v, int l);
bool aimed(const float *v, int number) {   // something in the matrix, or an LFO's ASSIGN, moves that control
  for (auto &w : Ways) if (lives(v, w) && Aims[N(v, w.dest)] == number) return true; return (!off(v, B + 80) && Aims[N(v, B + 79)] == number) || (!off(v, B + 82) && Aims[N(v, B + 81)] == number);
}
bool drives(const float *v, int source) { for (auto &w : Ways) if (lives(v, w) && N(v, w.source) == source) return true; return false; }
bool lfoLives(const float *v, int l) {
  if (drives(v, 21 + l)) return true; if (l == 0) { for (int n : {74, 75, 76, 77, 78}) if (!off(v, n)) return true; return N(v, B + 79) && !off(v, B + 80); } if (l == 1) { for (int n : {86, 87, 88, 89, 90}) if (!off(v, n)) return true; return N(v, B + 81) && !off(v, B + 82); } return N(v, B + 12) > 0 || aimed(v, B + 12);
}
bool fenvLives(const float *v) { return N(v, 44) || N(v, 45) || !off(v, 29) || !off(v, 30) || drives(v, 20) || aimed(v, 44) || aimed(v, 45); }
bool pulses(const float *v, int shape) { return N(v, shape) > 64 || aimed(v, shape) || !off(v, 86); }
bool clocks(const float *v) { return (N(v, B + 18) && lfoLives(v, 0)) || (N(v, B + 19) && lfoLives(v, 1)) || (N(v, B + 21) && lfoLives(v, 2)); }
bool idle(const float *v, int k) {
  const int n = T().number[size_t(k)]; auto zero = [&](int a) { return !N(v, a) && !aimed(v, a); };
  switch (n) {
    case 18: return !pulses(v, 17); case 23: return !pulses(v, 22); case 19: return N(v, 17) >= 64 && !aimed(v, 17) && off(v, 86); case 24: return N(v, 22) >= 64 && !aimed(v, 22) && off(v, 86) && N(v, B + 34) != 2;
    case B + 34: case 87: case B + 50: return N(v, 27) == 0 && off(v, 30) && !aimed(v, 27) && n != 87; case B + 42: case B + 43: case B + 44: return !N(v, B + 41) || (n != B + 42 && N(v, B + 41) == 1);
    case 35: return zero(34); case 39: return zero(37); case 41: return false; case B + 30: return zero(44); case B + 31: return zero(45); case B + 33: return off(v, 46) && off(v, 47);
    case 54: case 55: case 56: case 57: case 58: return !fenvLives(v); case B + 80: return !N(v, B + 79); case B + 79: return off(v, B + 80); case B + 82: return !N(v, B + 81); case B + 81: return off(v, B + 82);
    case B + 54: return zero(44); case B + 55: return zero(45); case 98: case 99: case 100: return !N(v, 97); case B + 16: return !clocks(v);
    case B + 101: return !N(v, B + 100); case B + 98: return zero(B + 97); case B + 45: return off(v, B + 95); case B + 46: return off(v, B + 96); case B + 93: case B + 94: return off(v, B + 92) && !aimed(v, B + 92);
    case 106: case 107: case 108: case 109: case 110: return zero(105); case B + 84: case B + 86: case B + 87: case B + 88: case B + 89: case B + 90: return zero(B + 85);
    case 67: case 70: case 69: case 71: case 72: case 73: case 68: case B + 18: return !lfoLives(v, 0) || (n == 67 && N(v, B + 18)); case 79: case 80: case 81: case 82: case 83: case 84: case 85: case B + 19: return !lfoLives(v, 1) || (n == 79 && N(v, B + 19)); case B + 7: case B + 8: case B + 9: case B + 10: case B + 13: case B + 21: return !lfoLives(v, 2) || (n == B + 7 && N(v, B + 21)); case B + 11: return !N(v, B + 12);
    default: break;
  }
  for (auto &w : Ways) if (n == w.dest || n == w.amount) return !N(v, w.source) || (n == w.amount && !N(v, w.dest)); return false;
}
bool pitched(int d) { return d == 4 || d == 9 || d == 10 || d == 14 || d == 15 || d == 17 || d == 19 || d == 98 || d == 99 || d == 45 || d == 46 || d == 58; }   // (a destination that puts it out of tune)
bool fixed(const float *v, int k) {   // the tuning, and what bends it
  switch (T().number[size_t(k)]) { case 20: case 21: case 25: case 26: case 29: case 31: case B + 43: case B + 44: case 74: case 75: case B + 12: case 93: case 98: case 28: return true; case B + 80: return pitched(N(v, B + 79)); case B + 82: return pitched(N(v, B + 81)); default: break; }
  for (auto &w : Ways) if (T().number[size_t(k)] == w.amount || T().number[size_t(k)] == w.dest) return pitched(N(v, w.dest)); return false;
}
VaultSway sway(int k) {
  if (P(k).steps) return {};
  switch (T().number[size_t(k)]) {
    case 40: return {4, .15f}; case 41: return {1.6f, .12f}; case 42: case 43: return {1.4f, .15f}; case 44: case 45: return {1.3f, .15f}; case 48: return {1, .25f}; case 17: case 22: return {1.2f, .2f}; case 18: case 23: return {1.6f, .25f}; case 33: return {1, .25f}; case 27: return {1, .12f}; case 55: return {1, .12f}; case 60: return {.5f, .1f};
    case 67: case 79: case B + 7: return {.6f, .1f}; case 105: case B + 85: return {.4f, .15f}; case B + 88: return {.7f, .2f}; case B + 101: return {.5f, .12f}; default: return {};
  }
}
// The SEQUENCER's MODULATION: a short list, of what gives a patch its movement and leaves it what it is. Never what the patch leaves
// at rest or does not hear, never a pitch, a level, an attack, noise, or an amount of the matrix; a cutoff in proportion to where it stands.
VaultSway modulate(const float *v, int k) {
  if (k == VaultSeqTouch) return drives(v, 2) ? VaultSway{1.2f, .5f} : VaultSway{};
  if (P(k).steps || idle(v, k)) return {}; const float x = v[k]; const bool up = x > .03f, away = std::fabs(x - .5f) > .03f; const bool second = N(v, 53) || N(v, 48) > 64;   // (its second filter is heard on its own)
  switch (T().number[size_t(k)]) {
    case 40: return {4, std::min(.12f, .28f * x)}; case 41: return second ? VaultSway{1.4f, .07f} : VaultSway{}; case 42: return up ? VaultSway{1.3f, std::min(.1f, .4f * x)} : VaultSway{}; case 43: return up && second ? VaultSway{.7f, std::min(.1f, .4f * x)} : VaultSway{};
    case 44: return up ? VaultSway{1.3f, std::min(.1f, .4f * x)} : VaultSway{}; case 45: return up && second ? VaultSway{.7f, std::min(.1f, .4f * x)} : VaultSway{}; case 48: return N(v, 53) >= 2 ? VaultSway{1, .16f} : VaultSway{};
    case 17: case 22: return x > .52f || x < .47f ? VaultSway{1, .1f} : VaultSway{}; case 18: case 23: return {1.6f, .13f}; case 33: return x > .08f && x < .92f ? VaultSway{.8f, .12f} : VaultSway{}; case 27: return up ? VaultSway{.8f, .3f * std::min(x, .25f)} : VaultSway{};
    case 55: return up && fenvLives(v) ? VaultSway{1.1f, std::min(.09f, .3f * x)} : VaultSway{}; case 60: return up && N(v, 61) < 90 ? VaultSway{.6f, std::min(.07f, .2f * x)} : VaultSway{}; case 67: case 79: return up ? VaultSway{.5f, .06f} : VaultSway{};
    case 105: case B + 85: return up ? VaultSway{.5f, std::min(.12f, .4f * x)} : VaultSway{}; case B + 88: return {.8f, .14f}; case B + 101: return up ? VaultSway{.4f, std::min(.08f, .3f * x)} : VaultSway{}; default: return {};
  }
}
// A new tone out of several: whole oscillators, whole filters, an envelope, an LFO's own motion; the matrix with everything it names.
void cross(float *v, const VaultParents &p) {
  static const struct { int unit; float often, near; } parts[] = {{0, .4f, .9f}, {2, .25f, .7f}, {3, .3f, .8f}, {4, .3f, .6f}, {6, .4f, .7f}, {7, .35f, .97f}, {16, .25f, .6f}, {17, .4f, .6f}, {18, .4f, .6f}};
  auto unit = [&](int u, const float *o) { const auto &q = virusUnit(u); std::copy(o + q.first, o + q.first + q.count, v + q.first); };
  for (auto &q : parts) if (p.chance() < q.often) unit(q.unit, p.other(p.chance() < q.near));
  if (p.chance() < .4f) { const float *o = p.other(p.chance() < .9f); for (int n : {22, 23, 24, 27, B + 34, 30}) { const int k = T().of[size_t(n)]; v[k] = o[k]; } }   // (the second oscillator's sound: its tuning stays)
  if (p.chance() < .45f) { const float *o = p.other(p.chance() < .85f); unit(5, o); unit(4, o); }
  if (p.chance() < .3f) { const float *o = p.other(p.chance() < .7f); for (int u : {9, 10, 11, 12, 13, 14}) unit(u, o); }
}
std::string number(const char *f, double x) { char b[24]; std::snprintf(b, sizeof b, f, x); return b; }
std::string text(const VaultPatch &q, int k) {
  const auto &p = P(k); const int n = T().number[size_t(k)], x = virusWhole(k, q.v[size_t(k)]); if (p.steps || n == ViVolume) return "";
  if (n == B + 16) return std::to_string(63 + x) + " BPM"; if (n == B + 33) { static const char *const note[] = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"}; return std::string(note[x % 12]) + number("%.0f", x / 12 - 2); }
  if (n == 57 || n == 62) return x == 64 ? "INFINITE" : number("%+.0f", x - 64); if (n == 10 || n == B + 61) return x == 64 ? "CENTER" : (x < 64 ? "L" : "R") + std::to_string(std::abs(x - 64)); if (n == 33 || n == 48) return x == 64 ? "MID" : (x < 64 ? "1 +" : "2 +") + std::to_string(std::abs(x - 64));
  if (n == 17 || n == 22) return x == 0 ? "WAVE" : x == 64 ? "SAW" : x == 127 ? "PULSE" : number("%+.0f", x - 64); if (n == 41 && !N(q.v.data(), B + 32)) return std::to_string(x);
  if (p.unit == VuBipolar) return x == 64 ? "0" : number("%+.0f", x - 64); return std::to_string(x);
}
