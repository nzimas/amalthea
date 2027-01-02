# PARLIAMENT

PARLIAMENT runs other appliances inside it. It has eight **seats**, and each seat holds one part of another
appliance: TRACKER track, DRUMATIC row, GRANOLA track, ARSONIST member, whole ATTIC, PLEXUS, UNIVERSE, VAULT or FIREFLIES. Each runs on its own
appliance's engine and is played with that appliance's own pages and gestures. PARLIAMENT provides what is around
them: the chamber where seats sit, one tempo and key for all of them, mixer, shared master effects,
LIFEBLOOD, snapshots and sessions.

In other words, PARLIAMENT has no sound of its own. It is a way to play a GRANOLA cloud, a DRUMATIC row, an ARSONIST
guitarist and an ATTIC patch together, in time and in one key, and to store and recall them as one machine. It is on
the home screen's second page, after ARSONIST. Like every appliance it starts blank: eight empty seats, at a random
tempo and key.

<img src="assets/screens/parliament-chamber.png" width="1024" height="768" alt="PARLIAMENT's chamber: tempo, key and beat above eight seats, five of them taken" loading="lazy">

## Seats

| Appliance | What a seat holds | Seats at most | How it works |
| --- | --- | --- | --- |
| TRACKER | One track: its instrument and its notes | 12 | [TRACKER](tracker.html) |
| DRUMATIC | One row, in any of its seven engines | 8 | [DRUMATIC](drumatic.html) |
| GRANOLA | One track | 6 | [GRANOLA](granola.html) |
| ARSONIST | One member of the band, looping one part | 8 | [ARSONIST](arsonist.html) |
| ATTIC | Whole ATTIC: its chain, modulators and settings | 4 | [ATTIC](attic.html) |
| PLEXUS | Whole PLEXUS, looping the other seats | 2 | [PLEXUS](plexus.html) |
| UNIVERSE | Whole UNIVERSE: its rack and its cables | 2 | [UNIVERSE](universe.html) |
| VAULT | Whole VAULT: one synthesizer and its sequence | 4 | [VAULT](vault.html) |
| FIREFLIES | Whole FIREFLIES: its group of pulses | 2 | [FIREFLIES](fireflies.html) |

Limits are the appliances' own: TRACKER has twelve tracks, GRANOLA six, and so on. PARLIAMENT hosts four ATTICs,
each a separate engine. Any mix of appliances can fill the eight seats.

What a new seat gets:

- **TRACKER:** track's instrument drawn anew, then its notes.
- **DRUMATIC:** random drum machine (HOLOS, BDSM, GLEETCH, NEURAL, BYTEME, MEKANOS, MORPHINE or THRIFTY) and whole row from its
  recipes. MORPHINE is drawn only when [its file](drumatic.html#morphine) is on the card.
- **GRANOLA:** source that needs no sample (SYNTH, LILLIPUT, WEASEL, HOLOS, ATOMSMASH, CHOWN, TESTY, CIRCUITS,
  GARDEN, AUDREY, LYRA, KNOSSOS, METALBOX or one of VAULT's synthesizers) and whole patch. A TESTY or CIRCUITS seat is drawn to play by itself, with nothing fed in. SOURCE can still be set
  to SAMPLE on track's settings.
- **ARSONIST:** member with random instrument, its sound and part, in any genre and style.
- **ATTIC:** whole patch from any recipe.
- **PLEXUS:** empty looper that hears every other seat. Nothing is recorded until you press RECORD or switch AUTO on.
- **UNIVERSE:** whole system from any recipe, kept to about a quarter of a processor core.
- **VAULT:** CS-80 with a recipe and a sequence drawn, on MIDI channel 1 to 4 by seat.
- **FIREFLIES:** whole system from any recipe, on PARLIAMENT's tempo.

## Chamber

Eight seats in two rows of four. A seat shows its appliance's mark and colour, its sound's name and kind (for an ATTIC,
its recipe and its chain), play lamp and level meter. Tempo, key and four beat lamps are at the top.

| To | Do this |
| --- | --- |
| Choose seat | Cross, or F1 / F2 |
| Take empty seat: appliances are offered as cards, and new part is drawn in the one chosen | Enter on empty seat |
| Open seat in its own appliance | Enter on seat |
| Seat's settings page in its appliance | B |
| Seat's part drawn anew | Hold X |
| New sequence, sound kept | SHIFT + hold A |
| New sound, sequence kept | SHIFT + hold X |
| Empty the seat (EMPTY SEAT n? asks KEEP / EMPTY) | SHIFT + Enter |
| Start or stop seat chosen | Play |
| Start every seat, or stop them all if any plays | SHIFT + Play |
| Arm / disarm recorder: PARLIAMENT's mix and stem per seat | SHIFT + A |

Appliance cards are laid out as on the home screen, three across: cross chooses, Enter takes, Back closes. UNIVERSE, VAULT and FIREFLIES are on
their second page, below.
Each card shows how many of that appliance's parts are seated out of how many it has. A full one says so when chosen.

<img src="assets/screens/parliament-choose-attic.png" width="1024" height="768" alt="Choosing appliance for a seat: TRACKER, DRUMATIC, GRANOLA, ARSONIST, ATTIC and PLEXUS cards, each with its seats taken" loading="lazy">

SHIFT + hold A and SHIFT + hold X split a part into its sequence and its sound, each appliance in its own way:

- **TRACKER:** note column, or instrument.
- **DRUMATIC:** row's rhythm in its engine, or its sound varied sharply.
- **GRANOLA:** SYNTH and METALBOX their line or their sound; HOLOS its SEQ or the rest of its rack; WEASEL its SEQUENCER or its other
  modules; ATOMSMASH its sequence, or its sound and glitch; CHOWN its cursors placed anew, or its sound varied in its
  recipe; TESTY its GENERATOR, or its sound; CIRCUITS its fingers' motion, or its sound; GARDEN its two hands, or its sound varied sharply; AUDREY its echo, or its sound varied
  sharply; LYRA one of its hands, or its sound varied sharply; KNOSSOS its two sequencers, or its sound varied sharply. LILLIPUT has no sequence: SHIFT + hold A says NO
  SEQUENCE, and SHIFT + hold X draws a new patch.
- **ARSONIST:** member's part, or its sound.
- **ATTIC:** no sequence (NO SEQUENCE). SHIFT + hold X is a variation in its recipe; hold X a whole new patch.
- **PLEXUS:** no sequence either. SHIFT + hold X varies its Game and hold X draws a new one; its loop goes on.
- **UNIVERSE:** no sequence either. SHIFT + hold X is a variation in its recipe, hold X a whole new system.
- **VAULT:** pitch, rhythm and modulation of its sequence at once, or a new tone.
- **FIREFLIES:** its rhythm, or its colours. Hold X draws a whole new system.

## Each seat plays alone

- Play starts or stops one seat. The first seat started starts the clock, and every appliance runs from it.
- A seat started while others play **waits for the next bar** (its lamp blinks gold with the beat), then plays from
  its first step, in time with the others.
- A seat stopped lets its notes ring.
- An ARSONIST seat loops one part. Its song belongs to ARSONIST's own sessions.

## Seat open

Enter on a seat opens it: its appliance draws its own pages, showing the seat's part alone, without the appliance's
other tracks or their numbers. Everything works as in that appliance, with these exceptions:

- **F1 / F2** (on the seat's main or settings page) move to previous or next seat taken. **Back** or **Home** on
  the main page returns to the chamber.
- **Play** is the seat's; SHIFT + Play is every seat's.
- **Y**, **Bank**, **SHIFT + Bank** and **FUNC + Bank** are PARLIAMENT's: LIFEBLOOD, SNAPSHOTS, SESSIONS and MIXER.
  The appliance's own snapshots, sessions and mixer are not used.
- GRANOLA's PERF (hold B) and DRUMATIC's PERFORMANCE (FUNC + B) are off: LIFEBLOOD performs instead.

<img src="assets/screens/parliament-seat-1.png" width="1024" height="768" alt="Seat open: DRUMATIC NEURAL row" loading="lazy">

### ARSONIST seats

- The member's SONG page is not used. **A** on its TRACK page opens its LFOS (hold A switches them off and on); Back
  returns to the member.
- Every member has **GENRE**, **STYLE** and **PART** on its TRACK page: on RIFF for guitars and bass, VOICE for synths, SECTION for ORCHESTRA and KIT for
  drums. UP / DOWN choose one, LEFT / RIGHT step it, and the part is drawn anew in it.
- Hold X draws any genre, style and part, with a sound for it. SHIFT + hold X draws new notes in the same three. SHIFT + hold A draws another part of
  its genre and style. SHIFT + hold B on RIFF draws any genre and keeps the rig.
- A member that is the only one playing notes gets chords of its style. Beside others it stays on theirs.
- Parts that answer a rhythm guitar (HARMONY, OCTAVE, FOLLOW) are offered only when one plays.
- No draw touches DELAY and REVERB sends. [ARSONIST](arsonist.html#genre-style-and-part)'s manual has the rest.

### ATTIC seats

An ATTIC seat opens on its CHAIN page, with MODULATORS page on A and every ATTIC gesture, as described in
[ATTIC](attic.html). Differences:

- It plays in stereo: its ROUTING draws over two channels, and the seat's OUT (see MIXER, below) says where they
  go.
- Its draws are kept within 0.15 of the Brick's audio time, where ATTIC on its own may take about half. Four ATTIC
  seats together take at most 0.6. Patches are therefore smaller: fewer units, lighter modules. A draw that is
  still over its share after trimming is thrown away and drawn again, so a seat never takes more than it can keep up
  with.
- Every pitch is in PARLIAMENT's key and scale. GEN notes and pitches of COMB, BAND, DIST, FILTER and RINGS snap
  to nearest note of the scale. PITCH and PLAY shifts, TIME's transposition, FREEZE's shift and HOLE's speeds and
  grain pitch snap to its intervals.
- CLONE follows PARLIAMENT's tempo.
- There is no master REVERB of its own and no REVERB tab. Sources' SENDs go to PARLIAMENT's reverb, with the
  seat's LEVEL and PAN, on top of the seat's own REVERB send.
- Y is LIFEBLOOD, so a module cannot be bypassed with Y in a seat.

**B** on an ATTIC seat in the chamber opens its **TRACK** page: LEVEL, PAN, DELAY and REVERB (its sends into
PARLIAMENT's master effects), MORPH and ROUTING. UP / DOWN choose, LEFT / RIGHT change (SHIFT or FUNC: ten times
further).

<img src="assets/screens/parliament-attic-track.png" width="1024" height="768" alt="ATTIC seat's TRACK page: LEVEL, PAN, DELAY, REVERB, MORPH and ROUTING" loading="lazy">

### PLEXUS seats

A PLEXUS seat loops the other seats. Enter on AUDIO IN chooses which ones; a new seat hears them all, and never itself. Two
PLEXUS seats can hear each other. The functions that start on the bar start on PARLIAMENT's bar. Y is LIFEBLOOD, so MULTIPLY is
worked on the panel with Enter.

### VAULT seats

Four VAULT seats listen on MIDI channels 1 to 4, so a sequencer plays each one by itself. Tempo, key and LIFEBLOOD are
PARLIAMENT's. F1 / F2 in SETTINGS change the tab, not the seat. SETUP begins with SYNTH, which goes through all
twelve synthesizers. Each is found again as you left it. [WAVESTATION](vault.html#wavestation),
[VIRUS C](vault.html#virus-c), [FIZMO](vault.html#fizmo) and [JD-990](vault.html#jd-990) are silent until you supply their files.

### FIREFLIES seats

Tempo, key, LIFEBLOOD, snapshots and sessions are PARLIAMENT's, and CLOCK starts on. FUNC + LEFT / RIGHT choose a pulse. F1 / F2 in SETTINGS change
the tab, not the seat. The group is one input of LIFEBLOOD and plays on the seat's OUT; its own MIXER has LEVEL, PAN, DELAY and REVERB.

## One tempo, one key, one master

PARLIAMENT's TEMPO (40 to 290 BPM), ROOT and SCALE are written into every appliance seated. A new key moves
TRACKER's notes, renders GRANOLA's SYNTH lines again, moves DRUMATIC and ARSONIST with it, and ATTICs' pitches.
GRANOLA's ATOMSMASH tracks and ATTIC's CLONE follow the tempo.

The master DELAY, REVERB and COMPRESSOR are PARLIAMENT's, with GRANOLA's curves, fed by every seat's DELAY and REVERB
sends. The mix ends in a limiter at -1 dBFS.

COMPRESSOR is OFF in every new session. Switch it ON in the COMP tab of SESSION SETTINGS, and it works on the mix of all seats, before DELAY and REVERB return. An appliance's own
compressor rests while it is in a seat.

PROFILE sets its five knobs at once, and reads CUSTOM when you turn one by hand. Six profiles are in every appliance: GLUE, CLEAN, PUNCH, TIGHT, LEVEL and LOUD. Six are
PARLIAMENT's own: DESK, CLUB, SOUND SYSTEM, RADIO, CHAMBER and WALL. A session saved before this setting existed opens with its compressor ON, at the values it had.

## LIFEBLOOD (Y)

**Y** opens [LIFEBLOOD](lifeblood.html) over the eight seats, each seat an input. Once Y has been pressed the seats
play through it until you leave PARLIAMENT. **Play is BYPASS** there, as in every LIFEBLOOD: the buttons do what the
page shown gives them. Back, Home or F1 on the field return to the chamber; FUNC + Bank opens MIXER. Its
tempo-synced effects follow PARLIAMENT's tempo.

## MIXER (FUNC + Bank)

Fader per seat, in its appliance's colour. LEFT / RIGHT (or F1 / F2) choose seat, UP / DOWN move its fader at
once (SHIFT: 10 % steps). 80 % is the seat's own level. A seat's fader moves its DELAY and REVERB sends with it, and a
LILLIPUT seat, which has no LEVEL on its own page, is levelled here. There is no MUTE or SOLO: stop a seat to silence
it.

At the foot of each strip is the seat's **OUT**, channels it plays on, in the channel's colour. Enter takes the
next OUT and SHIFT + Enter the one before. Outputs themselves are set in SPEAKERS tab of SESSION SETTINGS;
the [manual](manual.html#speakers) explains both. A seat keeps its share of PARLIAMENT's DELAY and REVERB on its own
channels. With LIFEBLOOD on seats keep their OUTs too, and an effect plays on the OUT of a seat that feeds it.

<img src="assets/screens/parliament-mixer.png" width="1024" height="768" alt="PARLIAMENT's MIXER: fader per seat" loading="lazy">

## Snapshots (Bank)

64 snapshots, on a page of eight rows of eight. Hold stores, tap recalls. A snapshot is the whole machine: seats and which of them play, tempo,
key, master effects, LIFEBLOOD's network, and each appliance's own state, kept in that appliance's snapshot of
the same number (TRACKER's pattern, GRANOLA's and DRUMATIC's snapshots, ARSONIST as it was, each ATTIC's machine).

Tapped while seats play, a snapshot waits for the next bar (its tile blinks) and comes in on the bar line. The seats it
starts join there, from their first step. The seats it stops play on to the bar line and stop exactly on it, their
notes left to ring. Stopping everything meanwhile drops the cue.

<img src="assets/screens/parliament-snapshots.png" width="1024" height="768" alt="PARLIAMENT's SNAPSHOTS, three stored" loading="lazy">

## Sessions (SHIFT + Bank)

64 sessions. Tap loads, hold saves; + above the slots gives a blank session (eight empty seats, random tempo and
key). Enter opens SESSION SETTINGS, in five tabs that F1 / F2 change:

| Tab | Fields |
| --- | --- |
| TEMPO | TEMPO (SHIFT: by ten), ROOT, SCALE |
| DELAY | TIME, FEEDBACK, TONE, LEVEL |
| REVERB | DECAY, PREDELAY, WIDTH, LOW, HIGH, LEVEL |
| COMP | COMPRESSOR (ON / OFF), PROFILE, THRESHOLD, RATIO, ATTACK, RELEASE, MAKEUP (up to 18 dB) |
| SPEAKERS | Each output's channel, and ALIGN (see the [manual](manual.html#speakers)) |

UP / DOWN choose field, LEFT / RIGHT change it; Enter or B returns to the chamber.

A session is a folder, `parliament-session-slots/slot-NN/`, holding PARLIAMENT's own file, each hosted appliance's own
session (ATTICs as `attic/slot-0N.attic`), TRACKER's bank and LIFEBLOOD's networks. A slot shows as stored only
once all of it is written.

## Recording and leaving

**SHIFT + A** arms and disarms the STUDIO recorder from the chamber or a seat. It records PARLIAMENT's mix and a stem per
seat.

To leave, hold FUNC, then SHIFT: EXIT PARLIAMENT? and then SAVE BEFORE EXIT?. Entered again, PARLIAMENT starts blank.
Installer asks whether to install PARLIAMENT, like every appliance.

## On Brick Pro

The Brick Pro's left stick is a DJ filter: turned like a knob, counter-clockwise is low pass and clockwise band
pass, then high pass. Unlocked, it filters the whole of PARLIAMENT. Clicking the left stick locks it to the seat open, or else the seat chosen in the chamber. A seat is filtered as it plays into the chamber; the appliance inside the seat does not filter its own parts. Click again to
unlock; leaving PARLIAMENT unlocks it too. The [manual](manual.html#dj-filter) has the details.

In an ATTIC seat the right stick works as in ATTIC: its click draws values of the patch and turning moves them. The
side button's PERFORMANCE belongs to ATTIC on its own and does nothing in a seat.
