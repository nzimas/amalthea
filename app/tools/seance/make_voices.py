#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Writes src/seance_voice.inc: which recipes of every engine SEANCE plays notes with, as tools/seance/listen.cpp heard them.

  make_voices.py LISTEN [JOBS]     LISTEN: that program, built. Players' own files are found as in the tests (VIRUS_ROM and so on);
                                   an engine whose files are not there keeps the rows it has.
Run it when an engine is added. Once a build with an engine's rows is out, leave those as they are: a piece in a session finds
its recipes by their place among them. (It hears all engines; keep the old lines of those that were there.)
"""
import pathlib, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = pathlib.Path(__file__).resolve().parents[2] / "src" / "seance_voice.inc"
listen, jobs = sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 4


def hear(k):
    r = subprocess.run([listen, str(k)], capture_output=True, text=True, check=True)
    m = re.match(r"constexpr Row (\w+)\[\]", r.stdout)
    print(r.stderr.strip())
    return (m.group(1), r.stderr[:14].strip(), re.findall(r"\{[\d,]+\}", r.stdout)) if m else None


old = HERE.read_text() if HERE.exists() else ""
rows = {i: re.findall(r"\{[\d,]+\}", b) for i, b in re.findall(r"constexpr Row (\w+)\[\] = \{(.*?)\};", old, re.S)}
names = {i: n for n, i in re.findall(r'\{"([^"]+)", (\w+), \d+\}', old)}
many = int(subprocess.run([listen], capture_output=True, text=True, check=True).stdout)
with ThreadPoolExecutor(jobs) as pool:
    for h in pool.map(hear, range(many)):
        if h:
            names[h[0]], rows[h[0]] = h[1], h[2]

out = ["// SPDX-License-Identifier: GPL-3.0-or-later",
       "// Written by tools/seance/make_voices.py. A row: recipe, take, hash of its name, kinds, tenths of a second a held note stays,",
       "// tenths of a thousandth of a second that a second of it cost (seance_voice.cpp)"]
for i, name in names.items():
    out.append("constexpr Row %s[] = {" % i)
    line = "  "
    for r in rows[i]:
        if len(line) + len(r) > 150:
            out.append(line)
            line = "  "
        line += r + ","
    out += [line, "};"]
out.append("constexpr Table Heard[] = {" + ", ".join('{"%s", %s, %d}' % (n, i, len(rows[i])) for i, n in names.items()) + "};")
HERE.write_text("\n".join(out) + "\n")
print(len(names), "engines,", sum(map(len, rows.values())), "rows")
