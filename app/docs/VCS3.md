## VCS3

EMS's VCS3 of 1969, the Putney: three oscillators, noise, ring modulator, diode ladder filter, envelope shaper, spring reverb and two output channels, joined by a matrix
of pins. One voice. Black panel, white lettering. 277 recipes in seventeen families. It needs no file on the SD card.

Our own code. It is modelled circuit by circuit from documents, and was not compared with an instrument.

### Its two pages

- **Upright panel:** oscillators, noise, inputs, ring modulator, filter, envelope shaper, reverb, output filters, meter. The bar over the envelope shaper is its trapezoid as it goes.
- **Lying panel:** the matrix, 16 outputs down and 16 inputs across, then joystick, ATTACK button, output levels, pans and keyboard. White names are signals, amber ones controls.
- The page follows the hand. FUNC + DOWN from the lowest row goes to the matrix.
- **On the matrix** arrows go from hole to hole. ENTER puts a pin in: white, red, green, out again. X draws one, X held draws the matrix.
- Elsewhere the keys are VAULT's own (docs/VAULT.md).

### What is from documents

EMS's service manual and owner's manual (1970), circuit drawings redrawn by Graham Hinton, Digitana's manual of its CV unit.

| Part | What they say |
| --- | --- |
| Matrix, Mk I | rows and columns as here. Resistor pins of 2.7K, nothing buffered between output and input |
| Oscillators 1, 2 | 1.5 octaves a division, 261.6 Hz at 6, 0.32 V an octave, less voltage is higher |
| Oscillator 3 | 500 Hz at 10, 0.26 V an octave |
| Waves | sine 2 V, ramp 4 V, square 4 V, triangle 3 V to 6 V as it becomes a ramp, peak to peak. SHAPE: sine purest in the middle; triangle and square share one, and a pulse vanishes at either end |
| Level controls | 5K logarithmic, passive |
| Ring modulator | behind capacitors, so a slow voltage acts only while it moves |
| Filter | 261 Hz at 5, 0.2 V an octave, 18 dB an octave, oscillates from about 6 on RESPONSE, 1.5 V peak to peak |
| Envelope shaper | one capacitor of 2.5 uF charged by the trapezoid through ON and OFF, a switch that turns over at two voltages. Attack 2 ms to 1 s, on 0 to 2.5 s, decay 3 ms to 15 s. With OFF above about 7 it waits for a key; below, it goes round by itself |
| Decay by voltage | 0.4 V an octave |
| Reverb | two springs, 25 and 30 ms, about 2 s; MIX by voltage, -2 V dry to +2 V wet |
| Outputs | 15 dB a volt; filters with 5 flat, bass off one way, treble off the other |
| Inputs | gain of 2, inverting, clip at 1.8 V |
| Joystick | 2 V either way |

### How the matrix behaves

It is solved whole, as a network of resistors, when a pin or a level moves.

- A second pin in a column shares it with the first. A second pin in a row loads that output.
- What meets in one column leaks a little into others, by way of shared rows.
- A green pin, 68K, lets about a sixth of a white one through.
- A white pin is within 5% of its value, each hole with its own error, a red one within 1%.
- Two oscillators can move each other, and an output can come back by way of an input. A loop closes one sample late, at 88.2 kHz.

### What is inferred, and may be wrong

- **Pin values** other than 2.7K: 1% red, 5% white and 68K green are from collectors' pages, not from EMS.
- **The filter when driven:** four capacitors between diodes, with six at the top. RESPONSE's scale, and how the amplifier makes up for what resonance takes away, are fitted to two facts
  in the table: where it begins to oscillate, and how strongly.
- How the ring modulator bends when driven, and what leaks through it.
- The springs' colour. Only their times are documented.
- The sine's cusped and flattened halves, drift, crosstalk between rows (50 pF).
- What an output does past its limit.
- **How early the filter's amplifier and the envelope shaper bend:** at about 2.2 V and 2.4 V. Players say neither stays clean when driven, but no figure was found. With 4 V, as at first, they were
  too clean. A loud sine now bends 1.3% through the filter instead of .8%, and 5% through both instead of 1.5%.
- **Dials of the output levels.** EMS's patch sheets set them at 5 to 6.5 where unity is 7 here. The difference is one of lettering, so the law stays as it was.

### What is ours

- **KEYS** on each oscillator and the filter: they follow the keyboard directly, as with Digitana's CV unit. The original has pins for that, and so has this one: INPUT 1 or 2 on KEYS, at 100%
  an octave for an octave, at 50% quarter tones.
- INPUT 1 and 2 take KEYS, VELOCITY, TOUCH, WHEEL, or either output channel, as with a patch cord.
- A key works as the ATTACK button. GATE: HOLD keeps ON for as long as the key is down, TAP lets go at once.
- VELOCITY, VOLUME, pans, and which key counts. The wheel pushes the joystick up.
- What plays by itself does so while a key is down or PLAY is on.
- Families, recipes, phrases, draws, modulation rules, 44.1 kHz.

### What is missing

- Mk II's changes, Presto Patch, sequencer, DK keyboards. The meter has no switch for signal or control.
- **Behringer** has published no schematic of its version, so nothing here comes from it.

### Recipes

BASS, SEQUENCES, RING LAB, BOWED RING, CROSS FM, LOOPS, STAIRCASES, CLICKS, PERCUSSION, NOISE LAB, VOICES, LEADS, SPRINGS, LOADED PINS, DRONES, PLAYS ITSELF, SIGNALS. Each begins from
something the matrix can do. Pitch moves in steps: recipes and new tones where a slow slope would move an oscillator's pitch by more than about half a semitone are refused. Short drum notes may
fall in pitch. Most are dry.

### Why the first recipes sounded plain, and what changed

First recipes were at fault more than the engine. Each was measured on one held note of three seconds, beside EMS's own patches on this engine and a recording of a real VCS3 going through the
owner's manual.

| Average | First recipes | Recipes now | Real VCS3, recorded |
| --- | --- | --- | --- |
| Change of spectrum from one tenth of a second to the next | 2.2 | 3.4 | 6.5 |
| Thirds of an octave sounding at once | 10.9 | 16.8 | 17.5 |
| Difference between channels | .02 | .16 | .35 |
| Pins in the matrix | 5.6 | 9.1 | not known |

- 249 of 273 sent the same signal to both outputs. EMS's sheets nearly always send two different ones, use 8 to 20 pins, and put more than one hand on the filter.
- Ten took the trapezoid on an output level for something that opens it. It rests high and falls while a note is on, so it ducks.
- Ten phrases served all of them. There are seventeen now.
- The recording shows someone turning knobs and pushing a joystick, which adds movement that a held note has not.
- 50 of the first recipes stay. Others were made anew, many under names they had.
- On the matrix, one pin can take all sound away. Draws and variations are listened to, and put together again when they come out next to silent.

### Sources of ideas

Topology and ideas only. No sheet or patch file is copied.

- EMS, VCS3 owner's manual, section VII: fifteen patch sheets.
- Patrizio Nuti, patch notes on the VCS3 manual, Erica Synths Garage.
- Deev, EMS Synthi VCS3 project and Talking Drums, on Patchstorage and VCV Community. No licence stated.
- Arturia, Synthi V, sound design notes. Sound on Sound, reviews of Synthi V and XILS 3.
- Measured, not used: "Patches on the VCS3" by missionariojose (Freesound 205611, Attribution 4.0) and "Noise VCS3 3" by Hugo280 (Freesound 516899, Attribution NonCommercial).

### Proof

- `vault_vcs3_tests`: tuning, waves, aliasing, pins that load and share, the filter's dial, slope and oscillation, ring modulator, the shaper's times, springs, output levels. They compare this engine with
  the figures above, not with an instrument.
- Every recipe is rendered: heard, whole, silent in the end.
- 360 draws, each then varied, or drawn again in one section, one pin or one knob: every one is heard.
- Its voice takes at most 1.1% of one core of the Mac (every sixteenth recipe; first recipes, with fewer pins, took 0.5%), about as much as ARP 2600's voice. **Not measured on either Brick.**

### Used from others

Documents only. Open-source models of this filter and instrument were looked at (three under MIT, one non-commercial, others with no licence seen). No code was taken.
