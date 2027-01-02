# GENDYN

VAULT's fourteenth machine, after Iannis Xenakis's dynamic stochastic synthesis (GENDYN, 1991; the piece made with it is GENDY3). It needs no file on the card.

A wave is a few points joined by lines. Each time it goes round, every point's height and length take a random step. Barriers throw back a step that would go too far. Narrow barriers and
small steps give a tone that breathes; wide barriers and large steps give noise.

## What is Xenakis's, what is Luque's, what is ours

**Xenakis's**, from published descriptions:

- points with a height and a length, joined by lines, renewed every period; the last point of one period leads to the first of the next;
- random walks between elastic barriers, with a choice of distribution;
- second order: a walk decides the step of another walk. ORDER at SECOND, which is where strands start;
- both barriers of length equal: the pitch is fixed;
- several voices at once, each cut into time fields whose lengths follow an exponential distribution, sounding or silent by a trial of chance;
- another random seed for the other ear.

**Sergio Luque's** ("Stochastic Synthesis: Origins and Extensions", 2006): one wave after another, chosen in series, by chance, by a walk or by a Markov chain. STRANDS. He also tried curved lines
between points; JOIN's shapes are ours.

**Ours:**

- **Pitch holds.** Lengths are shares of the note's period, so they walk while the period stays exact. In 1991, pitch and timbre moved together, and slid. Nothing here glides, and there is no
  portamento. TEAR lets periods differ from each other; its slow part is taken away, so a note tears and does not slide.
- A note is up to four STRANDS. An interval that is not an octave lands on a note of the session's key. LEAP moves a time field by steps of the scale.
- Each point has its own barriers, around the place it began: SHAPE keeps something of itself.
- JOIN, SYMMETRY, EVERY, HEAT, RING, FOLD, filter, envelope, two MOTIONs.
- Corners are rounded between samples, so high notes stay clean. CLOCK puts points on whole samples again, or on every 2, 4, 8 or 16.
- Every recipe. None is copied from anyone's program or piece.

No code was translated. Descriptions read: Luque's paper, and SuperCollider's and Xenos's public pages and sources, for the distributions. Not read: Xenakis's own chapters in *Formalized Music*, Hoffmann, Serra.
What depends on those is not claimed here.

## Page

**A, B, C, D:** a strand each. Its wave fills the page as it stands, each point between its two barriers. SHIFT + LEFT / RIGHT, or F1 / F2, go to the next page.

| Control | What it does |
|---|---|
| LEVEL, PITCH, FINE, PAN | the strand among the others. With STRANDS other than TOGETHER, PITCH says how many times the wave goes round before the next one |
| POINTS | 2 to 24 |
| SHAPE | what the points begin as: eight with a name, 24 by chance |
| LAW, STEP, WALLS (upper row) | heights: the distribution, how large a step is, how far apart the barriers are |
| JOIN | LINE, HOLD, ARC, SPIKE |
| SYMMETRY | WHOLE; HOLLOW, the second half upside down; MIRROR, the second half backwards |
| ORDER | FIRST or SECOND |
| LAW, STEP, SPREAD (lower row) | the same for lengths. SPREAD: how much longer one point may be than another |
| TEAR | how far a period may differ from the note's |
| EVERY | the walks go on every 1, 2, 4 ... 64 periods |
| CLOCK | points fall anywhere, or on every 1, 2, 4, 8, 16 samples |

**FIELDS:** each strand's time fields: LENGTH on average, SILENCE, LEAP. KEEP TO holds them to 1/32, 1/16 or 1/8 of the tempo.

**VOICE:** STRANDS (TOGETHER, SERIES, CHANCE, WALK, MARKOV), RING (A times B, C times D), FOLD, OTHER EAR, HEAT (a note's steps begin larger or smaller) and COOLING, NEW NOTE (ANEW, SAME walk, or it GOES ON
from the last one), TUNE.

**BODY:** envelope, velocity, filter. **MOTION:** two slow shapes, touch and wheel, each TO one of STEPS, WALLS, SPREAD, TEAR, VOLUME, FILTER, FOLD, RING.

ENTER on a knob of a strand goes to the same knob of the next. A control that would not be heard as things stand is dimmed.

## Recipes

224, in fourteen families of sixteen: BASS, DRONES, PADS, LEADS, PLUCKS, BELLS, PLATES, KEYS, VOICES, TORN, SWARMS, OSTINATI, CHAINS, PERCUSSION. A new tone (SHIFT + X) crosses strands of several recipes, or begins
one from 24 kinds of walk the recipes are written with. Intervals come from recipes only.

## In GRANOLA

ENGINE of the SYNTH. Intervals of strands and LEAP follow the session's ROOT and SCALE.

## In ATTIC

A module, GENDYN: up to eight whole ones at once, a patch each (docs/ATTIC.md).

## In TRACKER

Instrument 20, a whole machine a track. FIZMO, JD-990, ACXEL, GENDYN and STEAMPIPE share two tracks between them. No draw brings it in. Sessions are AMAL42, or AMAL43 with STEAMPIPE; older ones load, and earlier builds do not open new ones.

## Loudness, pitch, cost

VOLUME for every recipe is set by `tools/vault_loudness.py`, so that recipes come out about equally loud. Short percussion stays below, held back by its peaks.

Every strand of every recipe is measured by itself (`vault_gendyn_tests held`), with TEAR put aside: each on its note, and still there seconds later. About one strand in eight is a noise and has no pitch to read. All of those have TEAR.

Eight notes take about as much as ACXEL's: 0.9% of one Mac core for a middling recipe, 1.6% for the heaviest, under 4% with everything turned up. Never measured on the Brick. What bounds it: eight notes, four strands,
24 points, and never more than one point for every five samples of a period.

## Files

`src/vault_gendyn.hpp` laws and places, `vault_gendyn.cpp` table, draws and how recipes are written, `vault_gendyn_recipes.inc`, `vault_gendyn_loudness.inc`, `vault_gendyn_dsp.cpp` engine, `vault_gendyn_ui.cpp` page.
`more10` before any of `vault_render`'s commands means it. Tests: `tests/vault_gendyn_tests.cpp`.
