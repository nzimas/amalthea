// ATTIC's parameters: Atelier's ids, ranges, defaults and skews, as recovered from the binary
// (~/tools/atelier_re/spec/*.md). Atelier's ids are kept so its patches read as they are.
#include "attic_engine.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace amalthea {
namespace {
constexpr uint8_t U = ApfUnit, B = ApfBool;

// GEN (spec/gen.md §2): 16 generators.
const AtticParamDef genParams[] = {
  {"active_", 0, 1, 0, 1, U | B},
  {"freq_", 24, 132, 69, 1, U},
  {"gain_", -120, 0, -12, 6, U},
  {"spread_", -1, 1, 0, 1, U},
  {"ratio", 0, 16, 1, 0.25f, 0},
  {"drywet", 0, 1, 0.5f, 1, 0},
  {"global_gain", -120, 12, 0, 4, 0},
  {"global_spread", 0, 1, 0.5f, 1, 0},
  {"envelope_follow", -1, 1, 0, 1, 0},
  {"bandwidth", 0.005f, 32, 0.005f, 0.25f, 0},
  {"reactivity", 0, 3, 0.1f, 0.25f, 0},
  {"gain_sine", -120, 0, 0, 7, 0},
  {"gain_triangle", -120, 0, -120, 7, 0},
  {"gain_rectangle", -120, 0, -120, 7, 0},
  {"gain_noise", -120, 0, -120, 7, 0},
  {"morph_sine", 0, 1, 0, 1, 0},
  {"morph_triangle", 0, 1, 0, 1, 0},
  {"morph_rectangle", 0, 1, 0, 1, 0},
  {"morph_noise", 0, 1, 0, 1, 0},
  {"send", 0, 1, 0, 1, 0},   // ATTIC's own: the master REVERB send (docs/ATTIC.md), after its routing
};

// COMB (spec/comb.md §2): 16 resonators.
const AtticParamDef combParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"pitch_", 0, 120, 69, 1, U}, {"decay_", 0, 20, 1, 0.25f, U}, {"gain_", -120, 12, 0, 4, U},
  {"transpose", -36, 36, 0, 1, 0}, {"decay_scale", 0, 4, 1, 0.5f, 0}, {"global_gain", -120, 12, 0, 4, 0},
  {"damping", 0, 1, 0, 1, 0}, {"inharmonicity", 0, 1, 0, 1, 0}, {"position", 0, 1, 0, 1, 0}, {"spread", 0, 1, 0.5f, 1, 0},
  {"predelay", 0, 0.4f, 0, 0.5f, 0}, {"drywet", 0, 1, 0.5f, 1, 0},
};
// BAND (spec/band.md §2): 16 bands of one FFT mask.
const AtticParamDef bandParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"pitch_", 24, 138, 81, 1, U}, {"width_", -1, 1, 0, 1, U}, {"gain_", -120, 24, 0, 3.8018f, U},
  {"gain", -120, 12, 0, 4, 0}, {"transpose", -48, 48, 0, 1, 0}, {"slope", 0, 36, 0, 0.70710678f, 0}, {"bump", 0, 2, 0, 1, 0},
  {"spread", 0, 1, 0, 1, 0}, {"mix", 0, 1, 1, 1, 0},
};
// PITCH (spec/pitch.md §2): 8 granular shifters.
const AtticParamDef pitchParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"pitch_", -24, 24, 0, 0.6f, U | ApfSym}, {"delay_", 0, 5, 0, 0.5f, U}, {"gain_", -120, 12, 0, 4, U},
  {"freeze_", 0, 1, 0, 1, U | B}, {"global_freeze", 0, 1, 0, 1, B}, {"delay_ratio", 0, 2, 1, 1, 0}, {"rate", -2, 4, 1, 1, 0},
  {"window", 0.004f, 2, 0.05f, 0.25f, 0}, {"detection", 0, 1, 1, 1, 0}, {"feedback", 0, 1, 0, 1, 0}, {"rotate", 0, 1, 0, 1, 0},
  {"spread", 0, 1, 0.5f, 1, 0}, {"global_gain", -120, 12, 0, 4, 0}, {"mix", 0, 1, 0.5f, 1, 0},
};
// TIME (spec/time.md §2): 32 taps on one tape.
const AtticParamDef timeParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"delay_", 0, 1.5f, 0, 1, U}, {"cutoff_", 24, 138, 102, 1, U}, {"gain_", -120, 12, 0, 4, U},
  {"global_gain", -120, 12, 0, 4, 0}, {"delay_scale", 0, 8, 1, 1.f / 3, 0}, {"transposition", -36, 36, 0, 1, 0},
  {"feedback", 0, 1.5f, 0, 1, 0}, {"rotate", 0, 1, 0, 1, 0}, {"filter_resonance", 0, 50, 0, 0.25f, 0},
  {"crossfade_time", 0, 0.2f, 0, 0.25f, 0}, {"transport_speed", 0, 1, 1, 0.5f, 0}, {"spread", 0, 1, 0.5f, 1, 0},
  {"mix", 0, 1, 0.5f, 1, 0},
};
// PLAY (spec/play.md §2): 16 playheads.
const AtticParamDef playParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"play_", 0, 1, 0, 1, U | B}, {"start_", -0.5f, 1.5f, 0, 1, U}, {"pitch_", -24, 24, 0, 1, U},
  {"gain_", -120, 12, 0, 4, U}, {"global_play", 0, 1, 0, 1, B}, {"loop", 0, 1, 1, 1, B}, {"record", 0, 1, 0, 1, B},
  {"rate", -2, 2, 1, 1, 0}, {"global_gain", -120, 12, 0, 4, 0}, {"region_position", 0, 1, 0.5f, 1, 0},
  {"region_duration", 0, 1, 1, 0.5f, 0}, {"envelope_fade", 0, 1, 0, 1, 0}, {"envelope_slant", -1, 1, 0, 1, 0},
  {"envelope_easing", 0, 1, 0, 1, 0}, {"envelope_declick", 0, 0.1f, 0.01f, 1, 0}, {"spread", 0, 1, 0.5f, 1, 0},
  {"mix", 0, 1, 0.5f, 1, 0},
  {"send", 0, 1, 0, 1, 0},   // ATTIC's own: the master REVERB send
};
// GAIN (spec/gain.md §2).
const AtticParamDef gainParams[] = {
  {"gain", -120, 0, 0, 3.6f, 0}, {"trim", -48, 24, 0, 1.71f, 0}, {"muffle", 0, 1, 0, 1, 0}, {"echo", 0, 1, 0, 1, 0},
};

// HOLE (docs/HOLE.md): Other Desert Cities' controls, its ranges and skews as recovered from the binary
// (~/tools/odc_re/spec). Up to eight delay lines are the units (ODC had two); the algorithm's own controls are shown only under it.
constexpr uint8_t I = ApfInt, Hz = ApfHz, S = ApfSec;
const AtticParamDef holeParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"delay_", 0.001f, 2, 0.25f, 1, U | S}, {"gain_", -60, 6, 0, 2, U}, {"spread_", 0, 1, 0, 1, U},
  {"speed_", -2, 2, 1, 1, U}, {"taps_", 1, 16, 4, 1, U | I},
  {"tap1_", 0, 1, 0.5f, 1, U}, {"tap2_", 0, 1, 0.5f, 1, U}, {"tap3_", 0, 1, 0.5f, 1, U}, {"tap4_", 0, 1, 0.5f, 1, U},
  {"tap5_", 0, 1, 0.5f, 1, U}, {"tap6_", 0, 1, 0.5f, 1, U}, {"tap7_", 0, 1, 0.5f, 1, U}, {"tap8_", 0, 1, 0.5f, 1, U},
  {"tap9_", 0, 1, 0.5f, 1, U}, {"tap10_", 0, 1, 0.5f, 1, U}, {"tap11_", 0, 1, 0.5f, 1, U}, {"tap12_", 0, 1, 0.5f, 1, U},
  {"tap13_", 0, 1, 0.5f, 1, U}, {"tap14_", 0, 1, 0.5f, 1, U}, {"tap15_", 0, 1, 0.5f, 1, U}, {"tap16_", 0, 1, 0.5f, 1, U},
  {"algorithm", 0, 5, 0, 1, I}, {"regen", 0, 1, 0.25f, 1, 0}, {"mix", 0, 1, 0.5f, 1, 0}, {"freeze", 0, 1, 0, 1, B},
  {"low_cut", 20, 1500, 100, 0.5f, Hz}, {"high_cut", 1000, 18000, 10000, 0.35f, Hz},
  {"saturation", 0, 1, 0, 1, 0}, {"spread", -1, 1, 0, 1, 0}, {"crossfeed", 0, 1, 0, 1, 0},
  {"smoothing", 0, 1, 0.1f, 1, 0}, {"reflect", 0, 1, 0, 1, B},
  {"color", -1, 1, 0, 1, 0}, {"random", 0, 1, 0, 1, 0}, {"regen_pre", 0, 1, 0, 1, B}, {"quantize", 0, 3, 0, 1, I},
  {"window", 0, 1, 0.5f, 1, 0}, {"heads", 1, 4, 2, 1, 0}, {"repitch", 0, 1, 0, 1, B},
  {"grain_pitch", -36, 12, 0, 1, 0}, {"pitch_random", 0, 1, 0, 1, 0}, {"grain_size", 0.005f, 1, 0.1f, 0.75f, S},
  {"scatter", 0, 0.5f, 0, 0.55f, S}, {"regrain", 0, 1, 0, 1, B},
  {"diffuse_size", 0, 1, 0.5f, 1, 0}, {"diffusion", 0, 1, 0.5f, 1, 0}, {"diffuse_rate", 0, 5, 0, 1, Hz},
  {"diffuse_depth", 0, 1, 0.5f, 1, 0}, {"diffuse_mix", 0, 1, 0, 1, 0}, {"diffuse_low_cut", 0, 1, 0, 1, B},
  {"input_balance", -1, 1, 0, 1, 0}, {"regen_balance", -1, 1, 0, 1, 0}, {"wet_balance", -1, 1, 0, 1, 0},
  {"width", 0, 1, 1, 1, 0},
};

// CLONE (docs/CLONE.md): Replicant 3's controls in its DSP's own units (~/tools/rep_re/params.txt). The units are
// repeaters (Replicant has one): each its own sequencer, slice, repeats, direction, pan, level and spread; the effects,
// the envelope, the mode and the delay are shared. TEMPO is CLONE's own when no host gives one (a PARLIAMENT seat does).
constexpr uint8_t Lg = ApfLog;
const AtticParamDef cloneParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"pan_", -1, 1, -0.2f, 1, U}, {"gain_", -40, 6, 0, 1, U}, {"spread_", 0, 1, 0, 1, U},
  {"size_", 0, 7, 3, 1, U | I}, {"size_mode_", 0, 8, 0, 1, U | I}, {"size_random_", 0, 100, 0, 1, U},
  {"repeats_", 0, 15, 2, 1, U | I}, {"repeats_random_", 0, 100, 15.3f, 1, U}, {"dir_random_", 0, 100, 16.6f, 1, U},
  {"pan_speed_", -1, 1, 0.2f, 1, U}, {"divisions_", 3, 16, 16, 1, U | I}, {"selected_", 0, 100, 50.5f, 1, U},
  {"seq_random_", 0, 100, 10.4f, 1, U},
  {"step1_", 0, 1, 1, 1, U | B}, {"step2_", 0, 1, 0, 1, U | B}, {"step3_", 0, 1, 0, 1, U | B}, {"step4_", 0, 1, 0, 1, U | B},
  {"step5_", 0, 1, 1, 1, U | B}, {"step6_", 0, 1, 0, 1, U | B}, {"step7_", 0, 1, 0, 1, U | B}, {"step8_", 0, 1, 0, 1, U | B},
  {"step9_", 0, 1, 1, 1, U | B}, {"step10_", 0, 1, 0, 1, U | B}, {"step11_", 0, 1, 0, 1, U | B}, {"step12_", 0, 1, 0, 1, U | B},
  {"step13_", 0, 1, 1, 1, U | B}, {"step14_", 0, 1, 0, 1, U | B}, {"step15_", 0, 1, 0, 1, U | B}, {"step16_", 0, 1, 0, 1, U | B},
  {"level", -40, 6, 0, 1, 0}, {"mode", 0, 2, 1, 1, I}, {"tempo", 60, 200, 120, 1, I},
  {"stutter_chance", 0, 100, 19.6f, 1, 0}, {"delay_chance", 0, 100, 20.4f, 1, 0}, {"redukt_chance", 0, 100, 20.3f, 1, 0}, {"ring_chance", 0, 100, 19.7f, 1, 0},
  {"attack", 0, 1, 0, 1, 0}, {"hold", 0, 1, 1, 1, 0}, {"release", 0, 1, 0.136f, 1, 0}, {"repeat_decay", 0, 6, 0, 1, 0},
  {"ignore_trigger", 0, 1, 0, 1, B}, {"dir_scatter", 0, 1, 1, 1, B}, {"pan_width", 0, 100, 100, 1, 0}, {"pan_wrap", 0, 1, 1, 1, B},
  {"stutter_length", 0, 100, 51.7f, 1, 0}, {"stutter_pitch", -12, 12, 0, 1, 0}, {"stutter_division", 0, 6, 6, 1, I},
  {"delay_time", 0, 12, 3, 1, I}, {"delay_color", 0, 1, 0.29f, 1, 0}, {"delay_feedback", 0, 100, 58.8f, 1, 0},
  {"delay_level", 0, 100, 100, 1, 0},
  {"redukt_rate", 100, 24000, 24000, 1, Hz | Lg}, {"redukt_bits", 1, 24, 16, 0.8f, 0},
  {"lp_freq", 40, 18000, 1540, 1, Hz | Lg}, {"lp_res", 0, 1, 0, 1, 0}, {"hp_freq", 10, 10000, 10, 1, Hz | Lg},
  {"hp_res", 0, 1, 0, 1, 0}, {"filter_static", 0, 1, 0, 1, B},
  {"ring_freq", 100, 2000, 226, 1, Hz | Lg}, {"ring_amount", 0, 100, 100, 1, 0},
};

// PHASE (docs/PHASE.md): PhaseThree's controls in its native units (~/tools/ph3_re/params.txt). A unit is a whole
// PhaseThree (phasers A and B, its two generators) on a channel pair; each its own generator rates and depths, level and
// spread. The rest is shared. Switches as PhaseThree's: GEN1 CTRL MOD/MAN, SHAPE SQUARE/SINE, STAGES SIX/TWELVE,
// A SWEEP MOD/GEN1, B INPUT IN A/OUT A/IN B, B SWEEP GEN 1/GEN 2/MOD, B DIR REVERSE/NORMAL.
const AtticParamDef phaseParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"gain_", -40, 6, 0, 1, U}, {"spread_", 0, 1, 0, 1, U},
  {"gen1_rate_", 1, 10, 1.63f, 1, U}, {"gen2_rate_", 1, 10, 2.65f, 1, U}, {"depth_a_", 1, 10, 10, 1, U}, {"depth_b_", 1, 10, 8.34f, 1, U},
  {"level", -40, 6, 0, 1, 0}, {"mod", 0, 1, 0, 1, 0},
  {"gen1_ctrl", 0, 1, 1, 1, I}, {"gen1_shape", 0, 1, 1, 1, I}, {"gen2_shape", 0, 1, 1, 1, I},
  {"a_active", 0, 1, 1, 1, B}, {"a_stages", 0, 1, 1, 1, I}, {"a_feedback", 0, 10, 7.08f, 1, 0}, {"a_sweep", 0, 1, 1, 1, I},
  {"b_active", 0, 1, 1, 1, B}, {"b_stages", 0, 1, 0, 1, I}, {"b_input", 0, 2, 2, 1, I}, {"b_feedback", 0, 10, 7.64f, 1, 0},
  {"b_sweep", 0, 2, 1, 1, I}, {"b_dir", 0, 1, 1, 1, I},
};

// SPACE (docs/SPACE.md): SpaceFields' controls as the plug-in holds them (0..1; a button as its step), its CTRL numbers
// beside them; defaults its birth state. A unit is a whole SpaceFields (loop recorder, three heads) on a channel pair, its
// own head pitches and reverb send; the units share one convolution reverb (the IR and its shaping). "ir": the IR, by its
// place in the plug-in's library (2: Astral meadows, its birth).
const AtticParamDef spaceParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"gain_", -40, 6, 0, 1, U},   // (one unit: two channels at most, owner)
  {"level", -40, 6, 0, 1, 0}, {"ir", 0, 56, 2, 1, I}, {"tempo", 40, 240, 120, 1, I},
  {"input", 0, 1, 0.5, 1, 0},   // C01
  {"output", 0, 1, 0.5, 1, 0},   // C03
  {"drywet", 0, 1, 0.5, 1, 0},   // C04
  {"hpf", 0, 1, 0.407, 1, 0},   // C06
  {"saturation", 0, 1, 0.308, 1, 0},   // C07
  {"rec_length", 0, 1, 0.501242, 1, 0},   // C08
  {"rec_mode", 0, 5, 0, 1, I},   // C09
  {"rec_threshold", 0, 1, 0.211429, 1, 0},   // C12
  {"rec_cross", 0, 1, 0.060574, 1, 0},   // C13
  {"rec_transition", 0, 1, 0.097143, 1, 0},   // C14
  {"steps", 0, 1, 0.498, 1, 0},   // C15
  {"step_fade", 0, 1, 0.203, 1, 0},   // C16
  {"agc", 0, 3, 1, 1, I},   // C17
  {"attenuate", 0, 1, 0, 1, 0},   // C18
  {"level1", 0, 1, 0.396, 1, 0},   // C19
  {"pan1", 0, 1, 0.366, 1, 0},   // C20
  {"pitch1_", 0, 1, 0.173, 1, U},   // C21
  {"pulse1", 0, 1, 0.066, 1, 0},   // C22
  {"freq1", 0, 1, 0.296, 1, 0},   // C23
  {"res1", 0, 1, 0.278, 1, 0},   // C24
  {"filter1", 0, 3, 0, 1, I},   // C25
  {"feedback1", 0, 1, 0.606, 1, 0},   // C26
  {"rate1", 0, 1, 0.501, 1, 0},   // C27
  {"dim1", 0, 4, 4, 1, I},   // C28
  {"level2", 0, 1, 0.613, 1, 0},   // C29
  {"pan2", 0, 1, 0.591, 1, 0},   // C30
  {"pitch2_", 0, 1, 0.71, 1, U},   // C31
  {"pulse2", 0, 1, 0.178, 1, 0},   // C32
  {"freq2", 0, 1, 0.389, 1, 0},   // C33
  {"res2", 0, 1, 0.352, 1, 0},   // C34
  {"filter2", 0, 3, 2, 1, I},   // C35
  {"feedback2", 0, 1, 0.561, 1, 0},   // C36
  {"rate2", 0, 1, 1, 1, 0},   // C37
  {"dim2", 0, 4, 1, 1, I},   // C38
  {"level3", 0, 1, 0.643, 1, 0},   // C39
  {"pan3", 0, 1, 0.491, 1, 0},   // C40
  {"pitch3_", 0, 1, 0.949, 1, U},   // C41
  {"pulse3", 0, 1, 0.12, 1, 0},   // C42
  {"freq3", 0, 1, 0.563, 1, 0},   // C43
  {"res3", 0, 1, 0.258, 1, 0},   // C44
  {"filter3", 0, 3, 3, 1, I},   // C45
  {"feedback3", 0, 1, 0.714, 1, 0},   // C46
  {"rate3", 0, 1, 0.378, 1, 0},   // C47
  {"dim3", 0, 4, 3, 1, I},   // C48
  {"reverb_mix_", 0, 1, 0.713, 1, U},   // C49
  {"predelay", 0, 1, 0.254, 1, 0},   // C50
  {"reverb_length", 0, 1, 0, 1, 0},   // C51
  {"reverb_fade", 0, 1, 0, 1, 0},   // C52
  {"reverb_pitch", 0, 1, 0.43, 1, 0},   // C53
  {"reverb_early", 0, 1, 0.597, 1, 0},   // C54
  {"mod_depth", 0, 1, 0.309, 1, 0},   // C55
  {"mod_rate", 0, 1, 0.626, 1, 0},   // C56
  {"reverse", 0, 1, 0, 1, I},   // C57
  {"reverb_eq", 0, 4, 0, 1, I},   // C58
  {"l00_mode", 0, 9, 0, 1, I},   // C59
  {"l00_depth", 0, 1, 0.73, 1, 0},   // C60
  {"l00_rand", 0, 1, 0.493, 1, 0},   // C61
  {"l00_rate", 0, 1, 0.316, 1, 0},   // C62
  {"l00_rate10", 0, 1, 0.057, 1, 0},   // C63
  {"l01_mode", 0, 9, 4, 1, I},   // C64
  {"l01_depth", 0, 1, 0.659, 1, 0},   // C65
  {"l01_rand", 0, 1, 0.023, 1, 0},   // C66
  {"l01_rate", 0, 1, 0.938, 1, 0},   // C67
  {"l01_rate10", 0, 1, 0.063, 1, 0},   // C68
  {"l10_mode", 0, 9, 0, 1, I},   // C69
  {"l10_depth", 0, 1, 0.246, 1, 0},   // C70
  {"l10_rand", 0, 1, 0.487, 1, 0},   // C71
  {"l10_rate", 0, 1, 0.276, 1, 0},   // C72
  {"l10_rate10", 0, 1, 0.059, 1, 0},   // C73
  {"l11_mode", 0, 9, 4, 1, I},   // C74
  {"l11_depth", 0, 1, 0.743, 1, 0},   // C75
  {"l11_rand", 0, 1, 0.202, 1, 0},   // C76
  {"l11_rate", 0, 1, 0.68, 1, 0},   // C77
  {"l11_rate10", 0, 1, 0.025, 1, 0},   // C78
  {"l20_mode", 0, 9, 0, 1, I},   // C79
  {"l20_depth", 0, 1, 0.653, 1, 0},   // C80
  {"l20_rand", 0, 1, 0.477, 1, 0},   // C81
  {"l20_rate", 0, 1, 0.256, 1, 0},   // C82
  {"l20_rate10", 0, 1, 0.058, 1, 0},   // C83
  {"l21_mode", 0, 9, 4, 1, I},   // C84
  {"l21_depth", 0, 1, 0.859, 1, 0},   // C85
  {"l21_rand", 0, 1, 0.562, 1, 0},   // C86
  {"l21_rate", 0, 1, 0.73, 1, 0},   // C87
  {"l21_rate10", 0, 1, 0.021, 1, 0},   // C88
};

// DIST (docs/DIST.md): Biztortion's filter, waveshaper and slew limiter, its ranges and defaults (sine_freq_, drive_
// as Biztortion's; width_ in semitones, the band either side of the pitch; slope 0..3: 12 .. 48 dB an octave). A unit
// is one such chain on its own band; the waveshaper's curve, the symmetry and the slew are shared (each unit its own
// copy all the same: polyadic).
const AtticParamDef distParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"pitch_", 24, 138, 69, 1, U}, {"width_", 6, 120, 120, 1, U}, {"drive_", 0, 40, 18, 1, U},
  {"gain_", -40, 6, 0, 1, U}, {"spread_", 0, 1, 0, 1, U}, {"sine_freq_", 0.5f, 100, 3, 0.35f, U},
  {"tanh_amp", 0, 100, 100, 1, 0}, {"tanh_slope", 1, 15, 1, 0.5f, 0}, {"sine_amp", 0, 100, 0, 1, 0},
  {"symmetry", -100, 100, 0, 1, 0}, {"bias", -0.9f, 0.9f, 0, 1, 0}, {"peak", -24, 24, 0, 1, 0}, {"peak_q", 0.1f, 10, 1, 0.4f, 0},
  {"slope", 0, 3, 1, 1, I}, {"transpose", -48, 48, 0, 1, 0}, {"slew", 0, 1, 0, 1, B}, {"slew_rise", 0, 100, 30, 1, 0},
  {"slew_fall", 0, 100, 30, 1, 0}, {"level", -40, 6, -6, 1, 0}, {"mix", 0, 1, 1, 1, 0},
};
// CRUSH (docs/CRUSH.md): CORROSION's crusher and BITGLITTER's (GLITTER between them). A unit is one crusher: its hold
// rate (100 Hz .. 44.1 kHz, as CORROSION's), its bits (1 .. 16; fractional bits move smoothly), its jitter, gain and
// spread. Drive (CORROSION's up to 13 times), asymmetry, slew, tone shared.
const AtticParamDef crushParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"rate_", 100, 44100, 6000, 1, U | Hz | Lg}, {"bits_", 1, 16, 6, 1, U}, {"gain_", -40, 6, 0, 1, U},
  {"spread_", 0, 1, 0, 1, U}, {"jitter_", 0, 1, 0, 1, U},
  {"drive", 0, 24, 0, 1, 0}, {"asymmetry", -1, 1, 0, 1, 0}, {"slew", 0, 1, 0, 1, 0}, {"tone", 400, 18000, 18000, 1, Hz | Lg},
  {"glitter", 0, 1, 0.3f, 1, 0}, {"level", -40, 6, 0, 1, 0}, {"mix", 0, 1, 1, 1, 0},
};

// FILTER (docs/FILTER.md): the multimode filter insert's SVF. A unit: its cutoff as a note (PITCH), RES (Q), MODE
// (LOW PASS, BAND PASS, HIGH PASS, NOTCH, ALL PASS, PEAK), GAIN, SPREAD; DRIVE and TRANSPOSE shared.
const AtticParamDef filterParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"pitch_", 24, 132, 72, 1, U}, {"res_", 0.5f, 40, 2, 1, U | Lg}, {"mode_", 0, 5, 0, 1, U | I},
  {"gain_", -40, 6, 0, 1, U}, {"spread_", 0, 1, 0, 1, U},
  {"drive", 0, 24, 0, 1, 0}, {"transpose", -48, 48, 0, 1, 0}, {"level", -40, 6, 0, 1, 0}, {"mix", 0, 1, 1, 1, 0},
};
// SHIFT (docs/SHIFT.md): FREQ SHIFTER and RING MOD. A unit: HZ, SIDE (+1 up, -1 down, 0 both: a ring), GAIN, SPREAD;
// DIODE (RING MOD's diode ring), FEEDBACK and TIME (FREQ SHIFTER's loop) shared.
const AtticParamDef shiftParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"hz_", 0.1f, 2000, 30, 1, U | Hz | Lg}, {"side_", -1, 1, 1, 1, U}, {"gain_", -40, 6, 0, 1, U},
  {"spread_", 0, 1, 0, 1, U},
  {"diode", 0, 1, 0, 1, 0}, {"feedback", 0, 0.9f, 0, 1, 0}, {"time", 0.002f, 0.5f, 0.12f, 1, S | Lg},
  {"level", -40, 6, 0, 1, 0}, {"mix", 0, 1, 1, 1, 0},
};
// FREEZE (docs/FREEZE.md): a phase vocoder's held spectra. A unit: SMEAR (its lag, seconds), FREEZE (held), SHIFT
// (semitones), DRIFT (phase scatter), GAIN, SPREAD; the band held (LOW .. HIGH) shared.
const AtticParamDef freezeParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"smear_", 0, 30, 2, 0.3f, U | S}, {"freeze_", 0, 1, 0, 1, U | B}, {"shift_", -24, 24, 0, 1, U},
  {"drift_", 0, 1, 0.15f, 1, U}, {"gain_", -40, 6, 0, 1, U}, {"spread_", 0, 1, 0, 1, U},
  {"low", 20, 2000, 40, 1, Hz | Lg}, {"high", 200, 20000, 16000, 1, Hz | Lg}, {"level", -40, 6, 0, 1, 0}, {"mix", 0, 1, 1, 1, 0},
};
// RINGS (docs/RINGS.md): Rings' resonators, the sound the exciter. A unit: PITCH, DAMPING, BRIGHTNESS, GAIN, SPREAD;
// MODEL (MODAL, STRING), STRUCTURE, POSITION, MODES (the modal bank's resolution), INPUT, TRANSPOSE shared.
const AtticParamDef ringsParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"pitch_", 24, 96, 48, 1, U}, {"damping_", 0, 1, 0.7f, 1, U}, {"brightness_", 0, 1, 0.5f, 1, U},
  {"gain_", -40, 6, 0, 1, U}, {"spread_", 0, 1, 0, 1, U},
  {"model", 0, 1, 0, 1, I}, {"structure", 0, 1, 0.25f, 1, 0}, {"position", 0, 1, 0.3f, 1, 0}, {"modes", 8, 64, 32, 1, I},
  {"input", -24, 12, -6, 1, 0}, {"transpose", -48, 48, 0, 1, 0}, {"level", -40, 6, -6, 1, 0}, {"mix", 0, 1, 1, 1, 0},
};
// WARPS (docs/WARPS.md): Warps' cross-modulation between channels. A unit: ALGO, TIMBRE, PARTNER (the modulator's
// channel, that many along), GAIN, SPREAD; DRIVE (the input amplifiers) shared.
const AtticParamDef warpsParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"algo_", 0, 1, 0.4f, 1, U}, {"timbre_", 0, 1, 0.5f, 1, U}, {"partner_", 1, 7, 1, 1, U | I},
  {"gain_", -40, 6, 0, 1, U}, {"spread_", 0, 1, 0, 1, U},
  {"drive", 0, 1, 0.7f, 1, 0}, {"level", -40, 6, 0, 1, 0}, {"mix", 0, 1, 1, 1, 0},
};
// XR (docs/XR.md): AuDelay's network, up to four units (a unit on a channel pair); OUT (AuDelay's, -12 .. +6 dB, its
// skew) and ATTIC's MIX (dry / wet over the whole, 1: the plug-in's own). Time in seconds, AuDelay's skew.
const AtticParamDef xrParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"time_", 0.2f, 16, 0.8f, 0x1.b201c8p-3f, U | S}, {"density_", 0, 1, 0.5f, 1, U},
  {"regen_", 0, 1, 0.5f, 1, U}, {"lofi_", 0, 1, 0.5f, 1, U}, {"mod_", 0, 1, 0.5f, 1, U}, {"pan_", 0, 1, 0.5f, 1, U},
  {"mix_", 0, 1, 0.5f, 1, U}, {"out", -12, 6, 0, 0x1.b5a28cp+0f, 0}, {"mix", 0, 1, 1, 1, 0},
};
// MELT (docs/MELT.md): GRM's Fusion, up to eight players over a memory of spectra. DELAY in seconds (the plug-in's square
// law), FREQ a place on its axis (its square of 22050 Hz), LENGTH, ANGLE in degrees (0: all bins at one delay; 90: one
// pitch spread over time), GAIN, FEEDBACK, PAN, WIDTH; SMOOTH, SIZE (frames of 256 << n samples), OUT and MIX shared.
const AtticParamDef meltParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"delay_", 0, 10, 1, 0.5f, U | S}, {"freq_", 0, 1, 0.1506f, 1, U | Hz}, {"length_", 0.001f, 1, 0.15f, 1, U},
  {"angle_", -90, 90, 0, 1, U}, {"gain_", -40, 0, -6, 1, U}, {"feedback_", 0, 1, 0, 1, U}, {"pan_", -1, 1, 0, 1, U}, {"width_", 0, 1, 0.5f, 1, U},
  {"smooth", 0, 1, 0, 1, 0}, {"size", 0, 9, 2, 1, I}, {"out", -96, 24, 0, 1, 0}, {"mix", 0, 1, 1, 1, 0},
};
// MINCE (docs/MINCE.md): GRM's Grinder, up to four. AMP and FREQ (how long each bin's amplitude and frequency are held),
// SIZE (frames of 4 << n samples), SAMPLE, GAIN; AUX (OFF, SOUND, CHANNEL: the one NEXT along), BALANCE, DEPTH, AUX GAIN;
// the sound's player (PLAY, LOOP, BEGIN, END, RESTART) and MIX shared.
const AtticParamDef minceParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"amp_", 0, 1, 0.02f, 1, U}, {"freq_", 0, 1, 0.02f, 1, U}, {"size_", 0, 11, 6, 1, U | I},
  {"sample_", 0, 1, 0, 1, U | B}, {"gain_", -96, 24, 0, 1, U}, {"aux_", 0, 2, 0, 1, U | I}, {"next_", 1, 7, 1, 1, U | I},
  {"balance_", 0, 1, 1, 1, U}, {"depth_", 0, 1, 1, 1, U}, {"aux_gain_", -96, 24, 0, 1, U},
  {"sound", 0, 1, 1, 1, B}, {"loop", 0, 1, 0, 1, B}, {"begin", 0, 1, 0, 1, 0}, {"end", 0, 1, 1, 1, 0}, {"restart", 0, 1, 0, 1, B}, {"mix", 0, 1, 1, 1, 0},
};
// VIBRA (docs/VIBRA.md): eleven resonators, the sound the exciter. A unit: PITCH, MODEL (KARPLUS .. TUBE), DECAY (seconds
// to -60 dB), DAMPING (how much sooner the treble goes), BRIGHTNESS, GAIN, SPREAD; STIFFNESS and POSITION (STRING's),
// BANDWIDTH (the bodies'), DIFFUSION, INPUT, TRANSPOSE shared.
const AtticParamDef vibraParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"pitch_", 24, 108, 48, 1, U}, {"model_", 0, 10, 2, 1, U | I}, {"decay_", 0.05f, 20, 2, 1, U | S | Lg},
  {"damping_", 0, 1, 0.3f, 1, U}, {"brightness_", 0, 1, 0.5f, 1, U}, {"gain_", -40, 6, 0, 1, U}, {"spread_", 0, 1, 0, 1, U},
  {"stiffness", 0, 1, 0.2f, 1, 0}, {"position", 0, 1, 0.3f, 1, 0}, {"bandwidth", 4, 400, 20, 1, Hz | Lg}, {"diffusion", 0, 1, 0, 1, 0},
  {"input", -24, 24, 0, 1, 0}, {"transpose", -48, 48, 0, 1, 0}, {"level", -40, 6, -6, 1, 0}, {"mix", 0, 1, 1, 1, 0},
};
// 914 (docs/914.md): a fixed filter bank, a unit a band (atti914Hz). A band: its level. TRANSPOSE (the twelve between the
// ends), BANDWIDTH (octaves), DRIVE (each band's own) and SPREAD (1: every band on every channel) shared.
const AtticParamDef bankParams[] = {
  {"active_", 0, 1, 1, 1, U | B}, {"gain_", -40, 6, 0, 1, U},
  {"transpose", -24, 24, 0, 1, 0}, {"bandwidth", 0.03f, 1, 0.5f, 1, Lg}, {"drive", 0, 24, 0, 1, 0}, {"spread", 0, 1, 1, 1, 0},
  {"level", -40, 6, 0, 1, 0}, {"mix", 0, 1, 1, 1, 0},
};
// GONG (docs/GONG.md): AudioThing's Gong Amp, its controls in the AU's normalised values. A unit is a whole Gong Amp on a
// channel pair: its WET, DRIVE, MODULATION, the three microphones' levels, HOWL, CHAIN 1 and 2, TRIP (SYNC, SPEED,
// SPREAD). Shared: what chooses the responses (PITCH LOW / NORMAL / HIGH, DYNAMIC LO / HI, PILLOW, the microphones on,
// TAIL: seconds of response kept), DRY, SOFT CLIP and MIX.
const AtticParamDef gongParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"wet_", 0, 1, 0.5f, 1, U}, {"drive_", 0, 1, 0, 1, U}, {"modulation_", 0, 1, 0, 1, U},
  {"mono_", 0, 1, 1, 1, U}, {"stereo_", 0, 1, 1, 1, U}, {"resonate_", 0, 1, 1, 1, U},
  {"howl_", 0, 1, 0, 1, U | B}, {"chain1_", 0, 1, 0, 1, U | B}, {"chain2_", 0, 1, 0, 1, U | B},
  {"trip_", 0, 1, 0, 1, U | B}, {"trip_sync_", 0, 1, 0, 1, U | B}, {"trip_speed_", 0, 1, 0.111111112f, 1, U}, {"trip_spread_", 0, 1, 0.961843729f, 1, U},
  {"pitch", 0, 2, 1, 1, I}, {"dynamic", 0, 1, 0, 1, I}, {"pillow", 0, 1, 0, 1, B},
  {"mono_on", 0, 1, 1, 1, B}, {"stereo_on", 0, 1, 0, 1, B}, {"resonate_on", 0, 1, 0, 1, B},
  {"dry", 0, 1, 0.500824392f, 1, 0}, {"soft_clip", 0, 1, 1, 1, B}, {"tail", 1, 64, 64, 0.5f, S}, {"mix", 0, 1, 1, 1, 0},
};
// PLAITS (docs/ATTIC.md): a unit is a whole Plaits: its PITCH, MODEL (0 .. 23, in the module's order), HARMONICS, TIMBRE and
// MORPH; STRIKE (struck every EVERY seconds, by CHANCE; off: it sounds on), the low pass gate's DECAY and COLOUR, OUTPUT
// (0 OUT .. 1 AUX), GAIN and SPREAD. TRANSPOSE, LEVEL (global_gain), MIX and the REVERB's SEND shared.
const AtticParamDef plaitsParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"pitch_", 24, 108, 48, 1, U}, {"model_", 0, 23, 8, 1, U | I}, {"harmonics_", 0, 1, 0.5f, 1, U},
  {"timbre_", 0, 1, 0.5f, 1, U}, {"morph_", 0, 1, 0.5f, 1, U}, {"strike_", 0, 1, 0, 1, U | B}, {"every_", 0.1f, 20, 1, 1, U | S | Lg},
  {"chance_", 0, 1, 1, 1, U}, {"decay_", 0, 1, 0.5f, 1, U}, {"colour_", 0, 1, 0.5f, 1, U}, {"output_", 0, 1, 0, 1, U},
  {"gain_", -40, 6, 0, 1, U}, {"spread_", 0, 1, 0, 1, U},
  {"transpose", -48, 48, 0, 1, 0}, {"global_gain", -120, 12, 0, 4, 0}, {"mix", 0, 1, 1, 1, 0}, {"send", 0, 1, 0, 1, 0},
};
// SYNCLA (docs/ATTIC.md): a unit is a whole Synclavier II with a patch of its own: PITCH, PATCH (VAULT's recipes, by number), VARIANT
// (0 the recipe, else how it is moved), FM (how deep, by its half: twice either way), DECAY (a quarter .. four times); STRIKE (a key
// pressed every EVERY seconds, by CHANCE, held for LENGTH; off: held down), GAIN and SPREAD. The rest as PLAITS.
const AtticParamDef synclaParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"pitch_", 24, 108, 48, 1, U}, {"patch_", 0, AtticSynclaPatches - 1, 0, 1, U | I}, {"variant_", 0, AtticVaultVariants, 0, 1, U | I},
  {"fm_", 0, 1, 0.5f, 1, U}, {"decay_", 0, 1, 0.5f, 1, U}, {"strike_", 0, 1, 1, 1, U | B}, {"every_", 0.1f, 20, 2, 1, U | S | Lg}, {"chance_", 0, 1, 1, 1, U},
  {"length_", 0.02f, 20, 1, 1, U | S | Lg}, {"gain_", -40, 6, 0, 1, U}, {"spread_", 0, 1, 0, 1, U},
  {"transpose", -48, 48, 0, 1, 0}, {"global_gain", -120, 12, 0, 4, 0}, {"mix", 0, 1, 1, 1, 0}, {"send", 0, 1, 0, 1, 0},
};
// GENDYN (docs/ATTIC.md): likewise a whole GENDYN, with STEPS (how far its points walk, by its half: sixteen times either way) and TEAR (more
// than the patch has: periods torn, up to noise) in FM's place.
const AtticParamDef gendynParams[] = {
  {"active_", 0, 1, 0, 1, U | B}, {"pitch_", 24, 108, 48, 1, U}, {"patch_", 0, AtticGendynPatches - 1, 0, 1, U | I}, {"variant_", 0, AtticVaultVariants, 0, 1, U | I},
  {"steps_", 0, 1, 0.5f, 1, U}, {"tear_", 0, 1, 0, 1, U}, {"decay_", 0, 1, 0.5f, 1, U}, {"strike_", 0, 1, 1, 1, U | B}, {"every_", 0.1f, 20, 2, 1, U | S | Lg},
  {"chance_", 0, 1, 1, 1, U}, {"length_", 0.02f, 20, 1, 1, U | S | Lg}, {"gain_", -40, 6, 0, 1, U}, {"spread_", 0, 1, 0, 1, U},
  {"transpose", -48, 48, 0, 1, 0}, {"global_gain", -120, 12, 0, 4, 0}, {"mix", 0, 1, 1, 1, 0}, {"send", 0, 1, 0, 1, 0},
};

// The modulators (spec/modulation.md §2.1, §3.1, §4.1). Atelier's patches name polyadic "multiplicity"
// (older ones "free"): read as polyadic.
const AtticParamDef agitationParams[] = {
  {"freq", 0, 200, 0.25f, 0.15f, 0}, {"amp", 0, 1, 1, 1, 0}, {"ease", -1, 1, 0, 1, 0}, {"periodicity", 0, 1, 0, 1, 0},
  {"slant", -1, 1, 0, 1, 0}, {"jitter", 0, 1, 0, 1, 0}, {"run", 0, 1, 1, 1, B}, {"polyadic", 0, 1, 1, 1, B},
};
const AtticParamDef peakParams[] = {
  {"trigger", 0, 1, 0, 1, B}, {"time", 0, 60, 1, 0.25f, 0}, {"slant", -1, 1, 0, 1, 0}, {"amplitude", 0, 1, 1, 1, 0},
  {"delay", 0, 30, 0, 0.25f, 0}, {"repeats", 1, 16, 1, 0.5f, ApfInt}, {"ease", -1, 1, 0, 1, 0}, {"hold", 0, 1, 0, 1, B},
  {"chance", 0, 1, 1, 1, 0}, {"inf_repeat", 0, 1, 0, 1, B}, {"polyadic", 0, 1, 1, 1, B},
};
const AtticParamDef controlParams[] = {
  {"amp", -1, 1, 0, 1, 0}, {"delay", 0, 20, 0, 0.3f, 0}, {"smooth", 0, 60, 0, 0.25f, 0}, {"skew", -1, 1, 0, 1, 0},
  {"loop", 0, 1, 0, 1, 0}, {"run", 0, 1, 1, 1, B}, {"polyadic", 0, 1, 1, 1, B},
};

// Attic for iOS's own (attic_mod.cpp): LFO, FOLLOW, STEPS, CHAOS
const AtticParamDef lfoParams[] = {
  {"rate", 0.01f, 40, 0.5f, 0.3f, ApfHz}, {"wave", 0, 4, 0, 1, ApfInt}, {"amp", 0, 1, 1, 1, 0}, {"phase", 0, 1, 0, 1, 0},
  {"spread", 0, 1, 0, 1, 0}, {"polyadic", 0, 1, 1, 1, B},
};
const AtticParamDef followParams[] = {
  {"amp", -1, 1, 1, 1, 0}, {"floor", -72, -6, -48, 1, 0}, {"attack", 0.001f, 2, 0.01f, 0.3f, ApfSec},
  {"release", 0.01f, 5, 0.3f, 0.3f, ApfSec}, {"polyadic", 0, 1, 0, 1, B},
};
const AtticParamDef stepsParams[] = {
  {"rate", 0.05f, 20, 2, 0.3f, ApfHz}, {"count", 2, 8, 8, 1, ApfInt}, {"glide", 0, 1, 0, 1, 0}, {"amp", 0, 1, 1, 1, 0},
  {"step_1", -1, 1, 0, 1, 0}, {"step_2", -1, 1, 0, 1, 0}, {"step_3", -1, 1, 0, 1, 0}, {"step_4", -1, 1, 0, 1, 0},
  {"step_5", -1, 1, 0, 1, 0}, {"step_6", -1, 1, 0, 1, 0}, {"step_7", -1, 1, 0, 1, 0}, {"step_8", -1, 1, 0, 1, 0},
  {"polyadic", 0, 1, 0, 1, B},
};
const AtticParamDef chaosParams[] = {
  {"speed", 0.01f, 10, 0.5f, 0.4f, 0}, {"amp", 0, 1, 1, 1, 0}, {"chaos", 0, 1, 0.5f, 1, 0}, {"polyadic", 0, 1, 1, 1, B},
};

AtticKindDef make(const AtticParamDef *p, int n, int units) {
  int slots = 0;
  for (int i = 0; i < n; ++i) slots += (p[i].flags & ApfUnit) ? units : 1;
  return {p, n, units, slots};
}
} // namespace

const AtticKindDef &atticKind(int kind) {
  static const AtticKindDef defs[AtticKinds] = {
    make(genParams, int(std::size(genParams)), 16),
    make(combParams, int(std::size(combParams)), 16),
    make(bandParams, int(std::size(bandParams)), 16), make(pitchParams, int(std::size(pitchParams)), 8), make(timeParams, int(std::size(timeParams)), 32), make(playParams, int(std::size(playParams)), 16),
    make(gainParams, int(std::size(gainParams)), 0),
    make(holeParams, int(std::size(holeParams)), 8),
    make(cloneParams, int(std::size(cloneParams)), 8),
    make(phaseParams, int(std::size(phaseParams)), 8),
    make(spaceParams, int(std::size(spaceParams)), 1),
    make(distParams, int(std::size(distParams)), 8),
    make(crushParams, int(std::size(crushParams)), 8),
    make(filterParams, int(std::size(filterParams)), 8),
    make(shiftParams, int(std::size(shiftParams)), 8),
    make(freezeParams, int(std::size(freezeParams)), 8),
    make(ringsParams, int(std::size(ringsParams)), 8),
    make(warpsParams, int(std::size(warpsParams)), 8),
    make(xrParams, int(std::size(xrParams)), 4),
    make(meltParams, int(std::size(meltParams)), 8),
    make(minceParams, int(std::size(minceParams)), 4),
    make(vibraParams, int(std::size(vibraParams)), 8),
    make(bankParams, int(std::size(bankParams)), Atti914Bands),
    make(gongParams, int(std::size(gongParams)), 4),
    make(plaitsParams, int(std::size(plaitsParams)), 8),
    make(synclaParams, int(std::size(synclaParams)), 8),
    make(gendynParams, int(std::size(gendynParams)), 8),
  };
  return defs[std::clamp(kind, 0, AtticKinds - 1)];
}
const AtticKindDef &atticModKindDef(int kind) {
  static const AtticKindDef defs[AtticModKinds] = {make(agitationParams, int(std::size(agitationParams)), 0),
                                                   make(peakParams, int(std::size(peakParams)), 0),
                                                   make(controlParams, int(std::size(controlParams)), 0),
                                                   make(lfoParams, int(std::size(lfoParams)), 0),
                                                   make(followParams, int(std::size(followParams)), 0),
                                                   make(stepsParams, int(std::size(stepsParams)), 0),
                                                   make(chaosParams, int(std::size(chaosParams)), 0),
  };
  return defs[std::clamp(kind, 0, AtticModKinds - 1)];
}

float atti914Hz(int band) {
  static const float hz[Atti914Bands] = {80, 125, 175, 250, 350, 500, 700, 1000, 1400, 2000, 2800, 4000, 5600, 8000};
  return hz[std::clamp(band, 0, Atti914Bands - 1)];
}
const char *atticKindName(int k) {
  static const char *n[] = {"GEN", "COMB", "BAND", "PITCH", "TIME", "PLAY", "GAIN", "HOLE", "CLONE", "PHASE", "SPACE", "DIST", "CRUSH", "FILTER", "SHIFT", "FREEZE", "RINGS", "WARPS", "XR", "MELT", "MINCE", "VIBRA", "914", "GONG", "PLAITS", "SYNCLA", "GENDYN"};
  return n[std::clamp(k, 0, AtticKinds - 1)];
}
const char *atticKindTag(int k) {
  static const char *n[] = {"GRMGen", "GRMComb", "GRMBand", "GRMPitch", "GRMTime", "GRMPlay", "GRMGain", "AmaltheaHole", "AmaltheaClone", "AmaltheaPhase", "AmaltheaSpace", "AmaltheaDist", "AmaltheaCrush", "AmaltheaFilter", "AmaltheaShift", "AmaltheaFreeze", "AmaltheaRings", "AmaltheaWarps", "AmaltheaXr", "AmaltheaMelt", "AmaltheaMince", "AmaltheaVibra", "Amalthea914", "AmaltheaGong", "AmaltheaPlaits", "AmaltheaSyncla", "AmaltheaGendyn"};
  return n[std::clamp(k, 0, AtticKinds - 1)];
}
const char *atticModName(int k) {
  static const char *n[] = {"DRIFT", "STRIKE", "MACRO", "LFO", "FOLLOW", "STEPS", "CHAOS"};   // (AGITATION, PEAK, CONTROL by Attic for iOS's plainer names; then its own)
  return n[std::clamp(k, 0, AtticModKinds - 1)];
}
const char *atticModTag(int k) {
  static const char *n[] = {"GRMAgitation", "GRMPeak", "GRMControl", "AtticLfo", "AtticFollow", "AtticSteps", "AtticChaos"};
  return n[std::clamp(k, 0, AtticModKinds - 1)];
}

int atticParamIndex(const AtticKindDef &d, const std::string &id) {
  for (int i = 0; i < d.count; ++i) if (id == d.params[i].id) return i;
  return -1;
}
int atticSlot(const AtticKindDef &d, int param, int unit) {
  int s = 0;
  for (int i = 0; i < param; ++i) s += (d.params[i].flags & ApfUnit) ? d.units : 1;
  return s + ((d.params[param].flags & ApfUnit) ? std::clamp(unit, 0, d.units - 1) : 0);
}
#if defined(__APPLE__)
extern "C" float __exp10f(float);
static inline float exp10f_(float x) { return __exp10f(x); }
#else
static inline float exp10f_(float x) { return std::pow(10.0f, x); }
#endif
float atticToNorm(const AtticParamDef &p, float v) {   // JUCE NormalisableRange::convertTo0to1, float
  if (p.max <= p.min) return 0;
  if (p.flags & ApfLog) {   // (Replicant's frequency ranges: the decades evenly)
    const float l0 = std::log10(p.min);
    return std::clamp((std::log10(std::clamp(v, p.min, p.max)) - l0) / (std::log10(p.max) - l0), 0.f, 1.f);
  }
  float prop = std::clamp((v - p.min) / (p.max - p.min), 0.f, 1.f);
  if (p.skew == 1) return prop;
  if (p.flags & ApfSym) {
    const float d = 2 * prop - 1;
    return (1 + std::pow(std::fabs(d), p.skew) * (d > 0 ? 1.f : -1.f)) / 2;
  }
  return std::pow(prop, p.skew);
}
float atticFromNorm(const AtticParamDef &p, float n) {   // JUCE convertFrom0to1, float
  float prop = std::clamp(n, 0.f, 1.f);
  if (p.flags & ApfLog) {
    const float l0 = std::log10(p.min), l1 = std::log10(p.max);
    return std::clamp(exp10f_(std::fma(prop, l1 - l0, l0)), p.min, p.max);
  }
  if (p.skew != 1) {
    if (p.flags & ApfSym) {
      const float d = 2 * prop - 1;
      prop = (1 + std::exp(std::log(std::fabs(d)) / p.skew) * (d > 0 ? 1.f : -1.f)) / 2;
    } else if (prop > 0) prop = std::exp(std::log(prop) / p.skew);
  }
  float v = p.min + (p.max - p.min) * prop;
  if (p.flags & ApfInt) v = std::clamp(p.min + std::round(v - p.min), p.min, p.max);
  return v;
}

AtticProcessor atticDefaultProcessor(int kind) {
  AtticProcessor p;
  p.kind = kind;
  const auto &d = atticKind(kind);
  for (int i = 0; i < d.count; ++i)
    for (int u = 0; u < ((d.params[i].flags & ApfUnit) ? d.units : 1); ++u) p.v[size_t(atticSlot(d, i, u))] = d.params[i].def;
  if (kind == AkClone || kind == AkPhase || kind == AkDist || kind == AkCrush || kind == AkFilter || kind == AkShift || kind == AkFreeze || kind == AkRings || kind == AkWarps || kind == AkXr || kind == AkMelt || kind == AkMince || kind == AkVibra || kind == AkGong || kind == AkPlaits || atticIsVault(kind)) {   // Replicant's, PhaseThree's birth: one (the effects after them: one)
    const int a = atticParamIndex(d, "active_");
    for (int u = 0; u < d.units; ++u) p.v[size_t(atticSlot(d, a, u))] = u == 0 ? 1.f : 0.f;
  }
  if (kind == AkMelt) {   // the plug-in's player 1; the others half a second apart after it
    const int t = atticParamIndex(d, "delay_");
    for (int u = 0; u < d.units; ++u) p.v[size_t(atticSlot(d, t, u))] = 1 + 0.5f * float(u);
  }
  if (kind == AkHole) {   // ODC's own defaults: two lines on (each on its own channel), times apart; eight times ready
    const int a = atticParamIndex(d, "active_"), t = atticParamIndex(d, "delay_");
    static const float times[8] = {0.25f, 0.375f, 0.5f, 0.1875f, 0.625f, 0.3125f, 0.75f, 0.4375f};
    for (int u = 0; u < d.units; ++u) {
      p.v[size_t(atticSlot(d, a, u))] = u < 2 ? 1.f : 0.f;
      p.v[size_t(atticSlot(d, t, u))] = times[u % 8];
    }
  }
  return p;
}
AtticModulator atticDefaultModulator(int kind) {
  AtticModulator m;
  m.kind = kind;
  const auto &d = atticModKindDef(kind);
  for (int i = 0; i < d.count; ++i) m.v[size_t(atticSlot(d, i))] = d.params[i].def;
  return m;
}
} // namespace amalthea
