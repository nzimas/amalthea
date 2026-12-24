# SPDX-License-Identifier: GPL-3.0-or-later
"""What `fireflies_render camps` came out as: each part's loudness, brightness, its spectrum against the others', attacks.
Usage: python -I camps.py FILE [SECONDS A PART]   (numpy)"""
import sys, wave, numpy as np
w = wave.open(sys.argv[1]); sr = w.getframerate(); x = np.frombuffer(w.readframes(w.getnframes()), '<i2').reshape(-1, 2) / 32768; part = float(sys.argv[2]) if len(sys.argv) > 2 else 12
edge = np.geomspace(60, 14000, 41); B = []
for k in range(int(len(x) / sr / part)):
    y = x[int((k * part + 3) * sr):int((k + 1) * part * sr)]; m = y.mean(1); n = 8192; S = sum(abs(np.fft.rfft(m[i:i + n] * np.hanning(n))) ** 2 for i in range(0, len(m) - n, n // 2)); f = np.fft.rfftfreq(n, 1 / sr)
    b = np.array([S[(f >= a) & (f < c)].sum() + 1e-9 for a, c in zip(edge, edge[1:])]); b = np.maximum(10 * np.log10(b / b.sum()), -45); B.append(b)
    e = np.sqrt(np.convolve(m ** 2, np.ones(441) / 441, 'same')[::441] + 1e-12); L = 20 * np.log10(e)
    print('part %d  rms %.1f dB  centre %5.0f Hz  quiet tenth %.0f dB  loud tenth %.0f dB' % (k, 20 * np.log10(np.sqrt((m ** 2).mean()) + 1e-9), (S * f).sum() / S.sum(), np.percentile(L, 10), np.percentile(L, 90)))
print('spectra apart, dB:'); [print('  ', ' '.join('%4.1f' % np.sqrt(((a - b) ** 2).mean()) for b in B)) for a in B]
