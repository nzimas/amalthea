#!/usr/bin/env python3
"""Copy SEANCE's packs (assets/seance/packs) to a device's SD card (AMALTHEA/SEANCE), those not there yet or changed.

    python3 tools/seance/install_packs.py [brick|pro]

By USB when connected, else over Wi-Fi. Every file is checked (sha256) on the card before it takes the place of an
older one. Nothing is removed and the app is not restarted: it looks for packs when it starts.
"""
import hashlib
from pathlib import Path
import shlex
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'own/remote'))
import device   # noqa: E402
TARGET = '/mnt/SDCARD/AMALTHEA/SEANCE'


def main():
    if len(sys.argv) > 2 or (len(sys.argv) == 2 and sys.argv[1] not in ('brick', 'pro')):
        sys.exit(__doc__)
    packs = sorted((ROOT / 'assets/seance/packs').glob('*.snd'))
    if not packs:
        sys.exit('no packs in assets/seance/packs')
    to = device.connect(sys.argv[1] if len(sys.argv) == 2 else 'brick')
    print(f'Reached over {to.via}')
    if to.shell('grep -q " /mnt/SDCARD " /proc/mounts && echo yes; true') != 'yes':
        sys.exit('the SD card is not mounted on the device (or it is on the computer as USB DRIVE)')
    there = {}
    for line in to.shell(f'mkdir -p {TARGET} && cd {TARGET} && sha256sum *.snd 2>/dev/null; true', 300).splitlines():
        digest, _, name = line.partition('  ')
        there[name.strip()] = digest
    want = [(p, hashlib.sha256(p.read_bytes()).hexdigest()) for p in packs]
    want = [(p, d) for p, d in want if there.get(p.name) != d]
    need = sum(p.stat().st_size for p, _ in want) // 1024 + 20480
    free = int(to.shell("df -k /mnt/SDCARD | awk 'END{print $4}'"))
    if free < need:
        sys.exit(f'{need // 1024} MB needed on the card, {free // 1024} free')
    for p, digest in want:
        final, coming = shlex.quote(f'{TARGET}/{p.name}'), f'{TARGET}/incoming.part'   # (no .snd: never taken for a pack)
        to.push(str(p), coming)
        if to.shell(f'sha256sum {coming}', 120).split()[0] != digest:
            to.shell(f'rm -f {coming}')
            sys.exit(f'{p.name}: checksum mismatch on the card')
        to.shell(f'mv {coming} {final}')
        print(f'{p.name} copied')
    to.shell('sync; : > /tmp/adbd.log', 120)   # (big pushes fill adbd's log in /tmp)
    print(f'SEANCE: {len(want)} of {len(packs)} packs copied to {TARGET}')


if __name__ == '__main__':
    main()
