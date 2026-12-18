#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""UNIVERSE's seeds: the shape of modular patches found on Patchstorage, told in UNIVERSE's own modules.

  universe_seeds.py FOLDER > src/universe_seeds.inc      FOLDER/patches/<id>.bin, FOLDER/meta/<id>.json

Only a patch's graph is read (which kind of module goes into which): mixers, VCAs left open, labels and the like are
passed through, what never comes to the outputs is left out, and the largest are cut to what stands nearest the output.
Run with python3 -I: the files are other people's."""
import collections, hashlib, io, json, os, re, subprocess, sys, tarfile

ROOT = sys.argv[1]
NAMES = """A ROOM BEHIND THE ROOM;ASHES IN THE CIRCUIT;BELOW THE LAST STAIR;THE LONG EXPOSURE;SALT AND VOLTAGE;LANTERNS UNDERWATER;A MAP OF NO PLACE;THE SILENT DYNAMO;FERRIC DREAMS;SMALL HOURS OF THE MACHINE;PALE OBSERVATORY;THE ARCHIVE BREATHES;WINTER TRANSMITTER;NINE CLOSED DOORS;THE COPPER FOREST;MOTH AND FILAMENT;LETTERS FROM THE BASEMENT;TIDE TABLES;A CHOIR OF RELAYS;THE GEOMETRY OF FOG;BLACK SUGAR;DESCENT BY ROPE;THE GLASS ORCHARD;SEVENTH SUBLEVEL;ECHOES OF A WEDDING;THE UNLIT CORRIDOR;PERIODIC GHOSTS;CARTOGRAPHERS OF DUST;THE SLOW ELEVATOR;ANIMAL MAGNETISM;HYDROGEN LULLABY;THE PATIENT ENGINE;A FIELD OF ANTENNAS;BROKEN BAROMETER;THE INNER SHORE;CINDER PATH;WHAT THE WALLS RECORD;LOW SUN OVER SLAG;THE FORGOTTEN FREQUENCY;PAPER PLANETS;NOCTURNE FOR TRANSFORMERS;THE LIMESTONE EAR;RUSTED CAROUSEL;SIGNALS FROM THE SILO;THE THIRD ATMOSPHERE;A CLOCK WITHOUT HANDS;VELVET INTERFERENCE;THE SUNKEN LIBRARY;MERCURY POOL;THE GLACIER SPEAKS;OBSOLETE ORACLE;THE WEIGHT OF AIR;SPORES IN THE TAPE;EVENING AT THE REFINERY;THE CRACKED BELL;PHASES OF A DEAD MOON;THE ELECTRIC MONASTERY;UNMARKED REEL;A BRIDGE IN THE RAIN;SUBTLE MACHINERY;THE BLIND LIGHTHOUSE;CHLOROPHYLL AND CURRENT;THE TUNNEL DREAMS OF TRAINS;NARROW BAND OF LIGHT;HOLLOW EARTH SOCIETY;THE WOODEN ORBIT;RESIDUE;THE VANISHING CHORD;FROST ON THE RECEIVER;A DISTANT QUARRY;THE SLEEPWALKERS;IONOSPHERE;THE PENCIL AND THE ABYSS;DRIFTING STATION;THE LAST LABORATORY;SHADOW CABINET;THE AMBER CHAMBER;SCORE FOR WET STONES;THE CAUSEWAY;PARALLEL NIGHTS;THE IRON LUNG SINGS;A SMALL ECLIPSE;TRACES OF VISITORS;THE UNDERGROUND RIVER;LEAD AND FEATHERS;THE EMPTY CINEMA;FOURTEEN THOUSAND YEARS;THE BENT HORIZON;SOFT COLLAPSE;CALLING THE DEEP;THE WAX CYLINDER;AFTER THE METEOR;NIGHT SHIFT AT THE SUBSTATION;THE BURIED CARILLON;TRANSLUCENT ANIMALS;THE WIND HAS A MOTOR;CRYSTAL SET;THE ANATOMY OF SMOKE;SIX DEGREES BELOW;THE QUIET REACTION;A LETTER TO PYTHAGORAS;THE MARSH AT FOUR;ORBITING THE KITCHEN;THE STAIRCASE FOLDS;ZINC SKY;THE NIGHT GARDENERS;TREMOR STUDY;THE PHANTOM ORGANIST;MILK AND THUNDER;THE SUBMERGED PIANO;GREY MATTER;THE LIGHT TAKES ITS TIME;PERPETUAL BASEMENT;VOLCANIC GLASS;THE HERMIT'S RADIO;THREADS OF CARBON;THE BREATHING WALL;ARCTIC SWITCHBOARD;THE COLLECTOR OF HUMS;MINERAL SLEEP;THE LAST FERRY;CATHODE GARDEN;THE SPIRAL ARCHIVE;UNFINISHED WEATHER;THE ORE SORTERS;SECOND SUNSET;THE MAGNETIC SAINT;SHELTER;THE INVERTED TOWER;PORCELAIN STORM;THE COLD FURNACE;A HUNDRED SMALL ENGINES;THE DUST READS ALOUD;GRAVITY WELL;THE ABANDONED PLANETARIUM;LOW TIDE AT MIDNIGHT;THE KNOT;SEISMOGRAPH;THE OTHER SIDE OF THE TAPE;SLEEP OF METALS;THE WHISPER GALLERY;FIELD OF NEEDLES;THE ANCIENT MODEM;SMOKE SIGNALS FROM ORION;THE PIT ORCHESTRA LEAVES;FOSSIL LIGHT;THE SIXTH WALL;THE MOSS CATHEDRAL;OXIDE;THE DROWNED BELLS;UNSTABLE ISOTOPE;THE MIRROR IS HUMMING;POLAR NIGHT;THE WATCHMAKER'S FEVER;THE ROOTS LISTEN;GHOST CURRENT;THE SEA OF STATIC;PARTIAL ECLIPSE;THE ENGINE ROOM PRAYS;BONES OF THE CITY;THE ELEVENTH PLANET;AUTOMATIC WRITING;THE FELT HAMMER;CLOUD CHAMBER;THE HOUR OF THE OWL;MONOCHROME;THE STONE RADIO;LIQUID CLOCK;THE GREAT UNWINDING;THE SOLITARY ANTENNA;BLUE FLAME;THE HOUSE SETTLES""".split(';')

KNOWN = {  # plugin model (lower case, joined) -> our kind; the rest goes by the words in its name
 'fundamental vco':'VCO','fundamental vco2':'VCO','fundamental wtvco':'WAVETABLE','fundamental wtlfo':'LFO','fundamental vcf':'LADDERVCF','fundamental lfo':'LFO','fundamental lfo2':'LFO',
 'fundamental delay':'TAPEECHO','fundamental adsr':'ADSR','fundamental noise':'NOISE','fundamental random':'RANDOM','fundamental randomvalues':'SAMPLEHOLD','fundamental quantizer':'QUANTIZER',
 'fundamental seq3':'SEQUENCER','fundamental sequentialswitch1':'SWITCH','fundamental sequentialswitch2':'SWITCH','fundamental vocoder':'VOCODER','fundamental logic':'LOGIC',
 'audibleinstruments plaits':'MACRO','audibleinstruments braids':'MACRO','audibleinstruments rings':'RESONATOR','audibleinstruments elements':'BODY','audibleinstruments clouds':'TEXTURE','audibleinstruments marbles':'MARBLES',
 'audibleinstruments warps':'MELD','audibleinstruments ripples':'MULTIMODE','audibleinstruments branches':'COINTOSS','audibleinstruments tides':'FUNCTION','audibleinstruments tides2':'PHASES','audibleinstruments stages':'FUNCTION',
 'audibleinstruments streams':'LOWPASSGATE','audibleinstruments frames':'CONDUCTOR','audibleinstruments kinks':'LOGIC','audibleinstruments peaks':'ADSR','audibleinstruments shelves':'FILTERBANK',
 'grayscale supercell':'TEXTURE','grayscale permutation':'MARBLES','grayscale algorhythm':'EUCLID','grayscale binary':'LOGIC','southpole annuli':'RESONATOR','southpole smoke':'TEXTURE','southpole splash':'FUNCTION',
 'valley plateau':'PLATE','valley feline':'LADDERVCF','valley dexter':'OPERATOR','valley terrorform':'WAVETABLE','valley amalgam':'MELD','valley topograph':'EUCLID','valley ugraph':'EUCLID','valley interzone':'VCO',
 'alrightdevices chronoblob2':'TAPEECHO','cosinekitty-sapphire galaxy':'PLATE','cosinekitty-sapphire gravy':'MULTIMODE','cosinekitty-sapphire elastika':'BODY','cosinekitty-sapphire tubeunit':'STRING','cosinekitty-sapphire frolic':'ATTRACTOR',
 'cosinekitty-sapphire glee':'ATTRACTOR','cosinekitty-sapphire lark':'ATTRACTOR','cosinekitty-sapphire echo':'TAPEECHO','cosinekitty-sapphire nucleus':'ATTRACTOR','cosinekitty-sapphire polynucleus':'ATTRACTOR','cosinekitty-sapphire moots':'SWITCH',
 'vultmodulesfree caudal':'ATTRACTOR','vultmodules caudal':'ATTRACTOR','vultmodulesfree debriatus':'DRIVE','vultmodules debriatus':'DRIVE','vultmodulesfree tangents':'MULTIMODE','vultmodulesfree lateralus':'LADDERVCF','vultmodules lateralus':'LADDERVCF',
 'vultmodulesfree basal':'COMPLEX','vultmodulesfree vessek':'SWARM','vultmodulesfree jorus':'TAPEECHO','vultmodulesfree flux':'MULTIMODE','vultmodulesfree incubus':'MULTIMODE','vultmodulesfree trummor2':'IMPULSES','vultmodulesfree rescomb':'COMB','vultmodulesfree noxious':'OPERATOR',
 'impromptumodular clocked':'CLOCK','impromptumodular clocked-clkd':'CLOCK','befaco rampage':'FUNCTION','befaco evenvco':'VCO','befaco springreverb':'SPRING','befaco slewlimiter':'SLEW','befaco kickall':'IMPULSES','befaco noiseplethora':'CHAOSMAP',
 'befaco burst':'BURST','befaco oneshot':'TAPE','instruo ochd':'PHASES','instruo tonic':'QUANTIZER','hetrickcv randomgates':'DIVIDER','hetrickcv dust':'DUST','hetrickcv crackle':'CRACKLE','hetrickcv gingerbread':'CHAOSMAP',
 'bogaudio bogaudio-llfo':'LFO','bogaudio bogaudio-fmop':'OPERATOR','bogaudio bogaudio-samplehold':'SAMPLEHOLD','bogaudio bogaudio-ad':'FUNCTION','bogaudio bogaudio-walk':'WALK','bogaudio bogaudio-addrseq':'SEQUENCER','bogaudio bogaudio-additator':'HARMONICS',
 'bogaudio bogaudio-fourfo':'PHASES','bogaudio bogaudio-eightfo':'PHASES','bogaudio bogaudio-reftone':'VCO','bogaudio bogaudio-lpg':'LOWPASSGATE','bogaudio bogaudio-ringmod':'RINGMOD','countmodula chances':'COINTOSS','nysthi b208_random':'RANDOM',
 'nysthi attackdecay':'FUNCTION','nysthi plateverb':'PLATE','nysthi multitrack':'TAPE','infrasonicaudio warpcore':'COMPLEX','wiqid-anomalies dadras':'ATTRACTOR','wiqid-anomalies halvorsen':'ATTRACTOR','frozenwasteland seriouslyslowlfo':'WALK',
 'dbrackmodules drums':'IMPULSES','ml_modules quantum':'QUANTIZER','sha-bang-modules neutrinode':'DUST','as delayplusstereofx':'TAPEECHO','squinkylabs-plug1 squinkylabs-f2':'LADDERVCF','aaronstatic diatoniccv':'QUANTIZER','aaronstatic scalecv':'QUANTIZER',
 'mindmeldmodular shapemaster':'FUNCTION','vcv-host host':'MACRO','vcv-host host-fx':'PLATE','hugelton k102':'VCO','modularfungi lights':None,'nonlinearcircuits bolstrood':'PHASER','geodesics darkenergy':'COMPLEX','geodesics energy':'COMPLEX','geodesics blackholes':'VCA',
}
WORDS = [  # in this order; None: passed through
 (r'blank|label|notes|scope|meter|analy|spectr|colou?r ?key|light|sticker|cvmap|midi-?map|glue|visual|recorder|bypass|transit|strip$|keyboard|textedit', None),
 (r'reverb|verb|plateau|shimmer|galaxy|space|ambience|nimbus', 'PLATE'), (r'spring', 'SPRING'), (r'clouds|texture|supercell|beads|stretch', 'TEXTURE'), (r'grain|granul', 'GRAINCLOUD'), (r'looper|tapeloop|frippert|loop$', 'LONGLOOP'), (r'reverse', 'REVERSER'),
 (r'delay|echo|chronob|tap$', 'TAPEECHO'), (r'pitch.?shift|harmoni[sz]er', 'PITCHSHIFTER'), (r'chorus|ensemble|flang', 'ENSEMBLE'), (r'phaser', 'PHASER'), (r'freq.?shift|bode|frequencyshift', 'FREQSHIFTER'), (r'vocod', 'VOCODER'), (r'ring', 'RINGMOD'), (r'fold|serge.*wave', 'FOLDER'),
 (r'crush|decim|lofi|bitc', 'CRUSHER'), (r'drive|distort|satur|tube|fuzz|clip|overd', 'DRIVE'), (r'comb', 'COMB'), (r'formant|vowel', 'VOWEL'), (r'lpg|lowpassgate|low pass gate', 'LOWPASSGATE'), (r'filterbank|eqs|peq|bank', 'FILTERBANK'), (r'vcf|filter|ladder|svf|ripples|resonan', 'MULTIMODE'),
 (r'sampler?$|sample.?play|wav|player|simplexo', 'TAPE'), (r'string|karplus|pluck', 'STRING'), (r'rings|modal|physical', 'RESONATOR'), (r'elements', 'BODY'), (r'voice|choir|speech', 'CHOIR'), (r'kick|drum|snare|hat|perc|bd9|sd9', 'IMPULSES'), (r'fm ?op|fmop|fm2|fm3|operator|dx', 'OPERATOR'), (r'wavetable|oscwave|wtosc|wt', 'WAVETABLE'),
 (r'shnoise|noise', 'NOISE'), (r'crackle', 'CRACKLE'), (r'dust', 'DUST'), (r'benjolin|rungl', 'RUNGLER'), (r'chaos|chaotic|henon|logistic', 'CHAOSMAP'), (r'attractor|lorenz|rossler|chua', 'ATTRACTOR'), (r'additive|harmon|partial', 'HARMONICS'), (r'super|swarm|unison', 'SWARM'), (r'vco|osc|synth|tone|generator', 'VCO'),
 (r'clock.?div|divider|dividah|div$', 'DIVIDER'), (r'clock|bpm|tempo|metro', 'CLOCK'), (r'euclid|trigger|gates?seq|grids|drumseq|rhythm', 'EUCLID'), (r'turing|shift.?reg', 'TURING'), (r'marbles', 'MARBLES'), (r'switch', 'SWITCH'), (r'seq|arp|phrase|step', 'SEQUENCER'), (r'quant|scale|chord|diaton|poly ?con', 'QUANTIZER'), (r'logic|and$|bool|compar|kinks', 'LOGIC'), (r'burst', 'BURST'), (r'bernou|branch|coin|chance|probab', 'COINTOSS'),
 (r'lfo|wobble|modul', 'LFO'), (r'adsr|envelope|dadsr|dahd|\bad\b|ahd|\beg\b|env', 'ADSR'), (r'rampage|maths|function|slope|contour|tides', 'FUNCTION'), (r's&?h|sample.?hold|samplehold|sampleandhold', 'SAMPLEHOLD'), (r'slew|glide|lag', 'SLEW'), (r'follow', 'FOLLOWER'), (r'random|rand$|fluct|perlin|drunk|walk|wander', 'RANDOM'), (r'matrix', 'MATRIX'),
]
SOURCE = set('VCO WAVETABLE COMPLEX OPERATOR HARMONICS SWARM NOISE DUST CRACKLE RUNGLER CHAOSMAP MACRO RESONATOR BODY STRING CHOIR NOINPUT SHORTWAVE TAPE GRAINCLOUD IMPULSES'.split())
COLOUR = set('LADDERVCF MULTIMODE FILTERBANK VOWEL LOWPASSGATE FOLDER RINGMOD MELD FREQSHIFTER CRUSHER COMB PHASER ENSEMBLE DRIVE SYMPATHY VOCODER'.split())
SPACE = set('TAPEECHO PLATE SPRING TEXTURE LONGLOOP REVERSER PITCHSHIFTER'.split())
MIX = {'MIXER', 'STAGE', 'VCA', 'CROSSFADE', 'PANNER', 'MATRIX', 'SWITCH'}
AUDIO = SOURCE | COLOUR | SPACE | MIX
GATES = dict(CLOCK='', DIVIDER='', EUCLID='HIT', COINTOSS='HEADS', BURST='', LOGIC='OR', SEQUENCER='GATE', TURING='GATE', MARBLES='T1', RANDOM='GATE', LFO='SQUARE', FUNCTION='RISING', FOLLOWER='GATE', CONDUCTOR='NEW', DUST='TRIG')
CV = dict(LFO='', PHASES='1', ADSR='', FUNCTION='', RANDOM='SMOOTH', WALK='', SAMPLEHOLD='', SLEW='', FOLLOWER='', CONDUCTOR='', TURING='NOISE', MARBLES='X1', SEQUENCER='CV', ATTRACTOR='', QUANTIZER='', EUCLID='', NOISE='DRIFT', RUNGLER='RUNGLER')
PITCH = dict(QUANTIZER='', TURING='', SEQUENCER='CV', MARBLES='X1')
GATEIN = dict(OPERATOR='GATE', MACRO='TRIG', RESONATOR='STRUM', BODY='GATE', STRING='TRIG', TAPE='TRIG', GRAINCLOUD='TRIG', IMPULSES='HIT', LOWPASSGATE='PING', ADSR='GATE', FUNCTION='TRIG', RANDOM='TRIG', SAMPLEHOLD='TRIG', LFO='RESET', TAPEECHO='CLOCK',
              TEXTURE='FREEZE', DIVIDER='CLOCK', EUCLID='CLOCK', TURING='CLOCK', MARBLES='CLOCK', SEQUENCER='CLOCK', SWITCH='CLOCK', QUANTIZER='TRIG', BURST='TRIG', COINTOSS='TRIG', LOGIC='A', CLOCK='RESET')
NEEDS = {'DIVIDER', 'EUCLID', 'TURING', 'MARBLES', 'SEQUENCER', 'SWITCH', 'BURST', 'COINTOSS', 'SAMPLEHOLD'}   # nothing without a clock
VOCT = {'VCO', 'WAVETABLE', 'COMPLEX', 'OPERATOR', 'HARMONICS', 'SWARM', 'MACRO', 'RESONATOR', 'BODY', 'STRING', 'CHOIR', 'TAPE', 'GRAINCLOUD', 'IMPULSES', 'COMB', 'SYMPATHY'}
AUDIN = dict(VCO='FM', WAVETABLE='FM', COMPLEX='FM', OPERATOR='FM', RESONATOR='IN', BODY='IN', STRING='IN', RUNGLER='FMA', NOINPUT='IN', SAMPLEHOLD='IN', SLEW='IN', FOLLOWER='IN', LOGIC='A', ATTRACTOR='PUSH')
KNOBS = dict(VCO='WIDTH SHAPE FM PITCH', WAVETABLE='SCAN WARP PITCH', COMPLEX='FOLD INDEX SYMMETRY RATIO', OPERATOR='DEPTH FEEDBACK RATIO', HARMONICS='CENTRE WIDTH STRETCH DRIFT', SWARM='DETUNE SHAPE PITCH', NOISE='GRIT DRIFT', DUST='DENSITY TUNE RING', CRACKLE='RATE TONE CHAOS', RUNGLER='RATEA RATEB FILTER CHAOSA',
             CHAOSMAP='RATE A B', MACRO='TIMBRE MORPH HARMONICS', RESONATOR='STRUCTURE POSITION BRIGHT', BODY='GEOMETRY BOW BRIGHT', STRING='BRIGHT STIFF BOW', CHOIR='VOWEL SIZE BREATH', SHORTWAVE='TUNING FADING', TAPE='START SPEED LENGTH', GRAINCLOUD='POSITION SIZE DENSITY PITCH', IMPULSES='TUNE RATE RING',
             LADDERVCF='CUTOFF RESONANCE', MULTIMODE='CUTOFF SPREAD RESONANCE', FILTERBANK='640 1.2K 320 2.5K', VOWEL='VOWEL SIZE', LOWPASSGATE='OPEN COLOUR', FOLDER='FOLDS SYMMETRY', RINGMOD='CARRIER DIODES', MELD='TIMBRE DRIVEA', FREQSHIFTER='SHIFT FEEDBACK', CRUSHER='RATE BITS', COMB='PITCH FEEDBACK DAMP', PHASER='CENTRE DEPTH',
             ENSEMBLE='DEPTH RATE', DRIVE='DRIVE TONE BIAS', SYMPATHY='BRIGHT DECAY', VOCODER='SHIFT SHARP', TAPEECHO='TIME FEEDBACK WOW', PLATE='SIZE MOTION DAMP', SPRING='TENSION SPLASH', TEXTURE='POSITION SIZE TEXTURE DENSITY', LONGLOOP='AGE MIX', REVERSER='LENGTH MIX', PITCHSHIFTER='SHIFT MIX',
             STAGE='A B C D', MIXER='A B C D', PANNER='DISTANCE ORBIT', LFO='RATE SHAPE', PHASES='RATE APART', FUNCTION='RISE FALL CURVE', RANDOM='RATE RANGE', WALK='SPEED', CLOCK='TEMPO', TURING='CHANGE', MARBLES='BIAS SPREAD JITTER', EUCLID='CHANCE', COINTOSS='HEADS', QUANTIZER='RANGE', ATTRACTOR='SPEED SHAPE COUPLING', CONDUCTOR='SCENE', ADSR='DECAY ATTACK', SLEW='UP DOWN', BURST='TIME ACCELERATE')
RANGES = dict(PLATE='DECAY=.75:.96 MIX=.35:.65', TAPEECHO='TIME=.15:1.6 FEEDBACK=.4:.75', LFO='RATE=.02:.4', PHASES='RATE=.01:.08', CLOCK='TEMPO=30:110', LADDERVCF='CUTOFF=180:2400 RESONANCE=.2:.65', MULTIMODE='CUTOFF=200:3000 RESONANCE=.2:.7', TEXTURE='SIZE=.4:.9 MIX=.4:.7 PITCH=-12:12', RANDOM='RATE=.1:1.2', FUNCTION='RISE=.3:8 FALL=.6:12',
              ADSR='ATTACK=.01:2 DECAY=.3:4 RELEASE=.5:7', ATTRACTOR='SPEED=.02:.3', WALK='SPEED=.03:.3', CHAOSMAP='MAP=0:7 RATE=300:9000 SMOOTH=.4:.9', TAPE='SPEED=.3:1.2 SPLICE=.3:.9', DRIVE='KIND=0:3 DRIVE=.1:.5', WAVETABLE='TABLE=0:7', MACRO='MODEL=0:20', RESONATOR='MODEL=0:4 DAMPING=.7:.95', RUNGLER='RATEA=2:300 RATEB=.3:60',
              GRAINCLOUD='SIZE=.05:.8 DENSITY=4:30', IMPULSES='RATE=.3:6 TUNE=50:900', DUST='DENSITY=.5:12 TUNE=500:5000', NOISE='', EUCLID='STEPS=7:16 HITS=2:7', DIVIDER='A=2:3 B=3:5 C=5:7 D=8:13', SEQUENCER='1=-.4:.4 3=-.4:.4 5=-.4:.4 7=-.5:.5', TURING='CHANGE=.05:.3 LENGTH=5:16', MARBLES='SPREAD=.3:.8 STEPS=.2:.7', QUANTIZER='SCALE=0:4',
              COMB='FEEDBACK=.6:.92', SYMPATHY='CHORD=0:11', PITCHSHIFTER='SHIFT=-12:12 MIX=.3:.6', RINGMOD='CARRIER=20:1200 MIX=.4:.9', SPRING='MIX=.3:.6', LONGLOOP='LENGTH=3:15', SWARM='SHAPE=.2:.9', VCO='SHAPE=.1:1', COMPLEX='INDEX=.1:.5 FOLD=.1:.6', BODY='DAMPING=.6:.92', STRING='DECAY=.7:.97', MELD='ALGORITHM=0:5')
BASS = dict(VCO=(-3, 0), WAVETABLE=(-3, 0), COMPLEX=(-3, 0), OPERATOR=(-2, 1), HARMONICS=(-3, -1), SWARM=(-4, -2), MACRO=(-2, 0), RESONATOR=(-2, 1), BODY=(-3, 0), STRING=(-3, 0), CHOIR=(-2, 0), COMB=(-3, 0), SYMPATHY=(-3, -1))
CAP = collections.defaultdict(lambda: 2, VCO=3, OPERATOR=4, LFO=3, PLATE=1, SPRING=1, TEXTURE=1, RESONATOR=1, BODY=1, MACRO=2, CLOCK=1, PHASER=1, VOCODER=1, CONDUCTOR=1, TAPEECHO=2, VCA=3, STAGE=1, LONGLOOP=1)
DEAR = {'RESONATOR', 'BODY', 'MACRO', 'SPRING', 'TEXTURE', 'PHASER'}

def load(path):
    b = open(path, 'rb').read()
    if b[:4] == b'\x28\xb5\x2f\xfd':
        t = subprocess.run(['zstd', '-dc'], input=b, capture_output=True, timeout=20).stdout
        tf = tarfile.open(fileobj=io.BytesIO(t))
        for m in tf.getmembers():
            if os.path.basename(m.name) == 'patch.json' and m.size < 30_000_000: return json.loads(tf.extractfile(m).read())
        return None
    return json.loads(b)

def kind_of(m):
    key = (str(m.get('plugin', '')) + ' ' + str(m.get('model', ''))).lower()
    if key.startswith('core audiointerface') or key.startswith('core audio'): return 'OUT'
    if key in KNOWN: return KNOWN[key]
    name = re.sub(r'^bogaudio-|^nysthi|^surgextrack|surgext(fx|osc)?', r'\1 ', str(m.get('model', '')).lower()).strip()
    if re.search(r'mix|vca|amp|atten|verter|offset|merge|split|mult|8vert|unity|mid|stereo|pan|xfade|fade|sum|octave|add|gain|comp|limit|press|lmtr|master|eq', name) and not re.search(r'delay|reverb|seq', name): return None
    for pattern, k in WORDS:
        if re.search(pattern, name): return k
    return None

def convert(patch, seed):
    h = lambda *a: int(hashlib.sha256(repr((seed,) + a).encode()).hexdigest()[:8], 16)
    mods = {}
    for at, m in enumerate(patch['modules']): mods[m.get('id', at) if 'cables' in patch else at] = m
    kinds = {i: kind_of(m) for i, m in mods.items()}
    into = collections.defaultdict(list)
    for w in patch.get('cables') or patch.get('wires') or []:
        a, b = w.get('outputModuleId'), w.get('inputModuleId')
        if a in mods and b in mods and a != b: into[b].append(a)
    def sources(i, keep, seen=None):   # the kept modules that come into i, through what is passed
        seen = set() if seen is None else seen; o = []
        for a in into[i]:
            if a in seen: continue
            seen.add(a)
            if a in keep: o.append(a)
            elif kinds[a] != 'OUT': o += sources(a, keep, seen)
        return o
    real = {i for i, k in kinds.items() if k and k != 'OUT'}
    outs = [i for i, k in kinds.items() if k == 'OUT' and into[i]] or [i for i, m in mods.items() if re.search('recorder', str(m.get('model', '')), re.I) and into[i]]
    if not outs: return None
    # nearest the output first, what is heard before what moves it
    keep, count, edge = [], collections.Counter(), collections.deque(outs); seen = set(outs); later = collections.deque()
    while edge or later:
        i = edge.popleft() if edge else later.popleft()
        for a in sources(i, real):
            if a in seen: continue
            seen.add(a); k = kinds[a]; dear = k in DEAR and sum(count[d] for d in DEAR) >= 3
            if count[k] < CAP[k] and not dear and len(keep) < 15: keep.append(a); count[k] += 1
            (edge if k in AUDIO else later).append(a)
    keep = set(keep)
    while True:   # what colours or repeats nothing goes
        links = {i: sources(i, keep) for i in list(keep) + outs}
        idle = [i for i in keep if kinds[i] in COLOUR | SPACE | {'SWITCH'} and not any(kinds[a] in AUDIO for a in links[i])]
        if not idle: break
        keep -= set(idle)
    final = [a for o in outs for a in links[o] if kinds[a] in AUDIO]; final = list(dict.fromkeys(final))
    if not final or not any(kinds[i] in SOURCE for i in keep): return None
    order = sorted(keep, key=lambda i: list(mods).index(i)); ident = {}; n = 0
    letters = 'abcdefghijklmnpqrstuvwxyz'
    for i in order: ident[i] = letters[n]; n += 1
    extra, cables, has = [], [], collections.defaultdict(set)
    used = collections.defaultdict(list); fan = collections.Counter(); single = {}
    def new(kind, knobs=''):
        nonlocal n; i = letters[n]; n += 1; extra.append((i, kind, knobs)); return i
    def clock():
        if 'k' not in single:
            c = next((ident[i] for i in order if kinds[i] == 'CLOCK'), None); single['k'] = c or new('CLOCK', RANGES['CLOCK'])
        return single['k']
    def knob(i):
        for k in KNOBS.get(kinds[i], '').split():
            if k not in used[i]: used[i].append(k); return k
    def depth(*a, lo=.25, hi=.6): d = lo + (hi - lo) * (h(*a) % 100) / 100; return '*%.2f:%.2f' % (d * .7, min(1, d * 1.3))
    final_set = set(final)
    for b in order:
        kb = kinds[b]
        for a in dict.fromkeys(links[b]):
            if a == b: continue
            ka = kinds[a]; A, B = ident[a], ident[b]; pre = A + '>' + B
            j = lambda out: A + ('.' + out if out else '') + '>' + B
            if len(cables) > 40: break
            if ka in AUDIO and ka != 'SWITCH' or ka == 'SWITCH' and kb in AUDIO:
                if kb == 'SWITCH': fan[b] += 1; cables.append(j('') + '.' + 'ABCD'[(fan[b] - 1) % 4]); has[b].add('audio')
                elif kb in ('RINGMOD', 'MELD', 'VOCODER') and fan[b]: cables.append(j('') + '.' + dict(RINGMOD='CARRIER', MELD='B', VOCODER='CARRIER')[kb])
                elif kb in COLOUR | SPACE | MIX: fan[b] += 1; cables.append(pre); has[b].add('audio')
                elif kb in AUDIN: cables.append(j('') + '.' + AUDIN[kb] + (depth(A, B, lo=.15, hi=.4) if kb not in ('SAMPLEHOLD', 'SLEW', 'FOLLOWER') else '')); has[b].add('audio')
                if kb == 'VCO' and 'FM' not in used[b]: used[b].append('FM')
            elif ka in PITCH and kb in VOCT and not has[b] & {'pitch'}: cables.append(j(PITCH[ka]) + '.V/OCT'); has[b].add('pitch')
            elif kb == 'QUANTIZER' and ka in CV: cables.append(j(CV[ka]) + '.IN'); has[b].add('in')
            elif kb in GATEIN and ka in GATES and (ka not in CV or kb in NEEDS or kb in ('ADSR', 'FUNCTION') or 'gate' not in has[b] and h(A, B) % 3 == 0):
                cables.append(j(GATES[ka]) + '.' + GATEIN[kb]); has[b].add('gate')
            elif kb == 'LOWPASSGATE' and ka in CV and 'cv' not in has[b]: cables.append(j(CV[ka]) + '.CONTROL'); has[b].add('cv')
            elif kb == 'SAMPLEHOLD' and ka in CV: cables.append(j(CV[ka]) + '.IN'); has[b].add('audio')
            elif ka in CV:
                k = knob(b)
                if k: cables.append(j(CV[ka]) + '.' + k + depth(A, B))
    # what cannot do without: a clock, a strike, something to hold
    for i in order:
        k, I = kinds[i], ident[i]
        if k in NEEDS and 'gate' not in has[i]: cables.append(clock() + '>' + I + '.' + GATEIN[k])
        if k == 'SAMPLEHOLD' and 'audio' not in has[i]: cables.append(new('NOISE') + '.PINK>' + I + '.IN')
        if k in ('RESONATOR', 'STRING', 'BODY') and not has[i] & {'gate', 'audio'}:
            if 'r' not in single: single['r'] = new('RANDOM', 'RATE=.15:.9')
            cables.append(single['r'] + '.GATE>' + I + '.' + GATEIN[k])
        if k == 'QUANTIZER' and 'in' not in has[i]: cables.append(new('WALK', RANGES['WALK']) + '>' + I + '.IN')
        if k == 'ADSR' and 'gate' not in has[i]:
            if 'r' not in single: single['r'] = new('RANDOM', 'RATE=.1:.7')
            cables.append(single['r'] + '.GATE>' + I + '.GATE')
    # to the output: several through a STAGE, and a room where there was none
    end = [ident[a] for a in final]; room = any(kinds[a] in ('PLATE', 'SPRING', 'TEXTURE') for a in final)
    if len(end) > 1:
        s = new('STAGE', 'WIDTH=.5:.9')
        for c, a in enumerate(final): cables.append(ident[a] + '>' + s + ('' if c == 0 else '.' + 'ABCD'[c % 4]))
        end = [s]
    if not room: p = new('PLATE', RANGES['PLATE']); cables.append(end[0] + '>' + p); end = [p]
    cables.append(end[0] + '>o')
    if sum(kinds[i] not in AUDIO for i in order) < 3:   # something to move it, slowly
        c = new('CONDUCTOR', 'SCENE=10:45'); free = [i for i in order if kinds[i] in SOURCE | COLOUR | SPACE]
        for q, out in zip(sorted(free, key=lambda i: h('c', ident[i]))[:3], ('', '.B', '.C')):
            k = knob(q)
            if k: cables.append(c + out + '>' + ident[q] + '.' + k + depth(q, out))
    text = []
    for i in order:
        k = kinds[i]; t = ident[i] + '=' + k; r = RANGES.get(k, '')
        if k == 'LFO' and any(c.startswith(ident[i] + '.SQUARE') for c in cables): r = 'RATE=.3:3'   # (it keeps time there)
        if k in BASS:
            lo, hi = BASS[k]; at = lo + (hi - lo) * (h('p', ident[i]) % 100) / 100; t += ' PITCH=%.2f:%.2f' % (at - .5, at + .5)
        if r: t += ' ' + r
        if k == 'LOWPASSGATE' and 'cv' not in has[i] and 'gate' not in has[i]: t += ' OPEN=.5:.8'
        if k == 'FUNCTION' and 'gate' not in has[i]: t += ' CYCLE=1'
        text.append(t)
    for i, k, r in extra: text.append(i + '=' + k + (' ' + r if r else ''))
    if len(text) < 4: return None
    return ' '.join(text + list(dict.fromkeys(cables))), [kinds[i] for i in order]

def family(meta, ks, seed):
    t = (str(meta.get('title')) + ' ' + str(meta.get('excerpt')) + ' ' + ' '.join(str(x.get('name')) for x in meta.get('tags') or [])).lower()
    for pattern, f in ((r'dark|doom|horror|abyss|lustmord|eerie', 'Abyss'), (r'drone', 'Drone'), (r'space|cosmic|star|planet|nebula|galax|orbit', 'Cosmos'), (r'concrete|tape|acousmat|musique', 'Concrete'), (r'noise|chaos|glitch|experiment', 'Laboratory'), (r'bell|gong|ritual|tibet|medit|temple', 'Ritual'), (r'rain|forest|ocean|water|sea|wind|bird|nature|storm', 'Field'), (r'techno|sequenc|generative|krell|rhythm|beat|self.?play', 'Machine'), (r'organic|insect|creature|alive|breath', 'Organism')):
        if re.search(pattern, t): return f
    if 'RESONATOR' in ks or 'BODY' in ks: return 'Ritual'
    if {'TEXTURE', 'TAPE', 'GRAINCLOUD'} & set(ks): return 'Acousmatic'
    return ('Elektronik', 'Machine', 'Drone', 'Cosmos')[seed % 4]

print('// UNIVERSE\'s seeds: the shapes of patches found on Patchstorage (the number is its own there), in our modules, with\n// our knobs and names. Made by tools/universe_seeds.py: not written by hand.')
done, shapes = 0, set()
for f in sorted(os.listdir(ROOT + '/patches'), key=lambda f: int(re.sub(r'\D', '', f) or 0)):
    n = int(re.sub(r'\D', '', f) or 0)
    try: r = convert(load(ROOT + '/patches/' + f), n)
    except Exception as e: print('skipped', n, type(e).__name__, str(e)[:60], file=sys.stderr); continue
    if not r: print('skipped', n, 'nothing to keep', file=sys.stderr); continue
    if tuple(sorted(r[1])) in shapes or done >= len(NAMES): continue
    shapes.add(tuple(sorted(r[1])))
    try: meta = json.load(open(ROOT + '/meta/%d.json' % n))
    except Exception: meta = {}
    print('{"%s", Uf%s, %d, "%s"},' % (NAMES[done], family(meta, r[1], n), n, r[0])); done += 1
print(done, 'seeds', file=sys.stderr)
