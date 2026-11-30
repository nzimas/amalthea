#include "studio.hpp"
#include <algorithm>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <sys/statvfs.h>
#include <unistd.h>
#ifdef AMALTHEA_USB_HOST
#include <sys/mount.h>
#endif
namespace amalthea {
namespace fs = std::filesystem;
int studioTailChoice(int i) { static const int v[StudioTailChoices] = {10, 30, 60, 120}; return v[std::clamp(i, 0, StudioTailChoices - 1)]; }
int studioTailIndex(int s) { for (int i = 0; i < StudioTailChoices; i++) if (studioTailChoice(i) >= s) return i; return StudioTailChoices - 1; }
const char *studioFolderName(int session, char (&b)[16]) {
  if (session < 0) { std::snprintf(b, sizeof b, "RECORDINGS"); return b; }
  std::snprintf(b, sizeof b, "SESSION-%02d", session + 1); return b;
}
std::string studioSessionFolder(const std::string &card, int session) {
  char b[16]; return (fs::path(card) / "AMALTHEA" / "RECORDER" / studioFolderName(session, b)).string();
}
std::string studioSessionPath(const std::string &bank, int slot) {
  char b[32]; std::snprintf(b, sizeof b, "slot-%02d.amstudio", slot + 1); return (fs::path(bank) / b).string();
}
namespace {
constexpr const char *Magic = "AMSTUDIO1";
bool parse(const std::string &path, StudioState &s, std::string &err) {
  std::ifstream f(path);
  std::string line;
  if (!f || !std::getline(f, line) || line != Magic) { err = "DAMAGED RECORDER SESSION"; return false; }
  bool stems = false, seen = false;
  while (std::getline(f, line)) {
    auto eq = line.find('=');
    if (eq == std::string::npos) continue;
    auto k = line.substr(0, eq), v = line.substr(eq + 1);
    if (k == "stems") { stems = v == "1"; seen = true; }
  }
  if (!seen) { err = "DAMAGED RECORDER SESSION"; return false; }
  s.stems = stems;
  return true;
}
} // namespace
std::array<uint8_t, StudioSessionSlots> scanStudioSessions(const std::string &bank) {
  std::array<uint8_t, StudioSessionSlots> r{};
  for (int i = 0; i < StudioSessionSlots; i++) {
    auto p = studioSessionPath(bank, i);
    if (!fs::exists(p)) continue;
    StudioState probe; std::string err;
    r[i] = parse(p, probe, err) ? 1 : 2;
  }
  return r;
}
bool loadStudioSession(StudioState &s, const std::string &bank, int slot, std::string &err) {
  StudioState loaded = s;
  if (!fs::exists(studioSessionPath(bank, slot))) { err = "EMPTY RECORDER SESSION SLOT"; return false; }
  if (!parse(studioSessionPath(bank, slot), loaded, err)) return false;
  s.stems = loaded.stems; s.activeSession = slot; s.take = 0;
  return true;
}
bool saveStudioSession(StudioState &s, const std::string &bank, const std::string &card, int slot, std::string &err) {
  std::error_code ec;
  auto path = studioSessionPath(bank, slot);
  bool other = s.activeSession != slot;
  if (other && fs::exists(path)) { err = "SLOT HOLDS ANOTHER SESSION"; return false; }
  std::string target, current;
  if (other) {
    if (card.empty()) { err = "NO SD CARD"; return false; }
    target = studioSessionFolder(card, slot); current = studioSessionFolder(card, s.activeSession);
    if (fs::exists(target)) { err = "SLOT FOLDER ALREADY HOLDS TAKES"; return false; }
  }
  fs::create_directories(bank, ec);
  auto temp = path + ".tmp";
  {
    std::ofstream f(temp, std::ios::trunc);
    f << Magic << "\nstems=" << (s.stems ? 1 : 0) << "\n";
    f.flush();
    if (!f) { err = "SAVE FAILED"; fs::remove(temp, ec); return false; }
  }
  if (FILE *f = std::fopen(temp.c_str(), "rb")) { fsync(fileno(f)); std::fclose(f); }
  // RECORDINGS (or the session being saved under a new slot) moves its takes with it.
  if (other && fs::exists(current)) {
    fs::create_directories(fs::path(target).parent_path(), ec);
    fs::rename(current, target, ec);
    if (ec) { fs::remove(temp, ec); err = "CANNOT MOVE THE TAKES"; return false; }
  }
  fs::rename(temp, path, ec);
  if (ec) { err = "SAVE FAILED"; return false; }
  ::sync();
  s.activeSession = slot;
  return true;
}
std::vector<StudioTake> scanStudioTakes(const std::string &folder) {
  std::vector<StudioTake> takes;
  std::error_code ec;
  if (!fs::is_directory(folder, ec)) return takes;
  for (auto &e : fs::directory_iterator(folder, ec)) {
    auto n = e.path().filename().string();
    if (!e.is_directory(ec) || n.size() != 8 || n.compare(0, 5, "TAKE-") != 0) continue;
    StudioTake t; t.name = n; t.damaged = true;
    std::ifstream f(e.path() / "take.txt");
    std::string line;
    if (f && std::getline(f, line) && line == "STUDIO TAKE 1") {
      t.damaged = false;
      while (std::getline(f, line)) {
        auto eq = line.find('='); if (eq == std::string::npos) continue;
        auto k = line.substr(0, eq), v = line.substr(eq + 1);
        if (k == "source") t.source = v;
        else if (k == "frames") t.frames = std::strtoull(v.c_str(), nullptr, 10);
        else if (k == "dropped") t.dropped = std::strtoull(v.c_str(), nullptr, 10);
        else if (k == "stems") t.stems = v.empty() ? 0 : int(std::count(v.begin(), v.end(), ',')) + 1;
      }
    }
    if (!fs::exists(e.path() / "mix.wav", ec)) t.damaged = true;
    takes.push_back(t);
  }
  std::sort(takes.begin(), takes.end(), [](const StudioTake &a, const StudioTake &b) { return a.name < b.name; });
  return takes;
}
namespace {
std::string freeText(const std::string &root, const char *label) {
  struct statvfs v{};
  char b[64];
  if (statvfs(root.c_str(), &v)) { std::snprintf(b, sizeof b, "%s", label); return b; }
  double gb = double(v.f_bavail) * double(v.f_frsize) / 1e9;
  std::snprintf(b, sizeof b, "%s %.1f GB FREE", label, gb);
  return b;
}
} // namespace
#ifdef AMALTHEA_USB_HOST
namespace {
constexpr const char *CardDevice = "/dev/mmcblk1p1", *CardMount = "/mnt/SDCARD";
constexpr const char *DriveLun = "/sys/kernel/config/usb_gadget/g1/functions/mass_storage.0/lun.0/file";
std::string firstLine(const char *path) { std::ifstream f(path); std::string s; std::getline(f, s); return s; }
std::string cardMountPoint() {
  std::ifstream m("/proc/mounts"); std::string dev, at;
  while (m >> dev >> at) { std::string rest; std::getline(m, rest); if (dev == CardDevice) return at; }
  return {};
}
} // namespace
bool usbDriveInserted() { return !firstLine(DriveLun).empty(); }
bool usbDriveInsert(std::string &err) {
  if (usbDriveInserted()) return true;
  if (!fs::exists(DriveLun)) { err = "USB DRIVE UNAVAILABLE - RESTART AMALTHEA"; return false; }
  if (!fs::exists(CardDevice)) { err = "NO SD CARD"; return false; }
  if (firstLine("/sys/devices/platform/soc/usbc0/otg_role") != "usb_device") { err = "CONNECT THE COMPUTER TO THE BOTTOM PORT"; return false; }
  if (firstLine("/sys/class/udc/5100000.udc-controller/state") != "configured") { err = "NO COMPUTER CONNECTED"; return false; }
  ::sync();
  auto at = cardMountPoint();
  if (!at.empty() && umount(at.c_str())) { err = errno == EBUSY ? "THE CARD IS IN USE ON THE BRICK" : "CANNOT UNMOUNT THE CARD"; return false; }
  FILE *f = std::fopen(DriveLun, "w");
  bool ok = f && std::fputs(CardDevice, f) >= 0;
  if (f && std::fclose(f)) ok = false;
  if (!ok || !usbDriveInserted()) { err = "THE COMPUTER DID NOT TAKE THE DRIVE"; return false; }
  return true;
}
bool usbDriveEject(std::string &err) {
  if (!usbDriveInserted()) return true;
  FILE *f = std::fopen(DriveLun, "w");
  bool ok = f && std::fputs("\n", f) >= 0;
  int why = 0; if (f && std::fclose(f)) { ok = false; why = errno; }
  if (!ok || usbDriveInserted()) { err = why == EBUSY || usbDriveInserted() ? "EJECT THE DRIVE ON THE COMPUTER FIRST" : "CANNOT TAKE THE CARD BACK"; return false; }
  return true;
}
#else
bool usbDriveInserted() { return false; }
bool usbDriveInsert(std::string &err) { err = "USB DRIVE WORKS ON THE BRICK"; return false; }
bool usbDriveEject(std::string &) { return true; }
#endif
// RECORDER was called STUDIO, and RECORDINGS INBOX: a card from before keeps its takes under the
// new names.
void studioRenameLegacyFolders(const std::string &root) {
  std::error_code ec; auto base = fs::path(root) / "AMALTHEA", studio = base / "RECORDER";
  if (fs::is_directory(base / "STUDIO", ec) && !fs::exists(studio, ec)) fs::rename(base / "STUDIO", studio, ec);
  if (fs::is_directory(studio / "INBOX", ec) && !fs::exists(studio / "RECORDINGS", ec)) fs::rename(studio / "INBOX", studio / "RECORDINGS", ec);
}
std::string studioCardRoot(const std::string &fallback, std::string &status) {
#ifdef AMALTHEA_USB_HOST
  if (usbDriveInserted()) { status = "CARD ON THE COMPUTER (USB DRIVE)"; return {}; }
  const char *device = "/dev/mmcblk1p1", *mountPoint = "/mnt/SDCARD";
  auto mounted = [&] {
    std::ifstream m("/proc/mounts"); std::string dev, at;
    while (m >> dev >> at) { std::string rest; std::getline(m, rest); if (dev == device) return at; }
    return std::string();
  };
  std::string at = mounted();
  if (at.empty()) {
    if (!fs::exists(device)) { status = "NO SD CARD"; return {}; }
    std::error_code ec; fs::create_directories(mountPoint, ec);
    if (mount(device, mountPoint, "vfat", MS_NOATIME | MS_NODEV | MS_NOSUID, "utf8,shortname=mixed") &&
        mount(device, mountPoint, "exfat", MS_NOATIME | MS_NODEV | MS_NOSUID, "")) { status = "SD CARD CANNOT BE MOUNTED"; return {}; }
    at = mountPoint;
  }
  status = freeText(at, "SD CARD");
  studioRenameLegacyFolders(at);
  return at;
#else
  std::error_code ec; fs::create_directories(fallback, ec);
  status = freeText(fallback, "LOCAL FOLDER");
  studioRenameLegacyFolders(fallback);
  return fallback;
#endif
}
} // namespace amalthea
