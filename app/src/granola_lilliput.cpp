// LILLIPUT on a GRANOLA track (granola.hpp, lilliput.h): the ten cells a channel shows, their steps, the draws.
#include "granola.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
namespace amalthea {
namespace {
std::string fmt(const char *f, double v) { char b[32]; std::snprintf(b, sizeof b, f, v); return b; }
std::string db(int32_t db10) { return fmt(db10 > 0 ? "+%.1f DB" : "%.1f DB", db10 / 10.0); }
int16_t step(int16_t v, int d, int lo, int hi) { return int16_t(std::clamp(int(v) + d, lo, hi)); }
}

const char *granolaLilCellName(int cell) {
  static const char *n[GranolaLilCells] = {"INPUT", "GAIN", "LIMIT", "FREQ", "MID", "PROTECT", "SEND 1", "SEND 2", "LEVEL", "PAN"};
  return cell >= 0 && cell < GranolaLilCells ? n[cell] : "";
}
bool granolaLilCellCentred(const lil_ch_t &p, int cell) { return cell == LcPan || (cell == LcMid && p.mtype == LIL_MT_PEAK); }

std::string granolaLilCellValue(const lil_ch_t &p, int cell) {
  switch (cell) {
  case LcInput: return lil_src_name(p.src);
  case LcGain: return db(lil_gain_db10(p.gain));
  case LcLimit: { const int us = lil_lim_us(p.lim); return us < 1000 ? std::to_string(us) + " US" : fmt("%.1f MS", us / 1000.0); }
  case LcFreq: { const int hz = lil_freq_hz(p.mfreq); return hz < 1000 ? std::to_string(hz) + " HZ" : fmt("%.1f KHZ", hz / 1000.0); }
  case LcMid: return p.mtype == LIL_MT_PEAK ? db(lil_mid_db10(p.mgain)) : std::string(lil_mt_name(p.mtype)) + fmt(" Q%.1f", lil_mid_q10(p.mgain) / 10.0);
  case LcProtect: return fmt("X%.2f", lil_over_x100(p.over) / 100.0);
  case LcSend1: return p.send1 ? db(lil_send_db10(p.send1)) : "OFF";
  case LcSend2: return p.send2 ? db(lil_send_db10(p.send2)) : "OFF";
  case LcLevel: return p.level ? db(lil_level_db10(p.level)) : "OFF";
  case LcPan: return p.pan == 0 ? "CENTRE" : (p.pan < 0 ? "L " : "R ") + std::to_string(std::abs(int(p.pan)) * 2);
  default: return "";
  }
}

float granolaLilCellBar(const lil_ch_t &p, int cell) {
  const float pm = float(LIL_PMAX);
  switch (cell) {
  case LcInput: return float(p.src) / float(LIL_SRC_N - 1);
  case LcGain: return p.gain / pm;
  case LcLimit: return p.lim / pm;
  case LcFreq: return p.mfreq / pm;
  case LcMid: return p.mgain / pm;
  case LcProtect: return p.over / pm;
  case LcSend1: return p.send1 / pm;
  case LcSend2: return p.send2 / pm;
  case LcLevel: return float(p.level) / float(LIL_LVL_MAX);
  case LcPan: return (p.pan + LIL_PAN_MAX) / float(2 * LIL_PAN_MAX);
  default: return 0;
  }
}

void granolaLilCellStep(lil_ch_t &p, int cell, int dir, int channel) {
  switch (cell) {
  case LcInput: {   // the next source, never the channel itself
    int s = p.src;
    do s = (s + dir + LIL_SRC_N) % LIL_SRC_N; while (s == LIL_SRC_CH1 + channel);
    p.src = int16_t(s);
    break;
  }
  case LcGain: p.gain = step(p.gain, dir * 10, 0, LIL_PMAX); break;
  case LcLimit: p.lim = step(p.lim, dir * 5, 0, LIL_PMAX); break;   // (half steps: the loop's pitch lives here)
  case LcFreq: p.mfreq = step(p.mfreq, dir * 10, 0, LIL_PMAX); break;
  case LcMid: p.mgain = step(p.mgain, dir * 10, 0, LIL_PMAX); break;
  case LcProtect: p.over = step(p.over, dir * 10, 0, LIL_PMAX); break;
  case LcSend1: p.send1 = step(p.send1, dir * 10, 0, LIL_PMAX); break;
  case LcSend2: p.send2 = step(p.send2, dir * 10, 0, LIL_PMAX); break;
  case LcLevel: {   // a dB a click low down, a fifth of one near the top (where a loop starts to sing)
    int v = p.level;
    if (v == 0) v = dir > 0 ? 1 : 0;
    else { const int d = (dir > 0 ? v >= LIL_LVL_0DB - 50 : v > LIL_LVL_0DB - 50) ? 2 : 10; v += dir * d; if (v < 1) v = 0; }
    p.level = int16_t(std::clamp(v, 0, LIL_LVL_MAX));
    break;
  }
  case LcPan: p.pan = step(p.pan, dir, -LIL_PAN_MAX, LIL_PAN_MAX); break;
  }
}

int granolaLilDestOfCell(int cell) {
  switch (cell) {
  case LcGain: return GdPosition + LIL_MAC_GAIN;
  case LcLimit: return GdPosition + LIL_MAC_LIMIT;
  case LcFreq: return GdPosition + LIL_MAC_FREQ;
  case LcMid: return GdPosition + LIL_MAC_MID;
  case LcProtect: return GdPosition + LIL_MAC_PROTECT;
  case LcSend1: return GdPosition + LIL_MAC_SEND1;
  case LcSend2: return GdPosition + LIL_MAC_SEND2;
  case LcPan: return GdPan;   // (the track's PAN: the whole output)
  default: return -1;
  }
}

void granolaLilDraw(GranolaTrackState &t, uint32_t seed, int fam) {
  lil_draw(&t.lil, seed, fam);
  t.lilSeed = seed ? seed : 1;
  ++t.lilTrim;
  t.name = lil_family_name(t.lil.family);
  t.reverb = std::clamp(t.lil.space / 1000.f, 0.f, 1.f);   // the recipe's SPACE: GRANOLA's REVERB
}
void granolaLilDrawChannel(GranolaTrackState &t, int channel, uint32_t seed) {
  lil_draw_channel(&t.lil, std::clamp(channel, 0, LIL_NCH - 1), seed);
}
} // namespace amalthea
