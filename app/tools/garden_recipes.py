#!/usr/bin/env python3
"""GARDEN's recipes (src/garden_recipes.inc), drawn family by family from the shapes below, seeded, so the file is the
same each time. The first three are the instrument maker's own three settings sheets, read off the drawings (knobs as
fractions of their turn); the rest go where those never went. Sessions hold a recipe by its place: change a family's
shape and the recipes after it move. Append, never reorder: add families at the end, raise COUNT only at the end.

  python3 tools/garden_recipes.py > src/garden_recipes.inc
"""
import random

# The values, in GardenValue's order (src/garden.hpp)
HAND = ["SPROUT", "GESTURE", "FORCE", "PLACE", "SPREAD", "RATE", "SYNC", "CHANCE"]
STRINGS = ["TUNING", "TENSION", "SCATTER", "DAMP", "METAL", "SYMPATHY", "BODY", "MIC"]
EFFECT = ["PROGRAM", "X", "Y", "SIFT", "MIX", "CLOCK", "LEVEL"]
ROUTING = ["ROUTE", "FOLLOW", "DEPTH", "INPUT"]
PLUCK, STRUM, TAP, RUB, BOW, SCRAPE, KNOCK = range(7)
# programs: LEFT and RIGHT
LONG, GRAIN, PLATE, SHIMMER, DIRT, PITCHD, STUTTER = range(7)
# MIDDLE
TAPE, CAPTURE, CHOIR, PALIN, STRETCH, PITCH, SGLITCH = range(7)
PARALLEL, TWO_ONE, ONE_TWO, SERIES = range(4)
F_OFF, F_X, F_Y, F_SIFT, F_MIX = range(5)
LIFTED = 0


def blank():
    v = {}
    for h in range(2):
        for k in HAND:
            v[(h, k)] = 0.0
    for k in STRINGS:
        v[k] = 0.5
    for e in range(3):
        for k in EFFECT:
            v[(e, k)] = 0.5
    v["ROUTE"] = SERIES
    v["FOLLOW"] = F_OFF
    v["DEPTH"] = 0.5
    v["INPUT"] = 0.5
    return v


def flat(v):
    out = []
    for h in range(2):
        out += [v[(h, k)] for k in HAND]
    out += [v[k] for k in STRINGS]
    for e in range(3):
        out += [v[(e, k)] for k in EFFECT]
    out += [v[k] for k in ROUTING]
    return out


def hand(v, h, sprout, gesture, force, place, spread, rate, sync=0, chance=0.85):
    for k, x in zip(HAND, [sprout, gesture, force, place, spread, rate, sync, chance]):
        v[(h, k)] = x


def fx(v, e, program, x, y, sift, mix, clock, level=0.5):
    for k, val in zip(EFFECT, [program, x, y, sift, mix, clock, level]):
        v[(e, k)] = val


def strings(v, tuning, tension, scatter, damp, metal, sympathy, body, mic):
    for k, x in zip(STRINGS, [tuning, tension, scatter, damp, metal, sympathy, body, mic]):
        v[k] = x


# ---- the maker's three sheets (our own names)
def sheets():
    out = []
    v = blank()   # 2-3-2: the strings bowed, grains into the choir into grains, the middle's clock slowed right down
    hand(v, 0, 2, BOW, .55, .35, .4, .32, 0, .9)
    hand(v, 1, 3, RUB, .4, .5, .6, .22, 0, .8)
    strings(v, 0, .45, .55, .3, .45, .5, .45, .55)
    fx(v, 0, GRAIN, .45, .75, .8, .75, .72)
    fx(v, 1, CHOIR, .75, .75, .7, .42, .12)
    fx(v, 2, GRAIN, .25, .8, .85, .65, .75)
    v["ROUTE"] = SERIES
    out.append((0, "WHITE CHOIR", v))
    v = blank()   # 1-2-7: a long delay into the capture into the stutter
    hand(v, 0, 1, PLUCK, .6, .3, .6, .45, 0, .75)
    hand(v, 1, 4, TAP, .45, .2, .4, .3, 0, .5)
    strings(v, 0, .55, .5, .4, .5, .35, .4, .5)
    fx(v, 0, LONG, .75, .78, .8, .75, .75)
    fx(v, 1, CAPTURE, .6, .45, .8, .75, .12)
    fx(v, 2, STUTTER, .45, .5, .8, .6, .78)
    v["ROUTE"] = SERIES
    out.append((1, "GLASS ORBIT", v))
    v = blank()   # 1-7-2: a delay into the glitching stretch into grains, each one's loudness on the next
    hand(v, 0, 2, STRUM, .7, .3, .8, .5, 0, .8)
    hand(v, 1, 3, SCRAPE, .6, .3, .6, .35, 0, .7)
    strings(v, 0, .4, .6, .45, .55, .4, .5, .6)
    fx(v, 0, LONG, .5, .78, .8, .75, .5)
    fx(v, 1, SGLITCH, .78, .78, .8, .75, .5)
    fx(v, 2, GRAIN, .78, .85, .8, .75, .5)
    v["ROUTE"] = SERIES
    v["FOLLOW"] = F_X
    v["DEPTH"] = .6
    out.append((2, "REED PARADE", v))
    return out


FAMILIES = ["CHOIR", "LOOPS", "GLITCH", "DRONE", "PERCUSSION", "ZITHER", "DUST", "MACHINE", "CASCADE", "RUST",
            "TIDE", "SWARM", "BELLS", "ENGINE ROOM"]
COUNT = 11   # recipes drawn per family, after the sheets

WORDS = {
    "CHOIR": (["PALE", "HIGH", "SLOW", "DISTANT", "SILVER", "NIGHT", "SUNKEN", "PAPER", "WINTER", "HOLLOW", "LOW", "SOFT"],
              ["NAVE", "CHANT", "VESPERS", "CHOIR", "PSALM", "CLOISTER", "HYMN", "VIGIL", "ORISON", "CANTOR", "MATINS", "AMEN"]),
    "LOOPS": (["ENDLESS", "BENT", "TURNING", "OLD", "WORN", "SLEEPING", "RED", "QUIET", "SPUN", "LOST", "DEEP", "GOLD"],
              ["ORBIT", "SPOOL", "RING", "WHEEL", "TIDEPOOL", "LOOP", "CAROUSEL", "MILL", "EDDY", "CIRCLE", "REEL", "WAKE"]),
    "GLITCH": (["BROKEN", "SPLIT", "CUT", "SKIPPING", "TORN", "NERVOUS", "STUCK", "FRAYED", "STAMMER", "FLICKER", "CRACKED", "JUMPY"],
               ["SIGNAL", "RECORD", "WIRE", "SPLICE", "FRAME", "STITCH", "HICCUP", "TICKER", "LOCKET", "MOTH", "SHARD", "SKIP"]),
    "DRONE": (["IRON", "BURIED", "LONG", "STILL", "GREY", "BLACK", "OCEAN", "STONE", "HEAVY", "DORMANT", "BRASS", "ASH"],
              ["HORIZON", "FURNACE", "MONOLITH", "FIELD", "CAVERN", "MOOR", "DUNE", "HULL", "PLAIN", "VAULT", "TOWER", "BASIN"]),
    "PERCUSSION": (["WOODEN", "DRY", "BOX", "HAND", "BONE", "SHORT", "KNUCKLE", "PALM", "DUSTY", "TIN", "HOLLOW", "FIELD"],
                   ["PULSE", "MARCH", "KNOCK", "STEP", "PATTER", "TRAIN", "PARADE", "HEARTBEAT", "DRILL", "CLOCK", "GAIT", "CART"]),
    "ZITHER": (["MORNING", "AMBER", "RIVER", "CLEAR", "GREEN", "SUMMER", "LIGHT", "HONEY", "OPEN", "WILLOW", "SPRING", "WARM"],
               ["ZITHER", "HARP", "LYRE", "PSALTERY", "KOTO", "STREAM", "BROOK", "MEADOW", "ORCHARD", "GARDEN", "PORCH", "ARBOUR"]),
    "DUST": (["DRY", "SAND", "RUSTED", "WHISPER", "CHALK", "GRAVEL", "CINDER", "FADED", "BRITTLE", "ATTIC", "MOTH", "SALT"],
             ["DUST", "SCRATCH", "LEDGER", "BROOM", "FIBRE", "SHAVINGS", "HUSK", "PARCHMENT", "STRAW", "CHAFF", "LINT", "RASP"]),
    "MACHINE": (["STEEL", "QUICK", "FACTORY", "COPPER", "NIGHT", "SIGNAL", "TIN", "STEAM", "OILED", "SHUNT", "GEARED", "RELAY"],
                ["LOOM", "PISTON", "TELEGRAPH", "CAM", "PRESS", "SPINDLE", "SHUTTLE", "COG", "LATHE", "PUMP", "ESCAPEMENT", "RATCHET"]),
    "CASCADE": (["RISING", "FALLING", "SPIRAL", "GLASS", "FIFTH", "WATER", "LADDER", "STAIR", "CRYSTAL", "LEANING", "SKY", "FOLDED"],
                ["CASCADE", "FALLS", "STEPS", "STAIRWELL", "WATERFALL", "FOUNTAIN", "SPIRE", "HELIX", "DESCENT", "ASCENT", "PRISM", "KITE"]),
    "RUST": (["CORRODED", "ROTTEN", "BLOWN", "SCORCHED", "CRUSHED", "WARPED", "BURNT", "TARNISHED", "FLAKING", "CHEWED", "SOUR", "MANGLED"],
             ["RADIO", "SPEAKER", "TIN", "CAN", "AMPLIFIER", "FENCE", "BUCKET", "HINGE", "PIPE", "TRANSISTOR", "WRECK", "KETTLE"]),
    "TIDE": (["SWELLING", "BREATHING", "SLOW", "NORTH", "MOON", "LONG", "EBBING", "WAXING", "GENTLE", "SALT", "FOG", "DAWN"],
             ["TIDE", "SWELL", "BREATH", "BREAKER", "SHORE", "CURRENT", "LUNG", "SURF", "MIST", "ESTUARY", "HARBOUR", "WAVE"]),
    "SWARM": (["BUSY", "RESTLESS", "SCATTERED", "TINY", "MANY", "HUMMING", "BRIGHT", "FLITTING", "SUMMER", "TWITCHING", "WINGED", "CROWDED"],
              ["SWARM", "HIVE", "FLOCK", "CICADAS", "GNATS", "SPARROWS", "BEES", "STARLINGS", "RAIN", "HAIL", "SEEDS", "CRICKETS"]),
    "BELLS": (["SILVER", "TEMPLE", "SMALL", "COLD", "STAR", "GLASS", "CHAPEL", "WIND", "MOUNTAIN", "ICE", "THIN", "FAR"],
              ["BELLS", "CHIMES", "GONGS", "TINES", "CAMPANILE", "CAROL", "SPOONS", "GLOCKEN", "TOLLING", "BOWLS", "PEAL", "TRIANGLE"]),
    "ENGINE ROOM": (["DEEP", "THROBBING", "BOILER", "COAL", "UNDER", "RIVETED", "BILGE", "HULL", "DIESEL", "SOOT", "MOLTEN", "BLAST"],
                    ["ENGINE", "BOILER", "TURBINE", "HOLD", "CONDUIT", "DYNAMO", "SHAFT", "FORGE", "CRANKCASE", "STOKEHOLD", "FOUNDRY", "BELLOWS"]),
}


def u(r, a, b):
    return round(r.uniform(a, b), 2)


def any_hand(r, v, h, gestures, force=(.3, .9), place=(.1, .7), spread=(0, 1), rate=(.2, .7), sync=None, chance=(.5, 1), lifted=0.0):
    if r.random() < lifted:
        hand(v, h, LIFTED, r.choice(gestures), u(r, *force), u(r, *place), u(r, *spread), u(r, *rate), 0, u(r, *chance))
        return
    s = 1 if sync is None else sync
    synced = r.random() < s if isinstance(s, float) else bool(s)
    rt = u(r, *rate) if not synced else round((r.randrange(4, 13) + .5) / 14, 3)
    hand(v, h, r.randrange(1, 5), r.choice(gestures), u(r, *force), u(r, *place), u(r, *spread), rt, 1 if synced else 0, u(r, *chance))


def make(family, r):
    v = blank()
    f = family
    if f == "CHOIR":
        any_hand(r, v, 0, [BOW, RUB], rate=(.15, .45), sync=0.0)
        any_hand(r, v, 1, [BOW, RUB, PLUCK], rate=(.1, .4), sync=0.0, lifted=.3)
        strings(v, r.choice([0, 1]), u(r, .3, .7), u(r, .2, .7), u(r, .1, .4), u(r, .2, .6), u(r, .4, .8), u(r, .2, .5), u(r, .4, .65))
        fx(v, 0, r.choice([GRAIN, SHIMMER, PLATE, LONG]), u(r, .2, .8), u(r, .5, .85), u(r, .5, .9), u(r, .5, .85), u(r, .5, .9))
        fx(v, 1, r.choice([CHOIR, CHOIR, CAPTURE, STRETCH]), u(r, .2, .9), u(r, .55, .9), u(r, .5, .85), u(r, .4, .8), u(r, .05, .6))
        fx(v, 2, r.choice([GRAIN, SHIMMER, PLATE]), u(r, .2, .8), u(r, .5, .85), u(r, .6, .9), u(r, .4, .75), u(r, .5, .9))
        v["ROUTE"] = r.choice([SERIES, SERIES, ONE_TWO])
    elif f == "LOOPS":
        any_hand(r, v, 0, [PLUCK, STRUM, TAP], rate=(.25, .55), sync=.5, chance=(.4, .8))
        any_hand(r, v, 1, [PLUCK, TAP, KNOCK, SCRAPE], rate=(.2, .5), sync=.5, chance=(.3, .7), lifted=.35)
        strings(v, r.choice([0, 1]), u(r, .3, .75), u(r, .3, .8), u(r, .3, .6), u(r, .3, .7), u(r, .2, .6), u(r, .3, .6), u(r, .4, .6))
        fx(v, 0, r.choice([LONG, LONG, GRAIN, PITCHD]), u(r, .4, .95), u(r, .8, 1), u(r, .4, .85), u(r, .6, .9), u(r, .35, .9))
        fx(v, 1, r.choice([TAPE, CAPTURE, PALIN, STRETCH]), u(r, .3, .9), u(r, .5, .9), u(r, .4, .8), u(r, .4, .8), u(r, .1, .8))
        fx(v, 2, r.choice([LONG, STUTTER, PLATE, GRAIN]), u(r, .3, .9), u(r, .5, .95), u(r, .5, .9), u(r, .4, .8), u(r, .4, .9))
        v["ROUTE"] = r.choice([SERIES, SERIES, TWO_ONE, PARALLEL])
    elif f == "GLITCH":
        any_hand(r, v, 0, [PLUCK, TAP, STRUM, KNOCK], rate=(.4, .8), sync=.7, chance=(.5, .95))
        any_hand(r, v, 1, [SCRAPE, TAP, RUB, KNOCK], rate=(.3, .75), sync=.6, chance=(.4, .9))
        strings(v, r.choice([0, 0, 1]), u(r, .2, .8), u(r, .3, .9), u(r, .4, .8), u(r, .3, .9), u(r, .1, .5), u(r, .3, .7), u(r, .45, .75))
        fx(v, 0, r.choice([STUTTER, GRAIN, LONG, DIRT]), u(r, .1, .8), u(r, .3, .9), u(r, .4, .9), u(r, .6, 1), u(r, .3, .9))
        fx(v, 1, r.choice([SGLITCH, SGLITCH, PALIN, STRETCH]), u(r, .3, .95), u(r, .3, .8), u(r, .4, .9), u(r, .6, 1), u(r, .2, .85))
        fx(v, 2, r.choice([STUTTER, STUTTER, GRAIN, PITCHD]), u(r, .1, .7), u(r, .4, 1), u(r, .4, .9), u(r, .5, .95), u(r, .3, .9))
        v["ROUTE"] = r.choice([SERIES, SERIES, ONE_TWO, TWO_ONE])
        v["FOLLOW"] = r.choice([F_OFF, F_X, F_Y, F_SIFT])
        v["DEPTH"] = u(r, .3, .9)
    elif f == "DRONE":
        any_hand(r, v, 0, [BOW], force=(.5, 1), rate=(.0, .25), sync=0.0, chance=(.9, 1))
        any_hand(r, v, 1, [BOW, RUB], force=(.4, .9), rate=(.0, .3), sync=0.0, chance=(.8, 1), lifted=.25)
        strings(v, r.choice([0, 1, 1]), u(r, .05, .45), u(r, .0, .5), u(r, .0, .3), u(r, .3, .8), u(r, .5, 1), u(r, .3, .7), u(r, .5, .8))
        fx(v, 0, r.choice([SHIMMER, PLATE, LONG, DIRT]), u(r, .4, .95), u(r, .6, .95), u(r, .4, .8), u(r, .5, .9), u(r, .2, .85))
        fx(v, 1, r.choice([CAPTURE, CAPTURE, CHOIR, STRETCH]), u(r, .7, 1), u(r, .1, .6), u(r, .3, .8), u(r, .5, .9), u(r, .05, .6))
        fx(v, 2, r.choice([SHIMMER, PLATE, PITCHD, LONG]), u(r, .4, .95), u(r, .6, .9), u(r, .3, .8), u(r, .4, .85), u(r, .1, .8))
        v["ROUTE"] = r.choice([SERIES, SERIES, PARALLEL])
    elif f == "PERCUSSION":
        any_hand(r, v, 0, [KNOCK, TAP, PLUCK], force=(.5, 1), rate=(.4, .8), sync=1.0, chance=(.5, 1))
        any_hand(r, v, 1, [TAP, KNOCK, SCRAPE, PLUCK], force=(.4, 1), rate=(.4, .8), sync=1.0, chance=(.3, .9))
        strings(v, r.choice([0, 1]), u(r, .1, .6), u(r, .2, .9), u(r, .55, .95), u(r, .2, .7), u(r, .0, .4), u(r, .5, 1), u(r, .5, .8))
        fx(v, 0, r.choice([DIRT, STUTTER, PLATE, LONG]), u(r, .1, .7), u(r, .2, .7), u(r, .3, .8), u(r, .3, .8), u(r, .4, 1))
        fx(v, 1, r.choice([TAPE, PALIN, SGLITCH, TAPE]), u(r, .1, .6), u(r, .2, .65), u(r, .3, .8), u(r, .2, .7), u(r, .3, 1))
        fx(v, 2, r.choice([PLATE, DIRT, STUTTER, GRAIN]), u(r, .1, .6), u(r, .2, .7), u(r, .3, .9), u(r, .2, .6), u(r, .5, 1))
        v["ROUTE"] = r.choice([SERIES, TWO_ONE, ONE_TWO])
    elif f == "ZITHER":
        any_hand(r, v, 0, [STRUM, PLUCK], force=(.4, .8), rate=(.3, .6), sync=.6, chance=(.6, .95))
        any_hand(r, v, 1, [PLUCK, STRUM, TAP], force=(.3, .7), rate=(.25, .55), sync=.6, chance=(.4, .85))
        strings(v, 1, u(r, .4, .85), u(r, .3, .8), u(r, .2, .5), u(r, .2, .55), u(r, .4, .8), u(r, .2, .45), u(r, .35, .55))
        fx(v, 0, r.choice([PLATE, GRAIN, LONG]), u(r, .2, .7), u(r, .3, .7), u(r, .6, .95), u(r, .3, .6), u(r, .7, 1))
        fx(v, 1, r.choice([TAPE, CHOIR, PITCH, PALIN]), u(r, .2, .7), u(r, .3, .7), u(r, .6, .95), u(r, .2, .55), u(r, .6, 1))
        fx(v, 2, r.choice([PLATE, SHIMMER, GRAIN]), u(r, .2, .7), u(r, .4, .75), u(r, .6, .95), u(r, .3, .6), u(r, .7, 1))
        v["ROUTE"] = r.choice([SERIES, PARALLEL])
    elif f == "DUST":
        any_hand(r, v, 0, [SCRAPE, RUB], force=(.3, .9), rate=(.15, .55), sync=.3, chance=(.5, .95))
        any_hand(r, v, 1, [SCRAPE, TAP, RUB, KNOCK], force=(.2, .7), rate=(.2, .6), sync=.3, chance=(.3, .8), lifted=.3)
        strings(v, 0, u(r, .2, .8), u(r, .4, 1), u(r, .3, .8), u(r, .5, 1), u(r, .1, .5), u(r, .3, .8), u(r, .5, .8))
        fx(v, 0, r.choice([PITCHD, GRAIN, STUTTER, DIRT]), u(r, .2, .8), u(r, .3, .8), u(r, .2, .7), u(r, .5, .9), u(r, .0, .45))
        fx(v, 1, r.choice([STRETCH, SGLITCH, TAPE, CAPTURE]), u(r, .4, .95), u(r, .3, .8), u(r, .3, .7), u(r, .5, .9), u(r, .0, .4))
        fx(v, 2, r.choice([GRAIN, PLATE, PITCHD, LONG]), u(r, .2, .8), u(r, .4, .8), u(r, .2, .7), u(r, .4, .85), u(r, .0, .5))
        v["ROUTE"] = r.choice([SERIES, SERIES, ONE_TWO])
    elif f == "MACHINE":
        any_hand(r, v, 0, [TAP, PLUCK, KNOCK], force=(.5, 1), rate=(.6, .9), sync=1.0, chance=(.7, 1))
        any_hand(r, v, 1, [SCRAPE, TAP, KNOCK, STRUM], force=(.4, 1), rate=(.5, .9), sync=1.0, chance=(.5, 1))
        strings(v, r.choice([0, 1]), u(r, .2, .9), u(r, .1, .9), u(r, .5, .95), u(r, .4, 1), u(r, .2, .7), u(r, .3, .8), u(r, .6, .95))
        fx(v, 0, r.choice([DIRT, DIRT, STUTTER]), u(r, .4, 1), u(r, .2, .9), u(r, .3, .9), u(r, .6, 1), u(r, .3, 1))
        fx(v, 1, r.choice([SGLITCH, TAPE, PALIN, PITCH]), u(r, .2, .8), u(r, .2, .8), u(r, .3, .9), u(r, .4, .9), u(r, .2, 1))
        fx(v, 2, r.choice([STUTTER, DIRT, LONG, PITCHD]), u(r, .05, .5), u(r, .4, 1), u(r, .3, .9), u(r, .5, 1), u(r, .3, 1))
        v["ROUTE"] = SERIES
        v["FOLLOW"] = r.choice([F_X, F_Y, F_SIFT, F_MIX])
        v["DEPTH"] = u(r, .5, 1)
    elif f == "CASCADE":
        any_hand(r, v, 0, [PLUCK, TAP, STRUM], force=(.4, .9), rate=(.2, .5), sync=.4, chance=(.4, .85))
        any_hand(r, v, 1, [BOW, PLUCK, TAP], force=(.3, .8), rate=(.15, .45), sync=.3, chance=(.3, .8), lifted=.4)
        strings(v, 1, u(r, .3, .8), u(r, .2, .7), u(r, .2, .5), u(r, .3, .7), u(r, .3, .7), u(r, .2, .5), u(r, .4, .6))
        fx(v, 0, PITCHD, u(r, .2, .8), u(r, .6, .95), u(r, .3, .9), u(r, .5, .9), u(r, .5, 1))
        fx(v, 1, r.choice([PITCH, CHOIR, PITCH]), r.choice([.0, .21, .29, .79, .71, 1.0, .5]), u(r, .5, .9), u(r, .4, .9), u(r, .5, .9), u(r, .4, 1))
        fx(v, 2, r.choice([PITCHD, SHIMMER, GRAIN]), u(r, .2, .8), u(r, .5, .9), u(r, .4, .9), u(r, .4, .8), u(r, .5, 1))
        v["ROUTE"] = r.choice([SERIES, SERIES, ONE_TWO])
    elif f == "RUST":
        any_hand(r, v, 0, [PLUCK, SCRAPE, KNOCK, BOW, STRUM], force=(.5, 1), rate=(.2, .7), sync=.4, chance=(.5, 1))
        any_hand(r, v, 1, [SCRAPE, RUB, TAP, KNOCK], force=(.4, 1), rate=(.2, .7), sync=.4, chance=(.4, .9), lifted=.3)
        strings(v, 0, u(r, .1, .7), u(r, .3, 1), u(r, .2, .7), u(r, .6, 1), u(r, .3, .9), u(r, .5, 1), u(r, .75, 1))
        fx(v, 0, r.choice([DIRT, DIRT, LONG, STUTTER]), u(r, .5, 1), u(r, .2, .8), u(r, .2, .8), u(r, .6, 1), u(r, .0, .35))
        fx(v, 1, r.choice([TAPE, SGLITCH, STRETCH, PITCH]), u(r, .2, .9), u(r, .4, .9), u(r, .2, .7), u(r, .5, 1), u(r, .0, .3))
        fx(v, 2, r.choice([DIRT, PLATE, GRAIN, LONG]), u(r, .3, 1), u(r, .3, .9), u(r, .2, .7), u(r, .5, 1), u(r, .0, .35))
        v["ROUTE"] = r.choice([SERIES, SERIES, TWO_ONE])
    elif f == "TIDE":
        any_hand(r, v, 0, [BOW, RUB], force=(.3, .9), rate=(.0, .2), sync=0.0, chance=(.7, 1))
        any_hand(r, v, 1, [RUB, BOW, STRUM], force=(.2, .8), rate=(.0, .25), sync=0.0, chance=(.5, 1))
        strings(v, r.choice([0, 1]), u(r, .2, .6), u(r, .2, .7), u(r, .1, .4), u(r, .2, .6), u(r, .4, .9), u(r, .3, .6), u(r, .4, .65))
        fx(v, 0, r.choice([SHIMMER, LONG, PLATE, GRAIN]), u(r, .4, .95), u(r, .5, .9), u(r, .4, .8), u(r, .5, .9), u(r, .3, .9))
        fx(v, 1, r.choice([CHOIR, CAPTURE, TAPE, STRETCH]), u(r, .3, .95), u(r, .4, .85), u(r, .4, .8), u(r, .5, .9), u(r, .1, .8))
        fx(v, 2, r.choice([SHIMMER, LONG, GRAIN, PITCHD]), u(r, .4, .95), u(r, .5, .9), u(r, .4, .8), u(r, .5, .9), u(r, .3, .9))
        v["ROUTE"] = r.choice([PARALLEL, PARALLEL, TWO_ONE, ONE_TWO])
        v["FOLLOW"] = r.choice([F_MIX, F_X, F_OFF])
        v["DEPTH"] = u(r, .3, .8)
    elif f == "SWARM":
        any_hand(r, v, 0, [PLUCK, TAP], force=(.2, .7), spread=(.75, 1), rate=(.7, 1), sync=.4, chance=(.3, .7))
        any_hand(r, v, 1, [PLUCK, TAP, STRUM], force=(.2, .7), spread=(.75, 1), rate=(.65, 1), sync=.4, chance=(.3, .7))
        strings(v, r.choice([0, 1]), u(r, .4, .95), u(r, .4, 1), u(r, .4, .8), u(r, .3, .8), u(r, .1, .4), u(r, .1, .4), u(r, .4, .6))
        fx(v, 0, r.choice([GRAIN, GRAIN, LONG, PITCHD]), u(r, .1, .9), u(r, .3, .8), u(r, .4, .9), u(r, .4, .8), u(r, .4, 1))
        fx(v, 1, r.choice([PALIN, STRETCH, PITCH, TAPE]), u(r, .2, .8), u(r, .3, .8), u(r, .4, .9), u(r, .4, .8), u(r, .3, 1))
        fx(v, 2, r.choice([GRAIN, STUTTER, PLATE]), u(r, .1, .9), u(r, .3, .8), u(r, .4, .9), u(r, .4, .8), u(r, .4, 1))
        v["ROUTE"] = r.choice([PARALLEL, PARALLEL, SERIES, ONE_TWO])
    elif f == "BELLS":
        any_hand(r, v, 0, [TAP, PLUCK], force=(.4, .9), place=(.05, .3), rate=(.25, .6), sync=.5, chance=(.4, .85))
        any_hand(r, v, 1, [TAP, KNOCK, PLUCK], force=(.3, .8), place=(.05, .3), rate=(.2, .55), sync=.5, chance=(.3, .75))
        strings(v, 1, u(r, .55, 1), u(r, .4, .9), u(r, .05, .3), u(r, .75, 1), u(r, .5, .9), u(r, .1, .35), u(r, .3, .5))
        fx(v, 0, r.choice([PLATE, SHIMMER, GRAIN]), u(r, .2, .7), u(r, .5, .85), u(r, .6, 1), u(r, .3, .65), u(r, .7, 1))
        fx(v, 1, r.choice([CHOIR, PITCH, CAPTURE, TAPE]), u(r, .4, .9), u(r, .4, .8), u(r, .6, 1), u(r, .25, .6), u(r, .6, 1))
        fx(v, 2, r.choice([SHIMMER, PLATE, PITCHD]), u(r, .3, .8), u(r, .5, .85), u(r, .6, 1), u(r, .3, .65), u(r, .7, 1))
        v["ROUTE"] = r.choice([SERIES, PARALLEL])
    elif f == "ENGINE ROOM":
        any_hand(r, v, 0, [KNOCK, SCRAPE, BOW], force=(.6, 1), rate=(.3, .7), sync=.6, chance=(.6, 1))
        any_hand(r, v, 1, [RUB, KNOCK, SCRAPE, STRUM], force=(.5, 1), rate=(.25, .7), sync=.6, chance=(.5, 1))
        strings(v, 0, u(r, .0, .35), u(r, .1, .6), u(r, .2, .6), u(r, .3, .8), u(r, .6, 1), u(r, .7, 1), u(r, .6, .95))
        fx(v, 0, r.choice([DIRT, LONG, PITCHD]), u(r, .3, .9), u(r, .6, 1), u(r, .1, .5), u(r, .5, .9), u(r, .1, .6))
        fx(v, 1, r.choice([TAPE, TAPE, CAPTURE, STRETCH]), u(r, .2, .8), u(r, .7, 1), u(r, .1, .5), u(r, .5, .9), u(r, .05, .5))
        fx(v, 2, r.choice([DIRT, PLATE, LONG]), u(r, .3, .9), u(r, .4, .9), u(r, .1, .5), u(r, .5, .9), u(r, .1, .6))
        v["ROUTE"] = r.choice([SERIES, TWO_ONE])
        v["FOLLOW"] = r.choice([F_Y, F_SIFT, F_OFF])
        v["DEPTH"] = u(r, .4, .9)
    # a struck hand plays often enough to be heard, and lands sounding
    for h in range(2):
        if v[(h, "GESTURE")] not in (RUB, BOW):
            v[(h, "CHANCE")] = max(v[(h, "CHANCE")], .55)
            if not v[(h, "SYNC")]:
                v[(h, "RATE")] = max(v[(h, "RATE")], .36)
    # a hand always plays
    if v[(0, "SPROUT")] == LIFTED and v[(1, "SPROUT")] == LIFTED:
        v[(0, "SPROUT")] = r.randrange(1, 5)
    for e in range(3):
        v[(e, "LEVEL")] = u(r, .42, .62)
    return v


def main():
    rows = sheets()
    for fi, name in enumerate(FAMILIES):
        r = random.Random(0x6A2D + 7919 * fi)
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
    print("// GARDEN's recipes (garden.cpp), from tools/garden_recipes.py: the family, the name, then the values in GardenValue's")
    print("// order. Sessions hold a recipe by its place here: add new ones at the end.")
    print("const char *const familyNames[] = {" + ", ".join('"%s"' % f for f in FAMILIES) + "};")
    print("constexpr Recipe recipes[] = {")
    for fam, nm, v in rows:
        vals = ", ".join(("%d" % x) if float(x).is_integer() and abs(x) >= 1 else ("%gf" % x if x else "0") for x in flat(v))
        print('  {%d, "%s", {%s}},' % (fam, nm, vals))
    print("};")


if __name__ == "__main__":
    main()
