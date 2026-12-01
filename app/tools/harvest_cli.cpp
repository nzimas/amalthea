// HARVESTER end to end without the screen: harvest_cli <music|shots|voices> <count> <card> <helper-root> [yt-dlp] [topic|character]
// Prints each tile as it finishes. For live checks on the Mac and on the Brick (over adb).
#include "harvester.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>
using namespace amalthea;
int main(int argc, char **argv) {
  if (argc < 5) { std::fprintf(stderr, "usage: harvest_cli <music|shots|voices> <count> <card> <helper-root> [yt-dlp] [topic|character]\n"); return 2; }
  HarvestSettings s;
  s.mode = !std::strcmp(argv[1], "voices") ? HarvestMode::Voices : HarvestMode::Music;
  if (!std::strcmp(argv[1], "shots")) s.type = MusicType::OneShots;
  s.count = std::atoi(argv[2]);
  if (argc > 6) {
    const int v = std::atoi(argv[6]);
    if (s.mode == HarvestMode::Voices) s.topic = v; else if (s.type == MusicType::OneShots) s.kind = v; else s.music.character = harvest::Character(v);
  }
  Harvester h;
  Harvester::Environment env;
  env.cardRoot = argv[3];
  env.helperRoot = argv[4];
  if (argc > 5 && std::strcmp(argv[5], "-")) env.ytDlp = argv[5];
  env.dns = {"1.1.1.1", "8.8.8.8"};
  if (const char *d = std::getenv("HARVEST_DNS")) env.dns = {d};
  env.entropy = uint64_t(std::chrono::steady_clock::now().time_since_epoch().count());
  std::string err;
  if (!h.prepare(env, err)) { std::fprintf(stderr, "prepare: %s\n", err.c_str()); return 1; }
  const auto t0 = std::chrono::steady_clock::now();
  h.start(s);
  std::vector<int> reported(size_t(s.count), 0);
  uint64_t seen = 0;
  for (;;) {
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    if (h.serial() == seen) continue;
    seen = h.serial();
    auto tiles = h.tiles();
    for (size_t i = 0; i < tiles.size(); ++i) {
      const auto &t = tiles[i];
      if ((t.state == HarvestTile::Ready || t.state == HarvestTile::Failed) && !reported[i]) {
        reported[i] = 1;
        const double sec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        if (t.state == HarvestTile::Ready)
          std::printf("[%5.1fs] %zu READY %-8s %5.2fs %s | %s | %s %s\n", sec, i, t.sample.source.c_str(), t.sample.seconds, t.sample.label.c_str(), t.sample.title.c_str(), t.sample.url.c_str(), t.sample.license.c_str());
        else std::printf("[%5.1fs] %zu FAILED %s\n", sec, i, t.sample.label.c_str());
        std::fflush(stdout);
      }
    }
    if (!h.busy()) break;
  }
  return 0;
}
