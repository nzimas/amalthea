// STUDIO phase 1: the recorder, its files, the session bank and the controls (docs/STUDIO.md).
#include "core.hpp"
#include "studio.hpp"
#include "studio_recorder.hpp"
#include "ui.hpp"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <thread>
#include <unistd.h>
#include <vector>
using namespace amalthea;
namespace fs = std::filesystem;
static void check(bool b, const char *m) { if (!b) { fprintf(stderr, "FAIL: %s\n", m); exit(1); } }
static bool waitTake(StudioRecorder &r, StudioTakeResult &t) {
  for (int i = 0; i < 500; i++) { if (r.poll(t)) return true; std::this_thread::sleep_for(std::chrono::milliseconds(10)); }
  return false;
}
static std::vector<float> readFloats(const std::string &path, StudioWavInfo &info) {
  std::string err; check(studioReadWavInfo(path, info, err), "a take reads back as a WAV");
  std::vector<float> v(info.frames * 2);
  FILE *f = fopen(path.c_str(), "rb"); fseek(f, long(info.dataOffset), SEEK_SET);
  check(fread(v.data(), 4, v.size(), f) == v.size(), "the whole take reads back"); fclose(f);
  return v;
}
constexpr int Block = 32;
// A deterministic signal per stream, distinct for the mix and every stem.
static float signal(int stream, uint64_t frame, int channel) { return 0.4f * std::sin(0.01f * float(frame) * float(stream + 1) + float(channel)); }
struct Feeder {
  StudioRecorder &r; uint64_t at = 0;
  float mix[Block * 2], stem[StudioStemSlots][Block * 2];
  std::vector<float> fedMix, fedStem4;   // exactly what was fed, per frame (L R)
  void run(int blocks, bool running, bool loud, std::initializer_list<int> stems) {
    for (int b = 0; b < blocks; b++) {
      for (int i = 0; i < Block; i++) for (int c = 0; c < 2; c++) {
        mix[i * 2 + c] = loud ? signal(0, at + i, c) : 0.f;
        for (int s = 0; s < StudioStemSlots; s++) stem[s][i * 2 + c] = loud ? signal(s + 1, at + i, c) : 0.f;
      }
      fedMix.insert(fedMix.end(), mix, mix + Block * 2); fedStem4.insert(fedStem4.end(), stem[3], stem[3] + Block * 2);
      const float *p[StudioStemSlots]{};
      for (int s : stems) p[s] = stem[s];
      r.block(mix, Block, p, running);
      at += Block;
    }
  }
};
int main() {
  auto root = fs::temp_directory_path() / ("amalthea-studio-test-" + std::to_string(getpid()));
  fs::remove_all(root); fs::create_directories(root);
  auto card = (root / "card").string(), bank = (root / "bank").string();
  std::string err;

  // ---- A card from before: AMALTHEA/STUDIO/INBOX becomes AMALTHEA/RECORDER/RECORDINGS, takes kept.
  {
    auto old = root / "old-card"; fs::create_directories(old / "AMALTHEA" / "STUDIO" / "INBOX" / "TAKE-001");
    studioRenameLegacyFolders(old.string());
    check(fs::is_directory(fs::path(studioSessionFolder(old.string(), -1)) / "TAKE-001") && !fs::exists(old / "AMALTHEA" / "STUDIO"), "STUDIO/INBOX renamed RECORDER/RECORDINGS");
  }

  // ---- A take: armed and stopped, Play starts it, Stop ends it after the tail.
  {
    StudioRecorder r; Feeder f{r};
    auto inbox = studioSessionFolder(card, -1);
    check(r.arm(inbox, StudioSource::Tracker, true, 30, err), "arms into the INBOX");
    f.run(20, false, true, {0, 3});
    check(r.state() == RecordArmed && !r.busy(), "armed and stopped: nothing is recorded");
    uint64_t startAt = f.at;
    f.run(100, true, true, {0, 3});
    check(r.state() == RecordRunning, "Play starts the take");
    f.run(10, false, true, {0, 3});
    check(r.state() == RecordTail, "Stop: the tail keeps recording while it sounds");
    f.run(int(StudioRate / Block) + 2, false, false, {0, 3});
    check(r.state() == RecordArmed, "a second of silence ends the take; the recorder stays armed");
    StudioTakeResult t; check(waitTake(r, t), "the writer finishes the take");
    check(!t.failed && t.name == "TAKE-001" && t.stems == 2 && t.droppedFrames == 0, "TAKE-001 with two stems, no dropouts");
    uint64_t silentBlocks = (uint64_t(StudioRate) + Block - 1) / Block;
    check(t.frames == uint64_t(110 + silentBlocks) * Block, "the take runs from the transport start to the end of the tail");
    StudioWavInfo info; auto mix = readFloats((fs::path(t.folder) / "mix.wav").string(), info);
    check(info.format == 3 && info.bits == 32 && info.channels == 2 && info.rate == StudioRate && info.frames == t.frames, "32-bit float stereo at 44.1 kHz");
    bool same = true;
    for (uint64_t i = 0; i < 110 * Block && same; i++) for (int c = 0; c < 2; c++) same &= mix[i * 2 + c] == f.fedMix[(startAt + i) * 2 + c];
    check(same, "the mix is recorded raw, sample for sample, from the transport start");
    auto stem = readFloats((fs::path(t.folder) / "stem-04-track-04.wav").string(), info);
    same = info.frames == t.frames;
    for (uint64_t i = 0; i < 110 * Block && same; i++) same &= stem[i * 2] == f.fedStem4[(startAt + i) * 2];
    check(same, "each stem is its own track, aligned with the mix");
    check(fs::exists(fs::path(t.folder) / "stem-01-track-01.wav") && !fs::exists(fs::path(t.folder) / "stem-02-track-02.wav"), "only the tracks holding notes get stems");
    auto takes = scanStudioTakes(inbox);
    check(takes.size() == 1 && takes[0].name == "TAKE-001" && takes[0].source == "TRACKER" && takes[0].frames == t.frames && takes[0].stems == 2 && !takes[0].damaged, "take.txt describes the take");

    // Play again while armed: a second take.
    f.run(50, true, true, {0, 3});
    f.run(5, false, false, {0, 3});
    // A new transport start during the tail ends the take and starts the next one.
    f.run(10, true, true, {0, 3});
    check(waitTake(r, t) && t.name == "TAKE-002" && t.frames == 55 * Block, "a new Play during the tail ends the take");
    // Shift + A during a take: it ends at once, and the file is kept.
    f.run(10, true, true, {0, 3});
    r.disarm();
    f.run(1, true, true, {0, 3});
    check(r.state() == RecordOff, "disarmed");
    check(waitTake(r, t) && t.name == "TAKE-003" && t.frames == 20 * Block && !t.failed, "disarming ends the take and keeps it");
    check(scanStudioTakes(inbox).size() == 3, "three takes in the INBOX");
  }

  // ---- Arming while the transport runs starts at once; stems off records the mix only; the tail limit.
  {
    StudioRecorder r; Feeder f{r};
    auto folder = (root / "other").string();
    check(r.arm(folder, StudioSource::FxRack, false, 1, err), "arms");
    f.run(1, true, true, {0, 1, 2});
    check(r.state() == RecordRunning, "already playing: the take starts at once");
    f.run(10, false, true, {0, 1, 2});   // a loud tail that never decays
    f.run(int(StudioRate / Block) + 4, false, true, {0, 1, 2});
    check(r.state() == RecordArmed, "the tail limit ends a tail that never falls silent");
    StudioTakeResult t; check(waitTake(r, t) && t.stems == 0, "stems off: the mix only");
    check(t.frames <= uint64_t(11 + StudioRate / Block + 1) * Block && t.frames >= uint64_t(StudioRate), "the tail stops at its limit");
    check(fs::directory_iterator(t.folder) != fs::directory_iterator() && !fs::exists(fs::path(t.folder) / "stem-01-channel-1.wav"), "no stem files");
    float big[(StudioRecorder::MaxBlock + 1) * 2]{};
    r.block(big, StudioRecorder::MaxBlock + 1, nullptr, true);   // ignored, never overruns
  }

  // ---- The player streams a take back exactly.
  {
    auto takes = scanStudioTakes(studioSessionFolder(card, -1));
    auto path = (fs::path(studioSessionFolder(card, -1)) / takes[0].name / "mix.wav").string();
    StudioWavInfo info; auto expected = readFloats(path, info);
    StudioPlayer p; check(p.start(path, err), "the player opens a take");
    std::vector<float> got; float buf[256 * 2];
    for (int i = 0; i < 4000 && p.active(); i++) {
      int n = p.render(buf, 256);
      got.insert(got.end(), buf, buf + n * 2);
      if (got.size() < expected.size()) std::this_thread::sleep_for(std::chrono::microseconds(200));
    }
    check(!p.active(), "the player stops at the end of the take");
    got.resize(expected.size());
    check(got == expected, "audition plays the recorded mix back exactly");
    check(!p.start((root / "missing.wav").string(), err), "a missing take does not play");
  }

  // ---- Sessions: saving the INBOX moves its takes; another session's slot is refused.
  {
    StudioState s; s.stems = true;
    check(scanStudioSessions(bank)[4] == 0, "empty bank");
    check(saveStudioSession(s, bank, card, 4, err), "save the INBOX as session 5");
    check(s.activeSession == 4 && !fs::exists(studioSessionFolder(card, -1)) && scanStudioTakes(studioSessionFolder(card, 4)).size() == 3, "the INBOX takes move into SESSION-05");
    check(scanStudioSessions(bank)[4] == 1, "session 5 is saved");
    StudioState other; other.activeSession = -1;
    check(!saveStudioSession(other, bank, card, 4, err) && err == "SLOT HOLDS ANOTHER SESSION", "another session's slot is refused");
    s.stems = false; check(saveStudioSession(s, bank, card, 4, err), "the loaded session saves over itself");
    StudioState loaded; check(loadStudioSession(loaded, bank, 4, err) && loaded.activeSession == 4 && !loaded.stems, "load restores the settings");
    check(!loadStudioSession(loaded, bank, 9, err), "an empty slot does not load");
    { std::ofstream bad(studioSessionPath(bank, 9)); bad << "nonsense"; }
    check(scanStudioSessions(bank)[9] == 2 && !loadStudioSession(loaded, bank, 9, err), "a damaged file is shown, never loaded");
    fs::create_directories(fs::path(studioSessionFolder(card, -1)) / "TAKE-001");
    check(scanStudioTakes(studioSessionFolder(card, -1))[0].damaged, "a take with no take.txt is shown as damaged");
  }

  // ---- Controls.
  {
    Editor e; e.page = Page::Appliances; e.applianceItem = 0;
    e.action(Action::Down); check(e.applianceItem == 3, "STUDIO is below TRACKER");
    e.action(Action::Right); check(e.applianceItem == 4, "HARVESTER beside it");
    e.action(Action::Right); check(e.applianceItem == 5, "GRANOLA ends the bottom row");
    e.action(Action::Right); check(e.applianceItem == 3, "the bottom row wraps");
    e.action(Action::Up); check(e.applianceItem == 0, "TRACKER above it");
    e.action(Action::Down); check(e.applianceItem == 3, "back to STUDIO");
    e.action(Action::Enter); check(e.page == Page::StudioTakes && e.studio && e.studio->request == StudioState::Refresh, "Enter opens STUDIO on its takes");
    e.studio->request = 0;
    e.action(Action::ShiftDown); e.action(Action::ColumnSettings); e.action(Action::ShiftUp);
    check(e.recordRequests == 1 && e.recordSource() == 3, "in STUDIO, Shift + A arms USB DIRECT");
    e.action(Action::Patterns); check(e.page == Page::StudioSessions, "bottom-middle: sessions");
    SessionButton b; b.press(0, e); check(b.tap == Action::LoadSession && b.hold == Action::SaveSession, "the bank button loads and saves");
    e.action(Action::Right); e.action(Action::Down); check(e.studio->sessionSlot == 9, "the cross moves through the bank");
    e.action(Action::Enter); check(e.page == Page::StudioSessionSettings, "Enter: session settings");
    e.action(Action::Right); check(e.studio->stems, "RECORD: MIX + STEMS");
    e.action(Action::Down); e.action(Action::Enter); check(e.studio->request == StudioState::LoadSession, "LOAD");
    e.studio->request = 0; e.action(Action::Down); e.action(Action::Enter); check(e.studio->request == StudioState::SaveSession, "SAVE");
    e.action(Action::Cancel); check(e.page == Page::StudioSessions, "A: back to the bank");
    e.action(Action::ShiftDown); e.action(Action::Session); e.action(Action::ShiftUp);
    check(e.page == Page::StudioSettings, "Shift + bottom-middle: general settings");
    e.action(Action::Enter); check(e.studio->request == StudioState::DriveOn, "USB DRIVE: Enter switches it on");
    e.studio->request = 0; e.studio->drive = true; e.action(Action::Right); check(e.studio->request == StudioState::DriveOff, "and off again");
    e.studio->request = 0;
    { auto keepPage = e.page; Editor h; h.studio = e.studio; h.page = Page::Appliances; h.applianceItem = 1; h.action(Action::Enter);
      check(h.page == Page::Appliances && h.notice == "USB DRIVE IS ON", "USB DRIVE on: FX RACK would take the port, so it stays closed");
      h.applianceItem = 0; h.action(Action::Enter); check(h.page == Page::Pattern, "the Tracker still opens"); (void)keepPage; }
    e.studio->drive = false;
    std::string why; check(!usbDriveInserted() && usbDriveEject(why), "off the Brick there is never a drive to eject");
    e.action(Action::Down); e.action(Action::Right); check(e.studio->tailMax == 60, "TAIL LIMIT");
    e.action(Action::Home); check(e.page == Page::StudioTakes, "R2: the takes");
    e.studio->request = 0; e.action(Action::Play); check(e.studio->request == 0 && !e.notice.empty(), "no takes: nothing to play");
    e.studio->takes.resize(2); e.action(Action::Play); check(e.studio->request == StudioState::Audition, "Play auditions the selected take");
    auto keep = e.studio; e.leaveAppliance(); check(e.studio == keep && e.page == Page::Appliances, "the STUDIO session survives leaving the appliance");
    // Shift + A in the other appliances arms the recorder and keeps the page.
    Editor t; t.page = Page::Pattern;
    t.action(Action::ShiftDown); t.action(Action::ColumnSettings); t.action(Action::ShiftUp);
    check(t.recordRequests == 1 && t.page == Page::Pattern && t.recordSource() == 0, "TRACKER: Shift + A arms");
    t.action(Action::ColumnSettings); check(t.page == Page::Column && t.recordRequests == 1, "A alone still opens the column settings");
    Editor x; x.page = Page::Appliances; x.applianceItem = 1; x.action(Action::Enter);
    x.action(Action::ShiftDown); x.action(Action::ColumnSettings); x.action(Action::ShiftUp);
    check(x.recordRequests == 1 && x.page == Page::FxAppliance && x.recordSource() == 1, "FX RACK: Shift + A arms");
    Editor l; l.page = Page::Appliances; l.applianceItem = 2; l.action(Action::Enter);
    check(l.recordSource() == 2, "LIFEBLOOD records as LIFEBLOOD");
  }

  // ---- Every STUDIO screen and the REC badge render at both sizes.
  {
    for (int width : {640, 1024}) for (int view = 0; view < 10; view++) {
      Canvas c(width, width * 3 / 4); Editor e; e.studio = std::make_shared<StudioState>();
      auto &s = *e.studio; s.cardReady = view != 1; s.storage = view == 1 ? "NO SD CARD" : "SD CARD 57.9 GB FREE";
      e.page = view == 4 ? Page::StudioSessions : view == 5 ? Page::StudioSessionSettings : view == 6 ? Page::StudioSettings : Page::StudioTakes;
      if (view == 6) s.drive = true;
      if (view >= 2) for (int i = 0; i < 12; i++) { StudioTake t; t.name = "TAKE-00" + std::to_string(i); t.source = "TRACKER"; t.frames = 44100u * 75 * i; t.stems = i % 3; t.dropped = i == 3; t.damaged = i == 5; s.takes.push_back(t); }
      if (view == 3) { e.studioPlaying = true; e.studioPosition = 12; e.studioLength = 80; s.take = 11; }
      if (view == 7) { e.page = Page::Pattern; e.recordState = RecordRunning; e.recordSeconds = 83; e.recordDropout = true; }
      if (view == 8) { e.page = Page::FxAppliance; e.recordState = RecordArmed; }
      if (view == 9) s.drive = true;   // TAKES while the card is on the computer
      AudioStats stats; drawUI(c, e, stats);
      if (const char *dir = getenv("STUDIO_SCREENSHOTS")) if (width == 1024) writePPM(c, std::string(dir) + "/studio-" + std::to_string(view) + ".ppm");
      int lit = 0; for (auto p : c.pixels) lit += p != 0;
      check(lit > c.w * c.h / 200, "the screen draws");
      if (view == 7 || view == 8) { auto px = [&](int x, int y) { return c.pixels[y * c.w + x] & 0xffffff; }; check(px(0, c.h / 2) == (view == 7 ? 0xff3b3bu : 0x5a1414u) && px(c.w / 2, c.h - c.h / 40) != 0, "the REC frame and pill show over the appliance"); }
    }
    Canvas c(1024, 768); Editor e; e.page = Page::Appliances; e.applianceItem = 3; drawUI(c, e, AudioStats{});
    if (const char *dir = getenv("STUDIO_SCREENSHOTS")) writePPM(c, std::string(dir) + "/studio-home.ppm");
  }
  fs::remove_all(root);
  printf("studio tests passed\n");
  return 0;
}
