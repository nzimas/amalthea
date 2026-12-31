// SPDX-License-Identifier: GPL-3.0-or-later
// A sample of the player's made into a VAULT machine's sound (ACXEL's), off to the side: read and taken apart on a thread that is there while there is
// work, never the audio's or the screen's. What comes of it waits for the state that asked.
#include "harvest_dsp.hpp"
#include "vault_acxel.hpp"
#include <algorithm>
#include <deque>
#include <filesystem>
#include <mutex>
#include <thread>
namespace amalthea {
namespace {
std::function<std::vector<VaultShelf>()> lister;
struct Job { uint64_t id; std::string path, name; };
struct Shop {
  std::mutex mutex; std::thread worker; bool running = false, exit = false; std::deque<Job> wanted; std::vector<VaultTaken> done; uint64_t ids = 0;
  ~Shop() { { std::lock_guard<std::mutex> l(mutex); exit = true; wanted.clear(); } if (worker.joinable()) worker.join(); }
  void work() {
    for (;;) {
      Job j; { std::lock_guard<std::mutex> l(mutex); if (exit || wanted.empty()) { running = false; return; } j = wanted.front(); wanted.pop_front(); }
      VaultTaken t; t.id = j.id; std::vector<float> x; int rate = 0; std::string why; std::error_code ec; const auto size = std::filesystem::file_size(j.path, ec);
      if (ec) t.fault = "CANNOT READ IT"; else if (size > (uintmax_t(96) << 20)) t.fault = "TOO LONG"; else if (!harvest::readWav(j.path, x, rate, why) || rate < 4000 || x.size() < 128) t.fault = "CANNOT READ IT";
      else { const size_t n = x.size() / 2; for (size_t i = 0; i < n; ++i) x[i] = .5f * (x[2 * i] + x[2 * i + 1]); x.resize(n); t.sound = axTakeApart(x.data(), n, float(rate), j.name); if (!t.sound) t.fault = "NOTHING TO HEAR IN IT"; }
      std::lock_guard<std::mutex> l(mutex); done.push_back(std::move(t)); if (done.size() > 8) done.erase(done.begin());   // (asked for by a session that is gone)
    }
  }
};
Shop &shop() { static Shop s; return s; }
}
void vaultSetShelfLister(std::function<std::vector<VaultShelf>()> f) { lister = std::move(f); }
std::vector<VaultShelf> vaultShelves() { return lister ? lister() : std::vector<VaultShelf>{}; }
uint64_t vaultTakeStart(const std::string &path, const std::string &name) {
  auto &s = shop(); std::lock_guard<std::mutex> l(s.mutex); const uint64_t id = ++s.ids; s.wanted.push_back({id, path, name}); if (!s.running) { if (s.worker.joinable()) s.worker.join(); s.running = true; s.worker = std::thread([&s] { s.work(); }); } return id;
}
bool vaultTakeDone(uint64_t id, VaultTaken &t) { auto &s = shop(); std::lock_guard<std::mutex> l(s.mutex); for (auto i = s.done.begin(); i != s.done.end(); ++i) if (i->id == id) { t = std::move(*i); s.done.erase(i); return true; } return false; }
} // namespace amalthea
