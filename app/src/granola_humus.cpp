// HUMUS on a GRANOLA track (granola.hpp, humus.hpp): its inputs, its draws.
#include "granola.hpp"
#include "core.hpp"
#include "parliament.hpp"
namespace amalthea {

int granolaHumusDestOfValue(int value) { const int m = humusMacroOf(value);return m < 0 ? -1 : GdPosition + m; }
bool granolaHumusFed(const GranolaTrackState &t) { return t.humA != TinOff || t.humB != TinOff; }
std::string granolaHumusName(const GranolaTrackState &t) { return humusRecipeName(t.hum.recipe); }

// In PARLIAMENT the tracks are seats: only those of GRANOLA's can be heard, and a seat is called by its own number.
static int seatOf(const Editor &e, int track) { return e.hostSeat() >= 0 && e.parliament ? e.parliament->seatOf(PkGranola, track) : track; }
// OFF, then the other tracks (never itself, never the SAMPLE: a looper holds its sample itself)
int granolaHumusInputStep(const Editor &e, int track, int input, int dir) {
  for (int i = 0; i < GranolaTestyInputs; ++i) {
    input = (input + dir + GranolaTestyInputs) % GranolaTestyInputs;
    if (input == TinOff || (input >= TinTrack && input - TinTrack != track && seatOf(e, input - TinTrack) >= 0)) return input;
  }
  return TinOff;
}
std::string granolaHumusInputName(const Editor &e, int input, bool second) {
  if (input < TinTrack) return second ? "AS INPUT 1" : "OFF";
  return granolaTestyInputName(e, input, false);
}

void granolaHumusDraw(GranolaTrackState &t, int family, uint32_t seed) {
  humusDraw(t.hum, family, seed, HumusMove);
  t.humSeed = seed ? seed : 1;
  t.name = granolaHumusName(t);
}
void granolaHumusPart(GranolaTrackState &t, int panel, uint32_t seed) {
  humusDrawPart(t.hum, panel, seed);
  t.name = granolaHumusName(t);
}
} // namespace amalthea
