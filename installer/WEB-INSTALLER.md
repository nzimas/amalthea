# The installer

`docs/install.html` (source `site/install.html`, script `docs/js/web-install.js`, built by `tools/make_site.py`)
installs, updates and removes Amalthea from Chrome or Edge over WebUSB. It is the only installer.

- The user downloads `amalthea-<build>-installer.zip` from the latest release and drops it on the page; the page
  unzips `payload/` in memory and checks `SHA256SUMS`. (GitHub's release storage sends no CORS header, so the page
  cannot fetch the archive itself; it links it, from the API's release metadata.)
- It pushes `payload/*` to `/mnt/UDISK/amalthea-install` and runs `busybox sh amalthea-device.sh probe|backup|
  stage|arm|retry-install|restore-prepare|restore-write`, reading the `LOG` and `RESULT=` lines. Every command goes
  through the `shell:` service (the stock adbd refuses `exec:`).
- Backups are written with the File System Access API into a folder the user picks: `backup-<serial>/` (hashed
  while it streams, then checked against the Brick's `SHA256SUMS`) and `sessions-<serial>-<date>/`.
- The appliances (build 158): the page asks which to install and writes their ids, one a line, to
  `/mnt/UDISK/tracker-linux/appliances.amalthea` (the app's `/data/amalthea`); the home screen shows only those.
- ARSONIST's sounds: when ARSONIST is ticked, `amalthea-device.sh card` mounts the SD card (if it is not) and reports
  the `PACKS.stamp` there (the first 16 hex digits of the SHA-256 of the sounds' `SHA256SUMS`). If the Brick lacks the
  sounds and none were dropped, the page stops before changing anything. The sounds archive (`arsonist-sounds-N.zip`,
  a release of its own, tag `arsonist-sounds-N`) is a stored zip: the page reads its central directory and streams
  each pack straight from the file (`File.slice`) to `AMALTHEA/ARSONIST/NAME.next`, so 1.9 GB never sits in memory;
  `packs-commit` checks every `.next` against `SHA256SUMS` on the Brick, then puts them in place. When the card is
  short of room, the old packs go first.
- After a reboot the page waits for the Brick to come back in `navigator.usb.getDevices()`; if it does not, it asks
  for one click to choose it again.
- The page shows phases, one bar and one status line; the full log is behind *Show log* (with *Copy log* for an
  issue report).
- Library: Tango (ya-webadb) 2.6.4 + fflate 0.8.2 + @noble/hashes 2.0.1, pinned in `tools/webadb/`, bundled into
  `docs/js/vendor/webadb.js` by `tools/make_webadb.sh`.

Tested on a real Brick (update from Amalthea, macOS, December 2026), and by `installer/tests/web/run.sh`: the page
in headless Chrome against a simulated Brick (Docker) and `fake_adbd.py`, an emulation of the stock firmware's
old adbd (`?sim=ws://…`). Scenarios: install from stock, update, restore from the computer's backup, interrupted
root write + retry, low battery refused.
