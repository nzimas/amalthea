#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""FIREFLIES: how loud each voice, and each recipe, is played so that they come out about as loud as one another, written to
src/fireflies_loudness.inc and src/fireflies_levels.inc. Takes fireflies_render's path and "voices" or "recipes". Voices first; build; then
recipes. Run again after a change of either."""
import pathlib, subprocess, sys
src = pathlib.Path(__file__).resolve().parent.parent / "src"; tool, what = sys.argv[1], sys.argv[2]
def write(name, head, rows): (src / name).write_text("// Written by tools/fireflies_loudness.py: " + head + "\n" + "".join("%.3ff, // %s\n" % r for r in rows))
if what == "voices":
    rows = [l.split(None, 1) for l in subprocess.run([tool, "voices"], capture_output=True, text=True, check=True).stdout.splitlines()]
    write("fireflies_loudness.inc", "each voice's gain.", [(min(6., max(.05, .22 / float(a))), n) for a, n in rows])
else:
    parts = [subprocess.Popen([tool, "recipes", str(k), "4"], stdout=subprocess.PIPE, text=True) for k in range(4)]; rows = {}
    for p in parts:
        for l in p.communicate()[0].splitlines(): k, a, n = l.split(None, 2); rows[int(k)] = (min(2.4, max(.4, (.085 / float(a)) ** .85)), n)
        if p.returncode: sys.exit("fireflies_render failed")
    write("fireflies_levels.inc", "each recipe's gain.", [rows[k] for k in sorted(rows)])
