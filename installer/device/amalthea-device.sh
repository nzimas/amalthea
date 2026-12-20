# SPDX-License-Identifier: GPL-3.0-only
# Amalthea installer, device side. Runs on the TRIMUI Brick (TG3040) or Brick Pro (TG4040) under the static
# BusyBox shipped next to it, so it never depends on the tools of the system it replaces:
#
#   /mnt/UDISK/amalthea-install/busybox sh /mnt/UDISK/amalthea-install/amalthea-device.sh COMMAND
#
# Every command ends by printing RESULT=OK or RESULT=FAIL <reason>; the host scripts read
# that line, because the Brick's ADB daemon does not report exit codes.
#
#   probe            what is this device and what is it running (KEY=VALUE lines)
#   backup           stock only: copy the stock boot and root partitions to internal storage
#   stage            verify the payload; unpack the root image where the boot manager reads it
#   arm              select the install mode and write the Amalthea boot partition
#   retry-install    RAM recovery only: select the install mode again (after an interrupted install)
#   restore-prepare  Amalthea only: check the stock backup, select RAM recovery for the next boot
#   restore-write    RAM recovery only: write the stock root and boot partitions back
#   card             the SD card: mounted if it is not (CARD=, FREE_KB=, PACKS= the ARSONIST sounds' stamp)
#   packs-commit     check the ARSONIST sounds copied to the card (*.next) against their sums, then put them in place
#
# Partitions: p4 boot, p5 rootfs, p10 UDISK (data). TG3040: boot 15 MiB, root 500 MiB; TG4040: 24 MiB, 560 MiB.
# Nothing else is ever written: not the bootloader, the partition table, the stock overlay (p6),
# the SD card (except AMALTHEA/ARSONIST, the sounds ARSONIST was chosen with) or any saved session.

# (The ${X:-...} overrides exist only for the installer's own tests on image files.)
UDISK=${UDISK:-/mnt/UDISK}
BB=$UDISK/amalthea-install/busybox
ST=$UDISK/amalthea-install
BASE=$UDISK/amalthea-linux
BK=$UDISK/amalthea-stock-backup
BOOT=${BOOT_DEV:-/dev/mmcblk0p4}
ROOT=${ROOT_DEV:-/dev/mmcblk0p5}
SYSBLOCK=${SYSBLOCK:-/sys/class/block}
BATT=${BATT:-/sys/class/power_supply/axp2202-battery}
CPUINFO=${CPUINFO:-/proc/cpuinfo}
MOUNTS=${MOUNTS:-/proc/mounts}
SDCARD_DEV=${SDCARD_DEV:-/dev/mmcblk1p1}
# The board, from the hardware serial; its partition sizes. The payload's images must be this board's.
if grep -q TG4040 $CPUINFO; then HW=TG4040; BOOT_BYTES=25165824; ROOT_BYTES=587202560
elif grep -q TG3040 $CPUINFO; then HW=TG3040; BOOT_BYTES=15728640; ROOT_BYTES=524288000
else HW=other; BOOT_BYTES=0; ROOT_BYTES=0; fi

# Every tool comes from the shipped BusyBox, whatever the running system provides.
mkdir_bin() {
  "$BB" mkdir -p "$ST/bin" || exit 1
  for a in awk cat chmod cp cut dd df echo grep gunzip head ls mkdir mount mv readlink rm sed sha256sum stat sync tail test tr uname; do
    "$BB" ln -sf "$BB" "$ST/bin/$a"
  done
}
mkdir_bin
export PATH="$ST/bin:/sbin:/bin:/usr/sbin:/usr/bin"

ok() { echo "RESULT=OK"; exit 0; }
fail() { echo "RESULT=FAIL $*"; exit 1; }
say() { echo "LOG $*"; }

part_bytes() { echo $(( $(cat "$SYSBLOCK/$1/size") * 512 )); }
hash_of() { sha256sum "$1" | cut -d ' ' -f 1; }
# the hash of the first N bytes of a block device (partitions are exactly image-sized here)
hash_dev() { dd if="$1" bs=1048576 count=$(( $2 / 1048576 )) 2>/dev/null | sha256sum | cut -d ' ' -f 1; }

system_kind() {
  if test -n "$SYSTEM_KIND"; then echo "$SYSTEM_KIND"
  elif test -f /etc/amalthea-root; then echo amalthea
  elif test -f /tmp/amalthea-recovery-reason; then echo recovery
  elif test -f /etc/openwrt_release || test -d /usr/trimui; then echo stock
  else echo unknown; fi
}

require_board() {
  test "$HW" != other || fail "This is not a TRIMUI Brick or Brick Pro; nothing was changed"
  test "$(part_bytes mmcblk0p4)" = "$BOOT_BYTES" || fail "Unexpected boot partition size; nothing was changed"
  test "$(part_bytes mmcblk0p5)" = "$ROOT_BYTES" || fail "Unexpected root partition size; nothing was changed"
  grep -q " $UDISK " $MOUNTS || fail "Internal data storage (/mnt/UDISK) is not mounted"
  # the stock system names its partitions; they must be the ones this installer writes
  if test -d /dev/by-name; then
    for pair in boot:mmcblk0p4 rootfs:mmcblk0p5 UDISK:mmcblk0p10; do
      n=${pair%:*}; d=${pair#*:}
      test -e "/dev/by-name/$n" || continue
      l=$(readlink "/dev/by-name/$n"); test "${l##*/}" = "$d" || fail "Partition $n is not $d on this unit; nothing was changed"
    done
  fi
}

battery() { cat $BATT/capacity 2>/dev/null || echo 0; }

cmd_probe() {
  echo "HW=$HW"
  echo "SYSTEM=$(system_kind)"
  echo "KERNEL=$(uname -r) $(uname -v | cut -d ' ' -f 1)"
  v=$(head -n 1 /etc/version 2>/dev/null)
  echo "STOCK_VERSION=${v:-unknown}"
  echo "BOOT_BYTES=$(part_bytes mmcblk0p4 2>/dev/null)"
  echo "ROOT_BYTES=$(part_bytes mmcblk0p5 2>/dev/null)"
  echo "BATTERY=$(battery)"
  echo "CHARGING=$(cat $BATT/status 2>/dev/null)"
  echo "FREE_KB=$(df -k "$UDISK" 2>/dev/null | tail -n 1 | tr -s ' ' | cut -d ' ' -f 4)"
  if test -f "$BK/SHA256SUMS"; then echo "BACKUP=present"; else echo "BACKUP=absent"; fi
  echo "MODE=$(cat "$BASE/boot.mode" 2>/dev/null)"
  echo "INSTALLED_ROOT=$(cut -d ' ' -f 1 "$BASE/installed-root.sha256" 2>/dev/null)"
  if test -f "$ST/boot.sha256" && test "$(hash_dev $BOOT $BOOT_BYTES)" = "$(cut -d ' ' -f 1 "$ST/boot.sha256")"; then
    echo "BOOT_CURRENT=yes"; else echo "BOOT_CURRENT=no"; fi
  test -f /tmp/amalthea-recovery-reason && echo "RECOVERY_REASON=$(cat /tmp/amalthea-recovery-reason)"
  ok
}

cmd_backup() {
  require_board
  test "$(system_kind)" = stock || fail "Backups are taken from the stock system only"
  if test -f "$BK/SHA256SUMS" && (cd "$BK" && sha256sum -c -s SHA256SUMS); then
    say "A verified stock backup is already on the device"
    ok
  fi
  free=$(df -k "$UDISK" | tail -n 1 | tr -s ' ' | cut -d ' ' -f 4)
  test "$free" -gt 1200000 || fail "Not enough free internal storage for the backup (need 1.2 GB)"
  mkdir -p "$BK"
  say "Reading the stock boot partition"
  dd if=$BOOT of="$BK/stock-boot.img" bs=1048576 2>/dev/null || fail "Could not read the boot partition"
  say "Reading the stock root partition (500 MB)"
  dd if=$ROOT of="$BK/stock-rootfs.img" bs=1048576 2>/dev/null || fail "Could not read the root partition"
  sync
  b=$(hash_of "$BK/stock-boot.img"); r=$(hash_of "$BK/stock-rootfs.img")
  test "$b" = "$(hash_dev $BOOT $BOOT_BYTES)" || fail "Boot backup does not match the partition"
  test "$r" = "$(hash_dev $ROOT $ROOT_BYTES)" || fail "Root backup does not match the partition"
  { echo "$b  stock-boot.img"; echo "$r  stock-rootfs.img"; } > "$BK/SHA256SUMS"
  { uname -a; cat /etc/version 2>/dev/null; cat /etc/openwrt_release 2>/dev/null; } > "$BK/stock-version.txt"
  sync
  ok
}

cmd_stage() {
  require_board
  case "$(system_kind)" in stock|amalthea) ;; *) fail "Stage from the stock system or from Amalthea" ;; esac
  (cd "$ST" && sha256sum -c -s SHA256SUMS) || fail "The payload on the device is damaged; run the installer again"
  test "$(cat "$ST/BOARD" 2>/dev/null || echo TG3040)" = "$HW" || fail "This payload is for another board ($(cat "$ST/BOARD" 2>/dev/null || echo TG3040)); nothing was changed"
  free=$(df -k "$UDISK" | tail -n 1 | tr -s ' ' | cut -d ' ' -f 4)
  test "$free" -gt 600000 || fail "Not enough free internal storage (need 600 MB)"
  mkdir -p "$BASE/app"
  expected=$(cut -d ' ' -f 1 "$ST/rootfs.sha256")
  if ! (test -f "$BASE/rootfs.img" && test "$(hash_of "$BASE/rootfs.img")" = "$expected"); then
    say "Unpacking the Amalthea root image"
    gunzip -c "$ST/amalthea-rootfs.img.gz" > "$BASE/rootfs.img.next" || fail "Could not unpack the root image"
    test "$(stat -c %s "$BASE/rootfs.img.next")" = "$ROOT_BYTES" || fail "Unpacked root image has the wrong size"
    test "$(hash_of "$BASE/rootfs.img.next")" = "$expected" || fail "Unpacked root image checksum mismatch"
    mv "$BASE/rootfs.img.next" "$BASE/rootfs.img"
  fi
  echo "$expected  rootfs.img" > "$BASE/rootfs.sha256"
  cp "$ST/amalthea-boot.img" "$BASE/boot.img.next" && mv "$BASE/boot.img.next" "$BASE/boot.img"
  # The appliance itself: the root supervisor runs app/amalthea in preference to the
  # copy inside the read-only root, and falls back to that copy if it fails to start.
  cp "$ST/amalthea" "$BASE/app/amalthea.next" && chmod 755 "$BASE/app/amalthea.next" && mv "$BASE/app/amalthea.next" "$BASE/app/amalthea"
  # USB audio's gadget module is built against one board's kernel: only a payload for this board carries it.
  if test -f "$ST/usb_f_uac2.ko"; then
    cp "$ST/usb_f_uac2.ko" "$BASE/app/usb_f_uac2.ko.next" && mv "$BASE/app/usb_f_uac2.ko.next" "$BASE/app/usb_f_uac2.ko"
  else
    rm -f "$BASE/app/usb_f_uac2.ko"
  fi
  # The guard for the vendor's I2C driver: in the Brick Pro's payload alone. The app loads it at start.
  if test -f "$ST/i2c_guard.ko"; then
    cp "$ST/i2c_guard.ko" "$BASE/app/i2c_guard.ko.next" && mv "$BASE/app/i2c_guard.ko.next" "$BASE/app/i2c_guard.ko"
    test "$(hash_of "$BASE/app/i2c_guard.ko")" = "$(hash_of "$ST/i2c_guard.ko")" || fail "I2C guard copy mismatch"
  else
    rm -f "$BASE/app/i2c_guard.ko"
  fi
  # Bluetooth MIDI: the app runs the stock firmware loader with this firmware (older payloads lack them).
  if test -f "$ST/bt-hciattach" && test -f "$ST/fw_xr829_bt.bin"; then
    mkdir -p "$BASE/app/bluetooth/firmware"
    cp "$ST/bt-hciattach" "$BASE/app/bluetooth/hciattach.next" && chmod 755 "$BASE/app/bluetooth/hciattach.next" && mv "$BASE/app/bluetooth/hciattach.next" "$BASE/app/bluetooth/hciattach"
    cp "$ST/fw_xr829_bt.bin" "$BASE/app/bluetooth/firmware/fw_xr829_bt.bin.next" && mv "$BASE/app/bluetooth/firmware/fw_xr829_bt.bin.next" "$BASE/app/bluetooth/firmware/fw_xr829_bt.bin"
    test "$(hash_of "$BASE/app/bluetooth/firmware/fw_xr829_bt.bin")" = "$(hash_of "$ST/fw_xr829_bt.bin")" || fail "Bluetooth firmware copy mismatch"
  fi
  # Wi-Fi: the stock driver modules, their firmware (the app shows the folder to the driver at
  # /lib/firmware; firmware/lib/firmware -> .. covers the absolute names), wpa_supplicant and its library.
  if test -f "$ST/wifi-xradio_wlan.ko" && test -f "$ST/wifi-wpa_supplicant"; then
    W="$BASE/app/wifi"
    mkdir -p "$W/firmware/lib"
    for f in xradio_mac.ko xradio_core.ko xradio_wlan.ko wpa_supplicant libnl-tiny.so; do
      cp "$ST/wifi-$f" "$W/$f.next" && mv "$W/$f.next" "$W/$f"
      test "$(hash_of "$W/$f")" = "$(hash_of "$ST/wifi-$f")" || fail "Wi-Fi file copy mismatch"
    done
    chmod 755 "$W/wpa_supplicant"
    for f in boot fw sdd etf; do
      cp "$ST/wifi-${f}_xr829.bin" "$W/firmware/${f}_xr829.bin.next" && mv "$W/firmware/${f}_xr829.bin.next" "$W/firmware/${f}_xr829.bin"
      test "$(hash_of "$W/firmware/${f}_xr829.bin")" = "$(hash_of "$ST/wifi-${f}_xr829.bin")" || fail "Wi-Fi firmware copy mismatch"
    done
    test -L "$W/firmware/lib/firmware" || ln -s .. "$W/firmware/lib/firmware"
  fi
  test "$(hash_of "$BASE/app/amalthea")" = "$(hash_of "$ST/amalthea")" || fail "Appliance copy mismatch"
  sync
  ok
}

set_mode() { echo "$1" > "$BASE/boot.mode.next" && sync && mv "$BASE/boot.mode.next" "$BASE/boot.mode" && sync; }

cmd_arm() {
  require_board
  kind=$(system_kind)
  case "$kind" in stock|amalthea) ;; *) fail "Arm from the stock system or from Amalthea" ;; esac
  test "$kind" = stock && ! test -f "$BK/SHA256SUMS" && fail "No stock backup on the device; run the installer again"
  test "$(battery)" -ge 40 || fail "Battery below 40%; charge the Brick and run the installer again"
  test -f "$BASE/rootfs.img" && test -f "$BASE/boot.img" || fail "Nothing staged; run the installer again"
  (cd "$BASE" && sha256sum -c -s rootfs.sha256) || fail "Staged root image damaged; run the installer again"
  want=$(hash_of "$BASE/boot.img")
  test "$want" = "$(cut -d ' ' -f 1 "$ST/boot.sha256")" || fail "Staged boot image damaged; run the installer again"
  previous=$(cat "$BASE/boot.mode" 2>/dev/null)
  set_mode install
  if test "$(hash_dev $BOOT $BOOT_BYTES)" != "$want"; then
    say "Writing the Amalthea boot partition"
    dd if="$BASE/boot.img" of=$BOOT bs=1048576 2>/dev/null; sync
    if test "$(hash_dev $BOOT $BOOT_BYTES)" != "$want"; then
      # put back what was there, so the next boot is the system that is running now
      if test "$kind" = stock; then
        dd if="$BK/stock-boot.img" of=$BOOT bs=1048576 2>/dev/null; sync
      fi
      if test -n "$previous"; then set_mode "$previous"; else rm -f "$BASE/boot.mode"; sync; fi
      fail "Boot partition write could not be verified; the previous boot partition was restored"
    fi
  else
    say "The Amalthea boot partition is already current"
  fi
  ok
}

cmd_retry_install() {
  test "$HW" != other || fail "This is not a TRIMUI Brick or Brick Pro"
  test "$(system_kind)" = recovery || fail "Retry is for Amalthea's RAM recovery only"
  test -f "$BASE/rootfs.img" && (cd "$BASE" && sha256sum -c -s rootfs.sha256) || fail "No intact staged root image; restore the stock system from the install page"
  test "$(hash_dev $BOOT $BOOT_BYTES)" = "$(hash_of "$BASE/boot.img")" || fail "The boot partition is not Amalthea's; nothing was changed"
  test "$(battery)" -ge 40 || fail "Battery below 40%; charge the Brick first"
  set_mode install
  ok
}

cmd_restore_prepare() {
  require_board
  test "$(system_kind)" = amalthea || fail "Restore starts from a running Amalthea system"
  (cd "$BK" && sha256sum -c -s SHA256SUMS) || fail "No verified stock backup on the device"
  test "$(battery)" -ge 40 || fail "Battery below 40%; charge the Brick first"
  set_mode rescue
  ok
}

cmd_restore_write() {
  test "$HW" != other || fail "This is not a TRIMUI Brick or Brick Pro"
  test "$(system_kind)" = recovery || fail "The stock partitions are written from Amalthea's RAM recovery only"
  grep -q "^$ROOT " $MOUNTS && fail "The root partition is mounted; refusing to write it"
  (cd "$BK" && sha256sum -c -s SHA256SUMS) || fail "Stock backup damaged"
  b=$(grep stock-boot.img "$BK/SHA256SUMS" | cut -d ' ' -f 1)
  r=$(grep stock-rootfs.img "$BK/SHA256SUMS" | cut -d ' ' -f 1)
  # Root first: until the boot partition changes, a failure here still boots Amalthea's recovery.
  say "Writing the stock root partition"
  dd if="$BK/stock-rootfs.img" of=$ROOT bs=1048576 2>/dev/null; sync
  test "$(hash_dev $ROOT $ROOT_BYTES)" = "$r" || fail "Stock root write could not be verified; recovery stays selected, try again"
  say "Writing the stock boot partition"
  dd if="$BK/stock-boot.img" of=$BOOT bs=1048576 2>/dev/null; sync
  test "$(hash_dev $BOOT $BOOT_BYTES)" = "$b" || fail "Stock boot write could not be verified; do not power off, try again"
  ok
}

# The SD card: where it is mounted, mounting it (as the instruments do) if it is not.
card_root() {
  m=$(awk -v d="$SDCARD_DEV" '$1 == d { print $2; exit }' $MOUNTS)
  if test -n "$m"; then echo "$m"; return; fi
  test -b "$SDCARD_DEV" || return
  mkdir -p /mnt/SDCARD
  mount -t vfat -o noatime,utf8,shortname=mixed "$SDCARD_DEV" /mnt/SDCARD 2>/dev/null ||
    /bin/mount -t exfat -o noatime "$SDCARD_DEV" /mnt/SDCARD 2>/dev/null || return
  echo /mnt/SDCARD
}

cmd_card() {
  c=$(card_root)
  test -n "$c" || { echo "CARD="; ok; }
  mkdir -p "$c/AMALTHEA/ARSONIST" || fail "The SD card cannot be written"
  echo "CARD=$c"
  echo "FREE_KB=$(df -k "$c" | tail -n 1 | awk '{ print $4 }')"
  echo "PACKS=$(cat "$c/AMALTHEA/ARSONIST/PACKS.stamp" 2>/dev/null)"
  ok
}

# The ARSONIST sounds arrive as NAME.next with SHA256SUMS.next and PACKS.stamp.next: every one is checked, then
# all are put in place; on any mismatch the .next files are removed and the sounds already there stay.
cmd_packs_commit() {
  c=$(card_root); test -n "$c" || fail "The SD card is gone"
  d=$c/AMALTHEA/ARSONIST
  test -f "$d/SHA256SUMS.next" && test -f "$d/PACKS.stamp.next" || fail "The ARSONIST sounds were not copied"
  while read -r sum name; do
    test -n "$sum" || continue
    say "Checking $name"
    test "$(hash_of "$d/$name.next")" = "$sum" || { rm -f "$d"/*.next; fail "The ARSONIST sounds did not copy correctly ($name); try again"; }
  done < "$d/SHA256SUMS.next"
  while read -r sum name; do
    test -n "$sum" || continue
    mv "$d/$name.next" "$d/$name" || fail "Could not put $name in place"
  done < "$d/SHA256SUMS.next"
  mv "$d/SHA256SUMS.next" "$d/SHA256SUMS"; mv "$d/PACKS.stamp.next" "$d/PACKS.stamp"; sync
  ok
}

case "$1" in
  probe) cmd_probe ;;
  backup) cmd_backup ;;
  stage) cmd_stage ;;
  arm) cmd_arm ;;
  retry-install) cmd_retry_install ;;
  restore-prepare) cmd_restore_prepare ;;
  restore-write) cmd_restore_write ;;
  card) cmd_card ;;
  packs-commit) cmd_packs_commit ;;
  *) fail "unknown command: $1" ;;
esac
