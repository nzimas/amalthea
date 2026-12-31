#pragma once
// A drawing made once and kept while its appliance is open (a panel, a card on a shelf). On the home screen all are let go
// (dropKeptCanvases): each is 3 MB or so, and drawn again when next shown. The main thread's alone, as all drawing is.
#include "ui.hpp"
#include <algorithm>
#include <vector>
namespace amalthea {
struct KeptCanvas {
  Canvas c{1, 1};
  KeptCanvas() { all().push_back(this); }
  ~KeptCanvas() { auto &a = all(); a.erase(std::remove(a.begin(), a.end(), this), a.end()); }
  KeptCanvas(const KeptCanvas &) = delete;
  KeptCanvas &operator=(const KeptCanvas &) = delete;
  bool there() const { return c.w > 1; }
  void drop() { c = Canvas(1, 1); }
  template <class Draw> const Canvas &of(Draw &&draw) { if (!there()) c = draw(); return c; }        // as drawn, once
  Canvas &sized(int w, int h) { if (c.w != w || c.h != h) c = Canvas(w, h); return c; }               // a sheet to draw on
  static std::vector<KeptCanvas *> &all() { static auto *a = new std::vector<KeptCanvas *>; return *a; }
};
inline void dropKeptCanvases() { for (auto *k : KeptCanvas::all()) k->drop(); }
}
