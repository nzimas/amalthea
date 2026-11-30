// STUDIO mastering, mix and export (phases 4 and 5).
#include "core.hpp"
#include "studio.hpp"
#include "studio_master.hpp"
#include "studio_recorder.hpp"
#include "ui.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <functional>
#include <random>
#include <unistd.h>
#include <vector>
using namespace amalthea;
namespace fs = std::filesystem;
static void check(bool b, const char *m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m); exit(1); } }
static void near(double v, double want, double tol, const char *m) { if (std::abs(v - want) > tol) { fprintf(stderr, "FAIL: %s (got %.3f, want %.3f +- %.3f)\n", m, v, want, tol); exit(1); } }
static std::string dir;
static std::string take(const char *name, double seconds, const std::function<void(uint64_t, float &, float &)> &gen) {
  auto path = dir + "/" + name + ".wav"; StudioWavWriter w; std::string err; check(w.open(path, 32, err), "write a take");
  uint64_t n = uint64_t(seconds * 44100); std::vector<float> buf;
  for (uint64_t i = 0; i < n; i++) { float l, r; gen(i, l, r); buf.push_back(l); buf.push_back(r); if (buf.size() >= 8192) { w.write(buf.data(), buf.size() / 2); buf.clear(); } }
  w.write(buf.data(), buf.size() / 2); w.close(); return path;
}
static std::vector<float> readAll(const std::string &path, StudioWavInfo *info = nullptr) {
  StudioWavReader r; std::string err; check(r.open(path, err), err.c_str());
  if (info) *info = r.layout();
  std::vector<float> v(r.frames() * 2); r.read(v.data(), r.frames()); return v;
}
// A musical-ish signal: a bass line, a hat pattern and a pad, with some dynamics.
static void music(uint64_t i, float &l, float &r, float level, std::mt19937 &rng) {
  std::uniform_real_distribution<float> u(-1, 1);
  double t = double(i) / 44100, beat = std::fmod(t * 2, 1.0);
  float bass = float(0.5 * std::sin(2 * M_PI * 55 * t) * std::exp(-beat * 3));
  float hat = beat > 0.5 && beat < 0.53 ? 0.3f * u(rng) : 0.f;
  float pad = float(0.15 * std::sin(2 * M_PI * 440 * t) + 0.1 * std::sin(2 * M_PI * 660 * t + 0.3));
  float swell = float(0.6 + 0.4 * std::sin(2 * M_PI * t / 8));
  l = level * swell * (bass + hat + pad + 0.05f * u(rng)); r = level * swell * (bass + hat * 0.6f + pad * 0.9f + 0.05f * u(rng));
}
int main() {
  dir = (fs::temp_directory_path() / ("amalthea-master-test-" + std::to_string(getpid()))).string();
  fs::remove_all(dir); fs::create_directories(dir);
  std::string err;
  // ---- WAV writer / reader: 24 and 16-bit within their dither, float exact.
  {
    std::vector<float> s(44100 * 2); for (size_t i = 0; i < s.size(); i++) s[i] = float(0.5 * std::sin(i * 0.01));
    for (int bits : {32, 24, 16}) {
      auto path = dir + "/rt" + std::to_string(bits) + ".wav"; StudioWavWriter w; check(w.open(path, bits, err), "open"); w.write(s.data(), 44100); check(w.close(), "close");
      StudioWavInfo info; auto back = readAll(path, &info);
      check(info.bits == bits && info.channels == 2 && info.frames == 44100, "layout");
      double worst = 0; for (size_t i = 0; i < s.size(); i++) worst = std::max(worst, double(std::abs(back[i] - s[i])));
      double lsb = bits == 32 ? 0 : bits == 24 ? 1.0 / 8388608 : 1.0 / 32768;
      check(bits == 32 ? worst == 0 : worst <= lsb * (bits == 16 ? 12 : 2.01), "round trip within dither (16-bit: shaped)");
    }
  }
  // ---- A quiet take masters onto its target, under the ceiling, the same length.
  std::mt19937 rng(11);
  auto quiet = take("quiet", 70, [&](uint64_t i, float &l, float &r) { music(i, l, r, 0.08f, rng); });
  StudioProfile pr; check(analyseTake(quiet, pr, nullptr, nullptr, err), err.c_str());
  {
    MasterPlan plan; proposeMaster(pr, plan);
    check(plan.on[StageSubsonic] && plan.on[StageLimiter], "subsonic and limiter are always proposed");
    for (int s = 0; s < MasterStages; s++) check(!plan.why[size_t(s)].empty(), "every stage says why");
    for (auto &b : plan.eq) check(b.gain >= -3 && b.gain <= 3 && (b.freq >= 60 || b.gain <= 1.5f), "EQ moves stay capped");
    MasterReport rep; std::atomic<float> progress{0};
    check(renderMaster(quiet, dir + "/m1.wav", dir + "/work.tmp", plan, rep, &progress, nullptr, err), err.c_str());
    check(progress.load() == 1 && !fs::exists(dir + "/work.tmp"), "progress completes; the work file is gone");
    StudioProfile after; check(analyseTake(dir + "/m1.wav", after, nullptr, nullptr, err), err.c_str());
    StudioWavInfo info; readAll(dir + "/m1.wav", &info);
    check(info.bits == 24 && info.frames == uint64_t(70 * 44100), "24-bit, sample-exact length");
    check(after.truePeak <= masterCeiling(plan) + 0.01f, "never above the ceiling");
    double want = std::min(masterTarget(plan), masterCeiling(plan) - plan.plrFloor);
    if (rep.boundBy != "LIMITER") near(after.integrated, want, 0.5, "lands on the target (or the PLR floor)");
    check(after.plr >= plan.plrFloor - 0.6f || rep.boundBy == "LIMITER", "keeps the PLR floor");
    near(rep.integrated, after.integrated, 0.2, "the report matches an independent measurement");
    check(masterText(plan, rep).find("STUDIO MASTER 1") == 0, "master-N.txt");
    check(masterText(plan, rep).find("signature=" + masterSignature(plan)) != std::string::npos, "master-N.txt records the settings");
    { MasterPlan q = plan; q.target = 1; check(masterSignature(q) != masterSignature(plan), "a new target makes the master stale"); }
    for (int t = 0; t < 3; t++) { MasterPlan q = plan; q.target = t; check(masterReach(plan, t) <= masterTarget(q) + 1e-4f && masterReach(plan, t) <= masterCeiling(q) - plan.plrFloor + 1e-4f, "each tile shows what the floor allows"); }
    check(masterReach(plan, 1) < masterReach(plan, 2), "STREAM is quieter than LOUD");
    // STREAMING
    plan.target = 1; MasterReport r2; check(renderMaster(quiet, dir + "/m2.wav", dir + "/work.tmp", plan, r2, nullptr, nullptr, err), err.c_str());
    StudioProfile a2; analyseTake(dir + "/m2.wav", a2, nullptr, nullptr, err);
    near(a2.integrated, std::min(-14.f, masterCeiling(plan) - plan.plrFloor), 0.5, "STREAMING lands on -14 LUFS");
  }
  // ---- A take already too loud and over-peaking comes down, never up.
  {
    // Driven into saturation and past full scale: a loudness-war take (about -6 LUFS, peaks over 0 dBTP).
    auto loud = take("loud", 20, [&](uint64_t i, float &l, float &r) { music(i, l, r, 1.f, rng); l = 1.2f * std::tanh(5 * l); r = 1.2f * std::tanh(5 * r); });
    StudioProfile p; check(analyseTake(loud, p, nullptr, nullptr, err), err.c_str());
    MasterPlan plan; proposeMaster(p, plan); MasterReport rep;
    check(renderMaster(loud, dir + "/m3.wav", dir + "/work.tmp", plan, rep, nullptr, nullptr, err), err.c_str());
    StudioProfile a; analyseTake(dir + "/m3.wav", a, nullptr, nullptr, err);
    fprintf(stderr, "loud: in %.2f LUFS %.2f dBTP -> out %.2f LUFS %.2f dBTP, target %.2f, ceiling %.2f, floor %.2f, bound %s gain %.2f lim %.2f/%.2f\n", p.integrated, p.truePeak, a.integrated, a.truePeak, masterTarget(plan), masterCeiling(plan), plan.plrFloor, rep.boundBy.c_str(), rep.gain, rep.limiterPeak, rep.limiterAverage);
    check(p.integrated > -8 && a.integrated < p.integrated - 2 && a.integrated <= masterTarget(plan) + 0.5f, "the loudness war is left");
    check(a.truePeak <= masterCeiling(plan) + 0.01f, "and the peaks are back under the ceiling");
  }
  // ---- Timing: clicks stay on the same samples (latency compensation is exact).
  {
    auto clicks = take("clicks", 6, [](uint64_t i, float &l, float &r) { l = r = i % 11025 == 5000 ? 0.25f : 0.f; });
    MasterPlan plan; plan.on.fill(false); plan.amount.fill(1); plan.on[StageSubsonic] = true; plan.on[StageLimiter] = true; plan.target = 1; plan.plrFloor = 1;
    MasterReport rep; check(renderMaster(clicks, dir + "/m4.wav", dir + "/work.tmp", plan, rep, nullptr, nullptr, err), err.c_str());
    auto out = readAll(dir + "/m4.wav");
    for (int k = 0; k < 20; k++) {
      size_t at = size_t(k) * 11025 + 5000, best = at; float peak = 0;
      for (size_t i = at - 50; i < at + 50 && i * 2 < out.size(); i++) if (std::abs(out[i * 2]) > peak) { peak = std::abs(out[i * 2]); best = i; }
      if (at + 50 < out.size() / 2) check(best == at, "each click stays on its sample");
    }
  }
  // ---- Evidence -> stages.
  {
    std::normal_distribution<float> g(0, 0.1f);
    auto wide = take("wide", 15, [&](uint64_t, float &l, float &r) { l = g(rng); r = g(rng); });
    StudioProfile p; analyseTake(wide, p, nullptr, nullptr, err); MasterPlan plan; proposeMaster(p, plan);
    check(plan.on[StageMonoBass] && plan.monoBelow >= 120, "uncorrelated bass: mono low end");
    auto narrow = take("narrow", 15, [&](uint64_t i, float &l, float &r) { music(i, l, r, 0.2f, rng); r = l; });
    analyseTake(narrow, p, nullptr, nullptr, err); proposeMaster(p, plan);
    check(plan.on[StageWidth] && !plan.on[StageMonoBass], "mono: width, never mono low end");
    std::atomic<bool> stop{true}; MasterReport rep;
    check(!renderMaster(narrow, dir + "/m5.wav", dir + "/work.tmp", plan, rep, nullptr, &stop, err) && err == "CANCELLED" && !fs::exists(dir + "/work.tmp"), "cancel cleans up");
  }
  // ---- Controls.
  {
    Editor e; e.page = Page::StudioTakes; e.studio = std::make_shared<StudioState>(); auto &s = *e.studio; s.takes.resize(1);
    e.action(Action::Enter); check(e.page == Page::StudioProfile, "Enter: the take's PROFILE");
    e.action(Action::NextTrack); check(e.page == Page::StudioMaster && s.request == StudioState::Plan, "F2: MASTER (asks for the plan)");
    e.action(Action::NextTrack); check(e.page == Page::StudioMix && s.request == StudioState::Stems, "F2: MIX");
    e.action(Action::NextTrack); check(e.page == Page::StudioExport, "F2: EXPORT");
    e.action(Action::NextTrack); check(e.page == Page::StudioProfile, "and round");
    e.action(Action::PrevTrack); check(e.page == Page::StudioExport, "F1 goes back");
    // MASTER: TARGET tiles, CHARACTER, the stage chips, SOURCE (with a remix), MASTER
    e.page = Page::StudioMaster; s.planReady = true; proposeMaster(pr, s.plan); s.request = 0; s.masterField = 0;
    e.action(Action::Right); check(s.plan.target == 1, "TARGET: STREAM");
    e.action(Action::Right); e.action(Action::Right); check(s.plan.target == 2, "LOUD, and it stops there");
    e.action(Action::Down); e.action(Action::Left); check(s.plan.character == -0.5f, "CHARACTER: warmer");
    e.action(Action::Down); check(s.masterField == 2, "the stage chips");
    e.action(Action::Right); e.action(Action::Right); check(s.masterChip == StageEq, "chip: EQ");
    bool was = s.plan.on[StageEq]; e.action(Action::Enter); check(s.plan.on[StageEq] != was, "Enter switches a stage");
    s.masterChip = StageLimiter; e.action(Action::Enter); check(s.plan.on[StageLimiter], "the limiter stays on");
    e.action(Action::Down); check(s.masterField == 4, "no remix: straight to MASTER");
    e.action(Action::Enter); check(s.request == StudioState::RenderMaster, "MASTER renders");
    s.latestRemix = "remix-1.wav"; s.masterField = 2; e.action(Action::Down); check(s.masterField == 3, "with a remix: SOURCE");
    e.action(Action::Right); check(s.plan.source == 1, "SOURCE: REMIX");
    s.request = 0; e.action(Action::Play); check(s.request == StudioState::PlayMaster, "Play: the master");
    e.action(Action::Master); check(s.request == StudioState::SwitchAB, "Y: A/B");
    // MIX
    e.page = Page::StudioMix; s.stemMix = {{"stem-01-track-01.wav", "TRACK 01"}, {"stem-04-track-04.wav", "TRACK 04"}};
    e.action(Action::Right); check(s.stem == 1, "strips");
    e.action(Action::Enter); check(s.mixEdit && s.stemMix[1].volOn, "Enter edits; the override is on");
    e.action(Action::Up); check(std::abs(s.stemMix[1].vol - 0.5f) < 1e-6f, "up: +0.5 dB");
    e.action(Action::Enter); e.action(Action::Down); e.action(Action::Enter); e.action(Action::Down);
    check(s.stemMix[1].panOn && s.stemMix[1].pan < 0, "pan left");
    e.action(Action::Enter); e.action(Action::Master); check(!s.stemMix[1].panOn, "Y: as recorded");
    e.action(Action::ShiftDown); e.action(Action::Enter); e.action(Action::ShiftUp); check(s.request == StudioState::RenderRemix, "Shift + Enter: render the remix");
    // EXPORT
    e.page = Page::StudioExport; s.request = 0;
    e.action(Action::Right); check(s.exportWhat == 1, "WHAT: the mix");
    e.action(Action::Down); e.action(Action::Enter); check(s.exportBits == 16, "FORMAT: 16-bit");
    e.action(Action::Down); e.action(Action::Enter); check(s.request == StudioState::Export, "EXPORT");
    // USB DIRECT
    Editor d; d.page = Page::StudioTakes; d.action(Action::ShiftDown); d.action(Action::ColumnSettings); d.action(Action::ShiftUp);
    check(d.recordRequests == 1 && d.recordSource() == 3, "Shift + A in STUDIO arms USB DIRECT");
  }
  // ---- Screens.
  {
    for (int view = 0; view < 6; view++) {
      Editor e; e.studio = std::make_shared<StudioState>(); auto &s = *e.studio; s.cardReady = true; s.storage = "SD CARD 57.6 GB FREE";
      StudioTake t; t.name = "TAKE-003"; t.source = "TRACKER"; s.takes.push_back(t);
      s.profile = pr; s.profileReady = true; s.planReady = true; proposeMaster(pr, s.plan); s.masterStatus = "MASTER-1: -11.2 LUFS, -1.6 DBTP, PLR 9.6, SET BY TARGET";
      s.stemMix = {{"a", "TRACK 01", true, false, 2.5f, 0}, {"b", "TRACK 02", false, true, 0, -0.4f}, {"c", "TRACK 05"}, {"d", "TRACK 09"}};
      e.page = view == 0 ? Page::StudioMaster : view == 1 ? Page::StudioMix : view == 2 ? Page::StudioExport : view == 3 ? Page::StudioMaster : view == 4 ? Page::StudioProfile : Page::StudioTakes;
      if (view == 3) { s.busy = true; s.busyLabel = "MASTERING"; s.busyProgress = .6f; s.masterField = 5; }
      if (view == 5) { s.direct = true; s.directStatus = "BIGORNA / 6 CHANNELS"; }
      if (view == 1) { s.mixEdit = true; s.stem = 1; s.mixRow = 1; }
      Canvas c(1024, 768); drawUI(c, e, AudioStats{});
      if (const char *d = getenv("STUDIO_SCREENSHOTS")) writePPM(c, std::string(d) + "/work-" + std::to_string(view) + ".ppm");
      Canvas small(640, 480); drawUI(small, e, AudioStats{});
    }
  }
  fs::remove_all(dir);
  printf("studio master tests passed\n");
  return 0;
}
