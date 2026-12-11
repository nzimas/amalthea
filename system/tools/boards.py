"""The boards Amalthea Linux is built for. One appliance binary runs on all of them; each
board's image keeps that board's own vendor kernel, matched modules and BSP helpers.

BOARD (environment) picks the board: tg3040 (TRIMUI Brick, the default) or tg4040
(TRIMUI Brick Pro). The TG3040's paths are the original ones, so its images are unchanged.
"""
import os
from pathlib import Path

ROOT = Path(os.environ.get('AMALTHEA_LINUX_ROOT', '/work'))
BOARDS = {
    'tg3040': {'cpu': 'TG3040', 'donor': 'donor', 'build': 'build', 'images': 'images',
               'boot_bytes': 15728640, 'root_bytes': 524288000},
    # The Brick Pro: the same A133 board with two analogue sticks, a newer TrimUI kernel
    # (#913) and larger boot (24 MiB) and root (560 MiB) partitions.
    'tg4040': {'cpu': 'TG4040', 'donor': 'donor-tg4040', 'build': 'build-tg4040', 'images': 'images-tg4040',
               'boot_bytes': 25165824, 'root_bytes': 587202560},
}
NAME = os.environ.get('BOARD', 'tg3040')
BOARD = BOARDS[NAME]
DONOR = ROOT/BOARD['donor']
BUILD = ROOT/BOARD['build']
IMAGES = ROOT/BOARD['images']
SHARED = ROOT/'build'   # BusyBox is the same on every board


def substitute(text):
    """Board values in the system sources: @BOARD@, @board@, @ROOT_BYTES@."""
    return (text.replace('@BOARD@', BOARD['cpu']).replace('@board@', NAME)
            .replace('@ROOT_BYTES@', str(BOARD['root_bytes'])))
