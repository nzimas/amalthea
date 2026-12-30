#!/usr/bin/env python3
"""SEANCE's further instruments, a pack each: assets/seance/packs/<NAME>.snd, which go on the SD card in AMALTHEA/SEANCE.
Usage: pack_notes.py <pack> <folder of its recordings>       packs: see PACKS below

The file: a line "SEANCE2 <sounds>", a line a sound "<set>|<name>|<bytes>|<seconds>|<key>|<layer>|<dB>", an empty line, then the sounds one
after another, each Opus in WebM. key: the MIDI note it is (0: no pitch). layer: 0 the softest. dB: what it was
raised by, so that a soft note can be soft again. Where a source names its octaves its own way or is out of tune, each sound is measured
and brought to its note; the pianos stay as they were tuned. A sound begins at its attack and its tail is faded where it is cut."""
import array, math, os, re, subprocess, sys, tempfile
from concurrent.futures import ProcessPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
NOTE = {'C': 0, 'C#': 1, 'D': 2, 'D#': 3, 'E': 4, 'F': 5, 'F#': 6, 'G': 7, 'G#': 8, 'A': 9, 'A#': 10, 'B': 11}
def bitklavier(folder):   # A0v7.wav: the note, then which of sixteen layers; C4 is middle C
    out = []
    for f in os.listdir(folder):
        m = re.fullmatch(r'([A-G]#?)(\d)v(\d+)\.wav', f)
        if m: out.append((int(m[2]) * 12 + 12 + NOTE[m[1]], 0 if int(m[3]) < 11 else 1, f, m[1].replace('#', ' sharp ') + ' '[:'#' not in m[1]] + m[2] + (' soft' if int(m[3]) < 11 else ' loud')))
    return sorted(out)
def steinway(folder):   # the same names, a full set of sixteen layers; three are taken
    out = []
    for f in os.listdir(folder):
        m = re.fullmatch(r'([A-G]#?)(\d)v(4|9|13)\.wav', f)
        if m: l = {'4': 0, '9': 1, '13': 2}[m[3]]; out.append((int(m[2]) * 12 + 12 + NOTE[m[1]], l, f, m[1].replace('#', ' sharp ') + ' '[:'#' not in m[1]] + m[2] + (' soft', '', ' loud')[l]))
    return sorted(out)
def notes(*of):   # of: (folder, which files, octaves between its names and middle C as C4, how it is played, {what the name says: layer; '': any}); octaves None: no note, a noise
    def read(folder):
        out = []
        for where, which, up, how, layers in of:
            n = 0
            for f in sorted(os.listdir(f'{folder}/{where}')):
                if not f.endswith(('.wav', '.aif', '.aiff')) or not re.search(which, f): continue
                m = re.search(r'(?:^|[_.])([A-Ga-g](?:#|b|s)?)(\d)(?=[_.])', f); layer = next((l for t, l in layers.items() if not t or re.search(rf'_{t}(?=[_.\d]|rr)', f)), None)
                if layer is None or up is not None and not m: continue
                if up is None: n += 1; out.append((0, layer, f'{where}/{f}', f'{how} {n}')); continue
                step = NOTE[m[1][0].upper()] + (m[1][1:] in ('#', 's')) - (m[1][1:] == 'b'); key = int(m[2]) * 12 + 12 + step + round(12 * up); note = [k for k, v in NOTE.items() if v == key % 12][0].replace('#', ' sharp ')
                out.append((key, layer, f'{where}/{f}', f"{how} {note}{key // 12 - 1}{('', ' soft', ' loud')[0 if len(set(layers.values())) < 2 else 1 + (layer > 0)]}"))
        return sorted(out, key=lambda k: (k[2].rsplit('/', 1)[0], k[0], k[1], k[2]))
    return read
def lyre(read):   # its highest string is said to be a B and sounds an A
    return lambda folder: [(k - 2, l, f, n.replace('B5', 'A5')) if k == 83 else (k, l, f, n) for k, l, f, n in read(folder)]
def bowing(folder):   # mdw's cellists: one long recording each, exercises told by a table, in each the strings A, D, G, C in turn, some six seconds a string; or the body of the instrument
    import csv, glob
    num = lambda v: float(v.replace(',', '.')); rows = {r[2]: r for r in csv.reader(open(f'{folder}/BeginningsDurationsR3.csv', encoding='utf-8-sig'), delimiter=';') if r[0] == '3'}; out = []
    def add(player, task, how, whole=False):
        r = rows[task]; at = num(r[1 + 2 * player]); f = os.path.relpath(glob.glob(f'{folder}/p{player}/**/*.wav', recursive=True)[0], folder)
        if whole: out.append((0, 0, f'{f}@{at + 1:.2f}+{min(10, num(r[2 + 2 * player]) - 3):.2f}', how)); return
        late = {'ordinario sul pont': .45, 'col legno wood piano': 1.05}.get(task, 0)   # (he goes to the next string that much later: heard is the one before)
        for key, note, a, b in ((57, 'A 3', .6, 6.1), (50, 'D 3', 7.3 + late, 12.1), (43, 'G 2', 13.4 + late, 18.4), (36, 'C 2', 20 + late, 25.2)): out.append((key, 0, f'{f}@{at + a:.2f}+{b - a:.2f}', f'{how}, {note}'))
    for n, player in enumerate((1, 5)):
        for task, how in (('molto sul tasto', 'over the fingerboard'), ('ordinario sul pont', 'near the bridge'), ('extreme sul pont', 'at the bridge'), ('col legno ord forte', 'wood and hair'), ('col legno wood forte', 'wood')): add(player, task, how + (' again' if n else ''))
    add(5, 'col legno ord piano', 'wood and hair, soft'); add(5, 'col legno wood piano', 'wood, soft')
    for task, how in (('on bridge strings', 'on the bridge'), ('lower pegs overpressure', 'pressed hard'), ('tailpiece', 'tailpiece'), ('corpus below Cshape', 'body'), ('corpus below strings hor', 'body, across'), ('corpus below strings vert', 'body, along'), ('corpus bridge surface', 'side of the bridge'), ('col legno tailpiece', 'wood on the tailpiece'), ('col legno Cshape', 'wood on the body')): add(5, task, how, True)
    return out
def carillon(folder):   # 1-C0, 1a-C0, 2-D0, 3-D0 ..: every key in turn, the letters without their sharps
    out = []
    for f in os.listdir(folder):
        m = re.match(r'(\d+)(a?)-', f)
        if m and f.endswith('.wav'): i = 0 if m[1] == '1' and not m[2] else 1 if m[2] else int(m[1]); key = CARILLON + i; out.append((key, 0, f, f"bell {[k for k, v in NOTE.items() if v == key % 12][0].replace('#', ' sharp ')}{key // 12 - 1}"))
    return sorted(out)
def strip(job):   # a recording with note after note, a silence between: where each begins and how long it is, by its level alone
    f, rate = job; x = array.array('f', subprocess.run(['ffmpeg', '-v', 'error', '-nostdin', '-i', f, '-af', f'asetrate={rate},highpass=f=90' if rate else 'highpass=f=90', '-ac', '1', '-ar', '22050', '-f', 'f32le', '-'], capture_output=True, check=True).stdout); H = 1102; out = []; start = last = None
    e = [10 * math.log10(sum(v * v for v in x[i:i + H:3]) / (H / 3) + 1e-12) for i in range(0, len(x) - H, H)]; q = sorted(e); over = q[len(q) // 10] * .55 + q[len(q) * 9 // 10] * .45
    for i, v in enumerate(e + [-99] * 9):
        if v > over: start, last = i if start is None else start, i
        elif start is not None and i - last > 7:
            if last - start > 20:
                own = max(e[start:last + 1]) - 28   # (what is far below the note itself is the player's breath, and the room)
                while e[start] < own: start += 1
                while e[last] < own - 8: last -= 1
                out.append((max(0, start * H / 22050 - .06), (last - start + 4) * H / 22050))
            start = None
    return out
NAMED = {'BassClarinet.pp.Db2C2.aiff': [0, *range(38, 49)], 'BassClarinet.pp.Db3B3.aiff': [49, 50, 51, 52, 0, *range(53, 60)]}   # (up to C3, its first note nearly nothing; one note played twice)
def strips(*of):   # of: (folder, which files, rate they were recorded at if they say another, how it is played, layer); the name says from which note to which, every semitone
    def read(folder):
        out = []
        for where, which, rate, how, layer in of:
            files = [f for f in sorted(os.listdir(f'{folder}/{where}')) if re.search(which, f) and not f.endswith('.part')]
            with ProcessPoolExecutor(6) as pool: cuts = list(pool.map(strip, [(f'{folder}/{where}/{f}', rate) for f in files]))
            for f, c in zip(files, cuts):
                m = re.search(r'\.([A-G]b?)(\d)([A-G]b?)(\d)\.', f); a, b = (12 * int(o) + 12 + NOTE[n[0]] - (len(n) > 1) for n, o in ((m[1], m[2]), (m[3], m[4])))
                keys = NAMED.get(f, list(range(a, b + 1)))
                if len(c) != len(keys): sys.exit(f'{f}: {len(c)} notes, not {len(keys)}')
                string = re.search(r'\.sul([A-G])\.', f); out += [(k, layer, f'{where}/{f}@{at:.2f}+{long:.2f}={rate or 0}', f"{how}{' ' + string[1] + ' string,' if string else ''} {[n for n, v in NOTE.items() if v == k % 12][0].replace('#', ' sharp ')}{k // 12 - 1}") for k, (at, long) in zip(keys, c) if k]
        return sorted(out, key=lambda k: (k[2].rsplit('/', 1)[0], k[0], k[2]))
    return read
def voices(folder):   # f1_long_straight_a.wav: the singer (f, m: high, low voices), how, the vowel; the pitch is not said: women are near middle C, men near the C below, and each is measured
    out = []; how = {'straight': 'held', 'pp': 'very soft', 'inhaled': 'breathing in', 'vocal_fry': 'creaking'}
    for f in sorted(os.listdir(folder)):
        m = re.fullmatch(r'([fm])(\d+)_(long|arpeggios)_(straight|pp|inhaled|vocal_fry)_([aeiou])\.wav', f)
        if m: out.append(((60 if m[1] == 'f' or m[2] == '9' else 48) if m[4] in ('straight', 'pp') else 0, 1 if m[4] == 'straight' else 0, f, f"{'high' if m[1] == 'f' else 'low'} voice {m[2]}, {how[m[4]]}, {m[5]}"))
    return sorted(out, key=lambda k: k[3].split(', ')[1:] + [k[2]])
def sung(path, near):   # the note it is, half an octave about `near`, and its cents beside it; 0: none it holds
    x = array.array('f', subprocess.run(['ffmpeg', '-v', 'error', '-nostdin', '-ss', '1.5', '-t', '0.6', '-i', path, '-ac', '1', '-ar', '22050', '-f', 'f32le', '-'], capture_output=True, check=True).stdout)
    if len(x) < 9000: return 0, 0
    q, c = max((repeats(x, 22050, 440 * 2 ** ((near - 69 + c / 100) / 12)), c) for c in range(-700, 701, 10)); q, c = max((repeats(x, 22050, 440 * 2 ** ((near - 69 + (c + k) / 100) / 12)), c + k) for k in range(-8, 9, 2))
    up = max(repeats(x, 22050, 440 * 2 ** ((near + 12 - 69 + (c + k) / 100) / 12)) for k in range(-8, 9, 2))   # (as well an octave higher: that is what is sung)
    return (near + round(c / 100) + 12 * (up > q - .02), c - 100 * round(c / 100)) if q > .7 and abs(c) < 690 else (0, 0)
def first(path, key):   # how long its first note lasts, in seconds: a singer goes on to other notes, an octave higher and more, in one recording. It ends where it is silent, no longer repeats at its note, or repeats as well an octave higher
    x = array.array('f', subprocess.run(['ffmpeg', '-v', 'error', '-nostdin', '-i', path, '-ac', '1', '-ar', '11025', '-f', 'f32le', '-'], capture_output=True, check=True).stdout); hop = 550
    power = lambda i: math.sqrt(sum(v * v for v in x[i:i + 1100]) / 1100); as_ = lambda i, k: max(repeats(x[i:i + 1700], 11025, 440 * 2 ** ((k - 69 + c / 100) / 12)) for c in (-80, -40, 0, 40, 80)); loud = power(int(1.5 * 11025)); own = as_(int(1.5 * 11025), key + 12); off = 0
    for i in range(int(1.6 * 11025), len(x) - 1800, hop):
        off = off + 1 if power(i) < loud * .1 or as_(i, key) < .55 or as_(i, key + 12) > max(.93, own + .03) else 0
        if off == 2: return (i - hop) / 11025 - .12
    return len(x) / 11025
def prepared(folder):   # Ab3.wav, Ab3_sus.wav: the key that was struck, without and with the pedal
    out = []
    for f in os.listdir(folder):
        m = re.fullmatch(r'([A-G])([#b]?)(\d)(_sus)?\.(wav|aif)', f)
        if m: key = int(m[3]) * 12 + 12 + NOTE[m[1]] + (m[2] == '#') - (m[2] == 'b'); out.append((key, 0, f, f"key {[k for k, v in NOTE.items() if v == key % 12][0].replace('#', ' sharp ')}{key // 12 - 1}{' pedal' if m[4] else ''}"))
    return sorted(out)
CARILLON = 61   # (its lowest key sounds near this)
PF, V12, V13 = {'p': 0, 'f': 1}, {'v1': 0, 'v2': 1}, {'v1': 0, 'v3': 1}
ANY, H, Z, E, I = {'': 0}, 'Chordophones/Composite Chordophones/', 'Chordophones/Zithers/', 'Aerophones/Edge-blown Aerophones/', 'Idiophones/Struck Idiophones/'
B = 'Harpsichord_Single_Manual_Thomas-Barton-1709/'   # (at 415 Hz: each sound is told by what it sounds today, a semitone below its key)
# name: how its files are read, how many are expected, seconds kept of each, kbit/s, whether each is brought to its note ('bell': by its partials)
PACKS = {
 'BITKLAVIER': (bitklavier, 58, 14, 128, False),
 'STEINWAY': (steinway, 90, 16, 128, False),
 'VIOLIN': (notes(('Strings/Solo Violin/Arco Vib', '.', 0, 'bowed', PF), ('Strings/Solo Violin/Trem', '.', 1, 'trembling', V12), ('Strings/Solo Violin/Pizz', 'RR1', 0, 'plucked', PF)), 0, 10, 96, True),
 'STRINGS': (notes(('Strings/Viola Section/susvib', '.', 1, 'violas', V12), ('Strings/Violin Section/susVib', '.', 1, 'violins', V12), ('Strings/Violin Section/Trem', '.', 1, 'violins trembling', V12)), 0, 10, 96, True),
 'OBOE': (notes(('Woodwinds/Oboe/Sus', '.', 1, 'held', V13), ('Woodwinds/Oboe/Vib', '.', 1, 'sung', V13)), 0, 10, 96, True),
 'HORN': (notes(('Brass/F Horn/sus', '_1.wav', 1, 'open', V13),), 0, 10, 96, True),
 'TRUMPET': (notes(('Brass/Trumpet/sus', 'rr1', 1, 'open', V13), ('Brass/Trumpet/harmonM-sus', 'rr1', 1, 'harmon mute', V13), ('Brass/Trumpet/straightM-sus', 'rr1', 1, 'straight mute', V13)), 0, 10, 96, True),
 'TROMBONE': (notes(('Brass/OldTrombone/Sustain', '_1.wav', 1, 'open', V13),), 0, 10, 96, True),
 'PREPARED PIANO': (prepared, 68, 16, 128, 'as it is'),
 # VCSL, a folder of each of its instruments
 'HARPSICHORDS': (notes((Z + 'Harpsichord, Flemish/Sustains/Low', '.', 1, 'eight foot', ANY), (Z + 'Harpsichord, Flemish/Sustains/High', '.', 1, 'four foot', ANY), (Z + 'Harpsichord, English/Sustains/Lute', '.', 1, 'buff', ANY)), 0, 10, 96, True),
 'BARTON 1709': (notes((B + 'BothStrings_long_articulation', '.', 11 / 12, 'both strings', ANY), (B + 'RightString_Long_articulation', '.', -1 / 12, 'one string', ANY), (B + 'BothStrings_short_articulation_take_01', '.', -1 / 12, 'short', ANY)), 0, 12, 112, True),
 'OLD ORGAN': (notes((E + "Renaissance Organ/8'", '.', 1, 'eight foot', ANY), (E + "Renaissance Organ/4'", '.', 2, 'four foot', ANY)), 0, 10, 96, True),
 'RECORDERS': (notes((E + 'Baroque Bass Recorder/Sustain', '.', 1, 'bass', ANY), (E + 'Baroque Tenor Recorder/Sustain', '.', 1, 'tenor', ANY), (E + 'Baroque Alto Recorder/Sustain', '.', 1, 'alto', ANY), (E + 'Baroque Soprano Recorder/Sustain', '.', 1, 'soprano', ANY)), 0, 10, 96, True),
 'SAXOPHONES': (notes(('Aerophones/Reed Aerophones/Tenor Saxophone/Non-Vibrato', 'rr1', 1, 'tenor', {'vl2': 0, 'vl3': 1}), ('Aerophones/Reed Aerophones/Saxello/Non-Vibrato', 'rr1', 1, 'saxello', {'vl1': 0, 'vl3': 1})), 0, 10, 96, True),
 'MALLETS': (notes((I + 'Marimba', '.', 1, 'marimba', {'soft': 0, 'loud': 1}), (I + 'Xylophone/Soft Mallets', '.', 1, 'xylophone', {'pp': 0, 'ff': 1}), (I + 'Balafon/Traditional Mallet', '.', None, 'balafon', {'vl1': 0, 'vl3': 1})), 0, 8, 96, True),
 'TUBULAR BELLS': (notes((I + 'Tubular Bells 2', '.', 0, 'bell', {'v2': 0, 'v4': 1}), (I + 'Hand Chimes', '.', 1, 'chime', ANY), (I + 'Glockenspiel', '.', 1, 'glockenspiel', {'medium': 0, 'loud': 1})), 0, 12, 96, True),
 'PSALTERY': (notes((Z + 'Psaltery, Bowed and Plucked/LongBow', '.', 1, 'bowed', ANY), (Z + 'Psaltery, Bowed and Plucked/Pluck', '.', 1, 'plucked', ANY), (Z + 'Dan Tranh/Normal', '.', 1, 'dan tranh', {'mf': 0, 'ff': 1})), 0, 10, 96, True),
 'WINE GLASSES': (notes(('Idiophones/Friction Idiophones/Wine Glasses/Sustains/Slow', '.', 1, 'slow', ANY), ('Idiophones/Friction Idiophones/Wine Glasses/Sustains/Fast', '.', 1, 'fast', ANY)), 0, 14, 96, True),
 'PLUCKED KEYS': (notes((Z + 'Harpsichord, French/Sustains', '.', 1, 'French', ANY), (Z + 'Harpsichord, Italian/Sustains/stop1', '.', 1, 'Italian', ANY)), 0, 10, 96, True),
 'HARPS': (notes((H + 'Concert Harp', '.', 0, 'concert', {'mf': 0, 'p': 0, 'f': 1}), (H + 'Folk Harp', '.', 1, 'folk', {'v2': 0, 'v3': 1})), 0, 10, 96, True),
 'VIBRAPHONE': (notes((I + 'Vibraphone/Bowed', '.', 1, 'bowed', ANY), (I + 'Vibraphone/Soft Mallets', '.', 1, 'soft mallet', ANY), (I + 'Vibraphone/Hard Mallets', '.', 1, 'hard mallet', ANY)), 0, 14, 96, True),
 'TRIANGLES': (notes((I + 'Triangles', '^Triangle.*_(Hit|HitFM|HitM|Roll)_.*rr1|Roll_rr1', None, 'triangle', {'v1': 0, 'v2': 1, 'Roll': 0}), (I + 'Hand Bells, Nepalese', '.', None, 'hand bell', ANY)), 0, 12, 96, False),
 # sfzinstruments' repositories, side by side
 'CELLO': (notes(('karoryfer-bigcat.cello/Samples/sus', '_d', 1, 'bowed', {'p': 0, 'f': 1}),), 0, 10, 96, True),
 'CELLO BOWING': (bowing, 57, 11, 96, True),
 'CARILLON': (carillon, 51, 12, 96, 'bell'),
 'LYRE': (lyre(notes(*((f'cithara-barbarica/Samples/{d}', 'rr[13]', up, how, ANY) for d, how, up in (('finger', 'finger', 0), ('nail', 'nail', 0), ('sul_tasto', 'near the tuners', 0), ('muted_nail', 'muted', None))))), 0, 10, 96, True),
 'BARITONE': (notes(('karoryfer.bear-sax/Samples', '^subtone.*rr1', 1, 'under the breath', ANY), ('karoryfer.bear-sax/Samples', '^growl', None, 'growl', ANY), ('karoryfer.bear-sax/Samples', '_open_rr1', None, 'key', ANY), ('karoryfer.bear-sax/Samples', '^noise_breath', None, 'breath', ANY)), 0, 10, 96, True),
 'CHOIR': (notes(*((f'epic-choir/wav/samples/{v}', f'_{w}_', 0, f'{who} {w}', {'p': 0, 'f': 1} if w == 'ah' else {'p': 0}) for v, who in (('S', 'sopranos'), ('A', 'altos'), ('T', 'tenors'), ('B', 'basses')) for w in ('ah', 'oo', 'oh'))), 0, 8, 96, False),
 'VOICES': (voices, 240, 9, 96, 'sung'),
 # the University of Iowa's strips
 'VIOLA': (strips(('iowa/viola', r'\.arco\..*\.pp\.', 96000, 'very soft,', 0)), 100, 8, 96, True),
 'LOW FLUTES': (strips(('iowa/alto-flute', '[.]pp[.]', 0, 'alto, very soft,', 0), ('iowa/alto-flute', '[.]mf[.]', 0, 'alto,', 1), ('iowa/bass-flute', '[.]pp[.]', 0, 'bass, very soft,', 0), ('iowa/bass-flute', '[.]mf[.]', 0, 'bass,', 1)), 126, 8, 96, True),
 'BASS CLARINET': (strips(('iowa/bass-clarinet', '[.]pp[.]', 0, 'very soft,', 0), ('iowa/bass-clarinet', '[.]mf[.]', 0, 'open,', 1)), 91, 8, 96, True),
 'BOWED METAL': (notes(('iowa/vibraphone', '[.]bow[.]', 0, 'vibraphone', ANY), ('iowa/crotales', '.', 0, 'crotale', ANY)), 0, 14, 96, 'bell'),
 'BOW NOISES': (notes(('dsmolken.double-bass/arco/noises', '.', None, 'bow', ANY),), 0, 10, 96, False),
}
def bell(path, key):   # a bell is no string: its hum, prime and nominal, an octave apart, each looked for near the note, the louder counting for more
    raw = subprocess.run(['ffmpeg', '-v', 'error', '-nostdin', '-ss', '0.1', '-t', '1.2', '-i', path, '-ac', '1', '-ar', '22050', '-f', 'f32le', '-'], capture_output=True, check=True).stdout; x = array.array('f', raw); n = len(x)
    x = [v * (.5 - .5 * math.cos(2 * math.pi * k / n)) for k, v in enumerate(x)]
    def level(hz):
        w = 2 * math.cos(2 * math.pi * hz / 22050); a = b = 0.
        for v in x: a, b = v + w * a - b, a
        return math.sqrt(max(0, a * a + b * b - w * a * b))
    tops = [max((level(440 * 2 ** ((key + 12 * o - 69) / 12 + c / 1200)), c) for c in range(-70, 71, 5)) for o in (-1, 0, 1) if key + 12 * o < 124]; all_ = sum(t[0] for t in tops)
    return 0, round(sum(t[0] * t[1] for t in tops) / all_), 1.
# octaves: which file of each folder is said to be what, and what it is (pack_notes.py octaves <pack> <folder>)
def octaves(name, folder):
    seen = {}
    for k, _, f, _ in PACKS[name][0](folder):
        if k and 40 < k < 90 and '@' not in f: seen.setdefault(os.path.dirname(f), []).append((os.path.join(folder, f), k))
    for w, l in seen.items(): r = [cents(*l[i * len(l) // 5]) for i in range(5)]; print(f'{w}: {len(l)}', *(f'{o:+d}/{c:+d}/{q:.2f}' for o, c, q in r))
# how well x repeats itself after a period of hz (1: exactly)
def repeats(x, rate, hz):
    lag = rate / hz; i = int(lag); f = lag - i; n = min(len(x) - i - 1, 5000); a = b = c = 0.
    for k in range(0, n):
        u = x[k]; v = x[k + i] * (1 - f) + x[k + i + 1] * f; a += u * v; b += u * u; c += v * v
    return a / math.sqrt(b * c + 1e-12)
def cents(path, key, near=False):   # what it is, against the note it is said to be: (whole octaves, cents, how sure)
    raw = subprocess.run(['ffmpeg', '-v', 'error', '-nostdin', '-i', path, '-ss', '0.6', '-t', '0.6', '-ac', '1', '-ar', '22050', '-f', 'f32le', '-'], capture_output=True, check=True).stdout
    if len(raw) < 20000: raw = subprocess.run(['ffmpeg', '-v', 'error', '-nostdin', '-i', path, '-ss', '0.05', '-t', '0.6', '-ac', '1', '-ar', '22050', '-f', 'f32le', '-'], capture_output=True, check=True).stdout
    x = array.array('f', raw); found = []
    for o in (2, 1, 0, -1):
        hz = 440 * 2 ** ((key - 69) / 12 + o)
        if hz > 4000 or hz < 25: continue
        rough = max((repeats(x, 22050, hz * 2 ** (c / 1200)), c) for c in range(-70, 71, 10)); best = max((repeats(x, 22050, hz * 2 ** ((rough[1] + c) / 1200)), rough[1] + c) for c in range(-8, 9, 2)); found.append((o, best[1], best[0]))
    top = max(f[2] for f in found)
    if near and any(f[0] == 0 and f[2] > top - .1 for f in found): return next(f for f in found if f[0] == 0)   # (its name is believed)
    return next(f for f in found if f[2] > top - .06)   # the highest that explains it as well
def run(*a): return subprocess.run(['ffmpeg', '-hide_banner', '-nostdin', *a], capture_output=True, text=True, check=True).stderr
def seconds(p): return float(subprocess.run(['ffprobe', '-v', 'error', '-show_entries', 'format=duration', '-of', 'csv=p=0', p], capture_output=True, text=True, check=True).stdout)
def peak(p): return float(re.search(r'max_volume: (-?[\d.]+) dB', run('-i', p, '-af', 'volumedetect', '-f', 'null', '-'))[1])
def one(job):
    folder, (key, layer, file, name), most, rate, tune = job; path, _, cut = os.path.join(folder, file).partition('@'); by = 1; note = ''
    with tempfile.TemporaryDirectory() as t:
        if cut:   # a part of a long recording, its first microphone
            cut, _, was = cut.partition('='); a, b = cut.split('+'); true = float(was or 0) / 44100 or 1   # (=96000: recorded at that rate, says 44100)
            run('-v', 'error', '-ss', str(float(a) * true), '-t', str(float(b) * true), '-i', path, '-af', (f'asetrate={was},' if true != 1 else '') + ('' if was else 'pan=mono|c0=c0,') + f'afade=t=in:d=0.03,afade=t=out:st={float(b) - .25}:d=0.25', '-c:a', 'pcm_f32le', f'{t}/cut.wav'); path = f'{t}/cut.wav'
        if tune == 'sung':
            if key: key, c = sung(path, key); note = f'{file}: {key}, {c:+d} cents'; by = 2 ** (-c / 1200)
            if key: ends = first(path, key); note += f', first note {ends:.2f} s'; run('-v', 'error', '-y', '-i', path, '-af', f'atrim=0:{ends:.3f}', '-c:a', 'pcm_f32le', f'{t}/note.wav'); path = f'{t}/note.wav'
        elif tune and key:
            o, c, sure = bell(path, key) if tune == 'bell' else cents(path, key, True); note = f'{file}: {o:+d} octaves, {c:+d} cents, {sure:.2f}'; by = 2 ** (-c / 1200) if sure > .8 and abs(c) < (71 if tune == 'bell' else 60) else 1
        if tune == 'as it is':   # left as it is; a note only where it clearly is one
            by = 1; key = key + 12 * o if sure > .85 and abs(c) < 30 else 0
        up = -1.5 - peak(path); clean = f'{t}/a.wav'
        run('-v', 'error', '-y', '-i', path, '-af', f'aresample=48000,asetrate={round(48000 * by)},aresample=48000,volume={up}dB,silenceremove=start_periods=1:start_threshold=-50dB:start_silence=0.004,atrim=0:{most}', '-ar', '48000', '-ac', '2', '-c:a', 'pcm_f32le', clean)
        long = seconds(clean)
        if long < .1: sys.exit(f'{file}: {long:.2f} s left')
        fade = min(3, long * .3)
        run('-v', 'error', '-y', '-i', clean, '-af', f'afade=t=out:st={long - fade}:d={fade}', '-c:a', 'libopus', '-b:a', f'{rate}k', '-map_metadata', '-1', '-fflags', '+bitexact', '-f', 'webm', f'{t}/a.webm')
        return key, layer, name, open(f'{t}/a.webm', 'rb').read(), long, up, note
def main():
    if len(sys.argv) == 4 and sys.argv[1] == 'octaves': return octaves(*sys.argv[2:])
    if len(sys.argv) != 3 or sys.argv[1] not in PACKS: sys.exit(__doc__)
    name, folder = sys.argv[1:]; read, many, most, rate, tune = PACKS[name]; files = read(folder)
    if not files or many and len(files) != many: sys.exit(f'{len(files)} recordings, not {many}')
    with ProcessPoolExecutor(6) as pool: done = list(pool.map(one, [(folder, f, most, rate, tune) for f in files]))
    for d in done:
        if d[6]: print('  ' + d[6])
    for d in done:
        if d[5] > 55: print(f'  {d[2]}: raised by {d[5]:.0f} dB, there is only the room in it: left out')
    done = [d for d in done if d[5] <= 55]
    where = f'{ROOT}/assets/seance/packs'; os.makedirs(where, exist_ok=True); out = f'{where}/{name}.snd'
    with open(out, 'wb') as o:
        o.write(f'SEANCE2 {len(done)}\n'.encode()); [o.write(f'{name}|{n}|{len(b)}|{t:.2f}|{k}|{l}|{up:.1f}\n'.encode()) for k, l, n, b, t, up, _ in done]; o.write(b'\n'); [o.write(d[3]) for d in done]
    print(name, len(done), 'sounds,', round(sum(d[4] for d in done)), 's,', os.path.getsize(out), 'bytes')
if __name__ == '__main__': main()
