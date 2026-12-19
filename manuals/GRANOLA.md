# GRANOLA

GRANOLA is a granular instrument of up to six tracks. Each track plays a cloud of grains drawn from a sample on the SD card, through a BODY of strings tuned to the session's key. The waveform is the main picture: it shows the playhead, each grain as it starts, and the lit stretch where grains may start.

A track can also take its sound from a synthesizer instead of a sample. There are fourteen sources in all: SAMPLE, SYNTH, LILLIPUT (a no-input mixer), WEASEL (a West Coast voice), HOLOS (a whole synthesizer drawn as a rack of modules), ATOMSMASH (a glitch sequencer), CHOWN (clouds of short FM notes), TESTY (two signals joined by arithmetic), CIRCUITS (two feedback circuits played by touch), GARDEN (strings, contact microphones and processors), AUDREY (the Audrey II feedback drone, by Infrasonic Audio and Synthux Academy, ported from its open firmware), LYRA (SOMA's LYRA-8, played by touching its sensors), HUMUS (a dual looper, after drolo FX's Kanopi) and KNOSSOS (Moog's Labyrinth, with its two generative sequencers). TESTY, CIRCUITS, GARDEN, AUDREY and LYRA can also process the track's sample or other tracks, and HUMUS plays only what it is given. A SAMPLE track can also be played by MANGLER instead of grains, and a SYNTH track by BALLSY or FUGITIVE. Each has its own section below.

<img src="assets/screens/granola.png" width="1024" height="768" alt="GRANOLA: a sample's waveform with its playhead and grains, and ten parameters as bars" loading="lazy">

## Opening and leaving

GRANOLA is on the first home page, the third icon of the bottom row. Select it and press **Enter**.

It always opens blank and stopped: one empty track, no session loaded, LIFEBLOOD blank. A blank session gets a random root and scale, and a random TEMPO between 10 and 300 BPM (the tempo only matters to ATOMSMASH tracks and to what is synced on TESTY, CIRCUITS, GARDEN and KNOSSOS). Nothing of a previous visit is kept, and nothing is saved unless you save it.

To leave, hold **FUNC** first, then also hold **Shift**. The reverse order is undo, described at the end. A prompt asks CANCEL / OK; OK then asks SAVE BEFORE EXIT?, NO / YES. YES saves into the loaded session slot (or the selected one) and returns home; NO discards the workspace.

## Buttons

This manual names the Brick's buttons by what they do.

| Button | Name here | In GRANOLA |
| --- | --- | --- |
| D-pad | Cross | Choose a cell; change its value |
| Start | Enter | Open, confirm, or the source's own action |
| Menu | Play | Start or stop the track |
| Select | Bank | Snapshots; with Shift, sessions; with FUNC, the mixer |
| L1 | Shift | Hold for the second parameter, larger steps and other gestures |
| R1 | FUNC | Hold for variations and the mixer |
| L2 | Back | Return to the track page |
| R2 | Home | Return to the track page |
| F1 / F2 | F1 / F2 | Previous / next track, or the + after the last |
| X, Y, A, B | X, Y, A, B | Random draws, LIFEBLOOD, the LFO page, TRACK SETTINGS |

"Hold" means 0.8 s unless stated otherwise. A held button acts once, and letting it go does not act again.

## The track page

Each track has ten cells. **Up / down** choose a cell, **left / right** change it, and Shift with left / right moves ten times further. **F1 / F2** change track. Each change shows its value and its bar as a large popup; SHAPE also draws the grain's envelope as it changes.

A blank session shows one track, as DRUMATIC shows one row. The **+** after the last track's tab adds the next: F2 past the last track (or F1 from the first) reaches it, and Enter adds the track, empty, and selects it. Tracks can be added up to six, after which the + is gone. The + is on the track page and in TRACK SETTINGS. A track not added yet never plays. Snapshots, sessions and undo keep how many tracks are shown, and a session or snapshot saved before build 217 shows every track that has a sound.

<img src="assets/screens/granola-tracks-one.png" width="1024" height="768" alt="A blank GRANOLA session: track 1 and the + to add the next" loading="lazy">

Three cells hold a second parameter. Hold **Shift** and SPRAY becomes WIDTH, BODY becomes TONE, and LEVEL becomes PAN; the cell's name changes while Shift is held, and left / right then set the second parameter.

| Cell | What it does |
| --- | --- |
| POSITION | The playhead, anywhere in the sample |
| SCAN | How the playhead travels while playing: backwards x2, still at the centre, forwards x2 |
| SIZE | Grain length, 5 ms to 1 s |
| DENSITY | 1 to 120 grains a second |
| SPRAY | How far from the playhead grains may start, up to 2 s |
| WIDTH (Shift on SPRAY) | How far the grains spread across the stereo image |
| SHAPE | The grain's envelope, from SMOOTH through FLAT to STRUCK |
| HARMONY | The share of grains moved to an octave or a fifth |
| BODY | How much of the sound the strings take |
| TONE (Shift on BODY) | Below the centre a resonant low-pass closes; above it a high-pass opens |
| PITCH | Transposes the grains a semitone a click (Shift: an octave), −24 to +24 |
| LEVEL | The track's level |
| PAN (Shift on LEVEL) | The track's place from left to right |

**Play** starts and stops the track you are on; its tab at the top shows a triangle while it plays. **Shift + Play** starts every track shown, or stops them all if any is playing.

### Octave

**Shift + up / down** moves the track an octave up or down, three octaves at most either way. It works on a sample, a MANGLER track, a SYNTH track (the whole melody moves), ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN (every string moves), LYRA (every voice moves) and HUMUS (both loopers' speed moves), and it is heard at once. It does not apply to LILLIPUT, WEASEL, HOLOS, AUDREY or KNOSSOS, where Shift and the cross choose a module or a section instead. On AUDREY and KNOSSOS, TUNE in TRACK SETTINGS reaches two octaves either way. A large overlay shows the arrow and the octave for a moment, and the track's tab keeps a small +1 or −2 while it is moved. Sessions and snapshots keep it.

<img src="assets/screens/granola-octave.png" width="1024" height="768" alt="The OCTAVE overlay: an arrow up and +1, the track's tab marked +1" loading="lazy">

### Random draws with X

X has three gestures. Each one draws from the track's recipes, never at random over every value.

- **Hold X:** a new cloud for the track (LEVEL, TUNE and FINE are kept). On a MANGLER track it draws a new mangle, on BALLSY a new box, on FUGITIVE a new fugue, on LILLIPUT the selected channel, on WEASEL and HOLOS the chosen module, on ATOMSMASH, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS and KNOSSOS the part on the panel shown, and on CHOWN the pad's cursor.
- **Shift + hold X:** a whole new patch from any recipe. On a SYNTH track that is a new sound and a new line; on LILLIPUT, WEASEL, ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS and KNOSSOS a new patch; on HOLOS a new synthesizer. On a SAMPLE track it acts as hold X.
- **FUNC + hold X:** a variation inside the track's recipe, on any source (see Variations below).

## TRACK SETTINGS (B)

**B** opens TRACK SETTINGS for the selected track; B again returns. The settings are in four tabs. **Shift + F1 / F2** move between the tabs, while F1 / F2 alone still change the track. Up / down choose a row, left / right change it (Shift: ten times further).

- **SOURCE:** SOURCE (SAMPLE, SYNTH, LILLIPUT, WEASEL, HOLOS, ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS or KNOSSOS), then what the source needs: ENGINE on a SYNTH track; SAMPLE, SYNTH or RECIPE; TAPE on WEASEL and ATOMSMASH; INPUT A, INPUT B and, when an input reads it, SAMPLE on TESTY and CIRCUITS; INPUT and, when it reads it, SAMPLE on GARDEN, AUDREY and LYRA; INPUT 1, INPUT 2, SAMPLE 1 and SAMPLE 2 on HUMUS; MODE (GRAINS or MANGLER on a SAMPLE track, GRAINS, BALLSY or FUGITIVE on a SYNTH track); MIN LOOP on a MANGLER track.
- **TONE:** TUNE (semitones, −24 to +24; Shift moves an octave), FINE (cents, −50 to +50), RING (how long the strings ring), and FILTER (OFF, LOW PASS, HIGH PASS, BAND PASS, NOTCH) with its CUTOFF and RESONANCE.
- **MIX:** LEVEL, PAN, WIDTH, the DELAY and REVERB sends, and OUT, the channels the track plays on (see Speakers and outputs below). LEVEL is the same as the track page's LEVEL and the mixer's fader.
- **FADE:** FADE IN and FADE OUT (see below).

A tab shows only the rows that apply. LILLIPUT has no TUNE or FINE, and HOLOS, WEASEL, ATOMSMASH and CHOWN have no FINE. RING belongs to the strings of the cloud, so it appears only on a track played as grains.

**Enter** on a row that only chooses (SOURCE, MODE, ENGINE, OUT, and the rows of values such as TUNE, LEVEL or the filter) returns to the track, as Back does. Left / right make the choice. On SAMPLE, TAPE, RECIPE and the inputs, Enter keeps its own job: the picker, or another recipe of the same family.

The sends are yours alone. A track starts with its DELAY and REVERB sends at 0, and no draw sets them: a new patch or a variation from any SOURCE leaves them where you put them. A new patch therefore has reverb only when its engine has a reverb of its own.

<img src="assets/screens/granola-settings-tone.png" width="1024" height="768" alt="TRACK SETTINGS, TONE tab: TUNE, FINE, RING, FILTER, CUTOFF and RESONANCE" loading="lazy">

Switching SOURCE to a source the track has never played draws it a patch from a recipe. Switching back keeps what it had, so a track can go from SAMPLE to SYNTH and back and still have its sample.

### The sample picker

**Enter** (or right) on SAMPLE opens the picker, which reads the card's sample archive, `AMALTHEA/SAMPLES`. It works on two levels.

1. **The folders.** The top folders (MUSIC, VOICES, and any of your own) are tabs: left / right move between them. Under each are its folders, such as the HARVESTER's characters and topics, with how many samples each holds. Up / down choose one, Enter opens it.
2. **The samples.** Up / down move through them (Shift: five at a time), and each is heard as soon as the cursor rests on it. Left / right go to the previous or next folder. **Enter** loads the sample into the track.

**Back** goes up from a folder's samples to the folders (the sample heard stops), and from the folders to the track page. **B** returns to TRACK SETTINGS from either level. A track that already has a sample opens the picker on it. GRANOLA keeps the first 40 s of a sample.

<img src="assets/screens/granola-picker-folders.png" width="1024" height="768" alt="The sample picker's folders: MUSIC and VOICES as tabs, characters with their sample counts" loading="lazy">

## SYNTH

Set a track's SOURCE to SYNTH and it plays a melody through a synthesizer instead of a sample. The melody is never heard straight: it is recorded into the track and the grains play it, as they would a sample. Where the waveform was, the track page shows the melody as a step sequence, each note a block at its pitch, with the playhead and the grains over it.

The **ENGINE** row, after SOURCE, chooses the synthesizer:

- **HYBRID:** Amalthea's 4-OP operators and HIVE's swarm, joined through one shared filter, envelope and drive. 33 recipes: keys, plucks, winds, voices, pads, drones, bass, leads, metals and noise.
- **RINGS:** Amalthea's Mutable Instruments Rings resonator, as in the TRACKER. Its 26 recipes are its families: glass bowls, bells and gongs, bowed metal and strings, sympathetic drones, harps and plucks, FM tines and chimes, quantized chords, cathedral strings and the six Disastrous Peace string machines. Each note strums it, and the bowed families are bowed for as long as the note lasts. Its sympathetic strings are tuned to the session's root, and it plays in stereo.
- **FIBER:** its 87 tonal families (basses, pads, strings, keys, organs, leads, plucks, bells, drones, textures, metal hits). The drum kit is left out, because a melody of kicks and hats makes no sense here.
- **ANIMA:** 28 families: hazes, choirs, bowls, bells, swarms, drifts, embers and others.
- **RUSSOLO:** 43 families of glitch, noise, bits and logic-gate tones.
- **OBRADOR:** the Oberheim-style polysynth's 20 families: strings, brass, PWM pads, basses, sync leads, keys, drones, swells, metal.

The melodies come from VASCULAR. The sound and the melody are drawn together in the background; the track page shows only the usual grain cells.

The **SYNTH** row in TRACK SETTINGS shows the recipe. Left / right choose another recipe of the engine; Enter draws the same recipe again with a new melody. On the track page, Shift + hold X draws a new sound from any recipe of the engine and a new melody, while hold X alone still draws a new cloud.

Each recipe plays its own kind of melody at its own tempo, in the session's key, so there is no tempo to set. Drones hold a note or so a bar at 40 to 66 BPM, pads breathe a few long notes, textures wander irregularly, keys play phrases, plucks run, bells ring out spaced strikes, basses riff, leads sing, and metals clatter at up to 170 BPM. A change is heard a moment later, once the melody has been rendered again. Switch SOURCE back to SAMPLE and the track plays its sample again; the synth is kept for later.

<img src="assets/screens/granola-settings-rings.png" width="1024" height="768" alt="A SYNTH track's settings with ENGINE set to RINGS and the DARK HARP family" loading="lazy">

<img src="assets/screens/granola-settings-obrador.png" width="1024" height="768" alt="A SYNTH track's ENGINE set to OBRADOR, the DARK STRINGS family" loading="lazy">

## MANGLER

Set a SAMPLE track's MODE to MANGLER and the sample is played rather than granulated. A stretch of it loops, cut into pieces and spliced back in another order, and each piece can break as it comes round. The first switch to MANGLER draws a mangle. The track page lights the loop on the waveform, cut where its pieces are, with a playhead for each voice and a mark wherever a glitch broke a piece.

| Cell | What it does |
| --- | --- |
| POSITION | Where the loop starts. Moving it restarts the loop there at once |
| TRAVEL | After each pass the loop jumps on, backwards or forwards, by a share of its length; STILL at the centre |
| LENGTH | The loop, from 5 ms (a micro loop, heard as a buzz) to 20 s, in steps |
| SPLICE | WHOLE, or 2 to 16 pieces spliced back in another order |
| GLITCH | The chance a piece breaks: a stutter, reversed, stuck like a scratched record, an octave or a fifth away, a drop-out, or a skip to another piece |
| DIRECTION | FORWARD, REVERSE, PING-PONG or SCATTER (pieces at random, either way), drawn as arrows |
| CRUSH | Fewer bits and a lower sample rate, together |
| ECHO | The track's own echo, Destroy FX TRANSVERB: two heads at their own pitches (octaves, fifths, a plain echo) feeding back into themselves, so the echoes climb or fall in steps. It rings on after Stop |
| ECHO TIME (Shift on ECHO) | The echo's buffer, 20 ms to 2 s |
| PITCH | Semitones, −24 to +24 |
| VOICES (Shift on PITCH) | 1, 2 or 3 voices in the loop at once, each elsewhere in it and at an interval of the key, spread by WIDTH |
| LEVEL (PAN with Shift) | As for the cloud |

<img src="assets/screens/granola-mangler.png" width="1024" height="768" alt="MANGLER: a loop lit on the waveform, cut into pieces, with three voices' playheads" loading="lazy">

**MIN LOOP**, in TRACK SETTINGS after MODE, sets the shortest thing the track plays: 5 ms to 500 ms, 50 ms unless you change it. A GLITCH stutter repeats fewer times, a stuck piece holds longer, the loop never shrinks below it whatever LENGTH says, and SPLICE cuts fewer pieces rather than shorter ones. The LENGTH and SPLICE cells show what actually plays. Each track has its own MIN LOOP.

<img src="assets/screens/granola-min-loop.png" width="1024" height="768" alt="A MANGLER track's settings, MIN LOOP after MODE" loading="lazy">

There is no tape in MANGLER: every change of pitch is sudden, never a slide. BODY, TONE and RING belong to the cloud and do nothing here, while the filter, the sends, TUNE and FINE still apply. On the LFO page the first nine destinations become MANGLER's, POSITION to ECHO TIME. Snapshots and sessions keep the mangle.

## BALLSY

Set a SYNTH track's MODE to BALLSY and the melody is no longer drawn and granulated. Instead, balls fly in a box whose walls are notes of the session's key, and every hit plays the track's synth live, with its engine and recipe. The box is a triangle to an octagon, or a circle, and it can turn. The balls fall, bounce, knock into each other and wander, and a hit is as loud as it was hard. The track page draws the turning box, each wall lit as its note sounds, the balls with their trails, and the notes flowing out to the right.

| Cell | What it does |
| --- | --- |
| BALLS (WALLS with Shift) | 1 to 8 balls; the box's shape |
| SPEED | How fast the balls fly |
| GRAVITY (BOUNCE with Shift) | A pull downwards that bends their paths; how much speed a bounce keeps |
| SPIN | The box turning, either way |
| CHAOS | How much each ball's pace and heading wander; at 0 the box plays loops |
| LENGTH | Each note's length, 40 ms to 4 s |
| ECHO (ECHO TIME with Shift) | Repeats, each softer and a step further along the key |
| HARMONY | The chance a hit is a strummed chord of the key |
| SCATTER (RANGE with Shift) | The chance a note is thrown a step or an octave off its wall; how many octaves the walls span |
| LEVEL (PAN with Shift) | As for the cloud |

<img src="assets/screens/granola-ballsy.png" width="1024" height="768" alt="BALLSY: balls with trails in a turning box whose walls are lit by note, the notes flowing out to the right" loading="lazy">

Hold X for a new box, with the balls thrown again. Every note stays in the key. On the LFO page the first nine destinations become BALLSY's. Stop lets the notes ring out and fade.

## FUGITIVE

Set a SYNTH track's MODE to FUGITIVE and it becomes a fugue machine. Up to four playheads, the heads, walk the same subject and play the track's synth live, with its engine and recipe. The subject is an arpeggio of a chord of the key, built on one of its degrees, spread over one to three octaves and broken in a pattern. Each head walks it its own way, at its own pace, and answers it in the key. Every eight bars the heads meet at the top and play the same eight bars again.

The track page draws the subject as a row of notes, high notes high, each lit in the colour of the head playing it, with the heads sliding over it as they walk. The cells are the chosen head's (HEAD picks it), and Shift reaches the subject's own settings.

| Cell | What it does |
| --- | --- |
| HEAD (HEADS with Shift) | Which head the cells show; how many heads play, 1 to 4 |
| DIRECTION (CHORD with Shift) | The head's way through the subject: FORWARD, REVERSE, PENDULUM, RANDOM; the subject's chord: TRIAD, SEVENTH, NINTH, SIXTH, SUS 2, SUS 4, QUARTAL, POWER |
| SPEED (BROKEN with Shift) | The head's pace, x1/4 to x4; the subject's pattern: UP, DOWN, UP-DOWN, DOWN-UP, CONVERGE, DIVERGE, PEDAL, LEAP |
| TRANSPOSE (RATE with Shift) | The head's answer in the key; the subject's step, 1/4 to 1/16 T |
| OCTAVE (ROOT with Shift) | The head's octave; the degree the chord is built on |
| RATCHET (SPAN with Shift) | The chance a step is struck two to four times; the subject's span, 1 to 3 octaves |
| LOOP (REGISTER with Shift) | The chance the last two or three notes play again; LOW, MIDDLE, HIGH or TOP |
| ORNAMENT (GATE with Shift) | The chance of a grace note; how long each note sounds, 10 to 100 % of a step |
| ECHO | The chance of one or two dotted repeats, softer each time |
| LEVEL (PAN with Shift) | As for the cloud |

<img src="assets/screens/granola-fugitive.png" width="1024" height="768" alt="FUGITIVE: four heads reading one line, each in its own colour" loading="lazy">

Hold X for a new fugue: a subject, then two to four heads, the first leading the subject and the others answering it at the fifth or the fourth, reversed, slower or faster. The first switch to FUGITIVE draws one. BODY, TONE and RING belong to the cloud and do nothing here. On the LFO page the first nine destinations move every head at once. Play starts the heads at the top of the subject; Stop lets the notes go and ring out. Snapshots and sessions keep the fugue.

## LILLIPUT

Set a track's SOURCE to LILLIPUT and it becomes an eight-channel no-input mixer: Lilliput, the FM-1 firmware after Igor Vasiliev's NoInputMixer. Nothing goes in. Each channel's output is wired back into an input (its own, another channel's, or a bus), and the loops sing, scream, beat and click through tubes, op-amps, filters and brickwall limiters, with a rack of 23 effects on the sends.

The track page is the mixer: channels 1 to 4 on the left, 5 to 8 on the right, each a module with its number, meter and input. Between the two racks is a patch bay of the buses (MIX L, MIX R, SEND 1, SEND 2, RTN 1, RTN 2). Each channel's input is drawn as a lead: into a jack, looped back into itself, or to another channel. Leads glow as their channel sounds.

<img src="assets/screens/granola-lilliput.png" width="1024" height="768" alt="LILLIPUT: two racks of four channel modules, a patch bay of the buses between them, leads in each channel's colour" loading="lazy">

**Shift + up / down** choose a channel within its rack, **Shift + left / right** the other rack. Up / down choose one of the channel's ten cells, left / right change it.

| Cell | What it does |
| --- | --- |
| INPUT | What the channel hears: PRE or POST (itself), MIX L, MIX R, SEND 1, SEND 2, RET 1, RET 2, NONE, or another channel |
| GAIN | The preamp, 0 to +48 dB: how hard the loop is driven |
| LIMIT | The limiter's look-ahead, which is the loop's delay and so its pitch |
| FREQ | The middle filter's frequency |
| MID | The middle filter's boost or cut, or its width |
| PROTECT | The overload protection; set low, it trips and cuts the loop into bursts |
| SEND 1, SEND 2 | Into the send buses and the effects |
| LEVEL | The fader. Past the point where its loop starts to sing, it changes the whole web |
| PAN | Where the channel sits in the mix, and so what the MIX-fed channels hear |

**Hold X** draws the selected channel anew. **Shift + hold X** draws a whole patch from any of 25 recipes (DRONE, WHISTLE, SIREN, GEIGER, SWARM, BEATING, CHOIR, ENGINE, INSECTS, SONAR and more). The RECIPE row in TRACK SETTINGS steps through them: left / right give a patch of the next or previous recipe, Enter another of the same one.

A new patch is played into for its first seconds, so silent loops wake up and every patch comes out at about the same level. On the LFO page the first nine destinations move every channel at once. Snapshots and sessions keep the patch.

## WEASEL

Set a track's SOURCE to WEASEL and it becomes a modular voice in the spirit of a Buchla Music Easel, turned towards acousmatic work: tape, splices, chance and space rather than keyboard notes. Eight modules are always connected, and a pin matrix says what modulates what.

| Module | What it is |
| --- | --- |
| PRINCIPAL | A complex oscillator, with FM and ring modulation from the MODULATOR, and a wavefolder |
| MODULATOR | A second oscillator: an LFO, locked to a ratio of the PRINCIPAL, or free; with noise |
| GATES | Two low-pass gates, each a vactrol model: quick to open, slow to close |
| REELS | Tape: up to four heads read splices at any speed, either way, from the track's TAPE sample or from the voice's own 8-second tape, recorded as it plays |
| ENVELOPES | Two function generators, fired by the pulse, every second or fourth pulse, or by chance |
| RANDOM | A source of uncertainty, stepped and smooth, with a memory it sometimes repeats |
| SEQUENCER | The pulse and five steps, free or in the session's key |
| SPACE | Three tuned combs, a smear and an orbit that moves the sound in a circle |

The track page is the panel. Each module is a tile with a live picture: the folded wave, the vactrols lighting, the heads moving on the tape, the envelopes, the random memory, the steps, the orbit. Jacks light where a module is patched, and the chosen module's leads are drawn between them.

<img src="assets/screens/granola-weasel.png" width="1024" height="768" alt="WEASEL: patch points, envelopes, gates, reels and a space" loading="lazy">

| To | Do this |
| --- | --- |
| Choose a module | Shift + the cross (four tiles across, two rows) |
| Choose one of its cells | Up / down |
| Change it | Left / right |
| Open the PATCH | Enter (Enter or Back closes it) |
| Draw the chosen module anew (in the PATCH: the pins) | Hold X |
| Draw a whole new patch from any of 37 recipes | Shift + hold X |

The **PATCH** shows one source at a time, with its twelve destinations as large tiles and their amounts. Shift + left / right choose the previous or next source, up / down a destination, and left / right set its amount (−100 to +100, in steps of 5).

In TRACK SETTINGS, **TAPE** opens the picker for the sample the REELS read, and **RECIPE** steps through the recipes (Enter: another of the same one). A recipe draws from archetypes and patching gestures, so no two patches are alike, and every draw is checked so that it plays. A new patch speaks at once and settles its level as it starts. On the LFO page the first nine destinations are WEASEL's macros. Stop lets the voice go and its space rings out. Snapshots and sessions keep the patch.

## HOLOS

Set a track's SOURCE to HOLOS and every draw assembles a whole synthesizer from pieces of Amalthea's other engines, drawn as a two-row rack in the Eurorack style:

- **SEQ:** what plays it: DRONE, LINE (a melody, as on a SYNTH track), TURING, EUCLID or CHANCE, all in the session's key.
- **VOICE:** what sounds: WEASEL's complex oscillator, a 4-OP pair, HIVE's swarm, a string, a struck modal body, RUSSOLO's noise, LILLIPUT's no-input loop, or one of the SYNTH engines played live.
- An optional **PARTNER** crossing the voice, a **VCA**, up to three processors (filters, gates, folders, combs, tape, diffusion and the native effects) and **OUT**.
- Up to four **modulators** patched to any knob, nine **MACRO** faders and a **SCOPE**.
- One of four layouts: CHAIN, CROSSED, FEEDBACK (a loop through two stages) and SPLIT.

The track page shows one row of the rack at a time. Modules are panels of their own widths and colours, their knobs turn as they are modulated, and leads show the wiring and each modulator's target. The chosen module's knobs are the cells below it.

<img src="assets/screens/granola-holos.png" width="1024" height="768" alt="A HOLOS track: a rack of modules with patch cables over the track's controls" loading="lazy">

| To | Do this |
| --- | --- |
| Move along the rack | Shift + left / right |
| Go to the other row | Shift + up / down |
| Choose a knob | Up / down |
| Turn it | Left / right (Shift: five times as far) |
| Put another module of the same kind in its place | Enter |
| Draw the chosen module's values anew (on MACROS: the macros) | Hold X |
| Draw a whole new synthesizer from any of 30 recipes | Shift + hold X |

The 30 recipes (OBSIDIAN, GNASH, CATHEDRAL, RUST and on to FILAMENT) weigh what is drawn and how dark or harsh the result leans. The RECIPE row in TRACK SETTINGS steps through them (Enter: another of the same one). Every draw is checked to be playable. A modulator's TARGET knob moves its lead to another knob of the rack.

On the LFO page the first nine destinations move the MACROS, and you can see the knobs turning. Play starts the SEQ from its beginning. Stop ends the notes and lets the tails ring out; a tail that never dies away is cut after 20 s. Snapshots and sessions keep the rack whole.

## ATOMSMASH

Set a track's SOURCE to ATOMSMASH and it becomes one channel of a glitch generator: our recreation of a channel of Glitchscaper. A two-layer Euclidean sequencer fires five envelopes on every pulse, over a tone, noise or tape source, through a bit glitcher, a comb filter and a resonant filter, then a phaser, a chorus, a level and a limiter. Glitchscaper's own echo and reverb are left out: the track's DELAY and REVERB sends feed GRANOLA's master effects instead.

The sequencer has two layers. The first is a Euclidean pattern of STEPS steps with PULSES pulses, rotated by SHIFT, each step BEATS beats long. The second, OVER, divides each step into a shorter Euclidean pattern of its own. The five envelopes are GATE, PITCH, GLITCH, COMB and FILTER, and each has one of twelve shapes and a change point.

The top of the track page shows the sequence as two rings: the first layer's steps outside, the second layer's inside, pulses lit and the step playing bright, with the TEMPO in the centre. Beside the rings are the five envelopes as their shapes, each with a level bar that moves as it fires. An envelope whose section is off is drawn dark.

### Panels and cells

The cells are in four panels. **Shift + left / right** choose the panel, and marks along the bottom show which one is open. Up / down choose a cell, left / right change it.

| Panel | Cells |
| --- | --- |
| SEQUENCE | BEATS (1 to 64 beats a step), STEPS (1 to 64), PULSES, SHIFT, PLAY (SEQUENCE, or EVERY STEP), OVER (1 to 16), O-PULSES, O-SHIFT, AUTOSHIFT, LEVEL |
| SOUND | SOURCE, TYPE, FREQ, RANGE, MOD, the GATE and PITCH envelopes, PHASER, CHORUS, PAN |
| GLITCH | GLITCH, the GLITCH envelope, COMB, the COMB envelope, FILTER, the FILTER envelope, F RANGE, RESONANCE |
| MAKE | PULSES, LENGTH, COUNTS, PITCH, TONE, EFFECTS: the options a MAKE follows |

- **AUTOSHIFT** turns the second layer step by step, one of eight ways: OFF, RIGHT, SWAY, MORE, MORE / LESS, MORE RIGHT, SWAY MORE, INVERT.
- **SOURCE** is TONE (one of twelve rough 8-bit wave tables, W01 to W12), NOISE (WHITE, PINK, BROWN, BLUE, VIOLET, GRAY, GREEN, CASSETTE, CABLES, CIRCUIT, ENGINE, RADIO), LOOP or STREAM. TYPE chooses the wave or the noise.
- **LOOP and STREAM** read the sample chosen in TAPE. LOOP replays a stretch of it from each pulse (TYPE sets its length, 0.5 to 6 s); STREAM plays it through. With no sample, both play NOISE.
- **FREQ** and **RANGE** set the pitch. On TONE, RANGE chooses one of five octaves between about 65 Hz and 2 kHz, and FREQ the place within it; on NOISE and LOOP they set the playback speed. The PITCH envelope, scaled by MOD, only ever raises the pitch.
- **GLITCH** (OFF, 1 to 6), **COMB** (OFF, 1 to 3) and **FILTER** (OFF, LOW PASS, HIGH PASS, BAND PASS, with F RANGE and RESONANCE each LOW, MID or HIGH) are each driven by their own envelope. **PHASER** is OFF or one of seven kinds; **CHORUS** is OFF, LOW, MIDDLE, HIGH or OVER.
- On an **envelope** cell, left / right move its change point, and **Enter** gives the next shape (Shift + Enter the one before): PEAK, RISE / DROP, SWELL / FALL, OPEN / SHUT, SHUT / OPEN, HOLD / DROP, SWELL / HOLD, HOLD / FALL, RISE / HOLD, TWO STEPS, THREE STEPS, FOUR STEPS.
- The **MAKE** options each have three settings: PULSES (FREQUENT, REGULAR, RARE), LENGTH (SHORT, MEDIUM, LONG), COUNTS (POWER, PRIME, ALL), PITCH (LOW, MIDDLE, HIGH), TONE (SMOOTH, ROUGH, SCRATCHY), EFFECTS (FLAT, REPEAT, SPACEY).

Shift + up / down still moves the track an octave, as on a sample track.

### Recipes and draws

The recipes are Glitchscaper's factory channels that play on their own: 199 of them, in 27 families, each family one of its factory presets (CLASSIC BEATS, ALIEN COMMUNICATION, SEGMENTATION FAULT, WELCOME TO THE MACHINE and the others). A track keeps the name of the channel it came from through every edit, and its family is what the draws below work from.

- **Shift + hold X**, or the first switch to ATOMSMASH: a whole new patch, a recipe from any family, moved a little.
- **FUNC + hold X:** a variation, moved part of the way towards another recipe of the same family.
- **Hold X** on SEQUENCE, SOUND or GLITCH: that panel's part from a recipe of the same family, the rest kept. SEQUENCE includes the GATE envelope.
- **Hold X** on MAKE: Glitchscaper's own MAKE of sequence and tone, guided by the six MAKE options. This is the one place for a free draw.
- **RECIPE** in TRACK SETTINGS: left / right give a patch of the next or previous family, Enter another of the same family.

### Tempo and silence

All ATOMSMASH tracks follow the session TEMPO, set in SESSION SETTINGS (KEY tab, 10 to 300 BPM). They share one beat clock, so their sequences lock together, and the clock starts from zero when the first of them starts. Play starts the sequence; Stop lets the step that sounds finish, and then the channel falls silent.

An ATOMSMASH track never pauses for more than about 5 seconds while it plays, and never stops by itself. Some recipes use steps of up to 64 beats, which at a slow tempo would leave minutes between sounds. After 3 s with the GATE shut, or with the sound too faint, the sequence skips ahead to the next place it sounds. The rhythm of what sounds is unchanged and only the waits are cut short. A track that has skipped no longer locks with the other ATOMSMASH tracks until Play starts them together again.

On the LFO page the first nine destinations are FREQ, MOD, GATE, PITCH ENV, GLITCH ENV, COMB ENV, FILTER ENV, LEVEL and PAN. In TRACK SETTINGS an ATOMSMASH track has SOURCE, RECIPE, TAPE, TUNE, the filter, the mix and the fades. Snapshots, sessions and undo keep the whole channel, its MAKE options and its recipe.

## CHOWN

Set a track's SOURCE to CHOWN and it plays clouds of short FM notes from one pad, after Stria, the iPad granular FM synthesizer. The pad fires notes at its own rate, and each note is a small FM voice with its own ratios, spread and side.

<img src="assets/screens/granola-chown.png" width="1024" height="768" alt="CHOWN: one pad with its cursor, the notes' cells below" loading="lazy">

- The pad reads its pitches from a grid of frequencies: GEOMETRIC, HARMONIC, FIBONACCI, SCALAR or TEMPERED. Its cursor's X chooses where in the grid the notes start, and its Y moves the value the recipe names (LENGTH, unless the recipe says otherwise).
- After the pad come DOPPLER (a bend, a gate and a pan sweep inside each note), a CHOPPER, OUT OF RANGE, SYNC GRAIN, a SPECTRAL ARP, a REVERB and DYNAMICS.

The reverb stays inside CHOWN, because its settings are part of each recipe's sound. The track's DELAY and REVERB sends still feed GRANOLA's master effects.

The pad fills the top of the track page in cyan, over its grid, a line per frequency, with the notes the cursor plays lit. The cursor sits on a crosshair, with rings for the notes sounding and HOLD lit while the pad is held. A wave beside a cell's name means an LFO moves it.

The cells are in eight panels. **Shift + left / right** choose the panel, up / down a cell, left / right change it.

| Panel | Cells |
| --- | --- |
| NOTES | HOLD, VOLUME, RATE, LENGTH, SPREAD, FM INDEX, MORPH, then the grid's VOICES, STEP and SHAPE |
| GRID | The grid's kind and its own values, then FM / WS and the FM ratios' ranges |
| MOTION | ATTACK and RELEASE, and how far the notes wander |
| PLAY | What the cursor's Y moves, POLYPHONY, and the DOPPLER |
| CHOP | The CHOPPER and OUT OF RANGE |
| SYNC | SYNC GRAIN and the SPECTRAL ARP |
| REVERB | The reverb |
| DYNAMICS | A compressor or expander |

The pad plays while it is held or while a stick moves it, and nothing else plays it. Every recipe holds the pad, so it plays as soon as the track does. **Hold X** places the cursor anew, which is how the Brick plays the pad. **Shift + hold X** draws a whole new patch from any recipe, and **FUNC + hold X** a variation inside the family.

A new patch takes a recipe and moves its tone. Half the time it takes another recipe's grid, and it always moves to another register, up to an octave and a half either way. MORPH, the FM index and the notes' number and spacing are often drawn anew, and now and then it takes another recipe's movement or one of its effects (DOPPLER, CHOPPER, SYNC GRAIN or SPECTRAL ARP). A variation is never only a nudge: it moves at least a third of the way towards another recipe of the family.

Draws that go this far no longer match their recipe's level, so CHOWN keeps its own level steady. It follows what plays over about three seconds and brings it towards one loudness, quickly down and slowly up, and holds its peaks under −1 dB. A far draw is therefore neither buried nor too loud. While the track is stopped the level stays as it was, so the tails ring as they were.

On the Brick Pro the sticks work on a CHOWN track as on every track: the left stick is the DJ filter and the right stick the manual modulator. Hold **Shift** and the left stick moves the pad's cursor instead. The pad plays while the stick is pushed, held or not, and the cursor moves faster the further the stick is pushed. It stays where you let it go. **Shift + the left stick's click** turns HOLD on and off. Let go of Shift and the left stick is the DJ filter again, from where it was.

There are 203 recipes in eight families: GLASS, BELLS, DRIFT, TIDE, SPECTRA, SWARM, DEEP and RUST. The RECIPE row in TRACK SETTINGS steps through the families: left / right give a recipe of the next or previous family, Enter another of the same one.

On the LFO page the first nine destinations are X, VOICES, STEP, RATE, LENGTH, SPREAD, FM INDEX, MORPH and RELEASE. A session saved before build 203 keeps its CHOWN routes, and the ones that moved the second pad or the X-FADE now move VOICES, STEP and RELEASE. In TRACK SETTINGS a CHOWN track has SOURCE, RECIPE, TUNE, the filter, the mix and the fades. Snapshots, sessions and undo keep the whole patch.

## TESTY

Set a track's SOURCE to TESTY and two signals, A and B, are joined by an arithmetic operation, bent by a mathematical function and filtered, as if they were voltages in an analogue computer. It follows AudioThing's Arguments. B is usually TESTY's own GENERATOR, an oscillator or an LFO. Fed with sound, TESTY is a processor: it chops, ring modulates, distorts and sweeps. With nothing fed, the GENERATOR is heard and it is a synthesizer.

- **ARGUMENT** is one of nine: A, B, A + B, A − B, B − A, A × B / 10, the root of A² + B², A / |B| and 10 A / |B|. A **FUNCTION**, one of six, then bends the result.
- **GENERATOR**: ten waves, as an OSC (0.1 Hz to 20 kHz) or an LFO, which can lock to the session's TEMPO. FUZZY makes it wander.
- **FILTER**: eight types, with CUTOFF and RESO, each also moved by the GENERATOR.
- A GAIN, B GAIN, MIX, OUTPUT, SOFT CLIP and OVERSAMPLE complete it.

The track page draws A, B and the output as three scopes, with the ARGUMENT written under A and B and the FUNCTION under the output. The cells are in three panels, ARGUMENT, GENERATOR and FILTER: **Shift + left / right** choose the panel.

### The inputs

**INPUT A** and **INPUT B** are in TRACK SETTINGS, under RECIPE. Left / right choose.

- **INPUT A:** OFF (TESTY plays by itself), SAMPLE, or TRACK 1 to 6.
- **INPUT B:** GENERATOR, SAMPLE, or TRACK 1 to 6.

SAMPLE is the track's own sample, looped. A SAMPLE row appears under the inputs when one of them reads it, and Enter there, or on the input, opens the picker. TUNE, FINE and the octave change its speed, and the GENERATOR's pitch when it is an OSC.

A TRACK is taken after its filter and fades, before its LEVEL and PAN. This means you can turn a feeding track's LEVEL to 0 and hear it only through TESTY. The feeding track has to play, because a stopped track feeds nothing. A track cannot feed itself. Two TESTY tracks can feed each other, but one hears the other a few milliseconds late.

No recipe or gesture changes the inputs. Snapshots, sessions and undo keep them.

### Recipes and draws

There are 86 recipes in nine families: DRONE, TONE, RHYTHM, DRUMS, CHOP, MOVE, TUNE, DIRT and DUET. Each begins from one of the plug-in's factory presets and is named after what it does. They play at about the same level.

A draw takes a recipe that suits what is fed. With nothing fed it picks one that plays by itself; with A fed, one that lets A through; DUET mostly when B is fed too. When the first input is fed, or the last one taken away, and the patch cannot work that way, another is drawn. Oscillator pitches and ringing filters are brought to the nearest note of the key.

- **Hold X:** the panel shown, drawn anew from its family's recipes.
- **Shift + hold X:** a whole new patch from any recipe.
- **FUNC + hold X:** a variation inside the family.
- **RECIPE** in TRACK SETTINGS: left / right give a patch of the next or previous family, Enter another of the same one.

On the LFO page the first nine destinations are A GAIN, B GAIN, RATE, FUZZY, CUTOFF, RESO, the GENERATOR to CUTOFF, the GENERATOR to RESO, and MIX. Stop closes the inputs and the GENERATOR stands still, while what the filter holds rings out.

## CIRCUITS

Set a track's SOURCE to CIRCUITS and it becomes two stereo preamplifier circuits whose inner points come out to metal plates. Six fingers on the plates join the points through the skin, and the circuits feed back into themselves: they sing, pulse, choke and crackle, and the pressure bends it. Fed with sound, the same touch becomes a processor. It is our own instrument after the idea of Landscape's Stereo Field. That instrument's circuit is not public, so this one is ours, with its parts chosen until it measures like recordings of the original.

- Each channel has nine plates: IN, BRIGHT IN, MID IN, DEEP IN, FEEDBACK, TONE, BRIGHT OUT, DEEP OUT and JACK. Plates with alike names differ by the capacitor behind them, so a bright one joined to another howls high and a deep one low.
- There are six fingers, three on each hand, and the two hands are joined through the body. Pressing harder lowers a finger's resistance and widens its contact. The GROUND plate drains the hand.
- The amplifiers clip, and the harder they clip the more they choke their own input and pull the supply down. The slow pulses under the singing tones come from this.

With one finger, or none, CIRCUITS is silent, because it takes two plates joined to make a loop.

The track page draws the two circuits as two fans of plates, bright ones at the bottom and deep ones at the top, with the GROUND between them. The fingers sit on their plates, as large as they press, joined to their hand (the left orange, the right blue). Plates glow with their channel's level, and the inputs are named in the corners.

The cells are in four panels. **Shift + left / right** choose the panel.

| Panel | Cells |
| --- | --- |
| FINGERS | The plate under each finger, or LIFTED |
| PRESSURE | How hard each finger presses |
| HANDS | MOTION (STILL, TREMBLE, TAP, STROKE, BREATH) with its AMOUNT, RATE and SYNC; SKIN, dry to wet; HANDS APART |
| CIRCUIT | GAIN 1 and 2, VOLUME 1 and 2, and INPUT, how loud the inputs go in |

With INPUT low, the circuit's own howl wins; set high, what is fed drowns it. With SYNC on, the MOTION locks to the session's TEMPO.

**INPUT A** (OFF, SAMPLE or TRACK 1 to 6) goes into the first circuit. **INPUT B** is AS A (the same sound into the second circuit as well), SAMPLE or TRACK 1 to 6. Both are in TRACK SETTINGS and work as on a TESTY track: a SAMPLE row appears when an input reads it, a feeding track is taken before its LEVEL and has to play, and no recipe or gesture changes the inputs.

TUNE, FINE and the octave scale every capacitor, so the whole circuit moves up or down. It sits in no key.

There are 120 recipes in ten families: VOICE, WHISTLE, GLIDE, PULSE, CHOPPED, STATIC, BURSTS, TAPS, CHOKE and DRIVE. They were found by playing thousands of touches through the circuit and keeping those that sound, stay alive when moved a little, and are least like each other. 96 sound by themselves. 84 suit something fed: they clearly change it and still let it be heard. CHOKE and DRIVE are silent by themselves, so they are drawn only when something is fed.

- **Hold X:** the panel shown, drawn anew.
- **Shift + hold X:** a whole new touch from any recipe that suits what is fed.
- **FUNC + hold X:** a variation inside the family.
- **RECIPE** in TRACK SETTINGS: left / right give the next or previous family, Enter another of the same one.

As on TESTY, when the first input is fed, or the last one taken away, and the touch does not suit that, another is drawn. On the LFO page the first nine destinations are PRESS (all fingers), SKIN, GAIN 1, GAIN 2, VOLUME 1, VOLUME 2, RATE, AMOUNT and INPUT. Stop closes the inputs and lifts the fingers, and what the capacitors hold rings out. Snapshots, sessions and undo keep the whole touch.

## GARDEN

Set a track's SOURCE to GARDEN and it becomes twenty metal strings on four sprouts, with a contact microphone under each sprout and three small effect processors after them. Two hands play the strings. The strings, the panels they stand on and the processors' feedback make the sound together, and it is dark and close, full of the wood and metal of the thing.

<img src="assets/screens/granola-garden.png" width="1024" height="768" alt="GARDEN: four sprouts of strings, two hands on them, three processors against the right edge" loading="lazy">

It is our own instrument after the idea of Folktek's Resonant Garden. No unit was measured and no code from one is in it: the design follows the maker's published settings sheets and manual pages, and the sound was fitted to measures taken from public demonstrations. The processors' programs are our reading of what the manual names.

- **The strings.** Five on each sprout. TENSION sets how high the lowest sits, SCATTER how far apart the others are, DAMP how long they ring, and METAL how far their overtones stretch, as on wound metal. With TUNING on IN KEY every string goes to the nearest note of the session's key.
- **The sprouts.** SYMPATHY lets the strings of a sprout feed each other through their bridge, so one string played makes the others hum; at the top they almost sustain each other. BODY goes from the bare strings at 0 to mostly the panel and the box at the top.
- **The microphones.** MIC GAIN is their preamplifier. Pushed, it rounds off and thickens, and past the middle it breaks up. The microphones hear little below 40 Hz or above 2 kHz, and this is why GARDEN is so dark.
- **The processors.** LEFT, MIDDLE and RIGHT, each with seven programs, three knobs (X, Y and SIFT), MIX, CLOCK and LEVEL. LEFT and RIGHT have LONG DELAY, GRAIN DELAY, PLATE, SHIMMER, DIRT, PITCH DELAY and STUTTER. MIDDLE has TAPE DELAY, CAPTURE, CHOIR, PALINDROME, STRETCH, PITCH and STRETCH GLITCH. Each knob's cell names what it does in the program chosen: X on LONG DELAY is its TIME, on PLATE its PRE-DELAY.
- **ROUTING.** ROUTE is SIDE BY SIDE (the three in parallel, spread left, centre and right), L>M AND R, L AND M>R, or L>M>R (all in a row). FOLLOW (OFF, X, Y, SIFT or MIX) takes each processor's loudness onto that knob of the next one, as far as DEPTH.

A processor's **LEVEL** is how loud the sound goes into it, not the dry. Up to the middle it fades the processor in; past the middle it drives the processor into clipping, and the wet is brought back down so that the clipping is heard rather than the loudness. **SIFT** darkens what the delays give out as well as what they feed back, and damps the tails of PLATE and SHIMMER. **CLOCK** is the processor's own sample rate, from about 5 to 46 kHz. Slower makes every delay longer and the sound grainier and darker, because its memory holds a fixed number of words. A program change fades out, clears the memory and fades in.

**DEPTH** reaches across its whole knob. With FOLLOW OFF it does nothing, so its cell is dimmed.

A slow leveller keeps GARDEN near one loudness and rounds off the peaks. That loudness follows the hands' FORCE, so a garden played softly stays softer, a quiet recipe is not buried, and a feedback burst does not jump out.

### The hands

Two hands, each with its own panel. Each plays on a cycle, set by RATE (0.1 to 20 times a second) or, with SYNC on, by a length in bars at the session's TEMPO. On each turn CHANCE decides whether it plays, and a hand always plays on the turn it lands. The hands drift a little all the time, and a hand moved to another sprout or another gesture lifts before it lands there.

- **SPROUT:** which sprout it plays, or LIFTED.
- **GESTURE:** PLUCK, STRUM (across the strings, down and up by turns), TAP (a short knock that damps), RUB (fingers dragged along them), BOW (a slow stroke that turns at the end of the cycle), SCRAPE (a nail along the winding) or KNOCK (the panel itself).
- **FORCE:** how hard. Harder is louder and sharper, and a hard pull bends the string sharp for a moment.
- **PLACE:** where along the string, near the end thinner and brighter, at the middle round and hollow. On a bow it is where the bow sits, on a rub how quickly the fingers wander, on a scrape how close the turns of the winding sit, and on a knock where on the box: near the edge a dry click, at the middle the boom.
- **SPREAD:** how many of the sprout's five strings it reaches.

### The track page

The track page draws the four sprouts with their strings, each string glowing as it moves and each root with its microphone. The hands are discs on the strings they play, as large as they press: the first orange, the second blue, the stick's white. Against the right edge are the three processors, drawn as flowers of seven petals, the chosen program lit and glowing with what it puts out, and a line between two where the sound goes on.

The cells are in seven panels. **Shift + left / right** choose the panel, up / down a cell, left / right change it. On a choice, Enter steps it too.

| Panel | Cells |
| --- | --- |
| HAND 1, HAND 2 | SPROUT, GESTURE, FORCE, PLACE, SPREAD, RATE, SYNC, CHANCE |
| STRINGS | TUNING, TENSION, SCATTER, DAMP, METAL, SYMPATHY, BODY, MIC GAIN |
| LEFT, MIDDLE, RIGHT | PROGRAM, X, Y, SIFT, MIX, CLOCK, LEVEL |
| ROUTING | ROUTE, FOLLOW, DEPTH, INPUT (how loud what is fed goes in) |

TUNE, FINE and the octave move every string. With TUNING IN KEY the strings are moved first and then brought to the key, so they stay in it.

### The input

**INPUT**, in TRACK SETTINGS under RECIPE, feeds the processors something beside the strings: OFF, SAMPLE (the track's own sample, looped) or TRACK 1 to 6. It works as on a TESTY track. A SAMPLE row appears when INPUT reads it, and TUNE, FINE and the octave change the sample's speed. A feeding track is taken before its LEVEL, so it can sit at LEVEL 0 and be heard only through GARDEN, and it has to play. A track cannot feed itself. No recipe or gesture changes INPUT.

### Recipes and draws

There are 157 recipes in fourteen families: CHOIR, LOOPS, GLITCH, DRONE, PERCUSSION, ZITHER, DUST, MACHINE, CASCADE, RUST, TIDE, SWARM, BELLS and ENGINE ROOM. Three are the maker's own settings sheets, read off the drawings: WHITE CHOIR, GLASS ORBIT and REED PARADE. The rest go well past anything in the demonstrations: bowed drones into endless reverb, knocked panels through crushed delays, plucks in the key through pitch cascades, scrapes at the lowest clocks. Each draw moves its recipe a little.

- **Hold X:** the panel shown, drawn anew from another recipe of the family: a hand, the strings, a processor or the routing.
- **Shift + hold X:** a whole new garden from any recipe.
- **FUNC + hold X:** a variation inside the family.
- **RECIPE** in TRACK SETTINGS: left / right give a recipe of the next or previous family, Enter another of the same one.

On the Brick Pro, **Shift + the left stick** is a third hand. Across, it moves over the twenty strings and plucks each one it crosses, as hard as it moves. Up bows the string under it, and down rests a palm on that sprout to damp it. The click knocks the panel. Let go of Shift and the hand lifts, and the left stick is the DJ filter again.

On the LFO page the first nine destinations are FORCE, RATE and PLACE (both hands at once), DAMP, X LEFT, X MIDDLE, X RIGHT, MIX and CLOCK (all three processors at once). Stop lifts both hands and closes the input, and the strings and the processors ring out. In TRACK SETTINGS a GARDEN track has SOURCE, RECIPE, INPUT, TUNE, FINE, the filter, the mix and the fades. Snapshots, sessions and undo keep the whole garden.

## AUDREY

Set a track's SOURCE to AUDREY and it becomes the Audrey II, a feedback drone instrument by Infrasonic Audio and Synthux Academy. It is ported from the instrument's open firmware line for line, so it is the firmware's engine rather than a model of its sound.

<img src="assets/screens/granola-audrey.png" width="1024" height="768" alt="AUDREY: the Audrey II panel with its knobs, the spiral round FEEDBACK lit" loading="lazy">

A string model is fed a constant noise at −90 dB, too quiet to hear. What the string puts out goes through a soft clipper, a low pass and a high pass, a reverb and a short delay, and back into the string. Below unity gain round that loop the noise is all there is, and that is silence. Past it the loop wakes and holds itself: a drone that howls, hums or sings, depending on where the filters and the delay sit. After the loop comes a tape echo whose REPEATS go past unity too.

The knobs have the panel's names and the firmware's ranges.

- **FREQUENCY** is the string's note, MIDI 16 to 72.
- **FEEDBACK** is the loop's gain, −60 to +12 dB. The loop wakes at about −20 dB on the knob, because the soft clipper's drive adds gain of its own.
- **BODY** is the delay back into the string, 1 to 100 ms. Short, it is a second pitch beside FREQUENCY's; long, it turns the drone into a slow pulse.
- **LOWPASS** (100 Hz to 18 kHz) and **HIGHPASS** (10 Hz to 4 kHz) sit inside the loop, so they choose which partials the loop can hold, not only how bright it is.
- **DRY/WET** and **DECAY** are the reverb. It is inside the loop too, so a wet loop feeds back through it. DECAY near its end holds the reverb for ever.
- **MIX** is how much of the loop goes to the echo, **TIME** is 50 ms to 5 s, and **REPEATS** its feedback, up to 150 %. The repeats pass through a band pass at 800 Hz and a soft clipper, so past unity they grow into a dark roar and stay there. TIME glides over half a second when it changes, as a tape would.
- **!!** is the panel's switch. It halves TIME, and the glide between the two is the instrument's pitch warp.
- **VOLUME**, then the firmware's limiter.
- **KEY** is ours. IN KEY rounds FREQUENCY to the nearest note of the session's key, and left / right on FREQUENCY then step a semitone. FREE leaves it continuous, as on the panel.

The track page is the instrument's panel, between its two wooden cheeks, with the knobs where its maker put them: FEEDBACK the big knob in its spiral, FREQUENCY below it, LOWPASS, BODY and HIGHPASS along the bottom, DRY/WET and DECAY above BODY, REPEATS, MIX and TIME at the right with the !! switch, and VOLUME by the jacks. The knobs turn as the patch, the LFOs and the stick turn them. The spiral lights with the loop, TIME's arcs with the echoes and VOLUME's with what comes out, and the lower jack lights when something is fed.

The panel takes the whole page, and each control is chosen on it. **Up / down** go to the next control of the section, **left / right** turn it, faster while held, and **Shift + the cross** goes to the section that way. On a switch, left / right or Enter flip it. The chosen control has a ring, and the strip along the bottom says its name and where it stands.

| Section | Controls |
| --- | --- |
| LOOP | FEEDBACK, KEY, FREQUENCY, LOWPASS, BODY, HIGHPASS |
| REVERB | DRY/WET, DECAY |
| DELAY | REPEATS, MIX, TIME, !! |
| OUT | VOLUME, INPUT (how loud what is fed goes in) |

TUNE and FINE move FREQUENCY. IN KEY rounds the knob's note before they are added, so a TUNE of whole octaves keeps the drone in key.

### The input

**INPUT**, in TRACK SETTINGS under RECIPE, sums the track's SAMPLE or another track into the loop beside the noise, as the instrument's stereo input modification does: OFF, SAMPLE or TRACK 1 to 6. With the loop asleep, AUDREY is a resonant processor; awake, what is fed pulls the drone around. It works as on a TESTY track: a SAMPLE row appears when INPUT reads it, a feeding track is taken before its LEVEL and has to play, and no recipe or gesture changes INPUT.

### Recipes and draws

There are 133 recipes in twelve families: HUM, HOWL, CATHEDRAL, TAPE STORM, WARP, GROWL, WHISTLE, FLUTTER, BREATH, SIREN, UNDERTOW and STATIC. The first, WAKING, is the firmware's own start with FEEDBACK turned up to where the loop wakes. Each recipe is brought to the same level by its VOLUME knob. CATHEDRAL and UNDERTOW land a little hotter, because their slow reverb swells keep growing. A draw takes a recipe and moves its knobs a little.

- **Hold X:** the section in hand, its knobs as another recipe of the family has them.
- **Shift + hold X:** a whole new drone from any recipe.
- **FUNC + hold X:** a variation inside the family.
- **RECIPE** in TRACK SETTINGS: left / right give a recipe of the next or previous family, Enter another of the same one.

On the Brick Pro, **Shift + the left stick** puts your hands on the two big knobs. Across bends FREQUENCY up to an octave either way, and up and down push or pull FEEDBACK by up to 18 dB. Let go and they spring back. The click flips !!, and that stays as you left it. Let go of Shift and the left stick is the DJ filter again.

On the LFO page the first nine destinations are FREQUENCY, FEEDBACK, BODY, LOWPASS, HIGHPASS, DRY/WET, MIX, TIME and REPEATS, each moving its knob up to half its turn either way. Stop turns FEEDBACK down and closes the input, so the loop falls away and the reverb and the echo ring out. With DECAY or REPEATS at their ends they would ring for ever, so GRANOLA fades them out over the last two of twenty seconds, as it does every source's tail. In TRACK SETTINGS an AUDREY track has SOURCE, RECIPE, INPUT, TUNE, FINE, the filter, the mix and the fades. Snapshots, sessions and undo keep the whole patch.

## LYRA

Set a track's SOURCE to LYRA and it becomes SOMA Laboratory's LYRA-8, the organismic synthesizer by Vlad Kreimer. It is built from SOMA's own documents: the user manual, the panel drawings of the DIY kit, its board drawings and the sheet of resistor tweaks. It does not follow the LIRA-8 Pure Data patch or its norns front end, because those treat a sensor as a gate with an attack and a release. On the instrument the sensor is a circuit closed by the skin, and most of how it is played comes from that.

<img src="assets/screens/granola-lyra.png" width="1024" height="768" alt="LYRA: the LYRA-8's black face, two hands' fingers lying across sensors 1, 2, 3 and 7" loading="lazy">

### The sensors

Each of the eight voices has a sensor of two contacts. A finger lying across both closes the circuit through the skin, and that current charges the voice's envelope. This means the way you touch matters, not only whether you touch:

- **How hard.** Skin barely touching conducts very little, pressed flat a lot. A light touch opens a voice slowly and only part of the way; a firm one opens it in about a third of a second.
- **Where.** A finger at the top of a sensor touches the upper contact alone, at the bottom the lower one alone, across the middle both. PLACE is that position.
- **How many.** Every finger belongs to the same body, so current that enters through one lower contact can leave through any upper contact. A finger on an upper contact alone gives nothing by itself, and sounds as soon as another finger anywhere touches a lower contact. The more sensors are touched, the more ways the current has to leave, so three fingers open each voice a little less than one finger alone.
- **SKIN** is ours: how moist the skin is. Dry skin asks for a firmer touch.

When a finger lifts, the voice falls slowly and sings on for a good ten seconds. **FAST** lets it go in under a second, and it also asks for a firmer touch to open as far. **HOLD** is a level the envelopes of its four voices never fall below: turned up, they drone untouched.

### The voices

Each voice is an oscillator made of a capacitor charging between two thresholds. **SHARP** moves its sound from the curved triangle on the capacitor to the square at its switch, and an opening voice lifts its pitch by a few cents, a different amount in each, as on the instrument. **TUNE** covers seven octaves above each pair's base (20 Hz for 1 and 2, 40 Hz for 3 to 6, 80 Hz for 7 and 8), **PITCH** moves four voices together and **VIBRATO** gives each voice its own slow wobble.

The pairs modulate one another. The modulation is current pushed into the capacitor rather than a change of frequency, so the wave bends as its pitch moves, and a low voice is pushed further than a high one by the same **MOD**. Driven to its end, a chain stutters and starts again at a slow rate, as SOMA's manual describes MOD near its end acting like an LFO.

- **The source switch** of each pair: up, the partner pair; centre, nothing; down, the HYPER LFO, or the whole output with TOTAL FB up.
- **34>56 78>12.** Down, the pairs modulate each other in two loops (12 with 34, 56 with 78). Up, in one loop round all four.

### HYPER LFO, MOD DELAY and DISTORTION

- **HYPER LFO:** two squares, FREQ A and FREQ B. OR sums them, so it steps through three levels; AND multiplies them, so it pulses only while both are high. LINK lets A bend B's rate.
- **MOD DELAY:** two delay lines, each fed by the voices and by the other's output. FB is the loop gain; just over its middle the delay sings on its own. Each TIME has its MOD, from the delay's own output (SELF) or from the LFO. A turned TIME glides and bends the pitch of what is inside, and the longer the time, the darker and grainier the line, as the delay chip's slower clock gives.
- **DISTORTION**, after the delay: DRIVE, MIX and VOLUME.

There is always a faint noise at the output, because nothing closes after it on the instrument either.

### The hands

Two hands play the sensors, as GARDEN's hands play its strings. Each has a **PLATE** (its first sensor, or LIFTED), a **REACH** of one to four fingers from there, a **GESTURE**, **PRESSURE**, **PLACE**, **RATE** (or **SYNC** to the tempo, in bars) and **CHANCE**, how often a step plays. The gestures are:

- **REST:** fingers lying still, breathing.
- **STROKE:** fast light strokes, which never open a voice far.
- **TAP**, **ROLL** (one finger after another) and **CHORD** (a few together, another few the next time).
- **SWELL:** pressing in slowly and letting go.
- **SLIDE:** one finger moving from sensor to sensor, the next touched before the last is left.
- **GRAZE:** barely touching.

A hand lifts all its fingers before it lands on other sensors or changes its gesture. On SLOW a voice would ring on long after each tap, so a rhythmic gesture (TAP, STROKE, ROLL, SLIDE, CHORD or GRAZE) turns the pairs under the hand to FAST, as a player would. REST and SWELL leave them as they are.

### The track page

The track page is the LYRA-8's face in its black finish. The columns are where SOMA put them; the rows are pressed together, because the screen is wider than the instrument is tall. Along the top are the HYPER LFO, MOD DELAY and DISTORTION boxes, then the two HOLDs, TOTAL FB and VIBRATO, the logo with the recipe beneath it, the source switches with lines to the MODs they feed, the four pair boxes and, along the bottom, the eight sensors. A finger is drawn lying across a sensor as wide as the skin on it, the first hand warm, the second cold, and a sensor glows as its voice opens.

The cells are in nine panels. **Shift + left / right** choose the panel, up / down a cell and left / right the value (Shift: further). TUNE steps a quarter tone (Shift: a fifth), or a semitone with IN KEY (Shift: an octave). Enter flips a switch.

| Panel | Cells |
| --- | --- |
| HAND 1, HAND 2 | PLATE, REACH, GESTURE, PRESSURE, PLACE, RATE, SYNC, CHANCE |
| VOICES 1234, VOICES 5678 | TUNE, MOD and SHARP of each voice or pair |
| SWITCHES 1234, SWITCHES 5678 | the source switches, FAST, PITCH, HOLD |
| HYPER LFO | FREQ A, FREQ B, AND / OR, LINK, 34>56 78>12, TOTAL FB, VIBRATO, IN KEY |
| MOD DELAY | TIME 1, TIME 2, their MODs, SELF / LFO, the LFO's wave, FB, MIX |
| DISTORTION | DRIVE, MIX, VOLUME, SKIN, INPUT (how loud what is fed goes in) |

**IN KEY** is ours: it rounds every TUNE to the nearest note of the session's key.

### The input

**INPUT**, in TRACK SETTINGS under RECIPE, sums the track's SAMPLE or another track into the delay and the distortion, as the instrument's EXT IN does: OFF, SAMPLE or TRACK 1 to 6. It works as on a GARDEN or AUDREY track: a SAMPLE row appears when INPUT reads it, a feeding track is taken before its LEVEL and has to play, and no recipe or gesture changes INPUT.

### Recipes and draws

There are 161 recipes in sixteen families: ORGAN, DRONE, TWO LOOPS, ONE LOOP, FERAL, PULSE, SWARM, RESONANCE, SELF, CHORUS, GRIT, RAGA, BELLS, INSECTS, TIDE and MACHINE. The first, THE ORGAN, is the first step of SOMA's manual: no modulation, the voices tuned as an organ. The families after it follow the manual's other steps and what players do past them. Each recipe is brought to the same level by its VOLUME knob. A draw takes a recipe and moves its knobs a little.

- **Hold X:** the panel shown, as another recipe of the family has it. On a hand it never draws a lifted hand: of the hands the family offers, it takes the one that plays most differently from this one.
- **Shift + hold X:** a whole new patch from any recipe.
- **FUNC + hold X:** a variation inside the family.
- **RECIPE** in TRACK SETTINGS: left / right give a recipe of the next or previous family, Enter another of the same one.

On the Brick Pro, **Shift + the left stick** is your own finger. Across chooses the sensor under it (between two, a little of each); pushed up, how much skin presses. Let go and it lifts. The click latches the finger where it is, pressing as it pressed, like a weight left on the sensor; the next click lifts it. Let go of Shift and the left stick is the DJ filter again.

On the LFO page the first nine destinations are PRESSURE and RATE (both hands at once), MOD and SHARP (all pairs), PITCH, HOLD, TIME (both lines), FB and DRIVE. Stop lifts the hands and lets HOLD go: the voices fall at their own pace and the delay rings out with them. FB past its middle would ring for ever, so GRANOLA fades it out over the last two of twenty seconds, as it does every source's tail. In TRACK SETTINGS a LYRA track has SOURCE, RECIPE, INPUT, TUNE, FINE, the filter, the mix and the fades. Snapshots, sessions and undo keep the whole patch.

## HUMUS

Set a track's SOURCE to HUMUS and it becomes drolo FX's Kanopi, a dual granular looper pedal, built from drolo's manual and product page. It has two loopers of up to a minute of stereo each, with their own speed, slice and effect. It makes no sound of its own: it plays what other tracks feed it, or a sample.

<img src="assets/screens/granola-humus.png" width="1024" height="768" alt="HUMUS: looper 1 playing a loop and looper 2 recording, LOOPER 1's controls below" loading="lazy">

### What feeds it

These are in TRACK SETTINGS (B):

- **INPUT 1** is what looper 1 hears: OFF or another track.
- **INPUT 2** is what looper 2 hears: AS INPUT 1, or a track of its own.
- **SAMPLE 1** and **SAMPLE 2** give a looper a sample to play as its loop instead of a recording. Right or Enter opens the picker, Left takes the sample away.

### Recording and playing

Nothing is recorded until you press LOOP. On the track page the buttons are the footswitches of the looper whose panel is shown (looper 1 on ROUTING and SETUP):

- **Enter** is LOOP. On an empty looper it starts recording; pressed again it closes the loop and plays it. From then on each press starts or ends an overdub. On a stopped looper it plays from the start.
- **Shift + Enter** is STOP.
- **FUNC + Enter** is CLEAR.

Undo and snapshots leave these presses alone, and the recorded loops are never saved. A session keeps the patch, the inputs and the samples, so after loading one the loopers are empty except for their samples.

### The panels

**Shift + left / right** chooses the panel, up / down its cell, left / right change it.

| Panel | What is on it |
| --- | --- |
| LOOPER 1 / 2 | FADE (what each overdub keeps of the loop under it), DIRECT (the input heard through the looper), LOOP (its level), SPEED in eight steps from -4X to 4X, and SLICE with LENGTH and START, the part of the loop that plays |
| EFFECT 1 / 2 | One of STRETCH, FILTER, LOFI, REVERB and PITCH, with its two values, on the loop, the input or both |
| ROUTING | Either looper recording what the other plays, and each one's side: BOTH, OUT 1 (left) or OUT 2 (right) |
| SETUP | LINK (looper 1's presses, controls or both work looper 2 too), WAIT (a press waits for the loop to come round), SYNC (recordings close on whole beats of the session's tempo), SPREAD (the effects in stereo) and TAILS (a reverb rings on after its effect is switched off) |

### Recipes and draws

There are 74 recipes in fourteen families: MIRROR, BACKWARDS, SLOW, STUTTER, STRETCH, HAZE, SWEEP, DUST, ROOM, PRISM, RESAMPLE, DECAY, TAPE and STILL. Hold X draws the panel shown from the same family, Shift + hold X a whole new patch, and FUNC + hold X a variation. No draw changes LINK, WAIT, SYNC, the inputs, the samples or the loops.

On the LFO page the first nine destinations are START, LENGTH and the effect's two values for each looper, and FADE.

## KNOSSOS

Set a track's SOURCE to KNOSSOS and it becomes Moog's Labyrinth: a sine oscillator and a modulating one, a wavefolder and a filter, two falling envelopes, two generative sequencers of eight steps and the patch bay. It is built from Moog's manual, its patch sheets and measurements published by the instrument's users. I had no unit here to measure, so where the documents say nothing the value was chosen by ear.

<img src="assets/screens/granola-knossos.png" width="1024" height="768" alt="KNOSSOS: the black panel at the FILTER section, its knobs, the two rows of sequencer lights, and the chosen knob's name and value along the bottom" loading="lazy">

### The panel

The panel is the page. Each control is where Moog put it, and the panel slides sideways to the section in hand. The chosen control has a ring, and the strip along the bottom says its name and where it stands.

| Control | What it does |
| --- | --- |
| Shift + the cross | The section that way: OSCILLATORS, MIXER, WAVEFOLDER, FILTER and OUTPUT along the top; CLOCK, BUTTONS, SEQUENCERS, BITS and ENVELOPES along the bottom; PATCH 1 to 3 at the right |
| Up / down | The next control of the section |
| Left / right | Turn it, faster while held. On a switch Enter steps it too |
| BITS | The cross walks the two rows of lights, and Enter flips one |
| BUTTONS | Enter presses the button |
| PATCH | Left / right choose which output goes into this input. A name in brackets is what is wired there with no cable |

Knobs turn with whatever moves them, and a dot then marks where the knob is set. In the rows of lights, red is a step that is on, grey one that is off, green is where the head stands, orange is a step sounding there, and a white line shows where CORRUPT writes.

SYNC stands under TEMPO, WRITE under each row of lights, QTZ along the bottom and SPREAD beside the ORDER switch, because they have no control of their own on the panel. ADVANCE and MIDI are drawn but do nothing.

### The sequencers

Each sequencer has eight bits. A bit is on or off and holds a voltage. A step that is on sends its trigger and its voltage; one that is off sends nothing, and the last voltage stays.

- **LENGTH** is 1 to 8, one for each sequencer. Two different lengths drift against each other.
- **CORRUPT** rewrites the pattern as it plays. Up to noon it changes voltages only, at most one step in four. Past noon it changes the bits as well: at the end, half the voltages and half the bits.
- **WRITE** moves the write head away from the play head, so a change is heard that many steps later.
- **BIT FLIP** turns the bit under the write head on or off. **BIT SHIFT** turns the pattern round its own length, one step at a time, and Shift + Enter puts it back.
- **CHAIN** joins the two into one strip of up to sixteen steps.
- **BUFFER** holds one pattern: Shift + Enter saves it, Enter recalls it. **RESET** returns both sequencers to the first step, and **TRIGGER** strikes both envelopes.
- **CV RANGE** sets how far the voltages reach.

With SYNC on, TEMPO is a division of the session's tempo. With SYNC off it runs freely, as on the instrument.

What CORRUPT has made of a pattern belongs to the track, so a snapshot or a session holds it as it was at that moment.

**QTZ** is the quantizer. It stands at SESSION KEY, and every recipe and draw keeps it there. The instrument's own sixteen settings follow it. A sequencer passes through it when its SEQ amount on the oscillator is fully up.

### The voice

- **VCO** is a sine, 16 Hz to 4.5 kHz. **MOD VCO** is a triangle, 0.75 Hz to 1.25 kHz, so it is an LFO at one end and a voice at the other. MOD-VCO FM is linear and goes through zero.
- **The mixer** takes the VCO, RING (the two multiplied), the MOD VCO and NOISE with its TONE. Levels past noon drive it into saturation.
- **VCW** is the wavefolder. FOLD folds the wave over, and BIAS moves it off centre, which brings the even harmonics.
- **VCF** goes from low pass to band pass with MODE. RESONANCE does not take the bass away.
- **ORDER** puts the two side by side (PARALLEL) or one into the other, and **BLEND** mixes them.
- **EG1** shapes pitch, FOLD and CUTOFF, and **EG2** the level. **TRIG MIX** decides which sequencer strikes them, and how hard.
- **SPREAD** is ours. The Labyrinth is mono, and so is KNOSSOS with SPREAD at nothing. Turned up, the wavefolder goes to one side and the filter to the other.

<img src="assets/screens/granola-knossos-patch.png" width="1024" height="768" alt="KNOSSOS: the patch bay with three cables, the CUTOFF input chosen" loading="lazy">

### Recipes and draws

There are 125 recipes in fifteen families: PATCH SHEETS (after Moog's own), BELLS, KICKS, BONGOS, TWO VOICES, BASS, METAL, BIRDS, DRONES, BRUSHES, GLITCH, DUB, RITUAL, SEQUENCES and MAZES. A recipe sets the knobs, the cables and the shape of the rhythm. The voltages are drawn each time, so a recipe never comes back with the same notes.

- **Hold X:** the section in hand, drawn anew. On BITS and BUTTONS that is both patterns; on PATCH, one more cable or another in its place.
- **Shift + hold X:** a whole new patch from any recipe.
- **FUNC + hold X:** a variation inside the recipe.

On the Brick Pro, **Shift + the left stick** plays the voice: across moves BLEND, up and down move FOLD and CUTOFF, and the click recalls BUFFER.

On the LFO page the first nine destinations are MOD VCO, FM, FOLD, BIAS, CUTOFF, RESONANCE, BLEND, DECAY and CORRUPT. Stop leaves the last note ringing.

## The LFO page (A)

**A** opens the track's LFO page; A again returns to the track. Its two tabs, LFOS and MATRIX, are chosen with **F1 / F2**.

- **LFOS:** four LFOs, each drawn as its waveform, with SHAPE (OFF, SINE, TRIANGLE, RAMP UP, RAMP DOWN, SQUARE, STEPS, DRIFT), RATE (0.03 to 4.5 Hz) and PHASE. Up / down move through the rows, left / right change them (Shift: larger steps).
- **MATRIX:** the destinations down the side, the four LFOs across. Move to a cell and press Enter; left / right then set how far that LFO moves that destination, −100 to +100 in steps of 5 (Shift: 25). Enter again ends the edit.

The destinations are the cloud's cells, TONE, PAN, WIDTH, CUTOFF, RESONANCE and the DELAY and REVERB sends; never LEVEL or PITCH. On the other sources the first nine destinations become that source's own, as described in its section. A bar that an LFO moves has a bright marker riding on it. On the Brick Pro the MATRIX has a fifth column, S, for the right stick (see On the Brick Pro).

**Hold X** on the LFO page draws only the tab shown: new LFOs on LFOS, a new matrix on MATRIX. **The die**, top right (up from the first row, then Enter), draws both tabs at once.

**Hold A** on the track page switches the track's LFOs off; hold A again and they come back exactly as they were, routes included. While they are off, the LFO page shows OFF and draws them still. Only the die replaces them.

<img src="assets/screens/granola-lfos-off.png" width="1024" height="768" alt="The LFO page with the LFOs switched off, drawn still and dim" loading="lazy">

## Variations (FUNC + hold X)

Hold **FUNC** and hold **X** for a variation: a new patch inside the track's recipe. It sits between hold X (one module, channel or cloud) and Shift + hold X (a whole new patch from any recipe). Each variation goes a different distance: on HOLOS always a large one; elsewhere mostly a small move, sometimes a larger one, now and then nearly a new draw. The popup names the recipe and says VARIATION. It works on the track page and in TRACK SETTINGS.

- HOLOS, WEASEL and LILLIPUT vary their patch.
- A SYNTH track varies its sound and line; in BALLSY and FUGITIVE the box or the fugue stays.
- ATOMSMASH moves towards another recipe of its family.
- CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS and KNOSSOS vary their patch inside the recipe's family. A CHOWN variation always goes some way, never only a nudge.
- A SAMPLE track varies its cloud or, in MANGLER, its mangle.

A variation keeps the recipe, the track's settings, its LFOs and its matrix.

## PERFORMANCE (hold B)

Hold **B** on the track page, in TRACK SETTINGS or on the LFO page, and PERF appears beside LB at the top. Now change anything: values, LFOs, random draws, MODE, the mixer, octaves, the key, the effects, LIFEBLOOD, the right stick's targets, or recall a snapshot. Hold B again and everything returns to how it was when PERF began. What plays keeps playing through the return, without jumps.

A snapshot stored during PERF keeps what you hear. A session saved during PERF saves the state from before it. Leaving GRANOLA ends PERF.

<img src="assets/screens/granola-perf.png" width="1024" height="768" alt="The track page with PERF lit beside LB" loading="lazy">

## Key and tempo

Every session has one ROOT and SCALE, set in SESSION SETTINGS. A blank session starts in a random one. SYNTH tracks (BALLSY and FUGITIVE included) and HOLOS's sequencers play in it, and TESTY brings its oscillators and ringing filters to it. GARDEN's strings follow it with TUNING on IN KEY, AUDREY's FREQUENCY with KEY on IN KEY, and LYRA's TUNEs with IN KEY. KNOSSOS's quantizer stands at the session's key. CHOWN and CIRCUITS sit in no key.

Samples are not analysed when they load, so GRANOLA does not know their pitch. Tune each one by ear with PITCH, TUNE and FINE to fit what the SYNTH tracks play. The strings and HARMONY only ever use the key's root, fifth, octaves and third, so they stay in key whatever the sample.

The session's TEMPO, on the same tab, drives the ATOMSMASH tracks, a synced LFO on a TESTY track, a synced MOTION on a CIRCUITS track, a synced hand on a GARDEN track and KNOSSOS's sequencers with SYNC on. Every other source keeps its own time: a SYNTH recipe has its own tempo, and the grains have none.

## Fade in and fade out

The FADE tab in TRACK SETTINGS sets how long a track takes to rise to its level when Play starts it (FADE IN) and to fall to silence when Play stops it (FADE OUT). Both go from OFF to a minute (left / right a step, Shift four steps). They follow a gentle curve, so material enters and leaves smoothly.

A fading track keeps playing until it is silent, and Play pressed in the middle of a fade turns it round without a jump. At OFF a track starts and stops at once. Sessions and snapshots keep both settings.

<img src="assets/screens/granola-settings-fade.png" width="1024" height="768" alt="TRACK SETTINGS' FADE tab: FADE IN and FADE OUT, each drawn as a ramp" loading="lazy">

## Mixer (FUNC + Bank)

**FUNC + Bank** opens the mixer: a fader for each track shown, each with a meter. It opens on the track you were on. Left / right choose the track, and up / down move its fader at once (Shift: ten times further). FUNC + Bank again, Back, A or B return to the track.

The fader is the track's LEVEL, the same as the track page's LEVEL and the LEVEL row in TRACK SETTINGS, so snapshots keep it. A mark sits at 75 %.

The mixer has faders only: there is no MUTE, no SOLO and no edit mode. Sessions saved with a track muted or soloed load with every track heard. To silence a track, turn its fader down. To hear a track only through a TESTY, CIRCUITS, GARDEN, AUDREY, LYRA or HUMUS track it feeds, turn its LEVEL to 0, because those inputs take the track before its LEVEL.

## Snapshots (Bank)

**Bank** opens SNAPSHOTS, 64 slots in an 8 × 8 grid, laid out as SESSIONS is. The cross chooses a slot; tap Bank to recall it, hold Bank to store into it. An empty slot takes no memory.

A snapshot holds the whole machine as it was when stored:

- every track: its sound and level, its sample or SYNTH with engine, recipe and melody, its LILLIPUT, WEASEL, HOLOS, ATOMSMASH, CHOWN, TESTY, CIRCUITS, GARDEN, AUDREY, LYRA, HUMUS or KNOSSOS patch, the TESTY, CIRCUITS, GARDEN, AUDREY, LYRA and HUMUS inputs (but not HUMUS's recorded loops), MODE, MIN LOOP, octave, OUT, the right stick's targets and turn, and whether it plays;
- the key and the TEMPO;
- the delay, reverb and compressor;
- whether LIFEBLOOD is on, and LIFEBLOOD's network with its settings.

Recalling a snapshot starts and stops the tracks as they were when it was stored. It loads any sample that differs (the old one plays until the new one is in) and renders a SYNTH again when its sound, melody or key changed. Sessions saved when there were 32 slots open with their snapshots in the first 32. Snapshots stored before build 131 leave play alone. Snapshots in sessions saved before build 111 held only the sounds and still recall those alone; store them again to make them whole.

## Sessions (Shift + Bank)

**Shift + Bank** opens SESSIONS, 64 slots in an 8 × 8 grid. Tap Bank to load the selected slot, hold Bank to save into it. Loading a session starts nothing.

A session keeps the samples, every track, the snapshots, the effects, the SPEAKERS settings and LIFEBLOOD. LIFEBLOOD's part of a session saved by build 192 or later does not open in older builds, because its SNAPSHOTS bank grew to 64. Leaving GRANOLA offers to save it, and coming back starts blank.

Up from the top row of slots reaches the **+**. Enter on it gives a new, blank session, as after a restart: nothing playing, no session loaded, LIFEBLOOD blank, a new random key and tempo. No saved session is touched. Down, left or right return to the slots.

### Session settings

**Enter** on the SNAPSHOTS or SESSIONS page opens SESSION SETTINGS. F1 / F2 move between the tabs, up / down choose a row, left / right change it (Shift: ten times further). Enter, B or Back return to the track.

- **KEY:** ROOT, SCALE and TEMPO (10 to 300 BPM).
- **DELAY:** TIME, FEEDBACK, TONE and LEVEL.
- **REVERB:** DECAY, PREDELAY, WIDTH, LOW, HIGH and LEVEL.
- **COMP:** THRESHOLD, RATIO, ATTACK and RELEASE. This is the TRACKER's compressor, on the mix before the DELAY and REVERB returns.
- **SPEAKERS:** which channel each output plays, and ALIGN (see Speakers and outputs below).

The DELAY's **TONE** colours the echoes. FLAT sits in the middle of its bar. To the left the echoes turn DARK (a low-pass, down to 200 Hz), to the right BRIGHT (a low cut, up to 3 kHz). It works inside the delay's feedback loop, as on tape and analogue delays: the first echo is coloured and each repeat a little more, so dark echoes keep darkening as they fade.

<img src="assets/screens/granola-settings-delay.png" width="1024" height="768" alt="The DELAY tab with TONE set to DARK, its bar growing left from the middle" loading="lazy">

## Stopping

Stopping a track ends its notes and lets every tail ring out: a HOLOS rack's release, echoes and rooms, WEASEL's space, LILLIPUT's send effects, MANGLER's echo, CHOWN's reverb, what TESTY's filter and CIRCUITS' capacitors hold, GARDEN's strings and processors, AUDREY's reverb and echo, LYRA's voices and delay, and the master DELAY and REVERB.

## LIFEBLOOD inside GRANOLA

**Y** opens [LIFEBLOOD](lifeblood.html) with the six tracks as its inputs, and switches it on the first time. Its controls are LIFEBLOOD's own, Play included, which switches BYPASS. Bank opens its snapshots and Shift + Bank its settings. It has no USB input and no sessions of its own: it is saved with the GRANOLA session.

**Back** returns from LIFEBLOOD's inner pages to its field, then from the field to the track. On the field, **F1** (lit amber there, with F2 a dim white) also returns to the track. The network keeps playing until you leave GRANOLA, and the DELAY and REVERB follow it.

## Recording (Shift + A)

**Shift + A** arms the [RECORDER](recorder.html) without leaving GRANOLA. A red frame surrounds the screen, dim while armed and solid while a take runs, with ARMED, REC and the time, or TAIL at the bottom.

A take starts when a track starts playing and keeps the tail after the last one stops, until the output stays below −90 dBFS for a second or the RECORDER's TAIL limit is reached. Takes go into the loaded RECORDER session, or into RECORDINGS when none is loaded. Each take records the mix as you hear it and, when the session is set to + STEMS, one stem per track that has a sound. The stems are taken before LIFEBLOOD and the master DELAY, REVERB and COMP. Shift + A again disarms the recorder; leaving GRANOLA disarms it too.

## Undo and redo

GRANOLA remembers its last twenty changes. Hold **Shift**, then also hold **FUNC**: F1 and F2 light green. **F1** undoes the last change and **F2** redoes it; keep both held to step further.

- Every random draw is a step, as is a value changed, a snapshot recalled, a LIFEBLOOD network grown, or a click of the Brick Pro's right stick. A direction held on one value counts as one step. Turning the right stick is not a step.
- Storing a snapshot is not a step, because it is a save. Undo never takes away a snapshot you have stored.
- A popup names what came back, with UNDO or REDO large beneath it, or NOTHING TO UNDO.
- Play is never a step, and undo leaves what is playing as it is. The exception is a recalled snapshot: undoing it brings back everything, what was playing included.
- An undone sound comes back as a snapshot brings it back: samples load again, synths are rendered again, racks are rebuilt.
- Entering GRANOLA, loading a session or starting a blank one begins a new history. Saving and loading are not steps.

<img src="assets/screens/granola-undo.png" width="1024" height="768" alt="GRANOLA with the UNDO popup: NEW CLOUD above a large UNDO" loading="lazy">

## Speakers and outputs

GRANOLA can put its tracks on separate outputs: the Brick's own two, an Elektron Outbox 8's eight, and the left and right of each Bluetooth speaker playing. It does this with channels, numbered 1 to 16. Each output plays one channel, and each track plays on one channel or a pair of them.

### The SPEAKERS tab

**SESSION SETTINGS, SPEAKERS** lists every output there is: BRICK L and R (the jack, or the speaker when nothing is plugged in), the Outbox's outputs 1 to 8 while one streams, and each Bluetooth speaker by its name. Up / down choose an output, left / right its channel: OFF, then 1 to 16. Several outputs may play the same channel. Each output shows its channel in that channel's colour, with its level beneath.

An output you have not set takes a default. The Brick plays 1 and 2. A Bluetooth speaker playing alone plays 1 and 2 as well. Every other output takes the next free channel from 3 upwards, the Outbox's outputs first and then the speakers in the order they connected. The first change you make by hand writes down every output's channel, so the others stay where they were. The settings are saved with the session.

**ALIGN**, at the bottom of the tab, deals with Bluetooth's delay of about 0.2 s. On (50 to 500 ms, 200 to start), the Brick and the Outbox wait that long, so every output plays together. Off, the wired outputs play at once, and the Brick goes quiet when a Bluetooth speaker plays one of its channels, so the same sound is not heard twice.

### A track's OUT

**OUT**, the last row of TRACK SETTINGS' MIX tab, sets where the track plays: a pair (1-2, 3-4 and on to 15-16) or a single channel (1 to 16). On a pair the track's left goes to the first channel and its right to the second. On a single channel the track plays in mono. Left / right offer only the OUTs whose channels some output plays, and 1-2 is always offered. A track whose channels no output plays falls back to 1-2, and its row shows PLAYS ON 1-2. Snapshots and undo keep the OUT.

While every track is on 1-2, GRANOLA plays its stereo mix as before. When any track plays elsewhere:

- A track is taken after its whole chain: grains, BODY, filter, LEVEL and PAN.
- Every channel carries the master effects. Each track gets the compressor as the mix has it, and its share of the one DELAY and REVERB, set by its own sends. A track with its sends at 0 comes out dry, and a track's tail stays on its channels after it stops. Nothing is run twice, so the Brick's load barely changes.
- Every channel has its own limiter.

Sessions saved before build 189 had an OUTBOX tab in its place. Its routing is not carried over, so set the tracks' OUT again.

### Connecting an Outbox 8

Switch USB AUDIO IN on first, in SETTINGS on the USB tab (F1 / F2 move between the tabs). Off, the USB-C port never looks for an Outbox and stays a plain computer connection. It is off by default, because while the port looked, even with nothing plugged in, it turned host for a few seconds every minute and the Bluetooth speakers dropped sound each time.

1. Power the Outbox from its USB POWER port, with a charger or a computer.
2. Open GRANOLA with nothing plugged into the Brick's USB-C port. After three seconds the port turns into a host.
3. Connect the Outbox's USB DATA port to the Brick. Its light turns blue and OUTBOX 8 CONNECTED appears.

If the Outbox was plugged in first, unplug it and plug it in again. A computer plugged in while GRANOLA hosts the port gets it back after a few seconds, and leaving GRANOLA returns the port to the computer too.

GRANOLA reads the Outbox's setup and never changes it. The bottom line of the SPEAKERS tab shows its OS version, or what its profile does to the outputs, to fix in Elektron's own setup page.

### LIFEBLOOD's lanes

With LIFEBLOOD playing (not bypassed), its OUT becomes six lanes, and lane 1 plays where track 1 plays, lane 2 where track 2 plays, and so on. While any track is off 1-2, the field draws OUT as six ports on the right, each named after its track's OUT. A track passing straight through keeps its own lane. Every other vessel into OUT is given a lane at random, drawn again whenever the network grows (X) or rewires (A). This means the network's effects wander across the channels. Bypassed, each track plays its own OUT again.

<img src="assets/screens/granola-lifeblood-lanes.png" width="1024" height="768" alt="LIFEBLOOD inside GRANOLA with OUT split into six lanes" loading="lazy">

## GRANOLA in PARLIAMENT

A GRANOLA track can also sit in a seat of [PARLIAMENT](parliament.html), which hosts several appliances at once. A seat draws any source that needs no sample, ATOMSMASH, CHOWN, GARDEN, AUDREY, LYRA and KNOSSOS among them. ATOMSMASH, a synced TESTY LFO, a synced CIRCUITS MOTION, a synced GARDEN hand and KNOSSOS with SYNC on play at PARLIAMENT's tempo. With no sample chosen, an ATOMSMASH seat's LOOP and STREAM play NOISE. On a TESTY, CIRCUITS, GARDEN, AUDREY or LYRA seat, the TRACK inputs are the other GRANOLA seats.

## On the Brick Pro

### The left stick

The Brick Pro's left stick is a DJ filter: turned like a knob, counter-clockwise is a low pass and clockwise a band pass, then a high pass. Unlocked, it filters the whole of GRANOLA. Clicking the left stick locks it to the track chosen. The track is filtered before its sends, so its delay and reverb hear it filtered. Click again to unlock; leaving GRANOLA unlocks it too. The [manual](manual.html#the-dj-filter) has the details.

On a CHOWN, GARDEN, AUDREY, LYRA or KNOSSOS track page, holding Shift gives the left stick to the source, as its section describes, and its click with it. Let go of Shift and it is the DJ filter again, from where it was.

### The right stick

The right stick is a fifth modulator for the selected track, turned by hand. It moves only the MATRIX destinations that no LFO moves, so it works on every SOURCE: through the first nine destinations it reaches the cloud and each source's own macros, and below them PAN, WIDTH, CUTOFF, RESONANCE and the DELAY and REVERB sends.

1. **Click it** to draw 3 to 10 targets among the free destinations, each with its own depth, some up and some down. The popup says how many, or NOTHING FREE when an LFO already moves every destination.
2. **Turn it** like a knob to move them all: clockwise up, the other way down. It starts from the middle, where the track's own values are, and a turn and a half takes it to an end. The values glide, so turning never steps.
3. **Shift + click** lets the targets go where they are.

While you turn it, a popup shows the turn as a bar from the middle, left down and right up, with the targets as squares beneath. On the MATRIX page its depths are a fifth column, S, in white. On a track page, a value the stick moves has a small white square.

**Hold FUNC** and the stick works on every track with a SOURCE at once; empty tracks are left alone. FUNC + click draws each track its own targets, FUNC + Shift + click lets them all go, and FUNC + turning turns every track by the same amount. The popup then has a row for each track, with its bar and its targets.

- It works with the LFOs switched off. An LFO given a route later, by hand or by a draw, takes that destination from the stick.
- It works on the track pages, in TRACK SETTINGS, on the LFO page and in the mixer. It does nothing in LIFEBLOOD.
- A click is a step of undo; turning is not. Snapshots and sessions keep the targets and the turn. In PERFORMANCE they return to how they were when PERF ends, like everything else.
