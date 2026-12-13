#!/usr/bin/env python3
"""CHOWN against Stria's own orchestra: the same factory preset rendered by Csound (the reference) and by our engine,
then measured side by side. A development check on the Mac; Csound is never part of Amalthea.

Usage: tools/chown_ref.py ORCHESTRA.csd PRESETS.json RAW [RAW ...] [--seconds S] [--keep DIR]
  ORCHESTRA.csd: Stria's orchestra (a copy that the installed Csound compiles)
  PRESETS.json: the factory presets parsed from Stria's banks (as tools/chown_presets.py reads them)
Needs `csound` on the PATH and a C++ compiler. Prints, per preset, each render's level and its spectrum in octave
bands (dB, relative to the render's own total), and the largest band difference.
"""
import argparse, array, json, math, os, re, subprocess, sys, tempfile, wave

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import chown_presets as cp  # noqa: E402

CHANNELS = {  # Stria's channel names for our values
    "Pad1X": "pad_X1", "Volume1": "amplitude", "Rate1": "density", "Length1": "length", "Spread1": "freq-spread",
    "Index1": "fm-index", "Morph1": "wave-morph", "Attack1": "event-attack", "Release1": "event-release",
    "JitterDelta1": "rnd-delta", "JitterHz1": "rnd-hz", "Voices": "voices", "Step": "grid-step",
    "Pad2Y": "pad_Y2", "Volume2": "amplitude-2", "Rate2": "density-2", "Length2": "length-2", "Spread2": "freq-spread-2",
    "Index2": "fm-index-2", "Morph2": "wave-morph-2", "Attack2": "event-attack-2", "Release2": "event-release-2",
    "JitterDelta2": "rnd-delta-2", "JitterHz2": "rnd-hz-2", "CarMin": "fm-carry-min", "CarMax": "fm-carry-max",
    "ModMin": "fm-mod-min", "ModMax": "fm-mod-max", "GeoFund": "geom-fund", "GeoRatio": "geom-ratio",
    "HarmFund": "harm-fund", "HarmInharm": "harm-inharm", "HarmNum": "harm-nums", "FibFund": "fibo-fund",
    "FibFirst": "fibo-first", "ScalMin": "scalar-min", "ScalMax": "scalar-max", "ScalNum": "scalar-nums",
    "TempBase": "tempered-base", "XFade": "x-fade", "DopSpeed": "doppler_speed", "ChopAmtL": "chopper_amount_l",
    "ChopAmtR": "chopper_amount_r", "ChopSpdL": "chopper_speed_l", "ChopSpdR": "chopper_speed_r",
    "OorThresh": "oor_threshold", "OorHz": "oor_rnd_hz", "OorWet": "oor_drywet", "SyncDur": "sync_gdur",
    "SyncOver": "sync_gover", "SyncPitch": "sync_pitchdev", "ArpLfo": "arp_lfo", "ArpRange": "arp_range",
    "ArpDepth": "arp_depth", "RevFb": "rev_feedback", "RevCut": "rev_cutoff", "RevWet": "rev_drywet",
    "DynThresh": "dam_thresh", "DynLow": "dam_lowknee", "DynHigh": "dam_highknee", "DynRatio": "dam_ratio",
    "DynAtt": "dam_att", "DynRel": "dam_rel"}


def pad2_hz(x, octaves, base):  # our model of the app's PAD 2 (chromatic, as chownPad2Hz with every note in the key)
    semis = math.floor(max(0, min(1, x)) * 12 * max(1, int(octaves)))
    return max(20, min(2500, 440 * 2 ** ((round(base) + semis - 69) / 12)))


def csound6_reads(text):
    """Csound 7's tab_i rounds its index; Stria's Csound 6 truncated it. The reference reads as Stria's did."""
    text = re.sub(r"tab_i\s+(i\(gklev_[12]\)\s*\*\s*0\.5)\s*,\s*20\s*,\s*1", r"tab_i int(\1 * ftlen(20)), 20", text)
    return re.sub(r"tab_i\s+([^,\n]+),", lambda m: m.group(0) if m.group(1).startswith("int(") else f"tab_i int({m.group(1).strip()}),", text)


def reference_csd(orc, v, seconds):
    text = csound6_reads(open(orc).read())
    head, rest = text.split("<CsInstruments>", 1)
    instruments, tail = rest.split("</CsInstruments>", 1)
    score = tail.split("<CsScore>", 1)[1].split("</CsScore>", 1)[0]
    ftables = "\n".join(l for l in score.splitlines() if l.strip().startswith("f") and not re.match(r"\s*f\s+0\s", l))
    # every channel set before anything runs (the morphs start at 1 and change at 0.3 s, once the glide every start makes is over, as a preset loaded does)
    sets = []
    for k, ch in CHANNELS.items():
        x = v[k] if k not in ("Morph1", "Morph2") else 1
        sets.append(f'chn_k "{ch}", 3\nchnset {x!r}, "{ch}"')
    sets.append('chn_k "pad_X2", 3\nchnset %r, "pad_X2"' % pad2_hz(v["Pad2X"], v["Octaves"], v["Base"]))
    sets.append('chn_k "master", 3\nchnset 0, "master"')
    morph = 'instr 210\nchnset %r, "wave-morph"\nchnset %r, "wave-morph-2"\nturnoff\nendin\n' % (v["Morph1"], v["Morph2"])
    instruments = instruments.replace("\tsr \t= 44100", "\tsr \t= 44100", 1)
    orchestra = instruments.split("massign", 1)
    instruments = orchestra[0] + "\n".join(sets) + "\n\nmassign" + orchestra[1] + "\n" + morph
    events = [f"i 96 0 0.1 {int(v['IntFloat'])}", f"i 97 0 0.1 {int(v['FmWs'])}", f"i 98 0 0.1 {int(v['Shape'])}",
              f"i {15 + int(v['Grid'])} 0 0.01", "i 210 0.3 0.01", f"i 99 0 {seconds + 1}"]
    # (everything but the pads lasts as long as the output, so nothing ends inside the measured part)
    if v["Jitter1"]: events.append(f"i 10 0 {seconds + 1}")
    if v["Jitter2"]: events.append(f"i 11 0 {seconds + 1}")
    for k, n in (("Doppler", 20), ("Chopper", 21), ("Oor", 22), ("Sync", 23), ("Arp", 24), ("Reverb", 25), ("Dyn", 26)):
        if v[k]: events.append(f"i {n} 0 {seconds + 1}")
    if v["Hold1"]: events.append(f"i 1 0.1 {seconds}")
    if v["Hold2"] or v["AutoGen"]: events.append(f"i 4 0.1 {seconds}")
    return (head + "<CsInstruments>" + instruments + "</CsInstruments>\n<CsScore>\n" + ftables + "\n" +
            "\n".join(events) + "\ne\n</CsScore>\n</CsoundSynthesizer>\n")


def read_wav(path):   # a stereo WAV, 16-bit or 32-bit float (Csound's -f, our renders)
    import struct
    d = open(path, "rb").read()
    at, fmt, data = 12, None, None
    while at + 8 <= len(d):
        tag, size = d[at:at + 4], struct.unpack("<I", d[at + 4:at + 8])[0]
        body = d[at + 8:at + 8 + size]
        if tag == b"fmt ": fmt = struct.unpack("<HHIIHH", body[:16])
        elif tag == b"data": data = body
        at += 8 + size + (size & 1)
    code, ch, _, _, _, bits = fmt
    if code in (3, 0xFFFE) and bits == 32: a = array.array("f", data[: len(data) // 4 * 4])
    else: a = [x / 32768.0 for x in array.array("h", data[: len(data) // 2 * 2])]
    return list(a[0::ch]), list(a[1::ch])


read_float_wav = read_wav


def measure(l, r, skip, seconds):
    import numpy as np
    x = np.array([l, r])[:, int(skip * 44100):int(seconds * 44100)]
    rms = 20 * math.log10(math.sqrt(float((x ** 2).mean())) + 1e-12)
    m = x.mean(axis=0)
    seg = 8192
    frames = m[: len(m) // seg * seg].reshape(-1, seg) * np.hanning(seg)
    spec = (np.abs(np.fft.rfft(frames, axis=1)) ** 2).mean(axis=0)
    f = np.fft.rfftfreq(seg, 1 / 44100)
    bands = []
    total = spec.sum() + 1e-30
    for lo in [31.25 * 2 ** k for k in range(10)]:
        sel = (f >= lo) & (f < lo * 2)
        bands.append(10 * math.log10(spec[sel].sum() / total + 1e-12))
    centroid = float((spec * f).sum() / total)
    return rms, bands, centroid


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("orc"); ap.add_argument("presets"); ap.add_argument("raw", nargs="+", type=int)
    ap.add_argument("--seconds", type=float, default=20); ap.add_argument("--keep")
    ap.add_argument("--set", action="append", default=[], help="NAME=X on both renders (a value of chown_presets.VALUES)")
    a = ap.parse_args()
    data = json.load(open(a.presets))
    work = a.keep or tempfile.mkdtemp()
    os.makedirs(work, exist_ok=True)
    render = os.path.join(work, "chown_render")
    src = os.path.join(HERE, "..", "src")
    subprocess.run(["clang++", "-std=c++17", "-O2", "-I", src, os.path.join(HERE, "chown_render.cpp"),
                    os.path.join(src, "chown.cpp"), os.path.join(src, "chown_dsp.cpp"), "-o", render], check=True)
    for raw in a.raw:
        p = data[raw]
        vals, _ = cp.patch(p)
        v = dict(zip(cp.VALUES, vals))
        extra = ["nolfo"]
        for s in a.set:
            k, x = s.split("="); v[k] = float(x); extra.append(f"{cp.INDEX[k]}={x}")
        csd = os.path.join(work, f"ref{raw}.csd")
        open(csd, "w").write(reference_csd(a.orc, v, a.seconds))
        ref = os.path.join(work, f"ref{raw}.wav"); ours = os.path.join(work, f"ours{raw}.wav")
        subprocess.run(["csound", "-d", "-m0", "-W", "-f", "-o", ref, csd],
                       check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        subprocess.run([render, str(raw), str(a.seconds), ours] + extra, check=True)
        r1, b1, c1 = measure(*read_wav(ref), 2, a.seconds)
        r2, b2, c2 = measure(*read_float_wav(ours), 2, a.seconds)
        worst = max(abs(x - y) for x, y in zip(b1, b2) if max(x, y) > -40)
        print(f"{raw:3d} {p['bank'][:12]:12s} {p['name'][:22]:22s} level {r1:6.1f} / {r2:6.1f} dB  "
              f"centroid {c1:6.0f} / {c2:6.0f} Hz  worst band {worst:4.1f} dB")
        print("     bands ref  " + " ".join(f"{x:5.1f}" for x in b1))
        print("     bands ours " + " ".join(f"{x:5.1f}" for x in b2))


if __name__ == "__main__":
    main()
