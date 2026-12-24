## WAVESTATION

Korg's Wavestation A/D, 1991, the most capable of the family: vector synthesis and wave sequencing. Black panel, white lettering, blue-green
display. 240 controls, 189 recipes in twelve families, 32 voices.

**It needs its ROMs, which are not in Amalthea.** Six images go to `AMALTHEA/WAVESTATION/` on the SD card: two of the A/D's program 1.25 (131072 bytes each) and
WS3P7, WS3P8, WS3P9 and WS4P0 with the waves (524288 bytes each). They are known by what is in them, so their names don't matter; other versions are not
taken. Without them Wavestation is silent and its panel says so.

### What it is made of

A sound is one, two or four waves: A, A and C, or A, B, C and D. Each has a filter that falls 24 dB an octave with no resonance, an exciter,
an envelope for whatever is wanted, an amplifier envelope, two LFOs, a ramp of pitch, and a bus.

- **Vector.** Four waves stand at the points of a diamond, A left, B above, C right, D below. MIX ENVELOPE walks between them through four points,
  with a loop. VECTOR STICK moves a note from there while it sounds.
- **Wave sequence.** Instead of one wave, up to sixteen in turn, each with its pitch, level, length and crossfade into the next. A crossfade
  takes two voices. WAVES, TUNING, RHYTHM and DICE choose the steps by rule.
- **Effects.** Two at once out of 44, in series or in parallel, five dials each. Buses C and D go to the second alone when in parallel.

The engine has the instrument's two layers. **Above, Korg's own program for the A/D runs as it is,** on an interpreter of its processor (HD641016):
envelopes, LFOs, vector, sequences, modulation and effect numbers are decided there, not imitated. **Below, its three chips are made again:** TG88,
which reads the waves; DF88, filters and levels; MDE, effects, 128 steps a sample (`src/vault_wavestation_core.*`). They run at 31.25 kHz as in the
instrument, so nothing sounds above 15.6 kHz, there or here. The result is brought to 44.1 kHz.

### Its panel

Five faces: A, B, C, D and PATCH. ENTER on a knob goes to the same control of the next wave; on a switch it steps the switch. Pictures of waves,
envelopes, sequence and vector follow the controls. A control that does nothing at the moment is dim. White frames are what the right stick moves.

### What is documented

- **Korg's A/D manuals:** controls, their ranges, structure of a sound, buses, 24 dB filter, effects and their parameters.
- **Korg's developer documents:** where each number of a patch, performance and wave sequence stands, and how effect parameters are packed.
- **Service manuals** of A/D and EX: which chip does what, 31.25 kHz, 32 MHz.
- **Hitachi's manual** of the processor.
- **The program itself,** version 1.25: all it does is its own. It wakes, takes Korg's factory data and plays it here.

### What is measured

From the program's own writing to the chips, and from the waves: pitch (a looped wave is in tune to a hundredth of a semitone), length of
steps, slopes of envelopes, equal-power panning, the vector's law, and the effects: their programs,
as Korg's own program loads them, were read step by step and run as they are.

### What is inferred

- **The filter's scale.** Factory sounds mostly have TRACKING at 99; taken as the filter following the keyboard exactly, that makes 4752 of the program's
  steps an octave, and CUTOFF 0 some 130 Hz. Its slope is documented, its exact curve near the cutoff is not. This is what most decides how dark or
  bright a sound is, and only a recording could settle it.
- How the chip gets from one level to the next: evenly, within 28 ms.
- The exciter: a shelf over the top. Its amount is the program's, its shape is ours.
- How the chip reads between two points of a wave.

### What is guessed

- Converters without faults, output filters flat, no noise. Chips here do not round as theirs do.
- **It was never compared with a real Wavestation, nor with a recording of one known patch.**

### What is missing

- **Waves 32 to 396, from the first Wavestation,** except where the A/D has them again: the ROMs that hold them were not found. The 119 here are what
  came with EX and A/D: 89 recorded sounds and 30 single waves, VS 126 to VS 155. Factory sounds that use the missing ones could not sound as they should.
- **Distortion, overdrive (with filter, and with delay), compressor and vocoder effects.** Their programs in the MDE do something not worked out yet.
- Analogue inputs, performances of several patches, wave sequences longer than sixteen steps, scales, MIDI clock for the sequences.

### What is ours

- The recipes, all of them. None comes from Korg's banks, or anybody's.
- WAVES, TUNING, RHYTHM and DICE: on the instrument each step is typed in.
- SEMITONE, CUTOFF, LEVEL, TUNE and bend are heard by notes that sound already; there, most wait for the next note.
- A point of the mix envelope outside the diamond is brought to its edge, as no stick gets past it.

### Its MODULATION

As on Synclavier: TARGETS begin at OFF. By hand, as many as wanted. A recipe's effects are part of it, as on the instrument.

### Cost

Eight held notes take about 1.9% of a Mac core. Biofield takes 2.2%, CS-80 0.4%. On the Brick it is not measured yet. The program takes 3 ms
to start a note of four waves, as in the instrument: six keys at once begin within 15 ms.

### Chart

| Section | Control | CC | NRPN | Places |
| --- | --- | --- | --- | --- |
| WAVE A OSCILLATOR | WAVE A WAVE | 5 | 16, 0 | 119 |
| WAVE A OSCILLATOR | WAVE A SEMITONE | 8 | 16, 1 |  |
| WAVE A OSCILLATOR | WAVE A FINE TUNING | 9 | 16, 2 |  |
| WAVE A OSCILLATOR | WAVE A LEVEL | 10 | 16, 3 |  |
| WAVE A OSCILLATOR | WAVE A BUS | learn | 16, 4 | 7 |
| WAVE A PITCH | WAVE A PITCH SOURCE | learn | 16, 5 | 10 |
| WAVE A PITCH | WAVE A PITCH AMOUNT | 12 | 16, 6 |  |
| WAVE A PITCH | WAVE A PITCH RAMP | learn | 16, 7 |  |
| WAVE A PITCH | WAVE A PITCH RAMP TIME | learn | 16, 8 |  |
| WAVE A FILTER | WAVE A CUTOFF | 13 | 16, 9 |  |
| WAVE A FILTER | WAVE A EXCITER | 14 | 16, 10 |  |
| WAVE A FILTER | WAVE A KEYBOARD TRACKING | learn | 16, 11 |  |
| WAVE A FILTER | WAVE A CUTOFF SOURCE 1 | learn | 16, 12 | 10 |
| WAVE A FILTER | WAVE A CUTOFF AMOUNT 1 | 15 | 16, 13 |  |
| WAVE A FILTER | WAVE A CUTOFF SOURCE 2 | learn | 16, 14 | 10 |
| WAVE A FILTER | WAVE A CUTOFF AMOUNT 2 | 18 | 16, 15 |  |
| WAVE A ENVELOPE 1 | WAVE A ENV 1 LEVEL 0 | learn | 16, 16 |  |
| WAVE A ENVELOPE 1 | WAVE A ENV 1 TIME 1 | learn | 16, 17 |  |
| WAVE A ENVELOPE 1 | WAVE A ENV 1 LEVEL 1 | learn | 16, 18 |  |
| WAVE A ENVELOPE 1 | WAVE A ENV 1 TIME 2 | 19 | 16, 19 |  |
| WAVE A ENVELOPE 1 | WAVE A ENV 1 LEVEL 2 | learn | 16, 20 |  |
| WAVE A ENVELOPE 1 | WAVE A ENV 1 TIME 3 | learn | 16, 21 |  |
| WAVE A ENVELOPE 1 | WAVE A ENV 1 LEVEL 3 | learn | 16, 22 |  |
| WAVE A ENVELOPE 1 | WAVE A ENV 1 TIME 4 | learn | 16, 23 |  |
| WAVE A ENVELOPE 1 | WAVE A VELOCITY TO ENV 1 | learn | 16, 24 |  |
| WAVE A AMPLIFIER | WAVE A AMP TIME 1 | 20 | 16, 25 |  |
| WAVE A AMPLIFIER | WAVE A AMP LEVEL 1 | learn | 16, 26 |  |
| WAVE A AMPLIFIER | WAVE A AMP TIME 2 | 21 | 16, 27 |  |
| WAVE A AMPLIFIER | WAVE A AMP LEVEL 2 | learn | 16, 28 |  |
| WAVE A AMPLIFIER | WAVE A AMP TIME 3 | learn | 16, 29 |  |
| WAVE A AMPLIFIER | WAVE A AMP LEVEL 3 | 22 | 16, 30 |  |
| WAVE A AMPLIFIER | WAVE A AMP TIME 4 | 23 | 16, 31 |  |
| WAVE A AMPLIFIER | WAVE A VELOCITY TO AMP | learn | 16, 32 |  |
| WAVE A AMPLIFIER | WAVE A AMP SOURCE | learn | 16, 33 | 10 |
| WAVE A AMPLIFIER | WAVE A AMP AMOUNT | learn | 16, 34 |  |
| WAVE A AMPLIFIER | WAVE A KEYBOARD TO PAN | learn | 16, 35 |  |
| WAVE A LFO | WAVE A LFO 1 RATE | 24 | 16, 36 |  |
| WAVE A LFO | WAVE A LFO 1 AMOUNT | learn | 16, 37 |  |
| WAVE A LFO | WAVE A LFO 1 DELAY | learn | 16, 38 |  |
| WAVE A LFO | WAVE A LFO 1 SHAPE | learn | 16, 39 | 10 |
| WAVE A LFO | WAVE A LFO 2 RATE | learn | 16, 40 |  |
| WAVE A LFO | WAVE A LFO 2 AMOUNT | learn | 16, 41 |  |
| WAVE A LFO | WAVE A LFO 2 SHAPE | learn | 16, 42 | 10 |
| WAVE A WAVE SEQUENCE | WAVE A SEQUENCE STEPS | learn | 16, 43 | 25 |
| WAVE A WAVE SEQUENCE | WAVE A SEQUENCE WAVES | learn | 16, 44 | 16 |
| WAVE A WAVE SEQUENCE | WAVE A SEQUENCE TUNING | learn | 16, 45 | 16 |
| WAVE A WAVE SEQUENCE | WAVE A SEQUENCE RHYTHM | learn | 16, 46 | 12 |
| WAVE A WAVE SEQUENCE | WAVE A SEQUENCE TIME | 25 | 16, 47 |  |
| WAVE A WAVE SEQUENCE | WAVE A SEQUENCE CROSSFADE | 26 | 16, 48 |  |
| WAVE A WAVE SEQUENCE | WAVE A SEQUENCE DICE | learn | 16, 49 |  |
| WAVE B OSCILLATOR | WAVE B WAVE | 27 | 16, 50 | 119 |
| WAVE B OSCILLATOR | WAVE B SEMITONE | 28 | 16, 51 |  |
| WAVE B OSCILLATOR | WAVE B FINE TUNING | 29 | 16, 52 |  |
| WAVE B OSCILLATOR | WAVE B LEVEL | 30 | 16, 53 |  |
| WAVE B OSCILLATOR | WAVE B BUS | learn | 16, 54 | 7 |
| WAVE B PITCH | WAVE B PITCH SOURCE | learn | 16, 55 | 10 |
| WAVE B PITCH | WAVE B PITCH AMOUNT | 31 | 16, 56 |  |
| WAVE B PITCH | WAVE B PITCH RAMP | learn | 16, 57 |  |
| WAVE B PITCH | WAVE B PITCH RAMP TIME | learn | 16, 58 |  |
| WAVE B FILTER | WAVE B CUTOFF | 33 | 16, 59 |  |
| WAVE B FILTER | WAVE B EXCITER | 34 | 16, 60 |  |
| WAVE B FILTER | WAVE B KEYBOARD TRACKING | learn | 16, 61 |  |
| WAVE B FILTER | WAVE B CUTOFF SOURCE 1 | learn | 16, 62 | 10 |
| WAVE B FILTER | WAVE B CUTOFF AMOUNT 1 | 35 | 16, 63 |  |
| WAVE B FILTER | WAVE B CUTOFF SOURCE 2 | learn | 16, 64 | 10 |
| WAVE B FILTER | WAVE B CUTOFF AMOUNT 2 | 36 | 16, 65 |  |
| WAVE B ENVELOPE 1 | WAVE B ENV 1 LEVEL 0 | learn | 16, 66 |  |
| WAVE B ENVELOPE 1 | WAVE B ENV 1 TIME 1 | learn | 16, 67 |  |
| WAVE B ENVELOPE 1 | WAVE B ENV 1 LEVEL 1 | learn | 16, 68 |  |
| WAVE B ENVELOPE 1 | WAVE B ENV 1 TIME 2 | 37 | 16, 69 |  |
| WAVE B ENVELOPE 1 | WAVE B ENV 1 LEVEL 2 | learn | 16, 70 |  |
| WAVE B ENVELOPE 1 | WAVE B ENV 1 TIME 3 | learn | 16, 71 |  |
| WAVE B ENVELOPE 1 | WAVE B ENV 1 LEVEL 3 | learn | 16, 72 |  |
| WAVE B ENVELOPE 1 | WAVE B ENV 1 TIME 4 | learn | 16, 73 |  |
| WAVE B ENVELOPE 1 | WAVE B VELOCITY TO ENV 1 | learn | 16, 74 |  |
| WAVE B AMPLIFIER | WAVE B AMP TIME 1 | 39 | 16, 75 |  |
| WAVE B AMPLIFIER | WAVE B AMP LEVEL 1 | learn | 16, 76 |  |
| WAVE B AMPLIFIER | WAVE B AMP TIME 2 | 40 | 16, 77 |  |
| WAVE B AMPLIFIER | WAVE B AMP LEVEL 2 | learn | 16, 78 |  |
| WAVE B AMPLIFIER | WAVE B AMP TIME 3 | learn | 16, 79 |  |
| WAVE B AMPLIFIER | WAVE B AMP LEVEL 3 | 41 | 16, 80 |  |
| WAVE B AMPLIFIER | WAVE B AMP TIME 4 | 42 | 16, 81 |  |
| WAVE B AMPLIFIER | WAVE B VELOCITY TO AMP | learn | 16, 82 |  |
| WAVE B AMPLIFIER | WAVE B AMP SOURCE | learn | 16, 83 | 10 |
| WAVE B AMPLIFIER | WAVE B AMP AMOUNT | learn | 16, 84 |  |
| WAVE B AMPLIFIER | WAVE B KEYBOARD TO PAN | learn | 16, 85 |  |
| WAVE B LFO | WAVE B LFO 1 RATE | 43 | 16, 86 |  |
| WAVE B LFO | WAVE B LFO 1 AMOUNT | learn | 16, 87 |  |
| WAVE B LFO | WAVE B LFO 1 DELAY | learn | 16, 88 |  |
| WAVE B LFO | WAVE B LFO 1 SHAPE | learn | 16, 89 | 10 |
| WAVE B LFO | WAVE B LFO 2 RATE | learn | 16, 90 |  |
| WAVE B LFO | WAVE B LFO 2 AMOUNT | learn | 16, 91 |  |
| WAVE B LFO | WAVE B LFO 2 SHAPE | learn | 16, 92 | 10 |
| WAVE B WAVE SEQUENCE | WAVE B SEQUENCE STEPS | learn | 16, 93 | 25 |
| WAVE B WAVE SEQUENCE | WAVE B SEQUENCE WAVES | learn | 16, 94 | 16 |
| WAVE B WAVE SEQUENCE | WAVE B SEQUENCE TUNING | learn | 16, 95 | 16 |
| WAVE B WAVE SEQUENCE | WAVE B SEQUENCE RHYTHM | learn | 16, 96 | 12 |
| WAVE B WAVE SEQUENCE | WAVE B SEQUENCE TIME | 44 | 16, 97 |  |
| WAVE B WAVE SEQUENCE | WAVE B SEQUENCE CROSSFADE | 45 | 16, 98 |  |
| WAVE B WAVE SEQUENCE | WAVE B SEQUENCE DICE | learn | 16, 99 |  |
| WAVE C OSCILLATOR | WAVE C WAVE | 46 | 16, 100 | 119 |
| WAVE C OSCILLATOR | WAVE C SEMITONE | 47 | 16, 101 |  |
| WAVE C OSCILLATOR | WAVE C FINE TUNING | 48 | 16, 102 |  |
| WAVE C OSCILLATOR | WAVE C LEVEL | 49 | 16, 103 |  |
| WAVE C OSCILLATOR | WAVE C BUS | learn | 16, 104 | 7 |
| WAVE C PITCH | WAVE C PITCH SOURCE | learn | 16, 105 | 10 |
| WAVE C PITCH | WAVE C PITCH AMOUNT | 50 | 16, 106 |  |
| WAVE C PITCH | WAVE C PITCH RAMP | learn | 16, 107 |  |
| WAVE C PITCH | WAVE C PITCH RAMP TIME | learn | 16, 108 |  |
| WAVE C FILTER | WAVE C CUTOFF | 51 | 16, 109 |  |
| WAVE C FILTER | WAVE C EXCITER | 52 | 16, 110 |  |
| WAVE C FILTER | WAVE C KEYBOARD TRACKING | learn | 16, 111 |  |
| WAVE C FILTER | WAVE C CUTOFF SOURCE 1 | learn | 16, 112 | 10 |
| WAVE C FILTER | WAVE C CUTOFF AMOUNT 1 | 53 | 16, 113 |  |
| WAVE C FILTER | WAVE C CUTOFF SOURCE 2 | learn | 16, 114 | 10 |
| WAVE C FILTER | WAVE C CUTOFF AMOUNT 2 | 54 | 16, 115 |  |
| WAVE C ENVELOPE 1 | WAVE C ENV 1 LEVEL 0 | learn | 16, 116 |  |
| WAVE C ENVELOPE 1 | WAVE C ENV 1 TIME 1 | learn | 16, 117 |  |
| WAVE C ENVELOPE 1 | WAVE C ENV 1 LEVEL 1 | learn | 16, 118 |  |
| WAVE C ENVELOPE 1 | WAVE C ENV 1 TIME 2 | 55 | 16, 119 |  |
| WAVE C ENVELOPE 1 | WAVE C ENV 1 LEVEL 2 | learn | 16, 120 |  |
| WAVE C ENVELOPE 1 | WAVE C ENV 1 TIME 3 | learn | 16, 121 |  |
| WAVE C ENVELOPE 1 | WAVE C ENV 1 LEVEL 3 | learn | 16, 122 |  |
| WAVE C ENVELOPE 1 | WAVE C ENV 1 TIME 4 | learn | 16, 123 |  |
| WAVE C ENVELOPE 1 | WAVE C VELOCITY TO ENV 1 | learn | 16, 124 |  |
| WAVE C AMPLIFIER | WAVE C AMP TIME 1 | 56 | 16, 125 |  |
| WAVE C AMPLIFIER | WAVE C AMP LEVEL 1 | learn | 16, 126 |  |
| WAVE C AMPLIFIER | WAVE C AMP TIME 2 | 57 | 16, 127 |  |
| WAVE C AMPLIFIER | WAVE C AMP LEVEL 2 | learn | 16, 128 |  |
| WAVE C AMPLIFIER | WAVE C AMP TIME 3 | learn | 16, 129 |  |
| WAVE C AMPLIFIER | WAVE C AMP LEVEL 3 | 58 | 16, 130 |  |
| WAVE C AMPLIFIER | WAVE C AMP TIME 4 | 59 | 16, 131 |  |
| WAVE C AMPLIFIER | WAVE C VELOCITY TO AMP | learn | 16, 132 |  |
| WAVE C AMPLIFIER | WAVE C AMP SOURCE | learn | 16, 133 | 10 |
| WAVE C AMPLIFIER | WAVE C AMP AMOUNT | learn | 16, 134 |  |
| WAVE C AMPLIFIER | WAVE C KEYBOARD TO PAN | learn | 16, 135 |  |
| WAVE C LFO | WAVE C LFO 1 RATE | 60 | 16, 136 |  |
| WAVE C LFO | WAVE C LFO 1 AMOUNT | learn | 16, 137 |  |
| WAVE C LFO | WAVE C LFO 1 DELAY | learn | 16, 138 |  |
| WAVE C LFO | WAVE C LFO 1 SHAPE | learn | 16, 139 | 10 |
| WAVE C LFO | WAVE C LFO 2 RATE | learn | 16, 140 |  |
| WAVE C LFO | WAVE C LFO 2 AMOUNT | learn | 16, 141 |  |
| WAVE C LFO | WAVE C LFO 2 SHAPE | learn | 16, 142 | 10 |
| WAVE C WAVE SEQUENCE | WAVE C SEQUENCE STEPS | learn | 16, 143 | 25 |
| WAVE C WAVE SEQUENCE | WAVE C SEQUENCE WAVES | learn | 16, 144 | 16 |
| WAVE C WAVE SEQUENCE | WAVE C SEQUENCE TUNING | learn | 16, 145 | 16 |
| WAVE C WAVE SEQUENCE | WAVE C SEQUENCE RHYTHM | learn | 16, 146 | 12 |
| WAVE C WAVE SEQUENCE | WAVE C SEQUENCE TIME | 61 | 16, 147 |  |
| WAVE C WAVE SEQUENCE | WAVE C SEQUENCE CROSSFADE | 62 | 16, 148 |  |
| WAVE C WAVE SEQUENCE | WAVE C SEQUENCE DICE | learn | 16, 149 |  |
| WAVE D OSCILLATOR | WAVE D WAVE | 63 | 16, 150 | 119 |
| WAVE D OSCILLATOR | WAVE D SEMITONE | 68 | 16, 151 |  |
| WAVE D OSCILLATOR | WAVE D FINE TUNING | 69 | 16, 152 |  |
| WAVE D OSCILLATOR | WAVE D LEVEL | 70 | 16, 153 |  |
| WAVE D OSCILLATOR | WAVE D BUS | learn | 16, 154 | 7 |
| WAVE D PITCH | WAVE D PITCH SOURCE | learn | 16, 155 | 10 |
| WAVE D PITCH | WAVE D PITCH AMOUNT | 71 | 16, 156 |  |
| WAVE D PITCH | WAVE D PITCH RAMP | learn | 16, 157 |  |
| WAVE D PITCH | WAVE D PITCH RAMP TIME | learn | 16, 158 |  |
| WAVE D FILTER | WAVE D CUTOFF | 72 | 16, 159 |  |
| WAVE D FILTER | WAVE D EXCITER | 73 | 16, 160 |  |
| WAVE D FILTER | WAVE D KEYBOARD TRACKING | learn | 16, 161 |  |
| WAVE D FILTER | WAVE D CUTOFF SOURCE 1 | learn | 16, 162 | 10 |
| WAVE D FILTER | WAVE D CUTOFF AMOUNT 1 | 75 | 16, 163 |  |
| WAVE D FILTER | WAVE D CUTOFF SOURCE 2 | learn | 16, 164 | 10 |
| WAVE D FILTER | WAVE D CUTOFF AMOUNT 2 | 76 | 16, 165 |  |
| WAVE D ENVELOPE 1 | WAVE D ENV 1 LEVEL 0 | learn | 16, 166 |  |
| WAVE D ENVELOPE 1 | WAVE D ENV 1 TIME 1 | learn | 16, 167 |  |
| WAVE D ENVELOPE 1 | WAVE D ENV 1 LEVEL 1 | learn | 16, 168 |  |
| WAVE D ENVELOPE 1 | WAVE D ENV 1 TIME 2 | 77 | 16, 169 |  |
| WAVE D ENVELOPE 1 | WAVE D ENV 1 LEVEL 2 | learn | 16, 170 |  |
| WAVE D ENVELOPE 1 | WAVE D ENV 1 TIME 3 | learn | 16, 171 |  |
| WAVE D ENVELOPE 1 | WAVE D ENV 1 LEVEL 3 | learn | 16, 172 |  |
| WAVE D ENVELOPE 1 | WAVE D ENV 1 TIME 4 | learn | 16, 173 |  |
| WAVE D ENVELOPE 1 | WAVE D VELOCITY TO ENV 1 | learn | 16, 174 |  |
| WAVE D AMPLIFIER | WAVE D AMP TIME 1 | 78 | 16, 175 |  |
| WAVE D AMPLIFIER | WAVE D AMP LEVEL 1 | learn | 16, 176 |  |
| WAVE D AMPLIFIER | WAVE D AMP TIME 2 | 79 | 16, 177 |  |
| WAVE D AMPLIFIER | WAVE D AMP LEVEL 2 | learn | 16, 178 |  |
| WAVE D AMPLIFIER | WAVE D AMP TIME 3 | learn | 16, 179 |  |
| WAVE D AMPLIFIER | WAVE D AMP LEVEL 3 | 80 | 16, 180 |  |
| WAVE D AMPLIFIER | WAVE D AMP TIME 4 | 81 | 16, 181 |  |
| WAVE D AMPLIFIER | WAVE D VELOCITY TO AMP | learn | 16, 182 |  |
| WAVE D AMPLIFIER | WAVE D AMP SOURCE | learn | 16, 183 | 10 |
| WAVE D AMPLIFIER | WAVE D AMP AMOUNT | learn | 16, 184 |  |
| WAVE D AMPLIFIER | WAVE D KEYBOARD TO PAN | learn | 16, 185 |  |
| WAVE D LFO | WAVE D LFO 1 RATE | 82 | 16, 186 |  |
| WAVE D LFO | WAVE D LFO 1 AMOUNT | learn | 16, 187 |  |
| WAVE D LFO | WAVE D LFO 1 DELAY | learn | 16, 188 |  |
| WAVE D LFO | WAVE D LFO 1 SHAPE | learn | 16, 189 | 10 |
| WAVE D LFO | WAVE D LFO 2 RATE | learn | 16, 190 |  |
| WAVE D LFO | WAVE D LFO 2 AMOUNT | learn | 16, 191 |  |
| WAVE D LFO | WAVE D LFO 2 SHAPE | learn | 16, 192 | 10 |
| WAVE D WAVE SEQUENCE | WAVE D SEQUENCE STEPS | learn | 16, 193 | 25 |
| WAVE D WAVE SEQUENCE | WAVE D SEQUENCE WAVES | learn | 16, 194 | 16 |
| WAVE D WAVE SEQUENCE | WAVE D SEQUENCE TUNING | learn | 16, 195 | 16 |
| WAVE D WAVE SEQUENCE | WAVE D SEQUENCE RHYTHM | learn | 16, 196 | 12 |
| WAVE D WAVE SEQUENCE | WAVE D SEQUENCE TIME | 83 | 16, 197 |  |
| WAVE D WAVE SEQUENCE | WAVE D SEQUENCE CROSSFADE | 84 | 16, 198 |  |
| WAVE D WAVE SEQUENCE | WAVE D SEQUENCE DICE | learn | 16, 199 |  |
| PATCH | WAVES | learn | 16, 200 | 3 |
| PATCH | KEY ASSIGN | learn | 16, 201 | 3 |
| PATCH | TUNE | learn | 16, 202 |  |
| PATCH | VOLUME | 118 | 16, 203 |  |
| PATCH | CUTOFF, ALL WAVES | 119 | 16, 204 |  |
| PATCH | ENVELOPE TIMES, ALL WAVES | 117 | 16, 205 |  |
| MIX ENVELOPE | MIX A-C POINT 0 | learn | 16, 206 |  |
| MIX ENVELOPE | MIX A-C POINT 1 | learn | 16, 207 |  |
| MIX ENVELOPE | MIX A-C POINT 2 | learn | 16, 208 |  |
| MIX ENVELOPE | MIX A-C POINT 3 | learn | 16, 209 |  |
| MIX ENVELOPE | MIX B-D POINT 0 | learn | 16, 210 |  |
| MIX ENVELOPE | MIX B-D POINT 1 | learn | 16, 211 |  |
| MIX ENVELOPE | MIX B-D POINT 2 | learn | 16, 212 |  |
| MIX ENVELOPE | MIX B-D POINT 3 | learn | 16, 213 |  |
| MIX ENVELOPE | MIX TIME 1 | learn | 16, 214 |  |
| MIX ENVELOPE | MIX TIME 2 | learn | 16, 215 |  |
| MIX ENVELOPE | MIX TIME 3 | learn | 16, 216 |  |
| MIX ENVELOPE | MIX TIME 4 | learn | 16, 217 |  |
| MIX ENVELOPE | MIX LOOP | learn | 16, 218 | 7 |
| MIX ENVELOPE | MIX A-C SOURCE | learn | 16, 219 | 10 |
| MIX ENVELOPE | MIX A-C AMOUNT | learn | 16, 220 |  |
| MIX ENVELOPE | MIX B-D SOURCE | learn | 16, 221 | 10 |
| MIX ENVELOPE | MIX B-D AMOUNT | learn | 16, 222 |  |
| VECTOR STICK | STICK A-C | 16 | 16, 223 |  |
| VECTOR STICK | STICK B-D | 17 | 16, 224 |  |
| EFFECTS | EFFECTS PLACEMENT | learn | 16, 225 | 2 |
| EFFECTS | BUS C MIX | learn | 16, 226 | 12 |
| EFFECTS | BUS D MIX | learn | 16, 227 | 12 |
| EFFECTS | EFFECT 1 | learn | 16, 228 | 45 |
| EFFECTS | EFFECT 1 DIAL 1 | learn | 16, 229 |  |
| EFFECTS | EFFECT 1 DIAL 2 | learn | 16, 230 |  |
| EFFECTS | EFFECT 1 DIAL 3 | learn | 16, 231 |  |
| EFFECTS | EFFECT 1 DIAL 4 | learn | 16, 232 |  |
| EFFECTS | EFFECT 1 DIAL 5 | learn | 16, 233 |  |
| EFFECTS | EFFECT 2 | learn | 16, 234 | 45 |
| EFFECTS | EFFECT 2 DIAL 1 | learn | 16, 235 |  |
| EFFECTS | EFFECT 2 DIAL 2 | learn | 16, 236 |  |
| EFFECTS | EFFECT 2 DIAL 3 | learn | 16, 237 |  |
| EFFECTS | EFFECT 2 DIAL 4 | learn | 16, 238 |  |
| EFFECTS | EFFECT 2 DIAL 5 | learn | 16, 239 |  |
