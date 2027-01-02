# ACXEL

VAULT's thirteenth machine: Technos Acxel, made in Quebec in 1987, an additive synthesizer that takes a sample apart and plays what it found. 285 recipes in sixteen families.
It needs no file on the SD card. Samples of the player's are optional.

Also an ENGINE of GRANOLA's SYNTH and TRACKER's instrument 19.

## Three kinds of statement

No machine, manual, firmware or schematic was at hand: only reports of people who played one, its inventor's pages, articles of 1988, photographs, and nine recordings. So each part below is one of three.

**Known** (written down by somebody who saw it, or measured on recordings)

- 256 cells to a card, 32 to a voice as a rule. A sampled sound takes more, and leaves fewer voices. A cell has a wave, one of 32 presets or drawn, a level, a pitch envelope, a volume envelope.
- Spectra: AMP, INT, BEAT, PHASE. FAS plays them still. DAS-I steps from harmonic to harmonic. DAS-P bends around them.
- Voice envelopes VOL, FL, FM, COLOR, each with a sustain point, a loop, and a soft and a hard shape. Velocity goes between the two, or switches: reports disagree, so SOFT-HARD has BLEND and SWITCH.
- Two LFOs with a drawn wave and an envelope. FM with INDEX, RATIO, DUR, DEL. A low-pass filter.
- Grapher: 64 by 32 red lights, keys above and below it, a display of two lines.
- Cells asked to go above 13,726 Hz stay there and pile up. Cells change together every 33 ms or so.
- A sound keeps its length whatever key plays it.

**Inferred** (chosen where nothing says)

- 128 moments to a sound, over 4.2 seconds at most. (About four seconds is reported; 128 fits how often the recordings change.)
- What the 32 preset waves look like. Only their number is known.
- All ranges and curves: times, depths, FM's index, the filter's slope and resonance, what COLOR does exactly.
- CONVERTER at 1987: noise and grain of its converter, set by what recordings have above 15 kHz. CLEAN leaves it out.
- How cells are found in a sample. Ours looks through two windows, one for low partials and one for high, and follows each partial through time.

**Ours** (not in the original; at their starting places they do nothing)

- SOUND B and MORPH: SWAP (cells change over one by one), SWEEP, DRIFT, GRAFT (pitches of one, levels of the other).
- BREED: cells take on what their neighbours do.
- DIRECTION: FORWARD, BACKWARD, PENDULUM, SCRAMBLE, STILL. PLACE is where it starts, or where it stands.
- TUNING: HARMONIC pulls cells onto harmonics, KEY onto notes of the session's key. PULL is how far.
- STRETCH, TILT, STAGGER, WIDTH. CEILING can also silence what is too high, or fold it back.
- Forty sounds of its own, worked out by rules, no recordings.
- LFOs, TOUCH and WHEEL go to more places than the original's.

## The Grapher

The lights are the page. F1 and F2 go through its seventeen displays: SOUND, CELLS, AMP, INT, BEAT, PHASE, WAVE, DRAWN WAVE, CELL VOLUME, CELL PITCH, VOL, FILTER, FM, COLOR, LFO 1, LFO 2, PLAY.

| | |
| --- | --- |
| LEFT / RIGHT | next column of lights, or next key |
| UP / DOWN | light up or down, or the key's value |
| FUNC + UP / DOWN | from the keys above into the lights, to the keys below, and back |
| ENTER in the lights | next curve of this display: soft, hard, next group of cells |
| SHIFT + LEFT / RIGHT in the lights | curve before, curve after |
| ENTER on SOUND A or B | samples on the SD card |

An envelope shows the shape in hand bright, its other one dim behind, and a column where the newest note is.

## A sample of your own

ENTER on SOUND A or SOUND B lists the card's folders and samples, the same as ATTIC's LOAD. ENTER takes one apart while the music goes on. It becomes MINE on that key, and undo takes it back.

- Files up to 96 MB. The first 4.2 seconds after silence are used.
- The result is kept in the patch, in snapshots, and in the session. The sample is not needed again.
- One sound is 48 KB in memory at most, shared by every snapshot that has it, and is written once to the session file.
- With no sample chosen, MINE reads NONE YET and plays the drawn cells.
- Recipes never ask for a sample. Choosing another recipe leaves yours where it is.

One melody note, one voice or one struck thing gives most. A mix of many notes becomes something else.

AMP weighs a sound's cells too. A sample just taken sets it flat, so it is heard as it was; draw on AMP afterwards to weigh it.

## Held against the machine

Nine recordings are known both dry and as an Acxel gave them back. Ours took each dry one apart and played it: loudness in forty bands over time follows the dry sample with a correlation of 0.84 to 0.99.
Against the real machine's versions it does about as well as the dry samples themselves do (within 0.05 on all nine: 0.87 on one, 0.4 on two, next to nothing on the others), because those were played or changed in ways nobody wrote down.
So the numbers show that ours keeps what a sample has. They do not show that it sounds like an Acxel. The recordings are not in this repository.

## In GRANOLA

ENGINE of the SYNTH, for GRAINS, BALLSY, FUGITIVE and BRICKLAYER. TUNING at KEY follows the session's ROOT and SCALE. GRANOLA draws recipes and does not load samples for it.

## In TRACKER

Instrument 19, a whole machine a track. FIZMO, JD-990, ACXEL, GENDYN and STEAMPIPE share two tracks between them. No draw brings it in. Sessions are AMAL41, AMAL42 with GENDYN, or AMAL43 with STEAMPIPE; older ones load, and earlier builds do not open new ones.

## Cost

Eight notes at once take 1.3% of a Mac core at most, over all 285 recipes. Not measured on the Brick.

## Files

`src/vault_acxel.hpp` laws and places, `vault_acxel.cpp` table and draws, `vault_acxel_recipes.inc`, `vault_acxel_sound.cpp` waves, its own sounds, samples taken apart, `vault_acxel_dsp.cpp` engine, `vault_acxel_ui.cpp` Grapher, `vault_takes.cpp` samples read on a thread of their own.
`more9` before any of `vault_render`'s commands means it. Levels are in `vault_acxel_loudness.inc`, written by `tools/vault_loudness.py`.
