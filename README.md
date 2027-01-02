<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/assets/logo-dark.svg">
  <img src="docs/assets/logo-light.svg" alt="Amalthea Studio" width="460">
</picture>

# Amalthea

**Turn your TrimUI Brick into multiple instruments.**

Amalthea Studio replaces the Brick's operating system. It is a minimal distribution built for one purpose:
platform for musical appliances, running them with lowest latency and steadiest audio the hardware allows.

**Website, manual and installation guide: <https://nzimas.github.io/amalthea/>**

State: **build 246**. Each build is described in [CHANGELOG.md](CHANGELOG.md).

## Platform for instruments

Amalthea is built to host a growing fleet of instruments. Underneath all of them sit the same resources:

- **Synthesis engines**: VAP, PERC, CHIP, FIBER, HIVE, OP4, ANIMA, RUSSOLO, BAY AREA, RESURGENT, CALIGULA,
  FM DRUM, OBRADOR, RINGS and PLAITS.
- **Effects**: more than seventy inserts (drives and destruction, filters, delays, reverbs, granular, resonators,
  cuts and repeats, spectral effects, vocoders), with values in real units.
- **Generators** that draw melodies, rhythms, sounds, effects and their parameters at random, at the density you set.
- **Master chain**: ABRASION, CORROSION, MODULATION, compressor, delay and reverb.
- **Session banks**, saved and loaded only when you do it.
- **Audio and USB stack**: low-latency ALSA output, hosting an M-VAVE FM-1's multitrack audio and MIDI clock,
  and class-compliant USB audio out.

Each instrument puts them to a different use: one sequences the engines, another runs effects over external
audio, another grows networks of effects. New instruments arrive with new builds, and the installer adds them in
place.

### On the platform today

The platform is AMALTHEA STUDIO; each instrument has a card on its home screen:

- **TRACKER** — 12-track generative tracker. Each track has six independently clocked columns (NOTE, INST,
  MOD1, MOD2, FX1, FX2), its own length, clock and one of 19 playback directions, a condition for every parameter of
  a step, per-step effects, random redraws and its own twenty-one sounds from synthesis engines. PERFORMANCE mode
  plays effect chains and LFOs over the pattern without changing it. Every column can be drawn at random (or euclidean) at the density you choose;
  melodies follow 38 scales. 32 patterns per session, 64 sessions.
- **FX RACK** — twelve-slot effect rack for multitrack USB audio of an M-VAVE FM-1 (running Bigorna, Tonitor,
  Lilliput or Norilsk): the Brick hosts the FM-1 over USB, takes its separate tracks and passes each through two
  insert slots, each slot with its own 16-step parameter sequencer, clocked by the FM-1's MIDI clock.
- **LIFEBLOOD** — the FM-1's tracks sent through a generated network of effects, drawn as a living vascular
  field: nodes, vessels and corpuscles flowing from IN to OUT. Networks grow from recipes, rewire on demand and
  keep mutating on their own (angiogenesis). A mastering stage (10-band EQ into a bus compressor) has
  profiles for power noise, rhythmic noise, industrial techno, dark synthwave, dark ambient and acousmatic work.
- **RECORDER** — records what the other instruments play (Shift + A from TRACKER, FX RACK or LIFEBLOOD), the mix
  and each track's stem, to the SD card; measures each take and masters it from that evidence; mixes and exports
  stems. The card opens on a computer as a USB drive. See [app/docs/STUDIO.md](app/docs/STUDIO.md).
- **HARVESTER**: finds sound on the open internet, cuts out parts worth having and keeps them on the card.
- **GRANOLA**: up to six granular tracks; a track can also take its sound from seventeen other sources, one of which breeds instruments out of your samples, and from VAULT's synthesizers.
- **DRUMATIC**: industrial drum machine of up to eight rows, in eight engines.
- **ARSONIST**: generative band of eight members.
- **ATTIC**: chain of modules that make and transform sound, moved by modulators.
- **PLEXUS**: performance looper with a second player, AUTO.
- **UNIVERSE**: modular system put together on the spot, from 646 recipes, which plays itself.
- **VAULT**: classic synthesizers recreated, played over MIDI or by their own sequence generator. Yamaha's CS-80, ARP 2600 with its patch cables, BIOFIELD with its wavetables, New England Digital's Synclavier, Korg's Wavestation, Access's Virus C, Yamaha's FS1R, Kawai's K5000, EMS's VCS3, Ensoniq's Fizmo, Roland's JD-990, Technos Acxel, GENDYN after Iannis Xenakis, Neutral Labs' Luna, Erica Synths' Steampipe and Kodamo's MASK1, and PLIANT, our own. Wavestation, Virus C, Fizmo and JD-990 need the original ROMs, which aren't included: [the manual](https://nzimas.github.io/amalthea/vault.html) says which files and where they go.
- **ORCHESTRA**: loop player for live performance. Up to 64 seats, each with a loop recorded from another appliance.
- **FIREFLIES**: one to eight pulses that hear each other. Where they stand decides rhythm and sound.
- **SEANCE**: electroacoustic pieces in 266 forms, composed and played by the appliance.
- **PARLIAMENT**: host with eight seats, each a part of another appliance.

Each one has its own manual on [the website](https://nzimas.github.io/amalthea/appliances.html).

While its USB port is not hosting an FM-1, the Brick is also a class-compliant USB audio input: plug it into
computer or phone and record its stereo output without drivers.

**Bluetooth MIDI**, both ways: phones, tablets and computers connect to the Brick (it advertises as AMALTHEA), and
the Brick connects to BLE-MIDI controllers, at the same time. Notes in play the selected track, or VAULT's synthesizer; each track's notes
go out on its own channel, with clock, Start and Stop; the Tracker can follow an incoming clock. See
[app/docs/BLUETOOTH-MIDI.md](app/docs/BLUETOOTH-MIDI.md).

## Why a whole operating system

The stock firmware is a general-purpose gaming system: frontend, service manager, networking, Bluetooth,
overlay filesystem and dozens of background processes, all competing with an audio engine that must deliver
a block every 5.8 milliseconds. We went for the greatest optimisation possible, and that meant owning the whole
userspace:

- **BusyBox init, built from source**, read-only root of about 13 MB, dedicated supervisor and nothing
  else running: no procd, no ubus, no network stack, no SD-card hooks.
- **Only what the hardware needs is kept from the stock firmware**: board's Linux 4.9 kernel (unchanged),
  kernel modules and three small board helpers (gamepad input, power and volume keys, board settings),
  individually listed and hashed. See [VENDOR-COMPONENTS](installer/VENDOR-COMPONENTS.txt).
- **Custom boot manager and RAM recovery** in boot image: it verifies images by SHA-256 before they are
  written, writes root partition only from RAM, and falls back to a USB (ADB) recovery shell instead of a
  half-written system.
- **Audio first**: CPU performance governor while instruments run, real-time scheduling for USB capture,
  playback and the DSP workers spread over cores, and codec configuration verified on the hardware.

## Installing

**<https://nzimas.github.io/amalthea/install.html>**, in Chrome or Edge on a computer: download the build, drop it
on the page, connect the Brick and press Install. At your own risk.

The page saves the stock system to your computer first (keep that folder: it is how you go back to stock), and
the same page updates Amalthea and puts the stock system back. Once Amalthea runs with Wi-Fi joined, the Brick
offers each new build itself.

Only the boot partition (p4) and the root partition (p5) are written. Bootloader, partition table,
stock settings partition, internal data partition, SD card and your files on them are left alone.

## Using it

The [manual](MANUAL.md) (also [on the website](https://nzimas.github.io/amalthea/manual.html)) covers every
control of every instrument. Essentials:

| Button | Everywhere |
| --- | --- |
| Cross | Move |
| Start (bottom right) | Enter: open, begin and commit an edit |
| Menu (bottom left) | Play / stop |
| L1 / R1 | Shift / FUNC |
| L2 / R2 | Back / Home of current appliance |
| X | Draw at random (tap for options, hold to draw) |
| FUNC, then Shift, both held | Leave the appliance (with save prompt) |
| Power, held 0.8 s | Power-off prompt |

Every start is **blank and stopped**. Nothing is saved or recalled behind your back: sessions are saved and
loaded only when you do it, from bank pages.

## Repository

| Folder | What |
| --- | --- |
| [app/](app) | Amalthea appliance (Tracker, FX RACK, LIFEBLOOD, RECORDER): C++17 and C, no UI framework, renders straight to framebuffer and ALSA. Also builds for macOS as a simulator. |
| [system/](system) | Amalthea Linux: boot manager and RAM installer (initramfs), root filesystem scripts, and tools that assemble root from empty directory and pack boot image. |
| [installer/](installer) | Device-side script the browser installer runs, and installer's tests (simulated Brick). |
| [docs/](docs) | Website (GitHub Pages), generated by `tools/make_site.py` from `site/`, `MANUAL.md` and `CHANGELOG.md`. |
| [tools/](tools) | Release tooling: `sync_sources.sh`, `make_release.sh`, `make_update.sh`, `make_site.py`. |

### Building from source

The appliance builds natively on macOS (Apple Silicon) as a simulator, and for the Brick in an Ubuntu 20.04
AArch64 container:

```sh
cd app
cmake -S . -B build/mac -DCMAKE_BUILD_TYPE=Release && cmake --build build/mac -j8   # simulator and tests
sh tools/build_brick.sh                                                            # Brick binary + tests (Docker)
```

System images are assembled in a container from the BusyBox source (checksum-pinned in
`system/sources.lock.json`), appliance binary and retained board files. The board files and the kernel
come from your own stock backup, the one the installer saves; no vendor file is needed from anywhere else:

```sh
cd system
mkdir -p build && cp ../installer/backup-<serial>/stock-boot.img build/boot.img     # the kernel is taken from it
docker build -t amalthea-linux-build:ubuntu20 .                                    # needs app's amalthea-build:ubuntu20
docker run --rm -v "$PWD:/work" -v "$PWD/../installer/backup-<serial>:/backup:ro" amalthea-linux-build:ubuntu20 \
  sh -c 'debugfs -R "rdump / /work/donor" /backup/stock-rootfs.img'                # the stock root, read-only source
docker run --rm -v "$PWD:/work" -v "$PWD/../app:/app:ro" amalthea-linux-build:ubuntu20 sh -c \
  "sh tools/build_busybox.sh && python3 tools/assemble.py && python3 tools/make_images.py && python3 tools/validate_images.py"
```

See [system/README.md](system/README.md) for what each step checks, and `tools/make_release.sh` for installer
archive.

## Licence

Amalthea is free software under the [GNU GPL v3](LICENSE). It contains ports of, and code from, many open-source
projects; each is credited in its source file and in [app/docs/EFFECTS-AND-REFERENCES.md](app/docs/EFFECTS-AND-REFERENCES.md),
[app/docs/NATIVE-EFFECTS.md](app/docs/NATIVE-EFFECTS.md), [app/docs/INSERT-PORTS.md](app/docs/INSERT-PORTS.md) and
[app/docs/ENGINE-PORTS.md](app/docs/ENGINE-PORTS.md). Vendor components in the images are listed in
[installer/VENDOR-COMPONENTS.txt](installer/VENDOR-COMPONENTS.txt); they remain the property of their owners.
TRIMUI and Brick are trademarks of their owner; this project is not affiliated with or endorsed by TRIMUI.

Developed by [Nuno Zimas](https://nunozimas.com).
