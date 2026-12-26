// ORCHESTRA's audio (orchestra_dsp.hpp).
//
// Time is counted in whole frames. A bar is a whole number of them, a loop a whole number of bars, and every block is
// cut at the bar line, so a loop starts, stops and repeats on the frame. Nothing is resampled: a loop is played frame
// for frame as it was recorded.
#include "orchestra_dsp.hpp"
#include "core.hpp"
#include "dj_filter.hpp"
#include "effects.hpp"
#include "orchestra_bank.hpp"
#include "fx_audio.hpp"
#include "parliament_dsp.hpp"
#include "speakers.hpp"
#include "studio_recorder.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <mutex>
#include <thread>
namespace amalthea {
namespace {
constexpr int Rate = 44100;
constexpr int64_t Never = OrchestraStream::Never;
constexpr int64_t LoopRoll = 2205, ClientRoll = 6615;   // frames from PLAY to the first bar line: loops alone; an appliance too
constexpr int64_t ClientLead = 2646;     // an appliance hears of its start at least this long before the bar it starts on
constexpr int64_t LastCall = 128;        // An appliance keeps its own time, and a bar here is rounded to whole frames: its next first note can
                                         // fall a few frames before the bar line. It is let go this long before a take's last one, so nothing begins there.
constexpr float TailFloor = 3.2e-4f;     // -70 dB: a tail below it for half a second has ended
constexpr int Fade = 441;                // 10 ms: what stops where nothing rings
constexpr int ThrowFrames = 11025;       // the REVERB takes in the last quarter second of a loop cut short

struct FlushDenormals {
#if defined(__aarch64__)
  uint64_t previous = 0;
  FlushDenormals() { asm volatile("mrs %0, fpcr" : "=r"(previous)); uint64_t v = previous | (uint64_t(1) << 24); asm volatile("msr fpcr, %0" ::"r"(v)); }
  ~FlushDenormals() { asm volatile("msr fpcr, %0" ::"r"(previous)); }
#endif
};
float pole(float hz) { return 1 - std::exp(-2 * 3.14159265f * hz / float(Rate)); }

// A take, made by the main thread with its memory, filled by the audio thread.
struct Take {
  enum : int { Waiting, Recording, Tail, Done, Dropped };
  uint64_t id = 0;int seat = 0, kind = PkEmpty, bars = 4, steps = 16, tempo = 120;
  int64_t frames = 0, tailMax = 0;
  std::vector<float> clean, tail;
  std::atomic<int> phase{Waiting};
  std::atomic<int64_t> at{0}, tailAt{0}, raw{0};   // (raw: the tail's frames there are; tailAt: those the loop keeps)
  std::atomic<bool> cancel{false}, letGo{false}, released{false};
  double lane = 0, delay = 0, reverb = 0;        // powers, for the seat's sends (read once Tail)
  std::array<std::atomic<uint8_t>, OrchestraWave> wave{};
  // the tail's end, as the audio thread judges it
  int64_t silent = 0;float window = 0, hush[4] = {1e9f, 1e9f, 1e9f, 1e9f};int windowAt = 0, windows = 0, closing = 0;
  double energy = 0, first = 0;int energyAt = 0, seconds = 0;bool endless = false;   // (second by second: a tail falls, a drone does not)
  uint32_t struck = 0;                           // (the notes played by hand before the tail began)
  // a loop's frames from memory, exactly as OrchestraStream makes them: the loop up to `stop`, each pass's tail after it.
  // `shut`: the frame at which its sound was found to be endless (Never: it was not): what was laid over fades there,
  // and from then on each pass only passes into the next.
  void add(int64_t from, int n, int64_t stop, int64_t shut, float *to) const {
    const int64_t have = raw.load(std::memory_order_relaxed);
    for (int i = 0; i < n; ++i) {
      const int64_t a = from + i;
      if (a < stop) { const size_t x = size_t(a % frames) * 2;const float w = a >= frames && a / frames * frames >= shut ? orchestraSeamIn(a % frames) : 1.f;to[i * 2] += clean[x] * w;to[i * 2 + 1] += clean[x + 1] * w; }
      const int64_t passes = stop / frames;
      for (int64_t p = std::max<int64_t>(0, (a - have) / frames - 1); p < passes && (p + 1) * frames <= a; ++p) {
        const int64_t t = a - (p + 1) * frames;
        if (t >= have) continue;
        const float w = a < shut ? 1.f : (p + 1) * frames >= shut ? orchestraSeamOut(t) : std::max(0.f, 1 - float(a - shut) / float(OrchestraSeam));
        to[i * 2] += tail[size_t(t * 2)] * w;to[i * 2 + 1] += tail[size_t(t * 2 + 1)] * w;
      }
    }
  }
};

struct SeatPatch { uint64_t loop = 0;bool playing = false;float gain = 1, pan = 0, delay = 0, reverb = 0;uint8_t out = 0;OrchestraRoom room;OrchestraPlay play;const OrchestraRam *ram = nullptr;int bars = 1, steps = 16;int64_t measure = 0, grid = 0, recorded = 0;OrchestraRatio rate; };   // (grid, 0: the session's bar; recorded: Scene's)
struct Patch {
  int seats = 0;std::array<SeatPatch, OrchestraSeatsMax> seat{};
  int64_t bar = 88200;GranolaFx fx;float clarity = .6f;
  std::array<OrchestraState::Client, ParliamentKinds> client{};
  uint64_t epoch = 0, serial = 0;bool relay = false;
};
} // namespace

struct OrchestraAudio::Impl {
  explicit Impl(ParliamentAudio &b) : booth(b) {}
  ParliamentAudio &booth;
  OrchestraDeck deck;OrchestraBank bank;
  std::mutex pendingMutex;Patch pending;bool fresh = false;
  std::atomic<FxAudio *> network{nullptr};std::atomic<StudioRecorder *> recorder{nullptr};

  // ---------------------------------------------------------------- the audio thread's
  Patch patch;
  static constexpr int Takes = 6;
  std::array<std::atomic<Take *>, Takes> take{};
  struct Voice {
    OrchestraStream *stream = nullptr, *next = nullptr;Take *take = nullptr;
    uint64_t id = 0;int64_t at = 0, stop = Never, frames = 1, tail = 0, shut = Never;   // (shut: Take::add)
    float gain = 1, scale = 1;bool fading = false, leaving = false;   // (scale: how far a FADE had come when it was stopped)
    bool on() const { return stream || take; }
  };
  struct Strip { Voice now;std::array<Voice, 3> old;float gain = 1, pan = 0, low = 0, mid = 0, l1[2]{}, l2[2]{}, ic1[2]{}, ic2[2]{};float meter = 0;uint64_t over = 0;bool sounded = false, played = false;
    // the playheads, when the loop is not simply played: they are heard (wet) in place of `now`, which goes on underneath
    // (out: those let go, closing)
    OrchestraHeads heads, out;OrchestraPlay play;const OrchestraRam *ram = nullptr;float wet = 0, fade = 1, outGain = 1;bool falling = false, through = false;
    int64_t shift = 0;OrchestraRatio fitted{0, 0}; };   // (played: a voice was heard in this block, ended since or not)
  std::array<Strip, OrchestraSeatsMax> strip{};
  std::atomic<uint64_t> adopted{0};
  int64_t clock = 0, line = 0, barFrames = 88200;int64_t bars = 0;int waited = 0;bool running = false;
  std::array<bool, ParliamentKinds> gate{};
  std::array<uint32_t, ParliamentKinds> closed{};        // the start each appliance has already played out
  std::array<int64_t, ParliamentKinds> since{};std::array<uint32_t, ParliamentKinds> known{};
  std::array<bool, ParliamentKinds> shut{};              // an appliance that rang on without end, let go with its take's tail (until it is played or opened again)
  std::array<int, ParliamentKinds> seated{};
  std::array<int, ParliamentKinds> last{};               // the seat each last played into
  std::array<int64_t, ParliamentKinds> ringing{};std::array<int, ParliamentKinds> hush{};std::array<float, ParliamentKinds> clientGain{};
  uint32_t dropouts = 0;
  float loops[OrchestraSeatsMax][512], lane[OrchestraSeatsMax][512];
  float boothLane[ParliamentKinds][512], boothDelay[ParliamentKinds][512], boothReverb[ParliamentKinds][512];
  float delayBus[512]{}, reverbBus[512]{}, throwBus[512]{};
  int ranFrames = 0;
  EffectBuses buses{false};GranolaFx fxSeen;bool fxConfigured = false;
  float compEnvelope = 0, limitGain = 1, level = 0, ride = 1, side1 = 0, side2 = 0, sendLow[4]{};
  SpeakerTracks spread;DjPartFilter dj;

  std::mutex reportMutex;
  struct Report { double beat = 0;bool running = false;std::array<float, OrchestraSeatsMax> meter{}, position{};std::array<uint8_t, OrchestraSeatsMax> heard{};uint32_t dropouts = 0;std::array<std::array<OrchestraState::Head, OrchestraHeads::Shown>, OrchestraSeatsMax> heads{}; } rep;

  // ---------------------------------------------------------------- the main thread's
  std::vector<std::shared_ptr<Take>> held;               // every take the audio may still read
  std::shared_ptr<Take> current;uint32_t armed = 0;       // the one being recorded; then, landed, its tail still ringing:
  std::vector<std::shared_ptr<Take>> tails;
  std::map<uint64_t, std::shared_ptr<const OrchestraPcm>> memory;   // loops not on the card (yet)
  std::map<uint64_t, bool> writing;
  uint64_t born = 0, serial = 0;

  template <class F> void eachVoice(F f) { for (auto &s : strip) { f(s.now);for (auto &o : s.old) f(o); } }

  void silence(Voice &v) {
    if (v.stream) v.stream->state.store(OrchestraStream::Done, std::memory_order_release);
    if (v.next) v.next->state.store(OrchestraStream::Done, std::memory_order_release);
    v = Voice{};
  }
  void hold(Strip &s, const OrchestraRam *r) {   // the loop the seat's playheads read, kept from being freed
    if (s.ram == r) return;
    if (r) r->users.fetch_add(1, std::memory_order_acquire);
    if (s.ram) s.ram->users.fetch_sub(1, std::memory_order_release);
    s.ram = r;
  }
  void empty(Strip &s) { s.heads.reset();s.out.reset();hold(s, nullptr);s = Strip{}; }
  // What the seat's playheads read, and how: as it was while the loop is being made at another SPEED, and while another
  // loop waits for its bar.
  void refresh(int k) {
    auto &s = strip[size_t(k)];const auto &p = patch.seat[size_t(k)];
    if (k >= patch.seats || !p.loop || p.play.plain()) { if (s.heads.idle()) hold(s, nullptr);return; }
    if (s.now.on() && s.now.id != p.loop) return;
    if (p.ram) hold(s, p.ram);
    if (s.ram && s.ram->id == p.loop) s.play = p.play;
  }
  void release(Strip &s) {   // the playheads let go: they close in 5 ms, whatever begins now
    if (!s.heads.idle()) { s.out.reset();std::swap(s.heads, s.out);s.outGain = s.fade * s.fade; }
    s.through = false;
  }
  void adopt() {
    if (!pendingMutex.try_lock()) return;
    if (fresh) {
      fresh = false;
      if (pending.epoch != patch.epoch) {   // another ORCHESTRA (or none): everything of the last one ends here
        eachVoice([&](Voice &v) { silence(v); });
        for (auto &s : strip) empty(s);
        running = false;gate.fill(false);shut.fill(false);known.fill(0);closed.fill(0);ringing.fill(0);clientGain.fill(0);
      }
      patch = pending;
    }
    pendingMutex.unlock();
    for (int k = 0; k < OrchestraSeatsMax; ++k) refresh(k);
    adopted.store(patch.serial, std::memory_order_release);
    if (!running) barFrames = patch.bar;
    for (int c = PkTracker; c < ParliamentKinds; ++c) {
      const auto &k = patch.client[size_t(c)];
      if (k.on && k.serial != known[size_t(c)]) { known[size_t(c)] = k.serial;since[size_t(c)] = clock; }
      if (k.seat >= 0) last[size_t(c)] = k.seat;
      if (k.seat >= 0 && seated[size_t(c)] != k.seat + 1) shut[size_t(c)] = false;
      seated[size_t(c)] = k.seat + 1;
    }
    for (int k = 0; k < OrchestraSeatsMax; ++k) if (auto &s = strip[size_t(k)]; s.over && (k >= patch.seats || patch.seat[size_t(k)].loop == s.over)) s.over = 0;   // (the main thread has seen the take land)
    if (!fxConfigured || patch.fx != fxSeen) {
      fxSeen = patch.fx;fxConfigured = true;
      MasterSettings m;
      m.extra[8] = {{uint8_t(fxSeen.delayTime), uint8_t(fxSeen.delayFeedback), 100}};
      m.extra[9] = {{uint8_t(fxSeen.reverbDecay), uint8_t(fxSeen.reverbLow), uint8_t(fxSeen.reverbHigh)}};
      m.reverbSpace = {{uint8_t(fxSeen.reverbPredelay), uint8_t(fxSeen.reverbWidth), 20, 75}};
      buses.configureMaster(m);buses.setDelayColor(fxSeen.delayTone);
    }
    // takes given up, and those the main thread wants back once no seat plays them
    for (auto &slot : take) {
      Take *t = slot.load(std::memory_order_acquire);
      if (!t) continue;
      const int ph = t->phase.load();
      if (t->cancel.load() && (ph == Take::Waiting || ph == Take::Recording)) t->phase = Take::Dropped;
      if (!t->letGo.load(std::memory_order_acquire)) continue;
      bool used = false;eachVoice([&](Voice &v) { used |= v.take == t; });
      if (!used) { slot.store(nullptr);t->released.store(true, std::memory_order_release); }
    }
  }

  uint64_t loopOf(int k) const { return strip[size_t(k)].over ? strip[size_t(k)].over : patch.seat[size_t(k)].loop; }
  bool playingOf(int k) const { return k < patch.seats && loopOf(k) && (strip[size_t(k)].over || patch.seat[size_t(k)].playing); }
  // whether an appliance plays from this bar line on
  bool opens(int c, int64_t at) const {
    const auto &k = patch.client[size_t(c)];
    if (!k.on || k.seat < 0 || k.serial == closed[size_t(c)]) return false;
    if (gate[size_t(c)]) { for (auto &slot : take) { Take *t = slot.load(); if (t && t->kind == c && t->phase == Take::Recording && at - clock >= t->frames - t->at) return false; } return true; }
    return at - since[size_t(c)] >= ClientLead;
  }
  bool taken(int k, int64_t at) const {   // the seat's strip is an appliance's from this bar line on
    for (int c = PkTracker; c < ParliamentKinds; ++c) if (patch.client[size_t(c)].seat == k && opens(c, at)) return true;
    return false;
  }
  bool wanted(int k, int64_t at) const { return playingOf(k) && !taken(k, at); }
  Take *takeOf(uint64_t id) const { for (auto &slot : take) { Take *t = slot.load();if (t && t->id == id && !t->letGo.load()) { const int p = t->phase;if (p == Take::Tail || p == Take::Done) return t; } } return nullptr; }
  OrchestraStream *cuedFor(int k, uint64_t id) { for (auto &s : deck.stream) if (s.state.load(std::memory_order_acquire) == OrchestraStream::Cued && s.seat == k && s.source.id == id) return &s; return nullptr; }

  bool start(int k) {
    auto &s = strip[size_t(k)];const uint64_t id = loopOf(k);
    Voice v;v.id = id;
    if (Take *t = takeOf(id)) { v.take = t;v.frames = t->frames;v.tail = t->phase == Take::Done ? t->tailAt.load() : t->tailMax;if (t->phase == Take::Done && t->endless) v.shut = 0; }
    else if (auto *st = cuedFor(k, id)) {
      int was = OrchestraStream::Cued;
      if (!st->state.compare_exchange_strong(was, OrchestraStream::Playing)) return false;
      v.stream = st;v.frames = st->source.frames;v.tail = st->source.tail;
    } else return false;
    s.now = v;
    return true;
  }
  bool primed() {
    for (int k = 0; k < patch.seats; ++k) {
      if (!wanted(k, line) || strip[size_t(k)].now.on() || takeOf(loopOf(k))) continue;
      auto *st = cuedFor(k, loopOf(k));
      if (!st || (!st->ready() && !st->failed.load())) return false;
    }
    return true;
  }

  // stopped with a FADE OUT: the loop is still the seat's, and nothing else takes the strip
  bool fades(int k, int64_t at) const {
    const auto &v = strip[size_t(k)].now;const auto &p = patch.seat[size_t(k)];
    return v.on() && k < patch.seats && !strip[size_t(k)].over && !p.playing && v.id == p.loop && p.play.fadeOut && !taken(k, at);
  }
  // whether the seat is heard through its playheads
  bool heads(int k) const { const auto &p = patch.seat[size_t(k)];const auto &s = strip[size_t(k)];return k < patch.seats && !p.play.plain() && s.ram && s.ram->id == (s.now.on() ? s.now.id : p.loop); }
  // whether the playhead reaches the loop's own end at `at`, at the loop's own pitch: then the loop's tail is what follows
  static bool own(const Strip &s, int64_t at) {
    if (s.play.direction != OdForward || s.play.wander || !s.ram || (!s.ram->rate.one() && !s.ram->stretch)) return false;
    const auto q = s.ram->rate;return (at + s.shift) * q.num % (s.ram->whole * q.den) == 0;
  }

  void begin(int k) {
    auto &s = strip[size_t(k)];
    if (start(k)) { s.falling = false;s.shift = 0;s.fitted = {0, 0};s.fade = patch.seat[size_t(k)].play.fadeIn ? 0.f : 1.f;refresh(k);s.wet = heads(k) ? 1.f : 0.f; }
  }
  // A take whose bars are full: the appliance lets go, the seat plays what it played. Bars of the sequence's own length
  // end where they end, between the session's bar lines too: the loop then begins there and then.
  void ends() {
    for (auto &slot : take) {
      Take *t = slot.load();
      if (!t || t->phase != Take::Recording || t->at < t->frames) continue;
      gate[size_t(t->kind)] = false;closed[size_t(t->kind)] = patch.client[size_t(t->kind)].serial;ringing[size_t(t->kind)] = 0;
      strip[size_t(t->seat)].over = t->id;
      t->struck = booth.struck(t->kind);
      t->phase.store(Take::Tail, std::memory_order_release);
      if (clock != line && t->seat < patch.seats && !strip[size_t(t->seat)].now.on()) begin(t->seat);
    }
  }

  // What this bar line changes: takes begun, appliances let in, loops stopped and started.
  void barLine() {
    ++bars;barFrames = patch.bar;
    for (int c = PkTracker; c < ParliamentKinds; ++c) if (opens(c, clock)) {
      if (!gate[size_t(c)]) for (auto &slot : take) { Take *t = slot.load();if (t && t->kind == c && t->phase == Take::Tail) t->phase = Take::Done; }   // (played again: what rang of the last take is all it keeps)
      gate[size_t(c)] = true;clientGain[size_t(c)] = 1;shut[size_t(c)] = false;
    }
    for (auto &slot : take) { Take *t = slot.load();if (t && t->phase == Take::Waiting && gate[size_t(t->kind)]) t->phase = Take::Recording; }
    for (int k = 0; k < OrchestraSeatsMax; ++k) {
      auto &s = strip[size_t(k)];auto &v = s.now;
      const bool want = wanted(k, clock);
      if (fades(k, clock)) { s.falling = true;continue; }   // FADE OUT: it goes on, falling
      if (want && s.falling && v.on() && v.id == loopOf(k)) s.falling = false;   // (and comes back up)
      if (v.on() && (!want || v.id != loopOf(k))) {
        Voice *old = &s.old[0];for (auto &o : s.old) if (!o.on() || (old->on() && o.at - o.stop > old->at - old->stop)) old = &o;   // (a free place, or the one that has rung longest)
        if (old->on()) silence(*old);
        // stopped where the loop ends: its own tail follows; elsewhere it closes in 10 ms (its last quarter second is in the REVERB)
        const bool whole = v.at % v.frames == 0 && v.stop == v.at && (v.take || v.stream->stopGranted.load() == v.at);
        if (!whole) v.fading = true;
        v.scale = s.fade * s.fade;
        if (s.through && !(whole && own(s, v.at))) silence(v);   // (the playheads were elsewhere: the loop's tail is not theirs)
        release(s);
        if (v.next) { v.next->state.store(OrchestraStream::Done, std::memory_order_release);v.next = nullptr; }
        *old = v;v = Voice{};s.falling = false;
      }
      if (want && !v.on()) begin(k);
    }
  }

  // Before each block: the loops that stop at the next bar line told so (their readers make the tail ready), those
  // told and wanted again told to go on; a loop playing from memory handed over to the card.
  void look() {
    for (int k = 0; k < OrchestraSeatsMax; ++k) {
      auto &v = strip[size_t(k)].now;
      if (!v.on()) continue;
      const bool stay = running && v.id == loopOf(k) && (wanted(k, line) || fades(k, line));
      if (!stay && !v.leaving) {
        v.leaving = true;const int64_t at = v.at + (line - clock);
        if (at % v.frames == 0) { v.stop = at;if (v.stream) v.stream->stop = at; }
      } else if (stay && v.leaving) { v.leaving = false;v.stop = Never;if (v.stream) v.stream->stop = Never; }
      if (v.leaving) { if (v.next) { v.next->state.store(OrchestraStream::Done, std::memory_order_release);v.next = nullptr; } continue; }
      if (v.next) {
        v.next->pos = v.at;
        if (v.next->failed.load()) { v.next->state.store(OrchestraStream::Done, std::memory_order_release);v.next = nullptr; }
        else if (v.next->covers(v.at, 8192) && !(v.take && (v.take->phase == Take::Tail || (v.shut != Never && v.at < v.shut + OrchestraSeam)))) {
          if (v.stream) v.stream->state.store(OrchestraStream::Done, std::memory_order_release);
          v.stream = v.next;v.next = nullptr;v.take = nullptr;v.tail = v.stream->source.tail;
        }
      } else if (v.take || (v.stream && !v.stream->fromCard)) {
        auto *st = cuedFor(k, v.id);int was = OrchestraStream::Cued;
        if (st && (v.take || st->fromCard)) { st->pos = v.at;if (st->state.compare_exchange_strong(was, OrchestraStream::Playing)) v.next = st; }
      }
    }
  }

  void play(int k, Voice &v, int at, int n, float *o, bool heard = true) {
    if (!v.on()) return;
    float part[512]{};
    if (v.take) v.take->add(v.at, n, v.stop, v.shut, part);
    else if (v.stream->covers(v.at, n)) {
      v.stream->add(v.at, n, part);
      const bool more = v.stream->covers(v.at, n * 2);   // (running dry: it closes before it stops, and opens again when there is more)
      if (!v.fading && (v.gain < 1 || !more)) for (int i = 0; i < n; ++i) { v.gain = std::clamp(v.gain + (more ? 1.f : -1.f) / 128, 0.f, 1.f);part[i * 2] *= v.gain;part[i * 2 + 1] *= v.gain; }
    } else { if (v.at < v.stop) ++dropouts;v.gain = 0;std::fill(part, part + n * 2, 0.f); }
    if (v.fading) {
      for (int i = 0; i < n; ++i) { v.gain = std::max(0.f, v.gain - 1.f / Fade);part[i * 2] *= v.gain;part[i * 2 + 1] *= v.gain; }
    }
    if (v.scale < 1) for (int i = 0; i < n * 2; ++i) part[i] *= v.scale;
    strip[size_t(k)].played = true;
    for (int i = 0; i < n * 2; ++i) o[i] += part[i];
    // cut short of its end at the bar line: the REVERB takes in what it played last, so the room lets go of it
    if (heard && v.leaving && v.stop == Never && !v.fading) {
      const float g = patch.seat[size_t(k)].gain;
      for (int i = 0; i < n; ++i) { const float w = g * .4f * std::clamp(1 - float(line - clock - i) / ThrowFrames, 0.f, 1.f);throwBus[(at + i) * 2] += part[i * 2] * w;throwBus[(at + i) * 2 + 1] += part[i * 2 + 1] * w; }
    }
    v.at += n;
    if (v.stream) v.stream->pos.store(v.at, std::memory_order_release);
    // (begun while its take's tail was still being kept: that tail's length is known now)
    if (v.take && !v.take->endless && v.take->phase.load(std::memory_order_acquire) == Take::Done) v.tail = std::min<int64_t>(v.tail, v.take->tailAt.load());
    if ((v.fading && v.gain <= 0) || (v.stop != Never && v.at >= v.stop + v.tail)) silence(v);
  }

  // frames an appliance being recorded still plays (below 0: its last notes only ring)
  int64_t plays(int c) const {
    int64_t left = Never;
    for (auto &slot : take) { Take *t = slot.load();if (t && t->kind == c && t->phase == Take::Recording) left = std::min(left, t->frames - t->at - LastCall); }
    return left;
  }

  // The appliances heard for n frames from `at` in the block, and what is recorded of them.
  void client(int at, int n) {
    ParliamentAudio::Booth b;
    b.barFrames = running && bars > 0 ? double(barFrames) : 0;b.barAt = running && bars > 0 ? double(barFrames - (line - clock)) : 0;
    for (int c = PkTracker; c < ParliamentKinds; ++c) {
      bool take_ = false;for (auto &slot : take) { Take *t = slot.load();take_ |= t && t->kind == c && (t->phase == Take::Recording || t->phase == Take::Tail || t->phase == Take::Waiting); }
      const bool shown = patch.client[size_t(c)].seat >= 0;
      if (shut[size_t(c)]) { if (!take_ && clientGain[size_t(c)] <= 0) ringing[size_t(c)] = 0; }
      else if (shown || gate[size_t(c)] || take_) { ringing[size_t(c)] = int64_t(OrchestraTailSeconds * Rate);hush[size_t(c)] = 0;clientGain[size_t(c)] = 1; }
      if (ringing[size_t(c)] <= 0) continue;
      b.kinds |= 1u << c;if (gate[size_t(c)] && plays(c) > 0) b.open |= 1u << c;
    }
    if (!b.kinds) return;
    float hear[512]{};
    if (b.kinds >> PkPlexus & 1) {
      for (int k = 0; k < patch.seats; ++k) if (k != last[PkPlexus]) { const float g = strip[size_t(k)].gain;for (int i = 0; i < n * 2; ++i) hear[i] += loops[k][at * 2 + i] * g; }
      b.hear = hear;
    }
    float x[ParliamentKinds][512], d[ParliamentKinds][512], r[ParliamentKinds][512];
    booth.booth(b, n, x, d, r);
    for (int c = PkTracker; c < ParliamentKinds; ++c) {
      if (!(b.kinds >> c & 1)) continue;
      for (int i = 0; i < n * 2; ++i) if (!std::isfinite(x[c][i])) x[c][i] = 0;
      float peak = 0;for (int i = 0; i < n * 2; ++i) peak = std::max(peak, std::fabs(x[c][i]));
      for (auto &slot : take) {
        Take *t = slot.load();
        if (!t || t->kind != c) continue;
        if (t->phase == Take::Recording) {
          const int64_t p = t->at;const int m = int(std::min<int64_t>(n, t->frames - p));
          std::memcpy(t->clean.data() + p * 2, x[c], size_t(m) * 2 * sizeof(float));
          for (int i = 0; i < m * 2; ++i) { t->lane += double(x[c][i]) * x[c][i];t->delay += double(d[c][i]) * d[c][i];t->reverb += double(r[c][i]) * r[c][i]; }
          auto &w = t->wave[size_t(std::min<int64_t>(OrchestraWave - 1, p * OrchestraWave / t->frames))];
          w = std::max<uint8_t>(w.load(), uint8_t(std::min(255.f, 255 * std::sqrt(peak))));
          t->at = p + m;
        } else if (t->phase == Take::Tail) tail(*t, x[c], n, peak);
      }
      if (shut[size_t(c)]) for (int i = 0; i < n; ++i) {   // (heard as its take's tail closes)
        clientGain[size_t(c)] = std::max(0.f, clientGain[size_t(c)] - 1.f / (Rate * 1.5f));
        for (int j = 0; j < 2; ++j) { x[c][i * 2 + j] *= clientGain[size_t(c)];d[c][i * 2 + j] *= clientGain[size_t(c)];r[c][i * 2 + j] *= clientGain[size_t(c)]; }
      }
      // left behind: heard until it is quiet, and closed after twenty seconds if it never is
      if (!shut[size_t(c)] && !patch.client[size_t(c)].on && patch.client[size_t(c)].seat < 0) {
        ringing[size_t(c)] -= n;hush[size_t(c)] = peak < TailFloor ? hush[size_t(c)] + n : 0;
        if (hush[size_t(c)] > Rate / 2) ringing[size_t(c)] = 0;
        if (ringing[size_t(c)] < Rate) for (int i = 0; i < n; ++i) {
          clientGain[size_t(c)] = std::max(0.f, clientGain[size_t(c)] - 1.f / Rate);
          for (int j = 0; j < 2; ++j) { x[c][i * 2 + j] *= clientGain[size_t(c)];d[c][i * 2 + j] *= clientGain[size_t(c)];r[c][i * 2 + j] *= clientGain[size_t(c)]; }
        }
      }
      for (int i = 0; i < n * 2; ++i) { boothLane[c][at * 2 + i] = x[c][i];boothDelay[c][at * 2 + i] = d[c][i];boothReverb[c][at * 2 + i] = r[c][i]; }
    }
  }
  // What rings after the last bar, kept until it is quiet; played on over (louder again), or played anew at the next
  // bar line, it closes there.
  void tail(Take &t, const float *x, int n, float peak) {
    const int64_t p = t.tailAt;const int m = int(std::min<int64_t>(n, t.tailMax - p));
    if (!t.closing) {
      const bool again = opens(t.kind, line) && line - clock <= 4410 + n;
      if (again) t.closing = int(std::max<int64_t>(1, std::min<int64_t>(4410, line - clock)));
      // a note played by hand, or a sound that rises: that is no tail. What rang before it is kept, nothing of it.
      if (booth.struck(t.kind) != t.struck || (t.windows > 4 && peak > *std::max_element(t.hush, t.hush + 4) * 3 && peak > .003f)) {
        const int64_t f = std::min<int64_t>(p, Fade);
        for (int64_t i = 0; i < f * 2; ++i) t.tail[size_t((p - f) * 2 + i)] *= 1 - float(i / 2 + 1) / float(f);
        t.phase.store(Take::Done, std::memory_order_release);return;
      }
      t.window = std::max(t.window, peak);t.windowAt += n;
      if (t.windowAt >= 8192) {
        ++t.windows;
        t.hush[t.windows % 4] = t.window;t.window = 0;t.windowAt = 0;
      }
      for (int i = 0; i < n * 2; ++i) t.energy += double(x[i]) * x[i];
      if ((t.energyAt += n) >= Rate) {   // a tail falls at least 1 dB a second; what does not is a drone: it only passes into the loop's start
        if (!t.seconds++) t.first = t.energy;
        else if (t.energy > t.first * std::pow(10., -.1 * t.seconds)) {
          t.endless = true;shut[size_t(t.kind)] = true;
          for (auto &s : strip) { if (s.now.take == &t) s.now.shut = s.now.at;for (auto &o : s.old) if (o.take == &t) o.shut = o.at; }
          t.tailAt = std::min(p, OrchestraSeam);t.phase.store(Take::Done, std::memory_order_release);return;
        }
        t.energy = 0;t.energyAt = 0;
      }
      if (t.tailMax - p <= Rate) { t.closing = int(t.tailMax - p);shut[size_t(t.kind)] = true; }
      if (t.closing) t.silent = -t.closing;   // (counts up to 0 as it closes)
    }
    if (t.closing) {
      int i = 0;
      for (; i < m && t.silent < 0; ++i, ++t.silent) { const float g = float(-t.silent) / float(t.closing);t.tail[size_t((p + i) * 2)] = x[i * 2] * g;t.tail[size_t((p + i) * 2 + 1)] = x[i * 2 + 1] * g; }
      t.tailAt = p + i;t.raw = p + i;
      if (t.silent >= 0 || p + i >= t.tailMax) t.phase.store(Take::Done, std::memory_order_release);
      return;
    }
    std::memcpy(t.tail.data() + p * 2, x, size_t(m) * 2 * sizeof(float));t.raw = p + m;
    t.silent = peak < TailFloor ? t.silent + n : 0;
    if (t.silent >= Rate / 2) { t.tailAt = std::max<int64_t>(0, p + m - t.silent);t.raw = t.tailAt.load();t.phase.store(Take::Done, std::memory_order_release); }
    else t.tailAt = p + m;
  }

  // FIT: the loop goes at the session's tempo, and on its beat too. Whenever how fast it goes has changed, it goes on from
  // where it was, moved to the nearest place where its bars (a loop of another length: its steps) are the session's.
  void align(Strip &s, const SeatPatch &p, const Voice &v) {
    if (!p.play.fit) { s.shift = 0;s.fitted = {0, 0};return; }
    const auto q = s.ram->rate;
    if (q == s.fitted) return;
    const auto lap = [&](OrchestraRatio r) { return double(s.ram->whole) * double(r.den) / double(r.num); };
    const double turns = s.fitted.num ? double(v.at + s.shift) / lap(s.fitted) : double(v.at) / double(v.frames), left = double(line - clock);
    const double unit = double(patch.bar) / (p.measure ? 16 : 1);
    double at = std::round((turns * lap(q) + left) / unit) * unit - left;
    while (at < 0) at += lap(q);
    s.shift = int64_t(std::llround(at)) - v.at;s.fitted = q;
  }

  // The loop now playing: its own voice, or the playheads in its place; and the FADES.
  void sound(int k, int at, int n, const std::array<OrchestraHeads::Other, OrchestraSeatsMax> &others) {
    auto &s = strip[size_t(k)];auto &v = s.now;float *o = loops[k] + at * 2;const auto &p = patch.seat[size_t(k)];
    OrchestraHeads::Scene scene;scene.bar = barFrames;scene.bars = std::max(1, p.bars);scene.steps = p.steps;scene.measure = p.measure;scene.recorded = p.recorded;if (p.grid) scene.bar = p.grid;scene.self = k;scene.other = others.data();scene.others = patch.seats;
    const bool through = v.on() && heads(k);
    if (s.through && !through) release(s);
    if (!s.out.idle()) {
      float gone[512]{};s.out.render(s.play, scene, 0, n, gone);s.played = true;
      for (int i = 0; i < n * 2; ++i) o[i] += gone[i] * s.outGain;
    }
    if (!v.on()) return;
    if (!through && s.wet <= 0 && s.fade >= 1 && !s.falling) { play(k, v, at, n, o);return; }
    if (through) align(s, p, v);
    float mine[512]{}, theirs[512]{};const int64_t from = v.at + s.shift;const bool leaving = v.leaving && !(v.stop != Never && own(s, v.stop));
    play(k, v, at, n, mine, !through);
    if (through) {
      scene.ram = s.ram;s.heads.render(s.play, scene, from, n, theirs, s.wet < 1);s.through = s.played = true;
      if (leaving) for (int i = 0; i < n; ++i) {   // what they played last goes into the REVERB, wherever they were
        const float w = p.gain * .4f * std::clamp(1 - float(line - clock - i) / ThrowFrames, 0.f, 1.f);throwBus[(at + i) * 2] += theirs[i * 2] * w;throwBus[(at + i) * 2 + 1] += theirs[i * 2 + 1] * w;
      }
    }
    const float up = granolaFadeSeconds(p.play.fadeIn), down = granolaFadeSeconds(p.play.fadeOut), cross = 1.f / 220;
    const float rise = up > 0 ? 1 / (up * Rate) : 1.f / Fade, fall = down > 0 ? 1 / (down * Rate) : 1.f / Fade;
    for (int i = 0; i < n; ++i) {
      s.wet = std::clamp(s.wet + (through ? cross : -cross), 0.f, 1.f);s.fade = s.falling ? std::max(0.f, s.fade - fall) : std::min(1.f, s.fade + rise);
      const float g = s.fade * s.fade, dry = g * (1 - s.wet);
      o[i * 2] += mine[i * 2] * dry + theirs[i * 2] * g;o[i * 2 + 1] += mine[i * 2 + 1] * dry + theirs[i * 2 + 1] * g;
    }
    if (s.falling && s.fade <= 0) { silence(v);s.heads.reset();s.through = s.falling = false;s.wet = 0; }
  }

  void piece(int at, int n) {
    std::array<OrchestraHeads::Other, OrchestraSeatsMax> others{};
    if (patch.relay) for (int k = 0; k < patch.seats; ++k) { const auto &v = strip[size_t(k)].now;others[size_t(k)] = {patch.seat[size_t(k)].ram, v.on() ? v.at + strip[size_t(k)].shift : std::max<int64_t>(0, clock - line + barFrames * bars)}; }
    for (int k = 0; k < OrchestraSeatsMax; ++k) {
      auto &s = strip[size_t(k)];
      std::fill(loops[k] + at * 2, loops[k] + (at + n) * 2, 0.f);
      for (auto &o : s.old) play(k, o, at, n, loops[k] + at * 2);
      sound(k, at, n, others);
    }
    client(at, n);
  }

  // Every seat's lane for n frames (at most 256), and what they send to the DELAY and REVERB.
  // SPEAKERS with LIFEBLOOD on: its lane an input, each into the group of its seat's OUT. Past twelve seats an input has
  // several. On one OUT they are one lane; on different ones what the network leaves dry stays each seat's own, and
  // what it made of them is shared out as loud as each one goes in (held while effects ring, two seconds).
  LaneDelay netLate;bool netWaits = false;static_assert(SpeakerTracks::MaxTracks == 16, "a delay a group");
  float netLane[OrchestraLanes][512];std::array<float, OrchestraSeatsMax> netHeld{}, netShare{};
  void netSpread(float (*to)[512], const int *group, const float *wet, int n) {
    const float keep = std::exp(-float(n) / (2.f * float(Rate)));
    for (int t = 0; t < OrchestraLanes; ++t) {
      bool one = true;for (int k = t; k < patch.seats; k += OrchestraLanes) one &= group[k] == group[t];
      if (t >= patch.seats || one) { float *o = to[t < patch.seats ? group[t] : 0];for (int i = 0; i < n * 2; ++i) o[i] += netLane[t][i];continue; }
      float all = 0, was = 0, in[512]{};
      for (int k = t; k < OrchestraSeatsMax; k += OrchestraLanes) {
        const bool sounds = strip[size_t(k)].sounded;if (sounds) for (int i = 0; i < n * 2; ++i) in[i] += lane[k][i];
        if (k >= patch.seats) continue;
        float &h = netHeld[size_t(k)];h = std::max(sounds ? SpeakerTracks::sent(lane[k], n, 1) : 0.f, h * keep);all += h;was += netShare[size_t(k)];
      }
      for (int k = t; k < patch.seats; k += OrchestraLanes) {
        const float share = all > 1e-9f ? netHeld[size_t(k)] / all : k == t ? 1.f : 0.f, from = std::fabs(was - 1) < 1e-3f ? netShare[size_t(k)] : share;netShare[size_t(k)] = share;
        const bool sounds = strip[size_t(k)].sounded;float *o = to[group[k]];
        for (int f = 0; f < n; ++f) {
          const float s = from + (share - from) * float(f + 1) / float(n), dry = 1 - wet[f];
          for (int c = f * 2; c < f * 2 + 2; ++c) o[c] += (sounds ? lane[k][c] * dry : 0.f) + s * (netLane[t][c] - in[c] * dry);
        }
      }
    }
  }
  void seats(int n) {
    adopt();
    for (auto &b : boothLane) std::fill(b, b + n * 2, 0.f);
    for (auto &b : boothDelay) std::fill(b, b + n * 2, 0.f);
    for (auto &b : boothReverb) std::fill(b, b + n * 2, 0.f);
    std::fill(throwBus, throwBus + n * 2, 0.f);
    // the appliances stopped by hand: at once (what they played rings)
    bool clients = false;
    for (int c = PkTracker; c < ParliamentKinds; ++c) {
      const auto &k = patch.client[size_t(c)];const bool on = k.on && k.seat >= 0 && k.serial != closed[size_t(c)];
      if (!on && gate[size_t(c)]) {
        gate[size_t(c)] = false;
        for (auto &slot : take) { Take *t = slot.load();if (t && t->kind == c && t->phase == Take::Recording) t->phase = Take::Dropped; }
      }
      clients |= on;
    }
    bool want = clients, voices = false;
    for (int k = 0; k < patch.seats; ++k) want |= playingOf(k);
    for (auto &s : strip) voices |= s.now.on();
    if (want && !running) { running = true;bars = -1;waited = 0;barFrames = patch.bar;line = clock + (clients ? ClientRoll : LoopRoll); }
    if (running && !want && !voices) running = false;
    int at = 0;
    while (at < n) {
      ends();
      if (running && clock == line) {
        if (bars < 0 && waited < Rate / 2 && !primed()) { line += 256;waited += 256; }   // (the first bar waits for the card)
        else { if (bars < 0) bars = 0;barLine();line = clock + barFrames; }
      }
      look();
      int m = n - at;
      if (running) m = int(std::min<int64_t>(m, line - clock));
      for (int c = PkTracker; c < ParliamentKinds; ++c) if (const int64_t left = plays(c); left > 0) m = int(std::min<int64_t>(m, left));
      for (auto &slot : take) if (Take *t = slot.load(); t && t->phase == Take::Recording) m = int(std::min<int64_t>(m, t->frames - t->at));
      piece(at, m);
      at += m;clock += m;
    }
    mixDown(n);
  }

  // The strips: LEVEL, PAN and what CLARITY takes from each, eased; the sends.
  void mixDown(int n) {
    std::fill(delayBus, delayBus + n * 2, 0.f);std::fill(reverbBus, reverbBus + n * 2, 0.f);
    const float ease = 1 - std::exp(-float(n) / (Rate * .3f)), quick = 1 - std::exp(-float(n) / (Rate * .015f));
    const float aLow = pole(140), g300 = std::tan(3.14159265f * 300 / Rate), kq = 1.4f, a1 = 1 / (1 + g300 * (g300 + kq)), a2 = g300 * a1, a3 = g300 * a2;
    for (int k = 0; k < OrchestraSeatsMax; ++k) {
      auto &s = strip[size_t(k)];const auto &p = patch.seat[size_t(k)];
      float *o = lane[k];
      float both[512];std::memcpy(both, loops[k], size_t(n) * 2 * sizeof(float));
      bool old = false;for (auto &v : s.old) old |= v.on();
      bool sound = s.now.on() || old || s.played;s.played = false;
      const float gWas = s.gain, pWas = s.pan;
      s.gain += (p.gain - s.gain) * quick;s.pan += (p.pan - s.pan) * quick;
      for (int c = PkTracker; c < ParliamentKinds; ++c) if (last[size_t(c)] == k && ringing[size_t(c)] > 0) {
        sound = true;
        for (int i = 0; i < n * 2; ++i) { both[i] += boothLane[c][i];delayBus[i] += boothDelay[c][i] * s.gain;reverbBus[i] += boothReverb[c][i] * s.gain; }
      }
      s.sounded = sound;
      if (!sound) { std::fill(o, o + n * 2, 0.f);s.meter *= .9f;std::fill(s.l1, s.l1 + 2, 0.f);std::fill(s.l2, s.l2 + 2, 0.f);std::fill(s.ic1, s.ic1 + 2, 0.f);std::fill(s.ic2, s.ic2 + 2, 0.f);s.low = p.room.low;s.mid = p.room.mid;s.gain = p.gain;s.pan = p.pan;continue; }
      s.low += (p.room.low - s.low) * ease;s.mid += (p.room.mid - s.mid) * ease;
      const float cutLow = std::pow(10.f, s.low * .05f) - 1, cutMid = std::pow(10.f, s.mid * .05f) - 1;
      float peak = 0;
      for (int i = 0; i < n; ++i) {
        const float t = float(i + 1) / float(n), g = gWas + (s.gain - gWas) * t, pan = pWas + (s.pan - pWas) * t;
        for (int c = 0; c < 2; ++c) {
          const float x = both[i * 2 + c];
          s.l1[c] += aLow * (x - s.l1[c]);s.l2[c] += aLow * (s.l1[c] - s.l2[c]);
          const float v3 = x - s.ic2[c], v1 = a1 * s.ic1[c] + a2 * v3, v2 = s.ic2[c] + a2 * s.ic1[c] + a3 * v3;
          s.ic1[c] = 2 * v1 - s.ic1[c];s.ic2[c] = 2 * v2 - s.ic2[c];
          const float y = (x + cutLow * s.l2[c] + cutMid * kq * v1) * g * (c ? std::min(1.f, 1 + pan) : std::min(1.f, 1 - pan));
          o[i * 2 + c] = y;peak = std::max(peak, std::fabs(y));
          const float dry = loops[k][i * 2 + c] * g * (c ? std::min(1.f, 1 + pan) : std::min(1.f, 1 - pan));
          delayBus[i * 2 + c] += dry * p.delay;reverbBus[i * 2 + c] += dry * p.reverb;
        }
      }
      s.meter = std::max(peak, s.meter * .97f);
    }
    // what is sent into the effects keeps its low end out of them (CLARITY)
    const float aSend = pole(180);
    for (int i = 0; i < n; ++i) for (int c = 0; c < 2; ++c) {
      float &d = delayBus[i * 2 + c], &r = reverbBus[i * 2 + c];
      r += throwBus[i * 2 + c];
      sendLow[c] += aSend * (d - sendLow[c]);sendLow[2 + c] += aSend * (r - sendLow[2 + c]);
      d -= sendLow[c] * patch.clarity;r -= sendLow[2 + c] * patch.clarity;
    }
    { const int k = dj.follow(DjTarget::Orchestra);if (k >= 0 && k < OrchestraSeatsMax) dj.f.process(lane[k], n, 2, dj.value(), Rate); }
  }

  void publish() {
    if (!reportMutex.try_lock()) return;
    rep.running = running;rep.dropouts = dropouts;
    rep.beat = running ? 4 * (double(std::max<int64_t>(0, bars - 1)) + (bars > 0 ? 1 : 0) * (1 - double(line - clock) / double(barFrames))) - (bars > 0 ? 0 : 4 * double(line - clock) / double(barFrames)) : 0;
    for (int k = 0; k < OrchestraSeatsMax; ++k) {
      const auto &s = strip[size_t(k)];
      rep.meter[size_t(k)] = s.meter;rep.position[size_t(k)] = s.now.on() ? float(double(s.now.at % s.now.frames) / double(s.now.frames)) : 0;
      const bool through = s.now.on() && s.through && s.heads.shown > 0;auto &hs = rep.heads[size_t(k)];
      for (int h = 0; h < OrchestraHeads::Shown; ++h) hs[size_t(h)] = through && h < s.heads.shown ? OrchestraState::Head{s.heads.where[size_t(h)], s.heads.loud[size_t(h)]} : OrchestraState::Head{};
      if (through) rep.position[size_t(k)] = hs[0].at;
      rep.heard[size_t(k)] = s.now.on() ? 1 : s.sounded ? 2 : 0;
    }
    reportMutex.unlock();
  }

  // Main thread, the audio off: everything let go.
  void clear() {
    eachVoice([&](Voice &v) { silence(v); });
    for (auto &s : strip) empty(s);
    bank.clear();
    for (auto &slot : take) slot = nullptr;
    running = false;gate.fill(false);shut.fill(false);known.fill(0);closed.fill(0);ringing.fill(0);
    deck.drop(-1, 0, 0);
    for (int k = 0; k < OrchestraSeatsMax; ++k) deck.drop(k, 0, 0);
    deck.reclaim();
    held.clear();current.reset();tails.clear();memory.clear();writing.clear();armed = 0;born = 0;
    { std::lock_guard<std::mutex> lock(pendingMutex);pending = Patch{};fresh = true; }
  }
};

OrchestraAudio::OrchestraAudio(ParliamentAudio &b) : impl(std::make_unique<Impl>(b)) {}
OrchestraAudio::~OrchestraAudio() = default;
OrchestraDeck &OrchestraAudio::deck() { return impl->deck; }
void OrchestraAudio::setLifeblood(FxAudio *net) { impl->network.store(net, std::memory_order_release); }
void OrchestraAudio::setRecorder(StudioRecorder *r) { impl->recorder.store(r, std::memory_order_release); }
void OrchestraAudio::activate(bool on) {
  if (on == enabled.load()) return;
  enabled.store(on);
  if (on) return;
  while (inside.load()) std::this_thread::sleep_for(std::chrono::milliseconds(1));   // (its last block)
  impl->clear();
}

void OrchestraAudio::tracks(float (*lanes)[512], int n) {
  FlushDenormals ftz;
  auto &m = *impl;n = std::min(n, 256);
  m.seats(n);m.ranFrames = n;
  for (int t = 0; t < OrchestraLanes; ++t) std::fill(lanes[t], lanes[t] + n * 2, 0.f);
  for (int k = 0; k < OrchestraSeatsMax; ++k) if (m.strip[size_t(k)].sounded) for (int i = 0; i < n * 2; ++i) lanes[k % OrchestraLanes][i] += m.lane[k][i];
  m.publish();
}

bool OrchestraAudio::render(float *out, int frames, float *chans) {
  FlushDenormals ftz;
  inside.store(true);
  if (!enabled.load()) { std::fill(out, out + frames * 2, 0.f);inside.store(false);return false; }
  auto &m = *impl;
  const uint16_t present = speakerPresent();
  // SPEAKERS: the seats gathered by their OUT, as many lanes as there are different ones
  uint8_t outs[SpeakerTracks::MaxTracks]{};int group[OrchestraSeatsMax]{}, groups = 1;
  for (int k = 0; k < m.patch.seats; ++k) {
    const uint8_t o = uint8_t(trackOutHeard(m.patch.seat[size_t(k)].out, present));int g = 0;
    while (g < groups && outs[g] != o) ++g;
    if (g == groups) { if (groups < SpeakerTracks::MaxTracks) outs[groups++] = o; else g = 0; }
    group[k] = g;
  }
  const bool spreads = chans && SpeakerTracks::spreads(outs, groups, present);
  const auto &x = m.patch.fx;
  auto smoothing = [](float seconds) { return 1 - std::exp(-1 / (Rate * seconds)); };
  const float aSide = pole(110), rideDown = smoothing(1.2f), rideUp = smoothing(4.f), power = smoothing(.8f);
  for (int at = 0; at < frames; at += 256) {
    const int n = std::min(256, frames - at);
    float *o = out + at * 2;
    float dryGain[256], dRet[512], rRet[512];
    auto *net = m.network.load(std::memory_order_acquire);
    bool laned = !net, netted = false;
    if (net) { m.ranFrames = 0;if (spreads) laned = netted = net->render(o, n, m.netLane, OrchestraLanes, false); else net->render(o, n); }
    if (!net || m.ranFrames != n) {
      laned = true;netted = false;m.seats(n);m.publish();
      std::fill(o, o + n * 2, 0.f);
      for (int k = 0; k < OrchestraSeatsMax; ++k) if (m.strip[size_t(k)].sounded) for (int i = 0; i < n * 2; ++i) o[i] += m.lane[k][i];
    }
    const float clarity = m.patch.clarity;
    const float threshold = granolaCompThreshold(x.compThreshold), ratio = granolaCompRatio(x.compRatio);
    const float attack = smoothing(granolaCompAttackSeconds(x.compAttack)), release = smoothing(granolaCompReleaseSeconds(x.compRelease));
    for (int f = 0; f < n; ++f) {
      // CLARITY's hand on the whole: as loops pile up the mix is brought down slowly, before the limiter has to
      const float mean = (o[f * 2] * o[f * 2] + o[f * 2 + 1] * o[f * 2 + 1]) * .5f;
      m.level += power * (mean - m.level);
      constexpr float Aim = .2f * .2f;   // -14 dBFS RMS
      const float ask = m.level > Aim ? 1 + (std::sqrt(Aim / m.level) - 1) * clarity : 1.f;
      m.ride += (ask < m.ride ? rideDown : rideUp) * (ask - m.ride);
      const float peak = std::max(std::fabs(o[f * 2]), std::fabs(o[f * 2 + 1])) * m.ride;
      m.compEnvelope += (peak > m.compEnvelope ? attack : release) * (peak - m.compEnvelope);
      const float gain = m.ride * (m.compEnvelope > threshold ? std::pow(threshold / std::max(m.compEnvelope, 1e-12f), 1 - 1 / ratio) : 1.f);
      o[f * 2] *= gain;o[f * 2 + 1] *= gain;dryGain[f] = gain;
    }
    const float dLevel = x.delayLevel * .01f * 2.4f, rLevel = x.reverbLevel * .01f;
    for (int f = 0; f < n; ++f) {
      float dl = 0, dr = 0, rl = 0, rr = 0;
      m.buses.delay(m.delayBus[f * 2], m.delayBus[f * 2 + 1], dl, dr);
      m.buses.reverb(m.reverbBus[f * 2], m.reverbBus[f * 2 + 1], rl, rr);
      dRet[f * 2] = dl * dLevel * m.ride;dRet[f * 2 + 1] = dr * dLevel * m.ride;rRet[f * 2] = rl * rLevel * m.ride;rRet[f * 2 + 1] = rr * rLevel * m.ride;
      o[f * 2] += dRet[f * 2] + rRet[f * 2];o[f * 2 + 1] += dRet[f * 2 + 1] + rRet[f * 2 + 1];
      // the low end in the middle (CLARITY): what differs below 110 Hz between left and right is let go
      const float mid = (o[f * 2] + o[f * 2 + 1]) * .5f, side = (o[f * 2] - o[f * 2 + 1]) * .5f;
      m.side1 += aSide * (side - m.side1);m.side2 += aSide * (m.side1 - m.side2);
      const float s = side - m.side2 * std::min(1.f, clarity * 1.6f);
      o[f * 2] = mid + s;o[f * 2 + 1] = mid - s;
      const float peak = std::max(std::fabs(o[f * 2]), std::fabs(o[f * 2 + 1]));
      const float need = peak * m.limitGain > .89f ? .89f / peak : 1.f;
      if (need < m.limitGain) m.limitGain = need; else m.limitGain += (1 - m.limitGain) * .00012f;
      for (int c = 0; c < 2; ++c) { const float y = o[f * 2 + c] * m.limitGain;o[f * 2 + c] = std::isfinite(y) ? std::clamp(y, -.98f, .98f) : 0.f; }
    }
    if (auto *rec = m.recorder.load(std::memory_order_acquire)) {
      const float *stems[StudioStemSlots]{};float sum[OrchestraLanes][512];
      if (rec->armed()) for (int t = 0; t < OrchestraLanes; ++t) {
        if (t >= m.patch.seats) break;
        std::fill(sum[t], sum[t] + n * 2, 0.f);
        for (int k = t; k < m.patch.seats; k += OrchestraLanes) if (m.strip[size_t(k)].sounded) for (int i = 0; i < n * 2; ++i) sum[t][i] += m.lane[k][i];
        stems[t] = sum[t];
      }
      rec->block(o, n, stems, m.running);
    }
    if (spreads) {
      float gathered[SpeakerTracks::MaxTracks][512]{};const float *ln[SpeakerTracks::MaxTracks];float dSent[SpeakerTracks::MaxTracks]{}, rSent[SpeakerTracks::MaxTracks]{};
      if (laned) for (int k = 0; k < m.patch.seats; ++k) if (m.strip[size_t(k)].sounded) {
        const int g = group[k];if (!netted) for (int i = 0; i < n * 2; ++i) gathered[g][i] += m.lane[k][i];
        dSent[g] += SpeakerTracks::sent(m.lane[k], n, m.patch.seat[size_t(k)].delay);rSent[g] += SpeakerTracks::sent(m.lane[k], n, m.patch.seat[size_t(k)].reverb);
      }
      if (netted) {
        m.netSpread(gathered, group, net->wetness(), n);
        if (!m.netWaits) m.netLate = LaneDelay{};
        for (int g = 0; g < groups; ++g) m.netLate.run(g, gathered[g], n, net->limiting());
      }
      m.netWaits = netted;
      for (int g = 0; g < groups; ++g) ln[g] = gathered[g];
      SpeakerTracks::Block b;
      b.frames = n;b.tracks = groups;b.lane = ln;b.gain = 1;b.dry = dryGain;b.delay = laned ? dRet : nullptr;b.reverb = laned ? rRet : nullptr;
      b.delaySent = dSent;b.reverbSent = rSent;b.out = outs;b.delayTail = granolaDelayTail(x);b.reverbTail = granolaReverbTail(x);
      m.spread.mix(b, chans + at * SpeakerChannels, present);
      if (!laned) for (int f = 0; f < n; ++f) { chans[(at + f) * SpeakerChannels] += o[f * 2];chans[(at + f) * SpeakerChannels + 1] += o[f * 2 + 1]; }
    }
  }
  inside.store(false);
  return spreads;
}

// ================================================================ the main thread
bool OrchestraAudio::busy() const {
  const auto &m = *impl;
  if (m.deck.writing() || !m.writing.empty()) return true;
  return m.current || !m.tails.empty();
}

bool OrchestraAudio::work(Editor &e, const std::string &card, const std::string &why) {
  if (!e.orchestra) return false;
  auto &m = *impl;auto &s = *e.orchestra;bool changed = false;
  auto tell = [&](const std::string &text) { e.notice = text;e.noticeDetail.clear();e.noticeMs = 1600;++e.noticeSerial;changed = true; };
  m.deck.setCard(card);m.bank.setCard(card);s.storage = card.empty() ? why : std::string();
  if (s.born != m.born) {   // a new ORCHESTRA: the last one's takes and memory are let go (the audio ends its voices)
    m.born = s.born;m.memory.clear();m.writing.clear();m.armed = s.armSerial;m.current.reset();m.tails.clear();
    for (auto &t : m.held) { t->cancel = true;t->letGo = true; }
  }
  m.held.erase(std::remove_if(m.held.begin(), m.held.end(), [](const std::shared_ptr<Take> &t) { return t->released.load(std::memory_order_acquire); }), m.held.end());

  // ---- the take
  if (s.recorder == OrWaiting && s.armSerial != m.armed && !m.current) {
    m.armed = s.armSerial;
    auto t = std::make_shared<Take>();
    static uint64_t last = 0;
    uint64_t id = uint64_t(std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::system_clock::now().time_since_epoch()).count()) << 8 | (e.entropy & 255);
    if (id <= last) id = last + 1;
    last = id;
    t->id = id;t->seat = s.recordSeat;t->kind = s.recordKind;t->bars = s.takeBars;t->steps = s.takeMeasure.steps;t->tempo = s.tempo;t->frames = orchestraTakeFrames(s.tempo, s.takeMeasure, s.takeBars);t->tailMax = int64_t(OrchestraTailSeconds * Rate);
    bool room = false;
    size_t inMemory = 0;for (auto &p : m.memory) inMemory += (p.second->folded.size() + p.second->start.size()) * 2;
    if (inMemory < size_t(96) << 20) {
      t->clean.assign(size_t(t->frames * 2), 0.f);t->tail.assign(size_t(t->tailMax * 2), 0.f);
      for (auto &slot : m.take) if (!slot.load()) { slot.store(t.get(), std::memory_order_release);room = true;break; }
    }
    if (room) { m.held.push_back(t);m.current = t; }
    else { s.recorder = OrArmed;s.panelUp = true;s.client[size_t(s.recordKind)].on = false;orchestraSync(e);tell(inMemory ? "NO SD CARD" : "STILL FINISHING"); }
  }
  if (auto t = m.current) {
    const int ph = t->phase.load(std::memory_order_acquire);
    if (!s.recording() && ph <= Take::Recording) t->cancel = true;
    if (ph == Take::Dropped) {
      if (s.recording()) { s.recorder = OrOff;s.panelUp = false; }
      auto &c = s.client[size_t(t->kind)];if (!c.on && s.focus != t->seat) c.seat = -1;
      t->letGo = true;m.current.reset();changed = true;
    } else {
      if (ph == Take::Recording && s.recorder == OrWaiting) { s.recorder = OrRecording;changed = true; }
      s.recordAt = float(double(t->at.load()) / double(t->frames));
      for (size_t k = 0; k < s.recordWave.size(); ++k) s.recordWave[k] = t->wave[k].load();
      if (ph >= Take::Tail) {   // the last bar is in: the seat holds the loop, and already plays it
        OrchestraLoop l;l.id = t->id;l.bars = t->bars;l.steps = t->steps;l.tempo = t->tempo;l.kind = t->kind;l.frames = t->frames;
        for (int k = 0; e.parliament && k < ParliamentPlaces; ++k) if (e.parliament->seat[size_t(k)].kind == t->kind) l.name = parliamentSeatName(e, k);
        if (l.name.empty()) l.name = parliamentKindName(t->kind);
        for (size_t k = 0; k < l.wave.size(); ++k) l.wave[k] = t->wave[k].load();
        const auto share = [&](double sent) { return t->lane > 1e-12 ? float(std::clamp(std::sqrt(sent / t->lane), 0., 1.)) : 0.f; };
        const float delay = share(t->delay), reverb = share(t->reverb);
        l.all = float(t->lane / double(t->frames * 2));
        s.library[l.id] = l;
        const auto land = [&] {
          if (t->seat < s.seats()) { auto &q = s.seat[size_t(t->seat)];q.loop = t->id;q.playing = true;q.delay = delay < .005f ? 0 : delay;q.reverb = reverb < .005f ? 0 : reverb; }
          auto &c = s.client[size_t(t->kind)];c.on = false;
          const bool open = s.focus == t->seat && e.parliamentFocusKind() == t->kind;   // (left meanwhile: nobody is at it)
          if (!open) c.seat = -1;
          s.recorder = open ? OrLooping : OrOff;++s.revision;e.revision++;
        };
        e.recorded(Action::Reserved, land);orchestraSync(e);tell("LOOP RECORDED");
        m.tails.push_back(t);m.current.reset();
      }
    }
  }
  for (size_t i = 0; i < m.tails.size();) {   // and its tail, while others are recorded: made a loop, written
    auto t = m.tails[i];
    if (t->phase.load(std::memory_order_acquire) != Take::Done) { ++i;continue; }
    auto &l = s.library[t->id];l.tail = t->tailAt.load();
    OrchestraDeck::Job job;job.loop = l;job.hold = t;job.clean = t->clean.data();job.tail = t->tail.data();job.endless = t->endless;
    m.writing[t->id] = true;m.deck.write(std::move(job));m.tails.erase(m.tails.begin() + std::ptrdiff_t(i));changed = true;
  }
  s.tailRinging = !m.tails.empty();
  // ---- the loops made and written; those only in memory written as soon as there is a card
  for (OrchestraDeck::Job job; m.deck.poll(job);) {
    if (!m.writing.erase(job.loop.id)) continue;   // (another session's)
    auto &l = s.library[job.loop.id];l = job.loop;
    if (l.onCard) m.memory.erase(l.id); else m.memory[l.id] = job.pcm;
    ++s.revision;changed = true;
    if (!l.onCard && !card.empty()) tell("CARD CANNOT BE WRITTEN");
    // the take's own memory goes once the seat plays from its loop
  }
  if (!card.empty() && m.writing.empty()) for (auto &p : m.memory) if (!s.library[p.first].onCard) {
    static std::chrono::steady_clock::time_point again{};const auto now = std::chrono::steady_clock::now();
    if (now < again) break;
    again = now + std::chrono::seconds(5);
    OrchestraDeck::Job job;job.loop = s.library[p.first];job.pcm = p.second;m.writing[p.first] = true;m.deck.write(std::move(job));break;
  }
  // ---- every seat's loop made ready to start, and those a snapshot waiting for its bar will bring
  m.deck.reclaim();
  auto source = [&](uint64_t id, OrchestraSource &src) {
    auto l = s.library.find(id);
    if (l == s.library.end() || !l->second.frames) return false;
    src.id = id;src.frames = l->second.frames;src.tail = l->second.tail;src.gain = l->second.gain;
    if (l->second.onCard) return !card.empty();
    auto p = m.memory.find(id);
    if (p == m.memory.end()) return false;
    src.pcm = p->second;return true;
  };
  const OrchestraSnapshot *coming = s.cuedSnapshot >= 0 && s.stored[size_t(s.cuedSnapshot)] ? &std::as_const(s.snapshots)[size_t(s.cuedSnapshot)] : nullptr;
  for (int k = 0; k < OrchestraSeatsMax; ++k) {
    const uint64_t now = k < s.seats() ? s.seat[size_t(k)].loop : 0, then = coming && k < int(coming->seat.size()) ? coming->seat[size_t(k)].loop : 0;
    m.deck.drop(k, now, then);
    for (uint64_t id : {now, then}) {
      OrchestraSource src;
      if (!id || !source(id, src)) continue;
      const bool playing = id == now && s.seat[size_t(k)].playing;
      if (!m.deck.cued(k, id, !src.pcm, playing)) m.deck.cue(k, src);
      if (then == now) break;
    }
  }
  for (auto &t : m.held) if (t != m.current && !t->letGo && !m.writing.count(t->id) && std::find(m.tails.begin(), m.tails.end(), t) == m.tails.end()) {   // (its loop is ready elsewhere, or gone)
    OrchestraSource src;
    if (!source(t->id, src) || m.deck.cued(t->seat, t->id, false) || t->seat >= s.seats() || s.seat[size_t(t->seat)].loop != t->id) t->letGo = true;
  }
  // ---- the loops the playheads read, in memory at their SPEED; those a snapshot will bring too
  const auto rateOf = [&](const OrchestraSeat &q, int tempo) { const auto l = s.library.find(q.loop);const bool fits = q.play.fit && l != s.library.end();return orchestraRatio(q.play.speed, fits ? orchestraBarFrames(l->second.tempo) : 0, orchestraBarFrames(tempo)); };
  std::vector<OrchestraBank::Order> orders;bool relay = false;
  const auto ask = [&](const std::vector<OrchestraSeat> &seats, int tempo) {
    bool any = false;std::vector<bool> lent(seats.size());
    for (size_t k = 0; k < seats.size(); ++k) if (const auto &q = seats[k]; q.loop && q.play.copies == OcRelay) {
      const int from = q.play.c[OcRelay][0];
      for (size_t x = 0; x < seats.size(); ++x) if (x != k && seats[x].loop && (!from || from - 1 == int(x))) lent[x] = any = true;
    }
    for (int turn = 0; turn < 2; ++turn) for (size_t k = 0; k < seats.size(); ++k) {
      const auto &q = seats[k];
      if (!q.loop || q.playing != !turn || (q.play.plain() && !lent[k])) continue;
      OrchestraBank::Order o;o.rate = rateOf(q, tempo);o.stretch = q.play.stretch && !o.rate.one();
      if (!source(q.loop, o.source)) continue;
      if (o.stretch && !m.bank.find(q.loop, o.rate, true)) { auto d = o;d.draft = true;orders.push_back(std::move(d)); }   // (heard until the real one is made)
      orders.push_back(std::move(o));
    }
    return any;
  };
  relay = ask(s.seat, s.tempo);if (coming) ask(coming->seat, coming->tempo);
  m.bank.order(orders);
  // ---- the state to the audio
  {
    Patch p;p.epoch = s.born;p.serial = ++m.serial;p.relay = relay;p.seats = s.seats();p.bar = orchestraBarFrames(s.tempo);p.fx = s.fx;p.clarity = s.clarity * .01f;p.client = s.client;
    std::array<OrchestraRoom, OrchestraSeatsMax> room{};orchestraClear(s, room);std::vector<const OrchestraRam *> used;
    for (int k = 0; k < s.seats(); ++k) {
      const auto &q = s.seat[size_t(k)];auto &to = p.seat[size_t(k)];
      to.loop = q.loop;to.playing = q.playing;to.gain = q.level / .8f;to.pan = q.pan;to.delay = q.delay;to.reverb = q.reverb;to.out = q.out;to.room = room[size_t(k)];
      to.play = q.play;to.rate = rateOf(q, s.tempo);const bool stretched = q.play.stretch && !to.rate.one();
      if (auto *l = s.loopOf(k)) {
        const int64_t its = orchestraBarFrames(l->tempo), own = l->frames / std::max(1, l->bars);const bool fits = q.play.fit && its != p.bar;
        to.bars = l->bars;to.steps = l->steps;to.measure = l->steps == 16 && std::llabs(own - its) <= 1 ? 0 : fits ? std::llround(double(own) * double(p.bar) / double(its)) : own;
        if (fits) { to.grid = p.bar;to.recorded = its; } else if (its != p.bar) to.grid = its;   // (at a tempo of its own: its own beats)
      }
      float making = -1;uint8_t refused = 0;bool drafted = false;
      if (q.loop && (relay || !q.play.plain())) {
        to.ram = m.bank.find(q.loop, to.rate, stretched);const bool real = to.ram;
        if (!real && stretched) to.ram = m.bank.find(q.loop, to.rate, true, true);
        if (to.ram) used.push_back(to.ram);
        drafted = to.ram && !real;
        if (!real && !q.play.plain()) { float at = 0;const int st = m.bank.state(q.loop, to.rate, stretched, &at);if (st == OrchestraBank::Making) making = at;else if (st != OrchestraBank::Ready) refused = st == OrchestraBank::NoRoom ? 1 : 2; }
      }
      if ((making < 0) != (s.making[size_t(k)] < 0) || int(making * 50) != int(s.making[size_t(k)] * 50) || refused != s.refused[size_t(k)] || drafted != s.drafted[size_t(k)]) changed = true;
      if (refused == 1 && s.refused[size_t(k)] != 1) tell(orchestraFits(s, k) ? std::string("LOOP TOO LONG TO FIT") : "LOOP TOO LONG FOR " + orchestraPlayValue(q.play, OpPlay, OrSpeed));
      s.making[size_t(k)] = making;s.refused[size_t(k)] = refused;s.drafted[size_t(k)] = drafted;
    }
    m.bank.settle(used, p.serial, m.adopted.load(std::memory_order_acquire));
    std::lock_guard<std::mutex> lock(m.pendingMutex);m.pending = p;m.fresh = true;
  }
  // ---- and what it reports
  {
    std::lock_guard<std::mutex> lock(m.reportMutex);const auto &r = m.rep;
    if (int(std::floor(r.beat * 2)) != int(std::floor(s.beat * 2)) || r.running != s.running) changed = true;
    s.beat = r.beat;s.running = r.running;s.meter = r.meter;s.position = r.position;s.heard = r.heard;s.dropouts = r.dropouts;s.heads = r.heads;
  }
  return changed;
}
} // namespace amalthea
