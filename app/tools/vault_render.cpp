// SPDX-License-Identifier: GPL-3.0-or-later
// VAULT on the Mac. check [FROM EVERY]: every recipe played with its phrase and measured, a line each. wav RECIPE SEED SECONDS FILE.
// patch "id value, id value" "note at length velocity press; ..." SECONDS FILE: a sound by its levers. cost: eight notes.
// biofield tables: its waves. screens DIR [recipe]. "arp2600" or "biofield" before any of them: that one, else the CS-80. cc FILE: the machine as an OXI One instrument definition. chart: its MIDI chart.
#include "../src/core.hpp"
#include "../src/ui.hpp"
#include "../src/vault.hpp"
#include "../src/vault_biofield.hpp"
#include "../src/vault_dsp.hpp"
#include "../src/vault_synclavier.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <sstream>
#include <set>
using namespace amalthea;
static bool wav(const char *path, const std::vector<float> &x) {
  FILE *f = std::fopen(path, "wb"); if (!f) return false; const uint32_t n = uint32_t(x.size() * 4); auto u4 = [&](uint32_t v) { std::fwrite(&v, 4, 1, f); }; auto u2 = [&](uint16_t v) { std::fwrite(&v, 2, 1, f); };
  std::fwrite("RIFF", 4, 1, f); u4(36 + n); std::fwrite("WAVEfmt ", 8, 1, f); u4(16); u2(3); u2(2); u4(44100); u4(352800); u2(8); u2(32); std::fwrite("data", 4, 1, f); u4(n); std::fwrite(x.data(), 4, x.size(), f); return std::fclose(f) == 0;   // (32 bits, floating)
}
static std::vector<float> phrase(const VaultState &s, double seconds, double *cpu) {
  VaultAudio a; a.activate(true); a.submit(s, s.scale, s.root); a.transport(true); std::vector<float> o, b(512); double spent = 0; const int blocks = int(seconds * 44100 / 256);
  for (int k = 0; k < blocks; ++k) { if (k == blocks * 4 / 5) a.transport(false); const auto c = std::chrono::steady_clock::now(); a.render(b.data(), 256); spent += std::chrono::duration<double>(std::chrono::steady_clock::now() - c).count(); o.insert(o.end(), b.begin(), b.end()); } if (cpu) *cpu = spent / seconds; return o;
}
int main(int argc, char **argv) {
  int K = 0; if (argc > 2) for (auto &[n, k] : {std::pair{"arp2600", int(VmArp2600)}, {"biofield", int(VmBiofield)}, {"synclavier", int(VmSynclavier)}, {"more", int(VmMore)}, {"more2", VmMore + 1}, {"more3", VmMore + 2}, {"more4", VmMore + 3}, {"more5", VmMore + 4}, {"more6", VmMore + 5}, {"more7", VmMore + 6}, {"more8", VmMore + 7}, {"more9", VmMore + 8}, {"more10", VmMore + 9}, {"more11", VmMore + 10}, {"more12", VmMore + 11}, {"more13", VmMore + 12}}) if (!K && k < vaultMachines() && std::string(argv[1]) == n) { K = k; --argc; ++argv; } const std::string what = argc > 1 ? argv[1] : ""; const auto &m = vaultMachine(K);
  if (what == "check") {
    int bad = 0; const int every = argc > 3 ? std::max(1, std::atoi(argv[3])) : 1; for (int r = argc > 2 ? std::atoi(argv[2]) : 0; r < m.recipes; r += every) for (int s = 0; s < 2; ++s) { VaultState g; vaultBlank(g, K, 7); g.seq.on = false; if (s) vaultDraw(g.patch, K, r, uint32_t(r * 77 + 5)); else vaultRecall(g.patch, K, r); double cpu = 0; const auto x = phrase(g, 12, &cpu); double sum = 0, peak = 0, bright = 0, last = 0; bool nan = false; for (size_t i = 2; i < x.size(); ++i) { if (!std::isfinite(x[i])) nan = true; sum += x[i] * x[i]; peak = std::max(peak, double(std::fabs(x[i]))); const double d = x[i] - x[i - 2]; bright += d * d; } const double rms = std::sqrt(sum / double(x.size())); for (size_t i = x.size() - 8820; i < x.size(); ++i) last = std::max(last, double(std::fabs(x[i]))); const char *flag = nan ? "BAD" : rms < .02 ? "QUIET" : peak > .885 ? "LIMITED" : std::sqrt(bright / sum) > .9 ? "HARSH" : ""; bad += *flag != 0; std::printf("%3d %-11s %-28s rms %.3f peak %.2f bright %.3f tail %.4f cpu %.4f %s\n", r, vaultRecipeFamily(K, r), vaultRecipeNameOf(K, r), rms, peak, std::sqrt(bright / std::max(1e-12, sum)), last, cpu, flag); }
    std::printf("%d recipes, %d to look at\n", m.recipes, bad); return 0;
  }
  if (what == "pitch") {   // [FROM EVERY]: A-2 and A-3 held: which note comes out, in semitones from the key (autocorrelation, 0.5 s in), and how sure that is
    const int every = argc > 3 ? std::max(1, std::atoi(argv[3])) : 1;
    for (int r = argc > 2 ? std::atoi(argv[2]) : 0; r < m.recipes; r += every) {
      std::printf("%3d %-18s %-28s", r, vaultRecipeFamily(K, r), vaultRecipeNameOf(K, r));
      for (int key : {45, 57}) {
        VaultState g; vaultBlank(g, K, 7); g.seq.on = false; vaultRecall(g.patch, K, r); auto e = vaultEngine(K); for (int k = 0; k < m.params; ++k) e->set(k, g.patch.v[size_t(k)], true); e->clear(); e->settle(); e->on(key, float(key), .8f); std::vector<float> x; float l[VaultBlock], q[VaultBlock]; while (x.size() < 31000) { if (!e->render(l, q)) { std::fill(l, l + VaultBlock, 0.f); std::fill(q, q + VaultBlock, 0.f); } for (int i = 0; i < VaultBlock; ++i) x.push_back(l[i] + q[i]); }
        const double want = 440 * std::pow(2, (key - 69) / 12.); const int at = 12000, n = 8192; double best = 0, lag = 0; std::vector<double> c(2000); double e0 = 1e-12; for (int i = 0; i < n; ++i) e0 += double(x[at + i]) * x[at + i];
        for (int d = 12; d < 1999; ++d) { double v = 0, w = 1e-12; for (int i = 0; i < n; ++i) { v += double(x[at + i]) * x[at + i + d]; w += double(x[at + i + d]) * x[at + i + d]; } c[d] = v / std::sqrt(e0 * w); best = std::max(best, c[d]); }
        for (int d = 14; d < 1998; ++d) if (c[d] > .93 * best && c[d] >= c[d - 1] && c[d] >= c[d + 1]) { const double b = c[d - 1] - 2 * c[d] + c[d + 1]; lag = d + (b ? .5 * (c[d - 1] - c[d + 1]) / b : 0); break; }
        std::printf("  %7.2f (%.2f)", lag ? 12 * std::log2(44100 / lag / want) : 99., best);
      }
      std::printf("\n");
    }
    return 0;
  }
  if (what == "controls" && K == VmBiofield) { for (int k = 0; k < m.params; ++k) { const auto &p = m.param[k]; std::printf("%s %d %d %d %d %d", p.id, biofieldNative(k), int(p.unit == VuBipolar ? 1 : p.unit == VuSemis ? 2 : 0), int(p.steps), biofieldValue(k, p.def), int(p.notches)); std::printf("\n"); } return 0; }   // for ~/tools/biofield_re/imp, which turns sound dumps into recipes
  if (what == "notes" && argc > 5) { for (int r = std::atoi(argv[2]); r < m.recipes; r += std::max(1, std::atoi(argv[3]))) { VaultPatch p; vaultRecall(p, K, r); const auto x = vaultRenderOffline(p, {{0, .96, std::atoi(argv[4]), .787f}}, 1.4); if (!wav((std::string(argv[5]) + "/" + std::to_string(r) + ".wav").c_str(), x)) return 1; } return 0; }   // FROM EVERY KEY FOLDER: one note of each recipe
  if (what == "faults" && K == VmBiofield) { VaultPatch p; for (int r = 0; r < m.recipes; ++r) vaultRecall(p, K, r); for (auto &f : biofieldRecipeFaults()) std::printf("%s\n", f.c_str()); return 0; }
  if (what == "faults" && K >= VmMore) { VaultPatch p; for (int r = 0; r < m.recipes; ++r) vaultRecall(p, K, r); for (auto &f : vaultMore(K - VmMore)->faults()) std::printf("%s\n", f.c_str()); return 0; }
  if (what == "faults" && K == VmSynclavier) { VaultPatch p; for (int r = 0; r < m.recipes; ++r) vaultRecall(p, K, r); for (auto &f : synRecipeFaults()) std::printf("%s\n", f.c_str()); return 0; }
  if (what == "tables" && K == VmBiofield) {   // each of its waves at the start, the middle and the end of its table: how loud, how bright (Hz)
    for (int s = 1; s < BsShapes; ++s) {
      std::printf("%3d %-12s", s, s < BsTable ? m.param[BoShape].words[s] : biofieldTableName(s - BsTable));
      for (float w : {.02f, .5f, .95f}) { VaultPatch p; p.machine = K; for (int k = 0; k < m.params; ++k) p.v[size_t(k)] = m.param[k].def; p.v[size_t(bloFilter(0, BfCut))] = 1; p.v[BoShape] = vaultAt(m.param[BoShape], s); p.v[BoWidth] = w; const auto x = vaultRenderOffline(p, {{0, .5, 48, .9f}}, .5); double e = 1e-12, d = 0; for (size_t k = 8000; k + 2 < x.size(); k += 2) { e += double(x[k]) * x[k]; d += double(x[k + 2] - x[k]) * (x[k + 2] - x[k]); } std::printf("  %.3f %5.0f", std::sqrt(e / double(x.size() - 8000) * 2), std::sqrt(d / e) * 44100 / 6.283); }
      std::printf("\n");
    }
    return 0;
  }
  if (what == "loud") {   // each recipe's own loudness, as if VOLUME stood at 80: the loudest 400 ms, and the highest peak
    const int every = argc > 3 ? std::max(1, std::atoi(argv[3])) : 1; for (int r = argc > 2 ? std::atoi(argv[2]) : 0; r < m.recipes; r += every) { VaultState g; vaultBlank(g, K, 7); g.seq.on = false; vaultRecall(g.patch, K, r); g.patch.v[size_t(vaultParamOf(K, "volume"))] = .8f; g.level = .1f; const auto x = phrase(g, 16, nullptr); const double up = 1 / (.01 * 1.5625); double peak = 0, loud = 0; const size_t w = 17640 * 2; for (size_t i = 0; i + w <= x.size(); i += w / 4) { double q = 0; for (size_t k = i; k < i + w; ++k) { q += x[k] * x[k]; peak = std::max(peak, double(std::fabs(x[k]))); } loud = std::max(loud, std::sqrt(q / double(w))); } std::printf("%d %.4f %.4f\n", r, loud * up, peak * up); } return 0;
  }
  if (what == "wav" && argc > 5) { VaultState g; vaultBlank(g, K, 7); g.seq.on = false; if (std::atoi(argv[3])) vaultDraw(g.patch, K, std::atoi(argv[2]), uint32_t(std::atoi(argv[3]))); else vaultRecall(g.patch, K, std::atoi(argv[2])); return !wav(argv[5], phrase(g, std::atof(argv[4]), nullptr)); }
  // seq SEED [cycles] [scope]: a sequence drawn, and its cycles as notes. tune SEED SECONDS FILE [scope] [recipe]: heard.
  // survey N: N of them for every scope measured, for what is odd.
  if (what == "seq" && argc > 2) { VaultState g; vaultBlank(g, K, uint32_t(std::atoi(argv[2]))); if (argc > 4) { g.seq.want = uint8_t(std::atoi(argv[4]) + 1); vaultSeqRoll(g, VaAll, uint32_t(std::atoi(argv[2]))); } const auto &q = g.seq; std::printf("%s / %s / %s\n", vaultSeqScopeName(q.scope), vaultSeqTitle(q).c_str(), vaultRecipeName(g.patch).c_str()); for (int side = 0; side < 3; ++side) { int f[16]; const int n = vaultSeqFields(side, false, f); for (int k = 2; k < n; ++k) std::printf("%s %s%s", vaultSeqFieldName(f[k]), vaultSeqFieldText(g, f[k]).c_str(), k < n - 1 ? ", " : "\n"); }
    static VaultSeqPart p; for (int c = 0; c < (argc > 3 ? std::atoi(argv[3]) : 4); ++c) { vaultSeqPart(q, q.scale, q.root, c, p); std::printf("%2d:", c); for (int k = 0; k < p.notes; ++k) std::printf(" %g%s%s", double(p.note[size_t(k)].at), k + 1 < p.notes && p.note[size_t(k + 1)].at == p.note[size_t(k)].at ? "+" : ":", noteName(p.note[size_t(k)].note).c_str()); std::puts(""); } return 0; }
  if (what == "tune" && argc > 4) { VaultState g; vaultBlank(g, K, uint32_t(std::atoi(argv[2]))); if (argc > 6) vaultRecall(g.patch, K, std::atoi(argv[6])); if (argc > 5) { g.seq.want = uint8_t(std::atoi(argv[5]) + 1); vaultSeqRoll(g, VaAll, uint32_t(std::atoi(argv[2]))); } double cpu = 0; const auto x = phrase(g, std::atof(argv[3]), &cpu); double peak = 0, sum = 0; for (float v : x) { peak = std::max(peak, double(std::fabs(v))); sum += v * v; } std::printf("%-12s %-34s %-20s peak %.2f rms %.3f cpu %.4f\n", vaultSeqScopeName(g.seq.scope), vaultSeqTitle(g.seq).c_str(), vaultRecipeName(g.patch).c_str(), peak, std::sqrt(sum / double(x.size())), cpu); return !wav(argv[4], x); }
  if (what == "survey") {
    const int each = argc > 2 ? std::atoi(argv[2]) : 200; static VaultSeqPart p, h; double most = 0;
    for (int sc = 0; sc < VaultSeqScopes; ++sc) { std::set<std::string> looks; double notes = 0, range = 0, same = 0, rep = 0, step = 0, leap = 0, poly = 0, third = 0, n = 0, pairs = 0, cyc = 0; int lowest = 127, highest = 0;
      for (int s = 0; s < each; ++s) { VaultSeq q; q.want = uint8_t(sc + 1); vaultSeqKeyDraw(q, uint32_t(s + 1)); vaultSeqDraw(q, K, -1, VaAll, uint32_t(s * 7919 + 13)); vaultSeqPart(q, q.scale, q.root, 0, h); std::string look;
        for (int c = 0; c < 16; ++c) { const auto t = std::chrono::steady_clock::now(); vaultSeqPart(q, q.scale, q.root, c, p); most = std::max(most, std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count()); notes += p.notes / (p.length / vaultSeqStepsPerBeat(q.clock) / 4); ++cyc; int lo = 127, hi = 0, last = -1; bool eq = p.notes == h.notes; for (int k = 0; k < p.notes; ++k) { const auto &a = p.note[size_t(k)]; lo = std::min<int>(lo, a.note); hi = std::max<int>(hi, a.note); if (eq) eq = a.note == h.note[size_t(k)].note && a.at == h.note[size_t(k)].at; if (c == 0) look += std::to_string(int(a.at)) + "," + std::to_string(int(a.note) - int(p.note[0].note)) + ";"; if (last >= 0) { const int d = std::abs(a.note - last); rep += d == 0; step += d > 0 && d < 3; third += d > 2 && d < 5; leap += d > 7; ++pairs; } last = a.note; int sound = 0; for (int j = 0; j <= k; ++j) sound += p.note[size_t(j)].at + p.note[size_t(j)].length > a.at + 1e-4f; poly = std::max(poly, double(sound)); } same += eq; range += hi - lo; lowest = std::min(lowest, lo); highest = std::max(highest, hi); ++n; }
        looks.insert(look); }
      std::printf("%-10s different %3d of %d  notes a bar %5.1f  range %4.1f  same as home %3.0f%%  repeat %2.0f step %2.0f third %2.0f leap %2.0f  voices up to %g  %d to %d\n", vaultSeqScopeName(sc), int(looks.size()), each, notes / cyc, range / n, same / cyc * 100, rep / pairs * 100, step / pairs * 100, third / pairs * 100, leap / pairs * 100, poly, lowest, highest); }
    std::printf("a cycle at most %.0f us\n", most * 1e6); return 0;
  }
  if (what == "patch" && argc > 5) {
    VaultPatch p; vaultRecall(p, K, 0); for (int k = 0; k < m.params; ++k) p.v[size_t(k)] = m.param[k].def; std::istringstream in(argv[2]); std::string id; float v; while (in >> id >> v) { const int k = vaultParamOf(K, id); if (k < 0) { std::printf("no %s\n", id.c_str()); return 1; } p.v[size_t(k)] = m.param[k].steps ? vaultAt(m.param[k], int(v)) : v; }
    std::vector<VaultPlayed> n; std::istringstream q(argv[3]); std::string one; while (std::getline(q, one, ';')) { std::istringstream l(one); VaultPlayed a{0, 1, 60, 1, 0}; l >> a.note >> a.at >> a.length >> a.velocity >> a.press; n.push_back(a); } double cpu = 0; const bool ok = wav(argv[5], vaultRenderOffline(p, n, std::atof(argv[4]), &cpu)); std::printf("cpu %.5f\n", cpu); return !ok;
  }
  if (what == "cost") { VaultPatch p; vaultRecall(p, K, 12); std::vector<VaultPlayed> n; for (int k = 0; k < 8; ++k) n.push_back({0, 10, 40 + k * 5, 1}); double cpu = 0; vaultRenderOffline(p, n, 10, &cpu); std::printf("eight notes, all held: %.4f of one core\n", cpu); return 0; }
  if (what == "chart") { for (int k = 0; k < m.params; ++k) std::printf("| %s | %s | %d | 16, %d | %d |\n", m.section[m.param[k].section].name, m.param[k].name, m.param[k].cc, k, m.param[k].steps); return 0; }
  if (what == "cc" && argc > 2) {   // an .oxiindef: what the OXI App takes for its lanes' names
    FILE *f = std::fopen(argv[2], "w"); if (!f) return 1; std::string more = m.name; for (char &x : more) x = char(std::tolower(static_cast<unsigned char>(x))); std::set<std::string> had; std::fprintf(f, "{\n  \"id\": \"amalthea-vault-%s\",\n  \"name\": \"VAULT %s\",\n  \"abbr\": \"%s\",\n  \"manufacturer\": \"Amalthea Studio\",\n  \"script\": null,\n  \"parameters\": [\n", K >= VmMore ? more.c_str() : K == VmSynclavier ? "synclavier" : K == VmBiofield ? "biofield" : K ? "arp2600" : "cs80", m.name, K >= VmMore ? std::string(m.name).substr(0, 4).c_str() : K == VmSynclavier ? "SYNC" : K == VmBiofield ? "BIOF" : K ? "2600" : "CS80"); bool first = true;
    for (int k = 0; k < m.params; ++k) { const auto &q = m.param[k]; if (q.cc < 0) continue; std::string a; for (const char *c = q.id; *c && a.size() < 4; ++c) if (*c != '.') a += char(std::toupper(*c)); for (int t = 1; had.count(a); ++t) a = a.substr(0, 3) + std::string(1, t < 10 ? char('0' + t) : char('A' + t - 10)); had.insert(a); const int def = std::clamp(int(std::lround(q.def * 127)), 0, 127); std::fprintf(f, "%s    {\"type\": \"cc\", \"name\": \"%s\", \"abbr\": \"%s\", \"minimum\": 0, \"maximum\": 127, \"default_value\": %d, \"nr1\": %d, \"nr2\": 0, \"value_labels\": []}", first ? "" : ",\n", q.name, a.c_str(), def, q.cc); first = false; }
    std::fprintf(f, "\n  ]\n}\n"); return std::fclose(f);
  }
  if (what == "screens" && argc > 2) {
    Editor e; e.splash = false; e.page = Page::Appliances; e.openVault(); Canvas c(1024, 768); AudioStats st; int shot = 0; auto snap = [&](const char *name) { for (int k = 0; k < 40; ++k) drawUI(c, e, st); char n[16]; std::snprintf(n, sizeof n, "/%02d-", shot++); const std::string path = std::string(argv[2]) + n + name + ".ppm"; FILE *f = std::fopen(path.c_str(), "wb"); if (!f) return; std::fprintf(f, "P6\n1024 768\n255\n"); for (uint32_t q : c.pixels) { const uint8_t w[3] = {uint8_t(q >> 16), uint8_t(q >> 8), uint8_t(q)}; std::fwrite(w, 1, 3, f); } std::fclose(f); };
    snap("shelf"); for (int k = 0; k < K; ++k) e.action(Action::Right); if (K) snap("shelf"); e.action(Action::Enter); snap("taken"); e.notice.clear(); auto &g = *e.vault; if (argc > 3) vaultRecall(g.patch, K, std::atoi(argv[3])); g.midi.channel = 0;
    VaultAudio a; a.activate(true); a.submit(g, -1, 0); a.transport(true); std::vector<float> b(512); for (int k = 0; k < 500; ++k) a.render(b.data(), 256); a.report(g); g.playing = true; vaultStickDraw(g, 5); vaultStickTo(g.patch, .45f);
    snap("panel"); for (int at : K >= VmMore ? std::vector<int>{m.start, m.params / 8, m.params / 4, m.params / 2, m.params * 3 / 4, m.params - 1} : K == VmSynclavier ? std::vector<int>{SpVAttack, SpRatio, SpVibWave, SpSeries, SpHarmonic + 4, synPart(1, SpHPeak), synPart(2, SpTune), ScVelHarmonic, ScVolume} : K == VmBiofield ? std::vector<int>{0, 4, 7, 13, 40, 44, 46, 53, 60, 70, 86, 96, 102, 118, 121, 141, 190, 206, 211, 214, 222} : K ? std::vector<int>{0, 8, 13, 25, 40, 46, 61, 72, 80, 92, 100, 108, 117, 123} : std::vector<int>{0, 10, 30, 38, 60, 64, 70, 78, 85, 92}) { g.at = at; snap("panel"); } if (K == VmArp2600) { g.at = vaultParamOf(K, "v3.fm.in"); e.action(Action::Enter); e.action(Action::Left); e.action(Action::Left); snap("cable"); e.action(Action::Enter); snap("plugged"); e.action(Action::Enter); e.action(Action::Enter); snap("pulled"); } e.vaultStickBig = true; snap("stick"); e.vaultStickBig = false; e.action(Action::Up); snap("moved"); e.action(Action::ColumnSettings); snap("learn"); e.action(Action::ColumnSettings); e.shift = true; e.action(Action::RandomizeColumn); e.shift = false; snap("recipe"); e.notice.clear(); e.shift = true; e.action(Action::Master); e.shift = false; for (int k = 0; k < 3; ++k) e.action(Action::Down); snap("browse"); for (int k = 0; k < 6; ++k) e.action(Action::Right); snap("browse"); e.action(Action::Back);
    e.action(Action::Patterns); for (int k = 0; k < 5; ++k) { e.action(Action::SavePattern); e.action(Action::Right); vaultDraw(g.patch, K, k * 20, 3); } e.notice.clear(); snap("snapshots"); e.action(Action::Mixer); snap("setup"); for (const char *n : {"seq", "midi", "cc", "fx", "spkr"}) { e.action(Action::NextTrack); if (n[0] == 's' && n[1] == 'e') { g.seqField = 1; snap("pitch"); g.seqField = 3; g.seqSide = 1; snap("rhythm"); g.seqSide = 2; g.seq.targets = 5; snap("few"); g.seq.targets = 24; snap("many"); g.seq.targets = 200; vaultSeqCheck(g.seq, K); snap("all"); g.seqSide = 0; } if (n[0] == 'c') g.ccField = 48; snap(n); } e.action(Action::Session); snap("sessions");
    Editor h; h.splash = false; h.page = Page::Appliances; h.applianceItem = 12; h.appliancesShown = ~0u; for (int k = 0; k < 60; ++k) drawUI(c, h, st); std::swap(e, h); snap("home"); e.openParliament(); e.action(Action::Enter); for (int k = 0; k < 7; ++k) e.action(Action::Right); snap("chooser"); return 0;
  }
  std::puts("vault_render check | wav recipe seed seconds file | patch values notes seconds file | cost | chart | cc file | screens dir [recipe]"); return 2;
}
