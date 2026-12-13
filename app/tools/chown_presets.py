#!/usr/bin/env python3
"""Stria's factory presets as CHOWN patches: src/chown_presets.inc.

Input: the presets parsed from Stria's banks (the .stria files are Apple property lists) into one JSON list of
{bank, name, params, control_manager}. Usage: tools/chown_presets.py presets.json > src/chown_presets.inc
Every value is written in Stria's own units, in the order of ChownValue (src/chown.hpp); a value a preset lacks
(the first banks have no PAD 2) is Stria's default.
"""
import json, sys, re, unicodedata

VALUES = """Pad1X Pad1Y Volume1 Rate1 Length1 Spread1 Index1 Morph1 Attack1 Release1 Jitter1 JitterDelta1 JitterHz1 Voices Step
Shape FmWs Pad2X Pad2Y Volume2 Rate2 Length2 Spread2 Index2 Morph2 Attack2 Release2 Jitter2 JitterDelta2 JitterHz2 Octaves
Base AutoGen AutoX AutoY CarMin CarMax ModMin ModMax IntFloat Grid GeoFund GeoRatio HarmFund HarmInharm HarmNum FibFund
FibFirst ScalMin ScalMax ScalNum TempBase XFade Hold1 Hold2 Polyphony YTarget Doppler DopSpeed Chopper ChopAmtL ChopAmtR
ChopSpdL ChopSpdR Oor OorThresh OorHz OorWet Sync SyncDur SyncOver SyncPitch Arp ArpLfo ArpRange ArpDepth Reverb RevFb
RevCut RevWet Dyn DynThresh DynLow DynHigh DynRatio DynAtt DynRel""".split()
INDEX = {n: i for i, n in enumerate(VALUES)}

# Stria's INIT (its interface files' defaults)
DEFAULT = dict(Pad1X=0, Pad1Y=.5, Volume1=.5, Rate1=4, Length1=1, Spread1=10, Index1=0, Morph1=1, Attack1=.25, Release1=.25,
               Jitter1=0, JitterDelta1=1, JitterHz1=.05, Voices=4, Step=1, Shape=0, FmWs=0, Pad2X=.5, Pad2Y=.5, Volume2=.5,
               Rate2=4, Length2=1, Spread2=10, Index2=0, Morph2=1, Attack2=.25, Release2=.25, Jitter2=0, JitterDelta2=1,
               JitterHz2=.05, Octaves=3, Base=48, AutoGen=0, AutoX=.5, AutoY=0, CarMin=1, CarMax=1, ModMin=1, ModMax=1,
               IntFloat=0, Grid=0, GeoFund=100, GeoRatio=1.5, HarmFund=100, HarmInharm=0, HarmNum=10, FibFund=10, FibFirst=1,
               ScalMin=100, ScalMax=1000, ScalNum=10, TempBase=60, XFade=.5, Hold1=1, Hold2=1, Polyphony=15, YTarget=1,
               Doppler=0, DopSpeed=.7, Chopper=0, ChopAmtL=1.7, ChopAmtR=2.2, ChopSpdL=3, ChopSpdR=2, Oor=0, OorThresh=.77,
               OorHz=3, OorWet=.5, Sync=0, SyncDur=.02, SyncOver=2, SyncPitch=.2, Arp=0, ArpLfo=2, ArpRange=.2, ArpDepth=.9,
               Reverb=0, RevFb=.6, RevCut=1, RevWet=.5, Dyn=1, DynThresh=0, DynLow=48, DynHigh=60, DynRatio=1, DynAtt=.1,
               DynRel=.5)
assert set(DEFAULT) == set(VALUES)

KEYS = {"Pad_X": "Pad1X", "Pad_Y": "Pad1Y", "Volume": "Volume1", "Density": "Rate1", "Length": "Length1",
        "Frequency_Spread": "Spread1", "FM_Index": "Index1", "Wave_Morph": "Morph1", "Event_Attack": "Attack1",
        "Event_Release": "Release1", "Random_Toggle": "Jitter1", "Random_Delta": "JitterDelta1",
        "Random_Frequency": "JitterHz1", "Voices": "Voices", "Grid_Step": "Step", "Mixture_Shape": "Shape",
        "FM_WS_Mode": "FmWs", "Volume-2": "Volume2", "Density-2": "Rate2", "Length-2": "Length2",
        "Frequency_Spread-2": "Spread2", "FM_Index-2": "Index2", "Wave_Morph-2": "Morph2", "Event_Attack-2": "Attack2",
        "Event_Release-2": "Release2", "Random_Toggle-2": "Jitter2", "Random_Delta-2": "JitterDelta2",
        "Random_Frequency-2": "JitterHz2", "AutoGen Toggle": "AutoGen", "AutoGen_X": "AutoX", "AutoGen_Y": "AutoY",
        "FM_Carry_Min": "CarMin", "FM_Carry_Max": "CarMax", "FM_Mod_Min": "ModMin", "FM_Mod_Max": "ModMax",
        "INT_FLOAT_Mode": "IntFloat", "Spectral_Compilers": "Grid", "Geometric_Fundamental": "GeoFund",
        "Geometric_Ratio": "GeoRatio", "Harmonic_Fundamental": "HarmFund", "Harmonic_Inharmonic": "HarmInharm",
        "Harmonic_Number": "HarmNum", "Fibonacci_Fundamental": "FibFund", "Fibonacci_First": "FibFirst",
        "Scalar_Minimum": "ScalMin", "Scalar_Maximum": "ScalMax", "Scalar_Partials": "ScalNum",
        "Tempered_Note_Base": "TempBase", "Pads X-Fade": "XFade", "DopplerSwitch": "Doppler", "DopplerSpeed": "DopSpeed",
        "ChopperSwitch": "Chopper", "ChopperAmountLeft": "ChopAmtL", "ChopperAmountRight": "ChopAmtR",
        "ChopperSpeedLeft": "ChopSpdL", "ChopperSpeedRight": "ChopSpdR", "OORSwitch": "Oor", "OORThreshold": "OorThresh",
        "OORRandom": "OorHz", "OORDrywet": "OorWet", "SyncSwitch": "Sync", "SyncGrainDuration": "SyncDur",
        "SyncOverlap": "SyncOver", "SyncPitchDeviation": "SyncPitch", "ArpSwitch": "Arp", "ArpLFO": "ArpLfo",
        "ArpRange": "ArpRange", "ArpDepth": "ArpDepth", "ReverbSwitch": "Reverb", "ReverbFeedback": "RevFb",
        "ReverbCutoff": "RevCut", "ReverbDryWet": "RevWet", "DynamicCompressorSwitch": "Dyn",
        "DynamicCompressorMasterGain": "DynRatio",
        "Compressor Threshold": "DynThresh", "Compressor Low Knee": "DynLow", "Compressor High Knee": "DynHigh",
        "Compressor Ratio": "DynRatio", "Compressor Attack": "DynAtt", "Compressor Release": "DynRel",
        "Dynamics Threshold": "DynThresh", "Dynamics Low Knee": "DynLow", "Dynamics High Knee": "DynHigh",
        "Dynamics Compress-Expand": "DynRatio", "Dynamics Attack": "DynAtt", "Dynamics Release": "DynRel"}
FAMILY = {"Apptronica": "APPTRONICA", "RUST(i)K": "RUSTIK", "Red Sky Lullaby": "RED SKY LULLABY",
          "Sinapsya 2.0": "SINAPSYA 2", "Sinapsya": "SINAPSYA", "Soundklinik": "SOUNDKLINIK",
          "Synth-Anatomy": "SYNTH ANATOMY", "ape~": "APE", "eu": "EU", "Def (AU default)": "INIT"}
FAMILIES = list(FAMILY.values())


def lit(x):
    t = "%.7g" % x
    return (t if any(ch in t for ch in ".e") else t + ".0") + "f"


def num(v):
    return float(v) if not isinstance(v, bool) else (1.0 if v else 0.0)


def patch(p):
    q = p["params"]
    v = dict(DEFAULT)
    for k, x in q.items():
        if k in KEYS:
            v[KEYS[k]] = num(x)
    has2 = "Pad_2" in q or "Pad_2_X" in q
    if "Pad_2" in q:
        o, b, x, y = q["Pad_2"]
        v.update(Octaves=o, Base=b, Pad2X=x, Pad2Y=y)
    elif "Pad_2_X" in q:
        v["Pad2X"] = num(q["Pad_2_X"])
    # Which pads sound: Stria plays a pad while it is touched; a recipe holds the pads its preset is heard through.
    if not has2:
        v.update(XFade=0, Hold1=1, Hold2=0)
    else:
        xf = v["XFade"]
        v["Hold1"] = 1 if xf < .9 else 0
        v["Hold2"] = 1 if xf > .1 or v["AutoGen"] else 0
    lfos = []
    for cm in p.get("control_manager", []):
        if cm.get("source") != "LFO" or cm["param"] not in KEYS:
            continue
        s = cm["settings"]
        lfos.append((INDEX[KEYS[cm["param"]]], int(s.get("Shape", 0)), float(s.get("Gravity", 2)),
                     float(s.get("MinRange", 0)), float(s.get("MaxRange", 1))))
    return [v[n] for n in VALUES], lfos[:8]


def name(p):
    n = unicodedata.normalize("NFKD", p["name"]).encode("ascii", "ignore").decode().upper()
    n = re.sub(r"[^A-Z0-9 '+-]", " ", n.replace(".", " "))
    n = re.sub(r"^(SINAPSYA|SK|SA|APE|EU)[ _-]+", "", n.strip())
    return re.sub(r"\s+", " ", n).strip()[:22] or "UNTITLED"


def main():
    data = json.load(open(sys.argv[1]))
    out = ["// Generated by tools/chown_presets.py from Stria's factory banks: do not edit.",
           "// {family, name, values (ChownValue order, Stria's units), lfo count, lfos {value, shape, hz, lo, hi}}"]
    out.append("static const char *const ChownFamilyNames[] = {" + ", ".join(f'"{f}"' for f in FAMILIES) + "};")
    out.append("struct ChownFactoryPreset { int family; const char *name; float v[%d]; int lfos; float lfo[8][5]; };" % len(VALUES))
    out.append("static const ChownFactoryPreset ChownFactoryPresets[] = {")
    for p in data:
        vals, lfos = patch(p)
        lf = ", ".join("{%d, %d, %s, %s, %s}" % (l[0], l[1], lit(l[2]), lit(l[3]), lit(l[4])) for l in lfos) or "{0}"
        out.append('  {%d, "%s", {%s}, %d, {%s}},' % (FAMILIES.index(FAMILY[p["bank"]]), name(p).replace('"', ''),
                   ", ".join(lit(x) for x in vals), len(lfos), lf))
    out.append("};")
    print("\n".join(out))


if __name__ == "__main__":
    main()
