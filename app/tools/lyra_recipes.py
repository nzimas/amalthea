#!/usr/bin/env python3
"""LYRA's recipes (src/lyra_recipes.inc), drawn family by family from the shapes below, seeded, so the file is the same
each time. Every value is a knob's or a switch's place on the panel (0 .. 1, switches whole), mapped as src/lyra.cpp maps
it, and the two hands that play the sensors. The first is the manual's first step, THE ORGAN. Sessions hold a recipe by
its place: append, never reorder (add families at the end, raise COUNT only at the end).

  python3 tools/lyra_recipes.py > src/lyra_recipes.inc

The families follow how the instrument is played: the manual's five steps (organ, FM in two loops and in one, the LFO,
the delay, the distortion) and what players do past them. Each VOLUME comes from tools/lyra_level.cpp
(tools/lyra_volumes.txt), which brings every recipe near the same loudness.
"""
import math
import random

HAND = ["PLATE", "REACH", "GESTURE", "PRESSURE", "PLACE", "RATE", "SYNC", "CHANCE"]
PAIR = ["MOD", "SHARP", "SOURCE", "FAST"]
KNOBS = ([f"H{h}_{k}" for h in (1, 2) for k in HAND] + [f"TUNE{k}" for k in range(1, 9)] +
         [f"P{q}_{k}" for q in ("12", "34", "56", "78") for k in PAIR] +
         ["PITCH1", "PITCH2", "HOLD1", "HOLD2", "STRUCTURE", "TOTALFB", "VIBRATO", "FREQA", "FREQB", "ANDOR", "LINK",
          "TIME1", "TIME2", "MOD1", "MOD2", "SELF", "WAVE", "FB", "DMIX", "DRIVE", "XMIX", "VOLUME", "SKIN", "KEY", "INPUT"])
assert len(KNOBS) == 65
PAIRS = ("12", "34", "56", "78")
REST, STROKE, TAP, ROLL, SWELL, SLIDE, CHORD, GRAZE = range(8)
VOICES, OFF, LFO = range(3)
BASE = [20, 20, 40, 40, 40, 40, 80, 80]


def tune(voice, hz):          # TUNE's place for a pitch (PITCH at .85)
    return min(1, max(0, math.log2(hz / BASE[voice]) / 7))


def lfo(hz):                  # FREQ A / B for a rate
    return min(1, max(0, math.log(hz / .03) / math.log(2000)))


def delay(s):                 # TIME for seconds
    return min(1, max(0, math.log(s / .005) / math.log(240)))


def rate(hz):                 # a hand's RATE (free) for a rate
    return min(1, max(0, math.log(hz / .05) / math.log(240)))


def sync(step):               # a hand's RATE (synced) for one of the 14 lengths, 0 = 4 bars .. 13 = 1/32
    return (step + .5) / 14


def u(r, a, b):
    return a + (b - a) * r.random()


def base():
    v = {k: 0.0 for k in KNOBS}
    for h in (1, 2):
        v.update({f"H{h}_PLATE": 0, f"H{h}_REACH": 1, f"H{h}_GESTURE": REST, f"H{h}_PRESSURE": .7, f"H{h}_PLACE": .5,
                  f"H{h}_RATE": rate(.4), f"H{h}_SYNC": 0, f"H{h}_CHANCE": .85})
    for q in PAIRS:
        v.update({f"P{q}_MOD": .3, f"P{q}_SHARP": .25, f"P{q}_SOURCE": OFF, f"P{q}_FAST": 0})
    v.update(PITCH1=.85, PITCH2=.85, FREQA=lfo(.7), FREQB=lfo(1.3), TIME1=delay(.12), TIME2=delay(.21), FB=.3, DMIX=.35,
             DRIVE=.25, XMIX=0, VOLUME=.8, SKIN=.5, KEY=0, INPUT=.5)
    return v


def tuning(v, hz):            # eight pitches, voice by voice
    for k, f in enumerate(hz):
        v[f"TUNE{k + 1}"] = tune(k, f)


def hand(v, h, plate, reach, gesture, pressure, rate_, chance=.85, place=.5, synced=None):
    v[f"H{h}_PLATE"] = plate      # 0 lifted, 1 .. 8
    v[f"H{h}_REACH"] = reach - 1
    v[f"H{h}_GESTURE"] = gesture
    v[f"H{h}_PRESSURE"] = pressure
    v[f"H{h}_PLACE"] = place
    v[f"H{h}_CHANCE"] = chance
    if synced is None:
        v[f"H{h}_RATE"] = rate(rate_)
        v[f"H{h}_SYNC"] = 0
    else:
        v[f"H{h}_RATE"] = sync(synced)
        v[f"H{h}_SYNC"] = 1


# Just intervals the voices are tuned by (the instrument is not tempered: its player builds the scale by ear).
CHORDS = [
    [1, 3 / 2, 2, 5 / 2, 3, 4, 5, 6],            # the harmonic series, open
    [1, 2, 3 / 2 * 2, 5 / 4 * 4, 3, 4, 6, 15 / 2],   # a major ninth chord's tones, spread
    [1, 3 / 2, 2, 12 / 5, 3, 18 / 5, 4, 6],      # minor, open
    [1, 4 / 3, 2, 8 / 3, 3, 4, 16 / 3, 6],       # fourths and fifths
    [1, 9 / 8, 3 / 2, 2, 9 / 4, 3, 4, 9 / 2],    # suspended, the ninth in it
    [1, 2, 7 / 4 * 2, 3, 4, 7 / 2 * 2, 6, 8],    # the seventh harmonic
    [1, 3 / 2, 15 / 8, 2, 5 / 2, 3, 15 / 4, 5],  # major seventh
    [1, 6 / 5, 3 / 2, 2, 12 / 5, 3, 4, 24 / 5],  # minor triad, close above an open bass
]


def chord(r, root, spread=1.0, detune=4):
    c = r.choice(CHORDS)
    hz = [root * x ** spread * 2 ** (u(r, -detune, detune) / 1200) for x in c]
    out = []
    for k, f in enumerate(hz):      # each into its voice's reach
        lo, hi = BASE[k] * 1.05, BASE[k] * 120
        while f < lo:
            f *= 2
        while f > hi:
            f /= 2
        out.append(f)
    return out


def side_hands(v, r, gestures, pressure=(.55, .9), rates=(.15, 1.2), chance=(.6, .95), reach=(2, 4), place=(.4, .6)):
    """The usual two hands: the left over 1234, the right over 5678."""
    for h, first in ((1, 1), (2, 5)):
        n = r.randint(*reach)
        hand(v, h, first + r.randint(0, 4 - n), n, r.choice(gestures), u(r, *pressure), u(r, *rates), u(r, *chance), u(r, *place))


def organ(r):
    v = base()
    tuning(v, chord(r, u(r, 55, 98)))
    side_hands(v, r, [ROLL, CHORD, REST, SWELL, ROLL], rates=(.12, .9))
    v.update(TIME1=delay(u(r, .06, .25)), TIME2=delay(u(r, .12, .4)), FB=u(r, .2, .42), DMIX=u(r, .25, .45), DRIVE=u(r, .1, .3))
    for q in PAIRS:
        v[f"P{q}_SHARP"] = u(r, .05, .45)
    v["VIBRATO"] = 1 if r.random() < .4 else 0
    v["KEY"] = 1 if r.random() < .3 else 0
    return v


def drone(r):
    v = organ(r)
    side = r.randint(1, 2)
    v[f"HOLD{side}"] = u(r, .55, .85)
    hand(v, side, 0, 1, REST, .6, .3)
    other = 3 - side
    first = 1 if other == 1 else 5
    n = r.randint(1, 3)
    hand(v, other, first + r.randint(0, 4 - n), n, r.choice([SLIDE, ROLL, SWELL, TAP, STROKE]), u(r, .45, .85), u(r, .1, .7), u(r, .5, .9))
    for q in PAIRS:
        v[f"P{q}_SOURCE"] = r.choice([OFF, OFF, VOICES])
        v[f"P{q}_MOD"] = u(r, .15, .4)
    v.update(FB=u(r, .3, .48), DMIX=u(r, .3, .5), TIME1=delay(u(r, .15, .45)), TIME2=delay(u(r, .25, .6)))
    return v


def loops(r, one):
    v = base()
    tuning(v, chord(r, u(r, 45, 110), spread=u(r, .9, 1.1), detune=12))
    side_hands(v, r, [REST, ROLL, CHORD, SWELL, SLIDE], rates=(.1, .8))
    v["STRUCTURE"] = 1 if one else 0
    for q in PAIRS:
        v[f"P{q}_SOURCE"] = VOICES if r.random() < .85 else OFF
        v[f"P{q}_MOD"] = u(r, .35, .62)
        v[f"P{q}_SHARP"] = u(r, .05, .6)
    v.update(FB=u(r, .2, .45), DMIX=u(r, .2, .45), DRIVE=u(r, .1, .35), XMIX=u(r, 0, .3))
    if r.random() < .4:
        v[f"HOLD{r.randint(1, 2)}"] = u(r, .4, .7)
    return v


def feral(r):
    v = loops(r, r.random() < .5)
    for q in PAIRS:
        v[f"P{q}_MOD"] = u(r, .7, .95)
        v[f"P{q}_SOURCE"] = VOICES
    v[f"HOLD{r.randint(1, 2)}"] = u(r, .45, .8)
    v.update(XMIX=u(r, .1, .5), DRIVE=u(r, .2, .55), FB=u(r, .25, .5))
    return v


def pulse(r):
    v = organ(r)
    v.update(FREQA=lfo(u(r, .8, 9)), FREQB=lfo(u(r, .3, 6)), ANDOR=r.randint(0, 1), LINK=r.randint(0, 1))
    for q in PAIRS:
        v[f"P{q}_SOURCE"] = LFO if r.random() < .7 else OFF
        v[f"P{q}_MOD"] = u(r, .3, .62)
    side_hands(v, r, [REST, SWELL, CHORD], rates=(.05, .3), chance=(.75, 1))
    v.update(SELF=0, WAVE=r.randint(0, 1), MOD1=u(r, 0, .35), MOD2=u(r, 0, .35))
    if r.random() < .5:
        v[f"HOLD{r.randint(1, 2)}"] = u(r, .5, .8)
    return v


def swarm(r):
    v = loops(r, True)
    v["TOTALFB"] = 1
    for q in PAIRS:
        v[f"P{q}_SOURCE"] = r.choice([LFO, LFO, VOICES])
        v[f"P{q}_MOD"] = u(r, .3, .7)
    v.update(FB=u(r, .35, .56), DMIX=u(r, .3, .55), DRIVE=u(r, .2, .6), XMIX=u(r, .1, .5), SELF=r.randint(0, 1), MOD1=u(r, .05, .4), MOD2=u(r, .05, .4))
    return v


def resonance(r):
    v = organ(r)
    v.update(TIME1=delay(u(r, .008, .09)), TIME2=delay(u(r, .012, .14)), FB=u(r, .53, .66), DMIX=u(r, .45, .75), MOD1=u(r, 0, .2), MOD2=u(r, 0, .2), SELF=0)
    side_hands(v, r, [TAP, STROKE, ROLL, GRAZE], rates=(.2, 1.5), chance=(.5, .9))
    return v


def selfish(r):
    v = organ(r)
    v.update(SELF=1, FB=u(r, .45, .6), MOD1=u(r, .25, .7), MOD2=u(r, .25, .7), TIME1=delay(u(r, .03, .4)), TIME2=delay(u(r, .05, .6)), DMIX=u(r, .45, .7))
    side_hands(v, r, [TAP, STROKE, SWELL, GRAZE, REST], rates=(.1, 1), chance=(.5, .9))
    return v


def chorus(r):
    v = organ(r)
    v.update(TIME1=delay(u(r, .005, .012)), TIME2=delay(u(r, .007, .02)), FB=u(r, .1, .35), DMIX=u(r, .4, .55), SELF=0, WAVE=0,
             MOD1=u(r, .3, .6), MOD2=u(r, .3, .6), FREQA=lfo(u(r, .1, .8)), FREQB=lfo(u(r, .15, 1.2)), VIBRATO=1)
    return v


def grit(r):
    v = loops(r, r.random() < .5)
    tuning(v, chord(r, u(r, 28, 55), detune=20))
    for q in PAIRS:
        v[f"P{q}_SHARP"] = u(r, .6, 1)
        v[f"P{q}_SOURCE"] = r.choice([VOICES, VOICES, OFF, LFO])
    v.update(DRIVE=u(r, .6, 1), XMIX=u(r, .6, 1), FB=u(r, .2, .45))
    side_hands(v, r, [TAP, CHORD, STROKE, REST], rates=(.2, 2), chance=(.6, .95))
    return v


def raga(r):
    v = base()
    sa = u(r, 55, 82)
    pa = sa * 3 / 2
    # the drone side: Sa, Pa, Sa, Sa an octave up (a tanpura's four strings), held
    melody = [1, 9 / 8, 5 / 4, 4 / 3, 3 / 2, 27 / 16, 15 / 8, 2, 16 / 15, 6 / 5, 45 / 32, 8 / 5, 9 / 5]
    notes = sorted(r.sample(melody, 4))
    tuning(v, [sa, pa, sa * 2, sa * 4] + [sa * 2 * n for n in notes[:2]] + [sa * 2 * n for n in notes[2:]])
    v.update(HOLD1=u(r, .6, .85), VIBRATO=1)
    hand(v, 1, 0, 1, REST, .5, .3)
    hand(v, 2, 5 + r.randint(0, 1), r.randint(3, 4), r.choice([SLIDE, ROLL, SWELL, STROKE]), u(r, .5, .85), u(r, .1, .5), u(r, .6, .9))
    v["P12_SOURCE"] = VOICES
    v["P12_MOD"] = u(r, .1, .3)
    v.update(TIME1=delay(u(r, .2, .45)), TIME2=delay(u(r, .3, .7)), FB=u(r, .35, .5), DMIX=u(r, .35, .5))
    return v


def bells(r):
    v = base()
    tuning(v, chord(r, u(r, 110, 260), spread=u(r, 1, 1.15), detune=15))
    for q in PAIRS:
        v[f"P{q}_SOURCE"] = r.choice([VOICES, VOICES, OFF])
        v[f"P{q}_MOD"] = u(r, .25, .5)
        v[f"P{q}_SHARP"] = u(r, 0, .2)
        v[f"P{q}_FAST"] = 1 if r.random() < .3 else 0
    side_hands(v, r, [TAP, TAP, ROLL, STROKE], pressure=(.7, 1), rates=(.4, 2.5))
    v.update(TIME1=delay(u(r, .2, .5)), TIME2=delay(u(r, .3, .8)), FB=u(r, .35, .5), DMIX=u(r, .35, .5), DRIVE=.1)
    return v


def insects(r):
    v = loops(r, r.random() < .5)
    v.update(PITCH1=u(r, .1, .45), PITCH2=u(r, .2, .6), SKIN=u(r, .1, .35))
    for q in PAIRS:
        v[f"P{q}_SHARP"] = u(r, .5, 1)
        v[f"P{q}_SOURCE"] = r.choice([VOICES, LFO, OFF])
        v[f"P{q}_MOD"] = u(r, .4, .8)
    side_hands(v, r, [GRAZE, STROKE, TAP], pressure=(.6, 1), rates=(.3, 3))
    v.update(DRIVE=u(r, .3, .7), XMIX=u(r, .2, .6))
    return v


def tide(r):
    v = organ(r)
    side_hands(v, r, [SWELL, SWELL, REST], pressure=(.6, .95), rates=(.04, .15), chance=(.8, 1))
    for q in PAIRS:
        v[f"P{q}_SOURCE"] = r.choice([OFF, VOICES])
        v[f"P{q}_MOD"] = u(r, .2, .45)
    v.update(TIME1=delay(u(r, .4, 1)), TIME2=delay(u(r, .5, 1.2)), FB=u(r, .4, .52), DMIX=u(r, .4, .6), MOD1=u(r, .05, .3), MOD2=u(r, .05, .3))
    return v


def machine(r):
    v = pulse(r)
    v.update(ANDOR=1, FREQA=lfo(u(r, 2, 14)), FREQB=lfo(u(r, 1, 9)), LINK=1)
    for q in PAIRS:
        v[f"P{q}_SHARP"] = u(r, .55, 1)
        v[f"P{q}_SOURCE"] = LFO
        v[f"P{q}_FAST"] = 1 if r.random() < .5 else 0
    for s in (1, 2):
        v[f"HOLD{s}"] = u(r, .7, .95)
    hand(v, 1, 0, 1, REST, .6, .3)
    hand(v, 2, 0, 1, REST, .6, .3)
    v.update(DRIVE=u(r, .3, .7), XMIX=u(r, .2, .6), WAVE=1, MOD1=u(r, .1, .4), MOD2=u(r, .1, .4))
    return v


def start():
    v = base()
    tuning(v, [65.4, 98, 130.8, 164.8, 196, 261.6, 329.6, 392])   # C2 G2 C3 E3 G3 C4 E4 G4
    hand(v, 1, 1, 3, ROLL, .7, .35)
    hand(v, 2, 5, 3, ROLL, .7, .45)
    return v


FAMILIES = [("ORGAN", organ), ("DRONE", drone), ("TWO LOOPS", lambda r: loops(r, False)), ("ONE LOOP", lambda r: loops(r, True)),
            ("FERAL", feral), ("PULSE", pulse), ("SWARM", swarm), ("RESONANCE", resonance), ("SELF", selfish),
            ("CHORUS", chorus), ("GRIT", grit), ("RAGA", raga), ("BELLS", bells), ("INSECTS", insects), ("TIDE", tide),
            ("MACHINE", machine)]
COUNT = 10   # recipes drawn per family (the first family has THE ORGAN before them)

WORDS = {
    "ORGAN": (["OLD", "WARM", "WOODEN", "CHAPEL", "FADED", "SOFT", "PARLOUR", "SUNDAY"], ["ORGAN", "HARMONIUM", "PIPES", "BELLOWS", "CHORD", "PEDAL", "STOP", "REED"]),
    "DRONE": (["LONG", "STILL", "HELD", "DEEP", "PATIENT", "SLOW", "WIDE", "LOW"], ["DRONE", "TONE", "FIELD", "VIGIL", "HORIZON", "SHORE", "PLAIN", "ROOM"]),
    "TWO LOOPS": (["TWIN", "PAIRED", "MIRRORED", "FACING", "DOUBLE", "LINKED", "ECHOED", "SPLIT"], ["LOOPS", "RINGS", "SPIRALS", "CIRCLES", "WHEELS", "ORBITS", "KNOTS", "COILS"]),
    "ONE LOOP": (["CLOSED", "WHOLE", "SINGLE", "ENDLESS", "ROUND", "UNBROKEN", "FULL", "TURNING"], ["LOOP", "RING", "CIRCUIT", "CHAIN", "SERPENT", "CYCLE", "BAND", "WREATH"]),
    "FERAL": (["FERAL", "WILD", "RABID", "LOOSE", "HUNGRY", "ANGRY", "STRAY", "UNTAMED"], ["ANIMAL", "BEAST", "HOUND", "CAT", "CROW", "SWINE", "GOAT", "JACKAL"]),
    "PULSE": (["STEADY", "BEATING", "THROBBING", "PULSING", "LIVE", "WARM", "RED", "QUICK"], ["PULSE", "HEART", "VEIN", "RHYTHM", "THROB", "TICK", "BEAT", "GAIT"]),
    "SWARM": (["BUZZING", "DENSE", "RESTLESS", "GOLDEN", "TEEMING", "DARK", "MOVING", "THICK"], ["SWARM", "HIVE", "CLOUD", "FLOCK", "COLONY", "NEST", "SHOAL", "HORDE"]),
    "RESONANCE": (["RINGING", "SINGING", "HUMMING", "GLASS", "METAL", "TAUT", "BRIGHT", "STANDING"], ["WIRE", "WAVE", "BOWL", "PIPE", "TUBE", "CHAMBER", "WELL", "STRING"]),
    "SELF": (["WARPED", "WOBBLING", "DIZZY", "MELTING", "SWAYING", "WANDERING", "DRUNK", "TILTED"], ["MIRROR", "ECHO", "SHADOW", "TWIN", "GHOST", "REFLEX", "DOUBLE", "IMAGE"]),
    "CHORUS": (["SHIMMERING", "SILVER", "WATERY", "SOFT", "LIQUID", "PALE", "WAVY", "MISTY"], ["CHORUS", "WATER", "GLASS", "VEIL", "SURFACE", "POOL", "RIPPLE", "SILK"]),
    "GRIT": (["ROUGH", "BURNT", "RUSTED", "SOUR", "BROKEN", "DIRTY", "IRON", "TORN"], ["GRIT", "ENGINE", "MOTOR", "GRAVEL", "SAW", "FURNACE", "TRUCK", "GRINDER"]),
    "RAGA": (["EVENING", "MORNING", "NIGHT", "DAWN", "MONSOON", "TEMPLE", "RIVER", "SPRING"], ["RAGA", "ALAP", "TANPURA", "DHUN", "SARANGI", "MEEND", "BHAIRAV", "YAMAN"]),
    "BELLS": (["SMALL", "COLD", "TEMPLE", "CLEAR", "HIGH", "BRASS", "TINY", "FAR"], ["BELLS", "CHIMES", "GONG", "TINGSHA", "BOWL", "CHIME", "TOLL", "GLOCK"]),
    "INSECTS": (["NIGHT", "SUMMER", "DRY", "SMALL", "BUSY", "MARSH", "DESERT", "FIELD"], ["CRICKETS", "CICADA", "BEETLE", "MOTHS", "GNATS", "WINGS", "ANTS", "LOCUSTS"]),
    "TIDE": (["SLOW", "GREY", "RISING", "FALLING", "NIGHT", "NORTH", "DEEP", "PALE"], ["TIDE", "SWELL", "SEA", "BREATH", "WAVE", "CURRENT", "FOG", "WIND"]),
    "MACHINE": (["STEEL", "TIRED", "CLOCKED", "DUTY", "SQUARE", "BLIND", "COLD", "SMALL"], ["MACHINE", "LOOM", "PISTON", "PRESS", "PUMP", "GEAR", "RELAY", "MILL"]),
}


def fast_hands(v, r):
    """A rhythmic hand on a SLOW pair rings into one long note (its release is ten seconds): a player switches the pairs
    under a tapping, rolling or stroking hand to FAST, and plays it fast enough to be heard as a rhythm. Resting and
    swelling hands keep the pairs as drawn."""
    for h in (1, 2):
        plate, reach = int(v[f"H{h}_PLATE"]), int(v[f"H{h}_REACH"]) + 1
        if plate < 1 or v[f"H{h}_GESTURE"] in (REST, SWELL):
            continue
        if r.random() < .8:
            first = min(plate, 9 - reach)
            for q in range((first - 1) // 2, (first + reach - 2) // 2 + 1):
                v[f"P{PAIRS[q]}_FAST"] = 1
            if not v[f"H{h}_SYNC"]:   # (and a rhythm heard as one: a chord every eighteen seconds is not)
                v[f"H{h}_RATE"] = max(v[f"H{h}_RATE"], rate(.35))


def fmt(x):
    if float(x).is_integer() and abs(x) >= 1:
        return "%d" % x
    return "%.4gf" % x if x else "0"


def main():
    rows = [(0, "THE ORGAN", start())]
    try:   # each recipe's VOLUME, from tools/lyra_level.cpp
        volumes = [float(x) for x in open(__file__.replace("lyra_recipes.py", "lyra_volumes.txt")).read().split()]
    except OSError:
        volumes = []
    for fi, (name, make) in enumerate(FAMILIES):
        r = random.Random(0x1A8A + 7919 * fi)
        adj, noun = WORDS[name]
        used = set(n for (_, n, _) in rows)
        for i in range(COUNT):
            v = make(r)
            while True:
                nm = r.choice(adj) + " " + r.choice(noun)
                if nm not in used and nm.split()[0] != nm.split()[1]:
                    break
            used.add(nm)
            fast_hands(v, random.Random(0x5A57 + 131 * fi + i))   # (its own draw: the names and the rest stay as they were)
            rows.append((fi, nm, v))
    for i, (_, _, v) in enumerate(rows):
        if i < len(volumes):
            v["VOLUME"] = volumes[i]
    print("// LYRA's recipes (lyra.cpp), from tools/lyra_recipes.py: the family, the name, then the values in LyraValue's")
    print("// order. Sessions hold a recipe by its place here: add new ones at the end.")
    print("const char *const familyNames[] = {" + ", ".join('"%s"' % f for f, _ in FAMILIES) + "};")
    print("constexpr Recipe recipes[] = {")
    for fam, nm, v in rows:
        print('  {%d, "%s", {%s}},' % (fam, nm, ", ".join(fmt(v[k]) for k in KNOBS)))
    print("};")


if __name__ == "__main__":
    main()
