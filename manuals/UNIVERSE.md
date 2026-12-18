# UNIVERSE

UNIVERSE is a modular synthesizer that is put together on the spot and plays itself. You don't start from an empty rack and
patch it: a draw chooses the modules, sets the knobs and connects the cables, and what comes out is a system that sounds and
goes on changing. You then work on it by hand, by more draws, or not at all.

VCV Rack is the model, and the modules cover what its library offers: oscillators, physical models, samplers, filters,
folders, delays, reverbs, envelopes, chaos, clocks and sequencers, eighty-seven kinds in all. The engine is Amalthea's own.

<img src="assets/screens/universe-rack.png" width="1024" height="768" alt="UNIVERSE: two rows of modules with knobs, jacks and coloured cables, the recipe's name above" loading="lazy">

## The first patch

1. Open UNIVERSE, on the home screen's second page, and press **Play**. There is already a patch in the rack.
2. Hold **SHIFT + X** for a whole new system. The old one crossfades into it.
3. Hold **FUNC + X** to have the same recipe drawn again, or **FUNC + A** for a small variation of what you hear.
4. **F1** takes back the last thing done, up to thirty steps.

**Play** again stops it, and the tails ring out.

## Recipes

Every patch starts from a recipe, which says which kinds of module go into which and leaves the rest to chance. It is then
grown with more modules, half the time crossed with part of a second recipe, and given a few cables of its own. Two draws of
the same recipe are therefore two different systems.

There are 578 recipes in twelve families: COSMOS, ABYSS, IDM, LABORATORY, ACOUSMATIC, MACHINE, CONCRETE, DRONE, ELEKTRONIK,
ORGANISM, RITUAL and FIELD. Most are our own. Some follow techniques described in writings about the GRM, 80 take only the shape of
patches shared on Patchstorage, and 40 start from what their authors say the patches do.

A patch stops growing when it reaches what the Brick can play: half a processor core on its own, about a quarter of one in a
PARLIAMENT seat.

## The rack

The modules sit in two rows, mostly what is heard above and what moves it below. The rack is wider than the screen and
scrolls with the module chosen. The top line shows the recipe, the knob and its value.

A cable that ends at a knob moves that knob, and a dot on the knob's rim shows where it is being moved to.

| To | Do this |
| --- | --- |
| Choose a module | SHIFT + cross |
| Move along the rack | L2 / R2 |
| Choose a knob | Up / down |
| Turn it (faster when held) | Left / right |
| Put another module of the same role in its place | Enter |
| Show all the cables, this module's, or none | A |
| SETTINGS | B |
| Undo, redo | F1, F2 |
| SNAPSHOTS, SESSIONS, SETTINGS | Bank, SHIFT + Bank, FUNC + Bank |

## The draws

| Hold | It draws |
| --- | --- |
| X | The knobs of the module chosen |
| SHIFT + X | A whole new system, from any recipe |
| FUNC + X (MUTATE) | The recipe again, with other modules and cables. On a rack you built or changed by hand, it keeps your modules, moves the knobs and, about every other time, some of the cables |
| FUNC + A (VARIATION) | One to three knobs on up to half of the modules, by a little. The modules, cables, switches and sounds stay |

## Cables and modules by hand

Where a cable goes is always drawn, and you decide when. Cables and modules are kept apart:

| Press | It does |
| --- | --- |
| FUNC + Right | Adds a cable |
| FUNC + Left | Takes one out, at random |
| FUNC + Up | Adds a module, with nothing patched into it |
| FUNC + Down | Takes out the module chosen, with its cables. Enter confirms |
| SHIFT + B | Empties the rack down to OUTPUT |

A new cable never silences what you hear. Before it goes in, UNIVERSE works out which voices would go on sounding and takes
another one if a voice would be lost. Taking a cable or a module out can silence the patch, however, and F1 brings it back.

**CABLE BY CABLE**, in SETTINGS, starts with the modules of a recipe in the rack and not one cable between them. You then
build the patch with FUNC + Right. While it is on, SHIFT + X brings the next set of modules.

## Modules worth knowing

Most modules do what their name says. These twelve were made for UNIVERSE and need a word:

| Module | What it does |
| --- | --- |
| WAVESETS | Cuts the sound where it crosses zero and works on its cycles: drops, repeats, averages, redraws or reverses them |
| DUFFING | A forced spring with two places to rest, scraping a metal body that answers back. It holds a tone, then loses it |
| FRICTION | A hand dragging an object that sticks and slips: a door, a glass, a bowl, a sheet, a rope, a floor |
| BREAKPOINTS | A wave made of 3 to 48 points, and each point takes a random step every time round |
| THROAT | Vocal folds and a tube with a tongue, a nose and lips. Its IN puts another sound in place of the folds |
| SEPARATOR | Splits a sound into what holds, what strikes and what is left, each with its own output |
| TRANSMISSION | Sends the sound on a carrier to a receiver that has trouble following it |
| SPIRAL | A piece of the sound goes round, each turn shorter or longer than the last, until the turns become a tone |
| MEMORY | Keeps the last minute and goes back to it: on an attack, when something resembles it, or when all falls quiet |
| CHAMBER | A room with slanted walls and the sound moving in it. STRETCH takes the room out to echoes of seconds |
| FIELD | A grid of 16 by 16 that lives by a law (air, rain, sand, spins, life or spirals), read in five places |
| FORM | A piece of 1 to 20 minutes with a beginning, a climax and an end, for the rest of the patch to follow |

<img src="assets/screens/universe-form.png" width="1024" height="768" alt="A patch with FORM: its LEVEL, DENSITY, TENSION and PART outputs go to knobs of the other modules" loading="lazy">

PLATE, a reverb, has a BEND knob that takes it from a smooth plate to bent metal.

**TAPE** and **GRAIN CLOUD** play recordings from the card, HARVESTER's and those in the sample folders. When there are none they
make their own material.

## Settings

| Setting | What it is |
| --- | --- |
| CABLE BY CABLE | Start from modules with no cables (above) |
| LEVEL | The patch's level |
| EVOLVE | How much the patch changes by itself: knobs drift, and sections come and go |
| CROSSFADE | How long a new patch takes to replace the old one |
| ROOT, SCALE | The key the pitches follow |

The second tab is [SPEAKERS](manual.html#speakers).

<img src="assets/screens/universe-settings.png" width="1024" height="768" alt="SETTINGS: CABLE BY CABLE, LEVEL, EVOLVE, CROSSFADE, ROOT and SCALE" loading="lazy">

## OUTPUT and the speakers

OUTPUT has a LEFT and a RIGHT jack. With more than two speakers it also has a meter and a jack for each, numbered as in
SETTINGS > SPEAKERS, and they come and go with the speakers.

- What goes into LEFT and RIGHT is played by every speaker, left on the odd ones and right on the even ones, each at a level that
  wanders.
- What goes into a number is heard in that speaker only. The draws use these jacks too.
- If a speaker goes, its cable stays, and is heard in LEFT or RIGHT until the speaker is back.

## Snapshots and sessions

There are 64 **snapshots** and 64 **sessions**: hold Bank stores, tap recalls. Both hold the whole machine: the modules, the cables, the
settings and whether it was playing. The [RECORDER](recorder.html) takes UNIVERSE as a source.

F1 and F2 are undo and redo, thirty steps back, and are dimly lit to say so. In SETTINGS they change the tab.

## UNIVERSE in PARLIAMENT

PARLIAMENT seats two. There F1 and F2 change seat, as in every other, so undo is SHIFT, then FUNC, held with F1 or F2.

## On the Brick Pro

The right stick turns 5 to 20 knobs at once. Click it to draw which ones, then turn it in a circle like a knob: each has its
own distance and direction, so some go up while others go down. Back in the middle they are where they were.

- A white ring marks each knob it holds. It takes only knobs that no cable moves, and never one that would silence a voice.
- **SHIFT + click** lets them go where they are.
- Snapshots and sessions keep them.

<img src="assets/screens/universe-stick.png" width="1024" height="768" alt="The right stick turned: its knob drawn big over the lower row, white rings round the knobs it holds" loading="lazy">

The left stick is the [DJ filter](manual.html#the-dj-filter).
