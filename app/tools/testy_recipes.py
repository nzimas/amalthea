#!/usr/bin/env python3
"""Writes src/testy_recipes.inc: TESTY's recipes. Each starts from a factory setting of Arguments (read from the study's
preset index, not kept here), is named for what it does and brought to a common level.

  tools/testy_recipes.py <granola-patch-values.json> [levels.txt]

levels.txt: `testy_check --levels`' output over the recipes as last written; OUTPUT is corrected by it."""
import json, re, sys
from pathlib import Path

# preset: family, name, {value: change}
N = {
 # DRONE, TONE and RHYTHM: the generator plays by itself
 "Instable Drone": ("DRONE", "UNSTEADY LOW"), "Dying Function Generator": ("DRONE", "FAILING RAMP"), "Radiophonic Intrusion": ("DRONE", "RADIO WHINE"),
 "Bass Generator": ("DRONE", "RESONANT BASS"), "Vintage Noise Gen": ("DRONE", "RAW NOISE"), "Vintage Noise Filtered A440": ("DRONE", "PITCHED NOISE"),
 "Vintage 40Hz Pulse": ("TONE", "LOW PULSE"), "Vintage Saw A440": ("TONE", "LOG SAW"), "Vintage Sine A440": ("TONE", "LOG SINE"), "Vintage Square A440": ("TONE", "LOG SQUARE"),
 "A Human Pulse": ("RHYTHM", "HEARTBEAT"), "Pulse Machine": ("RHYTHM", "LOW KNOCK"), "Nothing Rhythm": ("RHYTHM", "SLOW SWELL"),
 "Vintage Ping A440": ("RHYTHM", "FILTER PING"), "Vintage SH Sequence": ("RHYTHM", "RANDOM NOTES"),
 # DRUMS
 "Drum Deep Fry": ("DRUMS", "SATURATE"), "Drum Deeper Fry": ("DRUMS", "SATURATE HARDER"), "Drum Glider": ("DRUMS", "RAMPED RATIO"), "Drum Reverser": ("DRUMS", "REVERSED SWELLS"),
 "Hollow Drums": ("DRUMS", "HOLLOW BODY"), "Rave Bird Drums": ("DRUMS", "RESONANT CHIRP"), "Backbeat Only Sweep": ("DRUMS", "BACKBEAT ONLY"), "Offbeat Funk": ("DRUMS", "OFFBEAT ONLY"), "Only Funky Highs": ("DRUMS", "RANDOM HIGHS"),
 # CHOP: gates and rhythm out of anything
 "Fast Cut Chopper": ("CHOP", "SIXTEENTHS"), "Fast Cut Sequencer": ("CHOP", "FAST SLOPES"), "French House Chop": ("CHOP", "QUARTER FILTER"), "Swinging Chop": ("CHOP", "QUARTER SWING"),
 "Pillow Chop": ("CHOP", "SOFT BAR"), "Harsh Random Chop": ("CHOP", "RANDOM THIRTY-SECONDS"), "Woody Random Chop": ("CHOP", "RANDOM WOOD"), "Ping Chop A440": ("CHOP", "RANDOM PINGS"),
 "Transmission Chopper": ("CHOP", "BROKEN SIGNAL"), "FTTF 1951": ("CHOP", "SQUARE QUARTERS"), "FTTF 1961 House Edition": ("CHOP", "PUMPING QUARTERS"), "FTTF 1997 Paris": ("CHOP", "NOTCHED QUARTERS"),
 # MOVE: phasers, tremolos, sweeps
 "Broken Phaser": ("MOVE", "TWO-BAR PHASER"), "Harsh Jet Phase": ("MOVE", "JET PHASER"), "Harsh Tremolo": ("MOVE", "HARSH TREMOLO"), "Lysergetic Tremolo": ("MOVE", "WET TREMOLO"),
 "Warm Guitar Sweep": ("MOVE", "ONE-BAR SWEEP"), "Warm LOFI Sweep": ("MOVE", "TWO-BAR LOFI"), "Warm Rotary": ("MOVE", "ROTARY SPEAKER"), "Frizzling Highpass": ("MOVE", "HIGH-PASS FIZZ"),
 # TUNE: a pitch rung out of the input
 "Locked-In Frequency 1": ("TUNE", "ONE NOTE"), "Locked-In Frequency 2": ("TUNE", "NOTE FROM NOISE"), "Locked-In Frequency 3": ("TUNE", "LOW NOTE"), "Locked-In Frequency Sweep": ("TUNE", "WIDE NOTE SWEEP"),
 "Locked-In Frequency Sweep Limited": ("TUNE", "NARROW NOTE SWEEP"), "Locked-In Shivers": ("TUNE", "SHIVERING NOTE"),
 "Synthesize Me 8th": ("TUNE", "EIGHTH-NOTE SYNTH"), "Synthesize Me 8T": ("TUNE", "TRIPLET SYNTH"), "Synthesize Me 16th": ("TUNE", "SIXTEENTH SYNTH"), "Synthesize Me 16T": ("TUNE", "FAST TRIPLET SYNTH"),
 # DIRT: distortion
 "1 Bit Bite": ("DIRT", "ONE BIT"), "Aliasing Dance": ("DIRT", "FAINT ALIASES"), "Crystalline Crunchy Bits": ("DIRT", "GLASSY CRUNCH"), "Dirty Bass Response": ("DIRT", "BASS GROWL"),
 "Harsh Noise Shred": ("DIRT", "NOISE SHRED"), "Random Crunch Lowpass": ("DIRT", "RANDOM CRUNCH"), "Shred Gate": ("DIRT", "FUZZ AND GATE"), "Sonic Youth Bass": ("DIRT", "BASS FUZZ"), "Wet Splat": ("DIRT", "WET SPLAT"),
 "PAR CR4A Clean": ("DIRT", "RADIO CLEAN"), "PAR CR4A Fried": ("DIRT", "RADIO FRIED"), "PAR CR4A Noise": ("DIRT", "RADIO STATIC"), "PAR CR4A Shred": ("DIRT", "RADIO SHRED"),
 "PAR CR4A Solid": ("DIRT", "RADIO FULL"), "PAR CR4A Style Soft": ("DIRT", "RADIO SOFT"), "PAR CR4A Style": ("DIRT", "RADIO DARK"),
 # DUET: made for a second input at B
 "Abyss Pull": ("DUET", "A OVER B, DARK"), "Alias Combine Phaser": ("DUET", "JOINED, PHASED"), "Alias Combine Tamed": ("DUET", "JOINED, SMOOTH"), "Alias Combine": ("DUET", "JOINED, RAW"),
 "Broken But Standing": ("DUET", "LOG NOTCH"), "I Love Tim Hecker": ("DUET", "BLURRED NOISE"), "Industrial Love": ("DUET", "LOG CLASH"), "Locked-In Sweeper": ("DUET", "PRODUCT AT A NOTE"),
 "Piano Pad Crush": ("DUET", "KEYS CRUSH PAD"), "Ping Crusher 2": ("DUET", "QUARTER PINGS"), "Ping Crusher": ("DUET", "HALF-NOTE PINGS"), "Ping Electrifier": ("DUET", "ELECTRIFY"),
 "Smooth Going": ("DUET", "SMOOTH NOTCH"), "Soft Embrace": ("DUET", "SOFT JOIN"), "Transmission Chopper SC": ("DUET", "BROKEN SIGNAL"), "Wet Splat SC": ("DUET", "WET SPLAT"),
}
SAME = {"Alias Combine Phase"}   # the same setting as another
FAMILIES = ["DRONE", "TONE", "RHYTHM", "DRUMS", "CHOP", "MOVE", "TUNE", "DIRT", "DUET"]
TARGET, PEAK = .16, 1.2

def gain(v): return 4 * v * v if v <= .5 else 1 + 6 * (v - .5)
def value(g): return (g ** .5) / 2 if g <= 1 else .5 + (g - 1) / 6

out_file = Path(__file__).resolve().parents[1] / "src/testy_recipes.inc"
rows = []
for x in json.loads(Path(sys.argv[1]).read_text()):
    if x["name"].strip() in SAME: continue
    family, name = N[x["name"].strip()]
    s, p = x["settings"], x["patch"]
    f = lambda k: float(s[k])
    v = [p["argument"], p["function"], f("InputA"), f("InputB"), f("Mix"), f("Output"), f("SoftClip"), p["oversampling"], p["wave"],
         f("GeneratorMode"), f("GeneratorFrequency"), f("GeneratorSync"), f("GeneratorPhase"), f("GeneratorFuzzy"), f("GeneratorOutputTrim"),
         f("EasterEgg"), f("FilterEnable"), p["filter"], f("FilterCutoff"), f("FilterResonance"), f("GeneratorToCutoff"), f("GeneratorToResonance")]
    rows.append([FAMILIES.index(family), name, int(family == "DUET"), 0, v])
rows.sort(key=lambda r: r[0])
if len(sys.argv) > 2:
    old = re.findall(r'\{(\d+), "([^"]+)", (\d), (\d), \{([^}]*)\}\}', out_file.read_text())
    was = {(int(a), b): float(v.split(",")[5].strip().rstrip("f")) for a, b, _, _, v in old}
    for line in Path(sys.argv[2]).read_text().splitlines():
        k, alone, rms, peak = line.split("\t")
        r = rows[int(k)];r[3] = int(alone)
        g = gain(was[(r[0], r[1])]) * min(TARGET / max(float(rms), 1e-6), PEAK / max(float(peak), 1e-6))
        r[4][5] = value(min(4, g))
num = lambda x: str(int(x)) if float(x) == int(float(x)) else f"{float(x):.6g}f"
text = "// Written by tools/testy_recipes.py. Family, name, made for two inputs, plays by itself, the values (TestyValue order).\n"
text += "// Families: " + ", ".join(FAMILIES) + ".\n"
for f, n, duet, alone, v in rows: text += f'  {{{f}, "{n}", {duet}, {alone}, {{{", ".join(map(num, v))}}}}},\n'
out_file.write_text(text)
print(len(rows), "recipes")
