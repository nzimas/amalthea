#!/bin/sh
# Six blind pieces: three planned, three with the same sounds in random order. Usage: make.sh <VSCO-2-CE folder> [seed]
# The answers go to build/seance/key/answers.txt.
set -eu
cd "$(dirname "$0")/../.."
work=$(mktemp -d); out=build/seance; mkdir -p "$out/key"
c++ -O2 -std=gnu++20 tools/seance/prototype.cpp src/harvest_dsp.cpp -o "$work/seance"
for i in 0 1 2; do "$work/seance" "$1" $i "$work" "${2:-1}" & done; wait
python3 - "$work" "$out" <<'PY'
import os, random, shutil, subprocess, sys
work, out = sys.argv[1:]
names = [f'{k}-{i}' for i in range(3) for k in ('planned', 'random')]
random.SystemRandom().shuffle(names)
jobs = [subprocess.Popen(['ffmpeg', '-v', 'error', '-y', '-i', f'{work}/{n}.wav', '-map_metadata', '-1', '-c:a', 'aac', '-b:a', '320k', f'{out}/piece-{k}.m4a']) for k, n in enumerate(names, 1)]
if any(j.wait() for j in jobs): sys.exit('ffmpeg failed')
with open(f'{out}/key/answers.txt', 'w') as f:
    for k, n in enumerate(names, 1): f.write(f'piece-{k}  {n}\n')
for i in range(3): shutil.copy(f'{work}/plan-{i}.txt', f'{out}/key/')
PY
rm -r "$work"
