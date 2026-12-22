# FX RACK

FX RACK is a twelve-slot effect rack for an M-VAVE FM-1. The Brick hosts FM-1 over USB and takes its separate
tracks, and each track goes through two insert slots. Every slot has its own 16-step sequencer of parameter locks,
with its own length, clock, tempo and direction.

It is the second appliance on the home screen. It starts blank and stopped: no session is loaded, and nothing is
saved unless you save it.

<img src="assets/screens/fx-rack.png" width="1024" height="768" alt="FX RACK: six strips, two slots each, with level and bypass" loading="lazy">

## Buttons

The manual names the Brick's buttons by what they do.

| Button | Name here | Use in FX RACK |
| --- | --- | --- |
| D-pad | Cross | Move; change values |
| Bottom-right (Start) | Enter | Open selected item; begin or end edit |
| Bottom-left (Menu) | Play | Start / stop internal transport |
| Bottom-middle (Select) | Bank | Snapshots; with Shift, sessions |
| L1 | Shift | Hold for alternative function |
| R1 | FUNC | Hold for second alternative function |
| L2 | Back | Previous page |
| R2 | Home | Rack |
| F1 / F2 | F1 / F2 | Pages and slots, as below |
| X | X | Draw at random (hold) |
| Y, A, B | Y, A, B | Pages of slot sequencer |

"Hold" means 0.8 s. A held button acts once, and letting it go does not act again.

## Connecting FM-1

The Brick has one USB-C port, so computer and FM-1 take turns.

Port only becomes a host when **USB AUDIO IN** is ON, and it is off by default. With it on, the port looked for
USB gear every minute, and each look made Bluetooth speakers drop sound. Off, port stays a computer
connection and screen says USB AUDIO IN IS OFF. So switch it on when you use USB gear.

1. On the home screen, press Bank briefly to open SETTINGS. F1 / F2 move to USB tab, where Enter (or right)
   switches USB AUDIO IN ON.
2. Open FX RACK with the computer, if there is one, still connected. The header says USB: COMPUTER LINK.
3. Unplug the computer. After three seconds the port switches to host mode and powers FM-1.
4. Connect the FM-1 (after five seconds).

To connect a computer again, leave FX RACK first. FX RACK does not open while RECORDER's USB DRIVE is on (the
home screen says USB DRIVE IS ON), because the port is then the computer's.

Each FM-1 firmware gives its own strips. Bigorna, Tonitor and Lilliput send six mono tracks, Norilsk three, and a
firmware in stereo mode gives one stereo strip (separate tracks cannot be recovered from a stereo mix). Header
names firmware and its tracks.

12-STEP and DUELER firmwares that [LIFEBLOOD](lifeblood.html) takes connect here too. FX RACK keeps its six
strips, however, so of DUELER's eight tracks it plays the first six. Both firmwares send stereo today, which
gives one stereo strip.

MIDI clock from FM-1 (Bigorna sends it) drives tempo and transport, and the header shows `EXT` and the
FM-1's tempo. Without clock for 750 ms, the session's tempo and Play are used (`INT`).

FM-1's audio is read through a 32-tap windowed-sinc interpolator, flat to 18 kHz while it follows the FM-1's
clock. The output limiter looks 1.5 ms ahead and acts only above −0.2 dBFS, so below that the output is untouched.

## Rack

Each strip is one FM-1 track: FX1, FX2, its level and BYPASS.

| To | Do this |
| --- | --- |
| Choose strip and its FX1, FX2, level or BYPASS | Cross |
| Open slot's sequencer / edit level / switch bypass | Enter |
| Change level while editing it | Up / down; Enter ends edit |
| New effect type with new parameters, this slot only | Hold X on FX1 / FX2 |
| Same effect, new parameters | Shift + hold X on FX1 / FX2 |
| Start / stop internal transport | Play |
| Arm / disarm recorder | Shift + A |
| Snapshots / sessions | Bank / Shift + Bank |

An overlay names the effect a draw chose. The other slot of the strip is never touched. Hold X on level or the
BYPASS row does nothing.

**BYPASS** passes the strip dry at its level, crossfaded over 10 ms. Its sequencers keep running, so switching the
slots on again stays in time.

## Slot sequencer

Enter on FX1 or FX2 opens that slot's sequencer: sixteen steps in two rows of eight. Lit step follows playback,
independently of the cursor.

| To | Do this |
| --- | --- |
| Choose step | Left / right; up / down jumps row |
| Other slot of strip | F1 / F2 |
| Step's parameter locks | Enter |
| Slot's default parameters | B |
| LENGTH, CLOCK, TEMPO, DIRECTION, SEQUENCER | A |
| DENSITY and COMPLEXITY | Y, or tap X |
| Generate triggers and locks | Hold X |
| Rack | Home |

<img src="assets/screens/fx-sequencer.png" width="1024" height="768" alt="Slot sequencer: sixteen steps in two rows, playing step lit" loading="lazy">

While the transport runs, a sequenced slot is heard only on triggered steps; empty steps pass dry. Stopped, or with
SEQUENCER OFF, the slot processes continuously with its default parameters. Stopping also returns the slot to its
defaults while the audio and its tails carry on.

### Parameter locks

Enter on a step lists its values. The first row is TRIGGER (ON or OFF), then the effect's parameters. Up / down
choose row and left / right set it. A parameter you set becomes a lock for that step, and setting one also
switches the step on. Unlocked parameters show INHERIT and follow the slot's defaults. **Shift + left** returns a
locked parameter to the default. Effects with many parameters (CHOWMATRIX, FREQUALIZER, BIZTORTION) have pages: F1 /
F2 move between them.

<img src="assets/screens/fx-locks.png" width="1024" height="768" alt="Step's parameter locks for slot's effect" loading="lazy">

### Default parameters (B)

The slot's own values, used wherever a step has no lock. The first row is EFFECT: left / right change the effect
by hand, which clears the slot's locks. F1 / F2 page through parameters as above. B or Back returns to the
sequencer.

### Sequencer settings (A)

- **LENGTH:** 1–16 steps. Steps beyond it keep their contents.
- **CLOCK:** 1/8, 1/4, 1/2, 1X, 2X or 4X of tempo.
- **TEMPO:** SESSION (session's tempo) or 30–300 BPM for this slot alone (Shift: ten at a time). External
  clock overrides it, and the row then shows (EXT).
- **DIRECTION:** TRACKER's directions (forward, reverse, ping-pong, pendulum, drunk, random and the rest).
- **SEQUENCER:** ON or OFF. OFF makes the slot a plain continuous insert.

### Generating a sequence

Y (or tap of X) opens two settings; up / down choose one and left / right set it (Shift: ten at a time).

- **DENSITY:** share of slot's LENGTH that gets a trigger; 45 % to begin with. The page shows number of
  steps it gives.
- **COMPLEXITY:** how far the steps differ. At 0 every generated step shares one random setting, at 100 each step
  is drawn on its own; 50 % to begin with.

**Hold X** on the sequencer or this page generates triggers and locks for this slot only. Effect type and its
defaults stay, and steps beyond the LENGTH are left alone. Generating switches the sequencer on and starts the
internal transport, though an external transport still has priority.

Random draws keep QDELAY and CHOWMATRIX within the Brick's processing budget, because some of their settings cost
more than a whole audio block. Values you set by hand are not limited.

<img src="assets/screens/fx-density.png" width="1024" height="768" alt="DENSITY and COMPLEXITY: hold X to generate triggers and locks" loading="lazy">

## Effects

Slots offer the same effects as TRACKER's FX columns and LIFEBLOOD's nodes. Every parameter is shown in its
real unit.

- **Drive and destruction:** WAVEFOLD, FUZZ, RECTIFY, AMP SIMULATOR, BIZTORTION, FRACTURE 2, CRAZY IVAN, BITMURDERER,
  LO-FI, CRUSHCLONE, CYANIDE, POLARIZER, ANGR, MULTIBAND DIST, DISINTEGRATE, BITGLITTER, PAFNUTY.
- **Filters and colour:** MULTIMODE FILTER, FREQUALIZER, COMBULATOR, RESONATOR, REZ SYNTH.
- **Time and space:** QDELAY, CHOWMATRIX, CLOUDSEED SPACE, CLOUDS GRANULAR, RINGS, BEADS, SOFTCUT, TRANSVERB.
- **Motion:** TREMOLO, ROTOR, FLANGER, PHASER, TREMOSQUARE, GATE SHAPER, CHOPPR, RING MOD, FREQ SHIFTER, WARPS.
- **Cuts, repeats and glitches:** STUTTER, OOPS, BUFFER OVERRIDE, LIVECUT, SUPATRIGGA, BEAT REPEAT, TIME SHAPER,
  JUMBLR, SCRUBBY, GLITCHLETS, SKIDDER, GLITCHSHIFTER, PITCHNASTY, AMALGAM, GEOMETER, REPSYCHO.
- **Spectral and voices:** BROKENFFT, TREEMONSTER, SMR, VOCODER, MDA VOCODER, TALKBOX.
- **RANDOM:** different effect each time it is drawn.

Rhythmic effects follow FM-1's MIDI clock or session tempo, and realign on Start. Effects switched off in
TRACKER's INSERT FX list are left out of the draws. Their sources, licences and adaptations:
[native effects](app/docs/NATIVE-EFFECTS.md), [ported inserts](app/docs/INSERT-PORTS.md),
[effects and references](app/docs/EFFECTS-AND-REFERENCES.md).

Twelve heavy effects at once can exceed what the Brick can process in real time. Measured with twelve CRUSHCLONE
slots, a 5.8 ms audio block took about 6.9 ms. Output buffer absorbs short spikes but not a sustained overload,
so with a dense rack, use fewer of the heaviest effects.

## Snapshots

**Bank** opens SNAPSHOTS, 64 slots in eight rows of eight. Cross chooses a slot; tap Bank (or Enter) to recall it,
hold Bank to store into it. Back returns to the rack.

A snapshot holds the whole rack: every slot's effect, defaults, locks and sequencer settings, levels,
bypasses, tempo and whether the transport is playing. Recalling one starts or stops the internal transport as it
was, and the steps keep their place, so a sequence carries on in time. A filled slot shows the rack's twelve slots as
small marks, lit where there is an effect and violet where the strip is bypassed. The recalled slot has a blue mark.

Snapshots belong to the session. With a session loaded, a stored snapshot is written into its file at once. Without
one, the notice says SAVE A SESSION TO KEEP IT, because nothing is saved until you save a session.

## Sessions

**Shift + Bank** opens the 64 FX RACK sessions, eight to a row. They are separate from TRACKER's sessions.

| To | Do this |
| --- | --- |
| Select slot | Cross |
| Load it | Tap Bank |
| Save into it | Hold Bank |
| SESSION TEMPO, LOAD and SAVE | Enter |

A saved slot shows its number bright, and the loaded one has a blue mark. Enter on a slot opens a page with
SESSION TEMPO (30–300 BPM, left / right; Shift: ten at a time), LOAD and SAVE (Enter on either). A session holds
every slot's effect, defaults, locks and sequencer settings, levels, bypasses, tempo and 64
snapshots. A loaded session starts stopped.

## Recording (Shift + A)

**Shift + A** arms [RECORDER](recorder.html) without leaving FX RACK. A red frame surrounds the screen, dim
while armed and solid while a take runs. The take follows FX RACK's own transport, or FM-1's MIDI transport
while it sends clock. After Stop the take runs on until the tails have died away. Shift + A again disarms it.

The take is the rack's output. With + STEMS, each channel gets a stem of its own, after its inserts.

## Undo and redo

FX RACK remembers its last twenty changes. **FUNC + F1** undoes and **FUNC + F2** redoes. Or hold **Shift**, then also hold **FUNC**: F1 and F2 light green. **F1**
undoes last change and **F2** redoes it; keep both held to step further.

- Draw, lock or value changed, level, bypass or recalled snapshot is a step. Direction held on one
  value is a single step.
- Storing a snapshot is a save, not a step, so undo never takes a stored snapshot away.
- Popup names what came back, with UNDO or REDO large beneath it.
- Play is never a step, and undo leaves the transport as it is.
- Loading a session begins a new history. Saving and loading are not steps.

## Leaving

Hold **FUNC**, then also hold **Shift** (the other order is undo). A prompt asks CANCEL / OK, then SAVE BEFORE
EXIT? NO / YES. YES saves into the loaded session slot (or the one selected); either answer returns to the home
screen, and the port goes back to device mode so a computer can be connected. Home (R2) only returns to the rack.
