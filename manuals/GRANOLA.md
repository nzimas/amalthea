# GRANOLA

GRANOLA is a granular instrument of up to six tracks. Each track plays a cloud of grains drawn from a sample on SD card, through a BODY of strings tuned to the session's key. The waveform is the main picture: it shows playhead, each grain as it starts, and lit stretch where grains may start.

A track can also take its sound from a synthesizer instead of a sample. There are eighteen sources: SAMPLE, SYNTH (eight engines and [VAULT's synthesizers](#vaults-synthesizers)), LILLIPUT (no-input mixer), WEASEL (West Coast voice), HOLOS (whole synthesizer drawn as rack of modules), ATOMSMASH (glitch sequencer), CHOWN (clouds of short FM notes), TESTY (two signals joined by arithmetic), CIRCUITS (two feedback circuits played by touch), GARDEN (strings, contact microphones and processors), AUDREY (feedback drone), LYRA (eight-voice drone, played by touching its sensors), HUMUS (dual granular looper), KNOSSOS (oscillators and wavefolder with two generative sequencers), METALBOX (tuned percussion), CORPUS (instruments bred out of your samples), LUNA (logic gates and oscillators with patch cables) and THRIFTY (drum kit on one weak supply). TESTY, CIRCUITS, GARDEN, AUDREY and LYRA can also process the track's sample or other tracks, and HUMUS plays only what it is given. A SAMPLE track can also be played by MANGLER instead of grains, and a SYNTH, METALBOX or CORPUS track by BALLSY, FUGITIVE or BRICKLAYER. Each has its own section below.

<img src="assets/screens/granola.png" width="1024" height="768" alt="GRANOLA: sample's waveform with its playhead and grains, and ten parameters as bars" loading="lazy">

## Opening and leaving

GRANOLA is on the first home page, third icon of bottom row. Select it and press **Enter**.

It always opens blank and stopped: one empty track, no session loaded, LIFEBLOOD blank. A blank session gets a random root and scale, and starts at 76 BPM. Nothing of a previous visit is kept, and nothing is saved unless you save it.

To leave, hold **FUNC** first, then also hold **Shift**. The reverse order is undo, described at the end. A prompt asks CANCEL / OK; OK then asks SAVE BEFORE EXIT?, NO / YES. YES saves into loaded session slot, or an empty one if the session has none, and returns home; NO discards workspace.

## Buttons

This manual names the Brick's buttons by what they do.

| Button | Name here | In GRANOLA |
| --- | --- | --- |
| D-pad | Cross | Choose cell; change its value |
| Start | Enter | Lock a parameter; open, confirm |
| Menu | Play | Start or stop track |
| Select | Bank | Snapshots; with Shift, sessions; with FUNC, mixer |
| L1 | Shift | Hold for second parameter, larger steps and other gestures |
| R1 | FUNC | Hold for variations and mixer |
| L2 | Back | Return to track page |
| R2 | Home | Return to track page |
| F1 / F2 | F1 / F2 | Previous / next track, or + after the last |
| X, Y, A, B | X, Y, A, B | Random draws, LIFEBLOOD, LFO page, TRACK SETTINGS |

"Hold" means 0.8 s unless stated otherwise. A held button acts once, and letting it go does not act again.

## Track page

Each track has ten cells. **Up / down** choose cell, **left / right** change it, and Shift with left / right moves ten times further. **F1 / F2** change track. Each change shows its value and its bar as a large popup; SHAPE also draws the grain's envelope as it changes.

A blank session shows one track, as DRUMATIC shows one row. **+** after the last track's tab adds the next: F2 past the last track (or F1 from the first) reaches it, and Enter adds the track, empty, and selects it. Tracks can be added up to six, after which + is gone. The + is on track page and in TRACK SETTINGS. A track not added yet never plays. Snapshots, sessions and undo keep how many tracks are shown, and a session or snapshot saved before build 217 shows every track that has a sound.

<img src="assets/screens/granola-tracks-one.png" width="1024" height="768" alt="Blank GRANOLA session: track 1 and + to add the next" loading="lazy">

Three cells hold a second parameter. Hold **Shift** and SPRAY becomes WIDTH, BODY becomes TONE, and LEVEL becomes PAN; the cell's name changes while Shift is held, and left / right then set the second parameter.

| Cell | What it does |
| --- | --- |
| POSITION | Playhead, anywhere in sample |
| SCAN | How playhead travels while playing: backwards x2, still at centre, forwards x2 |
| SIZE | Grain length, 5 ms to 1 s |
| DENSITY | 1 to 120 grains a second |
| SPRAY | How far from playhead grains may start, up to 2 s |
| WIDTH (Shift on SPRAY) | How far grains spread across stereo image |
| SHAPE | Grain's envelope, from SMOOTH through FLAT to STRUCK |
| HARMONY | Share of grains moved to an octave or a fifth |
| BODY | How much of the sound strings take |
| TONE (Shift on BODY) | Below centre resonant low-pass closes; above it high-pass opens |
| PITCH | Transposes grains a semitone a click (Shift: octave), −24 to +24 |
| LEVEL | Track's level |
| PAN (Shift on LEVEL) | Track's place from left to right |

**Play** starts and stops the track you are on; its tab at the top shows a triangle while it plays. **Shift + Play** starts every track shown, or stops them all if any is playing.

### Octave

**Shift + up / down** moves the track an octave up or down, three octaves at most either way. It works on a sample, a MANGLER track, a SYNTH, METALBOX or CORPUS track (whole melody moves), ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN (every string moves), LYRA (every voice moves) and HUMUS (both loopers' speed moves), and it is heard at once. It does not apply to LILLIPUT, WEASEL, HOLOS, AUDREY or KNOSSOS, where Shift and the cross choose a module or a section instead. On AUDREY and KNOSSOS, TUNE in TRACK SETTINGS reaches two octaves either way. Large overlay shows arrow and octave for a moment, and the track's tab keeps a small +1 or −2 while it is moved. Sessions and snapshots keep it.

<img src="assets/screens/granola-octave.png" width="1024" height="768" alt="OCTAVE overlay: arrow up and +1, track's tab marked +1" loading="lazy">

### Random draws with X

X has three gestures. Each one draws from the track's recipes, never at random over every value. [Locked](#locks) parameters stay as they are.

- **Hold X:** new cloud for the track (LEVEL, TUNE and FINE are kept). On MANGLER track it draws a new mangle, on BALLSY a new box, on FUGITIVE a new fugue, on BRICKLAYER a new sequence, on LILLIPUT the selected channel, on WEASEL and HOLOS the chosen module, on ATOMSMASH, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS, KNOSSOS and LUNA the part on the panel shown, on THRIFTY the voice chosen with its loop, and on CHOWN the pad's cursor.
- **Shift + hold X:** whole new patch from any recipe. On a SYNTH, METALBOX or CORPUS track that is a new sound and a new line; on LILLIPUT, WEASEL, ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS, KNOSSOS, LUNA and THRIFTY a new patch; on HOLOS a new synthesizer. On SAMPLE track it acts as hold X.
- **FUNC + hold X:** variation inside the track's recipe, on any source (see Variations below).

## Locks

**Enter** on a parameter locks it. Its cell turns blue and shows a padlock, and no draw touches it: hold X, Shift + hold X, FUNC + hold X, another RECIPE, new LFOs or a click of the right stick. By hand it still turns. Enter again frees it.

<img src="assets/screens/granola-locks.png" width="1024" height="768" alt="POSITION and DENSITY locked, in blue with a padlock each; small padlock on SPRAY for its WIDTH" loading="lazy">

- **Shift + Enter** locks second parameter of a cell (WIDTH, TONE, PAN). A small padlock marks it.
- LFOs that already move a locked parameter go on moving it, and no draw adds another.
- On HOLOS a locked knob keeps its module too. In WEASEL's PATCH, Enter locks a pin. FUGITIVE has locks for each head.
- On KNOSSOS lights and on HUMUS, Enter plays, so **FUNC + Enter** locks there. On a LUNA socket Enter takes a cable, and FUNC + Enter locks it too.
- On THRIFTY, HITS locked holds a voice's whole loop.
- A locked POSITION also keeps the playhead where it is when you hold X.

Each track has its locks, a set for each SOURCE. Sessions, snapshots and undo keep them.

**FUNC + Enter** does what Enter did on the track page before build 288: opens WEASEL's PATCH, puts another HOLOS module in place, gives next shape of an ATOMSMASH envelope, steps a switch.

## TRACK SETTINGS (B)

**B** opens TRACK SETTINGS for selected track; B again returns. The settings are in four tabs, five on a CORPUS track (PARENTS). **Shift + F1 / F2** move between tabs, while F1 / F2 alone still change track. Up / down choose row, left / right change it (Shift: ten times further).

- **SOURCE:** SOURCE (SAMPLE, SYNTH, LILLIPUT, WEASEL, HOLOS, ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS, KNOSSOS, METALBOX, CORPUS, LUNA or THRIFTY), then what the source needs: ENGINE on SYNTH track, and FAMILY when it is one of VAULT's; SAMPLE, SYNTH or RECIPE; TAPE on WEASEL and ATOMSMASH; INPUT A, INPUT B and, when an input reads it, SAMPLE on TESTY and CIRCUITS; INPUT and, when it reads it, SAMPLE on GARDEN, AUDREY and LYRA; INPUT 1, INPUT 2, SAMPLE 1 and SAMPLE 2 on HUMUS; MODE (GRAINS or MANGLER on SAMPLE track, GRAINS, BALLSY, FUGITIVE or BRICKLAYER on SYNTH, METALBOX and CORPUS tracks); CREATURE and CURATION on CORPUS; MIN LOOP on MANGLER track.
- **TONE:** TUNE (semitones, −24 to +24; Shift moves octave), FINE (cents, −50 to +50), RING (how long strings ring), and FILTER (OFF, LOW PASS, HIGH PASS, BAND PASS, NOTCH) with its CUTOFF and RESONANCE.
- **MIX:** LEVEL, PAN, WIDTH, DELAY and REVERB sends, and OUT, channels the track plays on (see Speakers and outputs below). LEVEL is the same as track page's LEVEL and mixer's fader.
- **FADE:** FADE IN and FADE OUT (see below).

A tab shows only rows that apply. LILLIPUT has no TUNE or FINE, and HOLOS, WEASEL, ATOMSMASH and CHOWN have no FINE. RING belongs to strings of the cloud, so it appears only on a track played as grains.

**Enter** on a row that only chooses (SOURCE, MODE, ENGINE, OUT, and rows of values such as TUNE, LEVEL or filter) returns to the track, as Back does. Left / right make the choice. On SAMPLE, TAPE, RECIPE and inputs, Enter keeps its own job: picker, or another recipe of the same family.

Sends are yours alone. A track starts with its DELAY and REVERB sends at 0, and no draw sets them: new patch or variation from any SOURCE leaves them where you put them. A new patch therefore has reverb only when its engine has a reverb of its own.

<img src="assets/screens/granola-settings-tone.png" width="1024" height="768" alt="TRACK SETTINGS, TONE tab: TUNE, FINE, RING, FILTER, CUTOFF and RESONANCE" loading="lazy">

Switching SOURCE to a source the track has never played draws it a patch from a recipe. Switching back keeps what it had, so a track can go from SAMPLE to SYNTH and back and still have its sample.

### Sample picker

**Enter** (or right) on SAMPLE opens picker, which reads card's sample archive, `AMALTHEA/SAMPLES`. It works on two levels.

1. **Folders.** Top folders (MUSIC, VOICES, and any of your own) are tabs: left / right move between them. Under each are its folders, such as HARVESTER's characters and topics, with how many samples each holds. Up / down choose one, Enter opens it.
2. **Samples.** Up / down move through them (Shift: five at a time), and each is heard as soon as cursor rests on it. Left / right go to previous or next folder. **Enter** loads sample into the track.

**Back** goes up from a folder's samples to folders (sample heard stops), and from folders to track page. **B** returns to TRACK SETTINGS from either level. A track that already has a sample opens picker on it. GRANOLA keeps the first 40 s of a sample.

<img src="assets/screens/granola-picker-folders.png" width="1024" height="768" alt="Sample picker's folders: MUSIC and VOICES as tabs, characters with their sample counts" loading="lazy">

## SYNTH

Set track's SOURCE to SYNTH and it plays a melody through a synthesizer instead of a sample. The melody is never heard straight: it is recorded into the track and grains play it, as they would a sample. Where the waveform was, track page shows melody as a step sequence, each note a block at its pitch, with playhead and grains over it.

**ENGINE** row, after SOURCE, chooses the synthesizer:

- **HYBRID:** Amalthea's 4-OP operators and HIVE's swarm, joined through one shared filter, envelope and drive. 33 recipes: keys, plucks, winds, voices, pads, drones, bass, leads, metals and noise.
- **RINGS:** resonator, as in TRACKER. Its 26 recipes are its families: glass bowls, bells and gongs, bowed metal and strings, sympathetic drones, harps and plucks, FM tines and chimes, quantized chords, cathedral strings and six string machines. Each note strums it, and bowed families are bowed for as long as the note lasts. Its sympathetic strings are tuned to the session's root, and it plays in stereo.
- **FIBER:** its 87 tonal families (basses, pads, strings, keys, organs, leads, plucks, bells, drones, textures, metal hits). The drum kit is left out, because a melody of kicks and hats makes no sense here.
- **ANIMA:** 28 families: hazes, choirs, bowls, bells, swarms, drifts, embers and others.
- **RUSSOLO:** 43 families of glitch, noise, bits and logic-gate tones.
- **OBRADOR:** analogue polysynth's 20 families: strings, brass, PWM pads, basses, sync leads, keys, drones, swells, metal.
- **PULL:** three swarms of sixteen oscillators that hear each other. Below a certain pull they slip past each other, above it they lock, and recipes sit around that edge. One oscillator leads each swarm and holds the note. 18 recipes.
- **TURN:** a point turning on a sphere of eight dimensions. Its last cycle holds it back, more or less, so timbre moves between steady and wild while pitch stays. 18 recipes.
- **VAULT's thirteen:** see [VAULT's synthesizers](#vaults-synthesizers).

Melodies come from VASCULAR. The sound and melody are drawn together in the background; track page shows only usual grain cells.

**SYNTH** row in TRACK SETTINGS shows the recipe. Left / right choose another recipe of the engine; Enter draws the same recipe again with a new melody. On track page, Shift + hold X draws a new sound from any recipe of the engine and a new melody, while hold X alone still draws a new cloud.

Each recipe plays its own kind of melody at its own tempo, in the session's key, so there is no tempo to set in GRAINS. Drones hold a note or so a bar at 40 to 66 BPM, pads breathe a few long notes, textures wander irregularly, keys play phrases, plucks run, bells ring out spaced strikes, basses riff, leads sing, and metals clatter at up to 170 BPM. A change is heard a moment later, once the melody has been rendered again. Switch SOURCE back to SAMPLE and the track plays its sample again; the synth is kept for later.

Enter on SYNTH draws a PULL or TURN recipe a little differently each time. In BALLSY, FUGITIVE and BRICKLAYER both play up to three voices.

<img src="assets/screens/granola-settings-rings.png" width="1024" height="768" alt="SYNTH track's settings with ENGINE set to RINGS and DARK HARP family" loading="lazy">

<img src="assets/screens/granola-settings-obrador.png" width="1024" height="768" alt="SYNTH track's ENGINE set to OBRADOR, DARK STRINGS family" loading="lazy">

## MANGLER

Set SAMPLE track's MODE to MANGLER and the sample is played rather than granulated. A stretch of it loops, cut into pieces and spliced back in another order, and each piece can break as it comes round. The first switch to MANGLER draws a mangle. Track page lights the loop on waveform, cut where its pieces are, with a playhead for each voice and a mark wherever a glitch broke a piece.

| Cell | What it does |
| --- | --- |
| POSITION | Where loop starts. Moving it restarts loop there at once |
| TRAVEL | After each pass loop jumps on, backwards or forwards, by a share of its length; STILL at centre |
| LENGTH | Loop, from 5 ms (micro loop, heard as buzz) to 20 s, in steps |
| SPLICE | WHOLE, or 2 to 16 pieces spliced back in another order |
| GLITCH | Chance a piece breaks: stutter, reversed, stuck like a scratched record, an octave or a fifth away, drop-out, or skip to another piece |
| DIRECTION | FORWARD, REVERSE, PING-PONG or SCATTER (pieces at random, either way), drawn as arrows |
| CRUSH | Fewer bits and lower sample rate, together |
| ECHO | Track's own echo: two heads at their own pitches (octaves, fifths, plain echo) feeding back into themselves, so echoes climb or fall in steps. It rings on after Stop |
| ECHO TIME (Shift on ECHO) | Echo's buffer, 20 ms to 2 s |
| PITCH | Semitones, −24 to +24 |
| VOICES (Shift on PITCH) | 1, 2 or 3 voices in the loop at once, each elsewhere in it and at an interval of the key, spread by WIDTH |
| LEVEL (PAN with Shift) | As for cloud |

<img src="assets/screens/granola-mangler.png" width="1024" height="768" alt="MANGLER: loop lit on waveform, cut into pieces, with three voices' playheads" loading="lazy">

**MIN LOOP**, in TRACK SETTINGS after MODE, sets the shortest thing the track plays: 5 ms to 500 ms, 50 ms unless you change it. GLITCH stutter repeats fewer times, stuck piece holds longer, loop never shrinks below it whatever LENGTH says, and SPLICE cuts fewer pieces rather than shorter ones. LENGTH and SPLICE cells show what actually plays. Each track has its own MIN LOOP.

<img src="assets/screens/granola-min-loop.png" width="1024" height="768" alt="MANGLER track's settings, MIN LOOP after MODE" loading="lazy">

There is no tape in MANGLER: every change of pitch is sudden, never a slide. BODY, TONE and RING belong to the cloud and do nothing here, while filter, sends, TUNE and FINE still apply. On LFO page the first nine destinations become MANGLER's, POSITION to ECHO TIME. Snapshots and sessions keep the mangle.

## BALLSY

Set SYNTH track's MODE to BALLSY and the melody is no longer drawn and granulated. Instead, balls fly in a box whose walls are notes of the session's key, and every hit plays the track's synth live, with its engine and recipe. The box is a triangle to an octagon, or a circle, and it can turn. Balls fall, bounce, knock into each other and wander, and a hit is as loud as it was hard. The track page draws turning box, each wall lit as its note sounds, balls with their trails, and notes flowing out to the right.

| Cell | What it does |
| --- | --- |
| BALLS (WALLS with Shift) | 1 to 8 balls; box's shape |
| SPEED | How fast balls fly |
| GRAVITY (BOUNCE with Shift) | A pull downwards that bends their paths; how much speed a bounce keeps |
| SPIN | Box turning, either way |
| CHAOS | How much each ball's pace and heading wander; at 0 box plays loops |
| LENGTH | Each note's length, 40 ms to 4 s |
| ECHO (ECHO TIME with Shift) | Repeats, each softer and a step further along the key |
| HARMONY | Chance a hit is a strummed chord of the key |
| SCATTER (RANGE with Shift) | Chance a note is thrown a step or an octave off its wall; how many octaves walls span |
| LEVEL (PAN with Shift) | As for cloud |

<img src="assets/screens/granola-ballsy.png" width="1024" height="768" alt="BALLSY: balls with trails in a turning box whose walls are lit by note, notes flowing out to the right" loading="lazy">

Hold X for new box, with balls thrown again. Every note stays in the key. On LFO page the first nine destinations become BALLSY's. Stop lets notes ring out and fade.

## FUGITIVE

Set SYNTH track's MODE to FUGITIVE and it becomes a fugue machine. Up to four playheads, the heads, walk the same subject and play the track's synth live, with its engine and recipe. The subject is an arpeggio of a chord of the key, built on one of its degrees, spread over one to three octaves and broken in a pattern. Each head walks it its own way, at its own pace, and answers it in the key. All of it keeps to session's TEMPO. Every eight bars the heads meet at the top and play the same bars again; with a head at x1/8 or slower it takes 16 to 64.

The track page draws subject as a row of notes, high notes high, each lit in the colour of the head playing it, with heads sliding over it as they walk. Cells are the chosen head's (HEAD picks it), and Shift reaches the subject's own settings.

| Cell | What it does |
| --- | --- |
| HEAD (HEADS with Shift) | Which head cells show; how many heads play, 1 to 4 |
| DIRECTION (CHORD with Shift) | Head's way through the subject: FORWARD, REVERSE, PENDULUM, RANDOM; subject's chord: TRIAD, SEVENTH, NINTH, SIXTH, SUS 2, SUS 4, QUARTAL, POWER |
| SPEED (RESOLUTION with Shift) | Head's pace: x1/32, x1/16, x1/8, x1/4, x1/2, x1, x2 or x4; subject's step at x1: 1/4, 1/8, 1/8 T, 1/16, 1/16 T or 1/32 |
| TRANSPOSE (BROKEN with Shift) | Head's answer in the key; subject's pattern: UP, DOWN, UP-DOWN, DOWN-UP, CONVERGE, DIVERGE, PEDAL, LEAP |
| OCTAVE (ROOT with Shift) | Head's octave; degree the chord is built on |
| RATCHET (SPAN with Shift) | Chance a step is struck two to four times; subject's span, 1 to 3 octaves |
| LOOP (REGISTER with Shift) | Chance the last two or three notes play again; LOW, MIDDLE, HIGH or TOP |
| ORNAMENT (GATE with Shift) | Chance of a grace note; how long each note sounds, 10 to 100 % of a step |
| ECHO | Chance of one or two dotted repeats, softer each time |
| LEVEL (PAN with Shift) | As for cloud |

<img src="assets/screens/granola-fugitive.png" width="1024" height="768" alt="FUGITIVE: four heads reading one line, each in its own colour" loading="lazy">

Hold X for new fugue: subject, then two to four heads, the first leading the subject and the others answering it at the fifth or fourth, reversed, slower or faster. The first switch to FUGITIVE draws one. BODY, TONE and RING belong to the cloud and do nothing here. On LFO page the first nine destinations move every head at once. Play starts heads at the top of the subject; Stop lets notes go and ring out. Snapshots and sessions keep the fugue.

## BRICKLAYER

Set MODE of a SYNTH, METALBOX or CORPUS track to BRICKLAYER and lay a sequence yourself, a note at a time, up to 32. It plays the track's synth live. The first time, it is empty.

<img src="assets/screens/granola-bricklayer.png" width="1024" height="768" alt="BRICKLAYER: four notes spread over sixteen steps, keyboard of the key below, ten cells beneath" loading="lazy">

Page has three areas, one above the other, and up / down go from one to the next. You start on the keyboard, which shows two octaves of the session's key, with only keys in scale.

| To | Do this |
| --- | --- |
| Choose a key | Left / right; past either end the next octave comes |
| Move an octave | Shift + left / right |
| Add chosen key to the end of the sequence | Enter |
| Hear a key or a note, also when stopped | Tap X |
| Take a note out | Up to the notes, left / right, then Enter |
| Empty the sequence | CLEAR, after last note, then Enter |
| Draw a sequence of three to nine notes | Hold X |
| Lock the notes, so that draws leave them | FUNC + Enter on notes or keyboard |

Notes play in the order you added them, spread evenly over LENGTH steps: three over eight fall on steps 1, 4 and 7. They follow ROOT and SCALE when you change key.

| Cell | What it does |
| --- | --- |
| LENGTH | 1 to 32 steps, never fewer than there are notes |
| SPEED | x1/32 to x4 |
| RESOLUTION | Step at x1: 1/4, 1/8, 1/8 T, 1/16, 1/16 T or 1/32 at session's TEMPO |
| DIRECTION | FORWARD, REVERSE, PENDULUM or RANDOM |
| CLIMB | After each run the sequence moves a step of the scale up or down, and starts over after an octave |
| HARMONY | Chance a note becomes a third, a fifth or a triad |
| VARIATION | Spread of levels and lengths, ghost notes, repeated strikes, echoes, and now and then a rest, a rush or a drag |
| STUTTER | Chance a step repeats, goes back or is skipped |
| GATE | Length of each note, 10 to 100 % of a step |
| LEVEL (PAN with Shift) | As for cloud |

BODY, TONE and RING belong to the cloud and do nothing here. On LFO page the first nine destinations are the first nine cells. Play starts from first step. Snapshots, sessions and undo keep the notes.

## LILLIPUT

Set track's SOURCE to LILLIPUT and it becomes an eight-channel no-input mixer, from Lilliput firmware for the FM-1. Nothing goes in. Each channel's output is wired back into an input (its own, another channel's, or a bus), and the loops sing, scream, beat and click through tubes, op-amps, filters and brickwall limiters, with a rack of 23 effects on sends.

The track page is the mixer: channels 1 to 4 on left, 5 to 8 on right, each a module with its number, meter and input. Between the two racks is a patch bay of buses (MIX L, MIX R, SEND 1, SEND 2, RTN 1, RTN 2). Each channel's input is drawn as a lead: into a jack, looped back into itself, or to another channel. Leads glow as their channel sounds.

<img src="assets/screens/granola-lilliput.png" width="1024" height="768" alt="LILLIPUT: two racks of four channel modules, patch bay of buses between them, leads in each channel's colour" loading="lazy">

**Shift + up / down** choose channel within its rack, **Shift + left / right** the other rack. Up / down choose one of the channel's ten cells, left / right change it.

| Cell | What it does |
| --- | --- |
| INPUT | What channel hears: PRE or POST (itself), MIX L, MIX R, SEND 1, SEND 2, RET 1, RET 2, NONE, or another channel |
| GAIN | Preamp, 0 to +48 dB: how hard loop is driven |
| LIMIT | Limiter's look-ahead, which is loop's delay and so its pitch |
| FREQ | Middle filter's frequency |
| MID | Middle filter's boost or cut, or its width |
| PROTECT | Overload protection; set low, it trips and cuts loop into bursts |
| SEND 1, SEND 2 | Into send buses and effects |
| LEVEL | Fader. Past the point where its loop starts to sing, it changes the whole web |
| PAN | Where channel sits in mix, and so what MIX-fed channels hear |

**Hold X** draws selected channel anew. **Shift + hold X** draws a whole patch from any of 25 recipes (DRONE, WHISTLE, SIREN, GEIGER, SWARM, BEATING, CHOIR, ENGINE, INSECTS, SONAR and more). RECIPE row in TRACK SETTINGS steps through them: left / right give a patch of the next or previous recipe, Enter another of the same one.

A new patch is played into for its first seconds, so silent loops wake up and every patch comes out at about the same level. On LFO page the first nine destinations move every channel at once. Snapshots and sessions keep the patch.

## WEASEL

Set track's SOURCE to WEASEL and it becomes a West Coast modular voice, turned towards acousmatic work: tape, splices, chance and space rather than keyboard notes. Eight modules are always connected, and a pin matrix says what modulates what.

| Module | What it is |
| --- | --- |
| PRINCIPAL | Complex oscillator, with FM and ring modulation from MODULATOR, and wavefolder |
| MODULATOR | Second oscillator: LFO, locked to a ratio of PRINCIPAL, or free; with noise |
| GATES | Two low-pass gates, each a vactrol model: quick to open, slow to close |
| REELS | Tape: up to four heads read splices at any speed, either way, from track's TAPE sample or from voice's own 8-second tape, recorded as it plays |
| ENVELOPES | Two function generators, fired by pulse, every second or fourth pulse, or by chance |
| RANDOM | Source of uncertainty, stepped and smooth, with a memory it sometimes repeats |
| SEQUENCER | Pulse and five steps, free or in session's key |
| SPACE | Three tuned combs, smear and orbit that moves sound in a circle |

The track page is the panel. Each module is a tile with a live picture: folded wave, vactrols lighting, heads moving on tape, envelopes, random memory, steps, orbit. Jacks light where a module is patched, and chosen module's leads are drawn between them.

<img src="assets/screens/granola-weasel.png" width="1024" height="768" alt="WEASEL: patch points, envelopes, gates, reels and space" loading="lazy">

| To | Do this |
| --- | --- |
| Choose module | Shift + cross (four tiles across, two rows) |
| Choose one of its cells | Up / down |
| Change it | Left / right |
| Open PATCH | FUNC + Enter (FUNC + Enter or Back closes it) |
| Draw chosen module anew (in PATCH: pins) | Hold X |
| Draw whole new patch from any of 37 recipes | Shift + hold X |

**PATCH** shows one source at a time, with its twelve destinations as large tiles and their amounts. Shift + left / right choose previous or next source, up / down a destination, and left / right set its amount (−100 to +100, in steps of 5).

In TRACK SETTINGS, **TAPE** opens picker for the sample the REELS read, and **RECIPE** steps through recipes (Enter: another of the same one). A recipe draws from archetypes and patching gestures, so no two patches are alike, and every draw is checked so that it plays. New patch speaks at once and settles its level as it starts. On LFO page the first nine destinations are WEASEL's macros. Stop lets the voice go and its space rings out. Snapshots and sessions keep the patch.

## HOLOS

Set track's SOURCE to HOLOS and every draw assembles a whole synthesizer from pieces of Amalthea's other engines, drawn as a two-row rack in Eurorack style:

- **SEQ:** what plays it: DRONE, LINE (melody, as on SYNTH track), TURING, EUCLID or CHANCE, all in the session's key.
- **VOICE:** what sounds: WEASEL's complex oscillator, 4-OP pair, HIVE's swarm, string, struck modal body, RUSSOLO's noise, LILLIPUT's no-input loop, or one of SYNTH engines played live.
- Optional **PARTNER** crossing voice, **VCA**, up to three processors (filters, gates, folders, combs, tape, diffusion and native effects) and **OUT**.
- Up to four **modulators** patched to any knob, nine **MACRO** faders and **SCOPE**.
- One of four layouts: CHAIN, CROSSED, FEEDBACK (loop through two stages) and SPLIT.

The track page shows one row of the rack at a time. Modules are panels of their own widths and colours, their knobs turn as they are modulated, and leads show the wiring and each modulator's target. Chosen module's knobs are the cells below it.

<img src="assets/screens/granola-holos.png" width="1024" height="768" alt="HOLOS track: rack of modules with patch cables over track's controls" loading="lazy">

| To | Do this |
| --- | --- |
| Move along rack | Shift + left / right |
| Go to the other row | Shift + up / down |
| Choose knob | Up / down |
| Turn it | Left / right (Shift: five times as far) |
| Put another module of the same kind in its place | FUNC + Enter |
| Draw chosen module's values anew (on MACROS: macros) | Hold X |
| Draw whole new synthesizer from any of 30 recipes | Shift + hold X |

The 30 recipes (OBSIDIAN, GNASH, CATHEDRAL, RUST and on to FILAMENT) weigh what is drawn and how dark or harsh the result leans. RECIPE row in TRACK SETTINGS steps through them (Enter: another of the same one). Every draw is checked to be playable. A modulator's TARGET knob moves its lead to another knob of the rack.

On LFO page the first nine destinations move MACROS, and you can see the knobs turning. Play starts SEQ from its beginning. Stop ends notes and lets tails ring out; a tail that never dies away is cut after 20 s. Snapshots and sessions keep the rack whole.

## ATOMSMASH

Set track's SOURCE to ATOMSMASH and it becomes one channel of a glitch generator. A two-layer Euclidean sequencer fires five envelopes on every pulse, over tone, noise or tape source, through bit glitcher, comb filter and resonant filter, then phaser, chorus, level and limiter. It has no echo or reverb of its own: the track's DELAY and REVERB sends feed GRANOLA's master effects.

The sequencer has two layers. The first is a Euclidean pattern of STEPS steps with PULSES pulses, rotated by SHIFT, each step BEATS beats long. The second, OVER, divides each step into a shorter Euclidean pattern of its own. Five envelopes are GATE, PITCH, GLITCH, COMB and FILTER, and each has one of twelve shapes and a change point.

The top of track page shows sequence as two rings: first layer's steps outside, second layer's inside, pulses lit and the step playing bright, with TEMPO in the centre. Beside the rings are five envelopes as their shapes, each with a level bar that moves as it fires. An envelope whose section is off is drawn dark.

### Panels and cells

Cells are in four panels. **Shift + left / right** choose panel, and marks along the bottom show which one is open. Up / down choose cell, left / right change it.

| Panel | Cells |
| --- | --- |
| SEQUENCE | BEATS (1 to 64 beats a step), STEPS (1 to 64), PULSES, SHIFT, PLAY (SEQUENCE, or EVERY STEP), OVER (1 to 16), O-PULSES, O-SHIFT, AUTOSHIFT, LEVEL |
| SOUND | SOURCE, TYPE, FREQ, RANGE, MOD, GATE and PITCH envelopes, PHASER, CHORUS, PAN |
| GLITCH | GLITCH, GLITCH envelope, COMB, COMB envelope, FILTER, FILTER envelope, F RANGE, RESONANCE |
| MAKE | PULSES, LENGTH, COUNTS, PITCH, TONE, EFFECTS: options MAKE follows |

- **AUTOSHIFT** turns the second layer step by step, one of eight ways: OFF, RIGHT, SWAY, MORE, MORE / LESS, MORE RIGHT, SWAY MORE, INVERT.
- **SOURCE** is TONE (one of twelve rough 8-bit wave tables, W01 to W12), NOISE (WHITE, PINK, BROWN, BLUE, VIOLET, GRAY, GREEN, CASSETTE, CABLES, CIRCUIT, ENGINE, RADIO), LOOP or STREAM. TYPE chooses wave or noise.
- **LOOP and STREAM** read the sample chosen in TAPE. LOOP replays a stretch of it from each pulse (TYPE sets its length, 0.5 to 6 s); STREAM plays it through. With no sample, both play NOISE.
- **FREQ** and **RANGE** set pitch. On TONE, RANGE chooses one of five octaves between about 65 Hz and 2 kHz, and FREQ the place within it; on NOISE and LOOP they set playback speed. PITCH envelope, scaled by MOD, only ever raises pitch.
- **GLITCH** (OFF, 1 to 6), **COMB** (OFF, 1 to 3) and **FILTER** (OFF, LOW PASS, HIGH PASS, BAND PASS, with F RANGE and RESONANCE each LOW, MID or HIGH) are each driven by their own envelope. **PHASER** is OFF or one of seven kinds; **CHORUS** is OFF, LOW, MIDDLE, HIGH or OVER.
- On an **envelope** cell, left / right move its change point, and **FUNC + Enter** gives the next shape: PEAK, RISE / DROP, SWELL / FALL, OPEN / SHUT, SHUT / OPEN, HOLD / DROP, SWELL / HOLD, HOLD / FALL, RISE / HOLD, TWO STEPS, THREE STEPS, FOUR STEPS.
- **MAKE** options each have three settings: PULSES (FREQUENT, REGULAR, RARE), LENGTH (SHORT, MEDIUM, LONG), COUNTS (POWER, PRIME, ALL), PITCH (LOW, MIDDLE, HIGH), TONE (SMOOTH, ROUGH, SCRATCHY), EFFECTS (FLAT, REPEAT, SPACEY).

Shift + up / down still moves the track an octave, as on a sample track.

### Recipes and draws

There are 199 recipes in 27 families (CLASSIC BEATS, ALIEN COMMUNICATION, SEGMENTATION FAULT, WELCOME TO THE MACHINE and the others). A track keeps the name of its recipe through every edit, and its family is what the draws below work from.

- **Shift + hold X**, or the first switch to ATOMSMASH: whole new patch, recipe from any family, moved a little.
- **FUNC + hold X:** variation, moved part of the way towards another recipe of the same family.
- **Hold X** on SEQUENCE, SOUND or GLITCH: that panel's part from a recipe of the same family, the rest kept. SEQUENCE includes GATE envelope.
- **Hold X** on MAKE: new sequence and tone, guided by six MAKE options. This is the one place for a free draw.
- **RECIPE** in TRACK SETTINGS: left / right give a patch of the next or previous family, Enter another of the same family.

### Tempo and silence

All ATOMSMASH tracks follow session TEMPO, set in SESSION SETTINGS (KEY tab, 10 to 300 BPM). They share one beat clock, so their sequences lock together, and the clock starts from zero when the first of them starts. Play starts sequence; Stop lets the step that sounds finish, and then the channel falls silent.

An ATOMSMASH track never pauses for more than about 5 seconds while it plays, and never stops by itself. Some recipes use steps of up to 64 beats, which at a slow tempo would leave minutes between sounds. After 3 s with GATE shut, or with the sound too faint, the sequence skips ahead to the next place it sounds. Rhythm of what sounds is unchanged and only waits are cut short. A track that has skipped no longer locks with the other ATOMSMASH tracks until Play starts them together again.

On LFO page the first nine destinations are FREQ, MOD, GATE, PITCH ENV, GLITCH ENV, COMB ENV, FILTER ENV, LEVEL and PAN. In TRACK SETTINGS an ATOMSMASH track has SOURCE, RECIPE, TAPE, TUNE, filter, mix and fades. Snapshots, sessions and undo keep the whole channel, its MAKE options and its recipe.

## CHOWN

Set track's SOURCE to CHOWN and it plays clouds of short FM notes from one pad. Pad fires notes at its own rate, and each note is a small FM voice with its own ratios, spread and side.

<img src="assets/screens/granola-chown.png" width="1024" height="768" alt="CHOWN: one pad with its cursor, notes' cells below" loading="lazy">

- Pad reads its pitches from a grid of frequencies: GEOMETRIC, HARMONIC, FIBONACCI, SCALAR or TEMPERED. Its cursor's X chooses where in the grid notes start, and its Y moves the value the recipe names (LENGTH, unless recipe says otherwise).
- After the pad come DOPPLER (bend, gate and pan sweep inside each note), CHOPPER, OUT OF RANGE, SYNC GRAIN, SPECTRAL ARP, REVERB and DYNAMICS.

The reverb stays inside CHOWN, because its settings are part of each recipe's sound. The track's DELAY and REVERB sends still feed GRANOLA's master effects.

Pad fills top of track page in cyan, over its grid, line per frequency, with the notes the cursor plays lit. The cursor sits on a crosshair, with rings for notes sounding and HOLD lit while the pad is held. A wave beside a cell's name means an LFO moves it.

Cells are in eight panels. **Shift + left / right** choose panel, up / down a cell, left / right change it.

| Panel | Cells |
| --- | --- |
| NOTES | HOLD, VOLUME, RATE, LENGTH, SPREAD, FM INDEX, MORPH, then grid's VOICES, STEP and SHAPE |
| GRID | Grid's kind and its own values, then FM / WS and FM ratios' ranges |
| MOTION | ATTACK and RELEASE, and how far notes wander |
| PLAY | What cursor's Y moves, POLYPHONY, and DOPPLER |
| CHOP | CHOPPER and OUT OF RANGE |
| SYNC | SYNC GRAIN and SPECTRAL ARP |
| REVERB | Reverb |
| DYNAMICS | Compressor or expander |

The pad plays while it is held or while a stick moves it, and nothing else plays it. Every recipe holds the pad, so it plays as soon as the track does. **Hold X** places cursor anew, which is how the Brick plays the pad. **Shift + hold X** draws a whole new patch from any recipe, and **FUNC + hold X** a variation inside the family.

A new patch takes a recipe and moves its tone. Half the time it takes another recipe's grid, and it always moves to another register, up to an octave and a half either way. MORPH, FM index and the notes' number and spacing are often drawn anew, and now and then it takes another recipe's movement or one of its effects (DOPPLER, CHOPPER, SYNC GRAIN or SPECTRAL ARP). A variation is never only a nudge: it moves at least a third of the way towards another recipe of the family.

Draws that go this far no longer match their recipe's level, so CHOWN keeps its own level steady. It follows what plays over about three seconds and brings it towards one loudness, quickly down and slowly up, and holds its peaks under −1 dB. A far draw is therefore neither buried nor too loud. While the track is stopped the level stays as it was, so tails ring as they were.

On the Brick Pro the sticks work on a CHOWN track as on every track: left stick is DJ filter and right stick manual modulator. Hold **Shift** and the left stick moves pad's cursor instead. The pad plays while the stick is pushed, held or not, and cursor moves faster the further the stick is pushed. It stays where you let it go. **Shift + left stick's click** turns HOLD on and off. Let go of Shift and the left stick is DJ filter again, from where it was.

There are 203 recipes in eight families: GLASS, BELLS, DRIFT, TIDE, SPECTRA, SWARM, DEEP and RUST. RECIPE row in TRACK SETTINGS steps through families: left / right give a recipe of the next or previous family, Enter another of the same one.

On LFO page the first nine destinations are X, VOICES, STEP, RATE, LENGTH, SPREAD, FM INDEX, MORPH and RELEASE. A session saved before build 203 keeps its CHOWN routes, and the ones that moved the second pad or X-FADE now move VOICES, STEP and RELEASE. In TRACK SETTINGS a CHOWN track has SOURCE, RECIPE, TUNE, filter, mix and fades. Snapshots, sessions and undo keep the whole patch.

## TESTY

Set track's SOURCE to TESTY and two signals, A and B, are joined by an arithmetic operation, bent by a mathematical function and filtered, as if they were voltages in an analogue computer. B is usually TESTY's own GENERATOR, an oscillator or an LFO. Fed with sound, TESTY is a processor: it chops, ring modulates, distorts and sweeps. With nothing fed, the GENERATOR is heard and it is a synthesizer.

- **ARGUMENT** is one of nine: A, B, A + B, A − B, B − A, A × B / 10, root of A² + B², A / |B| and 10 A / |B|. **FUNCTION**, one of six, then bends the result.
- **GENERATOR**: ten waves, as OSC (0.1 Hz to 20 kHz) or LFO, which can lock to the session's TEMPO. FUZZY makes it wander.
- **FILTER**: eight types, with CUTOFF and RESO, each also moved by GENERATOR.
- A GAIN, B GAIN, MIX, OUTPUT, SOFT CLIP and OVERSAMPLE complete it.

The track page draws A, B and output as three scopes, with ARGUMENT written under A and B and FUNCTION under output. Cells are in three panels, ARGUMENT, GENERATOR and FILTER: **Shift + left / right** choose panel.

### Inputs

**INPUT A** and **INPUT B** are in TRACK SETTINGS, under RECIPE. Left / right choose.

- **INPUT A:** OFF (TESTY plays by itself), SAMPLE, or TRACK 1 to 6.
- **INPUT B:** GENERATOR, SAMPLE, or TRACK 1 to 6.

SAMPLE is the track's own sample, looped. SAMPLE row appears under inputs when one of them reads it, and Enter there, or on the input, opens picker. TUNE, FINE and the octave change its speed, and GENERATOR's pitch when it is an OSC.

A TRACK is taken after its filter and fades, before its LEVEL and PAN. This means you can turn a feeding track's LEVEL to 0 and hear it only through TESTY. The feeding track has to play, because a stopped track feeds nothing. A track cannot feed itself. Two TESTY tracks can feed each other, but one hears the other a few milliseconds late.

No recipe or gesture changes inputs. Snapshots, sessions and undo keep them.

### Recipes and draws

There are 86 recipes in nine families: DRONE, TONE, RHYTHM, DRUMS, CHOP, MOVE, TUNE, DIRT and DUET. Each is named after what it does. They play at about the same level.

A draw takes a recipe that suits what is fed. With nothing fed it picks one that plays by itself; with A fed, one that lets A through; DUET mostly when B is fed too. When the first input is fed, or the last one taken away, and the patch cannot work that way, another is drawn. Oscillator pitches and ringing filters are brought to the nearest note of the key.

- **Hold X:** panel shown, drawn anew from its family's recipes.
- **Shift + hold X:** whole new patch from any recipe.
- **FUNC + hold X:** variation inside the family.
- **RECIPE** in TRACK SETTINGS: left / right give a patch of the next or previous family, Enter another of the same one.

On LFO page the first nine destinations are A GAIN, B GAIN, RATE, FUZZY, CUTOFF, RESO, GENERATOR to CUTOFF, GENERATOR to RESO, and MIX. Stop closes inputs and GENERATOR stands still, while what the filter holds rings out.

## CIRCUITS

Set track's SOURCE to CIRCUITS and it becomes two stereo preamplifier circuits whose inner points come out to metal plates. Six fingers on the plates join the points through the skin, and the circuits feed back into themselves: they sing, pulse, choke and crackle, and the pressure bends it. Fed with sound, the same touch becomes a processor. The circuits are simulated part by part.

- Each channel has nine plates: IN, BRIGHT IN, MID IN, DEEP IN, FEEDBACK, TONE, BRIGHT OUT, DEEP OUT and JACK. Plates with alike names differ by the capacitor behind them, so a bright one joined to another howls high and a deep one low.
- There are six fingers, three on each hand, and the two hands are joined through the body. Pressing harder lowers a finger's resistance and widens its contact. GROUND plate drains the hand.
- Amplifiers clip, and the harder they clip the more they choke their own input and pull the supply down. Slow pulses under singing tones come from this.

With one finger, or none, CIRCUITS is silent, because it takes two plates joined to make a loop.

Track page draws the two circuits as two fans of plates, bright ones at the bottom and deep ones at the top, with GROUND between them. Fingers sit on their plates, as large as they press, joined to their hand (left orange, right blue). Plates glow with their channel's level, and the inputs are named in the corners.

Cells are in four panels. **Shift + left / right** choose panel.

| Panel | Cells |
| --- | --- |
| FINGERS | Plate under each finger, or LIFTED |
| PRESSURE | How hard each finger presses |
| HANDS | MOTION (STILL, TREMBLE, TAP, STROKE, BREATH) with its AMOUNT, RATE and SYNC; SKIN, dry to wet; HANDS APART |
| CIRCUIT | GAIN 1 and 2, VOLUME 1 and 2, and INPUT, how loud inputs go in |

With INPUT low, the circuit's own howl wins; set high, what is fed drowns it. With SYNC on, MOTION locks to the session's TEMPO.

**INPUT A** (OFF, SAMPLE or TRACK 1 to 6) goes into the first circuit. **INPUT B** is AS A (the same sound into the second circuit as well), SAMPLE or TRACK 1 to 6. Both are in TRACK SETTINGS and work as on a TESTY track: SAMPLE row appears when an input reads it, a feeding track is taken before its LEVEL and has to play, and no recipe or gesture changes inputs.

TUNE, FINE and the octave scale every capacitor, so the whole circuit moves up or down. It sits in no key.

There are 120 recipes in ten families: VOICE, WHISTLE, GLIDE, PULSE, CHOPPED, STATIC, BURSTS, TAPS, CHOKE and DRIVE. They were found by playing thousands of touches through the circuit and keeping those that sound, stay alive when moved a little, and are least like each other. 96 sound by themselves. 84 suit something fed: they clearly change it and still let it be heard. CHOKE and DRIVE are silent by themselves, so they are drawn only when something is fed.

- **Hold X:** panel shown, drawn anew.
- **Shift + hold X:** whole new touch from any recipe that suits what is fed.
- **FUNC + hold X:** variation inside the family.
- **RECIPE** in TRACK SETTINGS: left / right give the next or previous family, Enter another of the same one.

As on TESTY, when the first input is fed, or the last one taken away, and the touch does not suit that, another is drawn. On LFO page the first nine destinations are PRESS (all fingers), SKIN, GAIN 1, GAIN 2, VOLUME 1, VOLUME 2, RATE, AMOUNT and INPUT. Stop closes inputs and lifts fingers, and what capacitors hold rings out. Snapshots, sessions and undo keep the whole touch.

## GARDEN

Set a track's SOURCE to GARDEN and it becomes twenty metal strings on four sprouts, with a contact microphone under each sprout and three small effect processors after them. Two hands play the strings. Strings, panels they stand on and processors' feedback make the sound together, and it is dark and close, full of the wood and metal of the thing.

<img src="assets/screens/granola-garden.png" width="1024" height="768" alt="GARDEN: four sprouts of strings, two hands on them, three processors against right edge" loading="lazy">

- **Strings.** Five on each sprout. TENSION sets how high the lowest sits, SCATTER how far apart the others are, DAMP how long they ring, and METAL how far their overtones stretch, as on wound metal. With TUNING on IN KEY every string goes to the nearest note of the session's key.
- **Sprouts.** SYMPATHY lets strings of a sprout feed each other through their bridge, so one string played makes the others hum; at the top they almost sustain each other. BODY goes from bare strings at 0 to mostly panel and box at the top.
- **Microphones.** MIC GAIN is their preamplifier. Pushed, it rounds off and thickens, and past the middle it breaks up. Microphones hear little below 40 Hz or above 2 kHz, and this is why GARDEN is so dark.
- **Processors.** LEFT, MIDDLE and RIGHT, each with seven programs, three knobs (X, Y and SIFT), MIX, CLOCK and LEVEL. LEFT and RIGHT have LONG DELAY, GRAIN DELAY, PLATE, SHIMMER, DIRT, PITCH DELAY and STUTTER. MIDDLE has TAPE DELAY, CAPTURE, CHOIR, PALINDROME, STRETCH, PITCH and STRETCH GLITCH. Each knob's cell names what it does in the program chosen: X on LONG DELAY is its TIME, on PLATE its PRE-DELAY.
- **ROUTING.** ROUTE is SIDE BY SIDE (the three in parallel, spread left, centre and right), L>M AND R, L AND M>R, or L>M>R (all in a row). FOLLOW (OFF, X, Y, SIFT or MIX) takes each processor's loudness onto that knob of the next one, as far as DEPTH.

A processor's **LEVEL** is how loud sound goes into it, not the dry. Up to the middle it fades the processor in; past the middle it drives the processor into clipping, and wet is brought back down so that clipping is heard rather than loudness. **SIFT** darkens what delays give out as well as what they feed back, and damps tails of PLATE and SHIMMER. **CLOCK** is the processor's own sample rate, from about 5 to 46 kHz. Slower makes every delay longer and sound grainier and darker, because its memory holds a fixed number of words. A program change fades out, clears memory and fades in.

**DEPTH** reaches across its whole knob. With FOLLOW OFF it does nothing, so its cell is dimmed.

A slow leveller keeps GARDEN near one loudness and rounds off peaks. That loudness follows the hands' FORCE, so a garden played softly stays softer, a quiet recipe is not buried, and a feedback burst does not jump out.

### Hands

Two hands, each with its own panel. Each plays on a cycle, set by RATE (0.1 to 20 times a second) or, with SYNC on, by a length in bars at session's TEMPO. On each turn CHANCE decides whether it plays, and a hand always plays on the turn it lands. Hands drift a little all the time, and a hand moved to another sprout or another gesture lifts before it lands there.

- **SPROUT:** which sprout it plays, or LIFTED.
- **GESTURE:** PLUCK, STRUM (across strings, down and up by turns), TAP (short knock that damps), RUB (fingers dragged along them), BOW (slow stroke that turns at the end of the cycle), SCRAPE (nail along the winding) or KNOCK (panel itself).
- **FORCE:** how hard. Harder is louder and sharper, and a hard pull bends the string sharp for a moment.
- **PLACE:** where along the string, near the end thinner and brighter, at the middle round and hollow. On a bow it is where the bow sits, on a rub how quickly fingers wander, on a scrape how close turns of the winding sit, and on a knock where on the box: near the edge a dry click, at the middle the boom.
- **SPREAD:** how many of the sprout's five strings it reaches.

### Track page

The track page draws four sprouts with their strings, each string glowing as it moves and each root with its microphone. Hands are discs on strings they play, as large as they press: the first orange, the second blue, the stick's white. Against right edge are three processors, drawn as flowers of seven petals, chosen program lit and glowing with what it puts out, and a line between two where sound goes on.

Cells are in seven panels. **Shift + left / right** choose panel, up / down cell, left / right change it. On a choice, FUNC + Enter steps it too.

| Panel | Cells |
| --- | --- |
| HAND 1, HAND 2 | SPROUT, GESTURE, FORCE, PLACE, SPREAD, RATE, SYNC, CHANCE |
| STRINGS | TUNING, TENSION, SCATTER, DAMP, METAL, SYMPATHY, BODY, MIC GAIN |
| LEFT, MIDDLE, RIGHT | PROGRAM, X, Y, SIFT, MIX, CLOCK, LEVEL |
| ROUTING | ROUTE, FOLLOW, DEPTH, INPUT (how loud what is fed goes in) |

TUNE, FINE and octave move every string. With TUNING IN KEY strings are moved first and then brought to the key, so they stay in it.

### Input

**INPUT**, in TRACK SETTINGS under RECIPE, feeds processors something beside strings: OFF, SAMPLE (track's own sample, looped) or TRACK 1 to 6. It works as on a TESTY track. A SAMPLE row appears when INPUT reads it, and TUNE, FINE and octave change sample's speed. A feeding track is taken before its LEVEL, so it can sit at LEVEL 0 and be heard only through GARDEN, and it has to play. A track cannot feed itself. No recipe or gesture changes INPUT.

### Recipes and draws

There are 157 recipes in fourteen families: CHOIR, LOOPS, GLITCH, DRONE, PERCUSSION, ZITHER, DUST, MACHINE, CASCADE, RUST, TIDE, SWARM, BELLS and ENGINE ROOM. Among them are bowed drones into endless reverb, knocked panels through crushed delays, plucks in key through pitch cascades, scrapes at lowest clocks. Each draw moves its recipe a little.

- **Hold X:** panel shown, drawn anew from another recipe of the family: hand, strings, processor or routing.
- **Shift + hold X:** whole new garden from any recipe.
- **FUNC + hold X:** variation inside the family.
- **RECIPE** in TRACK SETTINGS: left / right give a recipe of the next or previous family, Enter another of the same one.

On the Brick Pro, **Shift + left stick** is a third hand. Across, it moves over the twenty strings and plucks each one it crosses, as hard as it moves. Up bows the string under it, and down rests a palm on that sprout to damp it. Click knocks the panel. Let go of Shift and the hand lifts, and left stick is DJ filter again.

On LFO page the first nine destinations are FORCE, RATE and PLACE (both hands at once), DAMP, X LEFT, X MIDDLE, X RIGHT, MIX and CLOCK (all three processors at once). Stop lifts both hands and closes input, and strings and processors ring out. In TRACK SETTINGS a GARDEN track has SOURCE, RECIPE, INPUT, TUNE, FINE, filter, mix and fades. Snapshots, sessions and undo keep the whole garden.

## AUDREY

Set a track's SOURCE to AUDREY and it becomes a feedback drone instrument. Its engine is ported from open firmware; [credits and licences](app/third_party/audrey/README.md) are in the source.

<img src="assets/screens/granola-audrey.png" width="1024" height="768" alt="AUDREY: panel with its knobs, spiral round FEEDBACK lit" loading="lazy">

A string model is fed constant noise at −90 dB, too quiet to hear. What the string puts out goes through soft clipper, low pass and high pass, reverb and short delay, and back into the string. Below unity gain round that loop the noise is all there is, and that is silence. Past it the loop wakes and holds itself: a drone that howls, hums or sings, depending on where filters and delay sit. After the loop comes a tape echo whose REPEATS go past unity too.

Knobs have the panel's names and firmware's ranges.

- **FREQUENCY** is the string's note, MIDI 16 to 72.
- **FEEDBACK** is the loop's gain, −60 to +12 dB. The loop wakes at about −20 dB on the knob, because soft clipper's drive adds gain of its own.
- **BODY** is delay back into the string, 1 to 100 ms. Short, it is a second pitch beside FREQUENCY's; long, it turns the drone into a slow pulse.
- **LOWPASS** (100 Hz to 18 kHz) and **HIGHPASS** (10 Hz to 4 kHz) sit inside the loop, so they choose which partials the loop can hold, not only how bright it is.
- **DRY/WET** and **DECAY** are reverb. It is inside the loop too, so a wet loop feeds back through it. DECAY near its end holds reverb for ever.
- **MIX** is how much of the loop goes to echo, **TIME** is 50 ms to 5 s, and **REPEATS** its feedback, up to 150 %. Repeats pass through band pass at 800 Hz and soft clipper, so past unity they grow into a dark roar and stay there. TIME glides over half a second when it changes, as tape would.
- **!!** is the panel's switch. It halves TIME, and the glide between the two warps the pitch.
- **VOLUME**, then firmware's limiter.
- **KEY** is ours. IN KEY rounds FREQUENCY to the nearest note of the session's key, and left / right on FREQUENCY then step a semitone. FREE leaves it continuous, as on the panel.

The track page is a panel between two wooden cheeks: FEEDBACK the big knob in its spiral, FREQUENCY below it, LOWPASS, BODY and HIGHPASS along the bottom, DRY/WET and DECAY above BODY, REPEATS, MIX and TIME at the right with !! switch, and VOLUME by the jacks. Knobs turn as patch, LFOs and stick turn them. The spiral lights with the loop, TIME's arcs with echoes and VOLUME's with what comes out, and the lower jack lights when something is fed.

The panel takes the whole page, and each control is chosen on it. **Up / down** go to the next control of the section, **left / right** turn it, faster while held, and **Shift + cross** goes to the section that way. On a switch, left / right or FUNC + Enter flip it. The chosen control has a ring, and the strip along the bottom says its name and where it stands.

| Section | Controls |
| --- | --- |
| LOOP | FEEDBACK, KEY, FREQUENCY, LOWPASS, BODY, HIGHPASS |
| REVERB | DRY/WET, DECAY |
| DELAY | REPEATS, MIX, TIME, !! |
| OUT | VOLUME, INPUT (how loud what is fed goes in) |

TUNE and FINE move FREQUENCY. IN KEY rounds the knob's note before they are added, so a TUNE of whole octaves keeps drone in key.

### Input

**INPUT**, in TRACK SETTINGS under RECIPE, sums track's SAMPLE or another track into the loop beside the noise: OFF, SAMPLE or TRACK 1 to 6. With the loop asleep, AUDREY is a resonant processor; awake, what is fed pulls the drone around. It works as on a TESTY track: a SAMPLE row appears when INPUT reads it, a feeding track is taken before its LEVEL and has to play, and no recipe or gesture changes INPUT.

### Recipes and draws

There are 133 recipes in twelve families: HUM, HOWL, CATHEDRAL, TAPE STORM, WARP, GROWL, WHISTLE, FLUTTER, BREATH, SIREN, UNDERTOW and STATIC. The first, WAKING, is the firmware's own start with FEEDBACK turned up to where the loop wakes. Each recipe is brought to the same level by its VOLUME knob. CATHEDRAL and UNDERTOW land a little hotter, because their slow reverb swells keep growing. A draw takes a recipe and moves its knobs a little.

- **Hold X:** section in hand, its knobs as another recipe of the family has them.
- **Shift + hold X:** whole new drone from any recipe.
- **FUNC + hold X:** variation inside the family.
- **RECIPE** in TRACK SETTINGS: left / right give a recipe of the next or previous family, Enter another of the same one.

On the Brick Pro, **Shift + left stick** puts your hands on two big knobs. Across bends FREQUENCY up to an octave either way, and up and down push or pull FEEDBACK by up to 18 dB. Let go and they spring back. The click flips !!, and that stays as you left it. Let go of Shift and left stick is DJ filter again.

On LFO page the first nine destinations are FREQUENCY, FEEDBACK, BODY, LOWPASS, HIGHPASS, DRY/WET, MIX, TIME and REPEATS, each moving its knob up to half its turn either way. Stop turns FEEDBACK down and closes input, so the loop falls away and reverb and echo ring out. With DECAY or REPEATS at their ends they would ring for ever, so GRANOLA fades them out over the last two of twenty seconds, as it does every source's tail. In TRACK SETTINGS an AUDREY track has SOURCE, RECIPE, INPUT, TUNE, FINE, filter, mix and fades. Snapshots, sessions and undo keep the whole patch.

## LYRA

Set a track's SOURCE to LYRA and it becomes a drone synthesizer of eight voices, played by touch. A sensor isn't a gate with attack and release: it is a circuit closed by skin, and most of how LYRA is played comes from that.

<img src="assets/screens/granola-lyra.png" width="1024" height="768" alt="LYRA: black face, two hands' fingers lying across sensors 1, 2, 3 and 7" loading="lazy">

### Sensors

Each of the eight voices has a sensor of two contacts. A finger lying across both closes the circuit through skin, and that current charges the voice's envelope. This means the way you touch matters, not only whether you touch:

- **How hard.** Skin barely touching conducts very little, pressed flat a lot. A light touch opens a voice slowly and only part of the way; a firm one opens it in about a third of a second.
- **Where.** A finger at the top of a sensor touches the upper contact alone, at the bottom the lower one alone, across the middle both. PLACE is that position.
- **How many.** Every finger belongs to the same body, so current that enters through one lower contact can leave through any upper contact. A finger on an upper contact alone gives nothing by itself, and sounds as soon as another finger anywhere touches a lower contact. The more sensors are touched, the more ways current has to leave, so three fingers open each voice a little less than one finger alone.
- **SKIN** is how moist the skin is. Dry skin asks for a firmer touch.

When a finger lifts, the voice falls slowly and sings on for a good ten seconds. **FAST** lets it go in under a second, and it also asks for a firmer touch to open as far. **HOLD** is a level the envelopes of its four voices never fall below: turned up, they drone untouched.

### Voices

Each voice is an oscillator made of a capacitor charging between two thresholds. **SHARP** moves its sound from the curved triangle on the capacitor to the square at its switch, and an opening voice lifts its pitch by a few cents, a different amount in each. **TUNE** covers seven octaves above each pair's base (20 Hz for 1 and 2, 40 Hz for 3 to 6, 80 Hz for 7 and 8), **PITCH** moves four voices together and **VIBRATO** gives each voice its own slow wobble.

Pairs modulate one another. The modulation is current pushed into the capacitor rather than a change of frequency, so the wave bends as its pitch moves, and a low voice is pushed further than a high one by the same **MOD**. Driven to its end, a chain stutters and starts again at a slow rate, so MOD near its end acts like an LFO.

- **Source switch** of each pair: up, partner pair; centre, nothing; down, HYPER LFO, or whole output with TOTAL FB up.
- **34>56 78>12.** Down, pairs modulate each other in two loops (12 with 34, 56 with 78). Up, in one loop round all four.

### HYPER LFO, MOD DELAY and DISTORTION

- **HYPER LFO:** two squares, FREQ A and FREQ B. OR sums them, so it steps through three levels; AND multiplies them, so it pulses only while both are high. LINK lets A bend B's rate.
- **MOD DELAY:** two delay lines, each fed by voices and by the other's output. FB is loop gain; just over its middle the delay sings on its own. Each TIME has its MOD, from delay's own output (SELF) or from LFO. A turned TIME glides and bends pitch of what is inside, and the longer the time, the darker and grainier the line, as the delay chip's slower clock gives.
- **DISTORTION**, after the delay: DRIVE, MIX and VOLUME.

There is always a faint noise at the output, because nothing closes after it.

### Hands

Two hands play sensors, as GARDEN's hands play its strings. Each has a **PLATE** (its first sensor, or LIFTED), a **REACH** of one to four fingers from there, a **GESTURE**, **PRESSURE**, **PLACE**, **RATE** (or **SYNC** to tempo, in bars) and **CHANCE**, how often a step plays. Gestures are:

- **REST:** fingers lying still, breathing.
- **STROKE:** fast light strokes, which never open a voice far.
- **TAP**, **ROLL** (one finger after another) and **CHORD** (a few together, another few the next time).
- **SWELL:** pressing in slowly and letting go.
- **SLIDE:** one finger moving from sensor to sensor, the next touched before the last is left.
- **GRAZE:** barely touching.

A hand lifts all its fingers before it lands on other sensors or changes its gesture. On SLOW a voice would ring on long after each tap, so a rhythmic gesture (TAP, STROKE, ROLL, SLIDE, CHORD or GRAZE) turns pairs under the hand to FAST, as a player would. REST and SWELL leave them as they are.

### Track page

The track page is LYRA's black face. Along the top are HYPER LFO, MOD DELAY and DISTORTION boxes, then two HOLDs, TOTAL FB and VIBRATO, logo with recipe beneath it, source switches with lines to MODs they feed, four pair boxes and, along the bottom, eight sensors. A finger is drawn lying across a sensor as wide as the skin on it, the first hand warm, the second cold, and a sensor glows as its voice opens.

Cells are in nine panels. **Shift + left / right** choose panel, up / down cell and left / right value (Shift: further). TUNE steps a quarter tone (Shift: a fifth), or a semitone with IN KEY (Shift: an octave). FUNC + Enter flips a switch.

| Panel | Cells |
| --- | --- |
| HAND 1, HAND 2 | PLATE, REACH, GESTURE, PRESSURE, PLACE, RATE, SYNC, CHANCE |
| VOICES 1234, VOICES 5678 | TUNE, MOD and SHARP of each voice or pair |
| SWITCHES 1234, SWITCHES 5678 | source switches, FAST, PITCH, HOLD |
| HYPER LFO | FREQ A, FREQ B, AND / OR, LINK, 34>56 78>12, TOTAL FB, VIBRATO, IN KEY |
| MOD DELAY | TIME 1, TIME 2, their MODs, SELF / LFO, LFO's wave, FB, MIX |
| DISTORTION | DRIVE, MIX, VOLUME, SKIN, INPUT (how loud what is fed goes in) |

**IN KEY** is ours: it rounds every TUNE to the nearest note of the session's key.

### Input

**INPUT**, in TRACK SETTINGS under RECIPE, sums track's SAMPLE or another track into delay and distortion: OFF, SAMPLE or TRACK 1 to 6. It works as on a GARDEN or AUDREY track: a SAMPLE row appears when INPUT reads it, a feeding track is taken before its LEVEL and has to play, and no recipe or gesture changes INPUT.

### Recipes and draws

There are 161 recipes in sixteen families: ORGAN, DRONE, TWO LOOPS, ONE LOOP, FERAL, PULSE, SWARM, RESONANCE, SELF, CHORUS, GRIT, RAGA, BELLS, INSECTS, TIDE and MACHINE. The first, THE ORGAN, is the place to start: no modulation, voices tuned as an organ. Each recipe is brought to the same level by its VOLUME knob. A draw takes a recipe and moves its knobs a little.

- **Hold X:** panel shown, as another recipe of the family has it. On a hand it never draws a lifted hand: of the hands the family offers, it takes the one that plays most differently from this one.
- **Shift + hold X:** whole new patch from any recipe.
- **FUNC + hold X:** variation inside the family.
- **RECIPE** in TRACK SETTINGS: left / right give a recipe of the next or previous family, Enter another of the same one.

On the Brick Pro, **Shift + left stick** is your own finger. Across chooses the sensor under it (between two, a little of each); pushed up, how much skin presses. Let go and it lifts. Click latches the finger where it is, pressing as it pressed, like a weight left on the sensor; the next click lifts it. Let go of Shift and left stick is DJ filter again.

On LFO page the first nine destinations are PRESSURE and RATE (both hands at once), MOD and SHARP (all pairs), PITCH, HOLD, TIME (both lines), FB and DRIVE. Stop lifts hands and lets HOLD go: voices fall at their own pace and delay rings out with them. FB past its middle would ring for ever, so GRANOLA fades it out over the last two of twenty seconds, as it does every source's tail. In TRACK SETTINGS a LYRA track has SOURCE, RECIPE, INPUT, TUNE, FINE, filter, mix and fades. Snapshots, sessions and undo keep the whole patch.

## HUMUS

Set a track's SOURCE to HUMUS and it becomes a dual granular looper. It has two loopers of up to a minute of stereo each, with their own speed, slice and effect. It makes no sound of its own: it plays what other tracks feed it, or a sample.

<img src="assets/screens/granola-humus.png" width="1024" height="768" alt="HUMUS: looper 1 playing loop and looper 2 recording, LOOPER 1's controls below" loading="lazy">

### What feeds it

These are in TRACK SETTINGS (B):

- **INPUT 1** is what looper 1 hears: OFF or another track.
- **INPUT 2** is what looper 2 hears: AS INPUT 1, or a track of its own.
- **SAMPLE 1** and **SAMPLE 2** give a looper a sample to play as its loop instead of a recording. Right or Enter opens picker, Left takes sample away.

### Recording and playing

Nothing is recorded until you press LOOP. On track page the buttons are footswitches of the looper whose panel is shown (looper 1 on ROUTING and SETUP):

- **Enter** is LOOP. On an empty looper it starts recording; pressed again it closes the loop and plays it. From then on each press starts or ends an overdub. On a stopped looper it plays from the start.
- **Shift + Enter** is STOP.
- **Shift + FUNC + Enter** is CLEAR. Press Shift first.
- **FUNC + Enter** [locks](#locks) the chosen parameter.

Undo and snapshots leave these presses alone, and recorded loops are never saved. A session keeps patch, inputs and samples, so after loading one the loopers are empty except for their samples.

### Panels

**Shift + left / right** chooses panel, up / down its cell, left / right change it.

| Panel | What is on it |
| --- | --- |
| LOOPER 1 / 2 | FADE (what each overdub keeps of the loop under it), DIRECT (input heard through the looper), LOOP (its level), SPEED in eight steps from -4X to 4X, and SLICE with LENGTH and START, part of the loop that plays |
| EFFECT 1 / 2 | One of STRETCH, FILTER, LOFI, REVERB and PITCH, with its two values, on loop, input or both |
| ROUTING | Either looper recording what the other plays, and each one's side: BOTH, OUT 1 (left) or OUT 2 (right) |
| SETUP | LINK (looper 1's presses, controls or both work looper 2 too), WAIT (press waits for loop to come round), SYNC (recordings close on whole beats of session's tempo), SPREAD (effects in stereo) and TAILS (reverb rings on after its effect is switched off) |

### Recipes and draws

There are 74 recipes in fourteen families: MIRROR, BACKWARDS, SLOW, STUTTER, STRETCH, HAZE, SWEEP, DUST, ROOM, PRISM, RESAMPLE, DECAY, TAPE and STILL. Hold X draws panel shown from the same family, Shift + hold X a whole new patch, and FUNC + hold X a variation. No draw changes LINK, WAIT, SYNC, inputs, samples or loops.

On LFO page the first nine destinations are START, LENGTH and effect's two values for each looper, and FADE.

## KNOSSOS

Set a track's SOURCE to KNOSSOS and it becomes a semi-modular synthesizer: sine oscillator and a modulating one, wavefolder and filter, two falling envelopes, two generative sequencers of eight steps and patch bay.

<img src="assets/screens/granola-knossos.png" width="1024" height="768" alt="KNOSSOS: black panel at FILTER section, its knobs, two rows of sequencer lights, and chosen knob's name and value along the bottom" loading="lazy">

### Panel

The panel is the page, and it slides sideways to the section in hand. The chosen control has a ring, and the strip along the bottom says its name and where it stands.

| Control | What it does |
| --- | --- |
| Shift + cross | Section that way: OSCILLATORS, MIXER, WAVEFOLDER, FILTER and OUTPUT along the top; CLOCK, BUTTONS, SEQUENCERS, BITS and ENVELOPES along the bottom; PATCH 1 to 3 at the right |
| Up / down | Next control of the section |
| Left / right | Turn it, faster while held. On a switch FUNC + Enter steps it too |
| BITS | Cross walks two rows of lights, and Enter flips one |
| BUTTONS | Enter presses button |
| PATCH | Left / right choose which output goes into this input. Name in brackets is what is wired there with no cable |

Knobs turn with whatever moves them, and a dot then marks where the knob is set. In rows of lights, red is a step that is on, grey one that is off, green is where the head stands, orange is a step sounding there, and a white line shows where CORRUPT writes.

SYNC stands under TEMPO, WRITE under each row of lights, QTZ along the bottom and SPREAD beside ORDER switch, because they have no control of their own on the panel. ADVANCE and MIDI are drawn but do nothing.

### Sequencers

Each sequencer has eight bits. A bit is on or off and holds a voltage. A step that is on sends its trigger and its voltage; one that is off sends nothing, and the last voltage stays.

- **LENGTH** is 1 to 8, one for each sequencer. Two different lengths drift against each other.
- **CORRUPT** rewrites the pattern as it plays. Up to noon it changes voltages only, at most one step in four. Past noon it changes bits as well: at the end, half the voltages and half the bits.
- **WRITE** moves write head away from play head, so a change is heard that many steps later.
- **BIT FLIP** turns the bit under write head on or off. **BIT SHIFT** turns the pattern round its own length, one step at a time, and Shift + Enter puts it back.
- **CHAIN** joins the two into one strip of up to sixteen steps.
- **BUFFER** holds one pattern: Shift + Enter saves it, Enter recalls it. **RESET** returns both sequencers to the first step, and **TRIGGER** strikes both envelopes.
- **CV RANGE** sets how far voltages reach.

With SYNC on, TEMPO is a division of session's tempo. With SYNC off it runs freely.

What CORRUPT has made of a pattern belongs to the track, so a snapshot or session holds it as it was at that moment.

**QTZ** is the quantizer. It stands at SESSION KEY, and every recipe and draw keeps it there. Sixteen more settings follow it. A sequencer passes through it when its SEQ amount on the oscillator is fully up.

### Voice

- **VCO** is a sine, 16 Hz to 4.5 kHz. **MOD VCO** is a triangle, 0.75 Hz to 1.25 kHz, so it is an LFO at one end and a voice at the other. MOD-VCO FM is linear and goes through zero.
- **Mixer** takes VCO, RING (the two multiplied), MOD VCO and NOISE with its TONE. Levels past noon drive it into saturation.
- **VCW** is the wavefolder. FOLD folds the wave over, and BIAS moves it off centre, which brings even harmonics.
- **VCF** goes from low pass to band pass with MODE. RESONANCE does not take bass away.
- **ORDER** puts the two side by side (PARALLEL) or one into the other, and **BLEND** mixes them.
- **EG1** shapes pitch, FOLD and CUTOFF, and **EG2** the level. **TRIG MIX** decides which sequencer strikes them, and how hard.
- **SPREAD** makes it stereo. With SPREAD at nothing KNOSSOS is mono. Turned up, wavefolder goes to one side and filter to the other.

<img src="assets/screens/granola-knossos-patch.png" width="1024" height="768" alt="KNOSSOS: patch bay with three cables, CUTOFF input chosen" loading="lazy">

### Recipes and draws

There are 125 recipes in fifteen families: PATCH SHEETS, BELLS, KICKS, BONGOS, TWO VOICES, BASS, METAL, BIRDS, DRONES, BRUSHES, GLITCH, DUB, RITUAL, SEQUENCES and MAZES. A recipe sets knobs, cables and shape of the rhythm. Voltages are drawn each time, so a recipe never comes back with the same notes.

- **Hold X:** section in hand, drawn anew. On BITS and BUTTONS that is both patterns; on PATCH, one more cable or another in its place.
- **Shift + hold X:** whole new patch from any recipe.
- **FUNC + hold X:** variation inside the recipe.

On the Brick Pro, **Shift + left stick** plays the voice: across moves BLEND, up and down move FOLD and CUTOFF, and click recalls BUFFER.

On LFO page the first nine destinations are MOD VCO, FM, FOLD, BIAS, CUTOFF, RESONANCE, BLEND, DECAY and CORRUPT. Stop leaves the last note ringing.

## METALBOX

METALBOX is tuned percussion: kalimba, glockenspiel, celesta, vibraphone, xylophone, marimba, tubular
bells and what lies between them. One model covers all of them. It starts as a tine held in a clamp. Let go of the clamp and
it is a glockenspiel's bar, undercut it and it is a vibraphone's, make it of rosewood and it is a marimba's, roll it up and it
is a tubular bell.

It looks and plays as SYNTH does. It draws its own line in the session's key, shown as a piano roll under the cloud of grains.
MODE turns it to BALLSY or FUGITIVE, which play the tines live.

| To | Do this |
| --- | --- |
| Choose recipe | RECIPE in TRACK SETTINGS, left / right |
| Same recipe drawn again, with new line | Enter on RECIPE |
| New recipe and new line | SHIFT + hold X |
| Variation in the recipe | FUNC + hold X |
| New cloud, box or fugue | Hold X |

Its values are drawn and not shown. There are 151 recipes: each of the instruments above, mixtures of two or three of them
(KALIMBASPIEL, VIBRALESTA, MARIMBALIMBA), then rattling bolts, folded basses and drones held by the coil. Some
change while they ring: wood turns to steel (WOOD INTO STEEL), or a clang settles into a chord (FALLS INTO PLACE).

How long overtones last, and where a mallet lands, follow published measurements of real instruments, except for kalimba,
xylophone and celesta decays. We found none of those and estimated them.

A track keeps its SYNTH patch while METALBOX plays, and the other way round. Snapshots and sessions hold both.

## CORPUS

Set SOURCE to CORPUS and GRANOLA breeds an instrument out of your samples: a creature. Parts of different recordings become one sound, tuned and playable. MODE plays it as grains, BALLSY, FUGITIVE or BRICKLAYER.

It reads `AMALTHEA/SAMPLES/MUSIC` and `AMALTHEA/SAMPLES/VOICES`, where [HARVESTER](harvester.html) keeps what you choose. Your own WAVs work there too, up to 48 MB each. Samples are never changed. With nothing there, the track says NO SAMPLES.

| Way | What it does | Recipes |
| --- | --- | --- |
| GRAFT | Attack of one recording, body of another, noise of a third | PLUCK, MALLET, KEYS, BOW, PIPE, BASS, HUSK |
| BODY | One recording excites resonances measured in another | STRUCK, GONG, WOOD, RUBBED, BREATHED, SPOKEN |
| GESTURE | Loudness and brightness of one recording steer pieces of others, with pitch in steps | PHRASE, MURMUR, TURNING |
| SPLICE | Rough cuts, left audible | CUT, PATCHWORK, SHARDS |

Making one happens in the background. BREEDING and a bar show how far it is, and the creature you have plays on until the next is ready. Each sample is measured once, so the first creatures of a new collection take longest.

<img src="assets/screens/granola-corpus.png" width="1024" height="768" alt="CORPUS track while a new creature is made: BREEDING with its progress bar, recipe SHARDS below" loading="lazy">

| To | Do this |
| --- | --- |
| Another creature from any recipe, with a new line | Shift + hold X |
| One part drawn again, rest kept | FUNC + hold X |
| Next recipe | RECIPE in TRACK SETTINGS, left / right |
| Another creature of the same recipe | Enter on RECIPE |

**CURATION**, in TRACK SETTINGS, ON makes several candidates, turns down those that click, come out silent or have no clear pitch, and offers the best three as CREATURE 1 to 3. OFF makes one and plays it, whatever it is like, and is quicker.

**PARENTS** tab shows each part with the sample it came from. Left / right lock a part, so that draws keep it. Enter draws that part alone.

A saved session keeps its creatures on the SD card, in `AMALTHEA/CORPUS`, about 3.3 MB each. They come back the same if you add, change or delete samples later. Deleting a session leaves its creatures there.

## LUNA

Set SOURCE to LUNA and the track is [VAULT's LUNA](vault.html#luna): five square oscillators, gates, counters, shift registers and multiplexer, joined by patch cables.
It is played live, not read by grains.

<img src="assets/screens/granola-luna.png" width="1024" height="768" alt="LUNA track: panel with its cables, chosen socket's name and what it is fed by along the bottom" loading="lazy">

The panel is the page, and slides under your hand.

| To | Do this |
| --- | --- |
| Next control of the section | Up / down |
| Turn it, or next output for a socket | Left / right |
| Nearest section that way | Shift + cross |
| Take a cable, plug it in | Enter on a socket, arrows, Enter |
| Lock | Enter, or FUNC + Enter on a socket |
| Section drawn anew | Hold X |
| New patch from any recipe | Shift + hold X |
| Variation in the recipe | FUNC + hold X |

**Play** puts a finger on it. A recipe that goes by itself has its key held, and one made for keys plays its phrase round and round, in time. Phrases move with the session's ROOT, while oscillators are tuned by LUNA's own SCALE and
ROOT on the panel. Clocks keep the session's tempo.

MATRIX moves nine things, none of them a pitch: RELEASE of each channel, TILT, CTL1 and CTL2 of both effects, and FX MIX. On the Brick Pro, Shift + left stick moves CTL1 and CTL2 of the first effect. 109 recipes in nine families.

## THRIFTY

Set SOURCE to THRIFTY and the track is a whole drum kit: KICK, HAT, SNARE, BLIP and BASS, each with a loop of its own, all fed by one weak supply. A heavy kick leaves less for the next hat, so rhythm shapes the sound of the kit.
It is [DRUMATIC's THRIFTY](drumatic.html#thrifty), where its controls are described, with the same panel and the same 45 recipes.

<img src="assets/screens/granola-thrifty.png" width="1024" height="768" alt="THRIFTY track: supply as a tank, five voices with their curves and loops, kick's controls below" loading="lazy">

- **Shift + left / right** go to the supply or a voice, up / down to a control, left / right turn it. Shift + up / down change the line of controls.
- **Hold X** draws the voice chosen, sound and loop. On the supply it draws the supply and the whole kit's rhythm, and keeps the sounds.
- It keeps the session's tempo, with CLOCK from half to double. BASS and BLIP play in its key. TUNE moves the whole kit.
- MATRIX moves THRIFT, TANK, SPREAD, GATE, POKE, TILT, MELT, COLOUR and THIRST.
- On the Brick Pro, Shift + left stick moves THRIFT across and GATE up and down, and its click strikes the voice chosen.

## VAULT's synthesizers

CS-80, ARP 2600, BIOFIELD, SYNCLAVIER, WAVESTATION, VIRUS C, FS1R, K5000, VCS3, PLIANT, FIZMO, JD-990, ACXEL, GENDYN, STEAMPIPE and MASK1, which [VAULT](vault.html) holds, are ENGINEs of SYNTH, after TURN. The first ten used to be SOURCEs of their own; saved sessions and snapshots play as before. [LUNA](#luna) is a SOURCE of its own.

- **MODE at grains:** the synthesizer plays a line in the session's key, once, and the cloud reads that recording. While it plays it costs what
  any cloud costs.
- **BALLSY, FUGITIVE and BRICKLAYER** play the synthesizer itself, live. BIOFIELD then keeps to six voices, VIRUS C and FS1R to eight, K5000 to sixteen.
  When live synthesizers together take 45% of the time there is for sound, new notes are left out until there is room.

| To | Do this |
| --- | --- |
| Next family of recipes | FAMILY in TRACK SETTINGS, left / right |
| Another recipe of the same family | Enter on FAMILY |
| Next recipe, exactly as in VAULT | RECIPE, left / right |
| Same recipe, a little moved | Enter on RECIPE |
| Any recipe of that synthesizer, with new line | SHIFT + hold X |
| Variation of sound and line | FUNC + hold X |

A recipe's family decides the kind of line: pads, drones, basses, bells, leads or plucks. Their panels are in VAULT. Here you work on the
track. Each synthesizer's patch waits while another ENGINE or SOURCE plays, and snapshots, sessions and undo hold it.

WAVESTATION, VIRUS C, FIZMO and JD-990 are silent until their files are on the SD card. You supply those: VAULT's manual says what goes where for
[WAVESTATION](vault.html#wavestation), [VIRUS C](vault.html#virus-c), [FIZMO](vault.html#fizmo) and [JD-990](vault.html#jd-990).
JD-990's four ROMs can be obtained as dumps, or read from your own instrument.

ACXEL, GENDYN, STEAMPIPE and MASK1 need no file. ACXEL's TUNING, set to KEY, follows session's ROOT and SCALE, and so do GENDYN's strands. Samples of your own are taken apart in VAULT alone.

## LFO page (A)

**A** opens track's LFO page; A again returns to the track. Its two tabs, LFOS and MATRIX, are chosen with **F1 / F2**.

- **LFOS:** four LFOs, each drawn as its waveform, with SHAPE (OFF, SINE, TRIANGLE, RAMP UP, RAMP DOWN, SQUARE, STEPS, DRIFT), RATE (0.03 to 4.5 Hz) and PHASE. Up / down move through rows, left / right change them (Shift: larger steps).
- **MATRIX:** destinations down the side, four LFOs across. Move to a cell and press Enter; left / right then set how far that LFO moves that destination, −100 to +100 in steps of 5 (Shift: 25). Enter again ends the edit.

Destinations are the cloud's cells, TONE, PAN, WIDTH, CUTOFF, RESONANCE and the DELAY and REVERB sends; never LEVEL or PITCH. On the other sources the first nine destinations become that source's own, as described in its section. A bar that an LFO moves has a bright marker riding on it. On the Brick Pro the MATRIX has a fifth column, S, for the right stick (see On the Brick Pro).

**Hold X** on LFO page draws only the tab shown: new LFOs on LFOS, new matrix on MATRIX. **The die**, top right (up from the first row, then Enter), draws both tabs at once.

**Hold A** on track page switches the track's LFOs off; hold A again and they come back exactly as they were, routes included. While they are off, LFO page shows OFF and draws them still. Only the die replaces them.

<img src="assets/screens/granola-lfos-off.png" width="1024" height="768" alt="LFO page with LFOs switched off, drawn still and dim" loading="lazy">

## Variations (FUNC + hold X)

Hold **FUNC** and hold **X** for a variation: new patch inside the track's recipe. It sits between hold X (one module, channel or cloud) and Shift + hold X (whole new patch from any recipe). Each variation goes a different distance: on HOLOS always a large one; elsewhere mostly a small move, sometimes a larger one, now and then nearly a new draw. Popup names the recipe and says VARIATION. It works on track page and in TRACK SETTINGS.

- HOLOS, WEASEL and LILLIPUT vary their patch.
- A SYNTH or METALBOX track varies its sound and line; in BALLSY, FUGITIVE and BRICKLAYER the box, fugue or sequence stays.
- CORPUS draws one part of its creature again.
- ATOMSMASH moves towards another recipe of its family.
- CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS, KNOSSOS, LUNA and THRIFTY vary their patch inside the recipe's family. A CHOWN variation always goes some way, never only a nudge.
- A SAMPLE track varies its cloud or, in MANGLER, its mangle.

A variation keeps recipe, track's settings, its LFOs and its matrix.

## PERFORMANCE (hold B)

Hold **B** on track page, in TRACK SETTINGS or on LFO page, and PERF appears beside LB at the top. Now change anything: values, LFOs, random draws, MODE, mixer, octaves, key, effects, LIFEBLOOD, right stick's targets, or recall a snapshot. Hold B again and everything returns to how it was when PERF began. What plays keeps playing through the return, without jumps.

A snapshot stored during PERF keeps what you hear. A session saved during PERF saves the state from before it. Leaving GRANOLA ends PERF.

<img src="assets/screens/granola-perf.png" width="1024" height="768" alt="Track page with PERF lit beside LB" loading="lazy">

## Key and tempo

Every session has one ROOT and SCALE, set in SESSION SETTINGS. A blank session starts in a random one. SYNTH tracks (BALLSY, FUGITIVE and BRICKLAYER included) and HOLOS's sequencers play in it, and TESTY brings its oscillators and ringing filters to it. GARDEN's strings follow it with TUNING on IN KEY, AUDREY's FREQUENCY with KEY on IN KEY, and LYRA's TUNEs with IN KEY. KNOSSOS's quantizer stands at session's key. CHOWN and CIRCUITS sit in no key.

Samples are not analysed when they load, so GRANOLA does not know their pitch. Tune each one by ear with PITCH, TUNE and FINE to fit what SYNTH tracks play. Strings and HARMONY only ever use the key's root, fifth, octaves and third, so they stay in key whatever the sample.

The session's TEMPO, on the same tab, is 76 BPM in a blank session. It drives FUGITIVE, BRICKLAYER, ATOMSMASH tracks, a synced LFO on a TESTY track, a synced MOTION on a CIRCUITS track, a synced hand on a GARDEN track and KNOSSOS's sequencers with SYNC on. Everything else keeps its own time: a SYNTH recipe in GRAINS has its own tempo, and a cloud has none.

## Fade in and fade out

FADE tab in TRACK SETTINGS sets how long a track takes to rise to its level when Play starts it (FADE IN) and to fall to silence when Play stops it (FADE OUT). Both go from OFF to a minute (left / right a step, Shift four steps). They follow a gentle curve, so material enters and leaves smoothly.

A fading track keeps playing until it is silent, and Play pressed in the middle of a fade turns it round without a jump. At OFF a track starts and stops at once. Sessions and snapshots keep both settings.

<img src="assets/screens/granola-settings-fade.png" width="1024" height="768" alt="TRACK SETTINGS' FADE tab: FADE IN and FADE OUT, each drawn as ramp" loading="lazy">

## Mixer (FUNC + Bank)

**FUNC + Bank** opens mixer: fader for each track shown, each with a meter. It opens on the track you were on. Left / right choose track, and up / down move its fader at once (Shift: ten times further). FUNC + Bank again, Back, A or B return to the track.

The fader is the track's LEVEL, the same as the track page's LEVEL and the LEVEL row in TRACK SETTINGS, so snapshots keep it. A mark sits at 75 %.

The mixer has faders only: there is no MUTE, no SOLO and no edit mode. Sessions saved with a track muted or soloed load with every track heard. To silence a track, turn its fader down. To hear a track only through a TESTY, CIRCUITS, GARDEN, AUDREY, LYRA or HUMUS track it feeds, turn its LEVEL to 0, because those inputs take the track before its LEVEL.

## Snapshots (Bank)

**Bank** opens SNAPSHOTS, 64 slots in an 8 × 8 grid, laid out as SESSIONS is. Cross chooses a slot; tap Bank to recall it, hold Bank to store into it. An empty slot takes no memory.

A snapshot holds the whole machine as it was when stored:

- every track: its sound and level, its sample or SYNTH with engine, recipe and melody, its LILLIPUT, WEASEL, HOLOS, ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS, KNOSSOS, LUNA or THRIFTY patch, its CORPUS creature, BRICKLAYER notes, locks, the TESTY, CIRCUITS, GARDEN, AUDREY, LYRA and HUMUS inputs (but not HUMUS's recorded loops), MODE, MIN LOOP, octave, OUT, right stick's targets and turn, and whether it plays;
- key and TEMPO;
- delay, reverb and compressor;
- whether LIFEBLOOD is on, and LIFEBLOOD's network with its settings.

Recalling a snapshot starts and stops tracks as they were when it was stored. It loads any sample that differs (the old one plays until the new one is in) and renders a SYNTH again when its sound, melody or key changed. Sessions saved when there were 32 slots open with their snapshots in the first 32. Snapshots stored before build 131 leave play alone. Snapshots in sessions saved before build 111 held only sounds and still recall those alone; store them again to make them whole.

## Sessions (Shift + Bank)

**Shift + Bank** opens SESSIONS, 64 slots in an 8 × 8 grid. Tap Bank to load selected slot, hold Bank to save into it. Loading a session starts nothing.

A session keeps samples, every track, snapshots, effects, SPEAKERS settings and LIFEBLOOD. LIFEBLOOD's part of a session saved by build 192 or later does not open in older builds, because its SNAPSHOTS bank grew to 64. Leaving GRANOLA offers to save it, and coming back starts blank.

Up from the top row of slots reaches the **+**. Enter on it gives a new, blank session, as after a restart: nothing playing, no session loaded, LIFEBLOOD blank, a new random key, 76 BPM. No saved session is touched. Down, left or right return to slots.

### Session settings

**Enter** on SNAPSHOTS or SESSIONS page opens SESSION SETTINGS. F1 / F2 move between tabs, up / down choose a row, left / right change it (Shift: ten times further). Enter, B or Back return to the track.

- **KEY:** ROOT, SCALE and TEMPO (10 to 300 BPM).
- **DELAY:** TIME, FEEDBACK, TONE and LEVEL.
- **REVERB:** DECAY, PREDELAY, WIDTH, LOW, HIGH and LEVEL.
- **COMP:** COMPRESSOR (OFF or ON), PROFILE, THRESHOLD, RATIO, ATTACK, RELEASE and MAKEUP (see Compressor below).
- **SPEAKERS:** which channel each output plays, and ALIGN (see Speakers and outputs below).

DELAY's **TONE** colours echoes. FLAT sits in the middle of its bar. To the left echoes turn DARK (low-pass, down to 200 Hz), to the right BRIGHT (low cut, up to 3 kHz). It works inside delay's feedback loop, as on tape and analogue delays: the first echo is coloured and each repeat a little more, so dark echoes keep darkening as they fade.

<img src="assets/screens/granola-settings-delay.png" width="1024" height="768" alt="DELAY tab with TONE set to DARK, its bar growing left from the middle" loading="lazy">

### Compressor

COMP tab holds a compressor for the whole mix, before DELAY and REVERB return. It is OFF in every new session. Left and right get the same gain, taken from the louder of the two.

**PROFILE** sets all five knobs beneath it at once. Turn one of them and PROFILE reads CUSTOM. MAKEUP adds up to 18 dB after the compressor.

| PROFILE | What it does |
| --- | --- |
| GLUE | Holds mix together, lets peaks through |
| CLEAN | Works on loudest moments alone |
| PUNCH | Lets attack through, holds body |
| TIGHT | Quick and short |
| LEVEL | Slow; brings quiet and loud parts nearer |
| LOUD | Dense, close to limiter |
| BREATH, TAPE BED, DRONE, HAZE | GRANOLA's own, with slow releases, 0.4 to 1.5 s |
| SPARKS, CRUSHED | GRANOLA's own, quick and hard |

Sessions and snapshots keep ON / OFF and every knob. A session saved before build 274 opens with its compressor ON at the values it had. In a PARLIAMENT seat this compressor rests, and
PARLIAMENT's works on the whole.

## Stopping

Stopping a track ends its notes and lets every tail ring out: a HOLOS rack's release, echoes and rooms, WEASEL's space, LILLIPUT's send effects, MANGLER's echo, CHOWN's reverb, what TESTY's filter and CIRCUITS' capacitors hold, GARDEN's strings and processors, AUDREY's reverb and echo, LYRA's voices and delay, and master DELAY and REVERB.

## LIFEBLOOD inside GRANOLA

**Y** opens [LIFEBLOOD](lifeblood.html) with the six tracks as its inputs, and switches it on the first time. Its controls are LIFEBLOOD's own, Play included, which switches BYPASS. Bank opens its snapshots and Shift + Bank its settings. It has no USB input and no sessions of its own: it is saved with the GRANOLA session.

**Back** returns from LIFEBLOOD's inner pages to its field, then from the field to the track. On the field, **F1** (lit amber there, with F2 a dim white) also returns to the track. The network keeps playing until you leave GRANOLA, and DELAY and REVERB follow it.

## Recording (Shift + A)

**Shift + A** arms [RECORDER](recorder.html) without leaving GRANOLA. A red frame surrounds the screen, dim while armed and solid while a take runs, with ARMED, REC and the time, or TAIL at the bottom.

A take starts when a track starts playing and keeps the tail after the last one stops, until the output stays below −90 dBFS for a second or RECORDER's TAIL limit is reached. Takes go into the loaded RECORDER session, or into RECORDINGS when none is loaded. Each take records the mix as you hear it and, when the session is set to + STEMS, one stem per track that has a sound. Stems are taken before LIFEBLOOD and master DELAY, REVERB and COMP. Shift + A again disarms recorder; leaving GRANOLA disarms it too.

## Undo and redo

GRANOLA remembers its last twenty changes. **FUNC + F1** undoes and **FUNC + F2** redoes. Or hold **Shift**, then also hold **FUNC**: F1 and F2 light green. **F1** undoes the last change and **F2** redoes it; keep both held to step further.

- Every random draw is a step, as is a value changed, a snapshot recalled, a LIFEBLOOD network grown, or a click of the Brick Pro's right stick. A direction held on one value counts as one step. Turning the right stick is not a step.
- Storing a snapshot is not a step, because it is a save. Undo never takes away a snapshot you have stored.
- Popup names what came back, with UNDO or REDO large beneath it, or NOTHING TO UNDO.
- Play is never a step, and undo leaves what is playing as it is. The exception is a recalled snapshot: undoing it brings back everything, what was playing included.
- An undone sound comes back as a snapshot brings it back: samples load again, synths are rendered again, racks are rebuilt.
- Entering GRANOLA, loading a session or starting a blank one begins a new history. Saving and loading are not steps.

<img src="assets/screens/granola-undo.png" width="1024" height="768" alt="GRANOLA with UNDO popup: NEW CLOUD above large UNDO" loading="lazy">

## Speakers and outputs

GRANOLA can put its tracks on separate outputs: Brick's own two, Elektron Outbox 8's eight, and the left and right of each Bluetooth speaker playing. It does this with channels, numbered 1 to 16. Each output plays one channel, and each track plays on one channel or a pair of them.

### SPEAKERS tab

**SESSION SETTINGS, SPEAKERS** lists every output there is: BRICK L and R (jack, or speaker when nothing is plugged in), Outbox's outputs 1 to 8 while one streams, and each Bluetooth speaker by its name. Up / down choose an output, left / right its channel: OFF, then 1 to 16. Several outputs may play the same channel. Each output shows its channel in that channel's colour, with its level beneath.

An output you have not set takes a default. The Brick plays 1 and 2. A Bluetooth speaker playing alone plays 1 and 2 as well. Every other output takes the next free channel from 3 upwards, Outbox's outputs first and then speakers in the order they connected. The first change you make by hand writes down every output's channel, so the others stay where they were. Settings are saved with the session.

**ALIGN**, at the bottom of the tab, deals with Bluetooth's delay of about 0.2 s. On (50 to 500 ms, 200 to start), the Brick and Outbox wait that long, so every output plays together. Off, wired outputs play at once, and the Brick goes quiet when a Bluetooth speaker plays one of its channels, so the same sound is not heard twice.

### Track's OUT

**OUT**, last row of TRACK SETTINGS' MIX tab, sets where the track plays: pair (1-2, 3-4 and on to 15-16) or single channel (1 to 16). On a pair the track's left goes to the first channel and its right to the second. On a single channel the track plays in mono. Left / right offer only OUTs whose channels some output plays, and 1-2 is always offered. A track whose channels no output plays falls back to 1-2, and its row shows PLAYS ON 1-2. Snapshots and undo keep OUT.

While every track is on 1-2, GRANOLA plays its stereo mix as before. When any track plays elsewhere:

- A track is taken after its whole chain: grains, BODY, filter, LEVEL and PAN.
- Every channel carries master effects. Each track gets the compressor as the mix has it, and its share of the one DELAY and REVERB, set by its own sends. A track with its sends at 0 comes out dry, and a track's tail stays on its channels after it stops. Nothing is run twice, so the Brick's load barely changes.
- Every channel has its own limiter.

Sessions saved before build 189 had an OUTBOX tab in its place. Its routing is not carried over, so set the tracks' OUT again.

### Connecting Outbox 8

Switch USB AUDIO IN on first, in SETTINGS on USB tab (F1 / F2 move between tabs). Off, the USB-C port never looks for an Outbox and stays a plain computer connection. It is off by default, because while the port looked, even with nothing plugged in, it turned host for a few seconds every minute and Bluetooth speakers dropped sound each time.

1. Power Outbox from its USB POWER port, with a charger or computer.
2. Open GRANOLA with nothing plugged into the Brick's USB-C port. After three seconds the port turns into a host.
3. Connect Outbox's USB DATA port to the Brick. Its light turns blue and OUTBOX 8 CONNECTED appears.

If Outbox was plugged in first, unplug it and plug it in again. A computer plugged in while GRANOLA hosts the port gets it back after a few seconds, and leaving GRANOLA returns the port to the computer too.

GRANOLA reads Outbox's setup and never changes it. The bottom line of SPEAKERS tab shows its OS version, or what its profile does to outputs, to fix in Elektron's own setup page.

### LIFEBLOOD's lanes

With LIFEBLOOD playing (not bypassed), its OUT becomes six lanes, and lane 1 plays where track 1 plays, lane 2 where track 2 plays, and so on. While any track is off 1-2, the field draws OUT as six ports on the right, each named after its track's OUT. A track passing straight through keeps its own lane. Every other vessel into OUT is given a lane at random, drawn again whenever the network grows (X) or rewires (A). This means the network's effects wander across channels. Bypassed, each track plays its own OUT again.

<img src="assets/screens/granola-lifeblood-lanes.png" width="1024" height="768" alt="LIFEBLOOD inside GRANOLA with OUT split into six lanes" loading="lazy">

## GRANOLA in PARLIAMENT

A GRANOLA track can also sit in a seat of [PARLIAMENT](parliament.html), which hosts several appliances at once. A seat draws any source that needs no sample, ATOMSMASH, CHOWN, GARDEN, AUDREY, LYRA, KNOSSOS, METALBOX, LUNA, THRIFTY and SYNTH with VAULT's synthesizers among them. FUGITIVE, BRICKLAYER, ATOMSMASH, a synced TESTY LFO, a synced CIRCUITS MOTION, a synced GARDEN hand and KNOSSOS with SYNC on play at PARLIAMENT's tempo. With no sample chosen, an ATOMSMASH seat's LOOP and STREAM play NOISE. On a TESTY, CIRCUITS, GARDEN, AUDREY or LYRA seat, TRACK inputs are the other GRANOLA seats.

## On the Brick Pro

### Left stick

Brick Pro's left stick is a DJ filter: turned like a knob, counter-clockwise is low pass and clockwise band pass, then high pass. Unlocked, it filters the whole of GRANOLA. Clicking the left stick locks it to the track chosen. The track is filtered before its sends, so its delay and reverb hear it filtered. Click again to unlock; leaving GRANOLA unlocks it too. The [manual](manual.html#dj-filter) has details.

On a CHOWN, GARDEN, AUDREY, LYRA, KNOSSOS, LUNA or THRIFTY track page, holding Shift gives the left stick to the source, as its section describes, and its click with it. Let go of Shift and it is DJ filter again, from where it was.

### Right stick

The right stick is a fifth modulator for the selected track, turned by hand. It moves only MATRIX destinations that no LFO moves, so it works on every SOURCE: through the first nine destinations it reaches the cloud and each source's own macros, and below them PAN, WIDTH, CUTOFF, RESONANCE and the DELAY and REVERB sends.

1. **Click it** to draw 3 to 10 targets among free destinations, each with its own depth, some up and some down. The popup says how many, or NOTHING FREE when an LFO already moves every destination.
2. **Turn it** like a knob to move them all: clockwise up, the other way down. It starts from the middle, where the track's own values are, and a turn and a half takes it to an end. Values glide, so turning never steps.
3. **Shift + click** lets targets go where they are.

While you turn it, a popup shows the turn as a bar from the middle, left down and right up, with targets as squares beneath. On MATRIX page its depths are a fifth column, S, in white. On a track page, a value the stick moves has a small white square.

**Hold FUNC** and the stick works on every track with a SOURCE at once; empty tracks are left alone. FUNC + click draws each track its own targets, FUNC + Shift + click lets them all go, and FUNC + turning turns every track by the same amount. The popup then has a row for each track, with its bar and its targets.

- It works with LFOs switched off. An LFO given a route later, by hand or by a draw, takes that destination from the stick.
- It works on track pages, in TRACK SETTINGS, on LFO page and in the mixer. It does nothing in LIFEBLOOD.
- A click is a step of undo; turning is not. Snapshots and sessions keep targets and turn. In PERFORMANCE they return to how they were when PERF ends, like everything else.
