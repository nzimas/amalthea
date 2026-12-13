// BENT's presets (bent_dsp.hpp): Malfunction 3's 24 factory settings, values as the files hold them, our own names.
// {name, bend Hz, bend resonance %, gate dB, level %, mode B, filter Hz, filter resonance %, filter mode, stages, mix %,
//  LFO 1 {depth %, Hz, stereo deg, N, D, shape, sync}, LFO 2 {...}}. Append only: recipes hold them by place.
struct BentPreset { const char *name; BentPatch patch; };
const BentPreset BentPresets[] = {
  {"LOW WOBBLE", {20000.f, 100.f, -60.f, 100.f, false, 3051.65405f, 35.4638443f, BentFilter::lowPass, 1, 100.f, {0.f, 0.999999046f, 0.f, 1, 4, 0, true}, {-48.8007011f, 0.999999046f, 90.0734253f, 1, 4, 6, true}}},
  {"CORRODED", {1145.77368f, 35.5048943f, -60.f, 50.f, false, 20000.f, 20.f, BentFilter::bypass, 2, 100.f, {-13.5393028f, 0.999999046f, 0.f, 16, 4, 2, true}, {0.f, 0.999999046f, 0.f, 1, 4, 0, true}}},
  {"CURSED", {199.56575f, 14.9697285f, -60.f, 100.f, true, 1003.59308f, 19.9629059f, BentFilter::highPass, 2, 100.f, {0.989663601f, 0.999999046f, 0.149581432f, 1, 4, 0, false}, {0.f, 0.298988819f, -90.0349121f, 1, 4, 0, false}}},
  {"PLAIN", {2500.f, 50.f, -60.f, 50.f, false, 20000.f, 20.f, BentFilter::lowPass, 2, 100.f, {0.f, 0.999999046f, 0.f, 1, 4, 0, true}, {0.f, 0.999999046f, 0.f, 1, 4, 0, true}}},
  {"WUB", {10451.9512f, 14.5351591f, -66.6373138f, 66.6131973f, true, 20000.f, 14.9664583f, BentFilter::lowPass, 4, 100.f, {-35.4774284f, 0.999999046f, -180.f, 4, 4, 12, true}, {-74.7443924f, 0.999999046f, 0.f, 1, 4, 11, true}}},
  {"TORTURE", {800.246338f, 38.7558403f, -60.f, 50.f, true, 99.967186f, 15.0488138f, BentFilter::highPass, 4, 100.f, {1.04688406f, 0.999999046f, 90.0413513f, 3, 4, 0, true}, {0.f, 0.999999046f, 0.f, 4, 4, 1, true}}},
  {"FLIP", {7766.39941f, 28.4824104f, -96.f, 63.6259689f, true, 2047.41821f, 0.f, BentFilter::notch, 4, 100.f, {-29.3311176f, 1.25f, 0.f, 4, 4, 4, true}, {100.f, 0.609438419f, -180.f, 4, 4, 0, true}}},
  {"CRUNCH", {1051.18018f, 0.f, -96.f, 62.9674835f, false, 6247.2041f, 15.0429668f, BentFilter::highPass, 4, 100.f, {100.f, 1.25f, 90.0914536f, 4, 4, 2, true}, {-100.f, 0.609438419f, -89.9951096f, 2, 4, 14, true}}},
  {"KICK MUNCH", {20000.f, 0.f, -60.f, 65.0051651f, false, 1147.57031f, 14.9922342f, BentFilter::lowPass, 2, 100.f, {-8.52274895f, 0.999999046f, -90.0278549f, 1, 4, 1, true}, {100.f, 0.999999046f, 0.f, 1, 4, 10, true}}},
  {"TURNTABLE", {175.34343f, 0.f, -34.9821014f, 33.281414f, true, 1002.20093f, 46.5097542f, BentFilter::peaking, 4, 100.f, {0.f, 0.999999046f, 0.f, 1, 4, 0, true}, {76.8755646f, 0.999999046f, 180.f, 8, 4, 1, true}}},
  {"PHASER", {20000.f, 15.5283213f, -60.f, 65.0264587f, false, 1948.19324f, 29.9654846f, BentFilter::notch, 4, 100.f, {-1.54893994f, 0.999999046f, -180.f, 1, 4, 7, true}, {67.5801239f, 0.999999046f, 180.f, 1, 6, 1, true}}},
  {"SERPENT", {20000.f, 0.f, -60.f, 37.5476799f, true, 1750.33691f, 66.5982208f, BentFilter::bandPass, 2, 100.f, {0.f, 0.999999046f, 0.f, 1, 4, 0, true}, {30.0171261f, 0.484101772f, 180.f, 1, 4, 0, false}}},
  {"PUNCH", {20000.f, 0.f, -60.f, 64.9939194f, false, 8751.89453f, 30.3857117f, BentFilter::notch, 2, 100.f, {-19.9590206f, 0.999999046f, 0.f, 2, 4, 12, true}, {-100.f, 0.999999046f, 0.f, 1, 4, 10, true}}},
  {"SANDPAPER", {99.9576416f, 100.f, -60.f, 69.5888519f, false, 538.156616f, 0.f, BentFilter::notch, 4, 100.f, {0.f, 0.999999046f, 0.f, 1, 4, 0, true}, {45.0006485f, 0.999999046f, 180.f, 6, 4, 0, true}}},
  {"RISING", {4048.14551f, 70.0424347f, -60.f, 45.4820442f, true, 6955.08154f, 25.0380745f, BentFilter::notch, 4, 100.f, {-63.3329468f, 0.999999046f, 0.f, 4, 4, 10, true}, {-100.f, 0.999999046f, 0.f, 4, 4, 2, true}}},
  {"TAKEOFF", {492.58194f, 24.7978554f, -60.f, 55.5390587f, true, 105.410339f, 10.4736223f, BentFilter::highPass, 3, 100.f, {-9.95396423f, 0.999999046f, 0.f, 16, 4, 2, true}, {-15.3757811f, 0.999999046f, 0.f, 16, 4, 2, true}}},
  {"SHAKE", {4849.64648f, 0.f, -60.f, 50.f, false, 20000.f, 20.f, BentFilter::lowPass, 2, 100.f, {3.31991911f, 11.047864f, 90.0259628f, 1, 4, 0, false}, {0.f, 0.999999046f, 0.f, 1, 4, 0, true}}},
  {"SMACK", {336.221924f, 15.9277363f, -60.f, 80.4999695f, true, 7287.34033f, 40.5116882f, BentFilter::bandPass, 1, 100.f, {30.0123444f, 0.999999046f, 0.f, 2, 4, 3, true}, {-48.5725327f, 0.999999046f, 0.f, 2, 4, 6, true}}},
  {"STAIRS", {601.103821f, 30.5244236f, -60.f, 70.0458527f, false, 734.827209f, 21.3369274f, BentFilter::lowPass, 4, 100.f, {30.4844379f, 0.999999046f, 0.f, 4, 4, 14, true}, {49.3291397f, 0.999999046f, 0.f, 8, 4, 14, true}}},
  {"STEP BENDER", {305.030853f, 10.490243f, -60.f, 57.5030632f, false, 2949.5022f, 15.0263548f, BentFilter::bypass, 2, 100.f, {88.5261993f, 0.999999046f, 180.f, 2, 4, 14, true}, {37.4949951f, 0.999999046f, 60.0042572f, 3, 4, 13, true}}},
  {"RUPTURE", {1500.49561f, 0.f, -60.f, 54.7304688f, false, 195.492645f, 15.4501934f, BentFilter::highPass, 1, 100.f, {3.00059319f, 0.76038599f, 180.f, 1, 4, 0, false}, {0.f, 0.999999046f, 0.f, 1, 4, 0, true}}},
  {"TORN", {770.628723f, 0.f, -60.f, 69.984642f, true, 3201.94263f, 14.9922342f, BentFilter::lowPass, 2, 100.f, {-100.f, 0.999999046f, 0.f, 1, 4, 10, true}, {55.4647217f, 0.999999046f, 0.f, 4, 4, 2, true}}},
  {"ETCHING", {375.169495f, 30.0449162f, -60.f, 64.6376724f, false, 1245.87109f, 24.9326019f, BentFilter::highPass, 2, 100.f, {-34.9427452f, 0.999999046f, 0.f, 1, 4, 3, true}, {44.9548378f, 0.999999046f, 0.f, 1, 8, 2, true}}},
  {"WARP", {2496.20679f, 50.f, -60.f, 75.4638596f, false, 20000.f, 0.f, BentFilter::notch, 4, 100.f, {100.f, 0.999999046f, -180.f, 1, 4, 2, true}, {-100.f, 0.999999046f, 0.f, 4, 4, 12, true}}},
};
constexpr int BentPresetCount = int(sizeof BentPresets / sizeof *BentPresets);
