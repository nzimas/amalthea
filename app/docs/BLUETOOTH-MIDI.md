# Bluetooth MIDI

The Brick does MIDI over Bluetooth LE (BLE-MIDI 1.0) in both roles at once:

- **Peripheral.** It advertises the BLE-MIDI service as `AMALTHEA`. A phone, tablet or
  computer connects to it as to any BLE-MIDI device (macOS: Audio MIDI Setup > MIDI Studio >
  Bluetooth; iOS: the host app's Bluetooth MIDI page).
- **Central.** On the BLUETOOTH page it lists the BLE-MIDI devices it finds. Enter connects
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

## Limits

- Build 71 was tested against the protocol (both GATT roles played against each other) and on the
  Brick's radio (power, address, advertising, discovery); a first session with real hosts and
  controllers is still to come. Whether a second computer or phone can connect while one is
  linked depends on the controller re-advertising during a connection; not yet tried.
- No pairing codes: the Brick has no keypad. Devices that demand a passkey are refused; Just
  Works pairing is accepted when a device asks for encryption.
