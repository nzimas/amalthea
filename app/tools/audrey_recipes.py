#!/usr/bin/env python3
"""AUDREY's recipes (src/audrey_recipes.inc), drawn family by family from the shapes below, seeded, so the file is the
same each time. Every value is a knob's place on the panel (0 .. 1), mapped as the firmware maps it (src/audrey.cpp).
The first is the firmware's own start, with the FEEDBACK knob turned up to where the loop wakes. Sessions hold a recipe
by its place: change a family's shape and the recipes after it move. Append, never reorder: add families at the end,
raise COUNT only at the end.

  python3 tools/audrey_recipes.py > src/audrey_recipes.inc

FEEDBACK is where a recipe lives or dies: under about 0 dB of loop gain the string only rings the -90 dB noise, which is
silence. Each VOLUME comes from tools/audrey_level.cpp (tools/audrey_volumes.txt), which brings every recipe to
-17 dB RMS. tests/audrey_tests.cpp renders every recipe and fails any that is quiet; the floors below keep them awake.
"""
import math
import random

KNOBS = ["FREQUENCY", "FEEDBACK", "BODY", "LOWPASS", "HIGHPASS", "DRYWET", "DECAY", "MIX", "TIME", "REPEATS", "HALF",
         "VOLUME", "KEY", "INPUT"]


def note(n):      # FREQUENCY's place for a MIDI note
    return (n - 16) / 56


def db(d):        # FEEDBACK's for a loop gain in dB
    return (d + 60) / 72


def secs(s, lo, hi):   # an exponential knob's (BODY, TIME) for a time
    return math.sqrt((s - lo) / (hi - lo))


def hz(f, lo, hi):     # a logarithmic one's (LOWPASS, HIGHPASS)
    return math.log10(f / lo) / math.log10(hi / lo)


def start():
    v = dict(FREQUENCY=note(40), FEEDBACK=.9, BODY=0, LOWPASS=1, HIGHPASS=hz(250, 10, 4000), DRYWET=0, DECAY=0, MIX=0,
             TIME=secs(.5, .05, 5), REPEATS=0, HALF=0, VOLUME=math.sqrt(.5), KEY=0, INPUT=.5)
    return v


FAMILIES = ["HUM", "HOWL", "CATHEDRAL", "TAPE STORM", "WARP", "GROWL", "WHISTLE", "FLUTTER", "BREATH", "SIREN",
            "UNDERTOW", "STATIC"]
COUNT = 11   # recipes drawn per family, after the start

WORDS = {
    "HUM": (["LOW", "WARM", "SLOW", "DEEP", "SOFT", "BROWN", "OLD", "STILL"], ["HUM", "ROOM", "ENGINE", "MAINS", "HIVE", "FURNACE", "DYNAMO", "CELLAR"]),
    "HOWL": (["WILD", "HOT", "RED", "OPEN", "LOUD", "BARE", "RAW", "LONG"], ["HOWL", "THROAT", "WIRE", "MOUTH", "WOLF", "SPEAKER", "CHORD", "BEND"]),
    "CATHEDRAL": (["GREY", "HIGH", "COLD", "STONE", "VAST", "WHITE", "SLOW", "PALE"], ["NAVE", "VAULT", "APSE", "ORGAN", "TOWER", "CHOIR", "CRYPT", "BELL"]),
    "TAPE STORM": (["WET", "DARK", "SPENT", "WORN", "THICK", "HEAVY", "BROWN", "TORN"], ["TAPE", "STORM", "REEL", "SURGE", "FLOOD", "TIDE", "SPOOL", "SQUALL"]),
    "WARP": (["BENT", "WARPED", "SLIDING", "MELTED", "HALF", "TILTED", "DRUNK", "SOFT"], ["WARP", "WHEEL", "VINYL", "SPEED", "TURN", "DRIFT", "SLIP", "CAPSTAN"]),
    "GROWL": (["ROUGH", "BLACK", "LOW", "SOUR", "IRON", "DIRTY", "BURNT", "THICK"], ["GROWL", "GRIT", "BELLY", "MOTOR", "BEAST", "GRAVEL", "TRUCK", "BARK"]),
    "WHISTLE": (["THIN", "BRIGHT", "GLASS", "CLEAR", "FINE", "SILVER", "TIN", "SHARP"], ["WHISTLE", "KETTLE", "PIPE", "FLUTE", "REED", "NEEDLE", "WIND", "WREN"]),
    "FLUTTER": (["QUICK", "SHORT", "TIGHT", "SMALL", "NERVOUS", "COPPER", "STEEL", "TINY"], ["FLUTTER", "COMB", "SPRING", "BOX", "TUBE", "RATTLE", "COIL", "CAN"]),
    "BREATH": (["FAINT", "HUSHED", "DUSTY", "PALE", "SHY", "AIRY", "GREY", "SOFT"], ["BREATH", "AIR", "SIGH", "LUNG", "VEIL", "MIST", "HUSH", "GHOST"]),
    "SIREN": (["FAR", "NIGHT", "HIGH", "COLD", "LONE", "RISING", "BLUE", "TALL"], ["SIREN", "ALARM", "SIGNAL", "BEACON", "CALL", "HORN", "WAIL", "TOWER"]),
    "UNDERTOW": (["DEEP", "SUNK", "BLACK", "SLOW", "COLD", "NUMB", "HEAVY", "DIM"], ["UNDERTOW", "SEABED", "WRECK", "TRENCH", "WELL", "DEPTH", "KEEL", "SILT"]),
    "STATIC": (["BROKEN", "LOOSE", "CRACKED", "LIVE", "FRIED", "SHORT", "BAD", "DEAD"], ["STATIC", "FUSE", "JACK", "SOCKET", "RELAY", "VALVE", "LEAD", "CIRCUIT"]),
}


def u(r, lo, hi):
    return lo + (hi - lo) * r.random()


def make(name, r):
    v = start()
    v["KEY"] = 1 if r.random() < .7 else 0
    # each family: FREQUENCY (notes), FEEDBACK (dB), BODY (s), LOWPASS, HIGHPASS (Hz), the reverb, the delay
    if name == "HUM":
        n, fb, body, lp, hp = u(r, 18, 34), u(r, 1, 6), u(r, .002, .03), u(r, 300, 1800), u(r, 12, 60)
        wet, dec, mix, t, rep = u(r, .1, .4), u(r, .3, .7), u(r, 0, .25), u(r, .3, 1.5), u(r, .2, .6)
    elif name == "HOWL":
        n, fb, body, lp, hp = u(r, 36, 60), u(r, 6, 12), u(r, .001, .02), u(r, 3000, 18000), u(r, 100, 600)
        wet, dec, mix, t, rep = u(r, 0, .3), u(r, .2, .6), u(r, 0, .3), u(r, .1, .8), u(r, .1, .6)
    elif name == "CATHEDRAL":
        n, fb, body, lp, hp = u(r, 28, 52), u(r, 1.5, 6), u(r, .005, .06), u(r, 1500, 9000), u(r, 40, 300)
        wet, dec, mix, t, rep = u(r, .55, .95), u(r, .8, 1), u(r, .1, .5), u(r, .6, 3), u(r, .4, .9)
    elif name == "TAPE STORM":
        n, fb, body, lp, hp = u(r, 24, 50), u(r, 2, 8), u(r, .003, .05), u(r, 1000, 8000), u(r, 30, 250)
        wet, dec, mix, t, rep = u(r, 0, .4), u(r, .3, .8), u(r, .6, 1), u(r, .15, 2.5), u(r, 1.02, 1.4)
    elif name == "WARP":
        n, fb, body, lp, hp = u(r, 26, 56), u(r, 2, 8), u(r, .004, .08), u(r, 1500, 12000), u(r, 30, 300)
        wet, dec, mix, t, rep = u(r, 0, .5), u(r, .3, .8), u(r, .5, .9), u(r, .8, 4.5), u(r, .6, 1.05)
        v["HALF"] = 1
    elif name == "GROWL":
        n, fb, body, lp, hp = u(r, 16, 30), u(r, 7, 12), u(r, .001, .012), u(r, 500, 4000), u(r, 10, 40)
        wet, dec, mix, t, rep = u(r, 0, .2), u(r, .2, .5), u(r, 0, .3), u(r, .08, .5), u(r, .1, .5)
    elif name == "WHISTLE":
        n, fb, body, lp, hp = u(r, 58, 72), u(r, 1, 6), u(r, .001, .01), u(r, 4000, 18000), u(r, 400, 2500)
        wet, dec, mix, t, rep = u(r, .2, .6), u(r, .5, .9), u(r, .1, .5), u(r, .2, 1.5), u(r, .3, .8)
    elif name == "FLUTTER":
        n, fb, body, lp, hp = u(r, 30, 62), u(r, 2, 9), u(r, .001, .006), u(r, 2000, 14000), u(r, 80, 900)
        wet, dec, mix, t, rep = u(r, 0, .3), u(r, .2, .6), u(r, .5, 1), u(r, .05, .14), u(r, .6, 1.2)
    elif name == "BREATH":
        n, fb, body, lp, hp = u(r, 30, 64), u(r, .3, 2.5), u(r, .01, .1), u(r, 600, 5000), u(r, 60, 700)
        wet, dec, mix, t, rep = u(r, .4, .8), u(r, .6, .95), u(r, .2, .5), u(r, .4, 2.5), u(r, .4, .9)
    elif name == "SIREN":
        n, fb, body, lp, hp = u(r, 48, 70), u(r, 4, 11), u(r, .02, .1), u(r, 2500, 16000), u(r, 200, 1500)
        wet, dec, mix, t, rep = u(r, .2, .6), u(r, .5, .9), u(r, .3, .7), u(r, .5, 3), u(r, .5, 1)
    elif name == "UNDERTOW":
        n, fb, body, lp, hp = u(r, 16, 28), u(r, 1, 5), u(r, .03, .1), u(r, 150, 900), u(r, 10, 30)
        wet, dec, mix, t, rep = u(r, .5, .9), u(r, .85, 1), u(r, .2, .6), u(r, 1.5, 5), u(r, .6, 1.05)
    else:   # STATIC
        n, fb, body, lp, hp = u(r, 20, 72), u(r, 8, 12), u(r, .001, .1), u(r, 800, 18000), u(r, 10, 3000)
        wet, dec, mix, t, rep = u(r, 0, .6), u(r, .2, 1), u(r, 0, 1), u(r, .05, 5), u(r, 0, 1.45)
        v["HALF"] = 1 if r.random() < .4 else 0
        v["KEY"] = 0
    v["FREQUENCY"] = note(round(n) if v["KEY"] else n)
    v["FEEDBACK"] = db(fb)
    v["BODY"] = secs(body, .001, .1)
    v["LOWPASS"] = hz(lp, 100, 18000)
    v["HIGHPASS"] = hz(min(hp, lp * .7), 10, 4000)
    v["DRYWET"] = wet
    v["DECAY"] = dec
    v["MIX"] = math.sqrt(mix)
    v["TIME"] = min(1, secs(t, .05, 5) * (2 if v["HALF"] else 1))   # (!! halves the knob: the place that gives that time)
    v["REPEATS"] = rep / 1.5
    v["VOLUME"] = u(r, .66, .78)
    return v


def main():
    rows = [(0, "WAKING", start())]
    try:   # each recipe's VOLUME, from tools/audrey_level.cpp
        volumes = [float(x) for x in open(__file__.replace("audrey_recipes.py", "audrey_volumes.txt")).read().split()]
    except OSError:
        volumes = []
    for fi, name in enumerate(FAMILIES):
        r = random.Random(0xA0D2 + 7919 * fi)
        adj, noun = WORDS[name]
        used = set(n for (_, n, _) in rows)
        for i in range(COUNT):
            v = make(name, r)
            while True:
                nm = r.choice(adj) + " " + r.choice(noun)
                if nm not in used and nm.split()[0] != nm.split()[1]:
                    break
            used.add(nm)
            rows.append((fi, nm, v))
    for i, (_, _, v) in enumerate(rows):
        if i < len(volumes):
            v["VOLUME"] = volumes[i]
    print("// AUDREY's recipes (audrey.cpp), from tools/audrey_recipes.py: the family, the name, then the knobs in AudreyValue's")
    print("// order. Sessions hold a recipe by its place here: add new ones at the end.")
    print("const char *const familyNames[] = {" + ", ".join('"%s"' % f for f in FAMILIES) + "};")
    print("constexpr Recipe recipes[] = {")
    for fam, nm, v in rows:
        vals = ", ".join(("%d" % x) if float(x).is_integer() and abs(x) >= 1 else ("%.4gf" % x if x else "0") for x in (v[k] for k in KNOBS))
        print('  {%d, "%s", {%s}},' % (fam, nm, vals))
    print("};")


if __name__ == "__main__":
    main()
