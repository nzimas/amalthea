#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-only
# The over-the-air update assets of a release, next to the installer archive:
#   build/amalthea-<build>-app      the appliance binary (what the Brick swaps in)
#   build/update.json               build, release date, the binary's address, size and SHA-256, the root image it needs
#                                   on the Brick ("root") and on the Brick Pro ("root_tg4040", when its installer was made)
#   build/update.json.sig           ECDSA P-256 / SHA-256 signature of update.json by the release key
# The Brick reads update.json and its signature from releases/latest/download/ and only accepts a
# manifest signed by the key whose public half is built into the appliance (app/src/updater.cpp).
# The private key never enters this repository: AMALTHEA_UPDATE_KEY (default ~/.amalthea/update-signing-key.pem).
set -eu
HERE=$(cd "$(dirname "$0")/.." && pwd)
KEY=${AMALTHEA_UPDATE_KEY:-$HOME/.amalthea/update-signing-key.pem}
BUILD=$(cat "$HERE/app/BUILD_NUMBER")
P=$HERE/build/amalthea-$BUILD-installer/payload
test -f "$P/amalthea" || { echo "Run tools/make_release.sh first" >&2; exit 1; }
test -f "$KEY" || { echo "Release key $KEY missing" >&2; exit 1; }
APP=$HERE/build/amalthea-$BUILD-app
cp "$P/amalthea" "$APP"
SIZE=$(wc -c < "$APP" | tr -d ' ')
SHA=$(shasum -a 256 "$APP" | cut -d ' ' -f 1)
ROOT=$(cut -d ' ' -f 1 "$P/rootfs.sha256")
# The Brick Pro's root image (BOARD=tg4040 tools/make_release.sh); the app on the Pro checks this one instead.
PRO=$HERE/build/amalthea-$BUILD-installer-tg4040/payload
ROOT_PRO=; test -f "$PRO/rootfs.sha256" && ROOT_PRO=$(cut -d ' ' -f 1 "$PRO/rootfs.sha256")
cmp -s "$P/amalthea" "$PRO/amalthea" 2>/dev/null || { test -z "$ROOT_PRO" || { echo "The Brick Pro's payload has another app binary" >&2; exit 1; }; }
DATE=$(date -u +%Y-%m-%d)
PRO_FIELD=; test -n "$ROOT_PRO" && PRO_FIELD=",\"root_tg4040\":\"$ROOT_PRO\""
printf '{"build":%s,"date":"%s","app":"https://github.com/nzimas/amalthea/releases/download/build-%s/amalthea-%s-app","size":%s,"sha256":"%s","root":"%s"%s}\n' \
  "$BUILD" "$DATE" "$BUILD" "$BUILD" "$SIZE" "$SHA" "$ROOT" "$PRO_FIELD" > "$HERE/build/update.json"
openssl dgst -sha256 -sign "$KEY" -out "$HERE/build/update.json.sig" "$HERE/build/update.json"
# The signature must verify against the public half built into the appliance.
PUB=$(mktemp)
sed -n '/BEGIN PUBLIC KEY/,/END PUBLIC KEY/p' "$HERE/app/src/updater.cpp" | sed 's/^ *"//; s/\\n" *$//; s/\\n";$//' > "$PUB"
openssl dgst -sha256 -verify "$PUB" -signature "$HERE/build/update.json.sig" "$HERE/build/update.json" >/dev/null || { rm -f "$PUB"; echo "update.json does not verify against the appliance's key" >&2; exit 1; }
rm -f "$PUB"
echo "update: build/amalthea-$BUILD-app ($SIZE bytes), build/update.json, build/update.json.sig (verified)"
