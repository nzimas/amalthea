// LOCKS on a GRANOLA track (granola.hpp): ENTER on a parameter locks it, and no draw touches it until ENTER frees it.
// Every draw goes its own way; then what is locked is put back as it was (granolaKeepLocked), so a new draw needs only
// that one call after it. A lock is a number: the page's play mode * 1000 + its cell's (one numbering for the cloud, MANGLER,
// BALLSY, FUGITIVE and BRICKLAYER, which share LEVEL, PITCH, PAN and WIDTH).
#include "granola.hpp"
#include <algorithm>
#include <utility>
namespace amalthea {
namespace {
constexpr int Span = 1000, PanLock = 90, WidthLock = 91, NotesLock = 92, HeadLock = 100, PinLock = 500, HolosSpan = 32, LilSpan = 20;
static_assert(GranolaAllParams <= PanLock && WSL_NPARAM <= PinLock && HolosValues <= HolosSpan && GranolaLilCells <= LilSpan, "the locks' numbers");
bool shares(int play) { return play == PlayGrains || play == PlayMangler || play == PlayBallsy || play == PlayFugitive || play == PlayBricks; }

int16_t *lilField(lil_ch_t &p, int cell) {
  switch (cell) {
  case LcInput: return &p.src;
  case LcGain: return &p.gain;
  case LcLimit: return &p.lim;
  case LcFreq: return &p.mfreq;
  case LcMid: return &p.mgain;
  case LcProtect: return &p.over;
  case LcSend1: return &p.send1;
  case LcSend2: return &p.send2;
  case LcLevel: return &p.level;
  case LcPan: return &p.pan;
  }
  return nullptr;
}
// The MOD MATRIX destination that moves what is locked, on the track as it plays now (-1: none).
int destOf(const GranolaTrackState &t, int lock) {
  const int play = lock / Span, id = lock % Span;
  if (play == PlayGrains) {
    if (!shares(t.play())) return id == PanLock ? int(GdPan) : id == WidthLock ? int(GdWidth) : -1;
    if (id == PanLock) return GdPan;
    if (id == WidthLock) return GdWidth;
    const int p = id >= HeadLock ? FgDirection + (id - HeadLock) % FugitiveHeadParams : id, d = granolaDestOfParam(p);
    return d >= 0 && granolaParamOfDest(d, t.play()) == p ? d : -1;
  }
  if (play != t.play()) return -1;
  switch (play) {
  case PlayLilliput: return granolaLilDestOfCell(id % LilSpan);
  case PlayWeasel: return id < PinLock ? granolaWslDestOfParam(id) : -1;
  case PlayHolos: return granolaHolosDestOfParam(t.hol, id / HolosSpan, id % HolosSpan);
  case PlayAtom: return granolaAtomDestOfCell(id);
  case PlayChown: return granolaChownDestOfValue(id);
  case PlayTesty: return granolaTestyDestOfValue(id);
  case PlayCircuits: return granolaCircuitsDestOfValue(id);
  case PlayGarden: return granolaGardenDestOfValue(id);
  case PlayAudrey: return granolaAudreyDestOfValue(id);
  case PlayLyra: return granolaLyraDestOfValue(id);
  case PlayHumus: return granolaHumusDestOfValue(id);
  case PlayKnossos: return id < KnossosCellIn ? granolaKnossosDestOfValue(id) : -1;
  case PlayLuna: return granolaLunaDestOfValue(id);
  case PlayThrifty: return granolaThriftyDestOfValue(id);
  }
  return -1;
}
} // namespace

bool GranolaTrackState::locked(int lock) const { return lock >= 0 && std::binary_search(locks.begin(), locks.end(), uint16_t(lock)); }

int granolaLockOfParam(const GranolaTrackState &t, int param) {
  if (param == GranolaPanCell) return PanLock;
  if (param == GranolaWidthCell) return WidthLock;
  if (param < 0 || param >= GranolaAllParams) return -1;
  return granolaIsFugitiveHead(param) ? HeadLock + t.fugSelected() * FugitiveHeadParams + (param - FgDirection) : param;   // (each head its own)
}
int granolaLockOfNotes() { return NotesLock; }
int granolaLockOfCell(int play, int cell) { return cell < 0 || cell >= Span || shares(play) ? -1 : play * Span + cell; }
int granolaLockOfLil(int channel, int cell) { return granolaLockOfCell(PlayLilliput, channel * LilSpan + cell); }
int granolaLockOfPin(int source, int dest) { return granolaLockOfCell(PlayWeasel, PinLock + source * WSL_NDST + dest); }
int granolaLockOfHolos(int unit, int param) { return granolaLockOfCell(PlayHolos, unit * HolosSpan + param); }

bool granolaLockable(int lock) {
  if (lock < 0) return false;
  const int play = lock / Span, id = lock % Span;
  switch (play) {
  case PlayGrains: return id < GranolaAllParams ? !granolaIsFugitiveHead(id) : id == PanLock || id == WidthLock || id == NotesLock || (id >= HeadLock && id < HeadLock + FugitiveHeads * FugitiveHeadParams);
  case PlayLilliput: return id / LilSpan < LIL_NCH && id % LilSpan < GranolaLilCells;
  case PlayWeasel: return id < WSL_NPARAM || (id >= PinLock && id < PinLock + WSL_NSRC * WSL_NDST);
  case PlayHolos: return id / HolosSpan < HolosUnits && id % HolosSpan < HolosValues;
  case PlayAtom: return id < AtomValues || (id >= GranolaAtomEnv && id < GranolaAtomEnv + AtomEnvelopes) || (id >= GranolaAtomOption && id < GranolaAtomOption + AtomOptions);
  case PlayChown: return id < ChownValues;
  case PlayTesty: return id < TestyValues;
  case PlayCircuits: return id < CircuitsValues;
  case PlayGarden: return id < GardenValues;
  case PlayAudrey: return id < AudreyValues;
  case PlayLyra: return id < LyraValues;
  case PlayHumus: return id < HumusValues;
  case PlayLuna: return id < granolaLunaCells();
  case PlayThrifty: return id < ThriftyParams;
  case PlayKnossos: return id < KnossosValues || (id >= KnossosCellIn && id < KnossosCellIn + KnossosIns) || (id >= KnossosCellBit && id < KnossosCellBit + KnossosSeqs * KnossosBits);
  }
  return false;
}

int granolaLockHere(const GranolaState &g, bool shift) {
  const size_t k = size_t(g.selected);const auto &t = g.track[k];
  const int play = t.play();
  auto pick = [](const int *list, int count, int at) { return count < 1 ? -1 : list[at < count ? at : 0]; };
  int list[32];int cell = -1;
  if (play == PlayBricks && granolaBrickArea(g, int(k)) != BaCells) return NotesLock;   // (the sequence as a whole)
  switch (play) {
  case PlayLilliput: return granolaLockOfLil(g.lilChannel[k], g.lilCell);
  case PlayWeasel: {
    if (g.wslPatch) return granolaLockOfPin(std::clamp(g.wslSrc, 0, WSL_NSRC - 1), std::clamp(g.wslDst, 0, WSL_NDST - 1));
    const int m = g.wslModule[k] < WSL_MODULES ? g.wslModule[k] : 0;
    cell = pick(list, wsl_module_params(m, list), g.wslCell[size_t(m)]);
    break;
  }
  case PlayHolos: {
    int unit = g.holPanel[k];const int units = granolaHolosRowUnits(t.hol, g.holRow[k] & 1, list);
    if (std::find(list, list + units, unit) == list + units) unit = list[0];   // (its module is gone: the row's first, as the page has it)
    if (unit >= HolosUnits || t.hol.unit[size_t(unit)].kind == HkNone) return -1;   // (MACROS, SCOPE)
    const int p = pick(list, holosShown(t.hol.unit[size_t(unit)], list), g.holCell[k][size_t(unit)]);
    return p < 0 ? -1 : granolaLockOfHolos(unit, p);
  }
  case PlayAtom: { const int pn = g.atomPanel[k] < GranolaAtomPanels ? g.atomPanel[k] : 0; cell = pick(list, granolaAtomCells(pn, list), g.atomCell[k][size_t(pn)]); break; }
  case PlayChown: { const int pn = g.chwPanel[k] < GranolaChownPanels ? g.chwPanel[k] : 0; cell = pick(list, granolaChownCells(t.chw, pn, list), g.chwCell[k][size_t(pn)]); break; }
  case PlayTesty: { const int pn = g.tstPanel[k] < GranolaTestyPanels ? g.tstPanel[k] : 0; cell = pick(list, granolaTestyCells(t.tst, pn, list), g.tstCell[k][size_t(pn)]); break; }
  case PlayCircuits: { const int pn = g.crcPanel[k] < GranolaCircuitsPanels ? g.crcPanel[k] : 0; cell = pick(list, granolaCircuitsCells(pn, list), g.crcCell[k][size_t(pn)]); break; }
  case PlayGarden: { const int pn = g.gdnPanel[k] < GardenPanels ? g.gdnPanel[k] : 0; cell = pick(list, granolaGardenCells(pn, list), g.gdnCell[k][size_t(pn)]); break; }
  case PlayAudrey: { const int pn = g.audPanel[k] < AudreyPanels ? g.audPanel[k] : 0; cell = pick(list, audreyPanelCells(pn, list), g.audCell[k][size_t(pn)]); break; }
  case PlayLyra: { const int pn = g.lyrPanel[k] < LyraPanels ? g.lyrPanel[k] : 0; cell = pick(list, lyraPanelCells(pn, list), g.lyrCell[k][size_t(pn)]); break; }
  case PlayHumus: { const int pn = g.humPanel[k] < HumusPanels ? g.humPanel[k] : 0; cell = pick(list, humusPanelCells(pn, list), g.humCell[k][size_t(pn)]); break; }
  case PlayKnossos: { const int pn = g.knoPanel[k] < KnossosPanels ? g.knoPanel[k] : 0; cell = pick(list, knossosPanelCells(pn, list), g.knoCell[k][size_t(pn)]); break; }
  case PlayLuna: cell = g.lunAt[k]; break;
  case PlayThrifty: { const int q = g.thrSection[k] < ThriftySections ? g.thrSection[k] : 0; cell = pick(list, thriftySectionControls(q, list), g.thrCell[k][size_t(q)]); break; }
  default: return granolaLockOfParam(t, granolaShifted(granolaCellParam(granolaCellOf(g.param), play), shift, play));
  }
  const int lock = granolaLockOfCell(play, cell);
  return granolaLockable(lock) ? lock : -1;   // (KNOSSOS's buttons are pressed, not set)
}
bool granolaEnterPlays(const GranolaState &g) {
  const auto &t = g.track[size_t(g.selected)];
  return t.humus || (t.laying() && granolaBrickArea(g, g.selected) != BaCells) || (t.knossos && g.knoPanel[size_t(g.selected)] == KpBits) || (t.luna && granolaLunaSocket(g.lunAt[size_t(g.selected)]));   // (LUNA's sockets: a cable is taken)
}

void granolaToggleLock(GranolaTrackState &t, int lock) {
  if (!granolaLockable(lock)) return;
  const auto at = std::lower_bound(t.locks.begin(), t.locks.end(), uint16_t(lock));
  if (at != t.locks.end() && *at == lock) t.locks.erase(at); else t.locks.insert(at, uint16_t(lock));
}
void granolaUnlockModule(GranolaTrackState &t, int unit) {
  t.locks.erase(std::remove_if(t.locks.begin(), t.locks.end(), [&](int l) { return l / Span == PlayHolos && l % Span / HolosSpan == unit; }), t.locks.end());
}

void granolaKeepLocked(GranolaTrackState &t, const GranolaTrackState &was) {
  if (t.locks.empty()) return;
  std::vector<std::pair<int, int>> knobs;   // HOLOS's: a module goes with its knob
  std::vector<int> luna, thrifty;bool bits = false;
  for (const int lock : t.locks) {
    if (!granolaLockable(lock)) continue;
    const size_t id = size_t(lock % Span);
    switch (lock / Span) {
    case PlayGrains:
      if (id == PanLock) t.pan = was.pan;
      else if (id == WidthLock) t.width = was.width;
      else if (id == NotesLock) { t.brickNote = was.brickNote; t.brickCount = was.brickCount; }
      else if (id >= HeadLock) { const size_t h = (id - HeadLock) / FugitiveHeadParams, p = (id - HeadLock) % FugitiveHeadParams; t.fugHead[h][p] = was.fugHead[h][p]; }
      else t.at(int(id)) = was.at(int(id));
      break;
    case PlayLilliput: { const int cell = int(id) % LilSpan; lil_ch_t from = was.lil.ch[id / LilSpan]; *lilField(t.lil.ch[id / LilSpan], cell) = *lilField(from, cell); if (cell == LcMid) t.lil.ch[id / LilSpan].mtype = from.mtype; break; }   // (MID: a peak's gain or a notch's width, by its type)
    case PlayWeasel:
      if (id < PinLock) t.wsl.v[id] = was.wsl.v[id];
      else { const size_t p = id - PinLock; t.wsl.pin[p / WSL_NDST][p % WSL_NDST] = was.wsl.pin[p / WSL_NDST][p % WSL_NDST]; }
      break;
    case PlayHolos: knobs.emplace_back(int(id) / HolosSpan, int(id) % HolosSpan); break;
    case PlayAtom:
      if (id >= size_t(GranolaAtomOption)) t.atm.option[id - GranolaAtomOption] = was.atm.option[id - GranolaAtomOption];
      else if (id >= size_t(GranolaAtomEnv)) for (size_t v : {size_t(AvGateShape), size_t(AvGateAt)}) { v += 2 * (id - GranolaAtomEnv); t.atm.v[v] = was.atm.v[v]; }
      else t.atm.v[id] = was.atm.v[id];
      break;
    case PlayChown:
      t.chw.v[id] = was.chw.v[id];
      // what sweeps it stays too: its own LFO as it was, and no new one
      for (auto &l : t.chw.lfo) if (l.value == int(id)) l.value = -1;
      for (size_t i = 0; i < t.chw.lfo.size(); ++i) if (was.chw.lfo[i].value == int(id)) t.chw.lfo[i] = was.chw.lfo[i];
      break;
    case PlayTesty: t.tst.v[id] = was.tst.v[id]; break;
    case PlayCircuits: t.crc.v[id] = was.crc.v[id]; break;
    case PlayGarden: t.gdn.v[id] = was.gdn.v[id]; break;
    case PlayAudrey: t.aud.v[id] = was.aud.v[id]; break;
    case PlayLyra: t.lyr.v[id] = was.lyr.v[id]; break;
    case PlayHumus: t.hum.v[id] = was.hum.v[id]; break;
    case PlayLuna: luna.push_back(int(id)); break;
    case PlayThrifty: thrifty.push_back(int(id)); break;
    case PlayKnossos:
      if (id >= size_t(KnossosCellBit)) {
        const size_t s = (id - KnossosCellBit) / KnossosBits, b = (id - KnossosCellBit) % KnossosBits;
        t.kno.seq.bits[s] = uint8_t((t.kno.seq.bits[s] & ~(1u << b)) | (was.kno.seq.bits[s] & (1u << b)));
        t.kno.seq.cv[s][b] = was.kno.seq.cv[s][b];bits = true;
      } else if (id >= size_t(KnossosCellIn)) t.kno.cable[id - KnossosCellIn] = was.kno.cable[id - KnossosCellIn];
      else t.kno.v[id] = was.kno.v[id];
      break;
    }
  }
  if (bits && !(t.kno.seq == was.kno.seq)) t.kno.stamp = knossosStamp();   // (the voice takes the steps up)
  granolaThriftyKeep(t, was, thrifty);
  granolaLunaKeep(t, was, luna);   // (one new patch for them all)
  if (!knobs.empty()) {
    const HolosPatch drawn = t.hol;
    holosKeep(t.hol, was.hol, knobs);
    if (!holosSameStructure(drawn, t.hol)) ++t.holBuild;
  }
  // What moves it stays as well: the LFOs' routes to it, and whether the right stick does.
  for (const int lock : t.locks) {
    const int d = destOf(t, lock);
    if (d < 0) continue;
    for (int k = 0; k < GranolaLfos; ++k) {
      auto &l = t.lfo[size_t(k)];const auto &old = was.lfo[size_t(k)];
      auto &route = t.mod[size_t(d)][size_t(k)];route = was.mod[size_t(d)][size_t(k)];
      if (!route) continue;
      if (old.shape != GLfoOff && l.shape == GLfoOff) l = old;        // (its LFO goes on)
      else if (old.shape == GLfoOff && l.shape != GLfoOff) route = 0;   // (a route that slept is not woken)
    }
    t.stick[size_t(d)] = was.stick[size_t(d)];
  }
  granolaStickYield(t);
}
} // namespace amalthea
