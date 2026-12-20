#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""VAULT: where the CS-80's VOLUME stands for each recipe, so that they come out equally loud (vault_render loud), written
to src/vault_cs80_loudness.inc. Run again after a change of the sound or of a recipe. Takes vault_render's path."""
import subprocess, sys, pathlib
out = []
for line in subprocess.run([sys.argv[1], "loud"], check=True, capture_output=True, text=True).stdout.splitlines():
    _, loud, peak = line.split()
    out.append(min(100, max(20, round(80 * min(.17 / float(loud), .86 / float(peak)) ** .5))))
rows = [", ".join(map(str, out[k:k + 24])) for k in range(0, len(out), 24)]
pathlib.Path(__file__).resolve().parent.parent.joinpath("src/vault_cs80_loudness.inc").write_text(
    "// Written by tools/vault_loudness.py: VOLUME for each recipe, in hundredths.\nconstexpr uint8_t Cs80Loudness[] = {\n  " + ",\n  ".join(rows) + "};\n")
print(len(out), "recipes")
