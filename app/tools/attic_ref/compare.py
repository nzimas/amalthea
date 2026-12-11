"""compare.py a.wav b.wav [start_s] [len_s]: ATTIC's render against Atelier's.
Prints, per channel, the RMS of each, the relative RMS error after the best single gain (Atelier fades in at the start,
so compare from a steady point), and the log-spectral distance in dB (third-octave bands): the second is what the
ear hears when the signals are not sample-identical (noise, random modulation)."""
import sys
import numpy as np


def read(p):
    d = open(p, 'rb').read()
    i, ch, sr = 12, 1, 48000
    while i + 8 <= len(d):
        tag, ln = d[i:i + 4], int.from_bytes(d[i + 4:i + 8], 'little')
        if tag == b'fmt ':
            ch = int.from_bytes(d[i + 10:i + 12], 'little'); sr = int.from_bytes(d[i + 12:i + 16], 'little')
        if tag == b'data':
            return np.frombuffer(d[i + 8:i + 8 + ln], dtype=np.float32).reshape(-1, ch), sr
        i += 8 + ln + (ln & 1)


def bands(x, sr):
    X = np.abs(np.fft.rfft(x * np.hanning(len(x)))) ** 2
    f = np.fft.rfftfreq(len(x), 1 / sr)
    edges = 20 * 2 ** (np.arange(0, 31) / 3)
    return np.array([X[(f >= lo) & (f < hi)].sum() + 1e-20 for lo, hi in zip(edges[:-1], edges[1:])])


def main():
    a, sr = read(sys.argv[1]); b, _ = read(sys.argv[2])
    st = float(sys.argv[3]) if len(sys.argv) > 3 else 1.0
    ln = float(sys.argv[4]) if len(sys.argv) > 4 else 2.0
    s, e = int(st * sr), int((st + ln) * sr)
    for c in range(min(a.shape[1], b.shape[1])):
        x, y = a[s:e, c].astype(np.float64), b[s:e, c].astype(np.float64)
        g = (x @ y) / max(y @ y, 1e-30)
        err = np.sqrt(np.mean((x - g * y) ** 2)) / max(np.sqrt(np.mean(x ** 2)), 1e-30)
        bx, by = bands(x, sr), bands(y, sr)
        keep = (bx > bx.max() * 1e-6) | (by > by.max() * 1e-6)
        lsd = np.sqrt(np.mean((10 * np.log10(bx[keep] / by[keep])) ** 2)) if keep.any() else 0
        print(f'ch{c}: rms {np.sqrt(np.mean(x**2)):.4f} vs {np.sqrt(np.mean(y**2)):.4f}  '
              f'level {20*np.log10(max(np.sqrt(np.mean(x**2)),1e-12)/max(np.sqrt(np.mean(y**2)),1e-12)):+.2f} dB  '
              f'sample err {100*err:.2f}% (gain {g:.4f})  spectrum {lsd:.2f} dB')


if __name__ == "__main__":
    main()
