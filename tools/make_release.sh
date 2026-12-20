#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# Assemble the installer archive for a GitHub release:
#   build/amalthea-<build>-installer.zip   (payload/ for docs/install.html, with README, licence and vendor notes)
# Inputs (built in the development trees; see app/README.md and system/README.md):
#   APP_BUILD  ../amalthea/build                 brick/amalthea, uac2_gadget/uac2mod/usb_f_uac2.ko,
#                                                uac2_gadget/i2cmod/i2c_guard.ko (Brick Pro)
#   SYS        ../amalthea-linux                 images/amalthea-boot.img, images/amalthea-rootfs.img, build/busybox,
#                                                donor/usr/bin/hciattach, donor/lib/firmware/fw_xr829_bt.bin (Bluetooth)
#   BOARD      tg3040 (TRIMUI Brick, default) or tg4040 (Brick Pro): images-tg4040/ and donor-tg4040/, its own
#              vendor files. The USB audio module is the same for both (app/tools/uac2_gadget/kernel_compare.py).
#              payload/BOARD names it.
set -eu
HERE=$(cd "$(dirname "$0")/.." && pwd)
APP_BUILD=${APP_BUILD:-$HERE/../amalthea/build}
SYS=${SYS:-$HERE/../amalthea-linux}
BUILD=$(cat "$HERE/app/BUILD_NUMBER")
BOARD=${BOARD:-tg3040}
case "$BOARD" in
  tg3040) IMAGES=images; DONOR=donor; NAME=amalthea-$BUILD-installer ;;
  tg4040) IMAGES=images-tg4040; DONOR=donor-tg4040; NAME=amalthea-$BUILD-installer-tg4040 ;;
  *) echo "unknown BOARD $BOARD" >&2; exit 1 ;;
esac
OUT=$HERE/build/$NAME
rm -rf "$OUT" "$OUT.zip"
mkdir -p "$OUT/payload"

cp "$HERE/installer/README.txt" "$OUT/README.txt"
cp "$HERE/LICENSE" "$OUT/LICENSE.txt"
cp "$HERE/installer/VENDOR-COMPONENTS.txt" "$OUT/VENDOR-COMPONENTS.txt"

P=$OUT/payload
echo "$BUILD" > "$P/BUILD"
cp "$HERE/installer/device/amalthea-device.sh" "$P/"
cp "$SYS/build/busybox" "$P/busybox"
cp "$SYS/$IMAGES/amalthea-boot.img" "$P/"
gzip -9 -n -c "$SYS/$IMAGES/amalthea-rootfs.img" > "$P/amalthea-rootfs.img.gz"
echo "$(shasum -a 256 "$SYS/$IMAGES/amalthea-rootfs.img" | cut -d ' ' -f 1)  rootfs.img" > "$P/rootfs.sha256"
echo "$(shasum -a 256 "$P/amalthea-boot.img" | cut -d ' ' -f 1)  boot.img" > "$P/boot.sha256"
cp "$APP_BUILD/brick/amalthea" "$P/amalthea"
cp "$APP_BUILD/uac2_gadget/uac2mod/usb_f_uac2.ko" "$P/usb_f_uac2.ko"
# Brick Pro: the guard for a fault of the vendor's I2C driver (app/tools/i2c_guard), for its kernel alone.
if [ "$BOARD" = tg4040 ]; then cp "$APP_BUILD/uac2_gadget/i2cmod/i2c_guard.ko" "$P/i2c_guard.ko"; fi
echo "$BOARD" | tr a-z A-Z > "$P/BOARD"
# Bluetooth MIDI: the stock XR829 firmware loader and its firmware (vendor files, unmodified).
cp "$SYS/$DONOR/usr/bin/hciattach" "$P/bt-hciattach"
cp "$SYS/$DONOR/lib/firmware/fw_xr829_bt.bin" "$P/fw_xr829_bt.bin"
# Wi-Fi: the stock XR829 driver modules, their firmware, wpa_supplicant and its library.
for m in xradio_mac xradio_core xradio_wlan; do cp "$SYS/$DONOR/lib/modules/4.9.191/$m.ko" "$P/wifi-$m.ko"; done
cp -L "$SYS/$DONOR/usr/sbin/wpa_supplicant" "$P/wifi-wpa_supplicant"
cp -L "$SYS/$DONOR/usr/lib/libnl-tiny.so" "$P/wifi-libnl-tiny.so"
for f in boot fw sdd etf; do cp "$SYS/$DONOR/lib/firmware/${f}_xr829.bin" "$P/wifi-${f}_xr829.bin"; done
file "$P/amalthea" | grep -q 'ARM aarch64' || { echo "payload/amalthea is not an AArch64 build" >&2; exit 1; }
file "$P/busybox" | grep -q 'statically linked' || { echo "payload/busybox must be static" >&2; exit 1; }
(cd "$P" && for f in *; do [ "$f" = SHA256SUMS ] || shasum -a 256 "$f"; done > SHA256SUMS)
chmod 755 "$P/busybox"

(cd "$HERE/build" && rm -f "$NAME.zip" && zip -qr -X "$NAME.zip" "$NAME")
echo "release: build/$NAME.zip ($(du -h "$HERE/build/$NAME.zip" | cut -f 1))"
shasum -a 256 "$HERE/build/$NAME.zip"
