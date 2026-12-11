#!/usr/bin/env python3
"""SPACE's data, from the copy of SpaceFields installed on this Mac (the owner's): never in the repo or a public build.

    python3 tools/space_extract.py OUT_DIR [SPACEFIELDS_APP]

Writes OUT_DIR (pushed to the Brick's /mnt/SDCARD/AMALTHEA/SPACE by tools/deploy_brick.py):
  irs.txt          one line per IR: name \\t frames (the order of SPACE's "ir" values, src/space/space_data.cpp)
  ir/NN.s24        IR NN: stereo, interleaved, 24-bit little-endian (the plug-in decodes its ALAC to exactly these)
  noise.s16        the input noise (mono, 16-bit)
  lfo0..3.s16      the LFO shapes (sine, triangle, saw, square; mono, 16-bit)
  satur.f32        SATUR's three curves (3 x 16385 floats), read from the plug-in's binary (SpaceFields 1.7.1)
Needs afconvert (macOS)."""
import hashlib, json, os, plistlib, struct, subprocess, sys, tempfile

APP = sys.argv[2] if len(sys.argv) > 2 else '/Applications/spacefields.app/Wrapper/spacefields.app'
APPEX = os.path.join(APP, 'PlugIns/spacefieldsau.appex')
CFG = os.path.join(APPEX, 'app.config')
# SPACE's IR order (its "ir" values): the plug-in's library, as src/space/space_data.cpp lists it
IRS = ["Alpha centauri", "Andromeda", "Astral meadows", "Blue ocean", "Borealis base", "Capella nebula", "Cosmosis",
       "Creon X8BQ", "Deep sea", "Delta aquarii", "Enchanted experience", "Epsilon forest", "Genesis", "Glass castle",
       "Grain cloud", "Grim echo", "Hurricane galaxy", "Hyperion", "Icicle nebula", "In a galaxy far away",
       "Infinity station", "Long canyon", "Neverland space", "Phyria Z3O", "Power dome", "Proxima orion",
       "Sancus station", "Starfields", "Another space", "Boson visualizer", "Brown dwarf", "Cold fusion", "Cosmic rays",
       "Cygnus zeta", "Deformation collider", "Doppler effect", "Electromagnetic disrupter", "Event horizon",
       "Falling clouds", "Geomagnetic storm", "Heliopause", "Interstellar dust", "Iris cloud", "Microwave radiation",
       "Monolith of time", "Neutrino scanner", "Nuclear power", "Orion star system", "Pattern attractor",
       "Quantum cloud", "Sea of probability", "Sensory deprivation", "Solar wind", "Tachyon impulses",
       "Velocity reflector", "X-ray repeater", "Zeta ophiuchi"]
SATUR_AT = (0x1000b87f8, 0x1000987f0, 0x1000a87f4)   # modes 0, 1, 2 (vm addresses; file offset = address - 2^32)
SATUR_SHA = 'bc2094ca9b2738aa66a54682e78044970ca757fe47186b9cecd18ae1e1db1f38'
CAP = 793800   # the plug-in reads at most 18 s of an IR


def wav_data(path):
    b = open(path, 'rb').read()
    i = b.find(b'fmt ')
    fmt = struct.unpack('<HHIIHH', b[i + 8:i + 24])
    j = 12
    while j < len(b):
        cid, size = b[j:j + 4], struct.unpack('<I', b[j + 4:j + 8])[0]
        if cid == b'data':
            return fmt, b[j + 8:j + 8 + size]
        j += 8 + size + (size & 1)
    raise SystemExit('no data in ' + path)


def decode(src, fmt, tmp):
    out = os.path.join(tmp, os.path.basename(src) + '.wav')
    subprocess.run(['afconvert', '-f', 'WAVE', '-d', fmt, src, out], check=True)
    return wav_data(out)


def main():
    out = sys.argv[1]
    os.makedirs(os.path.join(out, 'ir'), exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        # the IRs: each plist entry "irsN.m4a:<id>,<date>,<normalised>,<rate>,<gain>,<start>,<len>,"
        lib = {}
        for k in (0, 1):
            with open(os.path.join(CFG, 'irs%d.plist' % k), 'rb') as f:
                for name, e in plistlib.load(f).items():
                    v = e.split(':', 1)[1].split(',')
                    if v[2] != '1' or float(v[3]) != 44100.0:
                        raise SystemExit('unexpected IR entry: %s %s' % (name, e))
                    lib[name] = (k, int(v[5]), int(v[6]))
        pcm = {}
        for k in (0, 1):
            fmt, data = decode(os.path.join(CFG, 'irs%d.m4a' % k), 'LEI32', tmp)
            if fmt[1] != 2 or fmt[2] != 44100:
                raise SystemExit('irs%d: not 44.1 kHz stereo' % k)
            pcm[k] = data
        lines = []
        for n, name in enumerate(IRS):
            k, start, frames = lib[name]
            frames = min(frames, CAP)
            raw = pcm[k][start * 8:(start + frames) * 8]
            frames = len(raw) // 8
            s24 = bytearray(frames * 6)
            for i in range(frames * 2):   # the 32-bit word's top three bytes (its low byte is always 0)
                s24[3 * i:3 * i + 3] = raw[4 * i + 1:4 * i + 4]
            open(os.path.join(out, 'ir', '%02d.s24' % n), 'wb').write(bytes(s24))
            lines.append('%s\t%d' % (name, frames))
        open(os.path.join(out, 'irs.txt'), 'w').write('\n'.join(lines) + '\n')
        # the noise and the LFO shapes
        fmt, data = decode(os.path.join(CFG, 'noise.m4a'), 'LEI16', tmp)
        if fmt[1] != 1:
            raise SystemExit('noise: not mono')
        open(os.path.join(out, 'noise.s16'), 'wb').write(data)
        for k, name in enumerate(('sine', 'triangle', 'saw', 'square')):
            fmt, data = wav_data(os.path.join(CFG, 'lfo %s [10].wav' % name))
            if fmt[1] != 1 or fmt[5] != 16:
                raise SystemExit('lfo %s: not mono 16-bit' % name)
            open(os.path.join(out, 'lfo%d.s16' % k), 'wb').write(data)
    # SATUR's curves (data in the plug-in's binary)
    b = open(os.path.join(APPEX, 'spacefieldsau'), 'rb').read()
    if b[:4] == b'\xca\xfe\xba\xbe':
        raise SystemExit('a universal binary: thin it to arm64 first (lipo -thin arm64)')
    curves = b''.join(b[a - 0x100000000:a - 0x100000000 + 16385 * 4] for a in SATUR_AT)
    if hashlib.sha256(curves).hexdigest() != SATUR_SHA:
        raise SystemExit('this SpaceFields is not 1.7.1: its saturation curves are not where SPACE expects them')
    open(os.path.join(out, 'satur.f32'), 'wb').write(curves)
    print('SPACE data:', out, len(IRS), 'IRs')


main()
