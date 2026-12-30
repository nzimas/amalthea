## FIZMO

Ensoniq's Fizmo, 1998: transwaves, up to four sounds of two oscillators each, 41 insert effects, a reverb. Black panel, white lettering, red knobs F, I, Z, M and O.
934 controls, 228 recipes in eight families, 48 voices.

**It needs two files, which are not in Amalthea.** They go to `AMALTHEA/FIZMO/` on the SD card:

- **The system, OS 1.10,** as Ensoniq published it: `Ensoniq FIZMO OS v1.10.mid`, 877198 bytes.
- **Its waves, 4194304 bytes.** See below: no copy of the original is known to be public.

They are known by what is in them, so their names don't matter. Without them Fizmo is silent and its panel says so; everything else works.

### The waves

Fizmo reads its sounds from a 4 MB ROM that no update ever held, and nobody has published a dump. Directory of that ROM is in the system: 171 zones, with address,
loop, frame length and pitch. Three files can fill it:

| File | What it holds | How near |
| --- | --- | --- |
| A dump of a real one | The waves themselves | Exact. Accepted in either byte order. Never tried, as none was found |
| Rebuilt from recordings | Worked out from recordings of all 58 waves of a real Fizmo at middle C, refitted to its zones | 98% or better for every wave, 99.9% on average, by its makers' own measure |
| Generated | New audio in the same places, fitted to the originals' colour, motion and rhythm | 53 of 58 waves at 98% or better; three rhythm waves and the noise in the drums further off |

When several are there, a dump comes first, then the rebuilt one. In the rebuilt one, what lies above 19 kHz and the upper zones of VOWELS are generated.
The rebuilt file holds sounds of the instrument: it is for its owner's card only.

### What it is made of

**Above, Ensoniq's own system runs as it is,** on an interpreter of its processor (MC68340). Envelopes, LFOs, modulation, voices, transwave steps and the
loading of effects are decided there, not imitated. **Below, its two chips are made again:** the OTTO48, which reads and filters the waves, and the ESP2,
which mixes them and runs the effects. All 41 effects and all of their variations are translated from the system's own programs into C++
(`src/vault_fizmo_effects.cpp`). It runs at 44.1 kHz, as the instrument does, so nothing is resampled.

Controls go where the instrument keeps them: each of eight oscillators has 115, by the instrument's own numbers and in its own steps. F, I, Z, M and O are the
panel's knobs. EFFECT, SETTING and REVERB are asked for as MIDI would ask for them, and take the system a third of a second, as there.

After Gizmo by Zerosize Audio, whose board, chips and measurements this is ported from (MIT, below).

### What is genuine

- The system, whole and unchanged, and with it every envelope, LFO, modulation, voice and preset table.
- The effects' programs.
- The transwave directory. The waves only with a dump.

### What is measured

- **Against Gizmo:** 64 factory presets, played with notes, wheel and bend, with each of two wave files: 128 of 128 the same, sample by sample.
- **Effects:** translated against interpreted, every effect and variation: no sample differs.
- **Our table against the factory presets:** all 64 rebuilt from nothing but the numbers of the controls, three notes each, in 40 bands. Median difference 0.36 dB,
  45 within 0.5 dB, 56 within 1 dB, 2.6 dB at most. Presets have dice in them: the same preset played twice differs from itself by 1.0 dB (median). None of the 64 is
  further from the genuine preset than that preset is from itself, by more than 0.3 dB.
- **Against recordings of a real Fizmo:** single notes of six patches from a free sample set, matched to factory presets by sound. Difference in bands, with the rebuilt waves:

| Recording | Preset | Rebuilt waves | Generated waves |
| --- | --- | --- | --- |
| Falling Gong | 34 | 1.3 dB | 2.0 dB |
| Solid Motion | 46 | 1.4 dB | 2.0 dB |
| Rotorscope, fast | 57 | 2.9 dB | 3.1 dB |
| Iceland | 60 | 3.4 dB | 3.4 dB |
| Rotorscope, slow | 57 | 4.0 dB | 4.1 dB |
| Future Pipes | 56 | 4.5 dB | 4.7 dB |

  The next nearest preset is 9 to 11 dB away. Knob positions of those recordings are not known.
- Level of the mix busses, by Gizmo's authors, from noise under recorded notes.

### What is inferred

- **The resonant filters.** OTTO48 has no public specification. Low-pass, band-pass and bypass are named by the system; two resonant pairs in series agree best with
  recordings. This is the largest open question about its tone.
- Processor clock, 16 MHz, from how the system sets its timer; three clocks for each access to memory. How two oscillators beat against each other depends on it.
- The rest of OTTO48, from what the system writes to it; what it shares with its predecessor OTTO (ES5506) follows that chip's specification.

### What is guessed

- That the converter needs no imitation. Its ripple is 0.06 dB, its noise 100 dB down. None is added.

### What is missing

- **The original wave ROM.**
- The first 16 KB of the flash, which start the machine. A few lines of our own stand in.
- Service manual and schematics: not found.
- Its arpeggiator: Amalthea has sequencers. Its rhythms inside waves are there.
- VOCODER has no input, so it does little. No expansion board.

### Its effects belong to it

Other machines of VAULT leave delay and reverb to the appliances. Fizmo keeps its own: without its insert effect a preset's colour changes by 3.1 dB (median), its stereo
width falls from .51 to .31 and what rings after a note from -31 to -52 dB. EFFECT MIX and REVERB MIX at 0 leave it dry.

### What is ours

- LEVEL, which makes recipes as loud as each other.
- When more than its voices are asked for, the softest go first, those of keys let go before those held, and fade.
- A voice that the system forgets, when a control is turned under a held note, is let go once all stages of its envelope would be over.
- Bend and tuning are exact for each note.

### Its panel

F, I, Z, M and O, EFFECT and REVERB above; below, one oscillator at a time in eight sections: WAVE, PITCH + PAN, FILTER, three ENVELOPES, LFO, KEYS. ENTER on an oscillator's control goes to
the same one of the next oscillator. A transwave is drawn where POSITION stands.

### Its MODULATION

Begins at OFF. It never moves pitch, attack, level, key ranges or choice of effect. Draws keep pitch too, but for a hair of FINE. No recipe glides.

### Where it plays

- **VAULT:** its eleventh machine.
- **GRANOLA:** ENGINE of SYNTH.
- **TRACKER:** instrument 16, below.
- **SEANCE:** now and then in place of another synth, never its rhythms. Earlier seeds keep their pieces otherwise.
- **PARLIAMENT, ORCHESTRA:** through these.
- **ARSONIST:** not there. It has its own synths, and takes no machine of VAULT.

### In TRACKER

Instrument 16, FIZMO. X held on INST draws another of its sounds. Each track that plays it has a whole machine, so **two tracks at once**; a third is silent, and TRACKER says so. A new sound is made
beside the music and taken up when ready; until then the old one plays. Chords, slides of level and sends work; variations per row do not. Random draws of instruments stay with the first
fifteen, as Fizmo needs files. Sessions are AMAL38, or AMAL39 with JD-990, which shares the two tracks; older ones load as they were, and older versions of Amalthea don't read new ones.

### Cost

On a Mac core: 2 to 4% with all 48 voices and effects, 1.6% at rest. On the Brick it is not measured yet; by the ratio of other machines, a third to half of a core at its fullest.
GRANOLA and TRACKER refuse new notes when live machines together take 45% of the time.

### Tests

`vault_fizmo_tests`. With `FIZMO_ROM` set to a folder with both files all of it runs; without, what needs no sound.

### Licence of Gizmo

`src/vault_fizmo_core.*`, `src/vault_fizmo_cpu.inc`, `src/vault_fizmo_esp.*` and the translator behind `src/vault_fizmo_effects.cpp` are ported from https://github.com/zerosize-audio/gizmo, commit 80c2bea.

MIT License

Copyright (c) 2026 Zerosize Audio

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
