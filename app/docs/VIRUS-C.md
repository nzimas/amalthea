## VIRUS C

Access's Virus C of 2002 (not the TI). Black panel, white lettering, red display. 164 controls, 606 recipes in nine families, 32 voices (8 on a
GRANOLA track).

**It needs its ROM, which is not in Amalthea.** Access's own update for the Virus C holds it: OS 6.5, build x352, free on Access's site (virus.info, Downloads,
Operating Systems; it asks for a login). Unpack it and copy `first_c_650x352.mid` from its OS folder to `AMALTHEA/VIRUS/` on the SD card. Nothing is to be
converted: `src/vault_rom.cpp` reads the update as the instrument would and adds what its program works out after the switch. Other versions are not
taken, as the program translated here is this one. Without it Virus C is silent and its panel says so.

### Its panel

Seven rows. OSC, LFO / matrix and PATCH / effects each show one unit at a time; lamps say which. ENTER on a knob goes to the next unit there; on a
switch it steps the switch. F2 goes through all units. The display draws what is being turned: wave, filters, envelope, LFO. A control that does
nothing at the moment is dim. White frames are what the right stick moves.

### What is genuine

- **The synthesis program.** OS 6.5 (x352) from Access, its DSP56362 code translated instruction by instruction (`src/vault_virus_core*`, never edited by
  hand). Oscillators, filters, saturation, envelopes, LFOs, matrix, unison, chorus, phaser, distortion, EQ: all as it computes them, 128 frames at a
  time at 46875 Hz.
- **Proof.** These very files against the original program in an emulator of its processor: 768 factory sounds and 768 with random values, 20,096 frames
  each, with notes, wheels, pressure and controls moving. Audio and all memory identical in 1536 of 1536.
- **Recipes.** Factory sounds of ROM banks C to H, 606 of 768. Each was played by the original program beside the factory sound with delay, reverb and
  arpeggiator off: 605 the same to the sample. SILKARP differs by a thousandth.

### What was changed or left out

- **Delay, reverb and arpeggiator** are off and have no controls, in the matrix neither: every appliance has sends, and VAULT its
  sequencer. Vocoder, inputs, second outputs and multi mode are not there. KEY MODE has no HOLD.
- 162 factory sounds are not recipes: those that copy acoustic instruments, voices or drum kits, 18 with values outside the controls' ranges, 7 too faint.
- Release stops at 112 and sustain slope at 120 in recipes, as longer ones never end. The knobs go further, and then a note may ring for good.
- The loaded wheel position of a factory sound is not kept: wheel starts at 0.

### What is ours

Panel layout, family and phrase choice, draws, modulation rules, VOLUME for each recipe, a bend for each note, the cap on voices, resampling to
44.1 kHz, and note handling: a note begun twice is ended twice (or MONO modes would hold it), and KEY MODE changes with all notes let go.

### What is inferred

- 46875 Hz: from the clock and other projects' figures, never measured on an instrument.
- The panel's processor is not run. What it sends (sounds, controls, MIDI) is sent as other projects found it, and as the DSP program accepts it.
- The original gives fewer voices when its processor is loaded. Here it is told there is no load.
- Its converters and output stage are not modelled. **It was never compared with a real Virus C.**

### Used from others

- dsp56300 / Gearmulator (GPL-3): emulator used as the reference while translating, its description of ROM layout and messages, names of controls and lists.
- lemus (AGPL-3), dsp563c-tools (no licence, read only), MAME (BSD-3): facts read, no code taken.
- No code of theirs is in the app. The lists of names are written after Gearmulator's and the manual.

### Files

`src/vault_virus.*` table and recipes, `_moves.inc` modulation, `_dsp.cpp` engine, `_ui.cpp` panel, `tests/vault_virus_tests.cpp`. `src/vault_rom.*`
reads the update, `vault_rom_virus.inc` is what the program adds to it.
