# Amalthea manual

Build 246. TRIMUI Brick and Brick Pro under Amalthea: buttons, home screen, card, Bluetooth, Wi-Fi and updating. Each appliance has its own manual, on the [appliances page](appliances.html). To install, see [installation guide](README.md#installing).

## Brick under Amalthea

### Buttons

Amalthea names the Brick's buttons by what they do. The same names are used throughout this manual.

| Button | Name in this manual | General use |
| --- | --- | --- |
| D-pad | Cross | Move cursor; change values while editing |
| Bottom-right (Start) | Enter | Open; begin edit; press again to commit |
| Bottom-left (Menu) | Play | Play / stop |
| Bottom-middle (Select) | Bank | Patterns, sessions, snapshots |
| L1 | Shift | Hold for alternative function |
| R1 | FUNC | Hold for second alternative function |
| L2 | Back | Previous page in your navigation history |
| R2 | Home | Main page of current appliance |
| F1 / F2 (below screen) | F1 / F2 | Previous / next track, row, page or tab (lit dim blue in Tracker) |
| X | X | Draw at random: tap for options, hold 0.8 s to draw |
| Y, A, B | Y, A, B | Page shortcuts; in DRUMATIC's PERFORMANCE they are played (below) |
| Shift, then FUNC, held | Undo | F1 undoes, F2 redoes (both lit green); see [Undo and redo](#undo-and-redo) |
| Power | Power | Held about a second and released: power menu |
| Volume keys | Volume | Headphone/speaker volume, with on-screen bar |

"Hold" means 0.8 s unless stated otherwise. A held button acts once; letting it go does not act again.

### Starting, leaving and switching off

Power on: after boot logo, the home screen, **AMALTHEA STUDIO**, shows appliances, six to a page in two
rows of three: **TRACKER**, **FX RACK** and **LIFEBLOOD**, then **RECORDER**, **HARVESTER** and **GRANOLA**. Below
them, on the second page, are **DRUMATIC**, **ARSONIST**, **PARLIAMENT**, **ATTIC**, **PLEXUS** and **UNIVERSE**: press down from bottom row to reach them. **VAULT**,
**ORCHESTRA**, **FIREFLIES** and **SEANCE** are on the third. Left / right move within a
row, up / down between rows (down from last row returns to the first); **Enter** opens the selected one. The battery charge is shown top right (red at 15 % or less, bolt while
charging).

With Wi-Fi joined, the home screen looks for a newer build once a start. If there is one, a dialog shows the
build you have and the new one, with its release date: **YES** downloads it and restarts Amalthea (your sessions
stay as they are), **NO** asks again at the next start. A build that needs a new system says to use the
installer instead.

Every appliance **starts blank and stopped**. Nothing is recalled automatically and nothing is saved behind your
back: you load and save sessions yourself, from bank pages. Leaving TRACKER, GRANOLA, DRUMATIC, ARSONIST, ATTIC, PLEXUS, UNIVERSE, VAULT, ORCHESTRA, FIREFLIES, SEANCE or PARLIAMENT
and entering it again also starts blank: nothing of the last visit is kept. A blank TRACKER or DRUMATIC session starts
at a random tempo between 10 and 300 BPM, in random root and scale; a blank GRANOLA session gets random root and
scale (it has no tempo of its own); a blank ARSONIST session is one INTRO in a random style and key; a blank UNIVERSE has a patch drawn, stopped, and a blank FIREFLIES one pulse;
a blank VAULT opens on its shelf, and a blank ORCHESTRA has four empty seats.

For a blank slate without leaving, the SESSIONS page of TRACKER, GRANOLA, DRUMATIC, ARSONIST, ATTIC, PLEXUS, UNIVERSE, VAULT, ORCHESTRA, FIREFLIES, SEANCE and PARLIAMENT has a **+** above the
slots. Up from top row of slots reaches it; down, left or right goes back to slots. **Enter** on + clears
the appliance to how it is after a restart: nothing playing, no session loaded, LIFEBLOOD blank. No session is
touched. While cursor is on +, save and load gestures do nothing.

To **leave an appliance**, hold **FUNC** first, then also hold **Shift**. (Reverse order does nothing.) A
prompt asks CANCEL / OK; OK asks SAVE BEFORE EXIT?, NO / YES. YES saves to the loaded session slot, or to an
empty one if the session has no slot yet, and returns home. A new session therefore never replaces a saved one: with all 64 slots full nothing is saved and the
appliance stays open. NO discards the workspace and returns home. The home screen comes back with the
appliance you left chosen, so **Enter** opens it again.

To **switch off**, hold **Power** about a second and release it. Power menu offers CANCEL, SHUT DOWN and
REBOOT, and opens on CANCEL. Left / right choose; short press of **Power** does it. **Back** closes menu and
leaves you where it opened. The menu warns when there are unsaved changes. A save already in progress finishes
before the Brick shuts down or restarts.

### Settings

Short press of **Bank** on the home screen opens SETTINGS. In TRACKER it is also under **Dashboard (Shift +
Back) > DEVICE**. SETTINGS has four tabs across the top, and **F1 / F2** move between them:

| Tab | What is on it |
| --- | --- |
| SCREEN | BRIGHTNESS, SCREEN OFF and POWER OFF |
| BLUETOOTH | Radio, MIDI and speakers (see [Bluetooth MIDI](#bluetooth-midi) and [Bluetooth speakers and headphones](#bluetooth-speakers-and-headphones)) |
| USB | USB AUDIO IN (see [USB AUDIO IN](#usb-audio-in)) |
| WI-FI | WI-FI switch, then FIND UPDATE with installed build, then networks (see [Wi-Fi](#wi-fi)) |

**Back**, **Home**, Cancel or **Bank** leave SETTINGS from any tab: to home screen if it was opened there, to
Dashboard otherwise.

<img src="assets/screens/device-settings-usb.png" width="1024" height="768" alt="SETTINGS, USB tab: USB AUDIO IN" loading="lazy">

**SCREEN OFF and POWER OFF** save battery. Both count minutes since the last button pressed, and only while
the Brick runs on its battery. On a charger or on a computer's power the screen stays lit and the Brick stays on,
because there is no battery to save. Plugging in or out starts the count again, and plugging in lights a dark
screen.

SCREEN OFF (5 to 60 minutes; 5 to begin with) turns the screen dark; the next press wakes it and does nothing else.
POWER OFF (30 to 60 minutes) shuts the Brick down. MIDI coming in counts as a button pressed for POWER OFF, so a sequencer playing VAULT keeps the Brick on. Left / right change them five minutes at a time. SCREEN OFF can never be
longer than POWER OFF: raising it raises POWER OFF with it. Screen always comes on when Amalthea starts,
even if the last run ended while SCREEN OFF had it dark.

<img src="assets/screens/device-settings-power.png" width="1024" height="768" alt="SETTINGS, SCREEN tab: BRIGHTNESS, SCREEN OFF and POWER OFF" loading="lazy">

### USB AUDIO IN

USB AUDIO IN, the one row of the USB tab, decides whether USB-C port may become a host for USB gear. It is OFF to
begin with, and the setting is kept across restarts. **Enter** flips it; Left is OFF, Right is ON.

- **Off**, port never turns host. This means no FM-1 for FX RACK or LIFEBLOOD, nothing for PLEXUS to loop on its own, no USB DIRECT in RECORDER, no
  OUTBOX 8, and no 12-STEP or DUELER. The port stays a connection to a computer or
  phone, and [USB audio out](#volume-and-output) works.
- **On**, port looks for USB gear as before. The tab then names what is plugged in and
  what it sends (STEREO, 6 CHANNELS, NO AUDIO INPUT), or says NOTHING CONNECTED. OUTBOX 8 shows its status. While
  tab is open the port keeps looking.

It is off because of Bluetooth. With nothing plugged in, the port turned host for a few seconds every minute to look
for gear, and each time Bluetooth speakers fell behind together. So switch it on only when you use USB gear.

The setting has nothing to do with sound that goes out to a computer or phone, which needs no switch. The one exception
to its name is OUTBOX 8: it is an output, but the Brick has to host it, so it needs USB AUDIO IN on.

### Undo and redo

Every appliance, on every page, remembers its last **twenty** changes. Hold **Shift**, then also hold **FUNC**: F1
and F2 light green. **F1** undoes last change, **F2** redoes it. Keep both held to step further back or forward.

**FUNC + F1** and **FUNC + F2** do the same with one button less, in every appliance and in LIFEBLOOD. TRACKER's own pages are the
exception, because there they select rows.

- Anything that changes sound or music is a step: random draw (hold X, and every other), value changed,
  note, seat taken or emptied, snapshot recalled, LIFEBLOOD network grown. Direction held on one value is
  a single step.
- Storing a snapshot is not a step, because it is a save. Undo never takes away a stored snapshot, whatever it
  undoes.
- Popup names what came back, with UNDO or REDO large beneath it. With nothing left it says NOTHING TO UNDO (or
  REDO).
- **Play** is never a step, and undo leaves what is playing as it is. The exception is a snapshot recalled: a
  snapshot is the whole machine, so undoing it brings back everything, what was playing included.
- A sound undone comes back as a snapshot brings it back: samples load again, synths are rendered again, racks
  rebuilt.
- History belongs to the appliance you are in. Entering an appliance, loading a session or starting a blank
  one begins a new history. Saving and loading are not steps.
- **ATTIC**, **DRUMATIC**, **UNIVERSE** and **VAULT** have a history of thirty steps. In **UNIVERSE**, F1 and F2 alone undo and redo too, and are dimly lit to say so. In
  SETTINGS, F1 and F2 change the tab, and in a PARLIAMENT seat they change the seat.
- Order matters: **Shift first, then FUNC** is undo. FUNC first, then Shift, is still the way out of the
  appliance.

<img src="assets/screens/granola-undo.png" width="1024" height="768" alt="GRANOLA with UNDO popup: NEW CLOUD above large UNDO" loading="lazy">

### Volume and output

Volume keys set output level; a bar shows it for 1.5 s in every appliance. Output goes to the
headphone jack and speaker as on the stock system, or to a Bluetooth speaker or headphones (see
[Bluetooth speakers and headphones](#bluetooth-speakers-and-headphones)), or to several outputs at once.
[SPEAKERS](#speakers) tab decides which output plays what. Volume keys set Bluetooth level too.

**USB audio out.** While the USB-C port is not hosting a USB device, the Brick presents itself to a connected computer or phone as a class-compliant audio input, *Amalthea Audio*
(stereo, 44.1 kHz, 16-bit): record instrument's mix with any audio software, no driver needed. It carries
the mix before volume keys, like line output. With [USB AUDIO IN](#usb-audio-in) off, which is how it starts, the
port never hosts, so this always works. With it on, a computer or phone is still given the port when the Brick recognises
one, which takes a few seconds. If a phone doesn't see the Brick, switch it off. With it on, the port hosts for FX RACK, LIFEBLOOD's and PLEXUS's capture, RECORDER's
USB DIRECT and OUTBOX 8 as before.

## Brick Pro

Amalthea runs on the TRIMUI Brick Pro (TG4040) as well as the Brick. It is the same app on both: the Pro has the
same processor, screen and audio chip, so everything in this manual works the same way there. Installer
recognises which of the two it is talking to and writes that machine's own system image, built from its own kernel.

Differences:

- **Two sticks.** Left stick is a DJ filter (below). Right stick moves values of the patch in ATTIC,
  GRANOLA, UNIVERSE and VAULT (below). On a GRANOLA CHOWN track they do the same, and **Shift** + left stick plays the pad. In FIREFLIES both
  play the group, and **Shift** + left stick is the filter.
- **Side button**, below volume keys, works ATTIC's PERFORMANCE (below).
- **F1 and F2** are buttons below screen, as on the Brick.
- **USB audio out** works as on the Brick from build 233. Its driver comes with the installer and not with an update over
  Wi-Fi, so a Pro installed before that needs the [install page](install.html) once. Your sessions stay.
- **Guard against a system crash**, from build 246. The driver behind the power chip, part of the stock system, could freeze and
  restart the Pro when a late reply arrived. The guard dismisses such replies. It too comes with the installer alone, so
  after updating over Wi-Fi, use the [install page](install.html) once.

### DJ filter

Push left stick to its rim and turn it, like a knob. Counter-clockwise is a low pass that closes down to about
50 Hz. Clockwise is a band pass that opens into a high pass. The resonance rises as you go deeper either way.

- It starts at neutral, where sound is untouched. Around neutral there is a dead zone of about 30 degrees, so
  the middle is easy to find again.
- A turn and a half goes from neutral to either end. Letting go of the stick leaves the filter where it is.
- Unlocked, it filters the whole output of the appliance.
- **Click left stick** to lock the filter to the part chosen on screen. Only that part is filtered, before its
  sends, so its delay and reverb hear it filtered too. Click again to unlock.

| Appliance | Click locks filter to |
| --- | --- |
| TRACKER | track chosen |
| GRANOLA | track chosen |
| ARSONIST | member chosen |
| ATTIC | module chosen: a source's own sound, or everything leaving a processor |
| PARLIAMENT | seat open, or else seat chosen |

The other appliances have no parts to lock to, so the filter stays on their whole output. Going home or to another
appliance unlocks it.

Small box at top right of screen shows filter's curve while it is away from neutral. When it is locked
the box turns yellow and shows a padlock and the part's name.

The filter is played, not stored: sessions and snapshots do not keep it.

### Right stick

In ATTIC, GRANOLA, UNIVERSE and VAULT the right stick is a modulator turned by hand. Click it to draw its targets, values of the patch
that no modulator moves. Turn it like a knob and they all move together, some up and some down. SHIFT + click lets
them go where they are.

- **ATTIC:** 5 to 20 values of the whole patch. Modulators drawn afterwards keep off them. While it turns, its knob
  is drawn big in the middle of the screen.
- **GRANOLA:** 3 to 10 of the selected track's MOD MATRIX destinations that no LFO moves, so it reaches every
  SOURCE. With FUNC held it works on every track with a SOURCE at once, each with targets of its own. A bar shows how
  far it is turned.
- **UNIVERSE:** 5 to 20 knobs anywhere in the rack that no cable moves, each marked with a white ring.
- **VAULT:** 5 to 20 controls of the panel that MODULATION leaves alone, each in a white frame.
- Unlike DJ filter, targets and turn are part of the sound: snapshots, sessions and undo keep them.

- **FIREFLIES:** left and right go from tick to tone, up and down set how far the group shapes the sound, and the click draws new sounds.
- **PLEXUS:** it is a pedal instead. Up is the expression pedal, left and right a step of SCROLL, and the click keeps the
  take heard.

The other appliances don't use it yet. [ATTIC](attic.html) and [GRANOLA](granola.html) manuals have the details.

### Side button

The button below volume keys works ATTIC's PERFORMANCE. Hold it and PERFORMANCE starts: from then on everything
may change, and holding it again puts ATTIC back as it was when PERFORMANCE began, unsaved changes included. PLAY
stays as you left it. A red frame round the screen says PERFORMANCE is on. Tapped, the button opens its page, where a
tile per channel mutes a speaker by hand, or one of nine modes mutes and unmutes them on its own.

The button does nothing in the other appliances, nor in a PARLIAMENT seat. [ATTIC](attic.html) manual has the
details.

## Appliances

Each appliance has its own manual. [Appliances page](appliances.html) says what each one is.

| Appliance | What it is |
| --- | --- |
| [TRACKER](tracker.html) | Twelve-track generative tracker |
| [FX RACK](fx-rack.html) | Twelve-slot effect rack for M-VAVE FM-1 |
| [LIFEBLOOD](lifeblood.html) | Generated network of effects |
| [RECORDER](recorder.html) | Records, masters and exports takes |
| [HARVESTER](harvester.html) | Finds sounds on the internet for sample archive |
| [GRANOLA](granola.html) | Six-track granular instrument; a track can also take its sound from seventeen other SOURCEs, CHOWN, GARDEN, LYRA, KNOSSOS, METALBOX, CORPUS, LUNA and THRIFTY among them, and SYNTH has VAULT's synthesizers |
| [DRUMATIC](drumatic.html) | Industrial drum machine of up to eight rows, in eight engines, MEKANOS, MORPHINE and THRIFTY among them |
| [ARSONIST](arsonist.html) | Generative band of eight members |
| [ATTIC](attic.html) | Chain of modules (MELT, MINCE, VIBRA and 914 among them) moved by modulators, morphing between snapshots |
| [PLEXUS](plexus.html) | Performance looper for what is played into it, with second player, AUTO |
| [UNIVERSE](universe.html) | Modular system put together on the spot, which plays itself |
| [VAULT](vault.html) | Classic synthesizers, played over MIDI or by their own sequence generator: CS-80, ARP 2600, BIOFIELD, SYNCLAVIER, WAVESTATION, VIRUS C, FS1R, K5000, VCS3, PLIANT, FIZMO, JD-990, ACXEL, GENDYN, LUNA, STEAMPIPE and MASK1 |
| [ORCHESTRA](orchestra.html) | Loop player: up to 64 seats with loops recorded from the other appliances |
| [SEANCE](seance.html) | Electroacoustic pieces, composed and played by the appliance |
| [FIREFLIES](fireflies.html) | One to eight pulses that hear each other: pull them together, let them go or push them apart |
| [PARLIAMENT](parliament.html) | Host: eight seats, each a part of another appliance |

## Bluetooth MIDI

The Brick does MIDI over Bluetooth LE (BLE-MIDI) both ways, and in both roles at once: a phone, tablet or computer
can connect to it, and it can connect to BLE-MIDI controllers.

It is the BLUETOOTH tab of [SETTINGS](#settings): short press of **Bank** on the home screen, or **Dashboard
(Shift + Back) > DEVICE** in Tracker, then **F2**. BLUETOOTH itself is at the top. Under it are two sides, **MIDI** and
**AUDIO**: left / right on that line goes from one to the other. Each has its own SEARCH and lists its own devices. The MIDI
side has SEARCH, devices, then three switches (Enter flips one; Left is OFF, Right is ON):

| Switch | What it does |
| --- | --- |
| BLUETOOTH | Radio. Off by default; setting is kept across restarts. |
| CLOCK OUT | While Tracker plays: MIDI clock (24 a beat), Start and Stop. Not sent while Tracker follows a clock. |
| NOTES OUT | Each track's notes on its own MIDI channel (track 1 on channel 1 .. track 12 on channel 12), with note offs at the end of each gate. |
| FOLLOW CLOCK | Incoming clock sets tempo (header shows it as `EXT`; session keeps its own tempo), and Start, Continue and Stop drive transport. |

- **Connecting to the Brick.** It advertises as **AMALTHEA**. On a Mac: Audio MIDI Setup > MIDI Studio >
  Bluetooth (Bluetooth icon), then Connect. On iOS: Bluetooth MIDI page of your app. Once linked it is
  listed on the page as LINKED, with its name; Enter on it disconnects it. The Brick keeps the same address, so a
  host sees one Brick across restarts.
- **Connecting to a controller.** Press **Enter** on SEARCH, on the MIDI side; BLE-MIDI devices it hears are listed (see
  [Bluetooth speakers and headphones](#bluetooth-speakers-and-headphones) for why searching is on demand). Enter connects (yellow square while linking, green and
  LINKED once connected). The Brick remembers that controller and lists it as PAIRED from then on, there or not.
  Nothing connects by itself, so after a restart choose it from the list, or press SEARCH: a search that hears it
  connects it again. Enter on a linked controller disconnects
  and forgets it.
- **If it drops.** A device that goes by itself is announced on screen (OXI ONE BLE LOST), and its held notes end.
- **Playing in.** Notes from any linked device play selected track's instrument, with velocity, or [VAULT](vault.html)'s synthesizer. In FIREFLIES
  held keys are the group's chord. A note off releases it. All Notes Off and All Sound Off release every held note. Incoming notes are never sent back out.
- **Pairing.** None to do in most cases. A controller that asks for encryption pairs by itself (no code); one that
  asks for a passkey cannot be used, since the Brick has no keypad.

<img src="assets/screens/bluetooth.png" width="1024" height="768" alt="BLUETOOTH tab, MIDI side: SEARCH, three devices, two of them LINKED, then CLOCK OUT" loading="lazy">

## Bluetooth speakers and headphones

The Brick plays to a Bluetooth speaker or pair of headphones, or to two at once (A2DP, SBC at up to 328 kbit/s
each). Each speaker plays two channels, chosen in [SPEAKERS](#speakers) tab. Nothing comes back.

- **Searching.** Nothing is looked for unless you press **Enter** on SEARCH, on the AUDIO side. Search
  lasts 20 s, and only while BLUETOOTH tab is open: it stops when you leave. This is because a search takes radio
  time from speakers playing, and with the tab open a pair could lose up to two thirds of its packets.
- **Choosing one.** Put the speaker in pairing mode and press SEARCH. Speakers and headphones it hears are listed
  with a cone beside the name. Enter on one pairs it and plays to it; its line then
  says PLAYING. Enter again lets it go.
- **Paired list.** Every speaker or controller paired before is listed on its side as PAIRED, by the name it was last
  heard by, whether it is in range or not. So a speaker you already know needs no search: Enter on it connects it.
- **Nothing reconnects by itself**, at start or after a speaker goes. You choose each speaker, and the order you
  choose them in is the order they play in: the first connected is speaker 1, the next speaker 2.
- **Two of one name.** Two speakers that call themselves the same are numbered, SOUNDMATE 1 and SOUNDMATE 2, by
  their addresses. This means a pair keeps its number from one day to the next.
- **Two speakers.** Enter on a second speaker plays to it as well, at the same quality as one. A lone speaker plays
  channels 1 and 2, the Brick's own mix. With two, each takes channels of its own: the first 3 and 4, the second 5
  and 6. This means they are silent until something plays there (ATTIC spreads over them by itself): set both to 1
  and 2 in SPEAKERS tab to hear the whole mix on both, or send tracks to them with each track's OUT. A third
  is refused (TWO SPEAKERS PLAY ALREADY) until you let one go, on the Brick and Brick Pro alike. A speaker chosen
  earlier that is now off or out of reach doesn't count, so a new one takes its place. The two can sound a few tens
  of milliseconds apart, as each speaker buffers on its own. The Brick keeps one address, so a speaker paired once
  knows it again.
- **Brick leads timing.** A TWS pair (two speakers that play as one) asks to lead its link, because it keeps
  time with its other half. Two pairs leading made the Brick follow two schedules at once, and it lost packets even
  with the speakers beside it. So the Brick leads each link from the start. A speaker that won't connect that way
  twice in a row is let lead as before.
- **Stalls.** The Brick keeps about 300 ms of sound queued for the radio. A stall of the radio shorter than that is
  caught up instead of heard as a gap. After one, the speakers can play up to 0.2 s later until the radio catches up.
- **A link that falls behind.** With two pairs, a link can at times carry fewer packets than the music makes, and no
  queue is long enough for that. So when a speaker's queue fills past half, the Brick lowers its SBC bitpool by 4, a
  second apart, down to 24: shorter frames, fewer packets, a little less detail. After 30 s of calm it gives 2 back,
  up to where it started. A step back up that falls behind doubles the wait before the next, up to 5 minutes, so a
  speaker that can't hold more is asked less often. A speaker that connects again starts at its last bitpool.
- **Brick's own speaker** and headphone jack go quiet while a Bluetooth speaker plays one of their channels,
  so the same sound isn't heard twice, 0.2 s apart. They come back when it stops. With ALIGN on (see
  [SPEAKERS](#speakers)) they play on, delayed to meet the speaker.
- **Volume.** Volume keys set Bluetooth level too. USB audio out stays at line level.
- **Why it stopped.** When a speaker refuses or cannot be reached, the reason shows at top of page.
- **Latency.** Bluetooth audio runs about 150 to 250 ms behind the jack, as Bluetooth audio does everywhere: fine for
  listening, not for playing in time with the jack. ALIGN in SPEAKERS tab delays wired outputs by the same
  amount, so wired and Bluetooth speakers play together.

<img src="assets/screens/bluetooth-speaker.png" width="1024" height="768" alt="BLUETOOTH tab, AUDIO side: SEARCH, speaker marked PLAYING and headphones" loading="lazy">

## Speakers

Every appliance's SESSION SETTINGS has a **SPEAKERS** tab. It lists every output there is and the channel each one
plays. Each track then has an **OUT**, the channels it plays on. Together they let one session play over several
speakers, with a track or group of tracks on each. In TRACKER, F1 / F2 on session settings switch between
SESSION and SPEAKERS.

There are 16 channels. Outputs are:

- **BRICK L and R:** jack, or speaker when nothing is plugged in. They are always listed.
- **OUTBOX 1 to 8:** eight outputs of Elektron Outbox 8 on USB-C port, listed while it streams.
  Port only looks for it with [USB AUDIO IN](#usb-audio-in) on.
- **Bluetooth:** left and right output for each speaker, listed by its name while it plays.

In the tab, UP / DOWN choose output, then ALIGN at bottom. LEFT / RIGHT change output's channel: OFF, then
1 to 16. Each output shows its channel in that channel's colour, with its level under it. Several outputs can play
the same channel, and all of them play at once.

An output you haven't set takes a default. BRICK L and R play 1 and 2, and so does a Bluetooth speaker playing alone.
Every other output takes the next free channel from 3: Outbox's outputs first, then speakers in the order
they connected. The first change you make by hand fixes every output where it is, so the others don't move when a
device comes or goes.

**ALIGN.** Bluetooth plays about 0.2 s late. With ALIGN on (50 to 500 ms; it starts at 200), BRICK and
Outbox wait that long, so everything plays together. With ALIGN off (default) wired outputs play at once, and
BRICK goes quiet wherever a Bluetooth speaker plays one of its channels.

**Track's OUT** is a pair (1-2 up to 15-16) or single channel (1 to 16). On a pair, the track's left goes to the
first channel and its right to the second; on a single channel it plays in mono. LEFT / RIGHT offer only OUTs that
some output plays, and 1-2 always. A track whose channels no output plays falls back to 1-2, and its row says PLAYS ON
1-2. Where to find it:

| Appliance | OUT |
| --- | --- |
| TRACKER | Last row of TRACK SETTINGS |
| GRANOLA | MIX tab of TRACK SETTINGS |
| DRUMATIC | MIX tab of ROW SETTINGS |
| ARSONIST | MIX tab of TRACK SETTINGS |
| PARLIAMENT | Foot of each strip in MIXER |
| ORCHESTRA | MIX tab of the seat's settings |
| FIREFLIES | OUT, in MIXER |
| SEANCE | SPEAKERS tab of settings, one for each part, or AUTO |

Each track keeps its share of master DELAY and REVERB on its own channels, by how much it sends, and its tail
stays there after it stops sending. The master compressor, OFF until you switch it on, works on the whole mix and applies the same gain to every
channel, and each channel has its own limiter. With [LIFEBLOOD](lifeblood.html) on, tracks stay on their OUTs, and an effect plays on the
OUT of a track that feeds it. ATTIC has no tracks: it spreads its sound over the lowest channels
any output plays, up to eight.

SPEAKERS settings are saved with the session, and a speaker keeps its channels across sessions. Snapshots and
undo hold each track's OUT. While every track is on 1-2 the appliance plays its stereo mix as before, at no extra
cost.

## Wi-Fi

WI-FI tab of [SETTINGS](#settings) joins one wireless network (WPA / WPA2 personal, or open). Its rows are
WI-FI switch, then FIND UPDATE, then networks. FIND UPDATE shows installed build; **Enter** on it looks for a
newer one now (LOOKING, then UP TO DATE, NO WI-FI or NOT REACHED, or the update dialog). Switch WI-FI on: networks
in range are listed under FIND UPDATE, strongest first, with their signal; secured ones carry a padlock. Enter on a
network opens a keyboard for its password (D-pad moves, Enter types; wide keys switch to capitals or
symbols, add a space, delete, and OK). The card at top shows network, its signal and the Brick's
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
- **RANDOM**: different effect each time it is drawn.

Rhythmic effects follow FM-1's MIDI clock or session tempo and realign on Start. Their sources, licences
and adaptations: [native effects](app/docs/NATIVE-EFFECTS.md), [ported inserts](app/docs/INSERT-PORTS.md),
[effects and references](app/docs/EFFECTS-AND-REFERENCES.md).

## Updating, recovery and going back to stock

- **Update over Wi-Fi:** with Wi-Fi joined, home screen offers each new build (YES / NO). Only builds signed
  by the Amalthea release key are accepted; one that needs a new system asks for the installer.
- **Update from computer:** [install page](https://nzimas.github.io/amalthea/install.html) with Amalthea on
  the home screen. It copies your sessions to computer first.
- **Choosing appliances:** install page asks which appliances to install; home screen shows only those.
  Install again with other ticks to change the choice (the Brick keeps it in `appliances.amalthea`). Ticking
  ARSONIST installs its sounds on SD card (see [Sample packs](arsonist.html#sample-packs)).
- **Sessions on computer:** they live on the Brick in `/mnt/UDISK/tracker-linux` (`session-slots/`,
  `fx-session-slots/`, `lifeblood-session-slots/`, and `studio-session-slots/` for RECORDER). The other appliances have folders of their own,
  named the same way. Installer copies them all (and device and Bluetooth settings) on every update; you can also
  `adb pull /mnt/UDISK/tracker-linux` at any time.
- **Takes:** RECORDER's takes, masters and exports are on SD card, under `AMALTHEA/RECORDER/`, never in
  internal memory. Copy them with USB DRIVE (USB tab of [SETTINGS](#settings), or RECORDER, Shift + Bank) or by reading
  the card in a computer.
- **Older builds:** sessions saved by build 192 or later hold 64 snapshots (or patterns), and TRACKER, LIFEBLOOD
  and PARLIAMENT can't open them in an older build. Older sessions open in the new build as they were, their
  snapshots in first 32 slots.
- **Recovery:** if an installation is interrupted, the Brick's boot manager never boots a half-written system: it
  stays in a RAM recovery shell reachable over USB (ADB). Press Install on install page again to finish it.
- **Stock:** on [install page](https://nzimas.github.io/amalthea/install.html), *Go back to stock system* writes back the stock backup the installer took.
