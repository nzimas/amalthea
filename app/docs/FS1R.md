## FS1R

Yamaha's FS1R of 1998: formant synthesis and FM. Black panel, white lettering, green display. 690 controls, 594 recipes in twenty families, 16 voices
(8 on a GRANOLA track). A note has eight voiced operators (sine, six spectra, or a formant that stays where it is put) and eight unvoiced ones, bands of
noise. 88 algorithms, a filter with its envelope, two LFOs, pitch envelope, and ninety formant sequences: recorded speech and rhythm, as frequencies
and levels of all sixteen operators in time.

Everything it has is in the program, the sequences too (`assets/fs1r/sequences.bin`): it needs no file on the SD card.

### Its panel

- F1 / F2 go through its sections. PLAY has what is played with, wheel and touch, and the formant sequence. VOICE has algorithm, LFOs, pitch envelope and
  what FORMANT and FM move. FILTER. Then a face for each operator: V 1–8, U 1–8.
- ENTER on an operator's control goes to the same control of the next one. Lit numbers are operators that sound.
- The big displays show the sequence with its loop, the algorithm, filter curve, envelopes, and an operator alone, as the engine makes it.

### Formant sequences

- `Sequence` picks one of ninety. `V 1–8` and `U 1–8` say which operators it runs; `Track` on an operator's face, whose part it takes.
- RUNS plays it from START, round between LOOP FROM and LOOP TO, at SPEED (10 to 500 %).
- SCRATCH: nothing runs. The `Scratch` knob goes through the words by hand; so do right stick, wheel, touch, the SEQUENCER's MODULATION and LIFEBLOOD. The
  recipes named BY HAND begin so.
- Pitch OWN keeps the melody it was recorded with; KEYS plays it as an instrument.

### What is genuine

- **The processor's part:** velocity, level and key scaling, envelope times, LFOs, pitch envelope, portamento, controllers, running a sequence. FSVR rewrote it
  from the instrument's own program (v1.20); it is transcribed from there, with Yamaha's tables.
- **Voices, sequences and algorithms:** Yamaha's own data.
- **Recipes from its 256 voices and its performances:** every value the instrument's own.

### What is measured, not genuine

- **The two sound chips.** Nobody has their programs. FSVR models them from recordings of one FS1R: shape of the spectra, formant and noise bands, FM depth,
  feedback, the envelopes' curves, filter. How near that comes is FSVR's word; **nothing here was compared with a real FS1R.**

### Proof

- Against FSVR itself, all 256 voices and one part (the one with the sequence, else the first) of 262 performances, with random notes, wheel, touch and controllers: the same to rounding
  (typically −310 dB, at worst −130 dB). That is `Synth<Exact>`. In the other 122 performances that part is a converted DX voice: not compared.
- VAULT plays `Synth<Fast>`: the same code in single precision, four at a time. An operator alone differs by −74 to −113 dB, whole voices by −53 to −92 dB
  without feedback. With feedback, −42 to −64 dB: it feeds rounding back. Noise takes other random numbers.
- Eight notes take at most about 4 % of one core of the Mac (every second recipe measured), half of what FSVR takes at its heaviest. **Not measured on the Brick Pro.**

### Where it follows Yamaha's manual and Data List rather than FSVR

- Algorithms 65 and 80 as on Yamaha's sheet (a modulator reaches all its carriers). Heard in the factory voices SAWS2 and MUKKURI.
- The frequency envelope waits for the envelope's HOLD. An unvoiced operator has one only in NORMAL mode.
- LFO pitch does not reach operators of fixed frequency, formants apart.
- A longer ATTACK on PLAY slows carriers alone, not what modulates them.

These are the manual's words, checked against no recording. The engine's `sheet` switch turns them off.

### What was changed or left out

- **Effects** (insertion, variation, reverb, EQ): every appliance has its sends. Wheel and touch cannot move them.
- **Four parts at once:** a recipe is one part. Layered performances are not here as layers.
- Sequence speed from MIDI clock (100 % instead), breath and foot controllers, Expression's low limit, its microtuning.
- One control of the instrument reaches one step further than here in a few voices (level bias of an operator, output level of a converted DX voice): set to the
  highest value on its own display.

### What is ours

- **Pairings.** Its performances use 24 sequences. The other 66 run through one of its fourteen voices made for sequences; which with which was chosen here, by
  what is loud enough, and so were loops and pitch mode. BY HAND recipes too.
- **DX recipes:** voices of its DX7 bank, changed to its own format by its own program's rules (FSVR's transcription). Only those that are synthesizer
  sounds. Families, phrases and VOLUME for all recipes.
- Wheel and touch where its performances give none: FM or FORMANT if the voice has them, else vibrato.
- Panel, draws, modulation rules, a bend and slide for each note, which note is dropped when all voices are taken, the short fade at the end of a note, 44.1 kHz.

### Left out of the recipes

Voices that copy pianos, electric pianos, organs, guitars, wind and other acoustic instruments, most drums. FORMSWEEP2, TEKBASS, SYNTH BELL and GLASTINE:
too faint as one part.

### Used from others

FSVR (GPL-3, github.com/Bronislavus/FSVR, commit 29432ede): the engine is transcribed from it, so `src/vault_fs1r_core.hpp` is GPL-3 as well. Its presets are Yamaha's data,
which FSVR says it cannot license. fs1r_firmware_RE was read about, nothing taken. Yamaha's owner's manual and Data List (1998): facts.

### Files

`src/vault_fs1r.*` table and recipes, `_core.hpp` engine, `_tables.inc` Yamaha's tables, `_moves.inc` modulation, `_dsp.cpp` voices, `_ui.cpp` panel,
`tests/vault_fs1r_tests.cpp`, `docs/reference/VAULT-FS1R.oxiindef` for an OXI One.
