#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""FIREFLIES: how loud each voice, what comes out of its stages, and each recipe is played, so that they come out about as loud as
one another: src/fireflies_loudness.inc, fireflies_makes.inc and fireflies_levels.inc. Takes fireflies_render's path and "voices",
"makes" or "recipes": in this order, a build after each. What is in a table already stays as it is (sounds that are out there do
not change): only what is new is measured. A changed one: take its line and all after it out first."""
import pathlib, subprocess, sys
src = pathlib.Path(__file__).resolve().parent.parent / "src"; tool, what = sys.argv[1], sys.argv[2]
def write(name, head, rows):
    f = src / name; had = f.read_text().splitlines()[1:] if f.exists() else []; f.write_text("// Written by tools/fireflies_loudness.py: " + head + "\n" + "".join(l + "\n" for l in had) + "".join("%.3ff, // %s\n" % r for r in rows[len(had):]))
if what in ("voices", "makes"):
    rows = [l.split(None, 1) for l in subprocess.run([tool, what], capture_output=True, text=True, check=True).stdout.splitlines()]
    if what == "voices": write("fireflies_loudness.inc", "each voice's gain.", [(min(6., max(.05, .22 / float(a))), n) for a, n in rows])
    else: write("fireflies_makes.inc", "what comes out of each voice's stages (1: it has none).", [(min(6., max(.05, .22 / float(a))) if float(a) else 1., n) for a, n in rows])
else:
    parts = [subprocess.Popen([tool, "recipes", str(k), "4"], stdout=subprocess.PIPE, text=True) for k in range(4)]; rows = {}
    for p in parts:
        for l in p.communicate()[0].splitlines(): k, a, n = l.split(None, 2); rows[int(k)] = (min(2.4, max(.4, (.085 / float(a)) ** .85)), n)
        if p.returncode: sys.exit("fireflies_render failed")
    write("fireflies_levels.inc", "each recipe's gain.", [rows[k] for k in sorted(rows)])
