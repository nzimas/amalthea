# GRANOLA

The sixth appliance: six granular tracks with a tuned BODY, adapted (not ported) from the owner's
Granola synthesizer (macOS, Ableton Move and MPC One versions). Code: `src/granola*.{hpp,cpp}`,
tests: `tests/granola_tests.cpp`, CPU: `tools/benchmark_granola.cpp`.

A blank session shows one track, as DRUMATIC shows one row. The **+** after the last track's tab adds the next
(F1 / F2 reach it on the TRACK page and in TRACK SETTINGS; ENTER adds the track, empty, and selects it), up to six,
after which the + is gone. The tracks not shown yet are empty and never play; SHIFT + PLAY starts only those shown,
and the MIXER has a fader for each of them. Snapshots, undo and sessions hold how many are shown. A session or a
snapshot saved before build 217 shows every track with a sound.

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
| F1 / F2 | Previous / next track; past the last, the + |
| ENTER on the + | One track more (up to six) |
| ENTER | Lock the chosen parameter, or free it: no draw touches it while locked (see Locks below). SHIFT + ENTER: the second parameter of its cell |
| ENTER (HUMUS) | The shown looper's LOOP footswitch; SHIFT + ENTER its STOP, SHIFT + FUNC + ENTER its CLEAR (SHIFT first: FUNC then SHIFT leaves), FUNC + ENTER a lock |
| PLAY | Start / stop this track (a triangle on its tab while it plays) |
| SHIFT + PLAY | Every track: stops them all if any plays, else starts them all |
| X held | A new cloud for this track (LEVEL, TUNE and FINE kept); on a MANGLER track, a new mangle; on a BALLSY track, a new box (and the balls thrown again); on a FUGITIVE track, a new fugue (the heads start the subject again); on a BRICKLAYER track, a new sequence (from its first step); on a LILLIPUT track, the selected channel drawn anew; on a WEASEL track, the chosen module (in its PATCH, the pins); on a HOLOS track, the chosen module's values; on an ATOMSMASH track, the panel's part from its family's recipes (on MAKE: Glitchscaper's GUIDED make); on a CHOWN track, the cursor placed anew; on a TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS or KNOSSOS track, the panel's part from its family's recipes; on a LUNA track, the section; on a THRIFTY track, the voice with its loop, or on SUPPLY the supply and the whole kit's rhythm |
| X tapped (BRICKLAYER) | Plays the key chosen on the keyboard, or the note chosen in the sequence. Nothing is changed |
| SHIFT + X held | (CORPUS) Another creature and a new line, locked parts kept. (SYNTH, METALBOX) A new sound, from any recipe, and a new line; the cloud kept. (LILLIPUT, WEASEL) A whole new patch, from any recipe. (HOLOS) A whole new synthesizer. (ATOMSMASH) A whole new channel, from any recipe. (CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS, KNOSSOS, LUNA, THRIFTY) A whole new patch, from any recipe |
| FUNC + X held | (FUNC: the rear right button.) A variation inside the recipe, on any track, whatever its MODE: HOLOS, WEASEL and LILLIPUT a new patch of the same recipe; the SYNTH (in GRAINS, BALLSY, FUGITIVE or BRICKLAYER) its sound and line (the box, the fugue or the sequence kept); a SAMPLE track its cloud or, MANGLER, its mangle. Each time it goes a different way and a different distance (on HOLOS always a sharp one); the popup names the recipe and says VARIATION. Also in TRACK SETTINGS. See Variations below |
| A | The LFO page (A again returns): LFOS and MATRIX tabs (F1 / F2), the die top right. On the page, X held draws only the tab shown (NEW LFOS, or NEW MATRIX, routed from the LFOs there); the die draws both |
| A held | The LFOs and their routes off, kept as they are; held again, on as they were (only the die replaces them). The LFO page shows OFF and draws them still |
| B | TRACK SETTINGS, in four tabs, five on a CORPUS track (SHIFT + F1 / F2 between them; F1 / F2 alone still choose the track). SOURCE: SOURCE (SAMPLE / SYNTH / LILLIPUT / WEASEL / HOLOS / ATOMSMASH / CHOWN / TESTY / CIRCUITS / GARDEN / AUDREY / LYRA / HUMUS / KNOSSOS / METALBOX / CORPUS / LUNA / THRIFTY), ENGINE (a SYNTH track: HYBRID / RINGS / FIBER / ANIMA / RUSSOLO / OBRADOR and VAULT's machines), FAMILY (VAULT's machines), SAMPLE (the picker) or SYNTH (the recipe), MODE (GRAINS / MANGLER on a SAMPLE track, GRAINS / BALLSY / FUGITIVE / BRICKLAYER on a SYNTH, METALBOX or CORPUS track), CREATURE and CURATION (CORPUS), MIN LOOP (MANGLER), INPUT A and INPUT B (TESTY, CIRCUITS), INPUT (GARDEN, AUDREY, LYRA), INPUT 1, INPUT 2, SAMPLE 1 and SAMPLE 2 (HUMUS). TONE: TUNE, FINE, RING (not MANGLER), FILTER (OFF, LOW PASS, HIGH PASS, BAND PASS, NOTCH), CUTOFF (20 Hz to 20 kHz), RESONANCE. MIX: LEVEL, PAN, WIDTH, DELAY and REVERB sends. FADE: FADE IN and FADE OUT. PARENTS (CORPUS): each part's sample and its lock |
| B held | PERFORMANCE on / off (on the track page, in TRACK SETTINGS or on the LFO page; see below) |
| Y | LIFEBLOOD over the six tracks |
| Bottom-middle | SNAPSHOTS: the cross picks a slot, a tap loads, a hold stores |
| SHIFT + bottom-middle | SESSIONS: a tap loads, a hold saves; ENTER opens the SESSION SETTINGS. The + above the slots (UP from the top row), ENTER: a new, blank session, as after a restart. Leaving GRANOLA and coming back also starts blank |
| SHIFT + the cross | (LILLIPUT) Choose a channel: UP / DOWN within its rack, LEFT / RIGHT the other rack, the same row (see LILLIPUT). (WEASEL) Choose a module (see WEASEL). (HOLOS) Move along the rack, LEFT / RIGHT along a row, UP / DOWN the other row (see HOLOS). (ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN, LYRA, HUMUS) LEFT / RIGHT: the panel. (AUDREY, KNOSSOS, LUNA) The section that way on the panel. (THRIFTY) LEFT / RIGHT the SUPPLY or a voice, UP / DOWN the line of controls |
| SHIFT + UP / DOWN | OCTAVE (not on a LILLIPUT, WEASEL, HOLOS, AUDREY, KNOSSOS, LUNA or THRIFTY track): the track an octave up or down (−3 .. +3), whatever it plays (SAMPLE, MANGLER, SYNTH: the whole line), at once. A large overlay shows the arrow and the octave; the track's tab keeps a small badge (+1, −2) while it is moved. Sessions and snapshots keep it. |
| FUNC + bottom-middle | MIXER: a fader per track, opened on the track last shown. LEFT / RIGHT choose the track, UP / DOWN move its LEVEL (SHIFT ten times further); CANCEL, BACK or the gesture again returns. No MUTE, no SOLO, no edit. TRACK SETTINGS' MIX tab has the same LEVEL. Sessions saved with a track muted or soloed (up to build 196) load with every track heard |
| SHIFT + A | The STUDIO recorder, armed / disarmed, as in the TRACKER (see below) |
| FUNC then SHIFT | Leave, with the save prompt |

### Locks

ENTER on a parameter locks it: its cell turns blue and shows a padlock. No draw touches it, whether X, SHIFT + X, FUNC + X,
a RECIPE chosen in TRACK SETTINGS, new LFOs or a click of the right stick. LFO routes to it stay as they were, and no new one
is drawn. ENTER again frees it. By hand it still turns.

- SHIFT + ENTER locks the second parameter of a cell (WIDTH, TONE, PAN). A small padlock shows on the cell.
- HOLOS: a locked knob holds its module. A draw that would replace that module leaves it in place.
- KNOSSOS lights and HUMUS footswitches are played with ENTER, so FUNC + ENTER locks there. KNOSSOS buttons are not locked.
- THRIFTY: HITS locked holds the voice's whole loop, and ROTATE its STEPS.
- WEASEL: in the PATCH, ENTER locks a pin.
- FUGITIVE: each head has its own locks.
- BRICKLAYER: ENTER lays and takes out notes, so FUNC + ENTER on the notes or the keyboard locks the sequence as a whole.
- A locked POSITION also keeps the playhead where it is when X is held.

Where ENTER had other work on the track page, FUNC + ENTER does it now: WEASEL's PATCH, another HOLOS module, the next shape
of an ATOMSMASH envelope, the next step of a switch. Each track keeps its locks, a set for each SOURCE. Sessions, snapshots
and undo hold them.

The banks work as in the TRACKER and LIFEBLOOD. SESSION SETTINGS has four tabs (F1 / F2): KEY
(ROOT, SCALE), DELAY (TIME, FEEDBACK, TONE, LEVEL), REVERB (DECAY, PREDELAY, WIDTH, LOW, HIGH,
LEVEL), COMP (COMPRESSOR ON / OFF, PROFILE, THRESHOLD, RATIO, ATTACK, RELEASE, MAKEUP: on the dry mix
before the DELAY and REVERB returns, off by default; [COMPRESSOR.md](COMPRESSOR.md)).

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

## FUGITIVE

A SYNTH track's third play mode (build 125; TRACK SETTINGS, MODE: GRAINS, BALLSY or FUGITIVE). It is
FUGITIVE, the fugue machine of the owner's VASCULAR (`Core/Sources/VascularCore/Melody/Fugue.swift` in
vascular-ios), brought down to one track. In VASCULAR each voice of the fugue plays a different node; here
up to four playheads walk the same subject on one track and play its SYNTH live, as BALLSY does. Code:
`src/granola_fugitive.{hpp,cpp}`; the subject and the values are in `granola.cpp`.

- **The subject** is an arpeggio: a chord of the key (TRIAD, SEVENTH, NINTH, SIXTH, SUS 2, SUS 4, QUARTAL,
  POWER) built on one of its degrees (ROOT, I to VII), spread over SPAN octaves with the top note added,
  then broken in a pattern (BROKEN: UP, DOWN, UP-DOWN, DOWN-UP, CONVERGE, DIVERGE, PEDAL, LEAP). It steps at
  RESOLUTION (1/4, 1/8, 1/8 T, 1/16, 1/16 T, 1/32) at the session's TEMPO (since build 292; before it, at the
  recipe's), PARLIAMENT's in a seat; each note sounds for GATE of its step.
- **The heads** (HEADS: one to four) each walk it their own way: DIRECTION (FORWARD, REVERSE, PENDULUM,
  RANDOM), SPEED (x1/32, x1/16, x1/8, x1/4, x1/2, x1, x2, x4 of the subject's pace: x1 at 1/16 is
  sixteenths), TRANSPOSE (an answer in the key, a 7th down to an
  octave up, counted in degrees so it never leaves the key), OCTAVE (two down to two up).
- **Each head's ornaments** are chances, VASCULAR's: RATCHET (a step struck two to four times), LOOP (the
  last two or three notes again), ORNAMENT (a grace note from the degree above or below; steps of a 1/16
  or longer), ECHO (one or two dotted repeats, softer each time). The first note of the subject is accented.
- **The cycle**: every eight bars (16 with a head at x1/8, 32 at x1/16, 64 at x1/32, or it would never get past
  its first notes) the heads meet at the top of the subject and play the same bars again (each head has its own random stream, seeded the same each time round). A head left out by HEADS
  walks on in silence, so letting it in joins it in step.

Every note is a degree of the session's key, the ornaments' too; the subject sits an octave under the
recipe's register (REGISTER moves it, as VASCULAR's does: the chord's span and the heads' octaves stack up),
and OCTAVE and TUNE move the whole track. Each head added is a little quieter, and a slow ceiling brings a
crowd of ratchets and echoes back to a track's level.

| Cell | What it does |
| --- | --- |
| HEAD | Which head the cells show: 1 to 4. Drawn as the four heads in their colours, the chosen one ringed, the resting ones hollow. |
| HEADS (SHIFT on HEAD) | How many play, 1 to 4 |
| DIRECTION | The head's way through the subject. Drawn as an arrow. |
| CHORD (SHIFT on DIRECTION) | The subject's chord |
| SPEED | The head's pace, x1/32 to x4 |
| RESOLUTION (SHIFT on SPEED) | The subject's step, 1/4 to 1/32 |
| TRANSPOSE | The head's answer in the key (its bar grows from UNISON in the middle) |
| BROKEN (SHIFT on TRANSPOSE) | The subject's pattern |
| OCTAVE | The head's octave |
| ROOT (SHIFT on OCTAVE) | The degree the chord is built on, shown with its note in the key (V E) |
| RATCHET, LOOP, ORNAMENT, ECHO | The head's ornaments, OFF to 100 % |
| SPAN (SHIFT on RATCHET) | 1 to 3 octaves |
| REGISTER (SHIFT on LOOP) | LOW, MIDDLE, HIGH, TOP |
| GATE (SHIFT on ORNAMENT) | 10 to 100 % of a step |
| LEVEL (SHIFT: PAN) | As in GRAINS |

A head's own cells carry a strip in its colour along their top. X held draws a new fugue, VASCULAR's way:
a subject (mostly a triad or a seventh over two octaves, up or up and down, in eighths or sixteenths), two to
four heads, the first leading the subject as written with few ornaments, the others answering it (reversed
or swinging back, half or twice as fast, at the fifth or the fourth) with more; HEAD, LEVEL and REGISTER
stay. Switching a track to FUGITIVE the first time draws one. BODY, TONE and RING are the cloud's: a FUGITIVE
track has none. On the LFO page the first nine destinations move every head at once: GATE, RATCHET, LOOP,
ORNAMENT, ECHO, SPEED, TRANSPOSE, OCTAVE, DIRECTION (the stepped ones a step at a time). PLAY starts the
heads at the top of the subject; STOP lets every note go and the instrument rings out, as BALLSY's.

The track page draws the subject as a row of notes in playing order, high notes high (the key's roots
lighter), each lit in the colour of the head that plays it; each head is a line through the subject with
its tab above and a disc on its note, sliding from note to note as it walks (the chosen head's ringed).

Snapshots and sessions hold MODE, the subject, every head and the seed (build 125 adds them to the lines
older builds read; an older session loads with FUGITIVE off at its defaults). A session from before build 292
loads with its RESOLUTION, and SPEEDs of x1/3, x2/3, x1.5 and x3 at the nearest x1/4, x1/2, x2 and x4. A blank
session starts at 76 BPM.

## BRICKLAYER

A SYNTH track's fourth play mode (build 292; TRACK SETTINGS, MODE). It is TONITOR's BRICKLAYER
(`firmware/src/bricks.c` in tonitor-smk37): a sequence laid a note at a time, playing the track's SYNTH live as
BALLSY and FUGITIVE do. Code: `src/granola_bricks.{hpp,cpp}`.

- **The notes,** up to 32, are kept as steps of the scale and an octave, so they follow ROOT and SCALE. They play in
  the order they were added, spread over LENGTH steps as evenly as can be (three over eight: steps 1, 4 and 7). LENGTH
  is never shorter than the number of notes, and grows as notes are added.
- **The steps** are a division of the session's TEMPO, or PARLIAMENT's in a seat: RESOLUTION, times SPEED.
- **The page** has three areas, and UP and DOWN go round them. The hand starts on the keyboard.

| Area | Buttons |
| --- | --- |
| The notes, top | LEFT / RIGHT choose a note, or CLEAR after the last. ENTER takes the note out; on CLEAR, all of them |
| The keyboard | Two octaves and the root above them, only keys in scale, roots numbered. LEFT / RIGHT a key, past an end the next octave (six in all); SHIFT + LEFT / RIGHT an octave. ENTER adds the key to the end. A mark shows keys already in the sequence, and keys light while they sound |
| The cells | UP / DOWN choose, LEFT / RIGHT change, ENTER locks |

X tapped plays the chosen key or note, also while the track is stopped. FUNC + ENTER on the notes or the keyboard locks
the notes. SHIFT + UP / DOWN is still the track's OCTAVE.

| Cell | What it does |
| --- | --- |
| LENGTH | 1 to 32 steps |
| SPEED | x1/32 to x4 |
| RESOLUTION | 1/4 to 1/32, as FUGITIVE's |
| DIRECTION | FORWARD, REVERSE, PENDULUM, RANDOM |
| CLIMB | After each run the whole sequence moves a step of the scale DOWN or UP, and starts over after an octave |
| HARMONY | How often a note becomes a third, a fifth or a triad |
| VARIATION | Levels and lengths spread, ghost notes on empty steps, notes struck two to four times, echoes, the last steps repeated, and now and then a rest, a rush or a drag |
| STUTTER | How often the sequence wanders: a step again, the one before, or one skipped |
| GATE | 10 to 100 % of a step |
| LEVEL (SHIFT: PAN) | As in GRAINS |

TONITOR's rate is free and its VARIATION bends the pace in milliseconds. Here rests, rushes and drags last whole steps, so
the sequence always comes back onto the beat; and STUTTER, a switch there, is an amount.

A track switched to BRICKLAYER the first time is empty. X held draws a sequence of three to nine notes. The MOD MATRIX's
first nine destinations are the first nine cells. BODY, TONE and RING are the cloud's: a BRICKLAYER track has none. PLAY
starts from the first step; STOP lets every note go. Snapshots, sessions and undo hold the notes, the values and MODE;
older sessions load with BRICKLAYER off and empty.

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
equaliser (the track's FILTER), SPACE (the master REVERB; until build 203 a recipe's SPACE became the track's
REVERB send, now no draw writes a send), USB and its screens.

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
| FUNC + X held | A variation of the patch, in its recipe (see Variations) |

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
no key); MIX: LEVEL, PAN, WIDTH (the sides x0 to x2: 50 % is Lilliput's own image, 0 mono), DELAY and REVERB
sends; FADE IN and FADE OUT. The track's LEVEL is in the MIXER too (the cells are the channels'). OCTAVE does
not apply (SHIFT + UP / DOWN choose channels).

**The LFOs.** On a LILLIPUT track the MOD MATRIX's first nine destinations move every channel at once
(Lilliput's MACRO ALL): GAIN, LIMIT, FREQ, MID, PROTECT, SEND 1, SEND 2, NOISE, FOLD, a route of 100 moving
half the travel each way; PAN, WIDTH, CUTOFF, RESONANCE and the sends are the track's, as on any track. A
cell an LFO moves carries the small wave by its name.

PLAY starts the mixer; STOP takes it out of the mix and the sends (over FADE OUT, or 25 ms), its send effects
ring out, and then it waits, its loops held as they were, until PLAY again. Snapshots and sessions hold SOURCE, the patch whole and its seed (a LILLIPUT patch is
kept while the track plays a SAMPLE or a SYNTH, for a return to it); a patch recalled or loaded is
played into anew. Older builds pass the new lines over.

## WEASEL

SOURCE's fourth choice (build 124): a West Coast voice in the spirit of a Buchla Music Easel, bent towards
acousmatic work: tape, splices, chance and space rather than keyboard notes. Eight modules, always connected
the same way (normalled), and a pin matrix, in the manner of an EMS Synthi, that says what moves what. Code:
`src/weasel.{h,c}` (the engine), `src/granola_weasel.cpp` (the cells, their steps, the draws).

The DSP is written for it: floating point, a sample at a time, nothing from any library, not even
`<math.h>` (its own sine, exponential and square-root tables). The pins are read a sample late, as in VCV
Rack, so any source may move any destination, feedback included. Each WEASEL track has its own instance
(about 750 KB: its own 8-second tape and the space's lines), made with the audio, never on its thread. On
the Mac six WEASEL tracks cost a little less than six LILLIPUT tracks.

**The modules.**

| Module | What it is |
| --- | --- |
| PRINCIPAL | The complex oscillator: WAVE morphs sine, triangle, saw, square (band-limited); phase-modulated (FM) and ring-modulated (RING) by the MODULATOR; TIMBRE drives it into the FOLDER (SOFT, HARD, or BUCHLA's five uneven cells), SYMMETRY offsets it. The folder is antialiased by its antiderivative. PITCH (±24 semitones), FINE, GLIDE, LEVEL |
| MODULATOR | A second oscillator: LOW (an LFO), HIGH (locked to a RATIO of the PRINCIPAL: 1:4 .. 5:1, √2, e, π, with DETUNE) or FREE (5 Hz to 2 kHz). Its WAVE and LEVEL; NOISE (its colour, white to red) and BREATH (the noise into GATE 1) |
| GATES | Two low-pass gates. Each is a vactrol model (quick to open, slow and slower to close, as the cell's light fades) driving a 2-pole filter (LOW PASS), a VCA, or BOTH; OPEN, RESPONSE, COLOUR (its resonance). GATE 1 hears the PRINCIPAL and the breath; GATE 2 one of five inputs (MODULATOR, NOISE, REELS, PRINCIPAL, RING); BALANCE mixes them |
| REELS | Tape. TAPE: SAMPLE (the track's sample, chosen with TAPE in TRACK SETTINGS) or SELF (the voice's own 8-second loop, written as it plays, overdubbed by RECORD; RECORD 0 freezes it). Up to four HEADS, each a pair of overlapping splices read at any SPEED either way (±4x, still at the centre), from POSITION, each SPLICE long, SCATTER-ed; SPREAD tunes the heads apart. LEVEL brings the reels into the mix |
| ENVELOPES | Two function generators: ATTACK, DECAY, CURVE; ONCE or CYCLE; FIRE by the PULSE, every second or fourth pulse, by CHANCE, or NONE |
| RANDOM | The source of uncertainty: on the PULSE or its own RATE, a STEPPED value (SPREAD, BIAS, LEVELS: any, or 2 .. 8 steps) and a SMOOTH one (SLEW). Its MEMORY (2 .. 16 values) is REPEAT-ed by chance (déjà vu). CHANCE is the odds that fires a CHANCE envelope; four misses in a row, and the next is a hit |
| SEQUENCER | The pulser (RATE, JITTER) and five STEPS (STEPS: how many play), over a RANGE (2 semitones to 3 octaves), FREE or IN KEY (the session's key) |
| SPACE | Three tuned combs (RESONATE, TUNE, RING, CHORD: UNISON, FIFTH, OCTAVES, BELL), SMEAR (a four-stage diffusion), ORBIT and DEPTH (the sound circling: pan, distance and Doppler), LEVEL |

**The pins.** Ten sources (MODULATOR, ENV 1, ENV 2, SMOOTH, STEPPED, SEQUENCE, PULSE, NOISE, FOLLOW: the
reels' envelope, and PRINCIPAL) and twelve destinations (PITCH, FM, TIMBRE, SYMMETRY, MOD RATE, GATE 1,
GATE 2, SPEED, POSITION, SPLICE, SMEAR, PULSE RATE), each pin -100 .. 100. SEQUENCE, STEPPED, SMOOTH, PULSE
and FOLLOW on PITCH glide with GLIDE; the rest move it at once.

**The track page.** The picture is the panel: the eight modules as tiles, four across and two down, each a
live picture of what it does (the PRINCIPAL's folded wave as the patch has it; the MODULATOR's wave and
where it is; the two vactrols lit as they open; the tape with its heads moving on it, each a splice long;
the two envelopes filled to where they are; RANDOM's memory as bars, the newest bright; the five steps, the
one playing bright; the orbit with the sound on it). A tile's frame brightens as its module works. Each
module's inputs are jacks on its top edge, lit in the colour of the strongest source patched in; its outputs
are jacks on its bottom edge, lit while they are patched. The leads are drawn for the chosen module only
(its ins and its outs), hanging between the jacks, with a dark edge so they read over the pictures. Below
the tiles: PLAY, the recipe's name, LB and PERF.

| Control | WEASEL track page |
| --- | --- |
| SHIFT + UP / DOWN | The top / bottom row of modules |
| SHIFT + LEFT / RIGHT | The module to the left / right (the ends hold) |
| UP / DOWN | Choose a cell of the chosen module |
| LEFT / RIGHT | Change it: a continuous value 2 % a click, a choice one at a time (to its ends) |
| X held | The chosen module drawn anew, in the recipe's manner |
| SHIFT + X held | A whole new patch, from any recipe |
| FUNC + X held | A variation of the patch, in its recipe (see Variations) |
| FUNC + ENTER | The PATCH (FUNC + ENTER again or BACK closes it) |
| ENTER | Lock the cell, or free it |

The chosen module's cells (up to ten), its colour along their tops: the name, a bar (from the middle for
PITCH, FINE, DETUNE, SYMMETRY, BALANCE, SPEED, the CURVEs, BIAS and TUNE) and the value, or a choice written
large. A cell an LFO moves carries the small wave by its name.

**The PATCH.** One source at a time, as large tiles: the source's name across the top in its module's
colour (ten squares show which of the ten), its twelve destinations beneath, each with its amount (a bar
from the middle, the number, OFF). The panel above draws that source's leads, the chosen one thicker.

| Control | PATCH |
| --- | --- |
| SHIFT + LEFT / RIGHT | The previous / next source |
| UP / DOWN | Choose a destination |
| LEFT / RIGHT | Its amount, 5 a click (-100 .. 100) |
| X held | The pins drawn anew, in the recipe's manner |
| ENTER | Lock the pin, or free it |
| FUNC + ENTER, BACK | Close it |

FUNC + ENTER opens it on a source of the chosen module where it has one (ENVELOPES: ENV 1).

**The recipes** (37: BONGO EASEL, FOLD DRONE, VACTROL RAIN, TAPE GHOST, SPLICE MACHINE, LOCOMOTIVE, BELL
GARDEN, SINE CHOIR, SHORTWAVE, GRANITE, INSECTS, WIND ORGAN, PULSE BASS, RITUAL, FROZEN REEL, REVERSE BLOOM,
DOPPLER, GLASS, MOTOR, BROKEN RADIO, DEEP FIELD, MARBLE RUN, GEYSER, CLOCKWORK, SEA, METAL SHEET, VOICE DUST,
PENDULUM, THUNDER, CICADA, DRIP, MACHINE HALL, LULLABY, FEEDBACK TAPE, SONAR, CONCRETE, FREE). A recipe is
never a fixed patch, as LILLIPUT's are not: for each module it names the archetypes it may draw from (the
PRINCIPAL: PURE, FOLDED, BELL, BUZZ, RING, SUB, HIGH, QUIET; the GATES: PLUCK, BONGO, SWELL, OPEN, STUTTER,
TAPE, NOISE; the REELS: OFF, LOOP, CRAWL, CUTS, REVERSE, CLOUD, CHOIR, ACCRUE, ECHO; and so on for each),
each archetype a set of ranges; then its gestures, pins it patches with a probability and an amount (ENV 1
into GATE 1, the SEQUENCE into PITCH, FOLLOW into SMEAR ...), then a few chaos pins. A last pass makes every
draw playable: a gate that is heard but never opens gets an envelope into it, an envelope that is patched
always fires, a chance envelope fires at least about once a second and a half, a pulse-fired one at least
every three seconds or so, a SELF tape that is heard records. A module drawn alone (X held) or the pins
(X held in the PATCH) are drawn in the recipe's manner and pass the same check. TRACK SETTINGS' RECIPE row:
LEFT / RIGHT a patch of the next / previous recipe, ENTER another of the same. Turning a track to WEASEL the
first time draws one (from any recipe). A draw leaves the track's REVERB send as it is.

**The level.** A patch just drawn, loaded or recalled is played into: its first pulse fires at once, its
first chance is taken, and its output is heard for 1.2 seconds (again, up to four times, while it is
silent); its level is set near -20 dB RMS (x0.1 .. x6), its peaks never past -3 dB. After that a ceiling
brings it down slowly (never up) when it grows more than 6 dB past that: a tape that accrues, a bloom. A
soft clip guards the end. Through GRANOLA a WEASEL track comes out about as loud as a LILLIPUT or SYNTH track.

**Track settings.** SOURCE, RECIPE, TAPE (the picker: the sample the REELS read when their TAPE is SAMPLE;
WEASEL keeps its recipe's name); TONE: TUNE (the whole voice),
FILTER, CUTOFF, RESONANCE (no FINE or RING); MIX: LEVEL, PAN, WIDTH (the sides x0 to x2), DELAY and REVERB sends;
FADE IN and FADE OUT. The track's LEVEL is in the MIXER too. The PRINCIPAL plays from MIDI note 48 plus the session's
root and TUNE; the SEQUENCER and the combs follow the session's key.

**The LFOs.** On a WEASEL track the MOD MATRIX's first nine destinations are its macros: TIMBRE, FM,
SYMMETRY, MOD RATE, GATE 1, GATE 2, SPEED, POSITION, SMEAR, a route of 100 moving half the travel each way
(as a pin of 50). The rest are the track's, as on any track.

PLAY starts the voice; STOP lets the voice and the reels go (over 30 ms, or FADE OUT), its space rings out,
and then it waits, as it was, until PLAY again (its tiles at rest). Snapshots and sessions hold SOURCE, the patch whole and its seed (a WEASEL patch is kept
while the track plays another SOURCE, for a return to it) and the TAPE's path; a patch recalled or loaded
is played into anew. Older builds pass the new lines over.

## HOLOS

SOURCE's fifth choice (build 127): a whole synthesizer put together on the spot from the pieces of every other
engine in Amalthea, after the holos node of VASCULAR (`vascular-ios/Core/Sources/VascularCore/Holos.swift`).
Each draw builds a new instrument: what plays it, what sounds, what crosses it, how it is shaped, which
processors it goes through and how they are wired, and what moves what. The recipes decide the character:
dark, gnarly, glassy, mechanical, drifting. Code: `src/holos.{hpp,cpp}` (the modules, their knobs, the recipes
and the draws), `src/holos_dsp.cpp` (the sound), `src/granola_holos.cpp` (the track's glue).

**The rack.** Two rows of Eurorack-style modules in a case, each module a panel of its own width (HP) and
colour, with screws, a lamp that lights as it works, knobs that turn as they are moved, and jacks.

| Row | Place | What may sit there |
| --- | --- | --- |
| Sound | SEQ | DRONE (a held note that changes degree, wanders, retriggers), LINE (a VASCULAR melody, as the SYNTH's line), TURING (a Turing-machine register: LENGTH, MUTATE, RANGE, DENSITY), EUCLID (STEPS, HITS, ROTATE, WALK, ACCENT), CHANCE (DENSITY, RANGE, REPEAT). All in the session's key, with RATE (30 to 200 BPM), OCTAVE, GATE and GLIDE |
| Sound | VOICE | COMPLEX (WEASEL's complex oscillator: WAVE, TIMBRE, RATIO, FOLD and its FOLDER), OPERATOR (a 4-OP pair: RATIO, INDEX, FEEDBACK, DECAY, INHARM, STACK), SWARM (HIVE's swarm: WAVE, SPREAD, ANIMATE, VOICES, NOISE), STRING (a FIBER-like string: DAMP, BRIGHT, BOW, POSITION, STRETCH), MODAL (a struck body: MATERIAL STRING / BAR / PLATE / BELL, STRUCTURE, BRIGHT, DAMP, POSITION, HARDNESS), RUMORE (RUSSOLO's intonarumori: COLOUR, RESON, CRACKLE, GEAR, HOWL, GRIT), NO-INPUT (LILLIPUT's feedback loop: GAIN, FREQ, Q, LIMIT, CROSS, DRIFT), or ENGINE: one of the SYNTH's own engines (HYBRID, RINGS, FIBER, ANIMA, RUSSOLO, OBRADOR) with one of its recipes, played live |
| Sound | PARTNER | (CROSSED only) a second, continuous voice crossing the first by RING, AMP, PHASE or FILTER, with DETUNE and CROSS |
| Sound | VCA | ATTACK, DECAY, SUSTAIN, RELEASE (up to 4 and 8 seconds), VELOCITY, DRIVE, COLOUR |
| Sound | A B C | One to three processors. Colour: LPG, FILTER (four modes, ENV, KEY), LADDER, FOLDER, COMB (tuned to a degree of the key), BODY, DECIMATE. Motion: TAPE (a tempo-synced tape echo with WOW), ENSEMBLE, or one of the native effects (the master-effect bank's, by name, with its own knobs and MIX). Space: DIFFUSE. Each has a MIX |
| Sound | OUT | LEVEL (±6 dB), WIDTH, LOOP (FEEDBACK), BALANCE (SPLIT), TILT, DRIVE |
| Control | MOD 1-4 | Up to four modulators: LFO (six SHAPEs, SKEW), FUNCTION (RISE, FALL, CURVE; on the GATE, every 2nd or 4th, CYCLE or by CHANCE), UNCERTAIN (a stepped random with SLEW, a LOOP of 2 to 16 and a CHANCE of change), LORENZ (the attractor, an AXIS), FOLLOWER (the voice's envelope), BOUNCE (a ball falling: GRAVITY, DAMP, kicked on the GATE, the bar or every four bars). Each has a DEPTH and a TARGET: any knob of the rack that may move |
| Control | MACROS | Nine faders: each moves one knob over a window of its travel, as VASCULAR's holos sliders do |
| Control | SCOPE | The output, drawn as it plays |

**The layouts.** CHAIN (A, B, C one after another), CROSSED (as CHAIN, with the PARTNER crossing the voice),
FEEDBACK (B fed back into A through OUT's LOOP, a red lead round the loop; DC-blocked and soft-clipped) and SPLIT
(the VCA into A and B side by side, BALANCE between them, then C). The leads on the sound row show the wiring:
pitch and gate from the SEQ, the voice into the VCA, the stages in their order. A modulator's lead runs from
its jack to the knob it moves (ringed in its colour); one that moves a knob of the other row ends at the rail
with an arrow. A knob a macro reaches carries an accent dot; a knob moved from where it is set shows its set
place as an accent tick.

**The track page.** One row of the rack at a time, scrolled to keep the chosen module in view (its frame in
the accent colour); two lamps on the top rail say which row. Below: PLAY, the recipe's name, and the chosen
module's knobs as cells (up to ten): the name, a bar (from the middle for centred ones) and the value, or a
choice written large. On MACROS the cells are the nine macros (the knob and the module each moves), on SCOPE
what the rack is (its voice, its stages and its layout).

| Control | HOLOS track page |
| --- | --- |
| SHIFT + LEFT / RIGHT | The module to the left / right along the row (the ends hold) |
| SHIFT + UP / DOWN | The other row: the module nearest the same place |
| UP / DOWN | Choose a knob of the chosen module |
| LEFT / RIGHT | Turn it (SHIFT: five times as far); a choice steps one at a time. On a modulator's TARGET: its lead to the next / previous knob |
| X held | The chosen module's values drawn anew, in the recipe's manner (on MACROS: the macros) |
| ENTER | Lock the knob, or free it; its module stays with it |
| FUNC + ENTER | Another module of its kind in its place (another voice, another processor of its role, another modulator) |
| SHIFT + X held | A whole new synthesizer, from any recipe |
| FUNC + X held | A variation of it, in its recipe (see Variations) |

**The recipes** (30: OBSIDIAN, GNASH, CATHEDRAL, RUST, INSECT, TIDAL, FURNACE, GLASS, MYCELIUM, SIGNAL,
PENDULUM, ORBITER, SCRAPYARD, LANTERN, MOLTEN, CIRCUIT, HOLLOW, VESPER, SPLINTER, TALON, AURORA, SEDIMENT,
MECHANISM, WRAITH, STATIC, ORACLE, TOTEM, SPECTRE, MAGMA, FILAMENT). A recipe is never a fixed patch: it
weighs the layouts, names the voices (and partners and engines) it may take, the SEQs and the line's style,
the pools its colour and motion stages are drawn from, how harsh a native effect may be and how likely, how
likely a space is, its tempo and register, how many modulators and of which kinds, its reverb, and how dark it
leans. A last pass makes every draw playable: the gate opens, the voice is heard, a feedback loop is held
below runaway, and the native effects are bounded in cost (at most one destructive one). TRACK SETTINGS'
RECIPE row: LEFT / RIGHT a synthesizer of the next / previous recipe, ENTER another of the same. Turning a
track to HOLOS the first time draws one (from any recipe). A draw leaves the track's REVERB send as it is.

**Structure and values.** Changing what the rack is made of (a swap, a new draw, a layout, an ENGINE's
recipe, a SEQ's line) builds a new rack off the audio thread; it takes over with a short crossfade. Turning
a knob changes the running rack at once.

**The level.** A rack just built, loaded or recalled finds its level quickly (2.5 seconds), then slowly:
up gently, down at once, so a burst after a rest is not raised into the ceiling. A soft ceiling guards the end.
Through GRANOLA a HOLOS track comes out about as loud as a WEASEL or SYNTH track.

**Track settings.** SOURCE, RECIPE; TONE: TUNE, FILTER, CUTOFF, RESONANCE; MIX: LEVEL, PAN, WIDTH, DELAY and
REVERB sends; FADE IN and FADE OUT. The voice plays in the session's key and root, with TUNE and OCTAVE.

**The LFOs.** On a HOLOS track the MOD MATRIX's first nine destinations are its MACROS (named in the matrix
by the knob and module each moves). A route of 100 swings its knob over the macro's whole window each way (a
third of the knob's travel at least), and the knob is drawn turning with it, its fader in MACROS too. The rest are the track's, as on any track.

PLAY starts the SEQ from its start; STOP ends the notes and every tail rings out as it would (the VCA's
release, the echoes, springs and rooms); once silent the rack falls quiet, emptied, until PLAY again. A tail
that never dies is let go after 20 s. Snapshots and sessions hold SOURCE, the rack whole and its seed (a HOLOS is kept
while the track plays another SOURCE, for a return to it); a rack recalled or loaded is built and played
into anew. Older builds pass the new lines over.

## ATOMSMASH

SOURCE's sixth choice (build 179): our recreation of one channel of Glitchscaper, a Euclidean glitch generator in
two layers, without its echo and reverb (the track's DELAY and REVERB sends can take their place; a draw
leaves them as they are). It plays at the
session's TEMPO (SESSION SETTINGS, KEY tab, 10–300 BPM; PARLIAMENT's in a seat), every ATOMSMASH track on one clock.
The whole of it (the rings and envelopes on top, four panels of cells, MAKE, the 207 factory channels as RECIPES,
the macros the MOD MATRIX reaches, what was measured against the original): docs/ATOMSMASH.md. Its 199 recipes
come in 27 families (Glitchscaper's factory presets); new patches and variations always come from them.

## Variations

FUNC (the rear right button) + X held varies what the track plays inside its recipe (build 128). It sits
beside X held (a module, a channel, the cloud) and SHIFT + X held (a whole new patch, any recipe). Each
variation draws the same recipe anew, then moves the patch part of the way towards that draw, a different
distance each time: on HOLOS always far (three quarters of the way and more: a sharp turn, often a new shape);
elsewhere mostly a nudge, sometimes a turn, now and then nearly a new draw. The popup names the recipe and says
VARIATION.

| Source | What a variation moves |
| --- | --- |
| ATOMSMASH | A draw of a recipe of its family, the patch moved part of the way towards it |
| HOLOS | Always sharp. Every knob most of the way, a choice and a modulator's TARGET taken over by chance, macros re-routed; often a module swapped for another of its kind, or the whole shape (layout and stages) new |
| WEASEL | Every value part of the way, a choice by chance; two pins meet part of the way, a pin in one and not the other comes or goes by chance. Then made playable, as every draw is |
| LILLIPUT | Some channels drawn anew in the recipe's manner (one for a nudge, nearly all when sharp); the others' pan and tone nudged, their loops (where they sing) kept. Now and then, the sharper the likelier, a whole new patch of the recipe |
| SYNTH | The HYBRID's values part of the way (the rest of its sound kept unless sharp); the other engines' sound taken over by chance. The line's design part of the way, its engines, bars and register by chance. In BALLSY and FUGITIVE the box and the fugue stay; it is the instrument that varies |
| SAMPLE | The cloud part of the way to a new one (LEVEL, TUNE and FINE kept); on a MANGLER track, the mangle |

A variation keeps the recipe, the track's settings, its LFOs and its MOD MATRIX. Sessions and snapshots hold
the varied patch as any other.

## The right stick (Brick Pro, after build 199)

The right stick is a fifth modulator for the selected track, turned by hand. It moves only destinations of the
MOD MATRIX that no LFO moves, so it works on every SOURCE: through the first nine destinations it reaches the
cloud, SYNTH, MANGLER, BALLSY, FUGITIVE, BRICKLAYER and each source's macros, and below them PAN, WIDTH, CUTOFF, RESONANCE and
the DELAY and REVERB sends.

- Its click draws 3 to 10 targets among the free destinations, each with its own depth, some up and some down.
  POSITION moves at most 30, RESONANCE at most 50, the others up to 100. The turn starts from the middle, where
  the track's own values are. The popup says how many (NOTHING FREE when every destination has an LFO on it).
- SHIFT + click lets them go.
- Turned in a circle like a knob, it moves them: clockwise up, the other way down, and a turn and a half takes it
  from the middle to an end. There a target of 100 has moved its whole travel. The values glide (about 30 ms), so
  turning never steps. The popup shows the turn as a bar from the middle, left down and right up, and the targets
  as white squares beneath it.
- FUNC held: all tracks at once, every track with a SOURCE (a sample, the SYNTH or an engine); empty tracks are left
  alone. FUNC + click draws each track its own targets, FUNC + SHIFT + click lets all of them go, and FUNC + turning
  turns every track by the same amount. The popup has a row for each track: its bar and its targets.
- It works with the LFOs switched off. An LFO given a route later, by hand or by a draw, takes that destination
  from the stick.
- It works on the track pages (CHOWN's too, after build 202), TRACK SETTINGS, the LFO and MATRIX pages and the
  MIXER; not in LIFEBLOOD.
- The MATRIX page shows its depths in a fifth column, S, in white, with the turn on top. A track page marks a
  value the stick moves with a small white square.
- A click is a step of the undo history; turning is not. Snapshots and sessions hold the targets and the turn. In
  PERFORMANCE they come back as they were when PERF ends, like everything else.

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
OCTAVE and PLAY. Then the key, the master DELAY, REVERB and COMPRESSOR, the OUTBOX routing,
whether LIFEBLOOD is on, and LIFEBLOOD's network with its settings (TEMPO, PATH, CHARACTER, NODES,
GROWTH, MIX, COMP and EQ). Recalling one starts and stops the tracks as they were (from build 131; a
snapshot saved earlier leaves PLAY alone). It moves the playheads to their stored POSITION, loads the samples that differ (the old one
plays until the new one is in), renders again a SYNTH whose sound, line or key changed, and sends
LIFEBLOOD its network. 64 per session.

A session saved before build 111 kept only the sounds in its snapshots; those recall the sounds alone
and leave the rest as it is. Store them again to make them whole.

A SESSION (64 slots, `granola-session-slots/slot-NN.granola` beside the other banks, a text file)
holds the key, the master DELAY and REVERB, each track's sample (its path on the card) and sound,
the snapshots, and whether LIFEBLOOD is on. LIFEBLOOD's network, its snapshots and its settings are
saved beside it in `slot-NN.lifeblood` (LIFEBLOOD's own format). Loading a session loads its samples
one after another; a sample no longer on the card leaves its track empty and says so.

## DELAY and REVERB

The TRACKER's master delay and the Biofield's reverb (`EffectBuses`, docs/REVERB.md). Each track sends to them after LEVEL and
PAN. The sends are the performer's alone (after build 203): a track starts with both at 0 %, and no draw or seed
of any SOURCE writes them, so a new patch has reverb only when its engine has its own. Until build 203 a track
started with REVERB at 25 %, and HOLOS, LILLIPUT, WEASEL and ATOMSMASH draws set the sends from their recipes. The returns join the mix after LIFEBLOOD, so the network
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
track. On the field, F1 also returns to the track (build 157); its light is amber there, and F2's is a dim white. Once opened, the network keeps processing the tracks until GRANOLA is left. LIFEBLOOD's PLAY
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

From build 189, SESSION SETTINGS ends with a SPEAKERS tab, the same as in every appliance. It lists the
BRICK, an Outbox 8 and Bluetooth speakers, each output on a channel. Each track's MIX tab ends with OUT,
the channels it plays on. Every channel carries the master DELAY, REVERB and COMPRESSOR (build 112): the
one return is shared among the tracks by their sends, so a track that sends nothing comes out dry.
LIFEBLOOD's OUT becomes six lanes that follow the tracks' OUTs. See docs/SPEAKERS.md and docs/OUTBOX8.md.
(Builds 100 to 188 had an OUTBOX tab instead; its routing is not carried over.)

## CHOWN

Our recreation of Stria: one pad of short FM notes over a pitch grid, with Stria's effects (after build 202; it had
two channels, CH1 and CH2, before). 203 recipes of its own in eight families; draws and variations move their tone a
long way. On the Brick Pro the left stick stays the DJ filter and the right the modulator, as on every track; SHIFT +
the left stick plays the pad. See docs/CHOWN.md.

## TESTY

Our recreation of Arguments: two signals joined by an arithmetic operation, bent by a function and filtered. INPUT A and
INPUT B (TRACK SETTINGS) choose what goes in: nothing (TESTY plays by itself), the track's SAMPLE or another track, which
can be turned down to nothing and still feed it. 86 recipes in nine families, made from the plug-in's factory presets. See docs/TESTY.md.

## CIRCUITS

Two preamplifier circuits played by touch: six fingers join their inner points through the skin, and they feed back into
themselves. With nothing fed it sings, pulses and crackles by itself; INPUT A and INPUT B (TRACK SETTINGS) feed it the
track's SAMPLE or other tracks, as on a TESTY track, and the same touch becomes a processor. See docs/CIRCUITS.md.

## GARDEN

Twenty strings on four sprouts, played by two hands (PLUCK, STRUM, TAP, RUB, BOW, SCRAPE, KNOCK), heard through a contact
microphone under each sprout and three processors with seven programs each and their own clocks. INPUT (TRACK SETTINGS)
feeds the processors the track's SAMPLE or another track as well. On the Brick Pro, SHIFT + the left stick is a third
hand. 157 recipes in fourteen families. See docs/GARDEN.md.

## AUDREY

The Audrey II feedback drone, ported from its firmware: a string fed an inaudible noise, through a soft clipper, a low
pass, a high pass, a reverb and a short delay back into itself. Past unity round the loop it wakes and holds a drone;
after it a tape echo whose REPEATS go past unity too. The track page draws the instrument's panel. INPUT (TRACK SETTINGS)
sums the track's SAMPLE or another track into the loop. On the Brick Pro, SHIFT + the left stick bends FREQUENCY and
FEEDBACK, and its click flips the !! switch. 133 recipes in twelve families. See docs/AUDREY.md.

## LYRA

SOMA's LYRA-8 organismic synthesizer: eight voices in four pairs, each sounding while skin closes its sensor. How hard
a finger presses, where it lies across the two contacts and how many fingers are down change what each voice gets,
as every finger belongs to one body. The pairs modulate one another (or the HYPER LFO moves them), then the MOD DELAY's
two lines and the DISTORTION. Two hands play the sensors; on the Brick Pro, SHIFT + the left stick is the player's own
finger, and its click latches it. The track page draws the instrument's face in black. INPUT (TRACK SETTINGS) feeds the
delay and distortion the track's SAMPLE or another track. 161 recipes in sixteen families. See docs/LYRA.md.

## HUMUS

drolo FX's Kanopi dual granular looper: two loopers of up to a minute each, fed by INPUT 1 and INPUT 2 (other tracks)
or holding SAMPLE 1 and SAMPLE 2. On the track page ENTER is the shown looper's LOOP footswitch (record, play, overdub),
SHIFT + ENTER its STOP and SHIFT + FUNC + ENTER its CLEAR (FUNC + ENTER locks the chosen parameter). Each looper has its speed (eight steps, backwards too), slice and one
of five effects (STRETCH, FILTER, LOFI, REVERB, PITCH); they can record each other, LINK and WAIT tie them together and
SYNC closes recordings on the beat. The loops are never saved. 74 recipes in fourteen families. See docs/HUMUS.md.

## KNOSSOS

Moog's Labyrinth: a sine VCO and a MOD VCO, a wavefolder and a filter side by side or in series, two decaying envelopes
and two generative sequencers of eight steps that CORRUPT rewrites as they play. The track page draws the instrument's
panel with its lights and its cables: the BITS panel flips steps, BUTTONS has BUFFER, RESET, BIT SHIFT and BIT FLIP, and
the three PATCH panels hold every input of the patch bay. It plays in GRANOLA's key; the instrument's sixteen quantizers
are there by hand. A snapshot holds the pattern as it was at that moment. On the Brick Pro, SHIFT + the left stick moves BLEND, FOLD and
CUTOFF. 125 recipes in fifteen families. See docs/KNOSSOS.md.

## PULL and TURN

Two ENGINEs of the SYNTH, after OBRADOR (build 276, `src/granola_heart.cpp`). 18 recipes each, and ENTER draws a recipe again a little otherwise.

- **PULL:** three swarms of sixteen oscillators that hear each other. Below a certain pull they slip past each other, above it they lock, and
  timbre lives at that edge. A leader in each swarm holds the note.
- **TURN:** eight numbers on a sphere. Signals turn it plane by plane, so nothing can blow up. HOLD draws it towards what it was one cycle of the
  note ago: between running wild and standing still, pitch stays while timbre moves.

They play as the other ENGINEs do: a line read by the cloud, or live from BALLSY, FUGITIVE and BRICKLAYER, with three voices at most.

## METALBOX

Tuned percussion after Korg's phase8: kalimba, glockenspiel, celesta, vibraphone, xylophone, marimba, tubular bells and what lies
between them, struck, or held by a coil. It plays as the SYNTH does, and looks like it: a line in the key under the cloud, BALLSY, FUGITIVE or BRICKLAYER by MODE. 151 recipes, some of which change while they ring. The SYNTH's patch waits
while METALBOX plays, and the other way round. See docs/METALBOX.md.

## CORPUS

Instruments bred out of the samples HARVESTER kept: attack of one with the body of another, one recording exciting another's resonances, a phrase
led by one and told in pieces of others, or rough cuts. 19 recipes. Breeding runs in the background, and the creature playing goes on until the next is
ready. CURATION ON offers the best three of several, OFF plays the first. FUNC + X draws one part anew, and PARENTS locks those to keep. It plays
as the SYNTH does, by the cloud, BALLSY, FUGITIVE or BRICKLAYER. A saved session keeps its creatures on the card, about 3.3 MB each. See docs/CORPUS.md.

## LUNA

Neutral Labs' Luna: five square oscillators, gates, counters, shift registers and a multiplexer, patched with cables into three low-pass gates and two
effects. The track page is VAULT's panel of it, worked by hand: ENTER on a socket takes a cable, arrows carry it, ENTER plugs it in. 109 recipes in nine
families; RECIPE goes through them. Clocks keep the session's tempo. It plays in its own SCALE and ROOT. On the Brick Pro, SHIFT + the left stick moves
CTL1 and CTL2 of its first effect.

## THRIFTY

DRUMATIC's eighth ENGINE on a track, whole: KICK, HAT, SNARE, BLIP and BASS, each with a loop of its own, all fed by one weak supply. A heavy kick leaves
less for the next hat, so rhythm shapes the sound of the kit. The track page is its panel: SHIFT + LEFT / RIGHT the SUPPLY or a voice, UP / DOWN its
controls, LEFT / RIGHT turn. It keeps the session's tempo (CLOCK: half to double), and BASS and BLIP its key; TUNE moves the whole kit. 45 recipes in
eight families; RECIPE goes through them, KITS first.

- X held: the voice chosen, sound and loop. On SUPPLY, the supply and the whole kit's rhythm, with the sounds kept.
- FUNC + X held: a variation. A far one moves the rhythm too.
- MOD MATRIX: THRIFT, TANK, SPREAD, GATE, POKE, TILT, MELT, COLOUR, THIRST. No pitch among them.
- On the Brick Pro, SHIFT + the left stick: across THRIFT (right: the supply starves), up and down GATE. Its click strikes the voice chosen.

Sessions keep it in `thrifty t` and `snapthrifty s t` lines. See docs/DRUMATIC.md, THRIFTY. Code: `src/granola_thrifty.{hpp,cpp}`, the panel shared
with DRUMATIC in `src/thrifty_ui.cpp`; tests: `tests/granola_thrifty_tests.cpp`.

## VAULT's machines

ENGINEs of the SYNTH, after OBRADOR: CS-80, ARP 2600 and whatever else VAULT's shelf holds, but for LUNA, a SOURCE of its own. The list is VAULT's. They play as the other ENGINEs
do. MODE chooses:

- **GRAINS:** a line in the key, rendered once through the machine, then read by the cloud. While it plays it costs what any cloud costs.
- **BALLSY, FUGITIVE, BRICKLAYER:** the machine itself, played live by balls, by a fugue or by a sequence.

TRACK SETTINGS has ENGINE, FAMILY and SYNTH (the recipe), in the order of VAULT's browser. FAMILY: LEFT / RIGHT the next family, ENTER another recipe of the same.
SYNTH: LEFT / RIGHT the next one, to the letter; ENTER draws it again, a little moved. SHIFT + X held: any recipe of that machine and a new line.
FUNC + X held: a variation of sound and line. The machine's panel is in VAULT; here its controls are not on the page.

A recipe's family decides the kind of line: pads, drones, basses, bells, leads, plucks. Notes are held until a slow sound has risen, and a
sound that is silent in its register is played an octave or two higher. Each machine's patch waits while another ENGINE or SOURCE plays. Snapshots, sessions and
undo hold every control of the tone, and the patches that wait.

ACXEL's TUNING at KEY follows the session's ROOT and SCALE. It needs no file (docs/ACXEL.md). GENDYN's strands and leaps follow them too (docs/GENDYN.md). STEAMPIPE needs no file either.

**Cost.** Of a Mac core, played live: CS-80 0.8% at most, ACXEL 0.9%, Synclavier 0.9%, ARP 2600 2.5%, Biofield 3.7%, Fizmo 4%, JD-990 5.4%. On the Brick it is not measured yet. Live, Biofield keeps
to six voices; when all live machines together take 45% of the time, new notes are refused until there is room. Six tracks of GRAINS have no such limit.
