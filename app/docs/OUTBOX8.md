# OUTBOX 8

Elektron's Outbox 8 as the Brick's eight-output interface. The platform layer is `src/outbox.{hpp,cpp}`
(any appliance can use it), GRANOLA routes to it in detail, and LIFEBLOOD inside GRANOLA spreads its
network over six of its outputs. Tests: `tests/outbox_tests.cpp`.

## The unit

Studied on the owner's unit on 2 December 2026 (connected to the Mac), with Elektron's manual
(OS 1.00E, DOC10103enB) and its setup web app (app.elektron.se/outbox8, v1.01):

- Eight 1/4" TRS outputs, impedance-balanced and **DC-coupled**, +13 dBu peak for audio or ±5 V
  for CV, chosen per output. No inputs, no headphones, no controls on the unit.
- Two roles on its USB DATA port. As a **USB device** (LED blue) it is a class-compliant interface:
  USB VID 0x1935 PID 0x1003, USB 2.0 high speed, one 8-channel output stream, **48 kHz only, 32-bit**,
  and a USB MIDI port. As a **USB host** (LED white) it hosts another class-compliant device (an
  Elektron box) and routes that device's channels.
- As a device it plays its stored "Computer/Host" profile. The owner's unit has the factory one:
  eight audio outputs, no stereo pairs, output k playing USB channel k.
- Its firmware is a SysEx stream whose payload is encrypted. The web app installs it.

  | | Version |
  |---|---|
  | On the owner's unit | OS 1.00E (release 18) |
  | Latest on Elektron's server | 1.00F (release 19) |

The Brick hosts the Outbox, so the Outbox runs as a device. That way the Brick drives all eight
outputs directly and can read the unit's setup.

### Setup protocol (from the web app; checked against the unit)

Messages have the form `F0 00 20 3C 17 00 <command> <payload> F7`:

- The payload uses Elektron's 7-bit packing: each group of seven bytes is led by a byte holding their
  top bits, the first byte's in bit 6.
- A reply's command is the request's + 0x40. Its status byte (0 for OK) comes first, then the payload.

The Brick sends only the two read-only requests:

- **HANDSHAKE (0x06)**, payload `BONJOUR\0`. The reply is JSON, for example
  `{"version": "1.00E", "release": "0018", "slots":[1]}`.
- **REQUEST_CONFIG (0x04)**, payload one slot number. The reply is the profile record, 304 bytes:

  | Offset | Contents |
  |---|---|
  | 0 | Version |
  | 1 | Name (32 bytes) |
  | 33 | VID, PID |
  | 37 | Number of audio outputs |
  | 38 | Stereo pairs |
  | 39 | Number of channels |
  | 40 | 8 × u64 routing masks |
  | 104 | 8 × 22-byte CV blocks |
  | 280 | 8 × u16 volumes |
  | 296 | 4 × balances |

  A slot that doesn't exist answers with status 0x10, "Failed to read".

The write commands (WRITE_CONFIG, FORGET, RESET, the parameter writes) are never sent: the Brick
doesn't write to the Outbox's flash.

## The platform layer

- **Detection.** OutboxOut looks for an ALSA card whose `usbid` starts with `1935:` and whose name
  says Outbox. It opens it at 8 channels, 48 kHz, S32_LE (falling back to 24-bit, then 16-bit), with
  256-frame periods.
- **Identification.** On the Outbox's MIDI port it sends the handshake and requests each profile.
  It shows the OS version, or what the profile does to the outputs (for example `OUT 7-8 ARE CV`,
  `OUT 3 ROUTED ELSEWHERE`, `STEREO PAIRS SET`), which the owner then fixes in Elektron's web app.
- **Clocks.** Appliances render at 44.1 kHz on the codec's clock; the Outbox plays at 48 kHz on its
  own. A DriftBridge converts between them:
  - It holds 2048 input frames (46 ms) and reads them through the 32-tap Kaiser sinc that FX RACK
    uses for its USB input, with the passband ending at 20.3 kHz.
  - The same fill-level loop as USB audio out corrects the drift.
  - Tested: a 1 kHz tone stays at 999.98 Hz with its level within 0.01%; the loop learns a 300 ppm
    clock offset with no underruns.
- **Safety.** The outputs are DC-coupled, so every channel passes a 4 Hz high-pass on its way out.
  Every source also has its own limiter at -1 dBFS.
- **The port.** An appliance that offers the Outbox calls `want(true)`; today that is GRANOLA and standalone ATTIC.
  - The bottom port then turns host and powers the Outbox once no computer has been attached for
    three seconds. This is the same `BrickUsbRole` that FX RACK uses for the FM1.
  - Leaving the appliance returns the port to device mode.
  - While the Outbox is streaming, any other appliance's mix plays on OUT 1-2.
- **Diagnostics.** `/tmp/amalthea-outbox.log` records each open, its format, the handshake, the
  profile and every close. It lasts until reboot, so it can be read once the laptop is back.

The Brick has a single USB port. FX RACK and standalone LIFEBLOOD use it for the FM1, so the Outbox
is offered only inside GRANOLA and ATTIC (owner's decision, 2 December 2026). The only clean way to have both
would be a powered hub with the FM1 and the Outbox on it, which hasn't been tried on the Brick.

## In ATTIC

ATTIC plays one channel a lit speaker. On SETTINGS (ENTER), with an OUTBOX 8 connected, PREV/NEXT TRACK step to an
**OUTBOX** tab: eight rows, OUT 1 .. OUT 8. UP/DOWN pick an output and LEFT/RIGHT set whether a speaker is on it. Each row
shows the channel it plays (CH n, in that channel's colour) or OFF, and a meter. At least one speaker stays on.

- The choice is the device's (`DeviceSettings::outboxSpeakers`, a bit an output, settings file version 5), not the
  session's: the speakers are the room's.
- ATTIC's bus is as wide as the speakers lit (1 .. 8 channels). Channel k plays the k-th lit output. With OUT 1, 3 and 4
  lit, ATTIC runs on three channels, on those three outputs.
- Changing the speakers redraws every module's ROUTING (docs/ATTIC.md, Build 182) onto the speakers there are.
- The jack (OUT 1-2) folds the channels as before: odd channels left, even right, scaled min(1, 0.7·√(8/C)); a single
  channel plays both sides.

## In GRANOLA

SESSION SETTINGS gets a fifth tab, **OUTBOX**, shown only while an Outbox is streaming.

- Each row is a source: the six tracks and the MIX. (Until build 111 the DELAY and REVERB returns had
  rows of their own; now every destination carries its own effects, below.)
- Each row shows the eight outputs, with the ones it goes to lit and showing their level.
- LEFT / RIGHT step the row's destination: OFF, one output 1–8 (left and right summed at -3 dB, so a
  centred source keeps its level), or a pair 1-2, 3-4, 5-6, 7-8.
- The default sends the tracks to OUT 1–6, with the MIX off: OUT 7-8 are free.
- The routing is saved with the session as a line `outbox ...` (nine values; the two that routed the
  returns are written 0 and ignored on loading). Older sessions load the default.
- The bottom line shows the Outbox's OS, or its profile warning.

Where each source is taken from:

- **Tracks** are taken after their whole chain (grains, BODY, TONE, filter, LEVEL and PAN) at the
  mix's level.
- **Every output carries the master effects** (build 112), with nothing run twice: one DELAY, one
  REVERB and one COMPRESSOR serve the mix and all eight outputs.
  - The COMPRESSOR's gain, worked out on the mix sample by sample, is applied to every track on its
    way to its output, so each output is compressed exactly as its part of the mix is.
  - The DELAY and REVERB return is shared out among the tracks, each getting the part its own sends
    feed. A track with its sends at 0 carries no wet; two tracks sending alike share it evenly. The
    shares always add up to the mix's own return.
  - A track's part is held for as long as the effect's tail rings (from the DELAY's time and feedback,
    the REVERB's decay), so after a track stops sending its tail stays on its output and fades there.
  - Every output a track goes to gets its share, whatever the destination (one output or a pair).
    No output is given to the returns themselves.
  - Six tracks on six outputs, every send on, the whole of GRANOLA's audio with the eight outputs:
    997 µs a block on the Brick (17 % of the 5.8 ms block, measured with the app running beside it);
    on the Mac 49 µs, against 137 µs with an effect chain per output.
- **The MIX** is the finished stereo mix with the master effects, compressed and limited.
- The Brick's own jack keeps playing the full mix throughout.

## LIFEBLOOD inside GRANOLA: the second layer

LIFEBLOOD's single OUT is split into six **lanes**. Each vessel into OUT drains into one lane, and the
lanes always sum to OUT; in a test the difference was 3e-8. GRANOLA sends lane k wherever track k is
routed. So:

- **Bypassed** (PLAY), lane k is track k: the OUTBOX tab's routing as it stands.
- **On**, each lane is part dry and part wet, by MIX:
  - the dry part is lane k's own track;
  - the wet part is whatever the network drains into lane k, after the network's loudness match.
- A track passing **straight** to OUT keeps its own lane.
- Every other vessel into OUT draws its lane at random, among the lanes whose track goes somewhere.
  When the network grows (X) and when it rewires (A), the lanes are drawn again. When angiogenesis
  sprouts a new vessel into OUT, that vessel draws its own. Y (new parameters) keeps them.
- The mastering EQ and compressor, and the output limiter, stay on the stereo mix. The lanes are
  stems taken before them.

With an Outbox connected, the field draws OUT as six ports down the right edge. Each port is named
for its destination ("3", "7-8", "OFF" dimmed), and each vessel ends at its own port. The lanes are
saved with the network: LIFEBLOOD sessions are now AMLB4, with the lanes in a trailer after the
snapshots, so AMLB1–3 files still load.

## Testing on the Brick

1. Power the Outbox from its USB POWER port; the Brick can also power it.
2. Open GRANOLA with nothing on the Brick's port (unplug the laptop).
3. After three seconds the port turns host. Then connect the Outbox's USB DATA port to the Brick.
4. The Outbox's LED turns **blue**: the Brick is hosting it.
5. "OUTBOX 8 CONNECTED" appears, and the OUTBOX tab appears in SESSION SETTINGS.

### Why the port is SOURCE only while hosting the Outbox (build 100)

First test on the Brick, build 98, 2 December 2026: the Outbox, powered from the laptop, stayed
**green and breathing** with the Brick on its DATA port. That is the Outbox in host mode waiting for
a device; nothing enumerated. The cause:

- The Brick's controller had switched to host, but its USB-C CC pins (AXP2202, register `0xE3`)
  stayed dual-role, preferring sink (`0x13`).
- The powered Outbox is dual-role too, so it took the source role and with it the host role.
- Both ends were hosts.

The AXP717 datasheet, which the AXP2202 matches, gives `0xE3` bits 1:0 as 00 disable, 01 SINK,
10 SOURCE, 11 DRP; bit 4 is "DRP prefers SNK" and bit 5 "DRP prefers SRC". So:

- Once OutboxOut's port has turned host, it sets the CC mode to **SOURCE only** (`0x12`). The Outbox
  can then only be the sink, and so the USB device, exactly as with the laptop (blue LED).
- Leaving GRANOLA returns the port to device mode, and the CC mode to sink (`0x11`).
- FX RACK hosting the FM1 is unchanged: dual-role.

A computer plugged in while GRANOLA hosts the port becomes the Brick's sink but never enumerates,
since it won't act as a USB device. When a sink has been attached for four seconds with nothing
enumerated, the Brick returns the port to device mode, so the computer hosts it again (adb comes
back). It won't retake the host role for 30 seconds, or until that computer has connected and gone.
Build 98 lacked this: a Brick left in GRANOLA stayed host and the laptop couldn't see it until GRANOLA
was left.

The port turns host only when nothing is attached. If the Outbox is plugged in first, it hosts the
Brick and the port never turns host: unplug it, wait three seconds in GRANOLA, plug it in again.
