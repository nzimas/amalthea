# FIREFLIES

FIREFLIES is a group of four to eight pulses. Each has its own speed, and each hears the others. Pull them together and they fall
into step. Let them go and they drift. Push them apart and they keep out of each other's way, so their strikes interlock. Where they
stand at each moment decides both rhythm and sound.

It has 98 recipes in nine families: CLOSE, SKINS, CAMPS, GLASS, MOUTHS, MACHINES, SLOW, PADS and RINGS. They go from dry, close
rhythm to pads.

<img src="assets/screens/fireflies-ring.png" width="1024" height="768" alt="Ring with four pulses pushed apart, threads between them, flower of partials in the middle, and four pulses listed along the bottom" loading="lazy">

## First sound

1. Open FIREFLIES, on the home screen's third page. It starts with a system drawn, stopped.
2. Press **Play**.
3. Press **right** a few times: the pulses pull together. Press **left** and they let go, then push apart.
4. Press **Enter** to scatter them, and hear them find each other again.
5. Hold **SHIFT + X** for a new system.

## Ring

Every pulse is a light that goes round, and it flashes when it sounds. A thread between two lights means that one hears the other: amber as
they are pulled, blue as they are pushed. Lights in step stand in a line, like the hand of a clock.

The flower in the middle has a petal for each partial of the last strike. A full sound is a full flower, and a hollow one has every
other petal. Pulses are listed along the bottom, with the chosen one framed.

| To | Do this |
| --- | --- |
| Push apart, let go, pull together (PULL) | Left / right |
| Choose what they agree on | Up / down |
| Scatter them | Enter |
| Go from tick to tone | SHIFT + left / right |
| Set how far the group shapes the sound (SHAPE) | SHIFT + up / down |
| New colours, rhythm kept | SHIFT + Enter |
| Choose a pulse | F1 / F2, or FUNC + left / right |
| Add a pulse, or take the chosen one away | FUNC + up / down |
| Choose where they gather: one place, two camps, three or four | A |
| Change object: string, glass, bell or plate | FUNC + A |
| Chosen pulse drawn anew | Hold X |
| New system | SHIFT + hold X |
| Variation in the same recipe | FUNC + hold X |
| SETTINGS | B |
| LIFEBLOOD over the pulses | Y |
| SNAPSHOTS, SESSIONS, MIXER | Bank, SHIFT + Bank, FUNC + Bank |
| Undo, redo | FUNC + F1, FUNC + F2 |

No draw touches levels, outputs, key, tempo, DELAY or REVERB. A new system brings its own pans.

## Rhythm

Each pulse has a speed of its own, up to about an octave away from the group's. PULL moves it towards the pulses it hears, and pulled, it
learns their speed as well, so the agreement is exact. Let go, it forgets over some seconds and drifts away.

- **Agreements:** 1:1, 2:1, 3:1, 3:2, 4:3, 5:4, 4:3:2, 5:3:2, 7:5:4 and 1 to 5. In 3:2 one pulse strikes three times while another strikes twice.
  Pulses in step therefore make a polyrhythm that closes on every round.
- **GATHER:** pulled, they meet in one place on the ring, or in two, three or four camps spaced evenly round it.
- **HEARS:** who hears whom. EVERYONE, NEIGHBOURS, TWO CAMPS, A LEADER, UNEVEN RING or A CHAIN.
- **BREATH:** the pull comes and goes by itself, over 2 to 32 bars.

Every draw is run ahead before you hear it. One that would lock for good, or never meet, is drawn again.

**CLOCK** is off to begin with, and ROUND is then in seconds. With it on, a round is a quarter of a beat to 64 beats long, the pulses hear
the beat too, and incoming MIDI clock leads tempo, start and stop.

<img src="assets/screens/fireflies-group.png" width="1024" height="768" alt="SETTINGS, GROUP: GATHER, HEARS, BREATH, BREATH LENGTH, CHORDS and the chosen pulse" loading="lazy">

## Sound

Two sounds share one control, SHAPE. At 0% each pulse plays a train of short sound particles of its own, and the group has no say in it. From
60% up the group is one instrument. In between, both are heard.

**As one instrument,** every strike hits an object: a string, glass, a bell or a plate. Where the pulses stand at that moment decides which
partials ring:

| Group stands | You hear |
| --- | --- |
| In one place | Every partial, full |
| In two camps | Even partials: hollow, an octave up |
| In three camps | Every third partial |
| Scattered | An uneven mix, different at the next strike |

The lowest pulse follows this only in part, so there is always a bass.

**Trains** are pulsar synthesis, Curtis Roads' method: at every period of the pitch, up to four short particles, each with its own wave and
frequency. There are 47 voices of them, from dry and close to wide ones that swell.

Pitch never moves while anything sounds. A new note starts on its own strike, and all notes are in the session's scale. A pulse alone keeps
one note. In step, all of them take the group's chord, which moves on every few rounds; CHORDS chooses the progression.

| SETTINGS, SOUND | What it does |
| --- | --- |
| COLOUR | Dark or bright |
| MEMORY | Partials of earlier strikes linger in later ones |
| SHARE | A pulse takes the colour of one it stands with, and gets its own back when alone |
| THIRD | Two pulses landing within 45 ms make a third, longer sound out of both |
| AIR | Disagreement turns to breath |
| BLOOM | How much agreement opens the trains |

<img src="assets/screens/fireflies-sound.png" width="1024" height="768" alt="SETTINGS, SOUND: OBJECT GLASS, SHAPE, COLOUR, MEMORY, SHARE, THIRD, AIR and BLOOM as bars" loading="lazy">

## MIDI

- **In:** keys held on a keyboard are the group's chord, sustain pedal included. Let go, and its own chords return. Bluetooth or USB.
- **Out:** MIDI OUT, in SETTINGS, sends every strike, with a channel for each pulse.

## LIFEBLOOD, mixer and speakers

**Y** opens [LIFEBLOOD](lifeblood.html). Each pulse has its own input there, in its colour, after its LEVEL and PAN. Pulses can come and go without
changing the others' inputs. A third sound belongs to two pulses, so half of it goes into each one's input.

MIXER has LEVEL, PAN and **OUT** for each pulse, so a group can stand around you over several [speakers](manual.html#speakers). Hold X there
to share the pulses out among them. With LIFEBLOOD on they stay on their OUTs, and an effect plays on the OUT of a pulse that
feeds it.

DELAY and REVERB, in the FX tab, start at 0% in every session.

<img src="assets/screens/fireflies-lifeblood.png" width="1024" height="768" alt="LIFEBLOOD over FIREFLIES: six pulses enter on the left, and leave through ports 1-2, 3-4, 5-6 and 7-8" loading="lazy">

## Snapshots and sessions

There are 64 **snapshots** and 64 **sessions**: hold Bank stores, tap recalls. A snapshot holds everything, Play and LIFEBLOOD included.
[RECORDER](recorder.html) takes a stem for each pulse. Stop lets tails ring.

## FIREFLIES in PARLIAMENT and ORCHESTRA

[PARLIAMENT](parliament.html) seats two, each a whole FIREFLIES. CLOCK starts on there, and tempo, key, LIFEBLOOD, snapshots and sessions are
PARLIAMENT's. FUNC + left / right choose a pulse, because F1 / F2 change seat.

[ORCHESTRA](orchestra.html) records it like any other appliance, and offers a loop as long as one breath, or one round if the group doesn't breathe.

## On Brick Pro

- **Left stick:** left and right push apart and pull together, a flick up or down changes what they agree on, and its click scatters them.
- **Right stick:** left and right go from tick to tone, up and down move SHAPE, and its click draws new colours.
- Values stay where the sticks leave them.
- **SHIFT + left stick** is the [DJ filter](manual.html#dj-filter).

## Limits

We tested FIREFLIES on a computer. We haven't measured how much of the Brick's processor it takes; our estimate is a tenth of one core, up to
a fifth for the heaviest groups.
