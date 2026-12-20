# Bluetooth MIDI and audio

The Brick plays its stereo output to a Bluetooth speaker or headphones (A2DP, from build 139; see
[Audio out](#audio-out-a2dp) below) and does MIDI over Bluetooth LE (BLE-MIDI 1.0) in both roles at once:

- **Peripheral.** It advertises the BLE-MIDI service as `AMALTHEA`. A phone, tablet or
  computer connects to it as to any BLE-MIDI device (macOS: Audio MIDI Setup > MIDI Studio >
  Bluetooth; iOS: the host app's Bluetooth MIDI page).
- **Central.** On the BLUETOOTH page, under MIDI, SEARCH lists the BLE-MIDI devices it finds. Enter connects
  to one and remembers it; the Brick reconnects to it whenever it is seen. Enter on a
  linked device disconnects (and forgets) it.

## What travels

| Direction | Messages | Setting |
|---|---|---|
| In | Note on / off: the selected track's instrument plays (polyphony as the engine plays it) | always, in the tracker |
| In | Clock: the tracker's tempo (header `EXT`); Start / Continue / Stop: the transport | FOLLOW CLOCK |
| Out | Each track's notes on its own channel (1..12), note off at the end of the gate | NOTES OUT |
| Out | Clock (24 a beat), Start, Stop while the tracker plays, not while it follows a clock | CLOCK OUT |

Incoming notes are never sent back out. All Notes Off / All Sound Off (CC 123 / 120) release
the live notes.

## How it runs

- `src/ble_midi.*`: the packet format, the GATT database the Brick serves (GAP name, GATT, the
  MIDI service with its one characteristic and its client configuration) and the GATT client
  that finds a controller's MIDI characteristic and subscribes to it. No radio code; tested in
  `tests/ble_midi_tests.cpp` by playing both sides against each other.
- `src/bluetooth.*`: the radio. The XR829's Bluetooth half sits on `ttyS1`. The stock loader
  (`hciattach -n ttyS1 xradio`) uploads `fw_xr829_bt.bin`, which it opens at a fixed path under
  `/lib/firmware`. The app runs it in a mount namespace of its own in which the firmware folder
  is bind-mounted there, so the read-only root and the system's mounts never change. The loader
  dies with the app (parent-death signal). Everything else is the kernel's own stack (4.9:
  `CONFIG_BT`, LE, SMP), driven through the management socket (power, LE only, static address,
  advertising, discovery, Just Works confirmation) and L2CAP ATT sockets (one per connection).
  No bluetoothd, no D-Bus.
- The loader draws a random public address at every start (the address files it looks for do
  not exist on this root). The app therefore switches BR/EDR off and sets an LE static address
  derived from the Brick's serial number, so hosts see one Brick.
- `src/midi_port.hpp`: lock-free rings between the radio thread and the audio thread. Notes are
  played on the audio thread at the next 32-frame block; the tracker's MIDI out is stamped per
  block with BLE-MIDI timestamps. Transport and tempo go to the UI thread through atomics.
- Files on the Brick: `/mnt/UDISK/amalthea-linux/app/bluetooth/hciattach` and
  `.../bluetooth/firmware/fw_xr829_bt.bin`, copied from the donor image by
  `tools/deploy_brick.py`. Loader output: `/tmp/amalthea-bluetooth.log`.
- `tools/ble_probe.cpp` runs the radio without the appliance and prints links and MIDI.

## Pace

LE links run at 7.5 to 15 ms an exchange, set in the kernel's `conn_min_interval` / `conn_max_interval` (debugfs) at every start.
With the kernel's own 50 to 70 ms it refuses a device that asks for less. OXI One (`OXI ONE BLE`) asks for 7.5 to 15 ms one second
and eleven seconds after linking, then hangs up with reason 0x3b. It also fills every packet with its latest
message, over and over, until it has another (seen with packets of 23 and 185 bytes, encrypted or not): `ble::Repeats` passes
those over.

## Limits

- Build 71 was tested against the protocol (both GATT roles played against each other) and on the
  Brick's radio (power, address, advertising, discovery); a first session with real hosts and
  controllers is still to come. Whether a second computer or phone can connect while one is
  linked depends on the controller re-advertising during a connection; not yet tried.
- No pairing codes: the Brick has no keypad. Devices that demand a passkey are refused; Just
  Works pairing is accepted when a device asks for encryption.

## Audio out (A2DP)

From build 139 the Brick sends its stereo output (the mix that also goes to USB, at the Brick's volume) to a
Bluetooth speaker or pair of headphones, or to two at once (build 158). Only the stereo mix travels; nothing comes back.

- **Choosing it.** On the BLUETOOTH page, under AUDIO, SEARCH lists speakers and headphones found nearby. Put the speaker in pairing mode; ENTER on it pairs (Just Works, or the PIN 0000 for an older one),
  plays to it and remembers it. Its line then says PLAYING. ENTER again lets it go and forgets it.
- **Coming back.** The remembered speaker is reconnected whenever Bluetooth is on and it can be reached (tried every
  15 s), and the Brick answers when the speaker connects to it. The pairing keys are kept in
  `bluetooth-keys.amalthea` beside the Bluetooth settings, and the radio now always has the same public address, so
  a speaker paired once knows the Brick again.
- **The Brick's own speaker** goes quiet while a Bluetooth speaker plays (the jack too), as when a cable is in the
  jack, and comes back when it stops (build 140).
- **Volume.** The Brick's volume keys set the Bluetooth level too: the codec's volume (1.16 dB a step) scales what
  is sent, smoothly, and 0 % is silent (build 140). USB out stays at line level.
- **Two speakers (build 158).** ENTER on a second speaker plays to it as well: both play the whole stereo output,
  each at full quality (the bitpool it asks for, 53 at most, as with one). ENTER on a third shows TWO SPEAKERS PLAY
  ALREADY; let one go first. Both are remembered (`speaker=` twice in `bluetooth.amalthea`) and come back one at a
  time. While one plays and there is room for another, the page still looks for speakers (inquiry), which can break
  the playing speaker's sound up for a moment while the page is shown. The two run in step from the same output, but
  each speaker buffers on its own, so one can sound a few tens of milliseconds behind the other.
- **Why two.** The radio (XR829, Bluetooth 4.1) reaches the processor over a 1.5 Mbaud UART. One SBC stream at bitpool
  53 takes about 28 % of it, so two take about 56 %, which leaves room for MIDI and retransmissions. Three would
  need a lower bitpool and four would not fit (see the study in the project notes).
- **Measuring.** Every 30 s, a speaker that lost packets logs `Bluetooth: speaker N (...): D of T packets dropped so
  far (P playing)` in `/run/amalthea.log`; letting it go logs the total.
- **Why it stopped.** When a speaker refuses or cannot be reached, the reason shows at the top of the page.
- **Latency.** Bluetooth audio runs about 150 to 250 ms behind the jack, as A2DP does everywhere: fine for listening,
  not for playing in time with the jack.

How it runs:

- `src/sbc.*`: the SBC encoder (A2DP's mandatory codec): 44.1 kHz, 16 blocks, 8 subbands, joint stereo, LOUDNESS
  allocation, bitpool 53 (328 kbit/s) or less if the speaker asks. `tests/sbc_tests.cpp` decodes its output with
  ffmpeg's own SBC decoder: SNR 37 dB at bitpool 53, the codec's 73-sample delay.
- `src/a2dp.*`: AVDTP signalling in both roles (the Brick discovers the speaker's SBC sink, configures, opens and starts
  it; or answers a speaker that connects and asks), the RTP media packets, and an SDP server answering for the one
  record the Brick has, an A2DP source (speakers that look for it before connecting find it). Tested against a speaker
  played in `tests/a2dp_tests.cpp`.
- `src/bluetooth.*`: BR/EDR is switched on beside LE, with secure simple pairing. Inquiry (speakers have Class of
  Device audio / video) runs only while the page is shown and fewer than two speakers are there. Link keys are loaded through the
  management socket and kept on `New Link Key`. L2CAP channels: AVDTP signalling and media on PSM 25, SDP on PSM 1.
  The audio thread pushes every block into a lock-free ring (`BluetoothAudio`, only while a speaker plays) with a reader
  for each speaker (the slower decides the room left; a second starts where the first is); the radio thread encodes
  each speaker's whole packets as they fill, never more than a quarter second behind. A packet the radio cannot take
  at once is dropped, not queued, so the delay never grows.
- **The address.** The stock loader reads the public address from `/etc/bluetooth/xr_bt.conf` (six hex numbers) and
  otherwise draws a random one at every start. The app writes the Brick's own address, from its serial number, to
  `.../bluetooth/etc/bluetooth/xr_bt.conf` and mounts that folder over `/etc` in the loader's namespace. LE uses the same
  public address now that BR/EDR is on, so MIDI hosts paired before build 139 see a new address once.
- `tools/ble_probe --speaker AA:BB:CC:DD:EE:FF[,11:22:33:44:55:66]` plays a test tone (A 440 on the left, E 660 on the right, a second
  each) to a speaker without the appliance; `--scan` lists speakers too.
