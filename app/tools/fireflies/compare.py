#!/usr/bin/env python3
"""How different are two stretches of sound? Prints, for each file (or FILE@FROM-TO seconds), what an ear would hold on to:
attacks a second, how evenly they fall, how alike one beat is to the next, brightness, low weight, width, held notes; then the distance of
each from the first, each measure in units of what listeners just notice (rough: assumed, not tested)."""
import sys, wave
import numpy as np
def load(a):
    f, _, s = a.partition('@'); w = wave.open(f); x = np.frombuffer(w.readframes(w.getnframes()), '<i2').reshape(-1, w.getnchannels()).astype(float) / 32768; sr = w.getframerate()
    if s: p, q = map(float, s.split('-')); x = x[int(p * sr):int(q * sr)]
    return x, sr
def look(a):
    x, sr = load(a); m = x.mean(1); n = 1024; h = 256; k = (len(m) - n) // h; F = np.abs(np.fft.rfft(np.lib.stride_tricks.sliding_window_view(m, n)[::h][:k] * np.hanning(n), axis=1)); f = np.fft.rfftfreq(n, 1 / sr); E = (F ** 2); L = np.log1p(200 * F); flux = np.maximum(0, np.diff(L, axis=0)).sum(1); flux /= flux.max() + 1e-9
    fr = sr / h; on = [i for i in range(3, len(flux) - 3) if flux[i] == flux[i-3:i+4].max() and flux[i] > .12]; keep = []
    for i in on:
        if not keep or i - keep[-1] > .035 * fr: keep.append(i)
    d = np.diff(keep) / fr; heft = [flux[i] for i in keep]; ac = flux - flux.mean(); c = np.correlate(ac, ac, 'full')[len(ac)-1:]; c /= c[0]; lo, up = int(.25 * fr), int(8 * fr)
    t = E.sum(1); g = E[:, (f > 40)]; ff = f[f > 40]; loud = t > np.percentile(t, 20); cen = np.exp((g[loud] * np.log(ff)).sum() / g[loud].sum()); low = E[:, f < 150].sum() / E.sum(); s = x[:, 0] - x[:, -1]; width = np.sqrt((s ** 2).mean() / (4 * (m ** 2).mean() + 1e-12))
    env = np.sqrt(np.convolve(m ** 2, np.ones(441) / 441)[::441]) + 1e-3; dyn = 20 * np.log10(np.percentile(env, 95) / np.percentile(env, 30))
    chroma = np.zeros((k, 12)); ok = (f > 60) & (f < 2000); pc = np.round(12 * np.log2(f[ok] / 440)).astype(int) % 12; np.add.at(chroma.T, pc, E[:, ok].T); block = int(2 * fr); C = np.array([chroma[i:i+block].sum(0) for i in range(0, k - block, block)]); C /= np.linalg.norm(C, axis=1, keepdims=True) + 1e-9; move = 1 - np.mean((C[1:] * C[:-1]).sum(1)) if len(C) > 1 else 0
    return dict(attacks=len(keep) / (len(m) / sr), uneven=np.std(d) / np.mean(d) if len(d) > 2 else 0, heft=np.std(heft), recur=c[lo:up].max(), bright=cen, low=low, width=width, swing=dyn, level=20 * np.log10(np.sqrt((x ** 2).mean())), chords=move)
unit = dict(attacks=.8, uneven=.12, heft=.05, recur=.12, bright=.18, low=.12, width=.08, swing=3, level=2, chords=.1)
if __name__ == '__main__':
    first = None
    for a in sys.argv[1:]:
        r = look(a); print(a.split('/')[-1].ljust(34), ' '.join('%s %.2f' % (k, v) for k, v in r.items()), end='')
        if first is None: first = r; print()
        else: d = {k: (abs(np.log(r[k] / first[k])) if k == 'bright' else abs(r[k] - first[k])) / unit[k] for k in r}; print('\n    -> distance %.1f  (%s)' % (np.sqrt(np.mean([v * v for v in d.values()])), ' '.join('%s %.1f' % (k, v) for k, v in sorted(d.items(), key=lambda q: -q[1])[:4])))
