// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT's MIDI (vault_dsp.hpp: VaultEar; docs/VAULT.md has the chart).
#include "vault_dsp.hpp"
#include "core.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
namespace amalthea {
// Numbers with a meaning of their own stay theirs: bank, wheel, portamento time, data, volume, expression, the pedals, the
// parameter numbers, the channel modes. 105 to 107 are the OXI One's STOP, PLAY and REC, so nothing is put there at first,
// yet a hand may.
bool vaultCcFree(int cc) {
  if (cc < 2 || cc > 119) return false;
  switch (cc) { case 6: case 7: case 11: case 32: case 38: case 64: case 65: case 66: case 96: case 97: case 98: case 99: case 100: case 101: return false; default: return true; }
}
std::string vaultCcName(int cc) { return cc < 0 ? "NONE" : "CC " + std::to_string(cc); }
void vaultCcDefaults(VaultMidi &m, int machine) {
  m.cc.fill(-1); const auto &k = vaultMachine(machine); for (int p = 0; p < k.params; ++p) m.cc[size_t(p)] = int8_t(k.param[p].cc);
}
int vaultCcSet(VaultMidi &m, int machine, int param, int cc) {
  const int n = vaultMachine(machine).params; int had = -1; if (param < 0 || param >= n) return -1;
  if (cc >= 0) for (int p = 0; p < n; ++p) if (p != param && m.cc[size_t(p)] == cc) { m.cc[size_t(p)] = -1; had = p; }
  if (cc >= 0 && m.touchCc == cc) m.touchCc = -1;
  m.cc[size_t(param)] = int8_t(cc); return had;
}
int vaultNrpn(int param) { return (0x10 << 7) + param; }

void VaultEar::setup(const VaultMidi &n, int s, int r) {
  m = n; scale = s; root = r; mpe = m.mpe; who.fill(-1); for (int p = 0; p < params; ++p) if (m.cc[size_t(p)] >= 0) who[size_t(m.cc[size_t(p)])] = int16_t(p);
}
int VaultEar::keyed(int note) const {   // the nearest note of the key, the lower of two as near
  if (scale < 0) return note; const uint16_t mask = scaleMask(scale); if (!mask || mask == 0xfff) return note;
  for (int d = 0; d < 12; ++d) for (int way : {-1, 1}) { const int n = note + way * d; if (n >= 0 && n < 128 && (mask >> (((n - root) % 12 + 12) % 12) & 1)) return n; }
  return note;
}
void VaultEar::each(int channel, VaultEngine &e, void (*f)(VaultEngine &, int, float), float v) {
  const bool all = mpe && channel == 0; for (int c = all ? 0 : channel; c <= (all ? 15 : channel); ++c) for (int n = 0; n < 128; ++n) if (count[size_t(c * 128 + n)]) f(e, c * 128 + n, v);
}
void VaultEar::move(int p, float v, bool fine) {
  if (p < 0 || p >= params) return; const size_t i = size_t(p);
  if (m.pickup && !fine && !caught[i]) {   // (a knob takes hold once it comes by where the control stands)
    const float was = start[i]; start[i] = v; if (!(std::fabs(v - value[i]) < .016f || (was >= 0 && (was - value[i]) * (v - value[i]) <= 0))) return; caught[i] = true;
  }
  value[i] = v; for (int k = 0; k < moved; ++k) if (moves[size_t(k)].param == p) { moves[size_t(k)].v = v; return; } if (moved < int(moves.size())) moves[size_t(moved++)] = {uint16_t(p), v};
}
void VaultEar::press(int channel, float v, VaultEngine &e) {
  touchNow = v; if (m.pressure == VrPoly) return;
  if (m.pressure == VrLast && !mpe) { if (newest >= 0 && newest / 128 == channel) e.touch(newest, v); return; }
  each(channel, e, [](VaultEngine &x, int key, float a) { x.touch(key, a); }, v);
}
void VaultEar::data(int c, int v, VaultEngine &e) {   // DATA ENTRY, 14 bits
  (void)e; const size_t k = size_t(c);
  if (byNrpn[k]) { const int n = nrpn[k]; if (n >= 0x10 << 7) move(n - (0x10 << 7), float(v) / 16383.f, true); return; }
  if (rpn[k] == 0) range[k] = std::clamp(v >> 7, 0, 96);               // PITCH BEND SENSITIVITY
  else if (rpn[k] == 6 && c == 0) { mpe = (v >> 7) > 0; range.fill(-1); }   // MPE CONFIGURATION, the lower zone
}
void VaultEar::control(int c, int cc, int v, VaultEngine &e) {
  const size_t k = size_t(c); const float x = float(v) / 127.f;
  if (vaultCcFree(cc)) learned = cc;
  if (m.touchCc == cc) { touchNow = x; each(c, e, [](VaultEngine &q, int key, float a) { q.touch(key, a); }, x); return; }
  if (mpe && cc == 74 && c > 0) { each(c, e, [](VaultEngine &q, int key, float a) { q.slide(key, a); }, x * 2 - 1); return; }
  if (vaultCcFree(cc) && who[size_t(cc)] >= 0) { move(who[size_t(cc)], x, false); return; }
  switch (cc) {
    case 0: case 32: bank[k] = v; break;                                 // (either: the OXI One sends one of them)
    case 1: e.wheel(x); break;
    case 6: dataMsb[k] = uint8_t(v); data(c, v << 7 | (byNrpn[k] ? v : 0), e); break;   // (7 bits alone reach the top too)
    case 38: data(c, int(dataMsb[k]) << 7 | v, e); break;
    case 7: volume = x * x / (100.f * 100.f / 16129.f); e.expression(volume * expression); break;   // (100 is as it is)
    case 11: expression = x * x; e.expression(volume * expression); break;
    case 64: e.sustain(v >= 64); break;
    case 65: e.portamento(v >= 64); break;
    case 66: e.sostenuto(v >= 64); break;
    case 96: case 97: if (byNrpn[k] && nrpn[k] >= 0x10 << 7) { const int p = nrpn[k] - (0x10 << 7); if (p < params) move(p, std::clamp(value[size_t(p)] + (cc == 96 ? 1.f : -1.f) / 127.f, 0.f, 1.f), true); } break;
    case 98: nrpn[k] = (nrpn[k] & 0x3f80) | v; byNrpn[k] = true; break;
    case 99: nrpn[k] = (nrpn[k] & 0x7f) | v << 7; byNrpn[k] = true; break;
    case 100: rpn[k] = (rpn[k] & 0x3f80) | v; byNrpn[k] = false; break;
    case 101: rpn[k] = (rpn[k] & 0x7f) | v << 7; byNrpn[k] = false; break;
    case 120: heldFrom.fill(-1); count.fill(0); e.quiet(); break;
    case 121: volume = expression = 1; touchNow = 0; bendOf.fill(0); bendNow = 0; rpn.fill(0x3fff); nrpn.fill(0x3fff); e.expression(1); e.wheel(0); e.sustain(false); e.portamento(false); e.sostenuto(false); e.bend(-1, 0); e.touch(-1, 0); break;
    case 123: case 124: case 125: case 126: case 127: {                   // the keys of this channel (in a seat the others' play on)
      for (int n = 0; n < 128; ++n) { heldFrom[k * 128 + size_t(n)] = -1; if (count[k * 128 + size_t(n)]) { count[k * 128 + size_t(n)] = 0; e.off(c * 128 + n, .5f); } } break; }
    default: break;
  }
}
void VaultEar::hear(const MidiEvent &q, VaultEngine &e) {
  const int kind = q.bytes[0] & 0xf0, c = q.bytes[0] & 15, a = q.bytes[1] & 127, b = q.bytes[2] & 127; const size_t k = size_t(c);
  if (kind < 0x80 || kind == 0xf0 || (!mpe && m.channel && c != m.channel - 1)) return;
  ++events; lastChannel = c + 1;
  switch (kind) {
    case 0x90: if (b) {
      const size_t from = k * 128 + size_t(a); const int n = mpe ? a : keyed(a);
      if (heldFrom[from] >= 0 && heldFrom[from] != n) { const size_t old = k * 128 + size_t(heldFrom[from]); if (count[old] && !--count[old]) e.off(int(old), .5f); }   // (the key was changed under it)
      const int key = c * 128 + n; if (heldFrom[from] != n && count[size_t(key)] < 255) ++count[size_t(key)]; heldFrom[from] = int16_t(n);   // (struck again without a note off: still one key, and one note off ends it)
     
      e.on(key, sounds(n), float(b) / 127.f); if (bendOf[k] != 0) e.bend(key, bendOf[k] + (mpe && c ? bendOf[0] : 0)); else if (mpe && c && bendOf[0] != 0) e.bend(key, bendOf[0]); newest = key; lastNote = n; break;
    } [[fallthrough]];
    case 0x80: {
      const size_t from = k * 128 + size_t(a); if (heldFrom[from] < 0) break; const size_t key = k * 128 + size_t(heldFrom[from]); heldFrom[from] = -1;
      if (count[key] && !--count[key]) e.off(int(key), kind == 0x80 ? float(b) / 127.f : .5f); break;   // (two keys the scale brought to one note: the last one up ends it)
    }
    case 0xa0: { const size_t from = k * 128 + size_t(a); const int n = heldFrom[from] >= 0 ? heldFrom[from] : a; if (count[k * 128 + size_t(n)]) e.touch(c * 128 + n, float(b) / 127.f); touchNow = float(b) / 127.f; break; }
    case 0xb0: control(c, a, b, e); break;
    case 0xc0: program = bank[k] * 128 + a; break;
    case 0xd0: press(c, float(a) / 127.f, e); break;
    case 0xe0: {
      const int v = (b << 7 | a) - 8192; const float n = v < 0 ? float(v) / 8192.f : float(v) / 8191.f; const int r = range[k] >= 0 ? range[k] : mpe && c ? int(m.mpeBend) : int(m.bend); bendOf[k] = n * float(r); bendNow = n;
      if (mpe && c == 0) { for (int o = 1; o < 16; ++o) each(o, e, [](VaultEngine &x, int key, float s) { x.bend(key, s); }, bendOf[size_t(o)] + bendOf[0]); each(0, e, [](VaultEngine &, int, float) {}, 0); }
      else each(c, e, [](VaultEngine &x, int key, float s) { x.bend(key, s); }, bendOf[k] + (mpe ? bendOf[0] : 0));
      break;
    }
  }
}

// What has come in since the last block: each message at the place in this block it had in the last one (a block late, all
// of them alike), so that a run of sixteenths keeps its spacing.
void VaultInbox::gather(MidiPort *port, int frames) {
  n = 0; if (!port) return; const uint32_t now = uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count()); MidiEvent e;
  auto take = [&](auto &ring) { int least = 0; while (n < int(event.size()) && ring.pop(e)) { const int32_t ago = int32_t(now - e.milliseconds); least = std::clamp(frames - int(float(std::clamp(ago, 0, 1000)) * VaultRate / 1000.f), least, frames - 1); event[size_t(n)] = e; at[size_t(n++)] = least; } };   // (never out of order)
  take(port->in); const int first = n; take(port->usb);
  for (int i = first; i < n; ++i) for (int j = i; j > 0 && at[size_t(j - 1)] > at[size_t(j)]; --j) { std::swap(at[size_t(j - 1)], at[size_t(j)]); std::swap(event[size_t(j - 1)], event[size_t(j)]); }
}
} // namespace amalthea
