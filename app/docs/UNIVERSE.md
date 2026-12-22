# UNIVERSE

UNIVERSE is a modular system that is put together on the spot and plays itself. It is the twelfth appliance, and
PARLIAMENT seats two of them at most. Build 228, not judged by ear yet.

VCV Rack is the model, and what its library offers is what the modules cover: oscillators, physical models, samplers,
filters, folders, delays, reverbs, envelopes, chaos, clocks and sequencers, eighty-seven kinds in all. The engine is our own, written for the
Brick: blocks of 32 frames, control once a block, nothing allocated while it sounds. MACRO and
RESONATOR use the Mutable Instruments engines already in Amalthea.

## A patch

Every patch is drawn from a recipe, grown, half the time crossed with part of a second recipe, and given a few cables of
its own. Two draws of one recipe are therefore two different systems. Each kind of module has a cost, measured, and a
patch stops growing where the Brick would: half a core standing alone, about a quarter in a seat.

Press PLAY and it starts. EVOLVE (SETTINGS) is how much it changes by itself as it goes: knobs drift, sections come and
go. STOP lets the tails ring. A new patch crossfades with the old one over CROSSFADE.

There are 646 recipes in twelve families: COSMOS 97, ABYSS 67, IDM 58, MACHINE 53, LABORATORY 50, CONCRETE and ELEKTRONIK
49, ACOUSMATIC 48, ORGANISM 46, DRONE 45, RITUAL 44 and FIELD 40. They come from:

- Patchstorage: 80 from the shape of shared patches, only which kind of module goes into which (`tools/universe_seeds.py`),
  and 40 from what the authors say their patches do. The number beside each in `src/universe_seeds.inc` and
  `src/universe_patches.inc` is the patch's own. Modules, settings and names are ours.
- The GRM and its archives: 40 from techniques described in analyses, theses, interviews and programme notes
  (`src/universe_grm.inc`). None is a piece made over.
- 63 are written around the twelve modules below (`src/universe_exotic.inc`).
- 68 are dry: single tones, textures and sequences (`src/universe_dry.inc`).
- The rest are written here, among them the IDM and cosmic ones (`src/universe_idm.inc`, `src/universe_cosmic.inc`).

Most patches stand close. A long PLATE is left in about 90 recipes, mainly ABYSS, COSMOS and DRONE. The others end dry,
in a small room, with one voice only sent to PLATE, or in something else: PHASER, PANNER, SPRING, CHAMBER, TAPE ECHO,
ENSEMBLE, SYMPATHY. One draw in eight that has no space of its own is given a small one.

TAPE and GRAIN CLOUD play recordings from the card, HARVESTER's and the sample folders', and make their own material when
there are none. TAPE does not loop a silence: it moves on to the next place in the recording where there is sound. A recipe may name a loudspeaker; with none there, that cable goes to LEFT or RIGHT.

## Twelve modules for what rubs, speaks and breaks

| Module | Does |
|---|---|
| WAVESETS | cuts the sound where it crosses zero and works on its cycles: drops, repeats, averages, redraws, reverses them, or gives them the lengths of another sound |
| DUFFING | a forced spring with two places to rest, scraping a metal body that answers back. It holds a tone, then loses it |
| FRICTION | a hand dragging an object that sticks and slips: a door, a glass, a bowl, a sheet, a rope, a floor |
| BREAKPOINTS | a wave made of 3 to 48 points, and each point takes a random step every time round |
| THROAT | vocal folds and a tube with tongue, nose and lips. IN puts another sound in place of the folds |
| SEPARATOR | splits a sound into what holds, what strikes and what is left, each with its own output |
| TRANSMISSION | sends the sound on a carrier to a receiver that follows it badly. SPLIT pulls them apart, LOST says when it has lost it |
| SPIRAL | a piece of the sound goes round and each turn is shorter, or longer, than the last, until the turns are a tone |
| MEMORY | keeps a minute and goes back to it: on an attack, when something resembles it, or when all falls quiet. What is recalled often wears |
| CHAMBER | a room with slanted walls, the sound moving in it, and a listener for each of four outputs. STRETCH takes the room out to seconds |
| FIELD | a plane of 16 by 16 that lives by a law (air, rain, sand, spins, life, spirals), read in five places |
| FORM | a piece of 1 to 20 minutes with a beginning, a climax and an end: LEVEL, DENSITY and TENSION for the patch to follow. DYNAMICS lets it set the level of the whole patch, silences too |

PLATE has a BEND knob: its delays leave the lengths that make it smooth, and it goes from a plate to bent metal.

## The rack

Two rows, down to the bottom of the screen: mostly what is heard above, what moves it below. A cable that ends at a knob
moves that knob.

| Control | Does |
|---|---|
| SHIFT + cross | chooses a module |
| UP / DOWN, LEFT / RIGHT | choose a knob, turn it (faster when held) |
| ENTER | another module of the same role in its place |
| X held | the module's knobs, drawn |
| SHIFT + X | a whole new system, from any recipe |
| FUNC + X held | MUTATE: the recipe drawn again, modules and cables with it; on a rack worked by hand, its own modules with the knobs moved and, about every other time, some cables too |
| FUNC + A held | VARIATION: one to three knobs on up to half of the modules, a little. Modules, cables, switches and sounds stay |
| FUNC + RIGHT, FUNC + LEFT | a cable more, a cable less, at random |
| FUNC + UP, FUNC + DOWN | a module more, with no cables; the selected one out, with its own (ENTER confirms) |
| SHIFT + B | empties the rack down to OUTPUT |
| F1, F2 | undo, redo: thirty steps. Dimly lit |
| Right stick (Brick Pro) | turned, 5 to 20 knobs at once; its click draws them, SHIFT + click lets them go |
| A | cables: all, this module's, none |
| B | SETTINGS: SETUP, VERB, SPKR (F1 / F2 between them) |
| L2 / R2 | move along the rack |
| Bottom middle button | SNAPSHOTS; with SHIFT, SESSIONS; with FUNC, SETTINGS |

In a PARLIAMENT seat F1 and F2 go to the next seats as in every other, and undo is SHIFT + FUNC + F1 / F2.

## The right stick (Brick Pro)

As in ATTIC (docs/ATTIC.md): the stick is turned in a circle like a knob, a turn and a half from the middle to either end.

- **Click** draws 5 to 20 knobs anywhere in the rack. Each has its own distance and its own direction, so some go up while
  others go down. Back in the middle they are where they were.
- **SHIFT + click** lets them go. The knobs stay where they are. Both clicks are steps of F1 / F2.
- It only takes knobs no cable goes into: what an LFO, a sequencer or anything else moves is left to it. Cables drawn
  later keep off the stick's knobs too.
- Never a switch or a stepped knob, a level, a feedback or a mixer's fader, and never one that would silence a voice at
  either end.
- A white ring marks each knob it holds. While it turns, its own knob is drawn big over the other row.
- A knob it holds can still be turned or drawn by hand, and the stick goes on from there. A module taken out or replaced
  takes its targets with it; SHIFT + X starts with none. Snapshots and sessions keep them.

## CABLE BY CABLE

Cables and modules are worked apart: FUNC + LEFT / RIGHT never touches a module, and FUNC + UP adds one with nothing
patched into it.

SHIFT + B empties the rack down to OUTPUT, to start from scratch. The first FUNC + UP brings something that sounds by
itself, the first FUNC + RIGHT takes it to OUTPUT, and it goes on from there. Most of the modules come from a recipe kept
out of sight. With nothing to connect it says so.

**A patch is rewired as it grows** (`src/universe_weave.inc`). For every new cable the whole patch is read:

- which sources go to OUTPUT bare, as a tone that never stops;
- whether a VCA or LOW PASS GATE opens and closes, and whether a trigger gets to what opens it;
- whether a line reaches a pitch, and whether something moves what is heard;
- which modules are patched and not heard, or not patched at all;
- one space inside another, one LFO on everything, one sound sent twice.

About a hundred things that could be done are tried on a copy and weighed, and one of the better ones is taken, not always the
best. It is a cable more, or a module put into the middle of a cable that is there. Then up to two older cables go
elsewhere if the patch is the better for it: an oscillator that went straight to OUTPUT goes there through the filter. There
is always one cable more than before. The notice says how many moved, they light up with the new one, and F1 takes all of
it back in one step.

Each patch has a manner of its own, from its seed and its family: how much it minds a bare tone, how many voices it wants,
how much one sound bends another. DRONE and ABYSS let a tone stand if something moves it, IDM and MACHINE want it gated. One
cable in sixteen goes anywhere that fits. A VCA that stood open closes when something begins to open it.

A cable that would silence a voice is never chosen: a trigger that does not come, a level pulled down to nothing, a tape
slowed to a stop. Taking a cable or a module out is another matter: that can silence the patch, and F1 brings it back.

SETTINGS > CABLE BY CABLE starts with the modules of a recipe already in the rack and not a cable between them, and
SHIFT + X, while it is on, brings the next ones. The gestures work on any patch, not only in this mode.

## The master REVERB

B, then REVERB: how much, from 0%. It starts at 0% in every new session and no draw ever touches it, so SHIFT + X and MUTATE
leave it where the hand put it. At 0% it does not run and costs nothing. The VERB tab has the same value again and what it sounds
like: DECAY, PREDELAY, WIDTH, LOW and HIGH. SHIFT or FUNC with LEFT / RIGHT goes by ten.

It is the Biofield's reverb, the one every appliance has (docs/REVERB.md), over the whole mix, every speaker's, before the limiter. STOP lets it ring.
Snapshots, sessions and undo hold it. In a PARLIAMENT seat the REVERB row is the send to PARLIAMENT's own.

## OUTPUT and the speakers

OUTPUT has LEFT and RIGHT, and with more than two speakers a meter and a jack for each, numbered by channel as in SETTINGS >
SPEAKERS. They come and go with the speakers. What goes into LEFT and RIGHT is played by all of them, left on the odd, right on the even, each at
a level that wanders. What goes into a number is heard in that speaker only. Draws, MUTATE and FUNC + RIGHT send
some of the modules there. If a speaker goes, its cable stays in its jack, and is heard in LEFT or RIGHT until it is back.

## Elsewhere

- 64 SNAPSHOTS, each the whole machine with PLAY, and 64 SESSIONS.
- RECORDER takes it as a source.
- Files: `src/universe_*.cpp`, `tests/universe_tests.cpp`, `tools/universe_render.cpp` (renders, checks and draws it on a
  computer).
