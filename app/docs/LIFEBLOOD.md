# Amalthea LIFEBLOOD

LIFEBLOOD is the third appliance on the home screen. It takes the FM1's audio
over USB (the same host capture as FX RACK) and passes it through a generated
network of the shared Amalthea inserts. The field shows the network in the
manner of Vascular: circular nodes, vessels between them and corpuscles that
travel along each vessel in the direction of flow.

Startup is blank and stopped: only IN and OUT, joined directly, so the input
passes dry. Nothing is recalled until a session is loaded deliberately.

## Controls

| Control | Field | Node parameters |
| --- | --- | --- |
| X, short press (or hold) | Grow a new network from the session's CHARACTER | A new effect for this node, with new parameters |
| Y | New parameters for every node; nodes and vessels stay | New parameters for this node |
| B | Start / stop angiogenesis | Back to the field |
| Cross | Select the nearest node in that direction | Up/down: parameter; left/right: value (Shift: ×10) |
| F1 / F2 | Previous / next vertex in flow order | Previous / next page (MATRIX, EQ, BIZTORTION) |
| Enter | Open the selected node's parameters | — |
| A | Rewire: new vessels between the same nodes, parameters kept | Back to the field |
| Shift + A | Arm / disarm the STUDIO recorder (docs/STUDIO.md) | Same |
| Volume keys | Volume overlay, as in the Tracker | Same |
| Play | Bypass: crossfade to the dry input and back | Same |
| Bottom-middle, tap | Snapshots | Snapshots |
| Shift + bottom-middle | Sessions | Sessions |
| R2 | Return to the field | Return to the field |
| L2 | Back | Back |
| FUNC then Shift | Exit, with the save prompt | Same |

Snapshots (64 per session) and sessions (64 slots) use the Tracker's bank
gestures: the cross selects a slot, a tap on the bottom-middle button loads it,
a 0.8 s hold stores or saves it, Enter opens the session settings. A stored
snapshot is written into the loaded session file at once; with no session
loaded it stays in memory and the bar says so, until a session is saved.
Session files live in `lifeblood-session-slots/` beside the other banks, in
format AMLB5 (64 snapshots; AMLB4 and earlier files hold 32, which open in the first 32
slots). AMLB1 files load with one stereo IN and the PATH their CHARACTER implies; AMLB4 adds
GRANOLA's OUTBOX 8 lanes, which are explained in docs/OUTBOX8.md.
Installs back these files up with the other banks.

### Session settings

- **TEMPO** — for tempo-synced delays and modulation. While the FM1's MIDI clock is
  locked the row shows `EXT` and the FM1's tempo, the effects follow it, and the session's
  own value cannot be dialled (it returns when the clock stops). The clock's tempo is
  counted over the last two beats of pulses and rounded to a whole BPM, so pulses that
  USB delivers in bursts do not read slow.
- **PATH** — ANY (the default), ABSTRACT or RHYTHMIC (after Vascular's guidance paths).
  ANY takes either path, at even odds, each time X grows a network (a chosen CHARACTER
  sets the path it belongs to); the network then follows that path. RHYTHMIC grows
  cuts, gates, permutations and clockable textures (granular and loopers lean in; any
  effect with a SYNC switch is synced), keeps long reverb tails rare and keeps every
  effect at least 72% wet. ABSTRACT grows textures, spaces and colour, with cuts and
  gates only occasional.
- **CHARACTER** — the recipe X grows from, within the PATH: ANY (a different one each
  time); ABSTRACT: DRIFT, GRIT, SPACE, BLOOM; RHYTHMIC: PULSE, CUT (stutters, slicers,
  repeaters), GATE (gates and chops), MAYHEM (cuts into destruction), INDUSTRIAL
  (gated, driven, filtered). A rhythmic recipe always opens its lead vessel with a cut
  or a gate; every cut and gate follows the external clock or the session tempo.
- **NODES** — the largest network X may grow and angiogenesis may reach (3–7).
- **GROWTH** — angiogenesis speed: 6–120 mutations a minute; drift speeds up too.
- **MIX** — the whole network's wet share; the rest is the dry input. A new session starts at 50%.
- **FADE IN**, **FADE OUT** — OFF, or 1 to 90 seconds. How long the effects take to come in over what plays, and to leave it.
  FADE IN runs when a network is drawn where there was none, and when BYPASS ends. FADE OUT runs when it is cleared, and
  when BYPASS begins. Turned round half-way, it goes back from where it is. One network drawn after another crosses over in
  half a second, as ever. The field shows how far it has come. COMP and EQ act on the whole output and do not fade.
  Sessions and snapshots hold both, in every appliance that has LIFEBLOOD.

Session settings have three tabs, two shown at a time: **GENERAL** (the rows above),
**COMP** and **EQ**. F1 and F2 move between them; UP/DOWN choose a row, LEFT/RIGHT change
it (with Shift: coarse steps).

### Mastering: EQ, then COMP

Mastering runs on the whole output, after the network, MIX and the FM1's mirrored returns,
and before the output limiter: the 10-band EQ, then the compressor. Corrective EQ comes
first, so the compressor responds to the balance you hear. Both stages are **off** by
default (an FM1 firmware usually has its own compressor). Each stage fades in and out over
20 ms, and a stage that is off costs nothing. Play (bypass) compares the network with the
dry input; mastering stays on for both, so the comparison is level-fair. Sessions keep both
tabs (AMLB3); older sessions load with mastering off.

Each tab has a **PROFILE** row. Choosing a profile loads its values, and any value changed
by hand afterwards turns the profile into CUSTOM. Profiles are starting points for the music
LIFEBLOOD is made for:

| COMP profile | For | Settings |
|---|---|---|
| GLUE (default) | bus glue: techno, dark synthwave | -16 dB, 2:1, 30 ms, AUTO, knee 6, SC 90 Hz |
| PUNCH | industrial techno: the hits come through | -18 dB, 4:1, 10 ms, 100 ms, knee 4, SC 90 Hz |
| PUMP | dark synthwave, techno: the kick pumps the mix | -24 dB, 6:1, 3 ms, 200 ms, knee 2, SC off |
| WALL | power noise: a dense wall | -28 dB, 10:1, 0.3 ms, 50 ms, hard, SC 60 Hz |
| SMASH | rhythmic noise: parallel crush | -32 dB, 20:1, 1 ms, 100 ms, hard, SC 90 Hz, MIX 35% |
| DRONE | dark ambient, drones: slow levelling | -24 dB, 1.5:1, 50 ms, 1.2 s, knee 12, SC 40 Hz |
| ACOUSMATIC | electroacoustic: only the loudest gestures | -8 dB, 3:1, 5 ms, AUTO, knee 8, SC 40 Hz, makeup 0 |

| EQ profile | Character | 31 / 62 / 125 / 250 / 500 / 1K / 2K / 4K / 8K / 16K (dB) |
|---|---|---|
| FLAT (default) | no change | all 0 |
| INDUSTRIAL | kick weight, less mud, bite | -2 +3 +1 -2 -2 0 +1 +2 +1 +1 |
| POWER NOISE | body; the fatiguing 2–8 kHz tamed | -3 +2 +2 +1 0 -1 -2 -3 -2 0 |
| RHYTHMIC | kick and snap | -1 +3 +2 -1 -2 0 +2 +1 -1 -1 |
| SYNTHWAVE | deep lows, open top | 0 +2 +1 -1 -2 -1 0 +1 +2 +3 |
| DARK AMBIENT | warm and dark | +1 +2 +2 +1 0 -1 -2 -3 -3 -4 |
| ACOUSMATIC | no rumble, a little air | -4 -1 0 0 0 0 0 0 +1 +2 |
| TEXTURE | detail in the mids and highs | -2 -1 0 0 +1 +2 +2 +2 +1 0 |

**COMP** rows: COMPRESSOR (ON/OFF), PROFILE, THRESHOLD (-40–0 dB), RATIO (1.5:1–20:1),
ATTACK (0.1–100 ms), RELEASE (AUTO or 20 ms–2 s), KNEE (HARD–24 dB), MAKEUP (AUTO or
0–24 dB), SC FILTER (OFF or 40–200 Hz), MIX (0–100%, parallel compression). The tab's
header shows the gain reduction live.

- Feedforward design with the gain computed in dB and a soft knee. The detector is the
  smooth decoupled peak detector from Giannoulis, Massberg and Reiss, "Digital Dynamic
  Range Compressor Design — A Tutorial and Analysis" (JAES 2012), applied to the gain
  reduction.
- Stereo linked on the louder channel, so the image never shifts.
- SC FILTER is a 12 dB/octave high-pass on the detector only. Kicks and sub then stop
  pumping the mix, and the audio itself gets no phase shift.
- AUTO release adds a slow branch (400 ms in, 1.5 s out) under the fast 60 ms one.
  Sustained compression lets go slowly, while bursts on top of it still recover fast.
- AUTO makeup gives back half the reduction a full-scale signal would get, at most +12 dB.
- log2/exp2 run only on the control path, as fast approximations.

**EQ** rows: EQ (ON/OFF), PROFILE, then ten faders at the ISO octaves, ±12 dB each.

- The filters are Andrew Simper's (Cytomic) trapezoidal state-variable filters. They have
  the same response as RBJ biquads, but stay quiet while a gain glides and stay precise at
  31 Hz, where a direct-form biquad loses accuracy.
- 62 Hz–8 kHz are bells; 31 Hz is a low shelf and 16 kHz a high shelf. A 16 kHz bell
  would be squeezed against Nyquist at 44.1 kHz, and shelves are the useful shape for sub
  and air.
- Q is proportional: broad at small gains, one octave at ±12 dB.
- A band at 0 dB is exactly unity and is skipped, so FLAT is bit-exact.
- A changed gain glides 1 dB per 64 frames, and coefficients are recomputed only while
  a gain is moving.

Measured on the Brick (build 56, `benchmark_lifeblood master`): with every band in use
and the compressor on AUTO with SC FILTER, the stage takes 163 µs per 256-frame block
(p99 172 µs), about 3% of the 5805 µs deadline. Bands at 0 dB and stages that are off
cost nothing.

## Recipes

Generation is targeted, after Vascular's patch weaver:

- One to three vessels leave IN, each one to three nodes deep; some vessels
  merge again (35% per later node) and some networks keep a dry vessel from IN
  to OUT. A recipe may add a shared reverb tail that every vessel drains into.
- Each recipe favours effect families (space, time, texture, colour, drive,
  motion) by weight. The same family twice in a row in one vessel is rare; the
  same kind twice in a network rarer still.
- A harshness budget (0–2, or 2–4 for GRIT) limits abrasive inserts such as
  FUZZ, RECTIFY, BITS and IVAN; destructive inserts never follow one another in
  a vessel.
- A reverb comes last and drains only into OUT; at most one SPACE, CLOUDS,
  MATRIX and RINGS per network.
- Node mixes follow the effect's character: destructive 34–58%, motion and
  texture 46–72%, the rest 58–90% (FLANGER and PHASER keep their own high mix).
  Parameters come from the shared playable draws; network delays keep feedback
  at 60% or less and CLOUDS never freezes.
- Levels are set to be heard: node mixes run 50–100% (cuts and gates 85–100%), vessel
  levels stay within 2 dB of each other, dry vessels are rarer and quieter, and
  vessels into OUT sum louder (by the square root of their count) with the output
  limiter catching peaks. Several vessels into one node are averaged. Each node, and
  then the whole network, is loudness-matched to its input (see the Build 35 notes), so
  engaging the network modifies the sound without ducking it.
- Every network is strictly feed-forward: vessels only run up the flow order,
  so no feedback loop can form, in a generated network or during angiogenesis.
- A CPU weight ceiling keeps each network within the Brick's audio budget. In a
  network QDELAY is drawn as a tape and stereo delay (timing, repeats, width, swing,
  modulation, tape; its pre-distortion, diffusion, crusher, shifter, phaser, ducking
  and EQ stay off) and MATRIX keeps its two delay nodes on the default delay type.

Every value changed on a LIFEBLOOD page (node parameters, session settings) is shown
large in an overlay while it is dialled, as in the Tracker.

## Rewire (A)

After Vascular's rewire: the nodes take a new random flow order (reverbs last), each
hangs from IN or a node already placed, 35% of later nodes also drink from a second
earlier one, and every loose end drains into OUT at the vessel role levels. Recipe rules
still hold (reverb only into OUT, no destructive node into another). Node types and
parameters are untouched, so no processor is rebuilt: vessels crossfade over 120 ms.

## Angiogenesis

As in Vascular, motion and rewiring are separate. Nodes drift and bounce off
the field's walls. At the GROWTH rate, one mutation happens at a time: a vessel
is cut (longer ones more readily) or sprouts toward a near partner; a node buds
from a host; a node is absorbed, its inputs joined to its outputs before its
vessels wither; or one node redraws its parameters. Every node always lies on a
path from IN to OUT, and the network never shrinks below two effects.

Signal handling: vessels fade in and out over 120 ms; a node that redraws its
parameters dips to dry over 25 ms, changes, and returns over 120 ms. A new
network (X, a snapshot or a session) crossfades from the old processors to
fresh ones over 0.5 s, so reverb and delay tails of the old network fade
naturally; the next new network waits until that crossfade has finished.

## Inputs

A firmware sending a stereo mix gives one IN. A firmware sending separate tracks (six,
or three as Norilsk does) gives one input per track, drawn down the left edge and
numbered; the output is always one stereo OUT. Each track enters at unity, placed where
the FM1 pans it with the FM1's own mixer law (0.707 at the centre), so the dry sum is the
FM1's own mix bus. The FM1 takes its USB stems before its pan,
so LIFEBLOOD reads the pans from the FM1's MIDI: CC 10 on channel 1–6 is the pan of
track 1–6 (BIGORNA sends it with GLOBAL SETUP > MIDI > SEND CC on and the default OUT
channels), with the FM1's constant-power law, gliding over 50 ms. A track whose pan has
not been received is centred. Pans received stay known while the appliance closes and
reopens; another firmware starts centred again.

LIFEBLOOD listens: a track counts as heard after any sample above -70 dBFS within the
last 30 seconds, and silent tracks are dimmed. X and A route only heard tracks: each
vessel drinks from one to three of them at random, and about a third of the heard
tracks pass straight to OUT untouched, so only some tracks of the FM1 are processed
at any moment. A track that starts sounding later joins straight to OUT, and
angiogenesis never routes a silent track. When the firmware's layout changes (stereo,
six or three tracks), the network moves onto the new inputs without being rebuilt.

## 12-STEP and DUELER over USB

LIFEBLOOD takes the 12-step program (Pocket Drums on the M-Vave SMC Pad) and DUELER
(the firmware of the M-Vave SMC-Mixer) the way it takes an FM1:
connect it to the bottom port while LIFEBLOOD runs and its channels are found and routed.

- Each is known by its USB product name: "Pocket Drums" (or 12-step) is 12-STEP, "SMC-Mixer
  Drone" (or Dueler) is DUELER. `fm1Firmware` (src/fx_rack.cpp) holds the names. SETTINGS > USB >
  USB AUDIO IN has to be on; it stays on once set. That tab names what is on the port and what it sends.
- What its channels carry, from their count: 2 is the stereo mix, one IN. The firmware's own
  track count (12-STEP 6, DUELER 8) is one mono track per channel, one input each. Two more
  than that (8, 10) is the mix pair first, then the tracks, as TONITOR's eight-channel layout.
  Any other count shows USB: FORMAT UNSUPPORTED rather than a guess.
- Both run at 24 kHz. The capture opens at 44.1 kHz, else 48 kHz, else the device's own rate,
  and the same sinc converter brings it to 44.1 kHz. The input buffer keeps the same time in
  hand at 24 kHz (about 40 ms), not the same number of frames.
- Up to eight USB tracks: the DUELER's eight strips each get an input. FX RACK still has
  six strips and plays the first six.
- Pans: CC 10 on MIDI channels 1 to 8 is the pan of track 1 to 8, as with the FM1. Neither
  firmware sends it today, so separate tracks start centred.

### Audio first in the USB configuration

On the Brick (Linux 4.9) the Pocket Drums shows as a card with MIDI only: USB: NO AUDIO INPUT.
Both firmwares list MIDI's own Audio Control interface before the audio one, and this kernel
looks for every stream's clock and terminals in the first Audio Control interface it meets.
The FM1 firmwares list audio first. The fix is in the firmwares: audio interfaces first. The 12-step program has it
and works. DUELER has it from build 16; build 15, the first public one, shows NO AUDIO INPUT.

### What the firmwares send today (2026-12-14)

Both send one 24 kHz, 16-bit stereo stream over USB Audio Class 2: one stereo IN in LIFEBLOOD.
Separate tracks are possible on the hardware. TONITOR already sends six tracks at 44.1 kHz,
552 bytes a packet, through the same kind of JieLi USB controller; six tracks at 24 kHz need
288 bytes a packet and eight need 384. JieLi's own SDK sets up isochronous packets of that size
too (its 192 kHz microphone mode). The firmware changes it would take, not made here:

- the descriptor's channel count (6 or 8) and channel config 0 (no speaker positions) in
  `usb_descriptors.c` and `tusb_config.h`;
- a transmit buffer as large as the packet: `EP_TX_BUF_SIZE` in `dcd_br25.c` is 128 bytes;
- each track's own signal in the USB block, with the stereo mix kept for Bluetooth. In the
  12-step program the master spring, the soft knee and the limiter are on the mix, so stems
  would be dry, or would need the spring per track. In the drone each strip's output is there
  before the stereo bus;
- optionally a second alternate setting, so stereo and tracks are both on offer (LIFEBLOOD
  takes the larger), or a STEREO / TRACKS choice as TONITOR's GLOBAL SETUP has;
- optionally CC 10 per track for the pans.

## CPU on the Brick (build 29)

`tools/benchmark_lifeblood` measures each insert over 20 random Lifeblood draws,
then 60 grown networks including their crossfades, on one 256-frame block (5805 us).
Before the QDELAY and MATRIX bounds, random draws reached 2.7 ms and 7.4 ms for
those two alone, and networks 12 ms. With the bounds and the calibrated weights:

| | p99 | worst block |
| --- | ---: | ---: |
| Networks, steady | 2149 us | |
| Including 0.5 s crossfades | 2602 us | 4946 us |

The outgoing network of a crossfade renders on a DSP worker in parallel. These are
synthetic-signal measurements with the appliance idle beside them, not a guarantee
for every possible network; hand-edited node parameters can exceed the recipes' bounds.

## Input and output fidelity (build 40)

Bypassed (Play), LIFEBLOOD passes the FM1's input as it arrives; nothing else is in the path.

- The USB input is read at a fractional position, since the FM1's clock and the Brick's
  differ by some ppm (and a 48 kHz FM1 is converted). Linear interpolation did this until
  build 39: a low-pass that moved with the position, -2.4 dB at 10 kHz and -11 dB at 18 kHz
  half way between samples, swept several times a second. A 32-tap Kaiser-windowed sinc
  (beta 6, 512 phases) now stays within 0.005 dB of flat to 18 kHz at every position, 0.35 dB
  at 20 kHz. The FX RACK appliance reads its input the same way.
- The output limiter (FX RACK and LIFEBLOOD) looks 1.5 ms ahead, so its gain glides down before a
  peak instead of jumping on it, and recovers over 150 ms. It engages only above -0.2 dBFS;
  below that the output is untouched. Until build 39 it cut in at 0.96 within one sample and
  recovered in about 20 ms, which pumped and dulled hot mixes.
- With separate tracks, the FM1 sends each track before its pan and before its DELAY, REVERB
  and CHORUS sends and its master compressor. BIGORNA (build 122) broadcasts their state, and
  LIFEBLOOD runs them itself after the network (below); other firmwares give the dry mix.

## The FM1's effects after the network (build 41)

BIGORNA's own CHORUS, DELAY, REVERB, master compressor and output ceiling run at the end of
LIFEBLOOD's chain, as output infrastructure: never nodes of the network, never rewired. Their
code is BIGORNA's `fx.c`, compiled unchanged (`third_party/bigorna`, `src/bigorna_master.c`),
in its own fixed point and 32-sample blocks, and their settings follow the FM1 as it plays:

- BIGORNA, in USB TRACKS mode, sends SysEx `F0 7D 46 42 kind .. F7` (see `MidiFxMirror`):
  1, the effects' parameters and the tempo, on change, at START and every second; 2, each
  track's three sends in force (step locks included; a track's subtracks weighted by level),
  at most every 10 ms; 3, the returns' sidechain ducking, at most every 4 ms while a track ducks.
- Each message is stamped with the USB input position it arrived at and applied when the read
  reaches that position, so changes land with the audio they belong to.
- Sends: each stem by its sends, as on the FM1 (after level, before pan). Through the network,
  each node sends as the blend of what feeds it, weighted by its vessels' gains; MIX and bypass
  blend the sends as they blend the audio, so a bypassed LIFEBLOOD is the FM1's own mix with
  its own effects, compressor and ceiling.
- The header shows `+ FX` while the stage runs. Three seconds without BIGORNA's state, it stops
  (another firmware, or USB STEREO, whose mix already holds the effects).
- Cost on the Brick: `tools/benchmark_master` (see the build 41 notes).


## In the TRACKER (build 126)

Y in the TRACKER opens LIFEBLOOD as a plug-in over the tracker's twelve tracks, as it is over
GRANOLA's six. It took the place of the old PERFORMANCE mode, which is gone. SHIFT + Y still opens
the master effects.

- **Inputs.** The twelve tracks are the inputs, drawn smaller down the left edge and numbered 1–12.
  Each enters as the tracker plays it: after its own FX, level, pan and macros, and silent while
  muted. The heard rule is the same as for the FM1, so only tracks that sound are routed. The
  default for X and A is still to spread the heard tracks over the vessels, with some passing
  straight to OUT.
- **Output.** The network's mix goes through the tracker's master: the DELAY and REVERB returns
  (each track's sends, as without LIFEBLOOD), the master effects, the sidechain and the ceiling.
  Then the STUDIO recorder takes it. A take records the mix as heard, and each track's stem as it
  went into the network.
- **Tempo.** Tempo-synced effects follow the tracker's tempo, or an incoming MIDI clock's while
  the tracker follows one. The TEMPO setting shows it.
- **On, once Y is pressed.** The tracks play through the network until the tracker is left, on
  every tracker page. PLAY on LIFEBLOOD's pages bypasses it (the dry tracks). The tracker's PLAY
  works everywhere else.
- **Pages.** BACK (or HOME) returns from LIFEBLOOD's inner pages to the field, and from the field
  to the pattern. Y opens it again. FUNC + bottom-middle opens the tracker's MIXER. The
  bottom-middle button opens LIFEBLOOD's snapshots. SHIFT + bottom-middle opens its settings: a
  plug-in has no sessions of its own.
- **Saved with the session.** Saving a tracker session writes the network, its settings and its 32
  snapshots beside it, as `slot-NN.lifeblood` in AMLB format. Loading a session brings its network
  back; loading one saved without LIFEBLOOD turns it off. Leaving the tracker drops it, so a new
  tracker starts without it.
- **Speakers.** Each track stays on its OUT (Speakers, below).
- **Format.** Networks have 21 vertices now: IN, OUT, seven nodes and twelve inputs. Files store
  their own vertex count, so older files load unchanged. The FM1's USB stays at six tracks at most,
  and GRANOLA's OUTBOX 8 lanes stay at six.
- **CPU.** `benchmark_lifeblood tracker` measures the tracker's twelve tracks alone, then through
  forty grown twelve-input networks, crossfades included.


## In PARLIAMENT (build 159)

Y in PARLIAMENT opens LIFEBLOOD as a plug-in over its eight seats (docs/PARLIAMENT.md).

- **Inputs.** Each seat is an input, after its level, MUTE, SOLO and bar gate. An empty seat is silent.
- **Output.** The network's mix goes through PARLIAMENT's master: the compressor, the DELAY and REVERB returns (every
  seat's own sends) and the limiter.
- **Speakers.** Each seat stays on its OUT (Speakers, below).
- **Tempo.** PARLIAMENT's.
- **On, once Y is pressed,** until PARLIAMENT is left.
- **Pages.** BACK, HOME or F1 on the field return to the chamber; FUNC + bottom-middle opens PARLIAMENT's MIXER; PLAY
  starts or stops the seat chosen.
- **Saved** with a PARLIAMENT session (`lifeblood.amalthea` in its folder), and with each snapshot.


## In FIREFLIES

Y in FIREFLIES opens LIFEBLOOD as a plug-in over its pulses (docs/FIREFLIES.md, LIFEBLOOD and SPEAKERS).

- **Inputs.** One a pulse, four to eight, in the pulse's colour, after its LEVEL and PAN. The heard rule is the same.
- **As many as there are pulses.** `lifebloodMoveInputs` adds and removes inputs and leaves every other vessel as it is
  (`lifebloodSetInputs`, for the FM1's layouts, spreads them anew).
- **Parts of one group.** Several pulses into one effect count as the one stereo IN they add up to (`FxTrackSource::parts`). In
  other appliances tracks are averaged there.
- **Output.** The mix goes through DELAY, REVERB and the limiter. While any pulse is off 1-2, OUT is a lane a pulse
  (docs/SPEAKERS.md).
- **Tempo.** FIREFLIES'.
- **Saved** with the session, as `slot-NN.lifeblood` beside it, and with each snapshot. Networks of build 262, with one stereo IN, open with
  every pulse on all the vessels IN had.

## Speakers

In the TRACKER, DRUMATIC, PARLIAMENT, ORCHESTRA and FIREFLIES, the network gives its OUT back in lanes, one an input, up to twelve
(docs/SPEAKERS.md has what is heard).

- **Asked for only when needed.** `FxAudio::render` takes the lanes while any track plays off 1-2. In plain stereo it is not asked, and
  the mix is the same to the bit as before.
- **Which lane.** `lifebloodInputLanes` gives every effect draining into OUT the lane of an input that feeds it, one heard where there is one. It keeps it while
  that input feeds it. Lanes are drawn from a seed of their own, so X, A and angiogenesis draw as before.
- **GRANOLA** keeps its six lanes, drawn freely (`lifebloodAssignLanes`).
- **Files.** Lanes go into the AMLB trailer as before. Build 262 and earlier know six lanes, so they refuse a LIFEBLOOD file with an
  effect in lane 7 to 12.
- **Tests.** `speaker_lanes_tests`, `orchestra_tests lanes`, `fireflies_tests outputs`.
