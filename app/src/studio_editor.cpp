// STUDIO appliance navigation (docs/STUDIO.md). The editor only changes state and leaves
// requests; the main loop owns the card, the session files, the recorder and the player.
#include "core.hpp"
#include "studio.hpp"
#include <algorithm>
#include <cstdio>
#include <memory>
namespace amalthea {
constexpr int StudioSessionFields = 3;   // STEMS, LOAD, SAVE
constexpr int StudioSettingsFields = 3;  // USB DRIVE, TAIL LIMIT, STORAGE
void Editor::openStudio() {
  if (!studio) studio = std::make_shared<StudioState>();
  page = Page::StudioTakes;
  studio->request = StudioState::Refresh;
}
void Editor::studioAction(Action a) {
  if (!studio) studio = std::make_shared<StudioState>();
  auto &s = *studio;
  auto say = [&](const std::string &name, const std::string &value) { notice = name; noticeDetail = value; noticeMs = 1000; noticeDetailSerial = ++noticeSerial; };
  if (a == Action::Home) { page = Page::StudioTakes; return; }
  // Bottom-middle: sessions; Shift + bottom-middle: the general settings.
  if (a == Action::Patterns) { page = page == Page::StudioSessions ? Page::StudioTakes : Page::StudioSessions; s.request = StudioState::Refresh; return; }
  if (a == Action::Session) { page = page == Page::StudioSettings ? Page::StudioTakes : Page::StudioSettings; s.settingsField = 0; return; }
  if (a == Action::Mixer) return;
  // A take's workspace: F1 / F2 move between PROFILE, MASTER, MIX and EXPORT.
  if (inTakeWorkspace() && (a == Action::PrevTrack || a == Action::NextTrack)) {
    static const Page order[] = {Page::StudioProfile, Page::StudioMaster, Page::StudioMix, Page::StudioExport};
    int i = 0; while (order[i] != page) i++;
    page = order[(i + (a == Action::NextTrack ? 1 : 3)) % 4];
    s.request = page == Page::StudioProfile ? StudioState::Profile : page == Page::StudioMaster ? StudioState::Plan : page == Page::StudioMix ? StudioState::Stems : StudioState::None;
    s.mixEdit = false;
    return;
  }
  switch (page) {
  case Page::StudioTakes: {
    int n = int(s.takes.size());
    if (n && (a == Action::Up || a == Action::Down)) { s.take = (s.take + (a == Action::Down ? 1 : n - 1)) % n; if (studioPlaying) s.request = StudioState::Audition; }
    if (n && (a == Action::Left || a == Action::Right)) { s.take = std::clamp(s.take + (a == Action::Right ? 8 : -8), 0, n - 1); }
    if (a == Action::Enter && n) { page = Page::StudioProfile; s.profileTab = 0; s.profileScroll = 0; s.request = StudioState::Profile; return; }
    if (a == Action::Play) {
      if (!n) { notice = "NO TAKES"; noticeMs = 1200; ++noticeSerial; }
      else s.request = StudioState::Audition;
    }
    return;
  }
  case Page::StudioProfile: {
    if (a == Action::Cancel || a == Action::ColumnSettings || a == Action::TrackSettings) { page = Page::StudioTakes; return; }
    if (a == Action::Enter && !s.profiling) s.request = StudioState::Reprofile;
    if (a == Action::Play) s.request = StudioState::Audition;
    return;
  }
  case Page::StudioMaster: {
    // Rows: 0 TARGET, 1 CHARACTER, 2 STAGES, 3 SOURCE (only with a remix), 4 MASTER.
    if (a == Action::Cancel || a == Action::ColumnSettings || a == Action::TrackSettings) { page = Page::StudioTakes; return; }
    if (a == Action::Play) { s.request = StudioState::PlayMaster; return; }
    if (a == Action::Master) { s.request = StudioState::SwitchAB; return; }
    if (!s.planReady || s.rendering) return;
    auto &p = s.plan;
    bool remix = !s.latestRemix.empty();
    if (a == Action::Up || a == Action::Down) {
      int d = a == Action::Down ? 1 : 4;
      s.masterField = (s.masterField + d) % 5;
      if (s.masterField == 3 && !remix) s.masterField = (s.masterField + d) % 5;
    }
    int f = s.masterField, step = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (f == 0 && step) p.target = std::clamp(p.target + step, 0, 2);
    if (f == 1 && step) p.character = std::clamp(p.character + 0.5f * float(step), -2.f, 2.f);
    if (f == 2) {
      if (step) s.masterChip = (s.masterChip + step + MasterStages) % MasterStages;
      if (a == Action::Enter && s.masterChip != StageLimiter) p.on[size_t(s.masterChip)] = !p.on[size_t(s.masterChip)];
    }
    if (f == 3 && remix && (step || a == Action::Enter)) p.source = step ? (step > 0 ? 1 : 0) : 1 - p.source;
    if (f == 4 && a == Action::Enter) s.request = StudioState::RenderMaster;
    return;
  }
  case Page::StudioMix: {
    int n = int(s.stemMix.size());
    if (a == Action::Cancel || a == Action::ColumnSettings || a == Action::TrackSettings) { if (s.mixEdit) s.mixEdit = false; else page = Page::StudioTakes; return; }
    if (a == Action::Play) { s.request = StudioState::PlayRemix; return; }
    if (!n) return;
    if (a == Action::Enter && shift) { s.mixEdit = false; s.request = StudioState::RenderRemix; return; }
    auto &st = s.stemMix[size_t(std::clamp(s.stem, 0, n - 1))];
    if (a == Action::Master) { if (s.mixRow == 0) st.volOn = false; else st.panOn = false; say(st.name, s.mixRow == 0 ? "VOLUME AS RECORDED" : "PAN AS RECORDED"); return; }
    if (a == Action::Enter) { s.mixEdit = !s.mixEdit; if (s.mixEdit) { if (s.mixRow == 0) st.volOn = true; else st.panOn = true; } return; }
    if (s.mixEdit && (a == Action::Up || a == Action::Down)) {
      int d = a == Action::Up ? 1 : -1;
      if (s.mixRow == 0) { st.vol = std::clamp(st.vol + (shift ? 3.f : 0.5f) * float(d), -48.f, 12.f); st.volOn = true; }
      else { st.pan = std::clamp(st.pan + (shift ? 0.25f : 0.05f) * float(d), -1.f, 1.f); st.panOn = true; }
      return;
    }
    if (s.mixEdit) return;
    if (a == Action::Left || a == Action::Right) s.stem = (s.stem + (a == Action::Right ? 1 : n - 1)) % n;
    if (a == Action::Up || a == Action::Down) s.mixRow = 1 - s.mixRow;
    return;
  }
  case Page::StudioExport: {
    if (a == Action::Cancel || a == Action::ColumnSettings || a == Action::TrackSettings) { page = Page::StudioTakes; return; }
    if (s.busy) return;
    if (a == Action::Up || a == Action::Down) s.exportField = (s.exportField + (a == Action::Down ? 1 : 2)) % 3;
    int step = a == Action::Right ? 1 : a == Action::Left ? -1 : 0;
    if (s.exportField == 0 && step) s.exportWhat = (s.exportWhat + step + 4) % 4;
    if (s.exportField == 1 && (step || a == Action::Enter)) { s.exportBits = s.exportBits == 24 ? 16 : 24; say("FORMAT", s.exportBits == 24 ? "24-BIT, TPDF DITHER" : "16-BIT, DITHER + NOISE SHAPING"); }
    if (s.exportField == 2 && a == Action::Enter) s.request = StudioState::Export;
    return;
  }
  case Page::StudioSessions: {
    int &slot = s.sessionSlot;
    if (a == Action::Left) slot = (slot + StudioSessionSlots - 1) % StudioSessionSlots;
    if (a == Action::Right) slot = (slot + 1) % StudioSessionSlots;
    if (a == Action::Up) slot = (slot + StudioSessionSlots - 8) % StudioSessionSlots;
    if (a == Action::Down) slot = (slot + 8) % StudioSessionSlots;
    if (a == Action::Enter) { page = Page::StudioSessionSettings; s.sessionField = 0; }
    if (a == Action::Cancel || a == Action::ColumnSettings) page = Page::StudioTakes;
    return;
  }
  case Page::StudioSessionSettings: {
    if (a == Action::Cancel || a == Action::ColumnSettings || a == Action::TrackSettings) { page = Page::StudioSessions; return; }
    if (a == Action::Up || a == Action::Down) s.sessionField = (s.sessionField + (a == Action::Down ? 1 : StudioSessionFields - 1)) % StudioSessionFields;
    if (s.sessionField == 0 && (a == Action::Left || a == Action::Right || a == Action::Enter)) { s.stems = !s.stems; say("STEMS", s.stems ? "MIX + STEMS" : "MIX ONLY"); }
    if (a == Action::Enter && s.sessionField == 1) s.request = StudioState::LoadSession;
    if (a == Action::Enter && s.sessionField == 2) s.request = StudioState::SaveSession;
    return;
  }
  case Page::StudioSettings: {
    if (a == Action::Cancel || a == Action::ColumnSettings || a == Action::TrackSettings) { page = Page::StudioTakes; return; }
    if (a == Action::Up || a == Action::Down) s.settingsField = (s.settingsField + (a == Action::Down ? 1 : StudioSettingsFields - 1)) % StudioSettingsFields;
    if (s.settingsField == 0 && (a == Action::Left || a == Action::Right || a == Action::Enter)) s.request = s.drive ? StudioState::DriveOff : StudioState::DriveOn;
    if (s.settingsField == 1 && (a == Action::Left || a == Action::Right)) {
      int i = std::clamp(studioTailIndex(s.tailMax) + (a == Action::Right ? 1 : -1), 0, StudioTailChoices - 1);
      s.tailMax = studioTailChoice(i); say("TAIL LIMIT", std::to_string(s.tailMax) + " S");
    }
    if (s.settingsField == 2 && a == Action::Enter) s.request = StudioState::Refresh;
    return;
  }
  default: return;
  }
}
} // namespace amalthea
