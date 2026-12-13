#!/usr/bin/env python3
"""Copy GONG's responses to a Brick's SD card (AMALTHEA/GONG), the ones not there yet.

The 36 responses measured from Gong Amp (pitch x pillow x Dynamic x microphone, stereo float32 at 44.1 kHz, 164 MB)
and Chain 1's loop (chain-loop.f32), from the research kit outside this repository. Never in the repository or a
public build; without them GONG passes its input and says NO GONG FILES.

    python3 -I tools/gong_install.py [brick|pro] [path to gongamp-dsp-research]

Each file is checked (sha256) on the card and pushed only when it differs. The app is not restarted: a GONG built
after the copy finds them (one built before keeps passing its input until it is drawn or added again).
"""
import hashlib
import json
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
DEVICES = {'brick': '<adb-serial>', 'pro': '<adb-serial-pro>'}
SERIAL = DEVICES[sys.argv[1] if len(sys.argv) > 1 else 'brick']
KIT = Path(sys.argv[2]) if len(sys.argv) > 2 else ROOT.parent / 'gongamp-dsp-research'
TARGET = '/mnt/SDCARD/AMALTHEA/GONG'


def shell(command):
    return subprocess.check_output(['adb', '-s', SERIAL, 'shell', command], text=True, timeout=120).replace('\r', '').strip()


def main():
    kernels = KIT / 'reference/prepared-kernels'
    index = json.loads((kernels / 'index.json').read_text())
    files = [(kernels / k['file'], k['file'], k.get('sha256')) for k in index]
    files.append((KIT / 'reference/embedded-audio/chain-loop.f32', 'chain-loop.f32', None))
    missing = [str(p) for p, _, _ in files if not p.is_file()]
    if missing:
        sys.exit('missing in the research kit: ' + ', '.join(missing))
    if not shell('grep -q " /mnt/SDCARD " /proc/mounts && echo yes; true'):
        sys.exit('the SD card is not mounted on the Brick (or it is on the computer as USB DRIVE)')
    there = {}
    for line in shell(f'mkdir -p {TARGET} && cd {TARGET} && sha256sum *.f32 2>/dev/null; true').splitlines():
        parts = line.split()
        if len(parts) == 2:
            there[parts[1]] = parts[0]
    pushed = 0
    for path, name, listed in files:
        digest = hashlib.sha256(path.read_bytes()).hexdigest()
        if listed and listed != digest:
            sys.exit(f'{name}: not the file the research kit lists (sha256)')
        if there.get(name) == digest:
            continue
        target = f'{TARGET}/{name}'
        subprocess.check_call(['adb', '-s', SERIAL, 'push', str(path), target + '.next'], stdout=subprocess.DEVNULL)
        assert shell(f'sha256sum {target}.next').split()[0] == digest, f'{name}: checksum mismatch on the card'
        assert 'OK' in shell(f'mv {target}.next {target} && echo OK')
        pushed += 1
        print(f'{name} copied')
    shell('sync; : > /tmp/adbd.log')   # (big pushes fill adbd's log in /tmp)
    print(f'GONG: {pushed} of {len(files)} files copied to {TARGET}')


if __name__ == '__main__':
    main()
