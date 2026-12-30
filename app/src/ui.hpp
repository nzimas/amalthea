#pragma once
#include "audio.hpp"
#include "core.hpp"
#include <vector>
namespace amalthea {
struct Canvas {
  int w, h;
  std::vector<uint32_t> pixels;
  Canvas(int width, int height) : w(width), h(height), pixels(width * height) {}
  void blit(const Canvas &,int x,int y);
  void rect(int x, int y, int width, int height, uint32_t c) {   // (here, so that what draws with it needs none of ui.cpp)
    for (int j = y > 0 ? y : 0; j < y + height && j < h; j++)
      for (int i = x > 0 ? x : 0; i < x + width && i < w; i++)
        pixels[size_t(j * w + i)] = c | 0xff000000u;
  }
  void textFit(int x,int y,int width,const std::string &,int size,uint32_t color);
  void text(int x, int y, const std::string &, int size, uint32_t color);
};
void drawAmaltheaMark(Canvas &,int x,int y,int size,uint32_t accent,int variant=0);
// The mark as an SVG master (128-unit view box): 0 logo, 1 tracker, 2 FX.
std::string amaltheaMarkSVG(int variant,uint32_t accent,const std::string &title);
// Battery: an outlined cell and its percentage; nothing when percent < 0.
void drawBattery(Canvas &,int x,int y,int height,int percent,bool charging,uint32_t color);
// The Brick Pro's DJ filter (docs/DJ-FILTER.md), over every screen while it is off neutral or locked: its
// response as a small curve, and a padlock with the part's name when it is locked to one.
void drawDjBadge(Canvas &,float value,bool locked,const std::string &part);
void drawFxUI(Canvas &,const Editor &,const AudioStats &);
void drawLifebloodUI(Canvas &,const Editor &,const AudioStats &);
// LIFEBLOOD's mark: nodes joined by vessels, in a size x size square.
void drawLifebloodMark(Canvas &,int x,int y,int size,uint32_t accent);
void drawSystemUI(Canvas &,const Editor &);
constexpr uint32_t StudioAccent=0xf2c14e;
void drawStudioUI(Canvas &,const Editor &);
// STUDIO's mark: two tape reels joined by the tape, in a size x size square.
void drawStudioMark(Canvas &,int x,int y,int size,uint32_t accent);
// HARVESTER (harvest_ui.cpp): its colour, its mark and its screens.
constexpr uint32_t HarvestAccent=0x9bd35a;
void drawHarvesterMark(Canvas &,int x,int y,int size,uint32_t accent);
void drawHarvestUI(Canvas &,const Editor &);
// GRANOLA (granola_ui.cpp): its colour, its mark and its screens.
constexpr uint32_t GranolaAccent=0xe8b04a;
void drawGranolaMark(Canvas &,int x,int y,int size,uint32_t accent);
void drawGranolaUI(Canvas &,const Editor &);
struct HolosPatch;struct HolosView;
void drawHolosRack(Canvas &,const HolosPatch &,const HolosView &,int row,int chosen,const std::array<uint8_t,12> &cells,uint32_t accent,int wx,int wy,int ww,int wh);
constexpr uint32_t DrumaticAccent=0xff6a1a;
void drawDrumaticUI(Canvas &,const Editor &);
void drawDrumaticMark(Canvas &,int x,int y,int size,uint32_t accent);
constexpr uint32_t ArsonistAccent=0xc81e1e;   // blood red
constexpr uint32_t ParliamentAccent=0xb48cff;   // a chamber violet
void drawParliamentUI(Canvas &,const Editor &);
void drawKindMark(Canvas &,int kind,int x,int y,int size);   // (the mark of an appliance a seat may hold: ParliamentKind)
void drawParliamentMark(Canvas &,int x,int y,int size,uint32_t accent);
void drawArsonistUI(Canvas &,const Editor &);
void drawArsonistMark(Canvas &,int x,int y,int size,uint32_t accent);
constexpr uint32_t AtticAccent=0xe07a9e;   // a dusty rose
void drawAtticUI(Canvas &,const Editor &);
void drawAtticMark(Canvas &,int x,int y,int size,uint32_t accent);
// PLEXUS (plexus_ui.cpp): its colour is PlexusAccent (plexus.hpp), its mark a loop crossed by its own return.
void drawPlexusUI(Canvas &,const Editor &);
void drawPlexusMark(Canvas &,int x,int y,int size,uint32_t accent);
// UNIVERSE (universe_ui.cpp): its colour is UniverseAccent (universe.hpp), its mark two sockets and the cable between.
void drawUniverseUI(Canvas &,const Editor &);
void drawUniverseMark(Canvas &,int x,int y,int size,uint32_t accent);
// VAULT (vault_ui.cpp): its colour is VaultAccent (vault.hpp), its mark a vault's door.
void drawVaultUI(Canvas &,const Editor &);
void drawVaultMark(Canvas &,int x,int y,int size,uint32_t accent);
// FIREFLIES (fireflies_ui.cpp): its colour is FirefliesAccent (fireflies.hpp), its mark three lights on their ring.
void drawFirefliesUI(Canvas &,const Editor &);
void drawFirefliesMark(Canvas &,int x,int y,int size,uint32_t accent);
// SEANCE (seance_ui.cpp): its colour is SeanceAccent (seance.hpp), its mark lights around a table.
void drawSeanceUI(Canvas &,const Editor &);
void drawSeanceMark(Canvas &,int x,int y,int size,uint32_t accent);
// ORCHESTRA (orchestra_ui.cpp): its colour is OrchestraAccent (orchestra.hpp), its mark a loop in its ring; the LOOP
// RECORDER over an open appliance's screen.
void drawOrchestraUI(Canvas &,const Editor &);
void drawOrchestraRecorder(Canvas &,const Editor &);
void drawOrchestraMark(Canvas &,int x,int y,int size,uint32_t accent);
// The recorder's state (ARMED / REC / TAIL) over every appliance page.
void drawRecordBadge(Canvas &,const Editor &);
uint32_t trackColor(int track);
void drawUI(Canvas &, const Editor &, const AudioStats &, bool help = false);
void writePPM(const Canvas &, const std::string &);
} // namespace amalthea
