# FIREFLIES

FIREFLIES is a group of four to eight pulses. Each has its own speed, and each hears the others. Pulled, they fall into step.
Let go, they drift. Pushed, they keep out of each other's way and interlock. Where they stand decides how they sound. It is the
fifteenth appliance, and PARLIAMENT seats two.

It has 98 recipes in nine families: CLOSE, SKINS, CAMPS, GLASS, MOUTHS, MACHINES, SLOW, PADS and RINGS.

## The ring

Every pulse is a light that goes round, and it flashes when it sounds. A thread between two lights means one hears the other. It
glows amber as they are pulled and blue as they are pushed. Lights in step stand in a line, like the hand of a clock. The flower in
the middle has a petal for each partial of the last strike: a full sound is a full flower, a hollow one has every other petal. Two
pulses that make a third sound are joined by a flash, and a pulse that takes another's colour turns towards it. Pulses are listed along
the bottom, the chosen one framed.

| Button | Does |
|---|---|
| LEFT / RIGHT | PULL: apart, free, together |
| UP / DOWN | what they agree on, a step at a time: 1:1, 2:1, 3:1, 3:2, 4:3, 5:4, 4:3:2, 5:3:2, 7:5:4, 1 to 5 |
| ENTER | scatters them |
| SHIFT + LEFT / RIGHT | tick or tone |
| SHIFT + UP / DOWN | SHAPE: how far the group shapes the sound |
| SHIFT + ENTER | new colours, rhythm kept |
| F1 / F2, or FUNC + LEFT / RIGHT | chooses a pulse (in a seat, FUNC + LEFT / RIGHT) |
| FUNC + UP / DOWN | adds a pulse, or takes the chosen one away |
| A | where they gather: one place, two camps, three, four |
| FUNC + A | object: string, glass, bell, plate |
| X held | chosen pulse anew |
| SHIFT + X held | a new system |
| FUNC + X held | a variation in the same recipe |
| B | SETTINGS: PLAY, GROUP, SOUND, FX, SPKR (F1 / F2) |
| Y | LIFEBLOOD over the pulses, an input each; BACK or F1 returns |
| bottom-middle | SNAPSHOTS; with SHIFT, SESSIONS; with FUNC, MIXER |
| FUNC + F1 / F2 | undo, redo |

Sticks (Brick Pro). Left: apart and together, flicked up or down for what they agree on, and its click scatters. Right: tick and
tone, SHAPE, and its click draws new colours. Values stay where the sticks leave them. SHIFT + left stick is the DJ filter.

No draw touches levels, outputs, key, tempo, DELAY or REVERB. A new system brings its own pans.

## Rhythm

Each pulse has a phase and a speed, up to about an octave off the group's. PULL is a Kuramoto coupling: a pulse is moved towards those it
hears. Pulled, a pulse also learns their speed, so the agreement is exact and does not lag. Let go, it forgets over some seconds and
drifts away.

- **Agreements.** A pulse with 3 in 3:2 strikes three times while it goes round once. Pulses in step therefore make a polyrhythm that
  closes on every round.
- **GATHER.** Pulled, they gather in one place on the ring, or in two, three or four camps evenly round it.
- **Who hears whom** (HEARS): EVERYONE, NEIGHBOURS, TWO CAMPS, A LEADER, UNEVEN RING, A CHAIN.
- **BREATH.** The pull comes and goes over 2 to 32 bars. It takes hold at one level and lets go at a lower one.
- **Every draw is run ahead before it is offered.** One that is locked for good, or never meets, is drawn again.
- A pulse never strikes fast enough to be a ratchet. The closest measured, over all recipes, is 0.12 s.

**CLOCK** (SETTINGS, PLAY) is off when FIREFLIES stands alone: ROUND is in seconds. On, a round is 1/4 of a beat to 64 beats of the
tempo, the pulses hear the beat too, and an incoming MIDI clock leads tempo, start and stop. A seat starts with it on.

## Sound

Two sounds share one control, SHAPE. At 0 % each pulse plays its own train of particles and the group has no say in it. From 60 % the
group is one instrument. Between the two, both are heard. SHAPE and the rest take effect at each pulse's next strike.

**Pitch never moves while anything sounds.** A new note starts on its own strike. All notes are in the session's scale.

### The group as an instrument

Every strike hits an OBJECT: a string, glass, a bell or a plate. Where the pulses stand at that moment decides which partials ring.
Partial m is as strong as the length of the mean of exp(i 2 pi m phase) over the group.

| Group | Heard |
|---|---|
| in one place | every partial, full |
| two camps | even partials, hollow, an octave up |
| three camps | every third partial |
| scattered | uneven, and different at the next strike |

The lowest pulse follows this rule only in part, and stays a string where the object is glass or a plate, so there is always a bass.

| SETTINGS, SOUND | Does |
|---|---|
| COLOUR | dark or bright |
| MEMORY | partials of earlier strikes linger in later ones |
| SHARE | a pulse takes the colour of one it stands with, a step at each strike, and gets its own back when alone |
| THIRD | two pulses landing within 45 ms make a longer third sound out of both, richer the closer they land; its lower partials are put in the scale. Twice a second at most |
| AIR | disagreement widens partials into breath, in steps |
| BLOOM | how much agreement opens the trains |

### Trains

A train is pulsar synthesis: at every period of the pitch, up to four short particles, each with its own window, wave and frequency.
There are 47 voices, dry ones close by and wide ones that swell. For the instrument, a voice's formants are its colour.

TICK / TONE is how long either sound lasts, from a click to a tone that holds.

A pulse alone keeps one note. In step, all of them take the group's chord, a second note joins, and the chord moves on every few
rounds. CHORDS picks the progression.

## MIDI

- **In** (standalone): keys held are the group's chord, with the sustain pedal. Released, its own chords return. By USB or Bluetooth.
- **Out:** MIDI OUT in SETTINGS sends every strike, a channel for each pulse.

## Sessions, snapshots, effects

64 snapshots hold everything, PLAY and LIFEBLOOD included. 64 sessions are in `fireflies-session-slots`. FIREFLIES starts blank and
stopped every time, with REVERB and DELAY at 0. STOP lets tails ring. MIXER has LEVEL, PAN and OUT for each pulse, and X there
shares the pulses out among the speakers. STUDIO records a stem for each pulse, as it
goes into LIFEBLOOD.

## LIFEBLOOD and SPEAKERS

**Each pulse has its own input in LIFEBLOOD,** four to eight of them, numbered and coloured as the pulses. It is stereo, after the pulse's
LEVEL and PAN and the LEVEL in SETTINGS, before DELAY and REVERB.

- X and A spread the pulses over the effects, some straight to OUT, as in the other appliances.
- A pulse added gets an input and a vessel. One taken away goes with its own. The other pulses keep theirs, and nothing is built anew.
  Drawing a pulse again or turning it down changes no vessel.
- A third sound belongs to two pulses, so half of it goes into each one's input, at that pulse's LEVEL and PAN, and plays on both OUTs.
- Where several pulses flow into one effect, it hears them as loud as it would hear them in one stereo mix.
- Snapshots, undo and sessions hold the inputs.
- **Sessions and snapshots of build 262** have a network with one stereo IN. Every pulse gets all the vessels that IN had, so it sounds as it did. A
  or X spreads the pulses.

**Each pulse plays on its OUT, with LIFEBLOOD off and on.** DELAY and REVERB are shared out by how much each pulse feeds them. With LIFEBLOOD on, a pulse
going straight to OUT stays on its own channels. An effect plays on the OUT of a pulse that feeds it: its own when it is fed by one, one
of theirs, drawn, when it is fed by several. The field then shows a port for each OUT in use.

LIFEBLOOD's own compressor and EQ act on the stereo mix, and not on separate channels, as in GRANOLA.

In PARLIAMENT and ORCHESTRA, key, tempo, LIFEBLOOD, MIXER, SNAPSHOTS and SESSIONS are theirs. A seat is one
input of their LIFEBLOOD and plays on one OUT, the seat's; its own MIXER has LEVEL and PAN. ORCHESTRA offers a loop as long as one
breath, or one round when the group does not breathe.

## In the source

- `fireflies_field.*`: rhythm, with no knowledge of sound.
- `fireflies_sound.*`: sound, with no knowledge of rhythm. A kind of particle is a `PulseVoice`: `shape`, `strike`, `rest`, `quiet`,
  `render`. TRAINS is the only kind.
- `fireflies_group.*`: the group as an instrument. All pulses draw on one store of sines; the quietest notes give way first.
- `fireflies_engine.*` joins them; `fireflies_dsp.*` is the audio host; `fireflies_state.cpp` the session file.
- Recipes and voices are in `fireflies_recipes.inc` and `fireflies_timbres.inc`. `tools/fireflies_loudness.py` writes the two loudness tables, and must be
  run again after either changes.
- `tools/fireflies/hybrid` has the sketches the instrument was made from. `fireflies_render camps` plays one group in each grouping.
- Pulsar synthesis is Curtis Roads'. Pulsars driven by coupled oscillators were proposed before, at NIME 2024
  (<https://nime.org/proceedings/2024/nime2024_60.pdf>).
- All of it is our own code. TouchPulsar, nuPG, CollectiveRhythmsToolbox and Kuroscillators were read for ideas; nothing is copied from them.

## Checked, and not

`fireflies_tests` checks that every recipe comes out alive, whole and heard; that free and together differ; that each voice's pitch and each object's partials stand still; that
groups stand as asked;
the closest strikes; controls, sticks, undo, snapshots, sessions, MIDI, LIFEBLOOD, seats; that a pulse alone reaches only its own input
and its own channels; that a network of build 262 sounds as it did; and it draws every screen. `AMALTHEA_PICTURES=folder
fireflies_tests screens` keeps the pictures.

CPU has not been measured on a Brick. On a Mac core the mean is about 0.5 %, the most about 0.9 %. The estimate for the Brick is 7 to 10 % of a
core, up to 20 %.

LIFEBLOOD costs what its effects cost. On the Mac, eight inputs in place of one add 0.06 % of a core, and separate outputs another 0.23 %. The
estimate for the Brick is 1 % and 3 to 5 %.
