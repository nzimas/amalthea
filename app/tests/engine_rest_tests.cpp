// The appliances' engines are made when an appliance opens and let go when it is left (audio_door.hpp).
#include "audio.hpp"
#include "audio_door.hpp"
#include "arsonist_dsp.hpp"
#include "attic_dsp.hpp"
#include "drumatic_dsp.hpp"
#include "fireflies_dsp.hpp"
#include "fx_audio.hpp"
#include "granola_dsp.hpp"
#include "kept_canvas.hpp"
#include "lifeblood.hpp"
#include "morphine.hpp"
#include "orchestra_dsp.hpp"
#include "parliament_dsp.hpp"
#include "plexus_dsp.hpp"
#include "universe_dsp.hpp"
#include "vault.hpp"
#include "vault_dsp.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>
#include <thread>
using namespace amalthea;
static void check(bool b, const std::string &m) { if (!b) { std::fprintf(stderr, "FAIL: %s\n", m.c_str()); std::exit(1); } }
static double loudest(const float *x, int n) { double m = 0; for (int i = 0; i < n; ++i) m = std::max(m, double(std::fabs(x[i]))); return m; }
// let go twice, made twice, played blank
template <class T> static void round(T &a, const char *name) {
  float out[512];
  for (int k = 0; k < 2; ++k) {
    a.rest(); a.rest(); check(!a.active(), std::string(name) + ": let go, it is off");
    a.wake(); a.wake(); a.activate(true); std::fill(out, out + 512, 1.f); a.render(out, 256);
    check(loudest(out, 512) < 1e-3, std::string(name) + ": made again, it is blank"); a.activate(false);
  }
}
int main() {
  {   // the TRACKER: silent while it rests, whole when it is made again
    auto a = std::make_unique<Audio>(); Project p = blankProject(); p.tracks[0].steps[0].note = 60; float out[512];
    auto play = [&] { double m = 0; a->submit(p, true); for (int k = 0; k < 100; ++k) { a->render(out, 256); m = std::max(m, loudest(out, 512)); } return m; };
    const double before = play(); check(before > 1e-3, "the TRACKER plays");
    a->rest(); check(!a->made() && a->submit(p, true) && !a->stale() && !a->lifebloodOn(), "at rest it takes everything and does nothing");
    std::fill(out, out + 512, 1.f); a->render(out, 256); check(loudest(out, 512) == 0, "and is silent");
    auto lanes = std::make_unique<float[][512]>(Tracks); std::fill(&lanes[0][0], &lanes[0][0] + Tracks * 512, 1.f); a->tracks(lanes.get(), 256); check(loudest(&lanes[0][0], Tracks * 512) == 0, "for a host too");
    check(a->stats.row.load() == -1 && a->stats.voices.load() == 0, "the screen shows nothing playing");
    a->wake(); a->render(out, 256); check(a->made() && loudest(out, 512) == 0, "made again, it is blank");
    check(play() > 1e-3, "and plays");
  }
  auto tracker = std::make_unique<Audio>(); auto granola = std::make_unique<GranolaAudio>(); auto drumatic = std::make_unique<DrumaticAudio>(); auto arsonist = std::make_unique<ArsonistAudio>();
  round(*granola, "GRANOLA"); round(*drumatic, "DRUMATIC"); round(*arsonist, "ARSONIST");
  { auto a = std::make_unique<AtticAudio>(); round(*a, "ATTIC"); } { auto a = std::make_unique<PlexusAudio>(); round(*a, "PLEXUS"); }
  { auto a = std::make_unique<UniverseAudio>(); round(*a, "UNIVERSE"); } { auto a = std::make_unique<VaultAudio>(); round(*a, "VAULT"); } { auto a = std::make_unique<FirefliesAudio>(); round(*a, "FIREFLIES"); }
  {   // the hosts, with all they host
    auto attic = std::make_unique<AtticRackAudio>(); auto plexus = std::make_unique<PlexusRackAudio>(); auto universe = std::make_unique<UniverseRackAudio>(); auto vault = std::make_unique<VaultRackAudio>(); auto fireflies = std::make_unique<FirefliesRackAudio>();
    auto parliament = std::make_unique<ParliamentAudio>(*tracker, *drumatic, *granola, *arsonist, attic.get(), plexus.get(), universe.get(), vault.get(), fireflies.get());
    auto orchestra = std::make_unique<OrchestraAudio>(*parliament);
    for (int k = 0; k < 2; ++k) {
      orchestra->rest(); parliament->rest(); tracker->rest(); granola->rest(); drumatic->rest(); arsonist->rest(); attic->rest(); plexus->rest(); universe->rest(); vault->rest(); fireflies->rest();
      tracker->wake(); granola->wake(); drumatic->wake(); arsonist->wake(); attic->wake(); plexus->wake(); universe->wake(); vault->wake(); fireflies->wake(); parliament->wake(); orchestra->wake();
      float out[512]; ParliamentState s; parliament->activate(true); parliament->submit(s); for (int i = 0; i < 20; ++i) parliament->render(out, 256); check(loudest(out, 512) < 1e-3, "PARLIAMENT: made again with what it hosts, blank"); parliament->activate(false);
      orchestra->activate(true); for (int i = 0; i < 20; ++i) orchestra->render(out, 256); check(loudest(out, 512) < 1e-3, "ORCHESTRA: likewise"); orchestra->activate(false);
    }
  }
  {   // LIFEBLOOD's processors go; a new network plays after that
    AudioStats stats; auto fx = std::make_unique<FxAudio>(stats); LifebloodSession net; DeviceSettings device; float out[512];
    for (int k = 0; k < 3; ++k) {
      check(fx->submit(net.network, 120, 50, false, device, net.master, 0, 0), "a network is taken"); fx->activate(true); for (int i = 0; i < 20; ++i) fx->render(out, 256);
      fx->rest(); check(!fx->active(), "let go, LIFEBLOOD is off"); fx->render(out, 256); check(loudest(out, 512) < 1e-3, "and silent");
    }
  }
  {   // waves given from elsewhere are not this one's to free
    static int16_t some[4]; morphineUseWaves(some); check(morphineRest() && morphineReady(), "waves of a test stay"); morphineUseWaves(nullptr); check(morphineRest(), "none: nothing to do"); vaultRest(); vaultRest();
  }
  {   // drawings kept: made once, let go together, made again
    KeptCanvas a, b; int made = 0; auto draw = [&] { ++made; return Canvas(20, 10); };
    a.of(draw); a.of(draw); b.sized(30, 30); check(made == 1 && a.there() && b.there(), "a panel is drawn once");
    dropKeptCanvases(); check(!a.there() && !b.there(), "home: gone"); check(a.of(draw).w == 20 && made == 2, "and drawn again");
  }
  {   // the door: closed, no block gets in; one inside is waited for
    AudioDoor d; { AudioDoor::Pass p(d); check(p.open && d.inside.load(), "open: a block passes"); } check(!d.inside.load(), "and is out");
    std::atomic<bool> in{false}, out{false}; std::thread t([&] { AudioDoor::Pass p(d); in = true; std::this_thread::sleep_for(std::chrono::milliseconds(20)); out = true; }); while (!in) std::this_thread::yield();
    d.close(); check(out.load(), "close waits for the block inside"); t.join(); { AudioDoor::Pass p(d); check(!p.open, "closed: silence"); } d.open(); { AudioDoor::Pass p(d); check(p.open, "open again"); }
  }
  {   // the Brick's audio thread: block after block with nothing in between, each held until the sound card takes it
    AudioDoor d; std::atomic<bool> run{true}, shut{false}; std::atomic<int> blocks{0}, silent{0};
    std::thread sound([&] { while (run) { AudioDoor::Pass p(d); if (!p.open) ++silent; ++blocks; std::this_thread::sleep_for(std::chrono::milliseconds(6)); } });
    std::thread home([&] { for (int k = 0; k < 20; ++k) { while (blocks < 2 * k + 1) std::this_thread::yield(); d.close(); if (d.inside.load() && !d.shut.load()) std::abort(); d.open(); } d.close(); shut = true; });
    for (int k = 0; k < 500 && !shut; ++k) std::this_thread::sleep_for(std::chrono::milliseconds(10));
    if (!shut) { std::fprintf(stderr, "FAIL: the door never closes while the sound card is busy\n"); std::_Exit(1); }
    const int was = silent; while (silent < was + 2) std::this_thread::yield();   // (it plays on, silent)
    run = false; sound.join(); home.join();
  }
  std::puts("ok");
}
