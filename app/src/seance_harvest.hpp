#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
// Who fills SEANCE's store (docs/SEANCE.md, "Found sounds"): one thread, while SEANCE is open, the least of all in importance. It asks the
// Internet Archive, through HARVESTER's code, for what the pieces to come lack, one sound at a time, and keeps the best stretch of each.
#include "seance.hpp"
#include "seance_found.hpp"
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
namespace amalthea {
struct SeanceHarvestInputs {
  std::string folder; std::vector<std::string> dns, sessions;   // folder: the store's, empty without a card; sessions: where saved ones are: what they name is never thrown out
  const char *why = nullptr;                                    // it cannot ask anybody now (a word that stays); null: it can
  bool playing = false, loading = false;                        // a piece plays: longer rests; its sounds are being made: nothing at all
};
class SeanceHarvest {
public:
  SeanceHarvest(); ~SeanceHarvest();
  void end(); bool over() const { return finished; }            // what is under way is dropped, a few seconds later at most: nobody waits for it
  void submit(const SeanceHarvestInputs &);                     // main thread
  SeanceCollecting report() const;
private:
  void run(); bool rest(double seconds); bool collect(const seance_make::Slot &); void tell(const char *what, float done);
  mutable std::mutex m; std::condition_variable wake; SeanceHarvestInputs in; const char *what = nullptr, *trouble = nullptr; float done = 0; std::atomic<bool> quit{false}, finished{false}; harvest::Rng dice; std::thread thread;
};
namespace seance_make {
// What is to be fetched next: what the form lacks that is nearest to being made; then, for every form, a sound no piece has had; then one for each guest. skip: names left alone for now. Null name: nothing
Slot foundNext(const FoundStore &, const std::vector<std::string> &skip);
}
}
