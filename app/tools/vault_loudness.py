#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""VAULT: where a synthesizer's VOLUME stands for each recipe, so that they come out equally loud (vault_render loud), written
to its src/vault_*_loudness.inc. Run again after a change of the sound or of a recipe. Takes vault_render's path, and "arp2600",
"biofield" or "synclavier" for that one, else the CS-80. Six parts run at once. Says which recipes stay soft with VOLUME full up."""
import subprocess, sys, pathlib
name = sys.argv[2] if len(sys.argv) > 2 else "cs80"
table, only = {"cs80": ("Cs80Loudness", []), "arp2600": ("Arp2600Loudness", ["arp2600"]), "biofield": ("BiofieldLoudness", ["biofield"]), "synclavier": ("SynclavierLoudness", ["synclavier"]), "more": ("MoreLoudness", ["more"]), "vcs3": ("Vcs3Loudness", ["more5"]), "pliant": ("PliantLoudness", ["more6"]), "acxel": ("AcxelLoudness", ["more9"]), "gendyn": ("GendynLoudness", ["more10"]), "luna": ("LunaLoudness", ["more11"]), "mask1": ("Mask1Loudness", ["more13"])}[name]
parts = [subprocess.Popen([sys.argv[1], *only, "loud", str(k), "6"], stdout=subprocess.PIPE, text=True) for k in range(6)]
out = {}
for part in parts:
    for line in part.communicate()[0].splitlines():
        r, loud, peak = line.split()
        want = min(.17 / float(loud), .86 / float(peak)) ** .5
        out[int(r)] = min(100, max(20, round(80 * want)))
        if want > 1.7: print("soft", r, loud, peak)
    if part.returncode: sys.exit("vault_render failed")
assert sorted(out) == list(range(len(out)))
out = [out[r] for r in range(len(out))]
rows = [", ".join(map(str, out[k:k + 24])) for k in range(0, len(out), 24)]
pathlib.Path(__file__).resolve().parent.parent.joinpath(f"src/vault_{name}_loudness.inc").write_text(
    "// Written by tools/vault_loudness.py: VOLUME for each recipe, in hundredths.\nconstexpr uint8_t %s[] = {\n  " % table + ",\n  ".join(rows) + "};\n")
print(len(out), "recipes")
