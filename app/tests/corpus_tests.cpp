// CORPUS's engine (src/corpus.hpp): a collection measured once and never written to; creatures bred with CURATION on and off; every
// recipe in tune, level and endless without a click; the same creature back when its samples are gone; locks; tiny and empty
// collections; what voices do. The samples are made here. (Beside the app: compiles with corpus*.cpp and harvest_dsp.cpp alone.)
#include "../src/corpus.hpp"
#include "../src/corpus_dsp.hpp"
#include <unistd.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <thread>
namespace fs = std::filesystem;
using namespace amalthea;
static int failures = 0;
static void check(bool b, const std::string &m) { if (!b) { std::printf("FAIL %s\n", m.c_str()); ++failures; } }
static std::string bytes(const fs::path &p) { std::ifstream i(p, std::ios::binary); std::stringstream s; s << i.rdbuf(); return s.str(); }
static uint32_t rnd = 9; static float noise() { rnd ^= rnd << 13; rnd ^= rnd >> 17; rnd ^= rnd << 5; return float(rnd >> 8) / 8388608.f - 1; }
// Four seconds: a tone of its own colour, knocks, a breath, in proportions of its own.
static void sample(const fs::path &p, int k) {
  std::vector<float> v(44100 * 4 * 2); const float hz = 98 * std::pow(2.f, float(k * 5 % 24) / 12); float lp = 0;
  for (int i = 0; i < 44100 * 4; ++i) {
    const float t = float(i) / 44100, beat = std::fmod(t, .7f + .1f * float(k % 4)); float x = 0;
    for (int h = 1; h < 12; ++h) x += std::sin(6.2831853f * hz * float(h) * t + float(h)) / std::pow(float(h), .7f + .25f * float(k % 5));
    lp += (.05f + .1f * float(k % 6)) * (noise() - lp);
    const float s = .09f * x * (.6f + .4f * std::sin(t * (1 + float(k % 3)))) + (.05f + .05f * float(k % 3)) * lp + (t > .5f ? .5f * noise() * std::exp(-beat * 60) : 0);
    v[size_t(i) * 2] = s; v[size_t(i) * 2 + 1] = .9f * s;
  }
  std::string e; check(harvest::writeWav24(p.string(), v, e), "a sample written");
}
static std::shared_ptr<const CorpusCreature> wait(const CorpusWish &w, bool whole = true, double most = 40) {
  auto &s = CorpusStore::get(); s.want(0, w); std::shared_ptr<const CorpusCreature> c;
  for (const auto t = std::chrono::steady_clock::now(); std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count() < most;) {
    if ((c = s.find(w.key())) && (!whole || c->whole())) return c;
    if (s.view().barren) return nullptr;
    std::this_thread::sleep_for(std::chrono::milliseconds(3));
  }
  return c;
}
static std::vector<float> play(const std::shared_ptr<const CorpusCreature> &c, int note, double held, double seconds, int velocity = 110) {
  CorpusVoices v(c, 32); v.note(5, int(held * 44100), note, velocity); std::vector<float> o(size_t(seconds * 44100) / 32 * 64);
  for (size_t i = 0; i < o.size(); i += 64) v.block(&o[i]); return o;
}
static float rms(const std::vector<float> &o, double a, double b) { double q = 0; size_t n = 0; for (size_t i = size_t(a * 44100) * 2; i < std::min(o.size(), size_t(b * 44100) * 2); ++i, ++n) q += double(o[i]) * o[i]; return float(std::sqrt(q / double(std::max<size_t>(1, n)))); }
static CorpusWish wish(int recipe, uint32_t seed, bool curated) { CorpusWish w; w.recipe = int16_t(recipe); w.seed = seed; w.curated = curated; return w; }

// "recipes FROM EVERY": every EVERYth recipe from FROM on. "rest": all but the recipes. Nothing: both.
int main(int argc, char **argv) {
  const std::string part = argc > 1 ? argv[1] : ""; const int from = argc > 3 ? std::atoi(argv[2]) : 0, every = argc > 3 ? std::max(1, std::atoi(argv[3])) : 1;
  const fs::path root = fs::temp_directory_path() / ("corpus-tests-" + std::to_string(getpid())), samples = root / "SAMPLES", folder = root / "CORPUS";
  fs::remove_all(root); fs::create_directories(samples / "MUSIC" / "ANY"); fs::create_directories(samples / "VOICES");
  auto &store = CorpusStore::get();
  if (part != "recipes") { // the names and numbers
    std::set<std::string> names, ways; for (int r = 0; r < corpusRecipes(); ++r) { names.insert(corpusRecipeName(r)); ways.insert(corpusMethodName(r)); check(corpusRecipeStyle(r) >= 0 && corpusRecipeStyle(r) < 9 && std::abs(corpusRecipeOctave(r)) <= 2 && corpusRecipeRoles(r) >= 2, "a recipe's line, register and parts"); }
    check(int(names.size()) == corpusRecipes() && ways.size() == 4, "every recipe its own name, four ways to combine");
    std::set<int> drawn; for (uint32_t s = 1; s < 400; ++s) drawn.insert(corpusDrawRecipe(s)); check(int(drawn.size()) == corpusRecipes(), "draws reach every recipe");
    for (uint32_t s = 1; s < 60; ++s) check(corpusSameMethod(corpusDrawRecipe(s, 4), 4), "or stay with one way");
    CorpusWish a = wish(1, 5, true), b = a; check(a.key() == b.key() && a.key() && !CorpusWish().key(), "a wish has one key"); b.pick = 1; check(a.key() != b.key(), "and another for another of the brood");
  }
  if (part != "recipes") { // nothing there
    store.open(folder.string(), samples.string()); check(!wait(wish(0, 3, true)) && store.view().barren, "no samples: nothing, and it says so");
    check(store.view().files == 0 && store.view().looked, "none counted"); store.close();
  }
  sample(samples / "MUSIC" / "only.wav", 1); if (part == "recipes") sample(samples / "VOICES" / "second.WAV", 2);
  else { // one file, then two
    store.open(folder.string(), samples.string()); auto c = wait(wish(0, 3, false), false); check(bool(c), "one sample is enough for something"); store.close();
    sample(samples / "VOICES" / "second.WAV", 2); store.open(folder.string(), samples.string()); int n = 0; for (int r = 0; r < corpusRecipes(); ++r) n += bool(wait(wish(r, 11, false), false)); check(n == corpusRecipes(), "two are enough for any recipe"); store.close();
  }
  for (int k = 3; k < 14; ++k) sample(samples / "MUSIC" / "ANY" / ("s" + std::to_string(k) + ".wav"), k);
  { std::ofstream(samples / "MUSIC" / "broken.wav") << "RIFFnothing"; std::ofstream(samples / "MUSIC" / "s3.txt") << "note"; }
  std::string before; std::vector<fs::path> all; for (auto &e : fs::recursive_directory_iterator(samples)) if (e.is_regular_file()) all.push_back(e.path()); std::sort(all.begin(), all.end()); for (auto &p : all) before += bytes(p);
  store.open(folder.string(), samples.string());
  double fast = 0, slow = 0;
  std::shared_ptr<const CorpusCreature> first;
  if (part == "rest") { first = wait(wish(1, 101, true)); check(bool(first), "a creature"); }
  else for (int r = from; r < corpusRecipes(); r += every) {
    const std::string n = corpusRecipeName(r);
    auto time = [&](const CorpusWish &w) { const auto t = std::chrono::steady_clock::now(); auto c = wait(w, false); const double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count(); if (r != from) (w.curated ? slow : fast) += s; return c; };
    auto raw = time(wish(r, 100 + uint32_t(r), false)); check(bool(raw), n + ": bred, CURATION off");
    auto c = time(wish(r, 100 + uint32_t(r), true)); check(bool(c), n + ": bred, CURATION on"); if (!c) continue;
    c = wait(c->wish); check(c && c->whole() && c->recipe == r, n + ": whole, of its recipe"); if (!c) continue;
    if (!first) first = c;
    std::set<int> notes; float jump = 0; for (auto &z : c->zone) {
      notes.insert(z.note); check(z.frames > 2000 && z.loop <= z.frames && (c->sustains ? z.frames - z.loop > 4000 : z.loop == z.frames), n + ": a zone's shape");
      if (c->sustains) { float usual = 1; for (uint32_t i = z.loop + 1; i < z.frames; ++i) usual = std::max(usual, float(std::abs(z.pcm[i * 2] - z.pcm[i * 2 - 2]))); jump = std::max(jump, float(std::abs(z.pcm[size_t(z.loop) * 2] - z.pcm[size_t(z.frames) * 2 - 2])) / usual); }
    }
    check(notes.size() == size_t(CorpusCreature::Zones), n + ": seven notes of its own"); check(jump <= 1.2f, n + ": comes round without a click " + std::to_string(jump));
    for (int note : {c->middle - 9, c->middle, c->middle + 8}) {
      const auto o = play(c, note, 3, 12); float top = 0; bool fine = true; for (float v : o) { fine &= std::isfinite(v); top = std::max(top, std::fabs(v)); }
      check(fine && top > .02f && top <= 1.1f, n + ": heard, never too loud " + std::to_string(top));
      check(c->sustains ? rms(o, 2, 2.9) > .01f : rms(o, 0, 1) > .003f, n + ": holds its note, or strikes it");
      check(rms(o, 11.5, 12) < (c->sustains ? 1e-3f : .02f), n + ": let go, it ends");
    }
    check(rms(play(c, c->middle, .5, 1.5, 30), 0, 1.5) < .6f * rms(play(c, c->middle, .5, 1.5, 120), 0, 1.5), n + ": softer when played softly");
  }
  if (part != "rest") { std::printf("CURATION off %.2f s, on %.2f s\n", fast, slow); check(fast < slow, "off is faster"); }
  if (part == "recipes") { first.reset(); store.close(); fs::remove_all(root); std::printf(failures ? "%d failures\n" : "corpus: all good\n", failures); return failures ? 1 : 0; }
  { // many notes at once: bounded
    CorpusVoices v(first, 64); for (int i = 0; i < 40; ++i) v.note(i * 7, 44100, 50 + i % 20, 120); float b[64], top = 0; for (int i = 0; i < 400; ++i) { v.block(b); for (float x : b) top = std::max(top, std::fabs(x)); check(v.active() <= CorpusVoices::Voices + 4 + 40, "no more than it has"); } check(std::isfinite(top) && top < 6, "forty notes: no runaway");
    v.release(); for (int i = 0; i < 20000 && v.active(); ++i) v.block(b); check(!v.active(), "all let go: silent"); }
  { // breeding: one part anew, the rest inherited; the brood's others
    const int r = 2; auto p = wait(wish(r, 77, false)); check(bool(p), "a parent"); CorpusWish w = wish(r, 78, false); w.parent = p->key; w.locks = 0b101; auto c = wait(w); check(c && c->part[0].file == p->part[0].file && c->part[2].file == p->part[2].file && c->part[0].index == p->part[0].index, "locked parts are inherited");
    int moved = 0; for (uint32_t s = 80; s < 86; ++s) { w.seed = s; if (auto q = wait(w, false)) moved += q->part[1].file != p->part[1].file || q->part[1].index != p->part[1].index; } check(moved > 2, "the free one is drawn anew");
    CorpusWish a = wish(r, 500, true); auto x = wait(a); a.pick = 1; const auto t = std::chrono::steady_clock::now(); auto y = wait(a, false); check(y && std::chrono::duration<double>(std::chrono::steady_clock::now() - t).count() < .5, "the brood's second is there at once"); check(x && y && (x->part[0].file != y->part[0].file || x->part[1].file != y->part[1].file || x->seed != y->seed), "and is another"); }
  // a session holds two, one not finished yet; then everything it came from is gone
  const CorpusWish late = wish(5, 901, true); auto soon = wait(late, false); check(bool(soon), "one more"); check(store.keep({first->key, late.key(), 0}), "kept"); soon = wait(late); std::this_thread::sleep_for(std::chrono::milliseconds(300));
  for (int i = 0; i < 20000 && store.view().measured < store.view().files; ++i) std::this_thread::sleep_for(std::chrono::milliseconds(1));
  const auto pcm = first->zone[3].pcm; const auto fw = first->wish; const auto latePcm = soon->zone[6].pcm; first.reset(); soon.reset(); store.close();
  int kept = 0; uintmax_t size = 0; for (auto &e : fs::directory_iterator(folder / "CREATURES")) { ++kept; size += e.file_size(); } check(kept == 2, "two in CREATURES"); std::printf("a creature on the card: %.1f MB\n", double(size) / kept / 1e6);
  std::string after; for (auto &p : all) after += bytes(p); check(before == after, "the samples as they were, every byte"); check(size_t(std::distance(fs::recursive_directory_iterator(samples), fs::recursive_directory_iterator())) == all.size() + 3, "nothing added beside them");
  { // measured once: the next start reads what it wrote
    const auto was = bytes(folder / "MEASURED"); check(was.size() > 1000, "measurements on the card"); const auto t = std::chrono::steady_clock::now(); store.open(folder.string(), samples.string()); while (store.view().measured < int(all.size()) - 1 && std::chrono::steady_clock::now() - t < std::chrono::seconds(20)) std::this_thread::sleep_for(std::chrono::milliseconds(2));
    check(store.view().files == int(all.size()) - 1 && bytes(folder / "MEASURED") == was, "a second start measures nothing again"); store.close(); int left = 0; for (auto &e : fs::directory_iterator(folder / "PASSING")) { (void)e; ++left; } check(!left, "and PASSING is empty"); }
  { std::ofstream(folder / "MEASURED", std::ios::app | std::ios::binary) << "torn"; }
  fs::remove_all(samples / "MUSIC"); fs::remove_all(samples / "VOICES");
  store.open(folder.string(), samples.string()); auto back = wait(fw); check(back && back->zone[3].pcm == pcm, "the samples gone, the same creature to the bit"); auto two = wait(late); check(two && two->zone[6].pcm == latePcm, "and the one that was not finished when it was kept");
  { const auto f = folder / "CREATURES" / fs::directory_iterator(folder / "CREATURES")->path().filename(); check(fs::exists(f), "still there"); } back.reset(); two.reset(); store.close();
  { // a damaged file is no creature
    for (auto &e : fs::directory_iterator(folder / "CREATURES")) fs::resize_file(e.path(), 5000); store.open(folder.string(), samples.string()); check(!wait(fw), "a damaged one is not played"); store.close(); }
  fs::remove_all(root); std::printf(failures ? "%d failures\n" : "corpus: all good\n", failures); return failures ? 1 : 0;
}
