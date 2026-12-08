#!/usr/bin/env python3
"""ARSONIST's sample packs (docs/ARSONIST.md): every library ARSONIST plays, turned into one .arsn file each.

Usage: tools/arsonist/make_pack.py <raw libraries> <out dir> [pack ...]
  <raw libraries>: the folder the libraries were unpacked into (crocell/, naked/, freepats/, bass/, vsco/, musescore/ ..)
  packs: guitar bass crocell muldjord naked choir strings organ brass (all when none are named)

An .arsn file (little-endian; read by src/arsonist_pack.cpp):
  header   'ARSN' u32 version, u32 channels, u32 rate, u32 instruments, u32 zones, u64 pcmOffset, u64 pcmFrames, char name[32]
  instrument * n: char name[24], u8 role, u8 choke, u8 pad[2], u32 firstZone, u32 zoneCount, f32 gain
  zone * n: u32 instrument, u8 lokey, hikey, keycenter, lovel, hivel, rr, artic, flags, f32 power, f32 tune (cents),
            f32 gain, u64 offset (frames from pcmOffset), u32 length, u32 loopStart, u32 loopEnd, u32 pad
  PCM: int16, interleaved `channels`, from pcmOffset (4096-aligned), each zone's frames contiguous.
Every sample is resampled to 44.1 kHz by ffmpeg (a 128-tap Kaiser filter). Needs numpy and ffmpeg.
"""
import os, re, struct, subprocess, sys, math, glob, xml.etree.ElementTree as ET
import numpy as np

RATE = 44100
VERSION = 1

# ------------------------------------------------------------------------------------------------ audio
def read_audio(path, channels=None):
    """(frames, ch) float32 at 44.1 kHz."""
    probe = subprocess.run(['ffprobe', '-v', 'error', '-select_streams', 'a:0', '-show_entries', 'stream=channels',
                            '-of', 'csv=p=0', path], capture_output=True, text=True, check=True)
    ch = int(probe.stdout.strip().split(',')[0])
    cmd = ['ffmpeg', '-v', 'error', '-i', path, '-af', 'aresample=%d:filter_size=128:phase_shift=12:cutoff=0.975:filter_type=kaiser:kaiser_beta=12' % RATE,
           '-f', 'f32le', '-acodec', 'pcm_f32le']
    if channels is not None and channels != ch:
        cmd += ['-ac', str(channels)]; ch = channels
    cmd += ['-']
    raw = subprocess.run(cmd, capture_output=True, check=True).stdout
    return np.frombuffer(raw, dtype='<f4').reshape(-1, ch).copy()

def trim(x, floor_db=-66.0, max_seconds=None, fade_ms=30.0, keep_start=True):
    """Cuts the tail below floor_db under the sample's own peak; fades the last fade_ms."""
    if len(x) == 0:
        return x
    env = np.max(np.abs(x), axis=1)
    peak = float(env.max()) or 1.0
    above = np.nonzero(env > peak * 10 ** (floor_db / 20))[0]
    end = int(above[-1]) + int(0.01 * RATE) if len(above) else len(x)
    if max_seconds:
        end = min(end, int(max_seconds * RATE))
    end = max(min(end, len(x)), 64)
    y = x[:end].copy()
    f = min(int(fade_ms * RATE / 1000), len(y) // 2)
    if f > 0:
        y[-f:] *= np.linspace(1.0, 0.0, f, dtype=np.float32)[:, None]
    return y

def find_loop(x, min_len=0.6, search_from=0.35):
    """A crossfaded sustain loop for a long note: the most similar pair of zero-crossing points between search_from
    of the sample and its last tenth, at least min_len seconds apart. Returns (start, end) with the end crossfaded
    into the start in place (x is changed)."""
    mono = x.mean(axis=1)
    n = len(mono)
    if n < RATE * (min_len + 0.4):
        return 0, 0
    a0, a1 = int(n * search_from), int(n * 0.6)
    b0, b1 = int(n * 0.7), int(n * 0.95)
    win = 1024
    def crossings(lo, hi):
        z = np.nonzero((mono[lo:hi - 1] <= 0) & (mono[lo + 1:hi] > 0))[0] + lo
        return z[:: max(1, len(z) // 200)]
    best, pair = None, (0, 0)
    for s in crossings(a0, a1):
        for e in crossings(b0, b1):
            if e - s < min_len * RATE or e + win > n:
                continue
            d = float(np.sum((mono[s:s + win] - mono[e:e + win]) ** 2))
            if best is None or d < best:
                best, pair = d, (int(s), int(e))
    s, e = pair
    if e <= s:
        return 0, 0
    xf = min(int(0.08 * RATE), (e - s) // 3)
    fade = np.linspace(0.0, 1.0, xf, dtype=np.float32)[:, None]
    x[e - xf:e] = x[e - xf:e] * (1 - fade) + x[s - xf:s] * fade if s >= xf else x[e - xf:e]
    return s, e

# ------------------------------------------------------------------------------------------------ SFZ
NOTE = {'c': 0, 'd': 2, 'e': 4, 'f': 5, 'g': 7, 'a': 9, 'b': 11}
def note_number(v):
    v = v.strip()
    if re.fullmatch(r'-?\d+', v):
        return int(v)
    m = re.fullmatch(r'([a-gA-G])([#b]?)(-?\d+)', v)
    if not m:
        raise ValueError('note ' + v)
    n = NOTE[m.group(1).lower()] + (1 if m.group(2) == '#' else -1 if m.group(2) == 'b' else 0)
    return n + (int(m.group(3)) + 1) * 12

def sfz_regions(path):
    """Every <region> of an SFZ with the opcodes of its <global>/<master>/<group> applied (a subset: what these
    libraries use). Sample paths are made absolute."""
    root = os.path.dirname(os.path.abspath(path))
    defines = {}
    def expand(p, depth=0):
        text = open(p, encoding='utf-8', errors='replace').read()
        text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
        out = []
        for line in text.splitlines():
            line = line.split('//')[0]
            ds = re.findall(r'#define\s+(\$\w+)\s+(\S+)', line)   # (some libraries put two on a line)
            if ds:
                defines.update(ds); continue
            m = re.match(r'\s*#include\s+"([^"]+)"', line)
            if m:
                inc = os.path.join(root, m.group(1).replace('\\', '/'))
                out.extend(expand(inc, depth + 1)); continue
            for k in sorted(defines, key=len, reverse=True):   # longest first: $VEL10 before $VEL1
                line = line.replace(k, defines[k])
            out.append(line)
        return out
    lines = expand(path)
    tokens = re.findall(r'<\w+>|[\w$]+=(?:[^=<]*?)(?=\s+[\w$]+=|\s*<|\s*$)', '\n'.join(lines), flags=re.M)
    level = {'global': {}, 'master': {}, 'group': {}, 'control': {}}
    region, current, regions = None, None, []
    def close():
        if region is not None:
            r = {}
            for k in ('control', 'global', 'master', 'group'):
                r.update(level[k])
            r.update(region)
            regions.append(r)
    for t in tokens:
        if t.startswith('<'):
            close(); region = None
            h = t[1:-1]
            if h == 'region':
                region = {}; current = region
            elif h in level:
                if h == 'global':
                    level['master'] = {}; level['group'] = {}
                if h == 'master':
                    level['group'] = {}
                level[h] = {}; current = level[h]
            else:
                current = {}
            continue
        k, v = t.split('=', 1)
        if current is not None:
            current[k.strip()] = v.strip()
    close()
    for r in regions:
        if 'sample' in r:
            base = r.get('default_path', '').replace('\\', '/')
            r['sample'] = os.path.normpath(os.path.join(root, base, r['sample'].replace('\\', '/')))
        if 'key' in r:
            r.setdefault('lokey', r['key']); r.setdefault('hikey', r['key']); r.setdefault('pitch_keycenter', r['key'])
    return [r for r in regions if 'sample' in r]

# ------------------------------------------------------------------------------------------------ pack
class Pack:
    def __init__(self, name, channels):
        self.name, self.channels = name, channels
        self.instruments, self.zones, self.audio = [], [], []
        self.frames = 0

    def instrument(self, name, role=0, choke=0, gain=1.0):
        self.instruments.append(dict(name=name, role=role, choke=choke, gain=gain, zones=[]))
        return len(self.instruments) - 1

    def zone(self, inst, audio, lokey=0, hikey=127, keycenter=60, lovel=0, hivel=127, rr=0, artic=0, flags=0,
             power=1.0, tune=0.0, gain=1.0, loop=(0, 0)):
        assert audio.shape[1] == self.channels, (audio.shape, self.channels)
        z = dict(inst=inst, lokey=lokey, hikey=hikey, keycenter=keycenter, lovel=lovel, hivel=hivel, rr=rr, artic=artic,
                 flags=flags, power=power, tune=tune, gain=gain, offset=self.frames, length=len(audio),
                 loopStart=loop[0], loopEnd=loop[1])
        self.instruments[inst]['zones'].append(z)
        self.audio.append(audio)
        self.frames += len(audio)

    def write(self, path):
        peak = max((float(np.max(np.abs(a))) for a in self.audio), default=1.0) or 1.0
        scale = 0.97 / peak
        order = []
        for i, ins in enumerate(self.instruments):
            ins['first'] = len(order)
            order.extend(ins['zones'])
        hdr_size = 4 + 4 * 5 + 8 * 2 + 32
        table = hdr_size + 40 * len(self.instruments) + 48 * len(order)
        pcm_offset = (table + 4095) // 4096 * 4096
        with open(path + '.tmp', 'wb') as f:
            f.write(b'ARSN' + struct.pack('<5I2Q', VERSION, self.channels, RATE, len(self.instruments), len(order),
                                          pcm_offset, self.frames))
            f.write(self.name.encode()[:31].ljust(32, b'\0'))
            for ins in self.instruments:
                f.write(ins['name'].encode()[:23].ljust(24, b'\0'))
                f.write(struct.pack('<BB2xIIf', ins['role'], ins['choke'], ins['first'], len(ins['zones']), ins['gain']))
            for z in order:
                f.write(struct.pack('<I8BfffQIIII', z['inst'], z['lokey'], z['hikey'], z['keycenter'], z['lovel'], z['hivel'],
                                    z['rr'], z['artic'], z['flags'], z['power'], z['tune'], z['gain'], z['offset'],
                                    z['length'], z['loopStart'], z['loopEnd'], 0))
            f.write(b'\0' * (pcm_offset - f.tell()))
            for a in self.audio:
                f.write(np.clip(np.round(a * scale * 32767), -32768, 32767).astype('<i2').tobytes())
        os.replace(path + '.tmp', path)
        mb = os.path.getsize(path) / 1e6
        print('%s: %d instruments, %d zones, %.1f s, %.1f MB' % (os.path.basename(path), len(self.instruments), len(order),
                                                                   self.frames / RATE, mb))

# ------------------------------------------------------------------------------------------------ the packs
def build_guitar(raw, out):
    """FreePats FSBS direct (CC0): a Fender's bridge pickup, DI. artic = the string (1 = low E .. 6 = high E), so a
    riff fingered on a string plays that string's samples; rr = the round robin; the soft layer is lovel 0 .. 92."""
    sfz = glob.glob(os.path.join(raw, 'freepats', '*', '*bridge*.sfz'))[0]
    p = Pack('GUITAR DI', 1)
    inst = p.instrument('GUITAR')
    for r in sfz_regions(sfz):
        m = re.search(r'_s(\d)', os.path.basename(r['sample']))
        string = int(m.group(1)) if m else 0
        m = re.search(r'_(\d+)\.wav$', r['sample'])
        rr = int(m.group(1)) - 1 if m else 0
        a = trim(read_audio(r['sample'], 1), floor_db=-60, max_seconds=5.0, fade_ms=250)
        p.zone(inst, a, lokey=note_number(r.get('lokey', '0')), hikey=note_number(r.get('hikey', '127')),
               keycenter=note_number(r['pitch_keycenter']), lovel=int(r.get('lovel', 0)), hivel=int(r.get('hivel', 127)),
               rr=rr, artic=string)
    p.write(os.path.join(out, 'guitar.arsn'))

def build_bass(raw, out):
    """Karoryfer Black And Blue Basses (CC0), the picked blue solidbody: f and ff layers, eight round robins; artic 1:
    its dead (fake) notes, for palm mutes."""
    progs = glob.glob(os.path.join(raw, 'bass', '**', 'Programs'), recursive=True)[0]
    p = Pack('BASS', 1)
    inst = p.instrument('BASS')
    for mapname, lovel, hivel, artic in (('babyblue_reg_f_map', 0, 63, 0), ('babyblue_reg_ff_map', 64, 127, 0),
                                         ('babyblue_fake_det_f_map', 0, 63, 1), ('babyblue_fake_det_ff_map', 64, 127, 1)):
        path = os.path.join(progs, 'maps', mapname + '.sfz')
        for r in sfz_regions(path):
            r['sample'] = os.path.normpath(os.path.join(progs, os.path.relpath(r['sample'], os.path.dirname(path))))
            if not os.path.exists(r['sample']):
                r['sample'] = os.path.normpath(os.path.join(progs, 'maps', r['sample']))
            a = trim(read_audio(r['sample'], 1), floor_db=-60, max_seconds=4.0 if artic == 0 else 1.0, fade_ms=150)
            p.zone(inst, a, lokey=note_number(r.get('lokey', '0')), hikey=note_number(r.get('hikey', '127')),
                   keycenter=note_number(r.get('pitch_keycenter', r.get('lokey', '60'))), lovel=lovel, hivel=hivel,
                   rr=int(r.get('seq_position', 1)) - 1, artic=artic)
    p.write(os.path.join(out, 'bass.arsn'))


# The drum pieces (src/arsonist.hpp ArsDrum), by number.
KICK, SNARE, RIM, HAT_CLOSED, HAT_OPEN, HAT_PEDAL, RIDE, BELL, CRASH, CRASH2, CHINA, SPLASH, TOM1, TOM2, TOM3, TOM4 = range(16)
DRUM_NAMES = ['KICK', 'SNARE', 'RIM', 'HAT CLOSED', 'HAT OPEN', 'HAT PEDAL', 'RIDE', 'BELL', 'CRASH', 'CRASH 2', 'CHINA',
              'SPLASH', 'TOM 1', 'TOM 2', 'TOM 3', 'TOM 4']
SHELLS = {KICK, SNARE, RIM, TOM1, TOM2, TOM3, TOM4}

def pan_mono(a, pan):
    """A mono (frames, 1) to stereo, equal power; pan 0 left .. 1 right."""
    return np.concatenate([a * math.cos(pan * math.pi / 2), a * math.sin(pan * math.pi / 2)], axis=1) * math.sqrt(2)

def drum_hits(p, pieces, hits, gain=1.0):
    """hits: {(piece, hitkey): {'close': [stereo arrays], 'room': [stereo arrays]}} mixed to the four channels (CLOSE L R,
    ROOM L R), trimmed, their power measured (the CLOSE stem's loudness over its first 60 ms) and written as zones."""
    insts = {}
    for piece in sorted(pieces):
        insts[piece] = p.instrument(DRUM_NAMES[piece], role=piece, gain=gain)
    for (piece, key), mics in sorted(hits.items(), key=lambda kv: (kv[0][0], str(kv[0][1]))):
        parts = mics['close'] + mics['room']
        if not mics['close'] or piece not in insts:
            continue
        n = max(len(a) for a in parts)
        four = np.zeros((n, 4), dtype=np.float32)
        for a in mics['close']:
            four[:len(a), 0:2] += a
        for a in mics['room']:
            four[:len(a), 2:4] += a
        four = trim(four, floor_db=-62, max_seconds=3.0 if piece in SHELLS else 7.0, fade_ms=120 if piece in SHELLS else 400)
        head = four[:int(0.06 * RATE), 0:2]
        power = float(np.sqrt(np.mean(head ** 2)) + 1e-9)
        p.zone(insts[piece], four, power=power)
    # Power on a log scale, 0 .. 1 within each instrument (findHit wants it so).
    for ins in p.instruments:
        zs = ins['zones']
        if not zs:
            continue
        logs = [math.log10(z['power']) for z in zs]
        lo, hi = min(logs), max(logs)
        for z, l in zip(zs, logs):
            z['power'] = (l - lo) / (hi - lo) if hi > lo else 1.0

def build_naked(raw, out):
    """Naked Drums (Wilkinson Audio, CC-BY 4.0): every mic of every hit, the direct mics (panned as the kit's defaults)
    and overheads summed to CLOSE, the close and far rooms to ROOM. The mid-side and wide china mics are left out."""
    sfz = glob.glob(os.path.join(raw, 'naked', '*', '*', '*', 'Stereo', 'Naked Drums.sfz'))[0]
    macro = open(os.path.join(os.path.dirname(sfz), '..', 'Data', 'macro.txt'), encoding='utf-8', errors='replace').read()
    group_name = {v: k for k, v in re.findall(r'#define\s+\$GRP_(\w+)\s+(\d+)', macro)}
    piece_of_key = {36: KICK, 38: SNARE, 40: RIM, 42: HAT_CLOSED, 49: HAT_OPEN, 44: HAT_PEDAL, 51: RIDE, 53: BELL,
                    55: CRASH, 57: CRASH2, 50: CHINA, 54: SPLASH, 48: TOM1, 47: TOM2, 45: TOM3, 41: TOM4}
    # Where each direct mic sits (the kit's own default pans, 0 left .. 1 right; drummer's view).
    pan = {'KICK': 0.5, 'SNR': 0.5, 'TOM1': 0.2, 'TOM2': 0.35, 'TOM3': 0.5, 'TOM4': 0.65, 'TOM5': 0.8, 'HH': 0.35, 'RD': 0.65}
    hits, pieces = {}, set()
    p = Pack('NAKED DRUMS', 4)
    for r in sfz_regions(sfz):
        name = group_name.get(r.get('group', ''), '')
        mic = name.split('_')[0]
        if mic not in ('DI', 'OH', 'CR', 'FR') or 'silence' in r['sample'] or not os.path.exists(r['sample']):
            continue
        if any(k.startswith(('locc', 'hicc')) and not k.endswith(('cc20', 'cc21', 'cc22', 'cc23', 'cc24', 'cc25', 'cc26', 'cc27',
               'cc28', 'cc29', 'cc30', 'cc31', 'cc41', 'cc42', 'cc43', 'cc44')) for k in r):
            continue   # the variable hi-hat (CC 4) and other conditional layers
        key = int(r.get('key', r.get('lokey', -1)))
        if key not in piece_of_key:
            continue
        piece = piece_of_key[key]
        db = sum(float(r.get(k, 0) or 0) for k in ('volume', 'group_volume', 'master_volume'))
        a = read_audio(r['sample']) * (10 ** (db / 20))
        if a.shape[1] == 1:
            what = name.split('_')[1] if '_' in name else ''
            a = pan_mono(a, pan.get(what, 0.5))
        hit = hits.setdefault((piece, (r.get('seq_position', '1'), r.get('lovel', '0'))), {'close': [], 'room': []})
        hit['close' if mic in ('DI', 'OH') else 'room'].append(a)
        pieces.add(piece)
    drum_hits(p, pieces, hits)
    p.write(os.path.join(out, 'naked.arsn'))

# ------------------------------------------------------------------------------------------------ SF2
def sf2_preset(path, bank, program):
    """The zones of one SoundFont 2 preset: [{lokey, hikey, lovel, hivel, root, tune (cents), audio (frames, ch) at its
    own rate, rate, loop (start, end) or None, pan}], instrument zones under the preset's, a stereo pair as one zone."""
    data = open(path, 'rb').read()
    chunks = {}
    def walk(off, end):
        while off + 8 <= end:
            cid, size = data[off:off + 4], struct.unpack('<I', data[off + 4:off + 8])[0]
            if cid in (b'RIFF', b'LIST'):
                walk(off + 12, off + 8 + size)
            else:
                chunks[cid] = (off + 8, size)
            off += 8 + size + (size & 1)
    walk(0, len(data))
    def table(cid, fmt):
        o, s = chunks[cid]; n = struct.calcsize(fmt)
        return [struct.unpack(fmt, data[o + i * n:o + (i + 1) * n]) for i in range(s // n)]
    phdr, pbag, pgen = table(b'phdr', '<20sHHHIII'), table(b'pbag', '<HH'), table(b'pgen', '<HH')
    inst, ibag, igen = table(b'inst', '<20sH'), table(b'ibag', '<HH'), table(b'igen', '<HH')
    shdr = table(b'shdr', '<20sIIIIIBbHH')
    so, ss = chunks[b'smpl']
    smpl = np.frombuffer(data, dtype='<i2', count=ss // 2, offset=so)
    def gens(bags, gentab, i0, i1):
        zones = []
        for b in range(i0, i1):
            g = {}
            for k in range(bags[b][0], bags[b + 1][0]):
                op, amt = gentab[k]
                g[op] = amt
            zones.append(g)
        return zones
    def rng(v): return v & 0xff, v >> 8
    def s16(v): return v - 65536 if v >= 32768 else v
    out, used = [], set()
    for i in range(len(phdr) - 1):
        if phdr[i][2] != bank or phdr[i][1] != program:
            continue
        pz = gens(pbag, pgen, phdr[i][3], phdr[i + 1][3])
        pglobal = pz[0] if pz and 41 not in pz[0] else {}
        for z in pz:
            if 41 not in z:
                continue
            pk, pv = rng(z.get(43, 0x7f00)), rng(z.get(44, 0x7f00))
            ii = z[41]
            iz = gens(ibag, igen, inst[ii][1], inst[ii + 1][1])
            iglobal = iz[0] if iz and 53 not in iz[0] else {}
            for g0 in iz:
                if 53 not in g0:
                    continue
                g = dict(iglobal); g.update(g0)
                sid = g[53]
                if sid in used:
                    continue
                name, start, end, ls, le, rate, opitch, pcorr, link, stype = shdr[sid]
                k0, k1 = rng(g.get(43, 0x7f00)); v0, v1 = rng(g.get(44, 0x7f00))
                k0, k1 = max(k0, pk[0]), min(k1, pk[1]); v0, v1 = max(v0, pv[0]), min(v1, pv[1])
                if k0 > k1 or v0 > v1:
                    continue
                root = g.get(58, opitch)
                tune = s16(g.get(51, 0)) * 100 + s16(g.get(52, 0)) + pcorr \
                    + s16(pglobal.get(51, 0)) * 100 + s16(z.get(51, 0)) * 100 + s16(pglobal.get(52, 0)) + s16(z.get(52, 0))
                a = smpl[start:end].astype(np.float32) / 32768.0
                # A stereo pair: this zone and its linked sample's (same key range) as left and right.
                partner = None
                if stype in (2, 4):
                    for g1 in iz:
                        if g1.get(53) == link and rng(g1.get(43, 0x7f00)) == rng(g0.get(43, 0x7f00)):
                            partner = link
                if partner is not None:
                    _, s2, e2, _, _, _, _, _, _, _ = shdr[partner]
                    b = smpl[s2:s2 + (end - start)].astype(np.float32) / 32768.0
                    left, right = (b, a) if stype == 2 else (a, b)
                    n = min(len(left), len(right))
                    audio = np.stack([left[:n], right[:n]], axis=1)
                    used.add(partner)
                else:
                    audio = np.stack([a, a], axis=1)
                used.add(sid)
                looping = g.get(54, 0) in (1, 3)
                out.append(dict(lokey=k0, hikey=k1, lovel=v0, hivel=v1, root=root, tune=tune, audio=audio, rate=rate,
                                loop=(ls - start, le - start) if looping and le > ls else None,
                                pan=s16(g.get(17, 0)) + s16(z.get(17, 0)), mono=partner is None))
    # Two mono zones over the same keys, one panned left and one right: one stereo zone.
    merged, taken = [], set()
    for i, a in enumerate(out):
        if i in taken:
            continue
        if a['mono']:
            for j in range(i + 1, len(out)):
                b = out[j]
                if j not in taken and b['mono'] and (a['lokey'], a['hikey'], a['lovel'], a['hivel']) == (b['lokey'], b['hikey'], b['lovel'], b['hivel']) \
                        and (a['pan'] < 0) != (b['pan'] < 0):
                    left, right = (a, b) if a['pan'] < b['pan'] else (b, a)
                    n = min(len(left['audio']), len(right['audio']))
                    a = dict(left, audio=np.stack([left['audio'][:n, 0], right['audio'][:n, 0]], axis=1), mono=False)
                    taken.add(j)
                    break
        merged.append(a)
    return merged

def resample(audio, rate):
    """(frames, ch) float32 from `rate` to 44.1 kHz, through ffmpeg (the same filter as every other sample)."""
    if rate == RATE:
        return audio, 1.0
    ch = audio.shape[1]
    cmd = ['ffmpeg', '-v', 'error', '-f', 'f32le', '-ar', str(rate), '-ac', str(ch), '-i', '-', '-af',
           'aresample=%d:filter_size=128:phase_shift=12:cutoff=0.975:filter_type=kaiser:kaiser_beta=12' % RATE,
           '-f', 'f32le', '-acodec', 'pcm_f32le', '-']
    raw = subprocess.run(cmd, input=audio.astype('<f4').tobytes(), capture_output=True, check=True).stdout
    return np.frombuffer(raw, dtype='<f4').reshape(-1, ch).copy(), RATE / rate

def build_choir(raw, out):
    """MuseScore General (MIT): Choir Aahs and Voice Oohs, stereo, with the SoundFont's own loops (moved to 44.1 kHz).
    Instrument 0: AAHS, 1: OOHS."""
    sf2 = os.path.join(raw, 'musescore', 'MuseScore_General.sf2')
    p = Pack('CHOIR', 2)
    for name, program in (('AAHS', 52), ('OOHS', 53)):
        inst = p.instrument(name)
        for z in sf2_preset(sf2, 0, program):
            a, ratio = resample(z['audio'], z['rate'])
            loop = (int(z['loop'][0] * ratio), int(z['loop'][1] * ratio)) if z['loop'] else find_loop(a)
            loop = (max(0, loop[0]), min(len(a) - 4, loop[1]))
            p.zone(inst, a, lokey=z['lokey'], hikey=z['hikey'], keycenter=z['root'], lovel=z['lovel'], hivel=z['hivel'],
                   tune=float(z['tune']), loop=loop if loop[1] > loop[0] + 64 else (0, 0))
    p.write(os.path.join(out, 'choir.arsn'))

# ------------------------------------------------------------------------------------------------ VSCO 2 CE
def vsco_note(name):
    """VSCO names a note an octave above MIDI's convention (its A2 violin is A3): 'A#1' -> MIDI."""
    return note_number(name) + 12

def vsco_samples(folder, prefer_layer=None):
    """{midi: [(layer, rr, path)]} of a VSCO articulation folder."""
    notes = {}
    for f in sorted(glob.glob(os.path.join(folder, '*.wav'))):
        m = re.search(r'_([A-G]#?\d)_v(\d)(?:_(?:rr)?(\d))?', os.path.basename(f))
        if not m:
            continue
        notes.setdefault(vsco_note(m.group(1)), []).append((int(m.group(2)), int(m.group(3) or 1), f))
    return notes

def sustained_zones(p, inst, folder, lo, hi, lovel_split=True, gain=1.0):
    """Zones for every note of a sustained articulation between lo and hi (MIDI), each spanning to the next sampled
    note, looped; the softest and loudest layers split the velocity (lovel_split), else the loudest alone."""
    notes = {k: v for k, v in vsco_samples(folder).items() if lo - 6 <= k <= hi + 6}
    keys = sorted(notes)
    for i, k in enumerate(keys):
        k0 = lo if i == 0 else (keys[i - 1] + k) // 2 + 1
        k1 = hi if i == len(keys) - 1 else (k + keys[i + 1]) // 2
        layers = sorted(set(l for l, _, _ in notes[k]))
        picks = [(layers[0], 0, 80), (layers[-1], 81, 127)] if lovel_split and len(layers) > 1 else [(layers[-1], 0, 127)]
        for layer, v0, v1 in picks:
            for l, rr, f in notes[k]:
                if l != layer or rr != 1:
                    continue
                a = read_audio(f, 2)
                a = trim(a, floor_db=-60, max_seconds=12, fade_ms=200)
                loop = find_loop(a)
                p.zone(inst, a, lokey=max(0, k0), hikey=min(127, k1), keycenter=k, lovel=v0, hivel=v1, gain=gain, loop=loop)

def build_strings(raw, out):
    """VSCO 2 CE (CC0) string sections: 0 SUSTAIN (cellos, violas, violins by range, vibrato), 1 TREMOLO."""
    v = glob.glob(os.path.join(raw, 'vsco', '*', 'Strings'))[0]
    p = Pack('STRINGS', 2)
    sus = p.instrument('SUSTAIN')
    sustained_zones(p, sus, os.path.join(v, 'Cello Section', 'susvib'), 24, 52)
    sustained_zones(p, sus, os.path.join(v, 'Viola Section', 'susvib'), 53, 62)
    sustained_zones(p, sus, os.path.join(v, 'Violin Section', 'susVib'), 63, 108)
    trem = p.instrument('TREMOLO')
    sustained_zones(p, trem, os.path.join(v, 'Cello Section', 'trem'), 24, 52)
    sustained_zones(p, trem, os.path.join(v, 'Viola Section', 'trem'), 53, 62)
    sustained_zones(p, trem, os.path.join(v, 'Violin Section', 'Trem'), 63, 108)
    p.write(os.path.join(out, 'strings.arsn'))

def build_brass(raw, out):
    """VSCO 2 CE (CC0) low brass for a doom choir of horns: tuba, trombone, horn by range, sustained."""
    v = glob.glob(os.path.join(raw, 'vsco', '*', 'Brass'))[0]
    p = Pack('BRASS', 2)
    inst = p.instrument('BRASS')
    sustained_zones(p, inst, os.path.join(v, 'Tuba', 'sus'), 12, 40)
    sustained_zones(p, inst, os.path.join(v, 'Tenor Trombone', 'sus'), 41, 55)
    sustained_zones(p, inst, os.path.join(v, 'F Horn', 'sus'), 56, 96)
    p.write(os.path.join(out, 'brass.arsn'))

def detect_pitch(a):
    """The fundamental (MIDI, fractional) of a sustained note: the autocorrelation's first strong peak over 0.3 s."""
    x = a.mean(axis=1)
    s = x[int(0.4 * RATE):int(0.4 * RATE) + 16384]
    s = s - s.mean()
    f = np.fft.rfft(s, 32768)
    ac = np.fft.irfft(f * np.conj(f))[:4000]
    lo = int(RATE / 2000)
    ac[:lo] = 0
    peak = ac.max()
    i = next(i for i in range(lo, 3999) if ac[i] > 0.8 * peak and ac[i] >= ac[i - 1] and ac[i] >= ac[i + 1])
    y0, y1, y2 = ac[i - 1], ac[i], ac[i + 1]
    d = 0.5 * (y0 - y2) / (y0 - 2 * y1 + y2) if (y0 - 2 * y1 + y2) else 0
    hz = RATE / (i + d)
    return 69 + 12 * math.log2(hz / 440)

def build_organ(raw, out):
    """VSCO 2 CE (CC0) pipe organ, full (Loud): the pedal below the manual. The files number the keys (manual 01 .. 61,
    pedal 01 .. 31, every third sampled); each rank's octave is found from the pitches heard (the median offset)."""
    v = glob.glob(os.path.join(raw, 'vsco', '*', 'Keys', 'Organ', 'Loud'))[0]
    p = Pack('ORGAN', 2)
    inst = p.instrument('ORGAN')
    found = []
    for rank, nominal0, lo, hi in (('Pedal', 24, 0, 47), ('Man3Open', 36, 48, 127)):
        notes = []
        for f in sorted(glob.glob(os.path.join(v, 'Rode_%s_*.wav' % rank))):
            n = int(re.search(r'_(\d+)\.wav$', f).group(1))
            a = trim(read_audio(f, 2), floor_db=-60, max_seconds=12, fade_ms=200)
            notes.append((nominal0 + n - 1, detect_pitch(a), a))
        offs = sorted(round((d - k) / 12) * 12 for k, d, _ in notes)
        shift = offs[len(offs) // 2]
        for k, d, a in notes:
            key = k + shift
            if lo <= key <= hi or rank == 'Man3Open' and key >= lo:
                found.append((key, a))
        print('organ %s: shift %+d' % (rank, shift))
    found.sort(key=lambda t: t[0])
    for i, (k, a) in enumerate(found):
        k0 = 0 if i == 0 else (found[i - 1][0] + k) // 2 + 1
        k1 = 127 if i == len(found) - 1 else (k + found[i + 1][0]) // 2
        p.zone(inst, a, lokey=k0, hikey=k1, keycenter=k, loop=find_loop(a))
    print('organ notes:', [k for k, _ in found])
    p.write(os.path.join(out, 'organ.arsn'))

# ------------------------------------------------------------------------------------------------ DrumGizmo kits
def build_drumgizmo(raw, out, folder, kit_xml, pieces_by_name, packname, filename, gain=1.0):
    """A DrumGizmo kit (CC-BY 4.0): each hit's channels sorted by their names into CLOSE (the drum's own mics and
    the overheads) and ROOM (ambience, room, far); a close mic is placed where the overheads hear that hit.
    pieces_by_name: the kit's instruments kept, each to its ArsDrum piece (two kicks of a double pedal: one piece,
    more hits to choose from)."""
    kit = glob.glob(os.path.join(raw, folder, '**', kit_xml), recursive=True)[0]
    root = os.path.dirname(kit)
    tree = ET.parse(kit).getroot()
    def kind(ch):
        c = ch.lower()
        if re.search(r'trigger|click', c):
            return None
        if re.search(r'amb|room|far|hall|ambience', c):
            return 'room'
        if re.search(r'^oh|over', c):
            return 'oh'
        return 'close'
    def side(ch):
        c = ch.lower().replace('_', '').replace(' ', '')
        if re.search(r'(center|centre|mid|mono|c)$', c):
            return None
        return 0 if re.search(r'(left|l)$', c) else 1 if re.search(r'(right|r)$', c) else None
    p = Pack(packname, 4)
    hits, pieces = {}, set()
    for ins in tree.iter('instrument'):
        name, file = ins.get('name', ''), ins.get('file', '')
        piece = pieces_by_name.get(name)
        if piece is None or not file:
            print('  (left out: %s)' % name); continue
        ixml = os.path.join(root, file)
        idir = os.path.dirname(ixml)
        itree = ET.parse(ixml).getroot()
        for si, smp in enumerate(itree.iter('sample')):
            close, room, oh = [], [], [None, None]
            cache = {}
            for af in smp.iter('audiofile'):
                ch, f, fc = af.get('channel', ''), af.get('file', ''), int(af.get('filechannel', '1')) - 1
                path = os.path.join(idir, f)
                if path not in cache:
                    cache[path] = read_audio(path)
                a = cache[path][:, fc:fc + 1]
                k, s = kind(ch), side(ch)
                if k is None:
                    continue
                if k == 'close':
                    close.append(a)
                elif s is None:
                    (room if k == 'room' else close).append(pan_mono(a, 0.5))
                else:
                    st = np.zeros((len(a), 2), dtype=np.float32); st[:, s] = a[:, 0] * math.sqrt(2)
                    if k == 'oh':
                        oh[s] = a
                    (room if k == 'room' else close).append(st)
            # The close mics placed where the overheads hear the hit (the louder side, by how much).
            pan = 0.5
            if oh[0] is not None and oh[1] is not None:
                el, er = float(np.sum(oh[0][:4096] ** 2)), float(np.sum(oh[1][:4096] ** 2))
                if el + er > 0:
                    pan = 0.5 + 0.8 * (math.atan2(math.sqrt(er), math.sqrt(el)) / (math.pi / 2) - 0.5)
            mics = {'close': [pan_mono(a, pan) if a.shape[1] == 1 else a for a in close], 'room': room}
            hits[(piece, (name, si))] = mics
            pieces.add(piece)
    drum_hits(p, pieces, hits, gain)
    p.write(os.path.join(out, filename))

def build_crocell(raw, out):
    build_drumgizmo(raw, out, 'crocell', 'CrocellKit_full.xml', {
        'KDrumL': KICK, 'KDrumR': KICK, 'Snare': SNARE, 'SnareRim': RIM, 'HihatClosed': HAT_CLOSED, 'HihatOpen': HAT_OPEN,
        'HihatPedal': HAT_PEDAL, 'RideR': RIDE, 'RideRBell': BELL, 'CrashL': CRASH, 'CrashR': CRASH2, 'ChinaR': CHINA,
        'SplashL': SPLASH, 'Tom1': TOM1, 'Tom2': TOM2, 'FTom1': TOM3, 'FTom2': TOM4}, 'CROCELL', 'crocell.arsn', gain=1.66)   # (level matched to NAKED)

def build_muldjord(raw, out):
    build_drumgizmo(raw, out, 'muldjord', 'MuldjordKit3.xml', {
        'KdrumL': KICK, 'KdrumR': KICK, 'Snare': SNARE, 'HihatClosed': HAT_CLOSED, 'HihatOpen': HAT_OPEN,
        'RideR': RIDE, 'RideRBell': BELL, 'CrashL': CRASH, 'CrashR': CRASH2, 'China': CHINA,
        'Tom1': TOM1, 'Tom2': TOM2, 'Tom3': TOM3, 'Tom4': TOM4}, 'MULDJORD', 'muldjord.arsn', gain=1.26)   # (level matched to NAKED)

BUILDERS = {'guitar': build_guitar, 'bass': build_bass, 'naked': build_naked, 'choir': build_choir, 'strings': build_strings, 'brass': build_brass, 'organ': build_organ, 'crocell': build_crocell, 'muldjord': build_muldjord}

def main():
    if len(sys.argv) < 3:
        print(__doc__); sys.exit(1)
    raw, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    names = sys.argv[3:] or list(BUILDERS)
    for n in names:
        BUILDERS[n](raw, out)

if __name__ == '__main__':
    main()
