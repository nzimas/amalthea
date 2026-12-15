#!/usr/bin/env python3
"""CHOWN's recipes: src/chown_recipes.inc (and, with --placeholder-levels, a src/chown_levels.inc to build against).

Two kinds, in our own families with our own names:
- recipes begun from one of Stria's factory presets (src/chown_presets.inc), regrouped by how they sound
  (measured: brightness, low end, motion, effects), renamed;
- recipes made here, value by value, from what the engine does.
CHOWN plays one channel, Stria's PAD 1: every recipe holds it (HOLD on), PAD 2 off (its HOLD off, the X-FADE all PAD 1,
no LFO on its values), no AUTO (CHOWN has none). Its Y sits where Y MOVES' value is, so the first move of the cursor
does not jump; a Y MOVES on the X-FADE becomes LENGTH. Each recipe's level is measured afterwards by
`chown_render --balance` (src/chown_levels.inc).

Usage: tools/chown_recipes.py > src/chown_recipes.inc
       tools/chown_recipes.py --placeholder-levels > src/chown_levels.inc
"""
import re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VALUES = """Pad1X Pad1Y Volume1 Rate1 Length1 Spread1 Index1 Morph1 Attack1 Release1 Jitter1 JitterDelta1 JitterHz1 Voices Step
Shape FmWs Pad2X Pad2Y Volume2 Rate2 Length2 Spread2 Index2 Morph2 Attack2 Release2 Jitter2 JitterDelta2 JitterHz2 Octaves
Base AutoGen AutoX AutoY CarMin CarMax ModMin ModMax IntFloat Grid GeoFund GeoRatio HarmFund HarmInharm HarmNum FibFund
FibFirst ScalMin ScalMax ScalNum TempBase XFade Hold1 Hold2 Polyphony YTarget Doppler DopSpeed Chopper ChopAmtL ChopAmtR
ChopSpdL ChopSpdR Oor OorThresh OorHz OorWet Sync SyncDur SyncOver SyncPitch Arp ArpLfo ArpRange ArpDepth Reverb RevFb
RevCut RevWet Dyn DynThresh DynLow DynHigh DynRatio DynAtt DynRel""".split()
INDEX = {n: i for i, n in enumerate(VALUES)}
INIT = dict(Pad1X=0, Pad1Y=.5, Volume1=.5, Rate1=4, Length1=1, Spread1=10, Index1=0, Morph1=1, Attack1=.25, Release1=.25,
            Jitter1=0, JitterDelta1=1, JitterHz1=.05, Voices=4, Step=1, Shape=0, FmWs=0, Pad2X=.5, Pad2Y=.5, Volume2=.5,
            Rate2=4, Length2=1, Spread2=10, Index2=0, Morph2=1, Attack2=.25, Release2=.25, Jitter2=0, JitterDelta2=1,
            JitterHz2=.05, Octaves=3, Base=48, AutoGen=0, AutoX=.5, AutoY=0, CarMin=1, CarMax=1, ModMin=1, ModMax=1,
            IntFloat=0, Grid=0, GeoFund=100, GeoRatio=1.5, HarmFund=100, HarmInharm=0, HarmNum=10, FibFund=10, FibFirst=1,
            ScalMin=100, ScalMax=1000, ScalNum=10, TempBase=60, XFade=.5, Hold1=1, Hold2=1, Polyphony=15, YTarget=1,
            Doppler=0, DopSpeed=.7, Chopper=0, ChopAmtL=1.7, ChopAmtR=2.2, ChopSpdL=3, ChopSpdR=2, Oor=0, OorThresh=.77,
            OorHz=3, OorWet=.5, Sync=0, SyncDur=.02, SyncOver=2, SyncPitch=.2, Arp=0, ArpLfo=2, ArpRange=.2, ArpDepth=.9,
            Reverb=0, RevFb=.6, RevCut=1, RevWet=.5, Dyn=1, DynThresh=0, DynLow=48, DynHigh=60, DynRatio=1, DynAtt=.1,
            DynRel=.5)
assert set(INIT) == set(VALUES)
# Y MOVES' values and their ranges (chown.cpp's YTargets and Ranges)
YTARGET = {1: ("Length1", .1, 4), 2: ("Rate1", .25, 10), 3: ("Spread1", .001, 100), 4: ("Index1", 0, 4), 5: ("Morph1", 1, 8),
           6: ("Voices", 1, 8.99), 7: ("Step", 1, 9.99), 8: ("Release1", .05, .5)}
GRIDS = dict(GEO=0, HARM=1, FIB=2, SCAL=3, TEMP=4)
SHAPES = dict(FLAT=0, FALLING=1, RISING=2, LOGFALL=3, LOGRISE=4, EXPFALL=5, EXPRISE=6, VALLEY=7, PEAK=8)
LFO_SHAPES = dict(sine=0, square=1, tri=2, up=3, down=4, random=5, smooth=6)

FAMILIES = ["GLASS", "BELLS", "DRIFT", "TIDE", "SPECTRA", "SWARM", "DEEP", "RUST"]

# ---- recipes begun from Stria's factory presets: (preset, family, our name, overrides)
DERIVED = [
    (10, "GLASS", "GLINT", {}), (12, "GLASS", "TINSEL", {}), (17, "GLASS", "FILAMENT", {}), (18, "GLASS", "WHITE WIRE", {}),
    (26, "GLASS", "SLEET", {}), (28, "GLASS", "MIRROR", {}), (45, "GLASS", "HALO", {}), (46, "GLASS", "SILVER", {}),
    (48, "GLASS", "CANDLE", {}), (49, "GLASS", "STEAM WHISTLE", {}), (57, "GLASS", "CLEAR CALL", {}),
    (87, "GLASS", "SHARDS", {}), (89, "GLASS", "LENS", {}), (95, "GLASS", "STARLING", {}),
    (44, "BELLS", "WIND CHIME", {}), (52, "BELLS", "BRASS PLATE", {}), (54, "BELLS", "MONASTERY", {}),
    (58, "BELLS", "DOORBELL", {}), (82, "BELLS", "TRIANGLE", {}), (84, "BELLS", "SLEIGH", {}), (88, "BELLS", "COWBELL", {}),
    (103, "BELLS", "FANFARE", {}),
    (31, "DRIFT", "WOOL", {}), (34, "DRIFT", "CALM", {}), (35, "DRIFT", "HAYFIELD", {}), (40, "DRIFT", "LAKE", {}),
    (47, "DRIFT", "GREY DAY", {}), (50, "DRIFT", "MIST", {}), (53, "DRIFT", "SUNDOWN", {}), (62, "DRIFT", "HORIZON", {}),
    (75, "DRIFT", "AFTERGLOW", {}), (79, "DRIFT", "PALE BLUE", {}), (80, "DRIFT", "NOON", {}), (83, "DRIFT", "BLANKET", {}),
    (85, "DRIFT", "TWILIGHT", {}), (86, "DRIFT", "EMBER", {}), (90, "DRIFT", "SLUMBER", {}), (92, "DRIFT", "DRIFTWOOD", {}),
    (99, "DRIFT", "OPEN FIELD", {}),
    (1, "TIDE", "SLOSH", {}), (4, "TIDE", "TURBINE", {}), (5, "TIDE", "FERRY", {}), (13, "TIDE", "ROTOR", {}),
    (14, "TIDE", "SWING", {}), (19, "TIDE", "WHIRLPOOL", {}), (29, "TIDE", "MIGRATION", {}), (30, "TIDE", "PODS", {}),
    (39, "TIDE", "WAVERING", {}), (71, "TIDE", "FLOCK", {}), (72, "TIDE", "TIDAL", {}), (96, "TIDE", "PASSING", {}),
    (0, "SPECTRA", "NODES", {}), (15, "SPECTRA", "PEAKS", {}), (16, "SPECTRA", "RISER", {}), (27, "SPECTRA", "POLAR", {}),
    (38, "SPECTRA", "TWINKLE", {}), (42, "SPECTRA", "ECHO TONES", {}), (61, "SPECTRA", "SPRING", {}),
    (74, "SPECTRA", "PARTIALS", {}), (93, "SPECTRA", "GLIDE PATH", {}), (97, "SPECTRA", "LATTICE", {}),
    (98, "SPECTRA", "FILTER BANK", {}),
    (21, "SWARM", "MARKET", {}), (23, "SWARM", "SPRINKLER", {}), (41, "SWARM", "TICKER", {}), (56, "SWARM", "SCATTER", {}),
    (59, "SWARM", "RICE", {}), (63, "SWARM", "HUM", {}), (81, "SWARM", "BUZZ", {}), (100, "SWARM", "BLIZZARD", {}),
    (101, "SWARM", "SPARKLERS", {}), (104, "SWARM", "SOLAR WIND", {}), (105, "SWARM", "SUNSPOTS", {}),
    (106, "SWARM", "GLITTER", {}),
    (8, "DEEP", "HULL", {}), (11, "DEEP", "CHASM", {}), (22, "DEEP", "DEPTH CHARGE", {}), (24, "DEEP", "ENGINE ROOM", {}),
    (36, "DEEP", "BEDROCK", {}), (37, "DEEP", "LOW TIDE", {}), (51, "DEEP", "TUNNEL", {}), (55, "DEEP", "MUD", {}),
    (65, "DEEP", "CARGO", {}), (66, "DEEP", "VAULT", {}), (67, "DEEP", "BRINE", {}), (68, "DEEP", "MINE SHAFT", {}),
    (69, "DEEP", "CABLE", {}), (73, "DEEP", "SOOT", {}), (77, "DEEP", "OIL", {"OorThresh": .08}), (91, "DEEP", "PIT", {}),
    (102, "DEEP", "IRON LUNG", {}),
    (2, "RUST", "HAYWIRE", {}), (3, "RUST", "FURNACE", {}), (6, "RUST", "JUNKYARD", {}), (7, "RUST", "BLOWN", {}),
    (9, "RUST", "LOOSE WIRE", {}), (20, "RUST", "SCORCH", {}), (25, "RUST", "FILINGS", {}), (32, "RUST", "DIRTY SIGNAL", {}),
    (33, "RUST", "RATTLE", {}), (43, "RUST", "WORN TAPE", {}), (60, "RUST", "SPARK GAP", {}), (64, "RUST", "FERRITE", {}),
    (70, "RUST", "GRIT", {}), (76, "RUST", "BURNT", {}), (78, "RUST", "SCRAPE", {}),
    (94, "RUST", "CHAIN", {"Pad1X": .3, "OorThresh": .2}),   # (the preset is silent: PAD 1 at its grid's top, its OUT OF RANGE gate shut)
]

# ---- recipes made here. Each: name, values (INIT's for the rest), LFOs (value, shape, Hz, lo, hi: lo/hi of its range).
# Shorthands: grid=(kind, ...its values), ch1=(X, rate, length, index, morph, voices, step), ch2=(base, octaves, X, Y,
# rate, length, index, morph). Effects: reverb=(feedback, wet, cutoff), doppler=speed, chop=(amtL, amtR, spdL, spdR),
# oor=(threshold, Hz, wet), sync=(grain, overlap, pitch), arp=(lfo, range, depth).
def R(name, grid, ch1, ch2, lfos=(), **v):
    return name, grid, ch1, ch2, list(lfos), v

OWN = {
"GLASS": [
    R("THIN ICE", ("TEMP", 72), (.12, 2.2, 1.6, .25, 1, 3, 7), (72, 2, .4, .3, 1.2, 2.5, .4, 1), Shape="FALLING",
      Spread1=.8, Attack1=.05, Release1=.5, ModMin=2, ModMax=3, Spread2=1, Attack2=.05, Release2=.5, reverb=(.88, .5, .9)),
    R("PRISM", ("HARM", 220, .004, 24), (.3, 3.5, .9, .6, 2, 5, 2), (79, 2, .6, .5, 2, 1.2, .8, 2),
      [("Index1", "sine", .07, .05, .3)], Shape="VALLEY", Spread1=3, CarMax=2, ModMax=4, reverb=(.8, .45, 1)),
    R("SPLINTER", ("SCAL", 2000, 9000, 30), (.2, 6, .25, 1.2, 1, 4, 3), (84, 1, .5, .7, 3.5, .3, 1.5, 1), Attack1=.05,
      Release1=.3, Spread1=20, CarMax=3, ModMin=2, ModMax=7, IntFloat=1, reverb=(.6, .3, 1)),
    R("FROST LINE", ("GEO", 330, 1.12), (.35, 1.4, 3.2, .15, 1, 6, 1), (76, 2, .5, .4, .8, 3.5, .2, 3),
      [("Pad1X", "smooth", .05, .3, .45)], Attack1=.4, Release1=.5, Spread1=.3, Attack2=.45, Release2=.5,
      reverb=(.92, .55, .7)),
    R("HAIRLINE", ("TEMP", 84), (.05, .9, 2.5, 0, 1, 2, 7), (84, 1, .5, .2, .6, 3, 0, 1), Spread1=.1, Attack1=.1,
      Release1=.5, Jitter1=1, JitterDelta1=.1, JitterHz1=.3, Jitter2=1, JitterDelta2=.1, JitterHz2=.25, reverb=(.9, .6, 1)),
    R("MICA", ("FIB", 55, 4), (.4, 4, .6, 2.2, 1, 4, 1), (72, 3, .5, .6, 2.5, .7, 2, 1), ModMin=3.5, ModMax=3.5,
      IntFloat=1, Attack1=.05, Release1=.4, Attack2=.05, Release2=.4, reverb=(.8, .4, .9)),
    R("QUARTZ", ("HARM", 440, 0, 16), (.5, 1.8, 1.2, .8, 1, 3, 3), (69, 2, .5, .4, 1, 1.6, .6, 1), Shape="PEAK",
      sync=(.01, 3, .05), reverb=(.85, .4, 1)),
    R("LANTERN", ("TEMP", 67), (.08, 1, 2.8, .4, 3, 4, 5), (60, 2, .3, .4, .7, 3, .5, 3),
      [("Morph1", "sine", .05, .1, .4)], Attack1=.3, Release1=.5, Spread1=.5, Attack2=.3, Release2=.5,
      reverb=(.9, .5, .6)),
    R("CHIME DUST", ("SCAL", 3000, 12000, 60), (.1, 8, .18, .3, 1, 8, 5), (84, 1, .5, .8, 5, .2, .5, 1), Shape="LOGFALL",
      Spread1=40, Attack1=.05, Release1=.2, Spread2=30, Polyphony=30, reverb=(.8, .5, 1)),
    R("SALT", ("GEO", 400, 1.33), (.3, 2.6, .5, 1.5, 2, 3, 2), (79, 2, .5, .5, 1.6, .6, 1.2, 2), CarMax=2, ModMin=1.5,
      ModMax=2.5, IntFloat=1, oor=(.9, 6, .25), reverb=(.7, .35, 1)),
    R("PINHOLE", ("HARM", 1000, -.006, 12), (.2, .6, 1.8, .1, 1, 2, 4), (84, 1, .5, .3, .4, 2.2, .1, 1), Attack1=.02,
      Release1=.5, Spread1=.5, doppler=.3, reverb=(.93, .65, .5)),
    R("NEEDLES", ("TEMP", 90), (.02, 9, .12, .5, 1, 3, 2), (84, 1, .5, .5, 6, .12, .6, 1), Spread1=5, Jitter1=1,
      JitterDelta1=3, JitterHz1=4, Jitter2=1, JitterDelta2=2, JitterHz2=3, chop=(.5, .7, 7, 9), reverb=(.7, .4, 1)),
],
"BELLS": [
    R("CHAPEL", ("HARM", 196, 0, 12), (.1, .8, 3, 2, 1, 3, 2), (55, 2, .5, .6, .6, 3.5, 2, 1), Attack1=.02, Release1=.5,
      ModMin=1.4, ModMax=1.4, IntFloat=1, Attack2=.02, Release2=.5, reverb=(.9, .45, .8)),
    R("GONG", ("GEO", 55, 1.618), (.1, .3, 4, 3.5, 1, 5, 1), (31, 1, .5, .8, .25, 4, 3.5, 1), Attack1=.02, Release1=.5,
      ModMin=1.83, ModMax=1.83, IntFloat=1, Spread1=.5, Attack2=.02, Release2=.5, reverb=(.9, .4, .5)),
    R("TEMPLE", ("TEMP", 64), (.1, .6, 3, 2.5, 1, 2, 7), (64, 2, .5, .7, .5, 3.5, 2.5, 1), Attack1=.02, Release1=.5,
      ModMin=3.5, ModMax=3.5, IntFloat=1, Attack2=.02, Release2=.5, reverb=(.92, .5, .8)),
    R("CARILLON", ("TEMP", 60), (.15, 2.5, 2, 2, 1, 3, 4), (60, 2, .5, .6, 2, 2.5, 2, 1), Attack1=.02, Release1=.5,
      ModMin=2.4, ModMax=2.4, IntFloat=1, Attack2=.02, Release2=.5, reverb=(.85, .4, .9)),
    R("HANDBELL", ("HARM", 523, 0, 6), (0, 1.5, 1.5, 1.5, 1, 2, 2), (72, 1, .5, .6, 1.2, 1.8, 1.5, 1), Attack1=.02,
      Release1=.5, ModMin=3.5, ModMax=3.5, IntFloat=1, Attack2=.02, Release2=.5, reverb=(.8, .35, 1)),
    R("BOWL", ("HARM", 220, .01, 8), (0, .4, 4, .8, 1, 3, 2), (57, 1, .5, .5, .3, 4, .8, 1), Attack1=.1, Release1=.5,
      ModMin=2.76, ModMax=2.76, IntFloat=1, Spread1=.4, Attack2=.1, Release2=.5, reverb=(.93, .5, .7)),
    R("HARBOUR", ("TEMP", 55), (.05, .5, 3.5, 2, 1, 2, 5), (43, 1, .5, .6, .4, 4, 2, 1), Attack1=.02, Release1=.5,
      ModMin=1.41, ModMax=1.41, IntFloat=1, Attack2=.02, Release2=.5, doppler=.15, reverb=(.9, .45, .6)),
    R("ANVIL", ("FIB", 60, 4), (.1, 1, 1.2, 4, 1, 3, 1), (48, 2, .5, .9, .8, 1.4, 4, 1), Attack1=.02, Release1=.4,
      ModMin=2.9, ModMax=2.9, IntFloat=1, Attack2=.02, Release2=.4, oor=(1, 2, .2), reverb=(.7, .3, .8)),
    R("GAMELAN", ("TEMP", 62), (.1, 3, 1.3, 2.5, 2, 3, 5), (62, 2, .5, .6, 2.4, 1.5, 2.5, 2), Attack1=.02, Release1=.5,
      CarMax=2, ModMin=1.5, ModMax=3.5, Jitter1=1, JitterDelta1=.3, JitterHz1=.5, Spread1=3, Attack2=.02, Release2=.5,
      reverb=(.85, .4, .9)),
    R("TUBULAR", ("HARM", 147, 0, 10), (.2, .7, 3.5, 1.8, 1, 3, 3), (50, 2, .5, .6, .5, 4, 1.8, 1), Attack1=.02,
      Release1=.5, ModMin=4.2, ModMax=4.2, IntFloat=1, Attack2=.02, Release2=.5, reverb=(.9, .4, .8)),
    R("CLOCK TOWER", ("TEMP", 48), (.1, 1, 3, 3, 1, 4, 3), (36, 2, .5, .7, .5, 3.5, 3, 1), Attack1=.02, Release1=.5,
      ModMin=1.99, ModMax=1.99, IntFloat=1, Attack2=.02, Release2=.5, reverb=(.92, .45, .6)),
    R("TIN CUP", ("SCAL", 900, 4000, 14), (.2, 4, .6, 2, 1, 2, 3), (72, 2, .5, .6, 3, .7, 2, 1), Attack1=.02, Release1=.4,
      ModMin=1.73, ModMax=1.73, IntFloat=1, Attack2=.02, Release2=.4, reverb=(.7, .3, 1)),
],
"DRIFT": [
    R("SLOW CLOUD", ("TEMP", 48), (.2, .8, 4, .3, 2, 4, 7), (48, 2, .5, .4, .5, 4, .3, 2),
      [("Pad1X", "smooth", .02, .15, .3)], Attack1=.45, Release1=.5, Spread1=.6, Attack2=.45, Release2=.5,
      reverb=(.93, .55, .6)),
    R("HAZE", ("HARM", 73, 0, 20), (.2, 1.2, 3.5, .2, 1, 5, 2), (49, 2, .5, .3, .7, 4, .2, 1), Attack1=.45, Release1=.5,
      Spread1=1.5, Attack2=.45, Release2=.5, reverb=(.95, .6, .5)),
    R("DUSK", ("GEO", 65, 1.5), (.25, .6, 4, .6, 3, 4, 1), (41, 2, .5, .5, .4, 4, .5, 3), [("Morph1", "sine", .01, .2, .5)],
      Attack1=.4, Release1=.5, Attack2=.4, Release2=.5, reverb=(.9, .5, .4)),
    R("STILL AIR", ("TEMP", 60), (.1, .5, 4, 0, 1, 3, 5), (60, 1, .5, .2, .35, 4, 0, 1), Attack1=.45, Release1=.5,
      Spread1=.2, Attack2=.45, Release2=.5, reverb=(.95, .6, .8)),
    R("LULL", ("SCAL", 100, 800, 12), (.2, .9, 3, .4, 2, 3, 2), (45, 2, .5, .4, .6, 3.5, .4, 2), Attack1=.4, Release1=.5,
      Attack2=.4, Release2=.5, doppler=.1, reverb=(.9, .5, .7)),
    R("MOSS", ("FIB", 18, 5), (.2, 1, 3.5, .5, 2, 4, 1), (38, 2, .5, .5, .7, 4, .5, 2), Attack1=.45, Release1=.5, Spread1=1,
      Attack2=.45, Release2=.5, reverb=(.92, .5, .4)),
    R("SNOWFALL", ("TEMP", 72), (.1, 3, 3, .1, 1, 3, 4), (72, 2, .5, .3, 2, 3, .1, 1), Attack1=.3, Release1=.5, Spread1=.3,
      Attack2=.3, Release2=.5, Polyphony=30, reverb=(.95, .6, .7)),
    R("LONG BREATH", ("HARM", 87, 0, 16), (.15, .4, 4, 1, 4, 4, 1), (41, 2, .5, .5, .3, 4, .8, 4),
      [("Index1", "sine", .02, .1, .5)], Attack1=.5, Release1=.5, Attack2=.5, Release2=.5, reverb=(.9, .45, .4)),
    R("VESPERS", ("TEMP", 50), (.15, .7, 4, .2, 2, 4, 3), (50, 2, .5, .3, .5, 4, .2, 2), Attack1=.45, Release1=.5,
      Attack2=.45, Release2=.5, sync=(.08, 6, .01), reverb=(.95, .55, .7)),
    R("NIGHT BUS", ("GEO", 75, 1.26), (.2, 1.5, 2.5, .7, 3, 3, 2), (43, 2, .5, .5, 1, 3, .6, 3), Attack1=.3, Release1=.5,
      Attack2=.3, Release2=.5, doppler=.08, chop=(.4, .5, .7, .9), reverb=(.88, .45, .4)),
    R("SOFT FOCUS", ("SCAL", 300, 1200, 40), (.3, 2, 3, .15, 1, 6, 1), (55, 2, .5, .3, 1.2, 3.5, .15, 1), Attack1=.45,
      Release1=.5, Spread1=3, Spread2=3, Attack2=.45, Release2=.5, reverb=(.93, .55, .5)),
    R("PLATEAU", ("TEMP", 36), (.2, .5, 4, .4, 2, 4, 7), (36, 3, .5, .4, .4, 4, .4, 2), Attack1=.45, Release1=.5,
      Attack2=.45, Release2=.5, reverb=(.92, .5, .35)),
],
"TIDE": [
    R("UNDERCURRENT", ("TEMP", 48), (.15, 2, 2, .8, 2, 3, 5), (48, 2, .5, .5, 1.3, 2.4, .8, 2),
      [("Pad1X", "smooth", .06, .1, .25), ("Pad2X", "sine", .04, .3, .7)], Attack1=.3, Release1=.5, Attack2=.3,
      Release2=.5, doppler=.25, reverb=(.85, .4, .8)),
    R("ORBIT", ("HARM", 110, 0, 16), (.25, 3, 1.2, 1.2, 3, 4, 2), (55, 2, .5, .6, 2, 1.5, 1, 3),
      [("XFade", "sine", .05, .25, .75)], doppler=.6, reverb=(.8, .35, .9)),
    R("SWELL", ("GEO", 100, 1.2), (.2, 1.5, 3, .5, 2, 5, 1), (52, 2, .5, .5, 1, 3.5, .5, 2),
      [("Index1", "sine", .03, 0, .5)], Attack1=.45, Release1=.5, Attack2=.45, Release2=.5, sync=(.05, 4, .02),
      reverb=(.9, .45, .8)),
    R("WAKE", ("TEMP", 55), (.2, 4, .8, .6, 1, 3, 4), (60, 2, .5, .5, 2.5, 1, .7, 1), [("Pad2Y", "tri", .1, .2, .9)],
      sync=(.03, 3, .3), doppler=.4, reverb=(.8, .35, .9)),
    R("CAROUSEL", ("HARM", 196, 0, 10), (.2, 5, .5, .4, 1, 3, 2), (67, 2, .5, .4, 3, .6, .4, 1),
      [("Pad1X", "up", .05, 0, .6), ("Pad2X", "down", .05, .2, .8)], doppler=1, reverb=(.75, .35, 1)),
    R("PENDULUM", ("TEMP", 52), (.2, 2, 1, .3, 1, 2, 7), (52, 2, .5, .4, 2, 1, .3, 1),
      [("Pad1X", "sine", .1, .1, .3), ("Pad2X", "sine", .1, .3, .7), ("XFade", "sine", .1, .2, .8)], reverb=(.8, .35, .9)),
    R("RIPTIDE", ("SCAL", 150, 1500, 30), (.2, 6, .4, 1.8, 4, 4, 2), (43, 3, .5, .7, 4, .4, 1.8, 4),
      [("Rate1", "smooth", .2, .3, .9)], Spread1=10, doppler=1.4, sync=(.02, 2, .4), reverb=(.7, .3, .8)),
    R("EDDY", ("FIB", 33, 4), (.3, 2.5, 1.4, 1, 2, 3, 1), (48, 2, .5, .5, 1.8, 1.6, 1, 2),
      [("Spread1", "smooth", .1, 0, .1)], sync=(.06, 5, .15), reverb=(.85, .4, .8)),
    R("SPIRAL", ("GEO", 80, 1.3), (0, 3, 1, 1, 3, 3, 2), (48, 3, .5, .5, 2, 1.2, 1, 3),
      [("Pad1X", "up", .03, 0, .7), ("Pad2X", "up", .03, 0, 1)], doppler=.5, reverb=(.85, .4, .8)),
    R("TRAIN WINDOW", ("TEMP", 45), (.2, 7, .3, .8, 2, 4, 3), (45, 2, .5, .5, 4, .4, .8, 2),
      [("Pad1X", "smooth", .3, .1, .4)], chop=(1, 1.2, 2, 2.2), doppler=.9, reverb=(.7, .3, .8)),
    R("SIREN", ("HARM", 220, 0, 12), (.3, 1, 2.5, .4, 1, 2, 1), (64, 2, .5, .4, .8, 3, .4, 1), Jitter1=1, JitterDelta1=2,
      JitterHz1=.15, Jitter2=1, JitterDelta2=2, JitterHz2=.12, doppler=.3, reverb=(.85, .45, .9)),
    R("SLIPSTREAM", ("SCAL", 300, 3000, 50), (.1, 4, 1, .7, 2, 6, 3), (55, 3, .5, .5, 2.5, 1.2, .7, 2),
      [("Pad1X", "tri", .02, 0, .8), ("Pad2X", "tri", .025, 0, 1)], Spread1=4, sync=(.04, 4, .05), reverb=(.9, .45, .8)),
],
"SPECTRA": [
    R("SIEVE", ("HARM", 110, 0, 32), (.2, 2, 2, .6, 3, 6, 1), (45, 3, .5, .5, 1.5, 2, .6, 3), arp=(1, .3, .95),
      reverb=(.85, .4, .8)),
    R("LADDER", ("TEMP", 48), (.1, 3, 1.5, .5, 2, 8, 4), (48, 3, .5, .5, 2, 1.5, .5, 2), Shape="RISING", arp=(.5, .5, .9),
      reverb=(.8, .4, .8)),
    R("COMB", ("SCAL", 200, 2000, 18), (.1, 2.5, 1.8, .3, 1, 8, 1), (52, 2, .5, .4, 1.5, 2, .4, 1), arp=(3, .2, .99),
      reverb=(.8, .35, .9)),
    R("OVERTONE", ("HARM", 55, 0, 40), (.05, 1, 3.5, 0, 1, 8, 1), (33, 4, .5, .3, .7, 3.5, .2, 1), Shape="FALLING",
      Attack1=.4, Release1=.5, Attack2=.4, Release2=.5, arp=(.25, .7, .9), reverb=(.9, .4, .7)),
    R("STAIRWELL", ("HARM", 98, 0, 24), (.2, 4, .8, .8, 2, 4, 3), (50, 3, .5, .5, 3, .8, .8, 2),
      [("Pad1X", "up", .1, .05, .5)], arp=(4, .4, .9), reverb=(.75, .35, .9)),
    R("BINS", ("SCAL", 500, 8000, 64), (.2, 5, .4, .4, 1, 5, 6), (72, 2, .5, .5, 3, .5, .4, 1), Spread1=1,
      arp=(8, .1, .95), reverb=(.7, .3, 1)),
    R("WHISTLER", ("TEMP", 79), (.1, 1.2, 2, .2, 1, 2, 5), (79, 2, .5, .3, .8, 2.2, .2, 1), Jitter1=1, JitterDelta1=5,
      JitterHz1=.4, arp=(.7, .6, .85), reverb=(.9, .55, .9)),
    R("AURORA", ("GEO", 150, 1.18), (.2, 1.6, 3, .4, 3, 7, 1), (57, 3, .5, .5, 1, 3.5, .4, 3),
      [("Morph1", "sine", .02, .1, .5)], Attack1=.4, Release1=.5, Attack2=.4, Release2=.5, arp=(.3, .5, .9),
      sync=(.07, 6, .01), reverb=(.93, .5, .8)),
    R("FORMANT", ("HARM", 130, 0, 30), (.1, 6, .5, 1, 4, 5, 1), (48, 2, .5, .6, 4, .6, 1, 4),
      [("Pad1X", "smooth", .5, .05, .3)], Shape="PEAK", arp=(2, .25, .9), reverb=(.7, .3, .9)),
    R("SCANNER", ("SCAL", 100, 6000, 90), (0, 8, .2, .5, 1, 3, 9), (60, 3, .5, .5, 5, .25, .5, 1),
      [("Pad1X", "up", .08, 0, .9), ("Pad2X", "down", .06, 0, 1)], arp=(5, .15, .95), reverb=(.6, .3, 1)),
    R("STRATA", ("FIB", 21, 4), (.2, 1.4, 2.5, .7, 2, 6, 1), (41, 3, .5, .5, 1, 3, .7, 2), arp=(.4, .4, .9),
      reverb=(.88, .4, .7)),
    R("TUNING FORK", ("HARM", 440, 0, 8), (0, 1, 3, 0, 1, 1, 1), (69, 1, .5, .2, .7, 3.5, .1, 1), Attack1=.02, Release1=.5,
      arp=(.2, .8, .8), reverb=(.9, .5, .9)),
],
"SWARM": [
    R("BEES", ("HARM", 180, 0, 16), (.1, 10, .4, .8, 3, 3, 1), (54, 1, .5, .7, 9, .4, .8, 3), Spread1=25, Jitter1=1,
      JitterDelta1=.5, JitterHz1=5, Spread2=25, Polyphony=40, reverb=(.6, .25, .8)),
    R("HAIL", ("SCAL", 1500, 8000, 40), (.2, 10, .1, 1.2, 1, 4, 3), (72, 2, .5, .7, 10, .1, 1.2, 1), Attack1=.05,
      Release1=.2, Spread1=30, Attack2=.05, Release2=.2, Polyphony=30, reverb=(.7, .35, 1)),
    R("TYPEWRITER", ("TEMP", 72), (.2, 9, .1, 3, 6, 1, 1), (60, 2, .5, .8, 7, .1, 3, 6), Attack1=.05, Release1=.1,
      Jitter1=1, JitterDelta1=7, JitterHz1=6, Attack2=.05, Release2=.1, reverb=(.4, .15, 1)),
    R("CROWD", ("HARM", 140, 0, 24), (.15, 9, 1, 1, 4, 4, 2), (50, 2, .5, .7, 8, 1, 1, 4), Spread1=15, Jitter1=1,
      JitterDelta1=2, JitterHz1=3, Polyphony=40, sync=(.03, 2, .2), reverb=(.8, .35, .8)),
    R("LOCUSTS", ("GEO", 300, 1.1), (.3, 10, .3, 2, 5, 6, 1), (66, 2, .5, .9, 10, .3, 2, 5), Spread1=60, Spread2=60,
      Polyphony=40, chop=(1, 1.3, 13, 14), reverb=(.6, .25, .8)),
    R("RAIN ON TIN", ("SCAL", 800, 6000, 50), (.1, 10, .15, 2.5, 1, 3, 7), (67, 3, .5, .7, 8, .15, 2.5, 1), ModMin=1.4,
      ModMax=3.3, IntFloat=1, Attack1=.05, Release1=.3, Spread1=5, Attack2=.05, Release2=.3, Polyphony=30,
      reverb=(.7, .35, 1)),
    R("ANTHILL", ("FIB", 50, 3), (.2, 10, .15, .5, 2, 3, 1), (48, 2, .5, .5, 10, .15, .5, 2), Spread1=8, Jitter1=1,
      JitterDelta1=1, JitterHz1=8, reverb=(.5, .2, .8)),
    R("CICADAS", ("TEMP", 96), (.05, 10, .3, 1.5, 2, 2, 1), (84, 1, .5, .8, 9, .3, 1.5, 2), Spread1=50,
      chop=(.2, .3, 18, 20), reverb=(.7, .3, 1)),
    R("CHATTER", ("HARM", 200, 0, 20), (.2, 8, .2, 1.5, 4, 2, 3), (55, 3, .5, .7, 6, .25, 1.5, 4), Jitter1=1,
      JitterDelta1=5, JitterHz1=6, Jitter2=1, JitterDelta2=5, JitterHz2=6, reverb=(.6, .3, .9)),
    R("FIZZ", ("SCAL", 4000, 16000, 60), (.2, 10, .1, .2, 1, 6, 2), (84, 1, .5, .5, 10, .1, .2, 1), Spread1=100,
      Spread2=100, Polyphony=40, reverb=(.6, .3, 1)),
    R("CONFETTI", ("TEMP", 60), (.1, 9, .35, .3, 1, 3, 4), (60, 3, .5, .4, 7, .35, .3, 1), Attack1=.05, Release1=.3,
      Jitter1=1, JitterDelta1=12, JitterHz1=9, Jitter2=1, JitterDelta2=12, JitterHz2=7, reverb=(.8, .4, 1)),
    R("STAMPEDE", ("GEO", 60, 1.35), (.2, 10, .25, 2.5, 5, 4, 1), (36, 3, .5, .8, 9, .25, 2.5, 5), Spread1=20,
      doppler=1.3, reverb=(.5, .2, .7)),
],
"DEEP": [
    R("UNDERTOW", ("TEMP", 24), (.1, 1.2, 3, .8, 2, 3, 7), (24, 2, .3, .4, .8, 3.5, .7, 2), Attack1=.3, Release1=.5,
      Spread1=.5, Attack2=.3, Release2=.5, reverb=(.85, .35, .3)),
    R("BASALT", ("HARM", 41, 0, 30), (.05, 2, 1.5, 1.2, 1, 6, 2), (28, 2, .5, .5, 1.3, 1.8, 1, 1), Shape="FALLING",
      ModMax=2, reverb=(.7, .25, .25)),
    R("TAR", ("GEO", 55, 1.5), (.1, .7, 3.5, 2.5, 4, 2, 1), (31, 1, .5, .6, .5, 4, 2, 4), [("Index1", "smooth", .08, .3, .7)],
      Attack1=.4, Release1=.5, Spread1=.2, Attack2=.4, Release2=.5, reverb=(.8, .3, .2)),
    R("CELLAR", ("FIB", 20, 3), (.15, 3, .8, 1.5, 2, 3, 1), (36, 2, .5, .5, 2, .9, 1.3, 2), CarMax=2, ModMax=3,
      chop=(1.2, 1.8, 4, 5.5), reverb=(.75, .3, .3)),
    R("KEEL", ("TEMP", 28), (.05, .5, 4, .3, 1, 2, 7), (36, 1, .5, .4, .4, 4, .4, 1), Attack1=.45, Release1=.5, Jitter1=1,
      JitterDelta1=.15, JitterHz1=.1, Attack2=.45, Release2=.5, reverb=(.9, .4, .25)),
    R("SUBWAY", ("SCAL", 40, 400, 20), (.2, 5, .5, 2, 3, 4, 2), (31, 2, .5, .7, 3, .6, 2, 3), Spread1=6, CarMax=3,
      ModMax=4, IntFloat=1, doppler=.8, reverb=(.6, .25, .3)),
    R("FOG HORN", ("HARM", 65, .002, 12), (0, .4, 3.8, 1, 5, 4, 1), (33, 1, .5, .5, .3, 4, .8, 5), Shape="FALLING",
      Attack1=.45, Release1=.5, Attack2=.45, Release2=.5, doppler=.2, reverb=(.9, .45, .35)),
    R("PEAT", ("TEMP", 33), (.12, 2.5, 1, .5, 1, 3, 3), (33, 2, .5, .5, 1.5, 1.2, .6, 1), Attack1=.1, Release1=.4,
      oor=(.5, 2, .3), reverb=(.7, .3, .25)),
    R("MAGMA", ("GEO", 50, 1.25), (.15, 1.6, 2.6, 3, 6, 5, 1), (26, 2, .5, .7, 1, 3, 3, 6), [("Morph1", "tri", .03, .4, .9)],
      Attack1=.3, Release1=.5, Spread1=2, CarMax=2, ModMin=2, ModMax=5, IntFloat=1, Attack2=.3, Release2=.5,
      reverb=(.8, .3, .2)),
    R("ANCHOR", ("HARM", 55, 0, 8), (0, .3, 4, 0, 1, 1, 1), (43, 1, .5, .5, .5, 3, .8, 1), [("Spread1", "sine", .02, 0, .05)],
      Attack1=.2, Release1=.5, reverb=(.85, .3, .3)),
    R("BURROW", ("FIB", 13, 5), (.1, 6, .3, 1, 2, 4, 1), (28, 2, .5, .6, 4, .3, 1.2, 2), Spread1=3, Jitter1=1,
      JitterDelta1=1, JitterHz1=2, sync=(.03, 2, .1), reverb=(.6, .2, .3)),
    R("BLACK WATER", ("TEMP", 21), (.2, 1, 3, 1.5, 3, 4, 5), (24, 2, .5, .5, .6, 3.5, 1.5, 3),
      [("Pad2Y", "smooth", .04, .3, .7)], Attack1=.4, Release1=.5, Spread1=.8, Attack2=.4, Release2=.5, doppler=.15,
      reverb=(.95, .45, .2)),
],
"RUST": [
    R("SCRAP", ("SCAL", 100, 4000, 40), (.3, 7, .2, 3, 7, 4, 3), (36, 4, .5, .8, 5, .2, 3.5, 7), Spread1=30, CarMax=5,
      ModMax=9, IntFloat=1, oor=(.6, 8, .6)),
    R("CORRODE", ("GEO", 90, 1.4), (.25, 2.5, 1.2, 2, 5, 3, 1), (40, 3, .5, .7, 1.6, 1.4, 2.5, 5), Attack1=.1, Release1=.3,
      oor=(.4, 3, .5), chop=(3, 4, 6, 8), reverb=(.6, .2, .6)),
    R("SHORT CIRCUIT", ("TEMP", 60), (.3, 10, .1, 4, 8, 2, 1), (48, 4, .5, 1, 8, .1, 4, 8), Spread1=60, Jitter1=1,
      JitterDelta1=12, JitterHz1=5, Jitter2=1, JitterDelta2=12, JitterHz2=5, Polyphony=30, oor=(.3, 15, .7)),
    R("GRINDER", ("HARM", 30, .015, 40), (.3, 4, .6, 3.5, 6, 8, 1), (33, 2, .5, .9, 3, .6, 3.5, 6), CarMin=2, CarMax=6,
      ModMin=3, ModMax=11, IntFloat=1, chop=(6, 5, 15, 17)),
    R("STATIC", ("SCAL", 5000, 18000, 80), (.2, 10, .1, 4, 8, 8, 1), (84, 1, .5, 1, 9, .1, 4, 8), Spread1=100,
      Spread2=100, Polyphony=40, oor=(.2, 20, .4), reverb=(.5, .2, .8)),
    R("BAD SOLDER", ("FIB", 30, 2), (.3, 3, .4, 2.5, 4, 3, 2), (45, 3, .5, .7, 2, .5, 2.5, 4), sync=(.008, 1.5, .8),
      oor=(.7, 4, .5), reverb=(.5, .2, .7)),
    R("CRACKLE", ("TEMP", 40), (.4, 6, .1, 1, 1, 1, 1), (36, 5, .5, .6, 5, .1, 1, 1), Attack1=.05, Release1=.05,
      Attack2=.05, Release2=.05, oor=(.1, 25, .8), reverb=(.5, .2, .8)),
    R("FUSE BOX", ("GEO", 60, 1.9), (.3, 1.2, 2, 1, 2, 4, 1), (31, 2, .5, .5, .8, 2.5, 1.2, 2), Attack1=.2, Release1=.4,
      Attack2=.2, Release2=.4, chop=(6.6, 6.6, 20, 19), reverb=(.7, .3, .6)),
    R("BROKEN FAN", ("HARM", 80, 0, 20), (.2, 5, .8, 1.5, 3, 4, 2), (43, 2, .5, .6, 3, 1, 1.5, 3), doppler=1.2,
      chop=(2, 2.5, 11, 12), reverb=(.6, .25, .7)),
    R("GRAVEL", ("SCAL", 200, 3000, 25), (.2, 9, .15, 2, 5, 6, 2), (48, 3, .5, .7, 7, .15, 2, 5), Spread1=15,
      sync=(.015, 2, .5), reverb=(.5, .2, .8)),
    R("SANDPAPER", ("TEMP", 70), (.2, 6, .3, 3, 7, 8, 1), (60, 3, .5, .9, 5, .3, 3, 7), Spread1=80, Jitter1=1,
      JitterDelta1=6, JitterHz1=3, Spread2=80, oor=(.5, 10, .3), reverb=(.6, .3, .8)),
    R("DENT", ("FIB", 40, 3), (.25, 1.5, .5, 3.5, 1, 2, 2), (36, 3, .5, .8, 1, .6, 3, 1), Attack1=.05, Release1=.2,
      ModMin=1.41, ModMax=1.41, IntFloat=1, Attack2=.05, Release2=.2, oor=(.8, 1, .6), reverb=(.7, .3, .7)),
],
}


def presets():
    src = (ROOT / "src/chown_presets.inc").read_text()
    out = []
    for m in re.finditer(r'\{(\d+), "([^"]*)", \{([^}]*)\}, (\d+), \{(.*?)\}\},\n', src):
        vals = [float(x.rstrip("f")) for x in m.group(3).split(", ")]
        lfos = [tuple(float(y.rstrip("f")) for y in l.split(", ")) for l in re.findall(r"\{([^{}]*)\}", m.group(5))]
        lfos = [l for l in lfos if len(l) == 5][:int(m.group(4))]
        out.append((dict(zip(VALUES, vals)), lfos))
    return out


def from_pad2(v, lfos):
    """A preset that plays PAD 2 alone: its PAD 2 moved onto PAD 1 (one partial a note on a tempered grid from its BASE,
    X over the same octaves), its LFOs with it."""
    import math
    for k in ("Rate", "Length", "Spread", "Index", "Morph", "Attack", "Release", "Jitter", "JitterDelta", "JitterHz"):
        v[k + "1"] = v[k + "2"]
    top = int(12 * math.log2(22050 / (440 * 2 ** ((v["Base"] - 69) / 12)))) + 1
    v.update(Grid=4, TempBase=v["Base"], Voices=1, Step=1, Shape=0, FmWs=0,
             Pad1X=min(.95, v["Pad2X"] * 12 * v["Octaves"] / top), Pad1Y=v["Pad2Y"])
    move = {INDEX[k + "2"]: INDEX[k + "1"] for k in ("Rate", "Length", "Spread", "Index", "Morph", "Attack", "Release")}
    move[INDEX["Pad2X"]] = INDEX["Pad1X"]
    return [(move.get(int(l[0]), l[0]),) + tuple(l[1:]) for l in lfos]


SECOND = set(VALUES[VALUES.index("Pad2X"):VALUES.index("AutoY") + 1]) | {"XFade", "Hold2"}


def finish(v, lfos):
    v.update(Hold1=1, Hold2=0, AutoGen=0, XFade=0)
    if int(round(v["YTarget"])) == 8: v["YTarget"] = 1   # (no X-FADE to move: LENGTH)
    t = int(round(v["YTarget"]))
    if t in YTARGET:   # CH1's Y where Y MOVES' value is
        k, lo, hi = YTARGET[t]
        v["Pad1Y"] = min(1, max(0, (v[k] - lo) / (hi - lo)))
    out = [list(l) for l in lfos if VALUES[int(l[0])] not in SECOND]   # (PAD 2 plays nothing: no LFO on it)
    return v, out


def own(r):
    name, grid, ch1, ch2, lfos, kw = r
    v = dict(INIT)
    v.update(Reverb=0, Dyn=1, DynRatio=1, Polyphony=20)
    kind = grid[0]
    v["Grid"] = GRIDS[kind]
    keys = dict(GEO=("GeoFund", "GeoRatio"), HARM=("HarmFund", "HarmInharm", "HarmNum"), FIB=("FibFund", "FibFirst"),
                SCAL=("ScalMin", "ScalMax", "ScalNum"), TEMP=("TempBase",))[kind]
    v.update(zip(keys, grid[1:]))
    v.update(zip(("Pad1X", "Rate1", "Length1", "Index1", "Morph1", "Voices", "Step"), ch1))
    v.update(zip(("Base", "Octaves", "Pad2X", "Pad2Y", "Rate2", "Length2", "Index2", "Morph2"), ch2))
    for k, x in kw.items():
        if k == "reverb": v.update(Reverb=1, RevFb=x[0], RevWet=x[1], RevCut=x[2])
        elif k == "doppler": v.update(Doppler=1, DopSpeed=x)
        elif k == "chop": v.update(Chopper=1, ChopAmtL=x[0], ChopAmtR=x[1], ChopSpdL=x[2], ChopSpdR=x[3])
        elif k == "oor": v.update(Oor=1, OorThresh=x[0], OorHz=x[1], OorWet=x[2])
        elif k == "sync": v.update(Sync=1, SyncDur=x[0], SyncOver=x[1], SyncPitch=x[2])
        elif k == "arp": v.update(Arp=1, ArpLfo=x[0], ArpRange=x[1], ArpDepth=x[2])
        elif k == "Shape": v["Shape"] = SHAPES[x]
        else:
            assert k in v, k
            v[k] = x
    for two, one in (("Attack2", "Attack1"), ("Release2", "Release1"), ("Spread2", "Spread1")):
        if two not in kw: v[two] = v[one]   # (CH2 shapes its notes as CH1 does, unless the recipe says otherwise)
    lf = [(INDEX[k], LFO_SHAPES[s], hz, lo, hi) for k, s, hz, lo, hi in lfos]
    return (name,) + finish(v, lf)


def lit(x):
    s = repr(float(x))
    return s + "f" if "e" in s or "." in s else s + ".0f"


def recipes():
    pre = presets()
    assert len(pre) == 107, len(pre)
    used = sorted(d[0] for d in DERIVED)
    assert used == list(range(len(pre))), "every factory preset once"
    out = []
    for fam in FAMILIES:
        for r in OWN[fam]:
            out.append((fam,) + own(r))
        for raw, f, name, over in DERIVED:
            if f != fam: continue
            v, lfos = dict(pre[raw][0]), pre[raw][1]
            if v["Hold1"] < .5: lfos = from_pad2(v, lfos)
            v.update(over)
            out.append((fam, name) + finish(v, lfos))
    names = [f"{f} / {n}" for f, n, _, _ in out]
    assert len(set(names)) == len(names), "names unique"
    assert len(set(n for _, n, _, _ in out)) == len(out), "every name once, whatever its family"
    return out


def main():
    rs = recipes()
    if "--placeholder-levels" in sys.argv:
        print("// Placeholder (tools/chown_recipes.py --placeholder-levels): replace with `chown_render --balance`.")
        print("static const float ChownRecipeLevels[][4] = {")
        for _, _, v, _ in rs: print("  {%s, 0.0f, -20.0f, -14.0f}," % lit(v["Volume1"]))
        print("};")
        return
    out = ["// Generated by tools/chown_recipes.py: CHOWN's recipes, ours (some begun from Stria's factory presets). Do not",
           "// edit; change the tool and run it again, then `chown_render --balance` for src/chown_levels.inc.",
           "// {family, name, values (ChownValue order, Stria's units), lfo count, lfos {value, shape, hz, lo, hi}}",
           "static const char *const ChownRecipeFamilyNames[] = {" + ", ".join(f'"{f}"' for f in FAMILIES) + "};",
           "struct ChownRecipeDef { int family; const char *name; float v[%d]; int lfos; float lfo[8][5]; };" % len(VALUES),
           "static const ChownRecipeDef ChownRecipeDefs[] = {"]
    for fam, name, v, lfos in rs:
        lf = ", ".join("{%d, %d, %s, %s, %s}" % (int(l[0]), int(l[1]), lit(l[2]), lit(l[3]), lit(l[4])) for l in lfos) or "{0}"
        out.append('  {%d, "%s", {%s}, %d, {%s}},' % (FAMILIES.index(fam), name, ", ".join(lit(v[k]) for k in VALUES),
                                                     len(lfos), lf))
    out.append("};")
    print("\n".join(out))


if __name__ == "__main__":
    main()
