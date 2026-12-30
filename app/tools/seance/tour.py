#!/usr/bin/env python3
"""A listening tour of SEANCE's packs: every instrument named aloud, then some notes of each way it is played.
Usage: tour.py <out.m4a> [pack ...]       (all packs if none is named; prints where each begins)"""
import os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))), 'assets/seance/packs')
FIRST = ['PREPARED PIANO', 'BARTON 1709', 'STEINWAY', 'BITKLAVIER', 'HARPSICHORDS', 'PLUCKED KEYS', 'CELLO', 'CELLO BOWING', 'CARILLON', 'TUBULAR BELLS', 'CHOIR']
def ff(*a): return subprocess.run(['ffmpeg', '-hide_banner', '-nostdin', '-y', *a], capture_output=True, text=True, check=True).stderr
def read(name):
    with open(f'{HERE}/{name}.snd', 'rb') as f:
        n = int(f.readline().split()[1]); rows = [f.readline().decode().rstrip('\n').split('|') for _ in range(n)]; f.readline()
        return [(r[1], int(r[4]), int(r[5]), f.read(int(r[2]))) for r in rows]
def spread(l, n): return l if len(l) <= n else [l[round(i * (len(l) - 1) / (n - 1))] for i in range(n)]
def phrase(sounds, name):   # of each manner a few notes, low to high, of one chord where there are enough; at most 24 in all
    of = {}
    for s in sounds: of.setdefault(re.sub(r'(^|\s)[A-G]( sharp)? ?\d( .*)?$|\s\d+$', '', s[0]) or ('soft' if s[2] == 0 else 'loud'), []).append(s)
    each = max(3, min(8, 24 // len(of))); out = []
    if name == 'PREPARED PIANO': return [(s, False) for s in spread(sounds, 18)]   # (mostly without a pitch: by its keys)
    for l in spread(list(of.values()), 8):
        l = sorted(l, key=lambda s: (s[1], s[2])); c = [s for s in l if s[1] % 12 in (2, 5, 9, 0, 4)]; l = c if len({s[1] for s in c}) >= each else l
        one = {s[1] or i: s for i, s in enumerate(l)} if l[0][1] else dict(enumerate(l)); out += [(s, i == 0) for i, s in enumerate(spread(list(one.values()), each))]
    return out
def part(job):
    name, t = job; at = 1.9; d = f'{t}/{name}'; os.mkdir(d); gap = 1.6 if name in FIRST else 1.1
    subprocess.run(['say', '-o', f'{d}/say.aiff', name.lower().replace('1709', 'seventeen oh nine')], check=True); ins, mix = ['-i', f'{d}/say.aiff'], ['[0]aresample=48000,aformat=channel_layouts=stereo,volume=-16dB[v]']
    for i, (s, new) in enumerate(phrase(read(name), name)):
        open(f'{d}/{i}.webm', 'wb').write(s[3]); at += .9 if new and i else 0; ins += ['-i', f'{d}/{i}.webm']; mix.append(f'[{i + 1}]atrim=0:7,afade=t=out:st=4:d=3,adelay={round(at * 1000)}:all=1[s{i}]'); at += gap
    n = i + 1; ff(*ins, '-filter_complex', ';'.join(mix) + ';' + ''.join(f'[s{k}]' for k in range(n)) + f'amix={n}:normalize=0:duration=longest[m]', '-map', '[m]', '-t', f'{at + 4}', '-c:a', 'pcm_f32le', f'{d}/m.wav', '-map', '[v]', '-c:a', 'pcm_f32le', f'{d}/v.wav')
    e = ff('-i', f'{d}/m.wav', '-af', 'ebur128=peak=true', '-f', 'null', '-'); loud = float(re.findall(r'I:\s+(-?[\d.]+) LUFS', e)[-1]); top = float(re.findall(r'Peak:\s+(-?[\d.]+) dBFS', e)[-1]); up = min(-20 - loud, -1.5 - top)
    ff('-i', f'{d}/m.wav', '-i', f'{d}/v.wav', '-filter_complex', f'[0]volume={up:.1f}dB[a];[a][1]amix=2:normalize=0:duration=first', '-ar', '48000', '-ac', '2', '-c:a', 'pcm_s16le', f'{t}/{name}.wav')
    return at + 4, n
def main():
    if len(sys.argv) < 2: sys.exit(__doc__)
    have = {f[:-4] for f in os.listdir(HERE) if f.endswith('.snd')}; names = sys.argv[2:] or [n for n in FIRST if n in have] + sorted(have - set(FIRST))
    with tempfile.TemporaryDirectory() as t:
        with ThreadPoolExecutor(6) as p: done = list(p.map(part, [(n, t) for n in names]))
        open(f'{t}/list', 'w').write(''.join(f"file '{t}/{n}.wav'\n" for n in names)); ff('-f', 'concat', '-safe', '0', '-i', f'{t}/list', '-c:a', 'aac', '-b:a', '192k', sys.argv[1]); at = 0
        for n, (long, many) in zip(names, done): print(f'{int(at) // 60}:{int(at) % 60:02d}  {n} ({many})'); at += long
        print(f'{int(at) // 60}:{int(at) % 60:02d}  end')
if __name__ == '__main__': main()
