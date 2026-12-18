# LIFEBLOOD

LIFEBLOOD passes the audio of an M-VAVE FM-1, or of the 12-STEP and DUELER firmwares, through a generated
network of effects. The network is drawn as a
field: circular nodes, vessels between them, and corpuscles travelling along each vessel in the direction of the
flow. X grows a new network from a recipe, and angiogenesis can keep changing it while it plays.

It is the third appliance on the home screen. It starts blank and stopped, with IN joined straight to OUT, so the
FM-1 passes dry until you grow a network. Nothing is recalled until you load a session.

LIFEBLOOD also works as a plug-in inside the [TRACKER](tracker.html), [GRANOLA](granola.html),
[DRUMATIC](drumatic.html) and [PARLIAMENT](parliament.html), over their tracks instead of the FM-1's (see
[As a plug-in](#as-a-plug-in)).

<img src="assets/screens/lifeblood.png" width="1024" height="768" alt="The field: six FM-1 tracks enter on the left, and vessels carry them through five effects to OUT" loading="lazy">

## Buttons

The manual names the Brick's buttons by what they do.

| Button | Name here |
| --- | --- |
| D-pad | Cross |
| Bottom-right (Start) | Enter |
| Bottom-left (Menu) | Play |
| Bottom-middle (Select) | Bank |
| L1 / R1 | Shift / FUNC (hold for the alternative functions) |
| L2 / R2 | Back (the previous page) / Home (the field) |
| F1 / F2 | F1 / F2 (below the screen) |
| X, Y, A, B | X, Y, A, B |

"Hold" means 0.8 s. A held button acts once, and letting it go does not act again.

## Connecting the FM-1

LIFEBLOOD takes the FM-1's audio over USB in the same way as the FX RACK. The Brick has one USB-C port, so the
computer and the FM-1 take turns.

The port only becomes a host when **USB AUDIO IN** is ON, and it is off by default. With it on, the port looked for
USB gear every minute, and each look made the Bluetooth speakers drop sound. Off, the port stays a computer
connection and LIFEBLOOD's screen says USB AUDIO IN IS OFF.

1. On the home screen, press Bank briefly to open SETTINGS. F1 / F2 move to the USB tab, where Enter (or right)
   switches USB AUDIO IN ON.
2. Open LIFEBLOOD with the computer, if there is one, still connected.
3. Unplug the computer. After three seconds the port switches to host mode and powers the FM-1.
4. Connect the FM-1 (after five seconds).

So switch it on when you use USB gear.

To connect a computer again, leave LIFEBLOOD first. LIFEBLOOD does not open while the RECORDER's USB DRIVE is on
(the home screen says USB DRIVE IS ON).

## Controls

| Control | On the field | On a node's parameters |
| --- | --- | --- |
| X (tap or hold) | Grow a new network from the session's CHARACTER | A new effect for this node, with new parameters |
| Y | New parameters for every node; nodes and vessels stay | New parameters for this node |
| A | Rewire: new vessels between the same nodes, parameters kept | Back to the field |
| B | Start / stop angiogenesis | Back to the field |
| Cross | The nearest node in that direction | Up / down a parameter, left / right its value (Shift: ×10) |
| F1 / F2 | Previous / next node in flow order | Previous / next page of parameters |
| Enter | Open the node | Nothing |
| Play | Bypass: crossfade to the dry input and back | The same |
| Bank / Shift + Bank | Snapshots (64) / sessions (64) | The same |
| Shift + A | Arm / disarm the recorder | The same |
| Home | The field | The field |

A grown network is announced with its CHARACTER and its number of nodes. Enter on IN, OUT or an input says what it
is, and for an input whether it is heard.

On a node's page, the first row is the EFFECT: left / right choose another effect by hand, and its parameters start
from their defaults. Effects with many parameters (CHOWMATRIX, FREQUALIZER, BIZTORTION) have several pages, which F1
/ F2 move between. Values are shown in real units, and the value you change is shown large for a second.

<img src="assets/screens/lifeblood-node.png" width="1024" height="768" alt="A node's page: its effect and its parameters" loading="lazy">

## How a network grows

X grows a network of up to NODES effects (3–7) from the session's PATH and CHARACTER. Networks are always
feed-forward, with no feedback loops, and recipes keep them within the Brick's processing budget. Reverbs feed only
OUT, and no destructive node feeds another.

A new network crossfades from the old one over half a second, so the old network's reverb and delay tails fade
naturally. Every insert, and the network as a whole, is loudness-matched to its input: engaging it changes the
sound, not the level.

**Rewire (A)** gives the nodes a new flow order (reverbs last), hangs each from IN or an earlier node (some drink
from two), and drains every loose end into OUT. The nodes and their parameters stay, so nothing is rebuilt, and the
vessels crossfade over 120 ms. With several inputs, A also redraws which tracks feed which vessels.

**Angiogenesis (B)** sets the network moving. The nodes drift and bounce off the field's walls, and at the GROWTH
rate one mutation happens at a time: a vessel is cut or sprouts, a node buds from another or is absorbed, or a node
redraws its parameters. Every node always lies on a path from IN to OUT, and the network never shrinks below two
effects. Vessels fade in and out over 120 ms; a node that redraws dips to dry over 25 ms and returns over 120 ms.

## Inputs

A firmware that sends a stereo mix gives one IN. A firmware that sends separate tracks (six, three for Norilsk,
up to eight over USB) gives one input per track, numbered down the left edge; the output is always one stereo OUT.

- **Heard tracks.** A track counts as heard after any sound above −70 dBFS in the last 30 seconds; silent tracks
  are dimmed. X and A route only heard tracks: each vessel drinks from one to three of them, and about a third pass
  straight to OUT, so only some of the FM-1's tracks are processed at a time. A track that starts sounding later
  joins straight to OUT.
- **Pan.** Each track sits where the FM-1 pans it, through the network or straight to OUT. The FM-1 sends its
  tracks before its pan, so LIFEBLOOD reads the pans from CC 10 on MIDI channels 1–8, one channel a track (Bigorna
  from build 121 sends them, in USB TRACKS mode). A track whose pan has not arrived is centred.
- **The FM-1's own effects.** With Bigorna from build 122, LIFEBLOOD runs the FM-1's own CHORUS, DELAY, REVERB,
  master compressor and ceiling after the network, following the state Bigorna sends, and the header shows `+ FX`.
  The FM-1's USB tracks are taken before its sends, which is why this is needed. Bypassed, LIFEBLOOD is then the
  FM-1's own mix. Other firmwares give the dry mix.

Bypassed with Play, LIFEBLOOD passes the input as it arrives. The input is read through a 32-tap windowed-sinc
interpolator, flat to 18 kHz, and the output limiter looks 1.5 ms ahead and acts only above −0.2 dBFS.

## 12-STEP and DUELER

Besides the FM-1, LIFEBLOOD takes two more M-VAVE machines on the bottom USB-C port: the 12-STEP program, and the SMC-Mixer
running [DUELER](https://nzimas.github.io/dueler/). DUELER needs its build 18 or later, because older ones list their USB
interfaces in an order the Brick can't take audio from. They connect as the FM-1 does, with USB AUDIO IN on. Each is known by its USB
name, and the header shows it: 12-STEP or DUELER, then STEREO or the number of tracks.

What the channels carry is read from their count:

- Two channels are the stereo mix, one IN.
- The firmware's own track count (six for the 12-STEP, eight for DUELER) is one mono track a channel, one
  input each.
- Two more than that is the mix pair first, then the tracks.
- Any other layout shows USB: FORMAT UNSUPPORTED, rather than a guess.

Both run at 24 kHz. The capture asks for 44.1 kHz, then 48 kHz, then the device's own rate, and the same
interpolator converts it to 44.1 kHz. The input keeps the same time in hand at 24 kHz, so the latency does not
change.

Both firmwares send stereo today, so each gives one IN. Separate tracks would need changes in the firmwares.

## Session settings

Enter on a snapshot or a session slot opens the session settings. They have three tabs, two shown at a time:
GENERAL, COMP and EQ. F1 / F2 move between the tabs, up / down choose a row and left / right change it (Shift:
coarse steps). Enter or A returns to the field.

<img src="assets/screens/lifeblood-character.png" width="1024" height="768" alt="Session settings, GENERAL: PATH and CHARACTER" loading="lazy">

### GENERAL

- **TEMPO** (30–300 BPM), for tempo-synced delays and modulation. While the FM-1's MIDI clock is locked the row
  shows `EXT` with the FM-1's tempo, and the session's own value cannot be dialled until the clock stops.
- **PATH:** ANY (the default), ABSTRACT or RHYTHMIC. ANY takes either path, at even odds, each time X grows a
  network. ABSTRACT grows textures, spaces and colour, with cuts and gates only now and then. RHYTHMIC grows cuts,
  gates and clockable textures, keeps everything synced and at least 72 % wet, and keeps long reverb tails rare.
- **CHARACTER:** the recipe within the PATH. ANY draws a different one each time; ABSTRACT has DRIFT, GRIT, SPACE
  and BLOOM; RHYTHMIC has PULSE, CUT (stutters, slicers, repeaters), GATE (gates and chops), MAYHEM (cuts into
  destruction) and INDUSTRIAL (gated, driven, filtered). A chosen CHARACTER sets its own path.
- **NODES:** the largest network X may grow and angiogenesis may reach, 3–7 (6 to begin with).
- **GROWTH:** the angiogenesis rate, 0–100 %, which runs from 6 to 120 mutations a minute; the drift speeds up with
  it.
- **MIX:** the network's wet share; the rest is the dry input. A new session starts at 50 %.

### Mastering: EQ and COMP

COMP and EQ form a mastering stage on the whole output: after the network, its MIX and the FM-1's own effects, and
before the output limiter. The 10-band EQ comes first, then the compressor, so the compressor reacts to the balance
you hear.

Both are off by default, because FM-1 firmwares usually have their own compressor. Each fades in and out over
20 ms, and a stage that is off costs nothing. Play's bypass keeps mastering on, so the comparison with the dry input
is at a fair level.

- **COMP:** COMPRESSOR on / off, PROFILE, THRESHOLD (−40 to 0 dB), RATIO (1.5:1 to 20:1), ATTACK (0.1–100 ms),
  RELEASE (20 ms to 2 s, or AUTO, which follows the material), KNEE (hard to 24 dB), MAKEUP (AUTO or 0–24 dB), SC
  FILTER and MIX. SC FILTER is a high-pass on the detector only (OFF or 40–200 Hz), so the sub does not pump the mix
  and the audio itself is not filtered. MIX blends the dry signal back in (parallel compression). The tab shows the
  gain reduction live.
- **EQ:** EQ on / off, PROFILE and ten faders at 31, 62, 125, 250 and 500 Hz and 1, 2, 4, 8 and 16 kHz, ±12 dB each.
  31 Hz and 16 kHz are shelves; the rest are bells that narrow as they are pushed further.
- **Profiles** are starting points. Changing any value afterwards shows CUSTOM.

| COMP profile | For |
| --- | --- |
| GLUE | Bus glue: techno, dark synthwave |
| PUNCH | Industrial techno: the hits come through |
| PUMP | Dark synthwave, techno: the kick pumps |
| WALL | Power noise: a dense wall |
| SMASH | Rhythmic noise: parallel crush |
| DRONE | Dark ambient, drones: slow levelling |
| ACOUSMATIC | Acousmatic: keeps the dynamics, catches only the loudest gestures |

| EQ profile | For |
| --- | --- |
| FLAT | No change |
| INDUSTRIAL | Kick weight, less mud, bite |
| POWER NOISE | Body, with the harsh 2–8 kHz tamed |
| RHYTHMIC | Kick and snap |
| SYNTHWAVE | Deep lows, open top |
| DARK AMBIENT | Warm and dark |
| ACOUSMATIC | No rumble, a little air |
| TEXTURE | Detail in the mids and highs |

<img src="assets/screens/lifeblood-comp.png" width="1024" height="768" alt="The COMP tab: compressor settings with the gain reduction shown live" loading="lazy">

<img src="assets/screens/lifeblood-eq.png" width="1024" height="768" alt="The EQ tab: ten bands of ±12 dB with a profile" loading="lazy">

## Snapshots and sessions

**Bank** opens the 64 snapshots of the session, eight rows of eight; **Shift + Bank** opens the 64 sessions. In both, the cross selects a
slot, a tap of Bank recalls or loads it, a hold of Bank stores or saves it, and Enter opens the session settings.
A returns to the field.

A snapshot is the whole network: its nodes, their parameters and its vessels. Recalling one crossfades to it as a
new network does. A stored snapshot is written into the loaded session file at once. With no session loaded it
stays in memory, and the screen says SAVE A SESSION TO KEEP IT.

A session holds the network, its snapshots and the session settings. Nothing is written except when you save. A
session saved by build 192 or later does not open in an older build; an older session opens with its snapshots in
the first 32 slots.

<img src="assets/screens/lifeblood-snapshots.png" width="1024" height="768" alt="LIFEBLOOD's snapshots: tap Bank to recall, hold to store" loading="lazy">

## Effects

The nodes are the same effects as the TRACKER's FX columns and the FX RACK's slots (the full list is in the
[FX RACK](fx-rack.html) manual), except RANDOM. Effects switched off in the TRACKER's INSERT FX list are left out
of the draws.

## Recording (Shift + A)

**Shift + A** arms the [RECORDER](recorder.html) without leaving LIFEBLOOD. Because Play is the bypass here, the
take follows the FM-1's transport while it sends clock. Without clock, arming starts the take at once and Shift + A
ends it. The take is the network's output; with + STEMS it also records IN (dry) and OUT, each in stereo.

## Undo and redo

LIFEBLOOD remembers its last twenty changes. Hold **Shift**, then also hold **FUNC**: F1 and F2 light green. **F1**
undoes the last change and **F2** redoes it; keep both held to step further.

- A network grown, rewired or redrawn, a node's effect or value changed, a snapshot recalled and a setting changed
  are steps. A direction held on one value is a single step.
- Storing a snapshot is not a step, so undo never takes a stored snapshot away.
- A popup names what came back, with UNDO or REDO large beneath it.
- Play (the bypass) is never a step.
- Loading a session begins a new history. Saving and loading are not steps.

## As a plug-in

In the TRACKER, GRANOLA, DRUMATIC and PARLIAMENT, **Y** opens LIFEBLOOD over the host's tracks (or PARLIAMENT's
seats). Each track is an input, numbered down the left edge, and enters after its own effects, level and pan,
silent while muted. The controls on the field are the ones above.

- Once Y has been pressed, the tracks play through the network until you leave the host.
- The network's mix goes through the host's master effects and limiter, and tempo-synced effects follow the host's
  tempo.
- With tracks sent to other channels in the host's SPEAKERS tab (see the [manual](manual.html#speakers)), GRANOLA
  splits the network's output into six lanes, and lane k plays where track k plays; the field then draws OUT as six
  ports named after those channels. In the other hosts LIFEBLOOD's mix plays on 1-2.
- Bank opens LIFEBLOOD's snapshots and FUNC + Bank the host's mixer. A plug-in has no sessions of its own: Shift +
  Bank opens its settings, and the network, its settings and its snapshots are saved with the host's session.
- Back or Home returns from LIFEBLOOD's inner pages to the field, and from the field to the host's main page.

The host's own manual describes what is particular to it.

## Leaving

Hold **FUNC**, then also hold **Shift** (the other order is undo). A prompt asks CANCEL / OK, then SAVE BEFORE
EXIT? NO / YES. YES saves into the loaded session slot (or the one selected); either answer returns to the home
screen.
