// SPDX-License-Identifier: GPL-3.0-or-later
// SEANCE's found sounds (seance_found.hpp).
#include "seance_found.hpp"
#include "granola_dsp.hpp"
#include "granola_mangler.hpp"
#include "seance_electron.hpp"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <sstream>
namespace amalthea::seance_make {
Speech listen(const Found &f) {
  Speech o; if (!f.sound) return o; const auto &p = f.sound->pcm; const int n = f.sound->frames; constexpr int H = 220; float top = 1e-5f; std::vector<float> diff; for (int i = 0; i + H < n; i += H) { double e = 0, h = 0; float was = 0; for (int k = 0; k < H; ++k) { const float x = (p[size_t(i + k) * 2] + p[size_t(i + k) * 2 + 1]) / 65536.f; e += double(x) * x; if (k) h += double(x - was) * (x - was); was = x; } o.env.push_back(float(std::sqrt(e / H))); diff.push_back(float(h / std::max(1e-9, e))); top = std::max(top, o.env.back()); } for (float &x : o.env) x /= top;
  for (size_t i = 0; i < diff.size();) { if (diff[i] < .22f || o.env[i] < .012f) { ++i; continue; } size_t j = i; while (j < diff.size() && diff[j] >= .16f && o.env[j] >= .008f) ++j; const float a = float(i) / 200, b = float(j) / 200; if (b - a >= .02f && b - a <= .22f) o.hisses.push_back({std::max(0.f, a - .003f), b + .004f}); i = j + 1; }
  harvest::Pcm q; q.rate = 44100; q.channels = 2; q.data = p; const auto fr = harvest::analyseFrames(harvest::resample(q, -1, harvest::AnalysisRate)); const int N = fr.count(); float loudest = 1e-6f; for (float x : fr.rms) loudest = std::max(loudest, x); auto voiced = [&](int k) { return fr.pitchHz[size_t(k)] > 65 && fr.pitchHz[size_t(k)] < 480 && fr.harmonicity[size_t(k)] > .4f && fr.rms[size_t(k)] > loudest * .06f; };
  for (int k = 0; k < N;) { if (!voiced(k)) { ++k; continue; } int j = k; float lo = fr.pitchHz[size_t(k)], hi = lo; double sum = 0; while (j < N && voiced(j)) { const float z = fr.pitchHz[size_t(j)], l = std::min(lo, z), h = std::max(hi, z); if (1200 * std::log2(h / l) > 90) break; lo = l; hi = h; sum += z; ++j; } if (j - k >= 4) { o.vowels.push_back({float(k * fr.hop), float(j * fr.hop)}); o.vowelHz.push_back(float(sum / (j - k))); } k = std::max(j, k + 1); }
  for (size_t k = 4; k + 4 < o.env.size(); ++k) { bool peak = o.env[k] > .12f; for (size_t j = k - 4; j <= k + 4; ++j) peak &= o.env[j] <= o.env[k]; if (peak && (o.beats.empty() || float(k) / 200 - o.beats.back() > .11f)) o.beats.push_back(float(k) / 200); }
  for (const auto &ph : f.phrases) { std::vector<float> hz; double e = 0, c = 0; int m = 0; for (int k = fr.index(ph.from); k < N && k * fr.hop < ph.to; ++k) { e += double(fr.rms[size_t(k)]) * fr.rms[size_t(k)]; c += fr.centroid[size_t(k)]; ++m; if (voiced(k)) hz.push_back(fr.pitchHz[size_t(k)]); } float end = 0; for (size_t v = 0; v < o.vowels.size(); ++v) if (o.vowels[v].from >= ph.to - 1.1f && o.vowels[v].to <= ph.to + .05f) end = o.vowelHz[v]; std::sort(hz.begin(), hz.end()); o.endHz.push_back(end); o.midHz.push_back(hz.empty() ? 160 : hz[hz.size() / 2]); o.loud.push_back(10 * std::log10(float(e / std::max(1, m)) + 1e-9f)); o.bright.push_back(float(c / std::max(1, m))); }
  return o; }
std::shared_ptr<const SeanceSound> openedBy(const SeanceSound &place, const Speech &sp, const std::vector<Cue> &cues, float seconds, float close, float closeLast, bool inside, uint32_t seed) {
  Dice d(seed); const int n = std::max(4410, int(seconds * 44100)), m = place.frames; std::vector<float> x(size_t(n) * 2, 0.f), want(size_t(n / 220 + 2), 0.f); for (const auto &c : cues) for (float t = 0; t < c.q.to - c.q.from; t += .005f) { const size_t k = size_t((c.at + t) * 44100 / 220); if (k < want.size()) want[k] = std::max(want[k], sp.at(c.q.from + t)); }
  const int lap = std::min(44100, m / 4); int from = d.below(std::max(1, m / 2)); float g = 0, quiet = 0; if (m < 4410) return asSound(x, place.set, "OPENED"); int64_t at = from; auto read = [&](int64_t i, int c) { return place.pcm[size_t(i) * 2 + size_t(c)] / 32768.f; };
  for (int i = 0; i < n; ++i) { const float v = want[size_t(i / 220)]; bool open = v > .125f; if (inside) { quiet = open ? 0 : quiet + 1.f / 44100; open = quiet > .12f; } const float slow = close + (closeLast - close) * float(i) / n; g += ((open ? 1.f : 0.f) - g) * (open ? 1.f / 350 : 1 / (44100 * slow * .35f)); if (at >= m) at = lap; const int64_t left = m - at; for (int c = 0; c < 2; ++c) { float y = read(at, c); if (left <= lap) { const float z = 1 - float(left) / lap; y = y * std::sqrt(1 - z) + read(std::min<int64_t>(m - 1, lap - left), c) * std::sqrt(z); } x[size_t(i) * 2 + size_t(c)] = y * g; } ++at; }
  return asSound(x, place.set, "OPENED"); }
const char *manglingName(int k) { static const char *n[] = {"SPLICED", "STUTTER", "SCATTERED", "TURNED", "WORN DOWN", "ECHOES", "LOOP"}; return n[std::clamp(k, 0, Manglings - 1)]; }
std::shared_ptr<const SeanceSound> mangled(const SeanceSound &on, int kind, uint32_t seed, float seconds, int scale, const std::vector<Span> &spans, float least) {
  Dice d(seed ^ 0x6d616e67u); const auto body = granolaFromFrames(samplesOf(on), 44100, on.name); const int n = std::max(4410, int(seconds * 44100)); std::vector<float> x(size_t(n) * 2, 0.f); if (!body || body->frames < 4410) return asSound(x, on.set, manglingName(kind));
  Mangler m; m.reset(body.get()); ManglerControls c; c.playing = true; c.seed = d.next() | 1u; c.minLoop = std::clamp(least, .03f, 1.f); for (int h : granolaHarmonyIntervals(scale)) if (c.harmonyCount < 8) c.harmony[size_t(c.harmonyCount++)] = int8_t(h);
  const float len = float(body->frames) / 44100; float want = 1; auto lengthOf = [&](float s) { float lo = 0, hi = 1; for (int k = 0; k < 18; ++k) { const float mid = (lo + hi) * .5f; (granolaMangleLengthSeconds(mid) < s ? lo : hi) = mid; } return hi; };
  auto turn = [&](bool all) {   // where it reads, how long, in which order, and what breaks it
    if (all || d.chance(.6f)) { if (!spans.empty() && d.chance(.85f)) { const auto &q = d.of(spans); c.position = std::clamp(q.from / len, 0.f, .98f); want = std::max(least, q.to - q.from); } else { c.position = d.u(0, .92f); want = d.ex(.25f, std::max(.5f, std::min(6.f, len * .5f))); } m.restart(); }
    switch (kind) {
    case MgSpliced: c.splice = d.u(.2f, .75f); c.glitch = d.u(0, .22f); c.travel = d.of(std::vector<float>{.5f, .5f, .56f, .62f}); break;
    case MgStutter: c.splice = d.u(0, .3f); c.glitch = d.u(.4f, .85f); want = std::min(want, 1.6f); c.travel = .5f; break;
    case MgScatter: c.splice = d.u(.4f, 1); c.direction = 1; c.glitch = d.u(.05f, .35f); c.travel = d.u(.5f, .7f); break;
    case MgTurned: c.direction = d.of(std::vector<float>{.34f, .67f}); c.splice = d.u(0, .4f); c.glitch = d.u(0, .15f); break;
    case MgWorn: c.crush = std::clamp(c.crush + d.u(.02f, .14f), .1f, .62f); c.splice = d.u(0, .4f); c.glitch = d.u(.05f, .3f); break;
    case MgEchoes: c.echo = d.u(.35f, .8f); c.echoTime = d.of(std::vector<float>{.2f, .35f, .5f, .65f}); c.splice = d.u(0, .5f); c.glitch = d.u(0, .2f); break;
    default: c.splice = c.glitch = 0; c.travel = d.of(std::vector<float>{.5f, .5f, .53f}); break; }
    c.length = lengthOf(want); if (kind != MgLoop && (all || d.chance(.2f))) c.voices = d.chance(.65f) ? 1 : 2 + d.below(2); c.width = d.u(.3f, .9f);
    if (kind == MgSpliced || kind == MgScatter || kind == MgStutter) c.semis = d.chance(.7f) ? 0 : d.of(std::vector<int>{-12, -12, 12, 7, -5, 5}); };   // (at once, never sliding)
  turn(true); double next = d.ex(2, 7); std::vector<int> stops; const float rests = kind == MgLoop ? 0 : d.chance(.5f) ? .25f : 0;
  for (int at = 0; at < n; at += 128) { if (at / 44100. > next) { const bool was = c.playing; c.playing = !(was && d.chance(rests)); if (c.playing) turn(d.chance(.25f)); next = at / 44100. + (c.playing ? d.ex(1.2f, 7) : d.u(.3f, 1.4f)); } m.render(x.data() + size_t(at) * 2, std::min(128, n - at), c); }
  for (int i = 0; i < 441 && i < n; ++i) for (int k = 0; k < 2; ++k) { x[size_t(i * 2 + k)] *= float(i) / 441; x[size_t((n - 1 - i) * 2 + k)] *= float(i) / 441; } return asSound(x, on.set, manglingName(kind));
}
// ================ what is worth having in a stretch of a recording
bool cutFound(const harvest::Pcm &p, const std::string &kind, double want, harvest::Rng &rng, Found &f, std::vector<int16_t> &b, std::string &why) {
  using namespace harvest; const auto no = [&](const char *w) { why = w; return false; }; want = std::clamp(want, .3, 50.);
  const auto mono = resample(p, -1, AnalysisRate); const double all = double(mono.size()) / AnalysisRate; if (all < (kind == "shot" ? .3 : 4)) return no("too short"); const auto fr = analyseFrames(mono); const auto on = detectOnsets(fr.flux, fr.hop);
  double from = 0, to = 0; std::vector<Phrase> phrases, words;
  // what is said, breath by breath: from one pause to another, in order, none over another
  auto breaths = [&](double pause, double least, double most) { double step = .01; const auto mask = voiceActivity(mono, step); std::vector<Phrase> o; const size_t gap = size_t(pause / step); size_t i = 0; while (i < mask.size()) { if (!mask[i]) { ++i; continue; } size_t j = i, q = 0; for (size_t k = i; k < mask.size() && q < gap; ++k) if (mask[k]) { j = k; q = 0; } else ++q; Phrase p; p.start = std::max(0., double(i) * step - .05); p.end = double(j + 1) * step + .07; if (!o.empty() && p.start < o.back().end) p.start = o.back().end; if (!o.empty() && o.back().end - o.back().start < least && p.start - o.back().end < 1 && p.end - o.back().start <= most) o.back().end = p.end; else o.push_back(p); i = j + 1 + gap; } o.erase(std::remove_if(o.begin(), o.end(), [&](const Phrase &q) { return q.end - q.start < least * .6 || q.end - q.start > most; }), o.end()); return o; };
  if (kind == "voice") {
    phrases = speechPhrases(mono, fr, VoiceLength::Sentence, rng); if (phrases.size() < 3) return no("no speech with pauses in it"); phrases = breaths(.24, 1, 9); words = breaths(.07, .16, 1.3); if (phrases.size() < 4) return no("no pauses to cut at");
    size_t best = 0; double score = -1; for (size_t a = 0; a < phrases.size(); ++a) { double end = phrases[a].end; int n = 0; for (size_t b = a; b < phrases.size() && phrases[b].end - phrases[a].start <= want; ++b) { end = std::max(end, phrases[b].end); ++n; } const double s = std::min(1., (end - phrases[a].start) / want) * (.6 + .4 * rng.uniform()) * (n > 1 ? 1 : .3); if (s > score) { score = s; best = a; } }
    from = phrases[best].start; for (const auto &q : phrases) if (q.start >= from && q.end - from <= want) to = std::max(to, q.end); if (to - from < std::min(3., want * .4)) return no("too little speech");
    const auto d = aggregate(fr, fr.index(from), fr.index(to), {}, to - from); if (d.rmsDB < -46) return no("speech too faint"); if (speechLikelihood(fr, fr.index(from), fr.index(to)) < .35) return no("not speech");
  } else if (kind == "shot") {
    auto r = oneShotRegions(mono, fr, on, .25, want); const int k = drawRegion(r, {}, rng); if (k < 0) return no("no single stroke"); from = r[size_t(k)].start; to = r[size_t(k)].end;
  } else if (kind == "place") {   // a stretch as it is: heard, not broken, no music
    std::vector<double> w; std::vector<double> at; std::string nope = "nothing to hear"; const double len = std::min(want, all - 1); for (int k = 0; k < 24; ++k) { const double a = .5 + rng.uniform() * std::max(0., all - len - 1); const int i = fr.index(a), j = fr.index(a + len); std::vector<double> o; for (double t : on) if (t >= a && t < a + len) o.push_back(t - a); const auto d = aggregate(fr, i, j, o, len); double s = 1; if (d.rmsDB < -52 || d.silence > .5) s = 0; if (d.rhythmicity > .5) { s = 0; nope = "music"; } if (d.voiced > .75 && d.harmonicity > .6 && d.pitchStability > .6) { s = 0; nope = "music"; } s *= .4 + std::min(1., d.dynamicRange / 25) + std::min(.6, d.timbralChange); w.push_back(s); at.push_back(a); }
    const int k = rng.weighted(w); if (k < 0) return no(nope.c_str()); from = at[size_t(k)]; to = from + len;
  } else {
    int ch = -1; for (int k = 0; k < int(Character::Count); ++k) { std::string n = characterName(Character(k)); std::transform(n.begin(), n.end(), n.begin(), [](unsigned char q) { return char(std::tolower(q)); }); if (n == kind) ch = k; } if (ch < 0) return no("no such kind"); MusicSettings m; m.character = Character(ch); m.maxSeconds = want; m.minSeconds = std::max(1., want * .4); auto r = musicRegions(fr, on, all, m, rng); const int k = drawRegion(r, {}, rng); if (k < 0) return no("none of that character"); from = r[size_t(k)].start; to = r[size_t(k)].end; }
  auto x = renderRegion(p, from, to, kind == "shot" ? .002 : .02, kind == "shot" ? .02 : .05); if (x.size() < 8820) return no("too short"); size_t loud = 0; for (float q : x) loud += std::fabs(q) > .885f; if (double(loud) / double(x.size()) > .004) return no("overdriven");
  b.resize(x.size()); for (size_t i = 0; i < x.size(); ++i) b[i] = int16_t(std::lround(std::clamp(x[i], -1.f, 1.f) * 32767));
  const double len = double(x.size() / 2) / OutputRate; f.kind = kind; f.length = float(len); f.phrases.clear(); f.words.clear(); f.onsets.clear();
  for (const auto &q : phrases) if (q.start >= from - .001 && q.end <= to + .001 && f.phrases.size() < 60) f.phrases.push_back({float(std::max(0., q.start - from)), float(std::min(len, q.end - from))});
  for (const auto &q : words) if (q.start >= from && q.end <= to && f.words.size() < 80) f.words.push_back({float(q.start - from), float(std::min(len, q.end - from))});
  for (double q : on) if (q >= from && q < to - .05 && f.onsets.size() < 300) f.onsets.push_back(float(q - from));
  return true;
}

// ================ the store
namespace {
namespace fs = std::filesystem;
constexpr int Rate = 44100;
bool isId(const std::string &s) { if (s.size() != 15 || s.compare(0, 3, "fs-")) return false; for (size_t k = 3; k < s.size(); ++k) if (!std::isdigit(static_cast<unsigned char>(s[k])) && !(s[k] >= 'a' && s[k] <= 'f')) return false; return true; }
std::string idOf(const std::string &of) { uint64_t h = 14695981039346656037ull; for (unsigned char c : of) h = (h ^ c) * 1099511628211ull; h ^= h >> 29; h *= 0xbf58476d1ce4e5b9ull; h ^= h >> 32; char b[24]; std::snprintf(b, sizeof b, "fs-%012llx", static_cast<unsigned long long>(h & 0xffffffffffffull)); return b; }
std::string oneLine(std::string s) { for (char &c : s) if (static_cast<unsigned char>(c) < 32) c = ' '; return s; }
bool parse(const fs::path &at, Found &f) {
  std::ifstream t(at); if (!t) return false; f = {}; f.id = at.stem().string(); if (!isId(f.id)) return false;
  for (std::string l; std::getline(t, l);) {
    const auto k_ = l.find(' '); if (k_ == std::string::npos) continue; const auto k = l.substr(0, k_), v = l.substr(k_ + 1); std::istringstream s(v); Span q; float x = 0;
    for (const auto &w : {std::make_pair("kind", &f.kind), std::make_pair("term", &f.term), std::make_pair("title", &f.title), std::make_pair("who", &f.who), std::make_pair("licence", &f.licence), std::make_pair("url", &f.url), std::make_pair("source", &f.source)}) if (k == w.first) *w.second = v;
    if (k == "seconds" && s >> x) f.length = x; else if (k == "phrase" && s >> q.from >> q.to) f.phrases.push_back(q); else if (k == "word" && s >> q.from >> q.to) f.words.push_back(q); else if (k == "onset" && s >> x) f.onsets.push_back(x);
  }
  if (f.kind.empty() || f.url.empty() || !(f.length > .1f && f.length <= 60)) return false;
  for (auto *v : {&f.phrases, &f.words}) v->erase(std::remove_if(v->begin(), v->end(), [&](const Span &q) { return !(q.from >= 0 && q.to <= f.length + .01f && q.to - q.from >= .05f); }), v->end());
  f.onsets.erase(std::remove_if(f.onsets.begin(), f.onsets.end(), [&](float x) { return !(x >= 0 && x < f.length); }), f.onsets.end()); return f.kind != "voice" || !f.phrases.empty();
}
bool writeWav(const fs::path &at, const std::vector<int16_t> &x, int channels) {
  std::ofstream f(at, std::ios::binary | std::ios::trunc); auto w = [&](auto v) { f.write(reinterpret_cast<const char *>(&v), sizeof v); }; const uint32_t n = uint32_t(x.size() * 2); f.write("RIFF", 4); w(uint32_t(36 + n)); f.write("WAVEfmt ", 8); w(uint32_t(16)); w(uint16_t(1)); w(uint16_t(channels)); w(uint32_t(Rate)); w(uint32_t(Rate * channels * 2)); w(uint16_t(channels * 2)); w(uint16_t(16)); f.write("data", 4); w(n);
  f.write(reinterpret_cast<const char *>(x.data()), std::streamsize(n)); f.close(); return bool(f);
}
void line(const std::string &file, const std::string &text) { std::ofstream f(file, std::ios::app); f << text << '\n'; }
}
bool foundFits(const Slot &s, const Found &f) {
  if (f.kind != s.kind || f.length < (f.kind == "shot" ? .2f : std::min(4.f, s.seconds * .35f))) return false; if (f.kind == "shot" && f.length > s.seconds + .5f) return false;
  const std::string terms = s.terms; for (size_t a = 0; a <= terms.size();) { const size_t b = std::min(terms.find('|', a), terms.size()); if (terms.compare(a, b - a, f.term) == 0) return true; a = b + 1; } return false;
}
std::string foundLicence(const std::string &a) {
  if (a.find("/zero/") != std::string::npos) return "CC0"; const size_t k = a.find("/licenses/by/"); if (k == std::string::npos) return "public domain"; std::string n; for (size_t i = k + 13; i < a.size() && (std::isdigit(static_cast<unsigned char>(a[i])) || a[i] == '.'); ++i) n += a[i]; return "CC BY " + n; }
std::string foundCredit(const Found &f) { return "\"" + f.title + "\", " + f.who + ", " + foundLicence(f.licence) + (f.licence.empty() ? "" : " (" + f.licence + ")") + ", " + f.url + ". An excerpt, changed."; }
FoundStore &foundStore() { static FoundStore s; return s; }
void FoundStore::place(const std::string &p) { std::lock_guard<std::mutex> l(m); if (p == folder) return; folder = p; seen = false; all = std::make_shared<const List>(); played.clear(); taken.clear(); plays = 0; ++count; }
std::string FoundStore::place() const { std::lock_guard<std::mutex> l(m); return folder; }
bool FoundStore::known() const { std::lock_guard<std::mutex> l(m); return seen; }
std::shared_ptr<const FoundStore::List> FoundStore::list() const { std::lock_guard<std::mutex> l(m); return all; }
uint64_t FoundStore::serial() const { std::lock_guard<std::mutex> l(m); return count; }
std::shared_ptr<const Found> FoundStore::named(const std::string &id) const { const auto v = list(); for (const auto &f : *v) if (f->id == id) return f; return nullptr; }
bool FoundStore::fresh(const std::string &id) const { std::lock_guard<std::mutex> l(m); return !played.count(id); }
bool FoundStore::had(const std::string &s) const { std::lock_guard<std::mutex> l(m); return taken.count(s) > 0; }
void FoundStore::hold(const std::string &id) { std::lock_guard<std::mutex> l(m); held.insert(id); }
void FoundStore::read() {
  const auto at = place(); if (at.empty()) return; auto v = std::make_shared<List>(); std::map<std::string, int> when; std::set<std::string> had_; int n = 0; std::error_code e; std::vector<fs::path> files; for (fs::directory_iterator i(at, e), none; !e && i != none; i.increment(e)) files.push_back(i->path());
  for (const auto &p : files) { if (p.extension() == ".new" && isId(p.stem().stem().string())) { std::error_code x; fs::remove(p, x); continue; } if (p.extension() != ".txt" || !isId(p.stem().string())) continue;   // (.new: left by a power cut)
    auto f = std::make_shared<Found>(); auto wav = p; wav.replace_extension(".wav"); std::error_code x; const auto size = fs::file_size(wav, x); if (x || size < 4000 || !parse(p, *f)) continue; f->bytes = (long long)size; had_.insert(f->source); v->push_back(f); }
  std::sort(v->begin(), v->end(), [](const auto &a, const auto &b) { return a->id < b->id; });
  { std::ifstream t(at + "/taken"); for (std::string s; std::getline(t, s);) if (!s.empty()) had_.insert(s); } { std::ifstream t(at + "/played"); for (std::string s; std::getline(t, s);) if (isId(s)) when[s] = ++n; }
  if (n > 2000) { std::vector<std::pair<int, std::string>> o; for (const auto &w : when) o.push_back({w.second, w.first}); std::sort(o.begin(), o.end()); { std::ofstream t(at + "/played.new", std::ios::trunc); for (const auto &w : o) t << w.second << '\n'; } fs::rename(at + "/played.new", at + "/played", e); }
  std::lock_guard<std::mutex> l(m); if (folder != at) return; all = v; played = std::move(when); taken = std::move(had_); plays = n; seen = true; ++count;
}
std::shared_ptr<const SeanceSound> FoundStore::load(const std::string &id, const std::string &slot) {
  const auto at = place(); if (at.empty() || !isId(id)) return nullptr; auto f = std::make_shared<Found>(); std::vector<float> x; int rate = 0; std::string why;
  if (!parse(at + "/" + id + ".txt", *f) || !harvest::readWav(at + "/" + id + ".wav", x, rate, why) || rate != Rate || x.size() < 8820 || x.size() > size_t(61) * Rate * 2) {
    std::lock_guard<std::mutex> l(m); if (folder == at) { auto v = std::make_shared<List>(*all); const auto n = v->size(); v->erase(std::remove_if(v->begin(), v->end(), [&](const auto &q) { return q->id == id; }), v->end()); if (v->size() != n) { all = v; ++count; } } return nullptr; }   // (then it is not there, and the page says so)
  f->slot = slot; auto s = std::make_shared<SeanceSound>(*asSound(x, slot, slot)); x = {}; s->pitch = 0; s->electronic = false; f->length = float(s->frames) / Rate;
  for (auto *v : {&f->phrases, &f->words}) for (auto &q : *v) q.to = std::min(q.to, f->length);
  if (f->kind == "voice") { auto g = *f; g.sound = s; f->speech = std::make_shared<const Speech>(listen(g)); } s->found = f;
  bool again; { std::lock_guard<std::mutex> l(m); auto &n = played[id]; again = n && n == plays; if (!again) n = ++plays; held.insert(id); } if (!again) line(at + "/played", id); return s;
}
bool FoundStore::keep(Found &f, const std::vector<int16_t> &x, std::string &why) {
  const auto at = place(); if (at.empty()) { why = "NO SD CARD"; return false; } std::error_code e; fs::create_directories(at, e); char from[32]; std::snprintf(from, sizeof from, "%zu", x.size()); uint64_t sum = 0; for (size_t i = 0; i < x.size(); i += 97) sum = sum * 31 + uint16_t(x[i]); f.id = idOf(f.source + "|" + f.kind + "|" + from + "|" + std::to_string(sum)); const std::string to = at + "/" + f.id;
  bool one = true; for (size_t i = 0; one && i + 1 < x.size(); i += 2) one = x[i] == x[i + 1]; std::vector<int16_t> half; if (one) { half.reserve(x.size() / 2); for (size_t i = 0; i < x.size(); i += 2) half.push_back(x[i]); }   // (most voices are in the middle: half the room)
  const auto gone = [&] { for (const char *n : {".wav.new", ".txt.new"}) fs::remove(to + n, e); why = "SD CARD FULL OR GONE"; return false; };
  if (!writeWav(to + ".wav.new", one ? half : x, one ? 1 : 2)) return gone();
  { std::ofstream t(to + ".txt.new", std::ios::trunc); t << "title " << oneLine(f.title) << "\nwho " << oneLine(f.who) << "\nlicence " << oneLine(f.licence) << "\nurl " << oneLine(f.url) << "\nsource " << oneLine(f.source) << "\nkind " << f.kind << "\nterm " << oneLine(f.term) << "\nseconds " << f.length << '\n'; for (const auto &q : f.phrases) t << "phrase " << q.from << ' ' << q.to << '\n'; for (const auto &q : f.words) t << "word " << q.from << ' ' << q.to << '\n'; for (float q : f.onsets) t << "onset " << q << '\n'; t.close(); if (!t) return gone(); }
  fs::rename(to + ".wav.new", to + ".wav", e); if (e) return gone(); fs::rename(to + ".txt.new", to + ".txt", e); if (e) { fs::remove(to + ".wav", e); return gone(); } line(at + "/taken", f.source);
  auto g = std::make_shared<Found>(f); g->sound = nullptr; g->bytes = 44 + (long long)(one ? half.size() : x.size()) * 2; std::lock_guard<std::mutex> l(m); if (folder != at) return true; auto v = std::make_shared<List>(*all); v->erase(std::remove_if(v->begin(), v->end(), [&](const auto &q) { return q->id == g->id; }), v->end()); v->push_back(g); all = v; taken.insert(f.source); ++count; return true;
}
bool FoundStore::room(const std::set<std::string> &spare) {
  const auto at = place(); if (at.empty()) return false; constexpr long long One = 10ll << 20;
  for (int guard = 0; guard < 2 * MostSounds; ++guard) {
    const auto v = list(); long long all_ = 0; for (const auto &f : *v) all_ += f->bytes; std::error_code e; const auto s = fs::space(at, e); const bool tight = !e && (long long)s.available < LeastFree + One; if (!tight && all_ + One <= MostBytes && int(v->size()) < MostSounds) return true;
    std::shared_ptr<const Found> out; { std::lock_guard<std::mutex> l(m); int least = 1 << 30; for (const auto &f : *v) { const auto p = played.find(f->id); if (p == played.end() || spare.count(f->id) || held.count(f->id) || p->second >= least) continue; least = p->second; out = f; } if (!out) return false; auto w = std::make_shared<List>(*v); w->erase(std::find(w->begin(), w->end(), out)); all = w; ++count; }
    for (const char *n : {".txt", ".wav"}) fs::remove(at + "/" + out->id + n, e); }
  return false;
}
std::vector<std::shared_ptr<const Found>> FoundStore::choose(const std::vector<Slot> &slots, uint32_t seed) const {
  const auto v = list(); std::map<std::string, int> when; { std::lock_guard<std::mutex> l(m); when = played; } Dice d(seed); std::vector<std::vector<std::shared_ptr<const Found>>> may(slots.size());
  for (size_t k = 0; k < slots.size(); ++k) { std::vector<std::pair<float, std::shared_ptr<const Found>>> o; for (const auto &f : *v) if (foundFits(slots[k], *f)) { const auto p = when.find(f->id); o.push_back({(p == when.end() ? 0.f : float(p->second)) + d.u(0, 2), f}); } std::sort(o.begin(), o.end(), [](const auto &a, const auto &b) { return a.first < b.first; }); for (auto &q : o) may[k].push_back(q.second); if (may[k].empty() && slots[k].must) return {}; }
  std::vector<size_t> order; for (size_t k = 0; k < slots.size(); ++k) order.push_back(k); std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) { return slots[a].must != slots[b].must ? slots[a].must : may[a].size() < may[b].size(); });
  std::vector<std::shared_ptr<const Found>> got(slots.size()); int tries = 0; std::function<bool(size_t)> go = [&](size_t i) { if (i == order.size()) return true; if (++tries > 4000) return false; const size_t k = order[i]; for (const auto &f : may[k]) { bool other = true; for (const auto &g : got) other &= !g || (g != f && g->source != f->source); if (!other) continue; got[k] = f; if (go(i + 1)) return true; got[k] = nullptr; } return slots[k].must ? false : go(i + 1); };
  if (!go(0)) return {}; return got;
}
std::set<std::string> foundIn(const std::vector<std::string> &roots) {
  std::set<std::string> v; for (const auto &r : roots) { std::error_code e; int many = 0; for (fs::recursive_directory_iterator i(r, fs::directory_options::skip_permission_denied, e), none; !e && i != none && many < 2000; i.increment(e)) { std::error_code x; if (!i->is_regular_file(x) || i->path().extension() == ".wav" || i->file_size(x) > (32u << 20) || x) continue; ++many;
      std::ifstream f(i->path(), std::ios::binary); for (std::string l; std::getline(f, l);) for (size_t k = l.find("fs-"); k != std::string::npos; k = l.find("fs-", k + 3)) if (isId(l.substr(k, 15))) v.insert(l.substr(k, 15)); } } return v;
}
}
