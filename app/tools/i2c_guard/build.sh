#!/bin/sh
# Builds i2c_guard.ko with the kernel tree and container of tools/uac2_gadget/build.sh (run that one first).
# Output: build/uac2_gadget/i2cmod/i2c_guard.ko
set -eu
HERE=$(cd "$(dirname "$0")" && pwd)
WORK=${WORK:-$HERE/../../build/uac2_gadget}
WORK=$(cd "$WORK" && pwd)
test -f "$WORK/linux-4.9.191/Module.symvers" || test -f "$WORK/linux-4.9.191/include/generated/autoconf.h" || { echo "Run tools/uac2_gadget/build.sh first" >&2; exit 1; }
mkdir -p "$WORK/i2cmod"
cp "$HERE/i2c_guard.c" "$WORK/i2cmod/"
printf 'obj-m := i2c_guard.o\n' > "$WORK/i2cmod/Kbuild"
docker run --rm -v "$WORK:/k" uac-kbuild:18.04 sh -c 'cd linux-4.9.191 && make ARCH=arm64 M=/k/i2cmod modules'
shasum -a 256 "$WORK/i2cmod/i2c_guard.ko"
