# Amalthea manual

Build 185. The TRIMUI Brick and Brick Pro under Amalthea: the buttons, the home screen, the card, Bluetooth, Wi-Fi and updating. Each appliance has its own manual, on the [appliances page](appliances.html). To install, see [the installation guide](README.md#installing).

## The Brick under Amalthea

### Buttons

Amalthea names the Brick's buttons by what they do. The same names are used throughout this manual.

| Button | Name in this manual | General use |
| --- | --- | --- |
| D-pad | Cross | Move the cursor; change values while editing |
| Bottom-right (Start) | Enter | Open; begin an edit; press again to commit |
| Bottom-left (Menu) | Play | Play / stop |
| Bottom-middle (Select) | Bank | Patterns, sessions, snapshots |
| L1 | Shift | Hold for the alternative function |
| R1 | FUNC | Hold for the second alternative function |
| L2 | Back | Previous page in your navigation history |
| R2 | Home | The main page of the current appliance |
| F1 / F2 (below the screen) | F1 / F2 | Previous / next track, row, page or tab (lit dim blue in the Tracker) |
| X | X | Draw at random: tap for options, hold 0.8 s to draw |
| Y, A, B | Y, A, B | Page shortcuts; in DRUMATIC's PERFORMANCE they are played (below) |
| Shift, then FUNC, held | Undo | F1 undoes, F2 redoes (both lit green); see [Undo and redo](#undo-and-redo) |
| Power | Power | Held 0.8 s and released: the power-off prompt |
| Volume keys | Volume | Headphone/speaker volume, with an on-screen bar |

"Hold" means 0.8 s unless stated otherwise. A held button acts once; letting it go does not act again.

### Starting, leaving and switching off

Power on: after the boot logo, the home screen, **AMALTHEA STUDIO**, shows the appliances, six to a page in two
rows of three: **TRACKER**, **FX RACK** and **LIFEBLOOD**, then **RECORDER**, **HARVESTER** and **GRANOLA**. Below
them, on the second page, are **DRUMATIC**, **ARSONIST** and **PARLIAMENT**: press down from the bottom row to reach them. Left / right move within a
row, up / down between the rows (down from the last row returns to the first); **Enter** opens the selected one. The battery charge is shown top right (red at 15 % or less, a bolt while
charging). A short press of **Bank** opens the general settings (BRIGHTNESS, SCREEN OFF, POWER OFF, BLUETOOTH,
WI-FI, FIND UPDATE, and the installed build with its release date); Back, Home or Cancel return to the home screen.

**SCREEN OFF and POWER OFF** save the battery. Both count the minutes since the last button pressed. SCREEN OFF (5
to 60 minutes; 5 to begin with) turns the screen dark; the next press wakes it and does nothing else. POWER OFF (30
to 60 minutes) shuts the Brick down. Left / right change them five minutes at a time. SCREEN OFF can never be
longer than POWER OFF: raising it raises POWER OFF with it.

<img src="assets/screens/device-settings-power.png" width="1024" height="768" alt="DEVICE SETTINGS: BRIGHTNESS, SCREEN OFF, POWER OFF, BLUETOOTH, WI-FI and FIND UPDATE" loading="lazy">

With Wi-Fi joined, the home screen looks for a newer build once a start. If there is one, a dialog shows the
build you have and the new one, with its release date: **YES** downloads it and restarts Amalthea (your sessions
stay as they are), **NO** asks again at the next start. A build that needs a new system says to use the
installer instead.

Every appliance **starts blank and stopped**. Nothing is recalled automatically and nothing is saved behind your
back: you load and save sessions yourself, from the bank pages. Leaving the TRACKER, GRANOLA, DRUMATIC, ARSONIST or PARLIAMENT
and entering it again also starts blank: nothing of the last visit is kept. A blank TRACKER or DRUMATIC session starts
at a random tempo between 10 and 300 BPM, in a random root and scale; a blank GRANOLA session gets a random root and
scale (it has no tempo of its own); a blank ARSONIST session is one INTRO in a random style and key.

For a blank slate without leaving, the SESSIONS page of the TRACKER, GRANOLA, DRUMATIC, ARSONIST and PARLIAMENT has a **+** above the
slots. Up from the top row of slots reaches it; down, left or right goes back to the slots. **Enter** on + clears
the appliance to how it is after a restart: nothing playing, no session loaded, LIFEBLOOD blank. No session is
touched. While the cursor is on +, the save and load gestures do nothing.

To **leave an appliance**, hold **FUNC** first, then also hold **Shift**. (The reverse order does nothing.) A
prompt asks CANCEL / OK; OK asks SAVE BEFORE EXIT?, NO / YES. YES saves to the loaded session slot (or the
selected one) and returns home; NO discards the workspace and returns home.

To **switch off**, hold **Power** about a second and release it. POWER OFF? starts on NO; left/up selects YES,
right/down NO; a short press of Power confirms. The prompt warns when there are unsaved changes. A save already in
progress finishes before the Brick shuts down.

### Undo and redo

Every appliance, on every page, remembers its last **twenty** changes. Hold **Shift**, then also hold **FUNC**: F1
and F2 light green. **F1** undoes the last change, **F2** redoes it. Keep both held to step further back or forward.

- Anything that changes the sound or the music is a step: a random draw (hold X, and every other), a value changed,
  a note, a seat taken or emptied, a snapshot stored or recalled, a LIFEBLOOD network grown. A direction held on one
  value is a single step.
- A popup names what came back, with UNDO or REDO large beneath it. With nothing left it says NOTHING TO UNDO (or
  REDO).
- **Play** is never a step, and undo leaves what is playing as it is. The exception is a snapshot recalled: a
  snapshot is the whole machine, so undoing it brings back everything, what was playing included.
- A sound undone comes back as a snapshot brings it back: samples load again, synths are rendered again, racks
  rebuilt.
- The history belongs to the appliance you are in. Entering an appliance, loading a session or starting a blank
  one begins a new history. Saving and loading are not steps.
- The order matters: **Shift first, then FUNC** is undo. FUNC first, then Shift, is still the way out of the
  appliance.

<img src="assets/screens/granola-undo.png" width="1024" height="768" alt="GRANOLA with the UNDO popup: NEW CLOUD above a large UNDO" loading="lazy">

### Volume and output

The volume keys set the output level; a bar shows it for 1.5 s in every appliance. Output goes to the
headphone jack and the speaker as on the stock system, or to a Bluetooth speaker or headphones (see
[Bluetooth speakers and headphones](#bluetooth-speakers-and-headphones)): while one plays, the Brick's own speaker
and jack go quiet, and the volume keys set the Bluetooth level.

**USB audio out.** While the USB-C port is not hosting a USB device (that is, outside FX RACK, LIFEBLOOD's capture
and the RECORDER's USB DIRECT),
the Brick presents itself to a connected computer or phone as a class-compliant audio input, *Amalthea Audio*
(stereo, 44.1 kHz, 16-bit): record the instrument's mix with any audio software, no driver needed. It carries
the mix before the volume keys, like a line output.

## The Brick Pro

Amalthea runs on the TRIMUI Brick Pro (TG4040) as well as the Brick. It is the same app on both: the Pro has the
same processor, screen and audio chip, so everything in this manual works the same way there. The installer
recognises which of the two it is talking to and writes that machine's own system image, built from its own kernel.

The differences:

- **The two sticks.** The left stick is a DJ filter (below). The right stick is not used yet.
- **The sticks' clicks** do nothing else. F1 and F2 are the buttons below the screen, as on the Brick.
- **USB audio out** is not available on the Pro yet, because its gadget driver is built for the Brick's kernel. Bluetooth
  audio and the OUTBOX work.

### The DJ filter

Push the left stick to its rim and turn it, like a knob. Counter-clockwise is a low pass that closes down to about
50 Hz. Clockwise is a band pass that opens into a high pass. The resonance rises as you go deeper either way.

- It starts at neutral, where the sound is untouched. Around neutral there is a dead zone of about 30 degrees, so
  the middle is easy to find again.
- A turn and a half goes from neutral to either end. Letting go of the stick leaves the filter where it is.
- Unlocked, it filters the whole output of the appliance.
- **Click the left stick** to lock the filter to the part chosen on screen. Only that part is filtered, before its
  sends, so its delay and reverb hear it filtered too. Click again to unlock.

| Appliance | The click locks the filter to |
| --- | --- |
| TRACKER | the track chosen |
| GRANOLA | the track chosen |
| ARSONIST | the member chosen |
| ATTIC | the module chosen: a source's own sound, or everything leaving a processor |
| PARLIAMENT | the seat open, or else the seat chosen |

The other appliances have no parts to lock to, so the filter stays on their whole output. Going home or to another
appliance unlocks it.

A small box at the top right of the screen shows the filter's curve while it is away from neutral. When it is locked
the box turns yellow and shows a padlock and the part's name.

The filter is played, not stored: sessions and snapshots do not keep it.

## Appliances

Each appliance has its own manual. The [appliances page](appliances.html) says what each one is.

| Appliance | What it is |
| --- | --- |
| [TRACKER](tracker.html) | A twelve-track generative tracker |
| [FX RACK](fx-rack.html) | A twelve-slot effect rack for an M-VAVE FM-1 |
| [LIFEBLOOD](lifeblood.html) | A generated network of effects |
| [RECORDER](recorder.html) | Records, masters and exports takes |
| [HARVESTER](harvester.html) | Finds sounds on the internet for the sample archive |
| [GRANOLA](granola.html) | A six-track granular instrument |
| [DRUMATIC](drumatic.html) | An industrial drum machine of up to eight rows |
| [ARSONIST](arsonist.html) | A generative band of eight members |
| [ATTIC](attic.html) | A chain of modules moved by modulators |
| [PARLIAMENT](parliament.html) | A host: eight seats, each a part of another appliance |

## Bluetooth MIDI

The Brick does MIDI over Bluetooth LE (BLE-MIDI) both ways, and in both roles at once: a phone, tablet or computer
can connect to it, and it can connect to BLE-MIDI controllers.

Open it from the home screen (a short press of **Bank**, then BLUETOOTH) or from the Tracker: **Dashboard
(Shift + Back) > DEVICE > BLUETOOTH**. The page has four switches (Enter
flips one; Left is OFF, Right is ON) and, below them, the devices:

| Switch | What it does |
| --- | --- |
| BLUETOOTH | The radio. Off by default; the setting is kept across restarts. |
| CLOCK OUT | While the Tracker plays: MIDI clock (24 a beat), Start and Stop. Not sent while the Tracker follows a clock. |
| NOTES OUT | Each track's notes on its own MIDI channel (track 1 on channel 1 .. track 12 on channel 12), with note offs at the end of each gate. |
| FOLLOW CLOCK | An incoming clock sets the tempo (the header shows it as `EXT`; the session keeps its own tempo), and Start, Continue and Stop drive the transport. |

- **Connecting to the Brick.** It advertises as **AMALTHEA**. On a Mac: Audio MIDI Setup > MIDI Studio >
  Bluetooth (the Bluetooth icon), then Connect. On iOS: the Bluetooth MIDI page of your app. Once linked it is
  listed on the page as LINKED, with its name; Enter on it disconnects it. The Brick keeps the same address, so a
  host sees one Brick across restarts.
- **Connecting to a controller.** With the page open, the Brick searches; BLE-MIDI devices it finds are listed.
  Enter connects (a yellow square while linking, green and LINKED once connected). The Brick remembers that
  controller and reconnects to it whenever it is switched on nearby. Enter on a linked controller disconnects and
  forgets it.
- **Playing in.** Notes from any linked device play the selected track's instrument, with velocity; a note off
  releases it. All Notes Off and All Sound Off release every held note. Incoming notes are never sent back out.
- **Pairing.** None to do in most cases. A controller that asks for encryption pairs by itself (no code); one that
  asks for a passkey cannot be used, since the Brick has no keypad.

## Bluetooth speakers and headphones

The Brick plays its stereo output to a Bluetooth speaker or pair of headphones, or to two at once (A2DP, SBC at up
to 328 kbit/s each). Only the mix travels; nothing comes back.

- **Choosing one.** The BLUETOOTH page (above) lists the speakers and headphones it finds nearby, a cone beside the
  name, along with the MIDI devices. Put the speaker in pairing mode; Enter on it pairs, plays to it and remembers
  it. Its line then says PLAYING. Enter again lets it go and forgets it.
- **Two speakers.** Enter on a second speaker plays to it as well: both get the whole stereo output at the same
  quality as one. A third waits (TWO SPEAKERS PLAY ALREADY) until you let one go. The two can sound a few tens of
  milliseconds apart, as each speaker buffers on its own. While the BLUETOOTH page is open with one speaker playing,
  the Brick looks for others, which can break the sound up for a moment.
- **Coming back.** The remembered speakers are reconnected whenever Bluetooth is on and they can be reached.
  The Brick keeps one address, so a speaker paired once knows it again.
- **The Brick's own speaker** and the headphone jack go quiet while a Bluetooth speaker plays, as when a cable is in
  the jack, and come back when it stops.
- **Volume.** The volume keys set the Bluetooth level too. USB audio out stays at line level.
- **Why it stopped.** When a speaker refuses or cannot be reached, the reason shows at the top of the page.
- **Latency.** Bluetooth audio runs about 150 to 250 ms behind the jack, as Bluetooth audio does everywhere: fine for
  listening, not for playing in time with the jack.

<img src="assets/screens/bluetooth-speaker.png" width="1024" height="768" alt="The BLUETOOTH page: the switches, a linked MIDI controller and a speaker marked PLAYING" loading="lazy">

## Wi-Fi

DEVICE SETTINGS > WI-FI joins one wireless network (WPA / WPA2 personal, or open). Switch WI-FI on: the networks
in range are listed under it, strongest first, with their signal; secured ones carry a padlock. Enter on a
network opens a keyboard for its password (the D-pad moves, Enter types; the wide keys switch to capitals or
symbols, add a space, delete, and OK). The card at the top shows the network, its signal and the Brick's
address. The network is remembered and rejoined at every start while Wi-Fi is on; Enter on it again forgets it.
WEP and enterprise networks are not supported. Wi-Fi brings [updates](#updating-recovery-and-going-back-to-stock)
without a computer.

## Effects

The same inserts serve every instrument: Tracker FX columns, FX RACK slots and LIFEBLOOD nodes. Every parameter is
shown in its real unit.

- **Drive and destruction:** DISTORTION, SATURATION, OVERDRIVE, FUZZ, RECTIFY, DIODE, RAT DRIVE, WAVEFOLD, AMP
  SIMULATOR, BIZTORTION, FRACTURE 2, CRAZY IVAN, BITMURDERER, BITCRUSH, RATE REDUCE, LO-FI, CRUSHCLONE, CYANIDE,
  POLARIZER, ANGR, MULTIBAND DIST, DISINTEGRATE, BITGLITTER, PAFNUTY.
- **Filters and colour:** LOWPASS, HIGHPASS, MULTIMODE FILTER, FREQUALIZER, COMBULATOR, RESONATOR, REZ SYNTH.
- **Time and space:** QDELAY, CHOWMATRIX, CLOUDSEED SPACE, CLOUDS GRANULAR, RINGS, BEADS, SOFTCUT, TRANSVERB.
- **Motion:** TREMOLO, PAN, ROTOR, FLANGER, PHASER, TREMOSQUARE, GATE SHAPER, CHOPPR, RING MOD, FREQ SHIFTER,
  WARPS.
- **Cuts, repeats and glitches:** STUTTER, OOPS, BUFFER OVERRIDE, LIVECUT, SUPATRIGGA, BEAT REPEAT, TIME SHAPER,
  JUMBLR, SCRUBBY, GLITCHLETS, SKIDDER, GLITCHSHIFTER, PITCHNASTY, AMALGAM, GEOMETER, REPSYCHO.
- **Spectral and voices:** BROKENFFT, TREEMONSTER, SMR, VOCODER, MDA VOCODER, TALKBOX.
- **RANDOM**: a different effect each time it is drawn.

Rhythmic effects follow the FM-1's MIDI clock or the session tempo and realign on Start. Their sources, licences
and adaptations: [native effects](app/docs/NATIVE-EFFECTS.md), [ported inserts](app/docs/INSERT-PORTS.md),
[effects and references](app/docs/EFFECTS-AND-REFERENCES.md).

## Updating, recovery and going back to stock

- **Update over Wi-Fi:** with Wi-Fi joined, the home screen offers each new build (YES / NO). Only builds signed
  by the Amalthea release key are accepted; one that needs a new system asks for the installer.
- **Update from a computer:** the [install page](https://nzimas.github.io/amalthea/install.html) with Amalthea on
  the home screen. It copies your sessions to the computer first.
- **Choosing the appliances:** the install page asks which appliances to install; the home screen shows only those.
  Install again with other ticks to change the choice (the Brick keeps it in `appliances.amalthea`). Ticking
  ARSONIST installs its sounds on the SD card (see [The sample packs](arsonist.html#the-sample-packs)).
- **Sessions on the computer:** they live on the Brick in `/mnt/UDISK/tracker-linux` (`session-slots/`,
  `fx-session-slots/`, `lifeblood-session-slots/`, and `studio-session-slots/` for RECORDER). The installer
  copies all four (and the device and Bluetooth settings) on every update; you can also
  `adb pull /mnt/UDISK/tracker-linux` at any time.
- **Takes:** RECORDER's takes, masters and exports are on the SD card, under `AMALTHEA/RECORDER/`, never in the
  internal memory. Copy them with USB DRIVE (RECORDER, Shift + Bank) or by reading the card in a computer.
- **Recovery:** if an installation is interrupted, the Brick's boot manager never boots a half-written system: it
  stays in a RAM recovery shell reachable over USB (ADB). Press Install on the install page again to finish it.
- **Stock:** on the [install page](https://nzimas.github.io/amalthea/install.html), *Go back to the stock system* writes back the stock backup the installer took.
