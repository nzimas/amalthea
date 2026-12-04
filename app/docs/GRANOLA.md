# GRANOLA

The sixth appliance: six granular tracks with a tuned BODY, adapted (not ported) from the owner's
Granola synthesizer (macOS, Ableton Move and MPC One versions). Code: `src/granola*.{hpp,cpp}`,
tests: `tests/granola_tests.cpp`, CPU: `tools/benchmark_granola.cpp`.

## Why a new engine

Every earlier Granola uses SuperCollider's `GrainBuf` in one topology (`granola/Scripts/synthdefs.scd`).
Four things in it took the crispness away, and the new engine avoids each one:

| Earlier Granola | GRANOLA on the Brick |
| --- | --- |
| Per-grain pan was a `Rotate2` on the whole cloud, so every new grain swung the grains already sounding. | Each grain gets its own equal-power place when it starts and keeps it. |
| `Impulse` clock: grains at exact intervals (jitter and drift default to 0) gave a buzz at the grain rate and comb colouring. | Every onset is jittered by a third of the interval either way. |
| Cubic interpolation with no band-limiting: grains pitched up aliased. | Half- and quarter-rate copies (47-tap Kaiser low-pass) are made at load; a grain pitched up an octave or more reads the copy that keeps it under Nyquist. |
| Four fixed windows. | SHAPE morphs Hann → flat Tukey → struck (fast rise, exponential fall). |

Samples are converted to 44.1 kHz on load (48-tap Kaiser sinc), normalised to -1 dBFS peak, kept as
16-bit stereo, at most 40 seconds each (the app already holds ~560 MB of the Brick's 1 GB).

Beads (Mutable Instruments, MIT, released October 2026) is the reference for the grain discipline;
no code is copied from it.

## BODY

Six Karplus-Strong strings per track, excited by the cloud (high-passed at ~150 Hz): the root, fifth,
octave, the scale's third an octave up, the fifth above that and two octaves (`granolaBodyNotes`). A
string only rings at its own pitch, so BODY can never add a note outside the key. RING sets the decay
(0.6 to 12 s); the loop's low-pass is fixed. A soft clip in each loop keeps a loud cloud bounded. The
strings glide to a new key.

HARMONY scatters grains over consonant intervals only: octaves (most often), the fifth, and the fifth
below when the scale has a fourth.

## The key

One ROOT and SCALE per session, set by hand in SESSION SETTINGS. The SYNTH tracks hold it: their
lines are quantized to it. A sample's key is never detected: samples are tuned by ear to fit the SYNTH
tracks with PITCH (and TUNE and FINE in TRACK SETTINGS). X never changes them.

## Controls

| Control | TRACK page |
| --- | --- |
| UP / DOWN | Choose a parameter |
| LEFT / RIGHT | Change it (SHIFT: x10). POSITION moves the playhead itself. |
| SHIFT on SPRAY / BODY / LEVEL | The cell becomes WIDTH / TONE / PAN (its name changes); LEFT / RIGHT change that |
| F1 / F2 | Previous / next track |
| PLAY | Start / stop this track (a triangle on its tab while it plays) |
| SHIFT + PLAY | Every track: stops them all if any plays, else starts them all |
| X held | A new cloud for this track (LEVEL, TUNE and FINE kept); on a MANGLER track, a new mangle; on a BALLSY track, a new box (and the balls thrown again); on a LILLIPUT track, the selected channel drawn anew |
| SHIFT + X held | (SYNTH) A new sound, from any recipe, and a new line; the cloud kept. (LILLIPUT) A whole new patch, from any recipe |
| A | The LFO page (A again returns): LFOS and MATRIX tabs (F1 / F2), the die top right |
| A held | The LFOs and their routes off, kept as they are; held again, on as they were (only the die replaces them). The LFO page shows OFF and draws them still |
| B | TRACK SETTINGS, in four tabs (SHIFT + F1 / F2 between them; F1 / F2 alone still choose the track). SOURCE: SOURCE (SAMPLE / SYNTH / LILLIPUT), ENGINE (a SYNTH track), SAMPLE (the picker) or SYNTH (the recipe), MODE (GRAINS / MANGLER on a SAMPLE track, GRAINS / BALLSY on a SYNTH track), MIN LOOP (MANGLER). TONE: TUNE, FINE, RING (not MANGLER), FILTER (OFF, LOW PASS, HIGH PASS, BAND PASS, NOTCH), CUTOFF (20 Hz to 20 kHz), RESONANCE. MIX: PAN, WIDTH, DELAY and REVERB sends. FADE: FADE IN and FADE OUT |
| B held | PERFORMANCE on / off (on the track page, in TRACK SETTINGS or on the LFO page; see below) |
| Y | LIFEBLOOD over the six tracks |
| Bottom-middle | SNAPSHOTS: the cross picks a slot, a tap loads, a hold stores |
| SHIFT + bottom-middle | SESSIONS: a tap loads, a hold saves; ENTER opens the SESSION SETTINGS |
| SHIFT + the cross | (LILLIPUT) Choose a channel: UP / DOWN within its rack, LEFT / RIGHT the other rack, the same row (see LILLIPUT) |
| SHIFT + UP / DOWN | OCTAVE (not on a LILLIPUT track): the track an octave up or down (−3 .. +3), whatever it plays (SAMPLE, MANGLER, SYNTH: the whole line), at once. A large overlay shows the arrow and the octave; the track's tab keeps a small badge (+1, −2) while it is moved. Sessions and snapshots keep it. |
| FUNC + bottom-middle | MIXER (the TRACKER's): a strip per track, LEVEL, MUTE and SOLO. LEFT / RIGHT choose the track, UP / DOWN the row; ENTER edits (UP / DOWN move LEVEL, SHIFT ten times further; any direction turns MUTE or SOLO); CANCEL ends the edit, then leaves; the gesture again returns |
| SHIFT + A | The STUDIO recorder, armed / disarmed, as in the TRACKER (see below) |
| FUNC then SHIFT | Leave, with the save prompt |

The banks work as in the TRACKER and LIFEBLOOD. SESSION SETTINGS has four tabs (F1 / F2): KEY
(ROOT, SCALE), DELAY (TIME, FEEDBACK, TONE, LEVEL), REVERB (DECAY, PREDELAY, WIDTH, LOW, HIGH,
LEVEL), COMP (THRESHOLD, RATIO, ATTACK, RELEASE: the TRACKER's compressor, on the dry mix
before the DELAY and REVERB returns, as in the TRACKER; THRESHOLD 100 % barely touches it).

The DELAY's TONE (build 115) is the colour of the echoes against the source, its bar growing from the
middle: FLAT in the middle, DARK to the left (a low-pass, 18 kHz down to 200 Hz), BRIGHT to the right
(a low cut, 20 Hz up to 3 kHz). The filter sits inside the loop, on the echo before it is heard and
sent round again, as in tape and analogue delays: the first echo is coloured once and each repeat once
more, so DARK echoes grow darker as they fade. Before build 115 TONE only darkened, and only the
repeats after the first; older sessions keep their cutoff (as DARK) or load as FLAT.

## SYNTH

A track's SOURCE (TRACK SETTINGS, first row) is SAMPLE or SYNTH. A SYNTH track plays a melodic line
through a hybrid synthesizer, renders it (one to four bars at its recipe's tempo, in the session's key) into
the buffer the grains read, and granulates it like any sample: the line is never heard straight,
only through the cloud. The track page draws the line as a step sequence where the waveform was
(beats and bars, each note a block at its pitch, the sound's contour faint behind), with the
playhead, the spray and the grains over it as usual. A track switched back to SAMPLE plays its
sample again; its SYNTH is kept for a return.

**The hybrid** (`granola_synth.h`, in `engine_bigorna.c`): Bigorna's 4-OP and HIVE, each kept to
what only it does, through one shared voice:

| Section | Parameters | From |
| --- | --- | --- |
| 4-OP | ALGO (the eight), RATIO A, RATIO B (B1 : B2), HARM, INHARM (4-OP's DETUNE: A and B2 pulled off their ratios), FEEDBACK, MOD A, MOD B, MOD DECAY (A's; B's keeps its distance), X / Y | The core: its carriers are the voice's pitch and body |
| HIVE | WAVE, SPREAD, ANIMATE, NOISE | The swarm of six, without HIVE's main oscillator (4-OP's carriers are the core) |
| BLEND | 4-OP alone to HIVE alone, equal power | Between the two |
| VOICE | CUTOFF, RESONANCE, FILTER ENV, ATTACK, DECAY, SUSTAIN, RELEASE, DRIVE | Bigorna's FLTR / AMP / drive chain, once for both |

There is one detune (HIVE's SPREAD), one tone shaper (the shared filter), one envelope (the
shared AMP); the tests prove the independence (SPREAD changes nothing with BLEND all 4-OP,
FEEDBACK nothing with BLEND all HIVE). Beyond these (ratio C, the operator envelopes'
shapes, the swarm's octave, the filter machine, LFOs) the recipe draws, from the seed, every time.

**Recipes** (33): keys and plucks (GLASS HIVE, DX KEYS, TINE, MALLET, KALIMBA, TOY PIANO, HARP,
COMB HARP, SITAR), winds and voices (REED, FLUTE BREATH, FM CHOIR, VOX, ORGAN, TAPE KEYS), pads
(STRING HIVE, CRYSTAL PAD, BRASS FOG, SUPERSAW, DARK MATTER, STATIC CHOIR, SUB DRONE), bass and
leads (SWARM BASS, ACID HIVE, SYNC LEAD) and metals and noise (GAMELAN, RUST BELL, METAL RAIN,
HORNET FM, FEEDBACK STORM, SIREN, GLASS SHARDS, WIRE). Each has its register.

**RINGS**, another ENGINE (TRACK SETTINGS, the row after SOURCE on a SYNTH track: HYBRID, RINGS,
FIBER, ANIMA, RUSSOLO or OBRADOR). It is Amalthea's Mutable Instruments Rings (`mi_rings.cpp`, the TRACKER's RINGS instrument),
its 26 families the recipes: GLASS BOWL, IRON BELL, DARK MALLET, TEMPLE GONG, BOWED METAL, SITAR
HAZE, SYMPATHY, DARK HARP, NEON PLUCK, BOWED STRING, WIRE BASS, FM TINE, FM GROWL, FM CHIME, RING
CHORDS, CHORD RAIN, CHORD DRONE, CATHEDRAL, SPACE PLUCK, GHOST STRING and the six Disastrous Peace
string machines. One Rings plays the line as a TRACKER track plays it: each note strums it, its own
polyphony decides how many strings ring on, and the bowed families are bowed for as long as the note
lasts. Its FREQUENCY (the tonic the sympathetic strings are tuned from) is the session's root, so they
ring in the key. It renders in stereo (ODD left, EVEN right). Each family plays a kind of line (bells,
plucks, keys, pads, drones, textures, leads, a bass, a gong's metal). Changing ENGINE draws a recipe of
the new engine from the same seed, and a line of its kind when the kind differs. Sessions keep the
ENGINE (sessions before build 109 load as HYBRID).

**OBRADOR** (build 115): the TRACKER's Oberheim-style poly, its 20 families the recipes (strings,
brass, PWM pads, bass, sync leads, notch and phase textures, metal, drones, keys, swells), a fresh
voice at each note as FIBER plays.

**FIBER, ANIMA, RUSSOLO** (build 114, `granola_engines.cpp`): the TRACKER's engines, their families the
recipes, each with its kind of line and register. FIBER has its 87 tonal families (its drum kit --
kicks, snares, hats, cymbals, toms, hand drums -- plays no line and is left out); ANIMA and RUSSOLO
have every family the TRACKER draws (28 and 43: ANIMA's VOYAGE, LILT, GOLDEN and ORGAN and
RUSSOLO's MAJOR TRI and PENTATONIC are retired there and here). They play the line as a TRACKER track
plays them: FIBER a fresh voice at each note (eight ring at once at most, the oldest giving way),
released when the note ends; ANIMA and RUSSOLO one voice, struck by the first note and retriggered by
each later one. A family is played by name: FIBER draws it on the path that weighs it most (OPEN,
AMBIENT or EXPERIMENTAL); ANIMA and RUSSOLO take the first seed from the drawn one that draws the
family, so the sound is one the TRACKER can make. The same seed renders the same sound every time.

**The line** (`granola_line.cpp`): VASCULAR's melody controller, ported. A rhythm engine (EUCLID,
STREAM, CLAVE, AUTOMATON, THUE-MORSE, GOLDEN, BROKEN) lays onsets, a pitch engine (WEAVE, MARKOV,
L-SYSTEM, WALK, RECAMAN, FIBONACCI, LORENZ, AUTOMATON) walks scale degrees, a phrase plan restates,
answers or leaves the first bar, and the voicing sets lengths (LEGATO), dynamics (ACCENT), swing and
a cadence home. DENSITY, COMPLEXITY (triplets, ratchets, a 3- or 5-beat cycle against the bar),
RANGE (one to three octaves), LEAP, FORM, BARS and OCTAVE as in VASCULAR. What rings on past the
last bar comes round to the start, so the buffer loops as the line does.

**Sound and line together.** Every recipe plays one kind of line, drawn in that kind's ranges and
engines, at a tempo drawn in its range from the line's seed (there is no tempo to set: the grains
travel through the buffer at their own pace, the tempo only places the notes in it). Changing the
recipe to one of another kind draws a line of that kind.

| Kind | Recipes | Tempo | The line |
| --- | --- | --- | --- |
| DRONE | DARK MATTER, SUB DRONE | 40–66 | A note or so a bar, held into the next; WEAVE, WALK, LORENZ |
| PAD | FM CHOIR, STRING HIVE, CRYSTAL PAD, BRASS FOG | 50–80 | Up to three long notes a bar, moving gently |
| TEXTURE | STATIC CHOIR, HORNET FM, FEEDBACK STORM, SIREN | 60–110 | Irregular (LORENZ, AUTOMATON, RECAMAN, L-SYSTEM over GOLDEN, THUE-MORSE, BROKEN) |
| KEYS | DX KEYS, TINE, TOY PIANO, ORGAN, TAPE KEYS | 80–124 | Phrases, swung now and then |
| PLUCK | MALLET, KALIMBA, HARP, COMB HARP, WIRE | 96–150 | Running figures, short notes |
| BELL | GLASS HIVE, GAMELAN, RUST BELL | 64–110 | Spaced strikes that ring, wide leaps |
| BASS | SWARM BASS, ACID HIVE | 96–136 | A riff in an octave or so, accented |
| LEAD | SITAR, REED, FLUTE BREATH, VOX, SUPERSAW, SYNC LEAD | 84–128 | A singing, held line |
| METAL | METAL RAIN, GLASS SHARDS | 110–170 | Fast, dense, ratcheting, clipped |

**Controls.** None of the above is shown or edited: the sound's parameters and the line's design
are drawn, and the track page shows only the grain controls, as for a sample. The SYNTH row (TRACK
SETTINGS, under SOURCE) shows the recipe: LEFT / RIGHT step through the recipes (the same seed; a
line of the new kind when the kind changes), ENTER draws the recipe again from a new seed with a new
line. SHIFT + X held on a SYNTH track draws a new sound from any recipe and a new line; X held alone
draws a new cloud. Every change renders again a moment later, on its own thread.

Sessions keep the SOURCE, the recipe, both seeds, every parameter and the line's design
(format 5; older sessions load as SAMPLE tracks; build 95's session tempo is ignored). Snapshots hold
all of it too, the SOURCE included (build 111).

## MANGLER

A SAMPLE track's other play mode (TRACK SETTINGS, MODE: GRAINS or MANGLER; a SYNTH track's MODE is
GRAINS or BALLSY, below). The sample is not granulated but played: cut, looped, turned and broken. Code:
`src/granola_mangler.{hpp,cpp}`. The baseline is VASCULAR's sample player (vascular-ios
`SamplePlayerCore.h`): a loop of the file, cut into pieces spliced back in another order, the same
order for as long as SPLICE and the design are left alone.

**No tape.** The owner does not want the sound of tape: no slowing down or speeding up you can hear.
Every change of pitch is sudden. A piece plays at one speed from its start to its end; PITCH moves at
once, and so does a glitch's octave. Each jump of the read (a splice, a turned piece, a stutter, a new
pitch) is crossfaded over 3 ms so it does not click: the old read and the new overlap, neither slides.
LENGTH and ECHO TIME move in steps (64 and 32), and a new loop takes over at a piece's end (or within
250 ms), so neither a hand nor an LFO can sweep a pitch through a short loop. PITCH is never an LFO
destination. The tests check that the octave is there 10 ms after PITCH moves, with nothing between,
and that a glitchy run keeps its energy on its notes and not between them.

| Cell | What it does |
| --- | --- |
| POSITION | Where the loop starts (0 to 100 % of the sample). Moving it starts the loop there at once. |
| TRAVEL | After each pass the loop moves on by this share of its own length, backwards or forwards; STILL at the centre. It jumps, it never slides. |
| LENGTH | The loop: 5 ms (a micro loop, a buzz) to 20 s, never more than the sample; in 64 steps |
| SPLICE | WHOLE, or 2 to 16 pieces spliced back in the design's order |
| GLITCH | The chance a piece is broken as it comes round (at the top, twice): a stutter (2 to 16 repeats of its start), turned round, stuck like a scratched disc (8 to 45 ms over and over), an octave or a fifth away (the key's intervals), dropped out, or a skip to another piece |
| DIRECTION | FORWARD, REVERSE, PING-PONG (forwards, then the whole loop backwards) or SCATTER (each piece chosen at random, either way). Drawn as arrows. |
| CRUSH | Bits (16 down to 4) and rate (down to 1/24) together |
| ECHO | The track's own delay: Destroy FX TRANSVERB (`src/native/transverb.cpp`), the strangest delay in the inventory. Two read heads move through its buffer at their own pitches (an octave, a fifth, a plain echo, drawn from the design and the key) and feed back into themselves, so the echoes climb or fall in steps. ECHO is how much comes back (and how far it feeds back). After STOP it rings on, at most 12 s. |
| ECHO TIME (SHIFT on ECHO) | TRANSVERB's buffer, 20 ms to 2 s, in steps |
| PITCH | Semitones, -24 to +24, on top of TUNE and FINE. Shared with GRAINS. |
| VOICES (SHIFT on PITCH) | 1, 2 or 3 voices read the loop at once: the second and third start elsewhere in it, at two intervals of the key (octaves, fifths), placed left and right by WIDTH, each broken by its own glitches. Drawn as three lanes. |
| LEVEL (SHIFT: PAN) | As in GRAINS |

BODY, TONE and RING are the cloud's: a MANGLER track has none (RING is shown quiet). The FILTER, the
sends, WIDTH (the voices' spread), TUNE and FINE apply. X held draws a new mangle: the loop, the
splice, the glitches, CRUSH, ECHO, VOICES and a new design (splice order, voices' intervals, the ECHO's
heads); LEVEL and PITCH stay. Switching a track to MANGLER the first time draws one. On the LFO page
the first nine destinations become MANGLER's (POSITION, TRAVEL, LENGTH, SPLICE, GLITCH, DIRECTION,
CRUSH, ECHO, ECHO TIME). The track page draws the loop lit on the waveform, cut at its pieces, one
playhead per voice, and a mark wherever a glitch broke a piece.

A MANGLER track's TRACK SETTINGS has its ranges after MODE, in place of RING (the cloud's). MIN LOOP
(5 ms .. 500 ms, 50 ms unless set): nothing the track plays is shorter. A GLITCH stutter repeats
fewer times (or not at all), a stick holds a longer span, the loop never shrinks below it whatever
LENGTH says, and SPLICE cuts fewer pieces rather than shorter ones. The LENGTH and SPLICE cells show
what plays. Each track has its own; snapshots and sessions keep it.

Snapshots and sessions hold the mangle, its design and MODE
(format 6; older sessions load with MANGLER at its defaults, a plain loop of the whole sample).

## BALLSY

A SYNTH track's other play mode (build 118; TRACK SETTINGS, MODE: GRAINS or BALLSY). A physics
sequencer: balls fly in a box whose walls are the session's key, and every hit plays the track's SYNTH
live, note by note. Nothing is rendered and granulated: the engine (HYBRID, RINGS, FIBER, ANIMA,
RUSSOLO or OBRADOR, with the recipe's sound) is played as an instrument. Code:
`src/granola_ballsy.{hpp,cpp}`; the engines' live voices are `granola_hybrid_*` (`engine_bigorna.c`),
`granola_rings_*` (`mi_rings.cpp`) and `granola_engine_*` (`granola_engines.cpp`), the same code that
renders the line, so a recipe sounds the same either way (a test hashes the renders before and after).

It grew from Tonitor's BALLSY (`firmware/src/balls.c`: balls in a box, the walls the scale's notes,
INSTABILITY as each ball's wandering wind). What it takes further, from the instruments around it:

- **The box** is a triangle to an octagon, or a circle, and turns (SPIN), as the OP-1's Tombola and
  Bitwig's Ricochet do: a turning wall throws the balls on and drags them along.
- **Gravity and BOUNCE** (Bitwig's Dribble, the bouncing ball): the balls fall, each bounce keeps
  BOUNCE of the speed, so a lossy box plays a bouncing-ball accelerando until a ball rests and is
  thrown up again (after 0.3 s).
- **The balls meet**: they knock into each other (a spark where they do; no note).
- **A hit is as loud as it was hard**: the velocity is the ball's speed across the wall (the wall's own
  motion counted), so glancing hits are soft and head-on ones loud.
- **Note FX that mangle the line without ratchets**: ECHO (repeats at ECHO TIME, each a step further
  along the key, as Ableton's Note Echo with pitch in its feedback), HARMONY (a chord of the key, strummed
  18 to 55 ms, up or down as the design says) and SCATTER (the note thrown one or two steps along the key,
  or an octave, folded back into the walls' range). Every note stays in the key.

The walls are RANGE octaves of the key, clockwise round the box from its bottom wall; each polygon wall
holds a whole number of notes, the circle all of them. A ball's hits closer than 30 ms play once (a
corner's double hit). CHAOS is Tonitor's INSTABILITY: each ball's pace and heading wander, a gust now
and then, and each bounce bends a little; at 0 the geometry is pure and the box plays loops.

| Cell | What it does |
| --- | --- |
| BALLS | 1 to 8. Drawn as dots. |
| WALLS (SHIFT on BALLS) | TRIANGLE, SQUARE, PENTAGON, HEXAGON, HEPTAGON, OCTAGON, CIRCLE. Drawn as the shape. |
| SPEED | How fast the balls are thrown and kept, x0.2 to x6.5 (x1.0 in the middle) |
| GRAVITY | WEIGHTLESS, or a pull down that turns their paths into arcs |
| BOUNCE (SHIFT on GRAVITY) | The speed a bounce keeps, 40 to 100 % |
| SPIN | The box turning, either way (its bar grows from STILL in the middle), up to 36 RPM |
| CHAOS | The balls' wind (above) |
| LENGTH | Each note's length, 40 ms to 4 s (a little varied) |
| ECHO | 0: none; then 1 to 6 repeats, each softer and a step further along the key |
| ECHO TIME (SHIFT on ECHO) | 1/16 to 1 BAR at the recipe's tempo (at least 90 ms) |
| HARMONY | The chance a hit is a chord: one note added, two past half way |
| SCATTER | The chance a note is thrown off its wall |
| RANGE (SHIFT on SCATTER) | 1 to 4 octaves of walls, around the recipe's register (OCTAVE and TUNE move it) |
| LEVEL (SHIFT: PAN) | As in GRAINS |

The design (ECHO's walk along the key, HARMONY's chord and strum, the throws) is drawn with the box and
kept: X held draws a new box and a new design, and throws the balls again; LEVEL stays. Switching a track
to BALLSY the first time draws one. BODY, TONE and RING are the cloud's: a BALLSY track has none (RING is
not shown). The FILTER, the sends, PAN, WIDTH and the FADEs apply. On the LFO page the first nine
destinations become BALLSY's (SPEED, GRAVITY, SPIN, CHAOS, LENGTH, ECHO, HARMONY, SCATTER, BOUNCE).
PLAY starts the balls; STOP lets every note go, the instrument rings out for up to three seconds and
fades over two (a RINGS drone would otherwise ring for ever).

The track page draws the box turning, each wall segment lit in the colour of the note it is playing
(the key's root marked with a notch), the balls with short trails, a ripple where each hit lands and a
spark where balls meet. To the right the notes flow out of the box, newest at the left, high notes high,
coloured by what made them: amber a hit, brown an echo, copper a chord's note, white a scattered note.

Snapshots and sessions hold MODE, the box's values and its design (build 118 adds them to the lines
older builds read; an older session loads with BALLSY off at its defaults).

## LILLIPUT

SOURCE's third choice (build 121): the owner's Lilliput, the no-input mixer firmware for the M-VAVE FM-1
(after Igor Vasiliev's NoInputMixer), with eight channels where the FM-1 has six, all inside one track.
Nothing goes in: each channel's output is wired back into an input (its own, another channel's, a bus),
and the loops sing, scream, beat and click through the channel strips. Code: `src/lilliput.{h,c}` (the
engine), `src/lilliput_tables.h`, `src/granola_lilliput.cpp` (the cells, their steps, the draws).

The DSP is Lilliput's own, unchanged in kind: integer fixed point (Q15 samples), a sample at a time, the
buses read as they were a sample before; no float, no library. Each LILLIPUT track has its own instance
(about 330 KB: the limiters' and the slots' lines), made with the audio, never on its thread. A channel,
left to right: the input selector, NOISE (white, pink, red, crackle, Geiger, hum), the coupling capacitor,
GAIN (0 to +48 dB), the tube (12AX7 .. 300B, linear, saturated or a shaper), FOLD, the op-amp (TL072 ..
CA3140, its rails, slew and bandwidth) with the overload PROTECT that trips and cuts the loop, HIGH and
LOW (shelves or cuts), the middle filter (PEAK, NOTCH or BAND at FREQ), the brickwall limiter (its
look-ahead, LIMIT, is the loop's delay: its pitch), SEND 1 and SEND 2, LEVEL, its rack slot as an insert,
PAN into the mix bus. Two send buses feed the rack's send / return slots (23 effects: DELAY .. FREEZE),
whose returns come back on RETURN 1 and RETURN 2. Slot 9 is the output's insert. Each channel also moves
by itself: two LFOs and eight routes, drawn with the patch, never shown (Lilliput's motion).

What stays on the FM-1: its RHYTHM and DRUMS, its COMPRESSOR (GRANOLA's master COMP is there), its output
equaliser (the track's FILTER), SPACE (the master REVERB: a recipe's SPACE becomes the track's REVERB
send when a whole patch is drawn), USB and its screens.

**The track page.** The picture is the mixer: channels 1 to 4 in a rack on the left, 5 to 8 on the right,
each a module with a permanent frame in its colour (the chosen one thick, in the accent; grey when out of
the patch), its number, its meter (the fader's place marked on it), its input named small and its
insert's effect as a tag. Between the racks sits a patch bay: the buses (MIX L, MIX R, SEND 1, SEND 2,
RTN 1, RTN 2) as jacks, a column for each rack. Each channel's input is a lead in its colour, hanging a
little as a patch cable does: into a jack, back into its own door as a short loop (PRE or POST), or to
another channel (curving out and back within a rack; from the other rack it runs behind the bay). Leads
glow as their channel sounds; the chosen channel's shows even when it is silent. What a channel sends,
the slots and the output stay hidden.

| Control | LILLIPUT track page |
| --- | --- |
| SHIFT + UP / DOWN | The channel above / below in its rack (the ends hold) |
| SHIFT + LEFT / RIGHT | The left / right rack, the same row |
| UP / DOWN | Choose a cell |
| LEFT / RIGHT | Change it |
| X held | The selected channel drawn anew: input, voice, filters, sends, slot, motion, fader and pan |
| SHIFT + X held | A whole new patch, from any recipe |

The selected channel's ten cells, its colour along their tops (a bright tick on a bar where the sound
has the value now, moved by the channel's motion, the LFOs or the trim):

| Cell | What it does | A click |
| --- | --- | --- |
| INPUT | PRE, POST (itself, before / after its insert), MIX L, MIX R, SEND 1, SEND 2, RET 1, RET 2, NONE, CH 1 .. CH 8 (never itself) | the next |
| GAIN | The preamp, 0 to +48 dB: how hard the loop is driven | 1 % |
| LIMIT | The limiter's look-ahead, 90 us to 35 ms: the loop's delay, so its pitch | 0.5 % |
| FREQ | The middle filter's frequency, 30 Hz to 16 kHz | 1 % |
| MID | PEAK: -18 to +18 dB (its bar from the middle); NOTCH, BAND: its width (Q) | 1 % |
| PROTECT | The overload protection's threshold, x0.5 to x16 full scale: low, it trips and cuts the loop into bursts | 1 % |
| SEND 1, SEND 2 | OFF, -60 to +6 dB into the send buses | 1 % |
| LEVEL | OFF, -60 to +12 dB: the fader, and in no-input mixing the loop's gain too (a channel fed from the MIX or another channel sings when the faders around the loop add up past unity) | 1 dB, 0.2 dB from -5 dB up |
| PAN | L 100 .. R 100: where it sits in the MIX, and so how much of it comes back to the channels fed by MIX L or MIX R | 2 % |

LEVEL and PAN are where the playing happens, as on a real desk: a fader brought up past where its loop
starts to sing, or a channel panned towards the side a MIX-fed channel listens to, changes the whole web.

**The recipes** (Lilliput's 25 families: DRONE, WHISTLE, SIREN, CHIRP, STATIC, GEIGER, SWARM, BEATING,
PULSE, CAVERN, VOICES, BROKEN RADIO, SUBTERRANEAN, SCREAM, GLITCH, TIDES, CHOIR, ENGINE, INSECTS, ORGAN,
MORSE, FURNACE, AURORA, SONAR, FREE). A recipe is an archetype, never a fixed patch: how its channels are
connected (alone, in a ring, through the MIX, through a send), how they are voiced, which effects it
reaches for, its space, how it moves. Lilliput's channel counts are scaled from six to eight. Every draw
sets the faders a little past where its loops start to sing and sets the main level from what it
expects. TRACK SETTINGS' RECIPE row: LEFT / RIGHT a patch of the next / previous recipe, ENTER another of
the same. Turning a track to LILLIPUT the first time draws one (from any recipe, WIDTH 50 %).

**The trim.** A patch just drawn, loaded or recalled is played into, as Lilliput does: for its first 2.4
seconds a channel whose fader is up and that is still silent has its GAIN raised 3 dB every 150 ms until
it sings; the output is heard (0.25 to 0.9 s, then again at 3.6 s) and its main level set near -16 dB,
its peaks under -4 dB; after that a guard lowers the main level a dB at a time while the output sits at
its ceiling. The trim moves offsets of its own: the cells never change under the player's hands. A
channel drawn alone (X held) is not trimmed again. Through GRANOLA a LILLIPUT track comes out about as
loud as a SYNTH track.

**Track settings.** SOURCE, RECIPE; TONE: FILTER, CUTOFF, RESONANCE (no TUNE, FINE or RING: it plays in
no key); MIX: PAN, WIDTH (the sides x0 to x2: 50 % is Lilliput's own image, 0 mono), DELAY and REVERB
sends; FADE IN and FADE OUT. The track's LEVEL is in the MIXER (the cells are the channels'). OCTAVE does
not apply (SHIFT + UP / DOWN choose channels).

**The LFOs.** On a LILLIPUT track the MOD MATRIX's first nine destinations move every channel at once
(Lilliput's MACRO ALL): GAIN, LIMIT, FREQ, MID, PROTECT, SEND 1, SEND 2, NOISE, FOLD, a route of 100 moving
half the travel each way; PAN, WIDTH, CUTOFF, RESONANCE and the sends are the track's, as on any track. A
cell an LFO moves carries the small wave by its name.

PLAY starts the mixer; STOP fades it out over FADE OUT and then it waits, its loops held as they were,
until PLAY again. Snapshots and sessions hold SOURCE, the patch whole and its seed (a LILLIPUT patch is
kept while the track plays a SAMPLE or a SYNTH, for a return to it); a patch recalled or loaded is
played into anew. Older builds pass the new lines over.

## PERFORMANCE

B held (build 120) turns PERFORMANCE on: a PERF label appears beside LB on the waveform (in its place
when LIFEBLOOD is off). From then on anything may change, as Elektra's performance mode allows: values,
LFOs switched off and on, X held and SHIFT + X held, MODE, the MIXER, OCTAVE, the key, the effects, the
OUTBOX, LIFEBLOOD, even a snapshot recalled. B held again turns it off and the machine returns to how it
was when PERF began: every track (its sound, sample or SYNTH, MODE, LFOs, MIXER, OCTAVE, FADEs), the
key, the effects, the OUTBOX, LIFEBLOOD and its network, the snapshot in use. A SYNTH renders again if
its sound or the key had changed. Not undone: the transport (what plays keeps playing, the playheads go
on where they are) and the SNAPSHOTS bank (a snapshot stored during PERF keeps what it took, which is
how a performance is kept). A session saved during PERF is saved as it was before PERF. Loading a
session ends PERF with nothing to restore; leaving GRANOLA ends it, undone. PERF is never saved.
B tapped still opens TRACK SETTINGS (on release).

## FADE IN and FADE OUT

TRACK SETTINGS' FADE tab. FADE IN is how long a track takes to rise to its level when PLAY starts it;
FADE OUT how long it takes to fall to silence when PLAY stops it. Each runs from OFF through 50 ms to a
minute (LEFT / RIGHT a step, SHIFT four). The rise and the fall are curved (the gain is the square of
the time gone), so material enters and leaves gently. While fading out the track keeps playing (its
playhead moves, grains and MANGLER go on) until it is silent. PLAY again mid-fade turns it round from
where it is, with no jump. With FADE OUT at OFF a stopped track stops at once and its grains ring out,
as before. Sessions and snapshots keep both.

## Snapshots and sessions

A SNAPSHOT holds the whole machine as it was when it was stored (build 111). Every track: its sound
(the parameters, the LFOs and the matrix, TUNE, FINE, PAN, WIDTH, RING, the filter, the sends, LEVEL),
its SOURCE and sample or SYNTH (ENGINE, recipe, sound and line), MODE and the mangle, MIN LOOP,
OCTAVE, MUTE and SOLO. Then the key, the master DELAY, REVERB and COMPRESSOR, the OUTBOX routing,
whether LIFEBLOOD is on, and LIFEBLOOD's network with its settings (TEMPO, PATH, CHARACTER, NODES,
GROWTH, MIX, COMP and EQ). Only the transport is left out: recalling one never starts or stops a
track. It moves the playheads to their stored POSITION, loads the samples that differ (the old one
plays until the new one is in), renders again a SYNTH whose sound, line or key changed, and sends
LIFEBLOOD its network. 32 per session.

A session saved before build 111 kept only the sounds in its snapshots; those recall the sounds alone
and leave the rest as it is. Store them again to make them whole.

A SESSION (64 slots, `granola-session-slots/slot-NN.granola` beside the other banks, a text file)
holds the key, the master DELAY and REVERB, each track's sample (its path on the card) and sound,
the snapshots, and whether LIFEBLOOD is on. LIFEBLOOD's network, its snapshots and its settings are
saved beside it in `slot-NN.lifeblood` (LIFEBLOOD's own format). Loading a session loads its samples
one after another; a sample no longer on the card leaves its track empty and says so.

## DELAY and REVERB

The TRACKER's master delay and TAL reverb (`EffectBuses`). Each track sends to them after LEVEL and
PAN (DELAY 0 %, REVERB 25 % to start). The returns join the mix after LIFEBLOOD, so the network
processes the dry clouds and the spaces stay clean.

The picker (SAMPLE, ENTER) has two levels (build 116), the HARVESTER's own:
- **The folders.** The top folders under `AMALTHEA/SAMPLES` are tabs (MUSIC, VOICES, any of the owner's
  own; LEFT / RIGHT), and below them that group's folders, the HARVESTER's characters (MUSIC) and topics
  (VOICES), each with how many samples it holds (UP / DOWN; SHIFT by five). A group's own loose WAVs
  are a folder named for it. ENTER opens a folder.
- **A folder's samples.** Its name at the top; UP / DOWN move through them (SHIFT: by five), the
  highlighted one playing as soon as the cursor rests on it; LEFT / RIGHT go to the folder before or
  after. ENTER keeps the sample for the track; BACK returns to the folders, and BACK there (or B
  anywhere) to TRACK SETTINGS without changing it.
A track with a sample opens the picker straight in its folder, on it. Every time the picker opens,
the HARVESTER's samples still loose from before build 113 are first moved into their folders (as the
HARVESTER does when it starts or opens its LIBRARY), so GRANOLA sees the same folders whether or not
the HARVESTER was opened since; a track whose sample moved follows it.

Y opens LIFEBLOOD with the six tracks as its inputs. Here it is a plug-in: no USB at all (no capture,
no FM1 clock, the bottom port left as it is), and no sessions of its own, since it is saved with the
GRANOLA session. Its controls apply on its pages; bottom-middle opens its SNAPSHOTS, SHIFT +
bottom-middle its SETTINGS (GENERAL, COMP, EQ). BACK (L2) returns to the field and then to the
track. Once opened, the network keeps processing the tracks until GRANOLA is left. LIFEBLOOD's PLAY
bypasses the network.

## Parameters

| Parameter | Range |
| --- | --- |
| POSITION | the playhead, 0 to 100 % of the sample |
| SCAN | the playhead's travel while playing: backwards x2 .. still .. forwards x2 |
| SIZE | grain length, 5 ms to 1 s |
| DENSITY | 1 to 120 grains a second |
| SPRAY | grain starts scattered up to 2 s around the playhead (the lit part of the waveform) |
| SHAPE | SMOOTH, ROUND, FLAT, STRUCK, SHARP |
| HARMONY | share of grains moved to a consonant interval |
| BODY | the strings' share of the sound |
| TONE (SHIFT on BODY) | below centre a resonant low-pass closes (16 kHz to 150 Hz), above it a high-pass opens (60 Hz to 6 kHz); the steps near the centre already count |
| PITCH | the grains' transposition, a semitone a click (SHIFT: an octave), -24 to +24, on top of TUNE and FINE |
| LEVEL | the track's level (SHIFT: PAN, the same as TRACK SETTINGS' PAN) |

Four LFOs per track, on the LFO page (A). The LFOS tab sets each one's SHAPE (OFF, SINE, TRIANGLE,
RAMP UP, RAMP DOWN, SQUARE, STEPS, DRIFT), RATE (0.03 to 4.5 Hz) and PHASE, with its picture and a
mark riding at its value now: UP / DOWN through the rows, LEFT / RIGHT change (SHIFT: further). The
MATRIX tab is a grid, destinations down, the four LFOs across: the cursor moves with the cross,
ENTER edits the cell (LEFT / RIGHT by 5, SHIFT by 25, -100 to +100), ENTER again stops. 100 moves a
destination half its travel each way; the cells of one destination add up. The destinations: the
cloud's parameters (POSITION, SCAN, SIZE, DENSITY, SPRAY, SHAPE, HARMONY, BODY, TONE), PAN, WIDTH,
CUTOFF, RESONANCE and the DELAY and REVERB sends; never LEVEL or PITCH. The die (UP from the first
row, then ENTER; or X held) rolls both tabs: two to four LFOs running, two to six routes, POSITION
at most 30. A bar an LFO moves shows a bright marker riding on it. A held switches the track's LFOs
off and on again (build 115): off, nothing moves and the page shows OFF, but the LFOs and routes stay,
editable, and come back as they were, each LFO from its PHASE. Only the die replaces them. Sessions and
snapshots keep the switch. Sessions from before the matrix
load with their two LFOs as LFO 1 and 2, each routed where it pointed.

## Recording

As in the TRACKER (docs/STUDIO.md): SHIFT + A arms the recorder, and a red frame and a pill at the
bottom show ARMED, REC and the time, or TAIL. The take starts when a track starts playing (at once if
one already plays) and, when the last track stops, keeps the tail until the output falls silent or the
TAIL LIMIT is reached; starting a track during the tail begins the next take. SHIFT + A again disarms,
ending a take at once. Takes go into the loaded STUDIO session, or RECORDINGS. The MIX is GRANOLA's
output as heard; with MIX + STEMS, each track with a sound gets its own stem, before LIFEBLOOD and the
master effects. Leaving GRANOLA disarms the recorder.

## OUTBOX 8

With an Elektron Outbox 8 connected, SESSION SETTINGS gains a fifth tab, OUTBOX. It routes each
track and the MIX to the Outbox's outputs. Every output carries the master DELAY, REVERB and
COMPRESSOR (build 112): the one return is shared among the tracks by their sends, so a track that sends
nothing comes out dry. LIFEBLOOD's OUT becomes six
lanes that follow the tracks' routing. See docs/OUTBOX8.md.
