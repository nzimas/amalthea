# ARSONIST

A metal band in an appliance (black metal, doom, sludge, industrial, krautrock / space rock, post-metal, post-punk; or
ANY of them at once): eight tracks, each one
a band member (an ENGINE, or OFF), with generators primed for the genre, pedal boards per track, and
DRUMATIC/GRANOLA-style randomisers once a seed is drawn.

Status: build 156. The research, decisions and plan (from build 148) follow
the controls.

## Pages

- **BAND** (home): the style, tempo and play state, the song strip (each section as wide as it plays, the one playing
  lit), and eight plates (4 × 2), one per member: its engine's picture, the part it plays in this riff, a level meter.
- **TRACK** (Y): the member up close. Guitars and bass: the fretboard, lit where the strings ring, over the
  pedalboard (six stompboxes), the amp head and the cabinet. DRUMS: the kit. OBRADOR, HIVE, ORCHESTRA: their panel,
  then (synths) six pedals. Below: the unit's knobs as dials, the chosen one's name and value large.
- **TRACK SETTINGS** (B), in two tabs (SHIFT + F1 / F2, as in GRANOLA; UP / DOWN stay in the tab): **PLAY** and
  **MIX** (LEVEL, PAN, WIDTH, DELAY SEND, REVERB SEND). PLAY: ENGINE, PLAY MODE (OBRADOR and HIVE: LINEAR, or GRANULAR: GRANOLA's cloud of grains read
  from the last seconds the engine played, with a **GRAINS** panel after its VOICE on the TRACK page: POSITION, SIZE,
  DENSITY, SPRAY, SHAPE, HARMONY, PITCH, DRY), TIGHT, DYNAMICS, MUTE (palm-mute depth), DOUBLE (two rhythm guitarists, L and R),
  LEVEL, PAN, WIDTH, DELAY SEND, REVERB SEND (to the master DELAY and REVERB; seeds leave both at 0).
- **SONG** (A), the main view: the song built part by part (up to 16 parts). A row is a part: TYPE (BLAST, HAMMER,
  SKANK, PUNK, DOUBLE BASS, GALLOP, WALTZ, HALF TIME, SWELL, SPIRAL, MOTORIK, SLUDGE, DOOM, DIRGE, STOMP, MACHINE,
  INTRO; repeats named INTRO B, INTRO C ...), TIMES, THEN
  (NONE, FILL, BREAK, ALONE, CRASH), TEMPO. Eight marks under the type show the tracks playing in it. A new session's
  song is one INTRO (the drums and bass usually waiting; about two intros in five bring the drums in on an intro groove, sometimes with the bass). The **+** (top right) asks NEW or DUPLICATE, then shows the
  part's lineup: the eight tracks, each IN or OUT. The **−** (left of the +; F1) asks DELETE or KEEP for the part
  chosen. A track keeps its instrument and sound for the whole song; a part
  chooses which tracks play.
- **SNAPSHOTS** (bottom-middle): sixty-four (eight rows of eight), each the part looping and the whole sound (members, rigs, mix, key) as it
  was. Recalled, it comes in at the next bar and its part loops; the song's arrangement is left as it is
  (snapshots are not the song).
- **Where the song plays** (build 153): it starts only on the SONG page. Every other page loops one part: the one chosen
  on the SONG (or the snapshot recalled). Leaving the SONG stopped, the part chosen there loops. Leaving it while the
  song PLAYS (after build 181, owner), the song plays on, untouched: the BAND shows the part playing and follows it as
  the song moves on; STOP there keeps the part it stopped in. A snapshot recalled still loops its own part.
- **SESSIONS** (SHIFT + bottom-middle), **SESSION SETTINGS** (ENTER there), in tabs (F1 / F2; UP / DOWN a row,
  LEFT / RIGHT change it): **STYLE** (GENRE, then the STYLE within it), **KEY** (ROOT, SCALE: any of the 38;
  X held draws a random key that suits the genre), **SONG** (TUNING, TEMPO, SONG END, MASTER), **DELAY** (TIME,
  FEEDBACK, TONE, LEVEL) and **REVERB** (DECAY, PREDELAY, WIDTH, LOW, HIGH, LEVEL), the master effects as GRANOLA
  and DRUMATIC have them (build 150), **SPEAKERS** (build 189, docs/SPEAKERS.md), **CREDITS** (ENTER).
  Each member's MIX tab ends with OUT, the channels it plays on.
- **MIXER** (FUNC + bottom-middle): LEVEL, MUTE, SOLO per member.

## Controls

| Control | What it does |
|---------|--------------|
| PLAY | starts or stops: on the SONG page the song, from the part chosen; on any other page the part chosen there, looping |
| BAND: X held | a new part for the member in the part's type, always clearly different (drums: another kick pattern, cymbal, ghost notes; a feel drawn with SHIFT + B held is kept, with its pace) |
| BAND: SHIFT + X held | a new sound for the member: its rig, kit or synth patch |
| TRACK: X held, SHIFT + X held | any genre, style and part, with a sound for it; new notes in the same three (GENRE, STYLE and PART of a member, below) |
| FUNC + X held | a variation of the member's part: the riff stays recognisable |
| F1 / F2 | the previous or next member |
| BAND: SHIFT + ENTER | the chosen member in or out of the part playing (or chosen on the SONG): its plate shows WAITING |
| Y | TRACK, and back to the BAND |
| B | TRACK SETTINGS |
| A | SONG (on the TRACK page: the LFOS) |
| TRACK: SHIFT + LEFT / RIGHT | the unit (a pedal, the amp, the cabinet, the engine's panel) |
| TRACK: UP / DOWN, LEFT / RIGHT | the knob, and turning it (SHIFT: coarse) |
| TRACK: ENTER | a pedal on or off |
| TRACK: SHIFT + B held | the unit drawn anew (its kind and knobs) |
| TRACK: SHIFT + UP / DOWN | PART: the next or previous TYPE the member can play (drums: the next feel in the SONG's TYPE order, at its own pace), whatever the song's part is |
| TRACK: SHIFT + A held | another PART of the member's genre and style (drums: any feel); a SHIFT + A tap still records |
| TRACK: A | the member's **LFOS** (A again, BACK or CANCEL: the TRACK page) |
| TRACK / LFOS: A held | the member's LFOS off and on, kept as they are (NO LFOS when it has none) |
| LFOS: F1 / F2 | LFOS (four: SHAPE, RATE, PHASE) or MATRIX (each destination's depth per LFO) |
| LFOS: UP / DOWN, LEFT / RIGHT | the row (above the first: the die) and its value (SHIFT: further); MATRIX: LEFT / RIGHT the LFO, ENTER edits the cell |
| LFOS: ENTER on the die | LFOS and routes drawn anew |
| LFOS: X held | the tab shown drawn anew (LFOS: the shapes and rates; MATRIX: the routes) |
| BAND: SHIFT + B held | a new part of any kind for the member, in the part playing; the other members untouched. Drums can draw any feel at its own pace (0.5x, 2x or 4x the part's tempo: BLAST 2X over a slow intro) |
| SONG: UP / DOWN | the part |
| SONG: SHIFT + UP / DOWN | the part's TYPE: drawn anew in it, at the tempo proposed for the type |
| SONG: SHIFT + LEFT / RIGHT | the column (#, TYPE, TIMES, THEN, TEMPO); LEFT / RIGHT change it (TEMPO: FUNC by ten; TIMES below 1 removes the part) |
| SONG: # column, LEFT / RIGHT | the part moved up / down the song |
| SONG: ENTER | the part's lineup: arrows a track, ENTER IN or OUT, SHIFT + LEFT / RIGHT its engine, X held its part; B or CANCEL closes |
| SONG: F2, or UP from the first part | the **+**: ENTER, then NEW (a part after the one chosen) or DUPLICATE (a copy of it, extended on its own) |
| SONG: F1 | the **−**: ENTER, then DELETE (the part chosen goes; never the last one) or KEEP |
| SONG: X held | the part anew in its type (a new tempo proposed) |
| SONG: FUNC + X held | the part's parts anew over its chords |
| SONG: SHIFT + X held | a whole song in the style (parts, arrangement, sounds) |
| SNAPSHOTS: hold | the part looping and the whole sound kept |
| SNAPSHOTS: tap, or ENTER | recalled (at the next bar while playing); its part loops; the song is left alone |
| TRACK (GRANULAR): SHIFT + B held on GRAINS | the cloud drawn anew as the genre likes it |
| SESSIONS: tap / hold | load / save; the **+** (UP from the top row), ENTER: a new blank session |
| SHIFT + A | arms the STUDIO recorder (eight stems, one a member) |

Leaving ARSONIST and coming back, or restarting, always gives a new blank session (one INTRO in a random style,
its band and a random key).

## GENRE, STYLE and PART of a member

Every member has a GENRE, a STYLE and a PART of its own, whatever its engine: in ARSONIST by itself and in a seat of PARLIAMENT
or ORCHESTRA. They are the first three knobs of its TRACK page: on RIFF for guitars and bass (a panel of their own, before the
pedals), VOICE for synths, SECTION for ORCHESTRA, KIT for drums.

| Control | What it does |
|---------|--------------|
| GENRE, STYLE, PART: LEFT / RIGHT | the next one; the part is drawn anew in it, the other two stay (another GENRE starts at its first STYLE) |
| SHIFT + UP / DOWN | PART, the next or previous, from any panel |
| X held | any genre and style, a part of it, a sound for it (LFOS and sends stay) |
| SHIFT + X held | new notes: GENRE, STYLE and PART stay |
| SHIFT + A held | another PART: GENRE and STYLE stay |
| SHIFT + B held on RIFF | any genre, style and part; the rig stays |
| the seat itself (chamber): X held | another instrument, any genre |
| the seat itself (chamber): SHIFT + A held | another PART in its genre and style (drums: another pattern in their PART) |

- **Drums' PART is a feel** (BLAST, DOOM, MOTORIK...), drawn from all 26. Any other member's is a kind of part. Draws take it from the style's recipe
  (its weights, with a feel the style plays); the PART knob offers all the engine can play.
- **Chords.** A member alone in playing notes gets chords of its style, over the loop's bars and key. Beside others it keeps the loop's.
- **Rhythm guitar changed:** HARMONY, OCTAVE and FOLLOW of other members follow it. Nothing else of theirs is touched.
- **What recipes do not have.** LEAD: PISTON and RUST have OCTAVE alone, which needs a rhythm guitar; without one X passes over them and SHIFT + A
  says NOTHING FOR LEAD. BASS: one recipe for black metal, doom and sludge; industrial has FOLLOW and ROOTS, so ROOTS alone without a guitar.
  ORCHESTRA: it has no ACID, PULSE, NOISE, TWIRL or SEQUENCE; it draws from the rest of the style's synth parts. VAP: its patch decides
  what it can draw (a lead patch: MELODY, or ONE FINGER in post-punk).
- **In a band,** a member starts in the session's STYLE. A GENRE or STYLE of its own stays with it: every later draw of its part or sound, a part's new
  TYPE and new parts are in it, and BAND shows its name. Only the part playing is drawn anew when it is chosen; other parts of the song keep their
  notes until they are drawn again. The part's TYPE is kept when the style plays it. Choosing the session's STYLE makes it follow the session again.
- **The session is untouched:** its GENRE and STYLE, the key, the chords, the other members. SESSION SETTINGS' GENRE and STYLE, and a whole new song, draw a new band.
- **Saved:** `style` and the part's kind, as always, and one mark (`own`) for a style of its own beside the session's, written only where there is one.
  Older sessions open unchanged.

`arsMemberAnew`, `arsMemberIn`, `arsMemberAnyPart`, `arsMemberPattern` and `arsMemberKnob...` (arsonist_gen) are the one set for all engines.
Tests: `tests/arsonist_seat_tests.cpp`.

## LFOS (build 163)

Each member has four LFOs, as GRANOLA and DRUMATIC have them: a SHAPE (OFF, SINE, TRIANGLE, RAMP UP, RAMP DOWN,
SQUARE, STEPS, DRIFT), a RATE that is a division of the part's tempo (12 divisions, 1/16 to 4 bars), a PHASE, and a matrix
of depths (-100 .. +100 %) onto the member's own destinations. They live in the member, so sessions, snapshots and
PARLIAMENT seats keep them. A new member has none; drawing a new sound (SHIFT + X) clears them; drawing a part or a
pedal keeps them. Nothing draws LFOs except the die and X held on the LFOS page.

**Never pitch.** No destination changes a note's pitch: no tune, detune, ratio, glide or the cloud's PITCH.

| Member | Destinations |
|--------|--------------|
| guitars, bass | the pedals' tone knobs (never their level), the amp (GAIN, DRIVE, BASS, MIDDLE, TREBLE, PRESENCE), the cabinet (MIX, LOW CUT, HIGH CUT), PAN, WIDTH (doubled), DELAY SEND, REVERB SEND |
| DRUMS, FM DRUMS, ORCHESTRA | ROOM (drums), PAN, DELAY SEND, REVERB SEND: the effects only, never the samples |
| OBRADOR | CUTOFF, RESONANCE, MORPH, FILTER ENV, PW 1, PW 2, PWM, NOISE, DRIVE, its pedals, the sends |
| HIVE | FEEDBACK, MOD A, MOD B, MOD DECAY, XY, WAVE, ANIMATE, NOISE, BLEND, CUTOFF, RESONANCE, FILTER ENV, DECAY, RELEASE, DRIVE, its pedals, the sends |
| VAP | CUTOFF, SHAPE 1, SHAPE 2, PW 1, PW 2, MIX, NOISE, its pedals, the sends |
| GRANULAR | the cloud: POSITION, SIZE, DENSITY, SPRAY, GRAIN SHAPE, HARMONY, DRY (never PITCH), WIDTH |

The LFOs run from the beat, so they stay locked to the part's tempo. They are read once per audio callback
(256 frames); the sends and PAN glide between callbacks. The TRACK page marks a member with LFOs with a small wave top
right (dim while off), and a knob an LFO moves with a small wave over its dial.

## MODE: AUTOMATIC or MANUAL; CLOCK (build 156)

MODE is in SESSION SETTINGS, SONG tab, and is saved with the session.

**AUTOMATIC** works as before: the song is drawn and arranged part by part on the SONG page.

**MANUAL**: the song is an arrangement of SNAPSHOTS.
- The owner builds the machine layer by layer, saves snapshots, and optionally arranges them.
- A on the BAND page opens the **ARRANGER**. A again opens **PARTS**, the machine's own parts (the AUTOMATIC SONG
  page, looping like every page but the arranger). A again returns to the BAND.
- **Rows:** each row is a snapshot, with its TIMES and THEN. Its TEMPO is the snapshot's part's tempo, read-only.
  - SNAPSHOT column: LEFT and RIGHT step through the snapshots saved.
  - The # column (ORDER) moves rows.
  - ENTER loads the row's snapshot into the machine (its sound and its part) to work on.
- **Bar:**
  - + adds a row after the one chosen, holding the first saved snapshot not yet in the song.
  - - asks, then deletes the row.
  - COPY and PASTE copy a row; PASTE asks OVERWRITE first.
  - CLEAR ALL asks, then empties the song.
- **Playing:** PLAY on the arranger plays the song of snapshots from the row chosen. Each row plays its snapshot's
  whole machine: members, rig, style, tuning, key, DELAY and REVERB, and its own part at its own tempo.
- **How the sound changes:** the UI thread sends the next row's sound ahead (`arsonistFeed`, `arsPerformance`). The
  audio holds it (`trackSection`, `heldSection`) and swaps it in at the chunk where that row starts, so the new sound
  plays from the row's first note (tested to within one chunk).
- The song of snapshots is saved with the session (`plan` lines). Snapshots never carry it.

**CLOCK** (TRACK SETTINGS, both modes): a member's division or multiple of the part's tempo. The values are /4, /3,
/2, 2/3, x1, 3/2, x2, x3 and x4.
- The member's part runs on its own position: /2 spans two passes of the riff, and x2 plays twice in one.
- The part restarts with each new part of the song.
- Fills and crashes follow only x1 drums.
- Saved with the track, so each snapshot keeps its own.

## SONG: CLEAR ALL, COPY, PASTE (build 155)

The SONG page's top bar, left to right: CLEAR ALL (an eraser), COPY, PASTE, - and +. UP from the first part reaches
the +. LEFT and RIGHT move along the bar, and DOWN goes back to the parts.

- **COPY**: puts the part chosen on the clipboard as it is now: its riff with every track's part, its TIMES and THEN.
  The cursor goes back to the parts so a destination can be chosen.
- **PASTE**: asks OVERWRITE or KEEP, then replaces the part chosen with the copy.
  - If other rows play the same riff, the pasted row gets a riff of its own and they keep theirs.
  - PASTE is dim until something is copied.
- **CLEAR ALL**: asks CLEAR or KEEP, then leaves the song as one fresh INTRO, as in a blank session. The band, its
  sounds and the KEY are kept.
- Each action shows a brief notice.
- The clipboard isn't saved with the session.

## POST-METAL, POST-PUNK and ANY (build 154)

Two new genres, four styles each (saved by number, after PYRE):

- **POST-METAL** draws on math rock's rhythm: odd metres, polymetres and polyrhythms, every one of them a recipe.
  - **TIDE** is oceanic: clean arpeggios swell into walls over long builds, in 5/4 and 7/4.
  - **MONOLITH** is crushing: the toms' groove, chords left to ring, a slow peak.
  - **PRISM** is the most mathy: odd metres (7/8, 5/4, 11/8, 13/8...) with their groups accented.
  - **FRACTURE** is polymetric: riffs of five, seven or nine cycle over 4/4, with the kick following them.
- **POST-PUNK** covers cold wave and dark wave, early to mid 80s.
  - **GREY** drives: sixteenths on the hats, the bass up high carrying the tune.
  - **CRYPT** is gothic: floor toms instead of the snare, flanged arpeggios.
  - **STATIC** is cold wave: the drum machine, a synth sequence, pads.
  - **SPLINTER** is angular: scratched chords and silences.

New TYPES (feels), after MACHINE in the SONG's list:

- **MATH** is always in an odd metre. Kick and snare take turns on the groups' starts, and the cymbal accents them.
- **POLY** is the polymetre. The guitar riff is a cell of 5, 7 or 9 sixteenths (or 6, 10, 12, 14 or 18) that
  cycles over the bar. The bass doubles the cell, the kick follows its accents across the barline, and over the
  backbeat a bell (or floor tom) often plays a polyrhythm of its own every 3, 5 or 6 sixteenths.
- **CREST** is the peak: half time, a crash or china on the quarters, doubled kicks.
- **TRIBAL** is the toms' groove, the kick under the groups and a crack on the last.
- **BUILD** is the crescendo: the ride's quarters, then eighths, then the snare, then crashes, ending in a roll.
- **DRIVE** is post-punk's beat: sixteenth hats, the kick on the beats.
- **TOMS** swaps the snare for floor toms.
- **COLD** is the drum machine: dead-even eighths.

Metres:
- A part can be in any metre. A bar is BEATS × UNIT sixteenths, where the unit is a quarter (5/4, 7/4) or an
  eighth (7/8, 11/8).
- The groups are drawn from twos and threes and placed by the seed: 7/8 is 2+2+3, 3+2+2 or 2+3+2.
- MATH always gets an odd metre. In post-metal styles, CREST, TRIBAL and BUILD sometimes get one too.
- The SONG list and the BAND header show the metre whenever it isn't 4/4.

New parts:
- Guitars:
  - **MATH** plays the cell, in one of three ways: heavy (chords on the groups, mutes between), clean (the chord's
    tones ringing across the strings) or angular (dyads and dead notes).
  - **WALL**: chords struck on long groups and left to ring, sometimes with a tremolo at the end of the bar.
  - **CHIME**: a one-bar motif high on the neck, with an open string ringing.
  - **SCRATCH**: stabs and dead-note scratches on a Euclidean pattern.
  - Post-metal's second guitar plays a clean arpeggio an octave up; post-punk's plays a CHIME.
- Bass: **HIGH LINE** (a melody of eighths on the upper strings) and **OCTAVES** (root and octave, driving).
- Synth: **SEQUENCE**, cold wave's sixteenths over the root, octave and fifth.

Rigs:
- New **CHORUS** and **FLANGER** pedals (our own modulated delays) on the boards.
- Post-punk guitars are nearly clean (TWIN, AC-30, FENDER), chorused or flanged.
- Post-metal walls use a muff or fuzz into a big amp; its second guitar stays clean.

**ANY** is the last choice in both GENRE and STYLE (SESSION SETTINGS, STYLE tab):
- **GENRE: ANY** means every style of every genre. **STYLE: ANY** means every style of the session's genre.
- Each member is drawn in a style of its own: its sound, its rig and its parts. The BAND tiles and the member's
  page show that style.
- Each part's skeleton (type, metre, tempo, chords) is drawn in the style of one of the members.
- The KEY holds them all together.
- SHIFT + X on a member gives it a new style and draws its sound in it.

## GRANULAR (build 153)

OBRADOR and HIVE can play GRANULAR (TRACK SETTINGS: PLAY MODE). What the engine plays goes into a ring of the last
six seconds; what is heard is a cloud of grains read from it, with GRANOLA's curves and windows: POSITION (how far
back, NOW to 4 S AGO), SIZE (5 ms to 1 s), DENSITY (1 to 120 a second), SPRAY, SHAPE (SMOOTH to SHARP), HARMONY
(grains thrown over the key's consonant intervals), PITCH (±24 semitones), DRY (the engine heard as well). Grains
always end before what is being written, so the cloud trails the notes. New songs draw GRANULAR now and then in
every genre, each with its own cloud:

- **BLACK**: a frozen blizzard: long smooth grains strewn far back, fifths and octaves, now and then an octave up.
- **DOOM**: a slow fog: very long sparse grains far back, now and then an octave down.
- **SLUDGE**: a smear: medium flat grains, scattered, the dry note under it.
- **INDUSTRIAL**: machinery: short struck grains, dense, close to now, thrown up and down the keyboard.
- **KRAUT / SPACE**: a shimmer: medium round grains, dense, in harmony, an octave or a fifth up now and then.
- **POST-METAL** (build 154): a tide: long round grains swelling far behind the notes, octaves and fifths, the dry
  note under it.
- **POST-PUNK** (build 154): a cold chorus: short round grains near now, in tune, the dry note in front.

## Intros and any part (build 152)

- **Intro drums**: one of twelve grooves per intro, kept through it and getting louder toward its end: TRIBAL
  floor toms, the ride's BELL, a HEARTBEAT, a snare MARCH, cymbal SWELLS, HATS, HALF time, tom ROLLS, cross-stick
  RIMS, a snare BUILD, THUNDER (floor tom and kick, a china), a kick PULSE under a crash. A fill often leads into
  the next part.
- **Intro guitars**: ARPEGGIO, STRUM, TREMOLO, DRONE, PEDAL, OSTINATO, a slow MELODY or DISSONANT, weighted by
  genre. A second rhythm guitar doubles the first or layers its own part.
- **Arpeggios** (everywhere): eight picking patterns (up and down, up, down, broken, pinch, thumb, wide, a motif of
  its own) and eight rhythms (eighths, sixteenths, dotted eighths, 3-3-2, 2-1-1, 1-1-2, 4-2-2, a cell). Ringing or
  picked short.
- **Strums** (everywhere): the chord left ringing, or seven rhythms (halves, 3-3-2, charleston, quarters, a push
  before the bar...), sometimes with a muted scratch.
- **BAND (the tracks page): SHIFT + B held** draws a part of any kind for the member. Drums draw a feel and the pace nearest to it
  (0.5, 1, 2 or 4 times the part's tempo), written on the part's grid; FUNC + X variations keep that feel and
  pace. The pace is saved with the session.

## Genres, bands and the KEY (build 148)

**Eight members.** Each style draws its band from its own lineup recipes: some members are OFF (a dimmed plate;
any engine can still be chosen in TRACK SETTINGS). Industrial bands have no orchestra and at most one lead guitar;
krautrock bands have an organ and VAP arpeggios. Engines: RHYTHM, LEAD, BASS, DRUMS, ORCHESTRA, OBRADOR, HIVE, VAP,
**FM DRUMS** (the TRACKER's FM drum machine as its own member, with its own part: MACHINE or STOMP patterns,
its own version of the intro grooves) and **OFF**.

| Genre | Styles |
|-------|--------|
| BLACK METAL | HUNGER, FROST, NIGHTSIDE, ASHEN, MARCH, VOID, MIST |
| DOOM | FUNERAL, PYRE (stoner/psych doom, 60–100, organ, fuzz) |
| SLUDGE | MIRE |
| INDUSTRIAL | FOUNDRY, PISTON (95–135), RUST (120–170) |
| KRAUT / SPACE | MOTOR (115–150), ORBIT (100–150) |

**Changing GENRE or STYLE** keeps the song (its parts, order, tempi), re-voices the band for the new style and draws
every part again in its type; the parts' lineups go back to the default.

**The KEY** (ROOT and SCALE, as in TRACKER and GRANOLA) is what every part is drawn in. Changing it moves the drawn
parts into the new key: the riffs are kept, notes are moved by the root's step and snapped onto the new scale, and
guitars and bass are fingered again. A random key (X held on the KEY tab, and every blank session) draws a scale
weighted for the genre (black metal: minor, phrygian, harmonic minor, locrian ...; kraut: dorian, mixolydian,
minor pentatonic ...). Changing the TUNING keeps the riffs where they sit on the neck, so the KEY moves with it.

**Industrial** guitars play only CHUG, STACCATO (power chords locked to the kick, a fixed palm-mute pattern, machine
velocities) or DRONE, the second guitar doubling the first. The bass follows them; the drum kit is close-miked.
The electronics (build 149, after Nine Inch Nails, Skinny Puppy, Front Line Assembly, Haujobb) are quirky noises
more than arpeggios: a VAP NOISE member (STATIC, CLANK, ZAP, BABBLE) or a HIVE texture playing NOISE parts (a
two-bar motif of odd hits off the beat, 32nd pairs, a stutter into the next bar, now and then a squeal, wide
pitches), the FM DRUMS ornamenting with its odd sounds (clang, screech, comb hit, crunch) on the odd sixteenths,
electronic basses (acid, pulse), stabs, and a lush pad only in some parts. An arpeggio is rare (about 3% of the
synth parts). **Kraut / space rock** adds OSTINATO (an eighth-note cell over root,
fifth, octave and key steps) and the DRIFT type (a floating groove, long bars, one chord). Bass plays roots.
Each genre has its own level table for the members (`applyMix`).

Old sessions load: their mode becomes the scale, the key comes from the first riff, tracks 7 and 8 are OFF.

Later (owner, 2026-12-08): genre blends in SESSION SETTINGS, two genres with influence percentages
(e.g. 30% kraut, 70% black metal).

## Genres (build 147)

The part types and the session STYLE reach past Norwegian black metal. Every type can sit in any song; the style
steers the sounds, the tuning and which types a new part draws.

| Type | Genre | Tempo | What it plays |
|------|-------|-------|---------------|
| SLUDGE | sludge | 65–110 | swung riffs: a chord rung out, chugs, a bluesy lick with bends; the drums lay back |
| DIRGE | funeral doom | 40–65 | one or two chords over 4 or 8 bars, a crash and a floor tom, no fills |
| SPIRAL | psychedelic black metal | 140–220 | blasts under twirling arpeggios (VAP and synths) |
| MOTORIK | psychedelic / krautrock | 110–150 | a straight eighth-note pulse, guitars chugging on every eighth |
| SWELL | atmospheric black metal | 110–190 | blasts and double bass ridden on the cymbals, long chords, 4 or 8 bars |
| STOMP | industrial metal | 100–135 | a tonic chug locked to the kick; the FM DRUM machine joins the kit |
| MACHINE | industrial metal | 125–170 | 16th-note chugs, doubled kicks; the FM DRUM machine joins the kit |

| Style | Genre | Tuning | Sound |
|-------|-------|--------|-------|
| MIRE | sludge | C, B or D | muff and fuzz, dark and fat cabinets, fuzzed bass |
| VOID | psychedelic black metal | E, Eb or D | fuzz or DS-1 into a screamer, VAP arps |
| MIST | atmospheric black metal | E, Eb or D | boost and DS-1 |
| FUNERAL | funeral doom | B or C | overdrive into a muff, huge cabinets |
| FOUNDRY | industrial metal | D, B or C | a tight boost into the metal head, VAP basses and pulses, the FM kit |

**VAP** is the eighth engine: the TRACKER's virtual-analog voice with recipes written for the band. Basses: ACID,
SQUELCH, BEEF, REESE, SUB PULSE, GRIND. Arpeggios: TWIRL, GLASS, SPIRAL, BLIP. Leads: SEQ LEAD, TEAR. Pads: VOID PAD,
COLD SWEEP. Noises (build 149, industrial): STATIC, CLANK, ZAP, BABBLE. A VAP member plays what its recipe is for: acid lines with slides, twirling arpeggios in groups of 3, 5,
6 or 7, pulses locked to the industrial chug, pads. It goes through six synth pedals like the other synths.

**The FM DRUM machine** (the TRACKER's) is its own engine since build 148, FM DRUMS (see below).

## The packs

The samples live on the card in `AMALTHEA/ARSONIST/` (`$ARSONIST_PACKS` overrides), one `.arsn` file each:
`guitar`, `bass`, `crocell`, `naked`, `muldjord`, `choir`, `strings`, `brass`, `organ` (about 1.9 GB together).
`tools/arsonist/make_pack.py RAW OUT [names]` builds them from the downloaded libraries. A missing pack is named on
the BAND page; a missing kit falls back to one that is there. The CREDITS page carries the attributions.

## The mix

Each member passes through a leveller after its rig or synth: a gated, slow loudness estimate (rests and tails
ignored, so it never pumps; it learns a new sound in about a second) brings it to its engine's place, so a random
rig 30 dB hotter than the last keeps the band's balance. The places: the rhythm wall and the drums together, the lead
3 dB under, the bass 4, the orchestra 5, the synths 6. LEVEL then moves the member from there. The master: a low cut,
a compressor (SESSION SETTINGS, COMP; off by default since build 274, [COMPRESSOR.md](COMPRESSOR.md)), the DELAY and REVERB returns, a limiter. The DELAY and REVERB (GRANOLA's) are set in SESSION
SETTINGS and fed by each member's DELAY SEND and REVERB SEND. Seeds leave every send at 0 (owner, builds 149-150:
the songs had leaned on them far too much); the effects are only what the user dials in. With no member sending,
and the returns rung out for 30 s, the buses rest (no CPU).

**After STOP** nothing hums on (build 150): a rig unit whose input has been below -100 dB for 30 ms is faded out,
cleared and rests until a signal comes (the DS-1 model fell into an oscillation of its own after a signal, a
whistle that the amps turned into static); a mono VAP lets go of every note it holds; and the synths (OBRADOR,
HIVE, VAP) release and ring three seconds after STOP, then fade out over four (build 164). STOP never cuts a sound:
guitars and bass die away as strings let go (about a second), the orchestra lets go as a section (0.9 s), drums
ring out, and the DELAY and REVERB keep their natural tails.

## Sources that may ship (licences checked on the source pages)

### Drums

| Kit | Licence | Notes |
|-----|---------|-------|
| DrumGizmo CrocellKit 1.1 | CC-BY-4.0 | ~5.5 GB, 15 mics; sampled during a Danish metal band's album session; "a metal or rock kit". Primary candidate. |
| Wilkinson Naked Drums | CC-BY-4.0 | 1.3 GB FLAC; up to 5 velocity layers × 10 round robins; Jordison signature snare, two chinas. |
| DrumGizmo MuldjordKit 3 | CC-BY-4.0 (credit line required) | Tama Superstar, 16 channels; a few known sample defects. |
| DrumGizmo Aasimonster 2.1 | CC-BY-4.0 | Death metal kit; triggered kick too modern for 90s black metal; OH timing flams. |
| Karoryfer Big Rusty Drums | CC0 | No velocity/RR specs published. |

DrumGizmo kits store many single hits per instrument, each tagged with a power value. That gives continuous
velocity plus round robin, which is what blast beats need. The XML and multichannel WAV format is open, so we write
our own player and avoid the LGPL engine. Excluded: MT Power (EULA), SM Drums (no redistribution grant found),
Hydrogen and Freesound kits unless checked one by one.

### Guitar

No free, redistributable library combines a DI recording ready for high gain with palm mute, sustain and tremolo
articulations and many round robins.

- FreePats FSBS Electric Guitar **Direct**: CC0. A raw DI Fender bridge pickup recorded for amp sims. Articulations
  are undocumented, so it has to be downloaded and inspected.
- Karoryfer Black_And_Green and Shinyguitar: CC0. Hollowbody and archtop guitars, a poor fit for high gain.
- Unreal Instruments Metal GTX: the best feature set (DI, palm mute, 16 round robins), but no redistribution grant
  was found. Usable only with the author's written permission.
- Physical model: extended Karplus–Strong (pick position, pick noise, stiffness all-pass, palm-mute damping), MIT
  STK lineage. It costs about 1–2 % of a core per voice and tremolo-picks naturally. Under high gain it is
  believable in a wall of tremolo, but weaker on exposed lead notes.
- Guitarix is GPL. Do not link it.

### Amp and cab

- NeuralAudio (Mike Oliphant, MIT): an ARM-tuned runner for NAM A1/A2 and RTNeural models. NeuralAmpModelerCore
  is MIT; RTNeural is BSD-3.
- Estimated cost on Cortex-A53 at 48 kHz, one core:
  - A2-Lite or A1-Nano: ~25–40 %.
  - LSTM-16: ~5–15 %.
  - A1-Standard: not feasible.
  - These figures are extrapolated from MOD Dwarf/Duo X measurements and must be benchmarked on the Brick first.
- Captures:
  - TONE3000 uploads carry the licence their creator picked. Use only those marked CC BY; T3K and BY-NC captures
    are out.
  - Captures we train ourselves (MIT trainer) from an amp or pedal are rights-clean.
- Native fallback: a 4× oversampled asymmetric clipper with tight pre-EQ and fizzy post-EQ, under 5 % CPU. It is
  arguably more authentic for the 4-track "raw" sound.
- Cab IRs:
  - None of the popular "free" packs (GuitarHack, Kalthallen, God's Cab, OwnHammer) has a redistribution licence.
  - Use designed minimum-phase IRs, an IIR cab EQ, CC0/CC BY IRs checked one by one, or our own sweeps.
  - Trim to 512–1024 taps and use partitioned FFT convolution.

### Bass

Karoryfer Black And Blue Basses: CC0, over 2000 samples, more than 1 GB. Use the picked solidbody. Other Karoryfer
basses (Growlybass and the rest) are also CC0.

### Synths

OBRADOR and HIVE, already in the firmware.

## Genre rules for the generators

Tempos (quarter-note BPM):
- Blast/tremolo: 170–230, up to ~280.
- Skank: 150–200.
- Mid-paced: 100–140.
- Slow/doom: 50–90.

Drums:
- Traditional blast (kick and snare alternating, ride or crash on every kick).
- Hammer blast.
- Skank/polka.
- The Darkthrone punk beat.
- Double-bass 16ths under a half-time snare, and gallops.
- Gravity blast: below 5 %.
- Fills: sparse 16th tom runs at 4/8-bar ends, with a crash on the next downbeat.
- Cymbals: ride bow or crash-riding in blasts, china only on accents.
- Humanise ±5–10 ms for the primitive style.

Riffs:
- Tremolo picking in 16ths (32nds when slow), with slow harmonic rhythm: 1–4 beats per note or chord.
- Scales: Aeolian and Phrygian, harmonic minor for symphonic lines, Locrian and the tritone as accents.
- Root movement: minor thirds, chromatic descents, i–bII–i, chromatic mediants.
- Open-string drones under moving fretted notes; pedal-point riffs; octave riffs; descending arpeggios.
- Chords: full minor barre chords as often as power chords; minor add9 and root–5th–♭9 shapes.
- Phrases: 4 bars (2+2), with the last chord varied.
- Tuning: E standard by default, E♭ as an option.

Form:
- Each riff repeats 4–8 times, up to 16+ for hypnotic repetition.
- A song has 3–7 riffs, arranged A A B B A C, with few choruses.
- Transitions: a fill, a single-chord break, a half-time drop, or guitar alone before the drums enter.

Bass: roots in 8ths, the odd counterline.

Keys:
- Choir and string pads in whole notes, in harmonic minor.
- Organ.
- 8th/16th arpeggios.
- Slow, repetitive minor-triad melodies (the ambient strain).

Production:
- Thin, trebly, high-gain guitars.
- Drums low and roomy, with a papery snare and a quiet kick.
- Narrow stereo, tape hiss.
- High-pass around 120–200 Hz.

Post-metal (build 154):
- Long builds: a clean arpeggio swells into a wall, and the peak is in half time.
- Math rock's rhythm everywhere:
  - odd metres (5/4, 7/8, 7/4, 11/8, 13/8) with their 2+3 groups accented;
  - polymetres (a guitar cell of 5, 7 or 9 cycling over 4/4, the kick locked to it);
  - polyrhythms (a bell every 3 or 5 sixteenths over the backbeat).
- Tom-driven tribal grooves.
- Chords left to ring (add9, sus2) and drones.
- A clean second guitar with delay.
- Tuned down to D, C or B. Tempos 60 to 160.

Post-punk (build 154, reworked from research in build 155):
- Straight 4/4, a fixed tempo of 110 to 170. Slow harmony: one, two or four chords, each held a bar or more.
- Drums:
  - sixteenths on the hats, or disco hats open on the off-beats;
  - floor toms instead of the snare;
  - the drum machine's even eighths;
  - fills are rare.
- The bass carries the tune. Bass parts:
  - HIGH LINE: Peter Hook's motif up high, the open root low on the one;
  - ROOTS: driving eighths;
  - OCTAVES;
  - DUB: Jah Wobble's sparse loop, long notes on the off-steps.
- The guitars are thin, clean, chorused or flanged. Guitar parts:
  - LINE: a sparse single-note line of two to six notes a bar, repeated;
  - RINGING: chords struck once and left to ring;
  - CHIME: a short figure of three to six notes on one held shape, with rests, each note ringing;
  - SCRATCH: muted stabs with whole bars left out.
- No arpeggios that follow the chords, from guitar or synth. Research found these to be the krautrock, synth-pop
  and electronic-rock habit, and the owner heard it.
- The synths play now and then:
  - a pad;
  - ONE FINGER, a melody of two to four long notes a bar;
  - in cold wave, one sequence in the bass's role, often held on the tonic.
- No MOTORIK.

Prior art: Inauen's "Generating Black Metal with JavaScript" thesis. The code (jsbm) is GPL-3, so we take ideas
only. No openly licensed black metal MIDI dataset exists; tabs and MIDIs of real songs must not ship.

## Decisions (owner, 2026-12-07)

- Nothing is recorded and no permissions are negotiated: only freely distributable sources. Articulations
  (palm mute, tremolo, round robins) are faked from the CC0 DI guitar plus a physical-string hybrid.
- Amp: Guitarix (GPL), ported as plain C++. NeuralAudio was considered and left out.
- Tunings: E, E flat and D standard.
- Drums: three kits (CrocellKit, Naked Drums, Muldjord), chosen per session.
- A sampled CHOIR/STRINGS engine from a free library, the seventh engine.
- Whole songs: 3–7 riffs in an arrangement, with fills, breaks and half-time drops; each riff is a snapshot that
  can be redrawn.
- Named styles of our own (e.g. HUNGER, FROST, NIGHTSIDE) steer the draws.

## Implementation plan (2026-12-07)

The firmware is GPL-3 and runs at 44.1 kHz with 32-frame engine blocks. The Brick has 1 GB of RAM, and the app
already holds ~437 MB.

**Rig (all GPL, from Guitarix, ported as plain C++ from its Faust-generated code):**
- Pedals: NOISE GATE, TS9 (boost), BOSS DS-1, MXR DIST+, METAL HEAD, MUFF, FUZZ.
- Amps: gx_amp tube stages with Peavey, JCM800, Mesa, ENGL and Soldano tone stacks; JCM800 PRE; METAL AMP;
  DARK TERROR.
- Cabinets: Guitarix's 18 cabinet IRs (128–1000 taps).
- After the amp: EQ, then the firmware's own delay and reverb.
- NAM through NeuralAudio (MIT) as an optional AMP kind, only if the benchmark allows.

**Samples (the pack):**
- `tools/arsonist/make_pack.py` (numpy, plus ffmpeg resampling to 44.1 kHz) turns every library into one pack per
  instrument, `ARSONIST/<name>.arsn`: a header, a table of zones/hits, then 16-bit PCM.
- The Brick `mmap`s the packs read-only. That memory is file-backed, so it is not charged against overcommit.
- A prefetch thread touches the pages of notes the sequencer will play in the next beat. The song is generated,
  so the future is known.
- The first ~8192 frames of every zone of the loaded instruments are locked in RAM.
- Drums: DrumGizmo kits (XML plus multichannel WAV) and Naked Drums (SFZ), mixed down to two stereo stems per hit,
  CLOSE and ROOM. Each hit keeps its DrumGizmo power value, and selection picks the nearest power while avoiding
  repeats.
- Guitar: the FreePats DI. Bass: Black And Blue picked solidbody. ORCHESTRA: VSCO 2 CE sections and organ, plus the
  MuseScore_General choir (MIT). Loop points are found offline.

**Faked guitar articulations:**
- Tremolo: every pick restarts the note with a jittered start offset and velocity. Down and up strokes get
  different tone, pick noise is added, and the previous vibration crossfades out over 2–5 ms.
- Palm mute: a damping envelope plus an enveloped low-pass.
- Chords: strummed per string, 2–8 ms per string.
- Bends, slides and vibrato: varispeed. Legato: no pick noise and a soft attack.
- Double tracking: every rhythm part is rendered twice, L and R, with different round robins, ±5–15 ms timing,
  ±3 cents detune and a separate rig.
- Riffs are generated as fingerings on a 6-string in the session TUNING (E, E flat, D): drones on open strings,
  shapes that stay playable.

**Engines (any engine on any of the six tracks):** RHYTHM GTR, LEAD GTR, BASS, DRUMS, OBRADOR, HIVE (the hybrid),
ORCHESTRA (CHOIR, STRINGS, ORGAN, BRASS).

**Generator:**
- STYLE first: HUNGER (raw and hypnotic), FROST (fast and chaotic), NIGHTSIDE (symphonic), ASHEN (slow and
  ambient), MARCH (cold, mid-paced).
- Then the SONG: a key, 3–7 riffs, an arrangement with repeats and transitions.
- Each riff (one snapshot) has a harmonic skeleton. Every track realises that skeleton in its own engine.

**Appliance:**
- The DRUMATIC gestures: X held a new part, SHIFT+X a new tone, FUNC+X a variation.
- Track settings, snapshots (the riffs), sessions, the STUDIO recorder.
- Screens: band plates; the guitar page (fretboard plus pedalboard); the kit; the song map.
- `tools/arsonist_render` renders a song offline on the Mac for listening checks.
