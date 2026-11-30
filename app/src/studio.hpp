#pragma once
// STUDIO appliance state and its files (docs/STUDIO.md). The audio itself lives on the
// SD card: <card>/AMALTHEA/RECORDER/<RECORDINGS | SESSION-NN>/TAKE-NNN/. Session files (the
// settings) live in studio-session-slots/ beside the other banks.
#include "studio_master.hpp"
#include "studio_profile.hpp"
#include <array>
#include <cstdint>
#include <string>
#include <vector>
namespace amalthea {
constexpr int StudioSessionSlots = 64;
struct StudioTake {
  std::string name;          // TAKE-001
  std::string source;        // TRACKER, FX RACK, LIFEBLOOD
  uint64_t frames = 0, dropped = 0;
  int stems = 0;
  bool damaged = false;      // no readable take.txt / mix.wav
};
// Survives leaving an appliance (Route A: other appliances record into the loaded session).
// Never written implicitly: a session file is written only on an explicit save.
struct StudioState {
  int activeSession = -1;    // -1: RECORDINGS
  bool stems = false;        // record per-channel stems with the mix (session setting)
  int tailMax = 30;          // seconds a take may run on after Stop (general setting)
  int sessionSlot = 0, sessionField = 0, settingsField = 0, take = 0;
  std::array<uint8_t, StudioSessionSlots> sessionState{};   // 0 empty, 1 saved, 2 damaged
  std::vector<StudioTake> takes;                            // of the active session's folder
  std::string storage;        // "SD CARD 57.9 GB FREE", or why there is none
  bool cardReady = false;
  bool drive = false;
  // PROFILE page: the selected take's profile (profile.txt, or measured now in the background).
  StudioProfile profile;
  std::string profileTake, profileError;   // the take it describes; why there is none
  bool profileReady = false, profiling = false;
  float profileProgress = 0;
  int profileTab = 0, profileScroll = 0;    // SUMMARY, SPECTRUM, FINDINGS
  // MASTER page: the plan proposed from the profile (adjustable), and the latest master.
  MasterPlan plan;
  bool planReady = false, rendering = false;
  std::string planTake, masterStatus, latestMaster;   // master-N.wav
  float renderProgress = 0, masterLoudness = 0;      // the latest master's integrated loudness (A/B)
  int masterField = 0, masterChip = 0;   // rows: TARGET, CHARACTER, STAGES, SOURCE (with a remix), MASTER
  bool abMaster = true;                               // the A/B side the player plays
  std::string masterSignature;                        // the latest master's settings (masterSignature)
  bool playAfterRender = false;                       // Play with changed settings: render, then play
  // MIX page: the take's stems, with optional overrides, and the latest remix.
  struct Stem { std::string file, name; bool volOn = false, panOn = false; float vol = 0, pan = 0; };
  std::vector<Stem> stemMix;
  std::string stemsTake, latestRemix;
  int stem = 0, mixRow = 0;
  bool mixEdit = false;
  // EXPORT page.
  int exportWhat = 0, exportBits = 24, exportField = 0;   // MASTER, MIX, REMIX, STEMS
  std::string exportStatus;
  // A background job (master, remix, export) and its progress.
  bool busy = false; float busyProgress = 0; std::string busyLabel;
  // USB DIRECT: armed from STUDIO, an external USB audio device is recorded as it is.
  bool direct = false;
  std::string directStatus;   // the device, or what USB DIRECT waits for         // USB DRIVE: the card is the computer's (the main loop keeps it current)
  // Requests the main loop carries out (it owns the files, the recorder and the player).
  enum Request : int { None, LoadSession, SaveSession, Refresh, Audition, DriveOn, DriveOff, Profile, Reprofile, Plan, RenderMaster, PlayMaster, SwitchAB, Stems, RenderRemix, PlayRemix, Export };
  int request = None;
};
constexpr int StudioTailChoices = 4;
int studioTailChoice(int index);          // 10, 30, 60, 120 seconds
int studioTailIndex(int seconds);
const char *studioFolderName(int activeSession, char (&buffer)[16]);   // RECORDINGS, SESSION-07
std::string studioSessionFolder(const std::string &cardRoot, int activeSession);
std::string studioSessionPath(const std::string &bankRoot, int slot);
std::array<uint8_t, StudioSessionSlots> scanStudioSessions(const std::string &bankRoot);
bool loadStudioSession(StudioState &, const std::string &bankRoot, int slot, std::string &err);
// Saves the settings into `slot`. Saving RECORDINGS moves its takes into the slot's folder;
// a slot that already holds another session (or a folder of takes) is refused.
bool saveStudioSession(StudioState &, const std::string &bankRoot, const std::string &cardRoot, int slot, std::string &err);
std::vector<StudioTake> scanStudioTakes(const std::string &folder);
// The card that holds the takes. On the Brick it mounts the SD card when needed, never
// while USB DRIVE gives it to a computer. Returns the card root (empty if none) and a status line.
std::string studioCardRoot(const std::string &fallbackRoot, std::string &status);
// A card from before: AMALTHEA/STUDIO/INBOX becomes AMALTHEA/RECORDER/RECORDINGS.
void studioRenameLegacyFolders(const std::string &cardRoot);

// USB DRIVE (Brick): the SD card becomes the media of the USB drive function (added with
// the USB audio output at start). Elsewhere these report that the drive is unavailable.
// True while the card is the drive's media (a computer may have it mounted).
bool usbDriveInserted();
// Syncs and unmounts the card on the Brick, then hands it to the drive. Needs the bottom
// port in device mode with a computer connected.
bool usbDriveInsert(std::string &err);
// Takes the card back from the drive. Refused while the computer has it mounted: macOS locks
// the medium until it is ejected there (or the cable is pulled). The caller remounts.
bool usbDriveEject(std::string &err);
} // namespace amalthea
