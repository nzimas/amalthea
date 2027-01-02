#!/bin/bash
# Refresh app/ and system/ from the development repositories.
#   app/     <- ../amalthea        (the appliances: Tracker, FX, LIFEBLOOD)
#   system/  <- ../amalthea-linux  (Amalthea Linux: root filesystem, boot manager, image tools)
# Only the listed sources are copied: no build output, device images, vendor donor tree,
# session backups, development handoffs or device serial numbers.
set -eu
HERE=$(cd "$(dirname "$0")/.." && pwd)
APP=${APP:-$HERE/../amalthea}
SYS=${SYS:-$HERE/../amalthea-linux}
test -d "$APP/src" || { echo "app sources not found at $APP" >&2; exit 1; }
test -d "$SYS/initramfs" || { echo "system sources not found at $SYS" >&2; exit 1; }

copy() { # copy SRC_ROOT DEST_ROOT PATH...
  src=$1; dst=$2; shift 2
  for p in "$@"; do
    test -e "$src/$p" || { echo "missing: $src/$p" >&2; exit 1; }
    mkdir -p "$dst/$(dirname "$p")"
    rsync -a --delete --exclude '__pycache__' --exclude '.DS_Store' --exclude '*.amalthea' "$src/$p" "$dst/$(dirname "$p")/"
  done
}

rm -rf "$HERE/app" "$HERE/system"
copy "$APP" "$HERE/app" .clang-format .dockerignore CMakeLists.txt Dockerfile LICENSE BUILD_NUMBER README.md \
  src tests third_party assets tools \
  docs/APPLIANCE-SHELL.md docs/ENGINE-PORTS.md docs/EFFECTS-AND-REFERENCES.md docs/FX-APPLIANCE.md \
  docs/INSERT-PORTS.md docs/LIFEBLOOD.md docs/MACRO-EFFECTS.md docs/NATIVE-EFFECTS.md \
  docs/TAL-REVERB-AND-TAILS.md docs/USB-AUDIO.md docs/BLUETOOTH-MIDI.md docs/STUDIO.md docs/WIFI.md docs/UPDATES.md docs/HARVESTER.md docs/GRANOLA.md docs/OUTBOX8.md docs/DRUMATIC.md docs/ARSONIST.md docs/PARLIAMENT.md docs/DJ-FILTER.md docs/UNIVERSE.md docs/VAULT.md docs/reference/VAULT-CS-80.oxiindef docs/reference/VAULT-ARP-2600.oxiindef docs/reference/VAULT-BIOFIELD.oxiindef docs/reference/VAULT-SYNCLAVIER.oxiindef docs/reference/VAULT-WAVESTATION.oxiindef docs/reference/VAULT-VIRUS.oxiindef docs/reference/VAULT-FS1R.oxiindef docs/reference/VAULT-K5000.oxiindef docs/reference/VAULT-VCS3.oxiindef docs/reference/VAULT-PLIANT.oxiindef docs/VCS3.md docs/PLIANT.md docs/WAVESTATION.md docs/VIRUS-C.md docs/FS1R.md docs/K5000.md docs/FIZMO.md docs/JD-990.md docs/ACXEL.md docs/GENDYN.md docs/SEANCE.md docs/FIREFLIES.md docs/ORCHESTRA.md docs/REVERB.md \
  docs/reference/STUDIO-DSP.md docs/reference/STUDIO-PROFILER.md
# recipes that come from bought sound sets: never public (the app builds without them)
rm -f "$HERE"/app/src/vault_biofield_*_more.inc
# ROMs of VAULT's Virus C and Wavestation belong to their makers: players bring their own (docs/VIRUS-C.md, docs/WAVESTATION.md)
if find "$HERE/app" "$HERE/system" -type f \( -iname '*.pack' -o -iname 'first_c_*' -o -iname 'WS3P*' -o -iname 'WS4P*' -o -iname 'WSAD*' \) | grep .; then echo "a ROM is in the files above" >&2; exit 1; fi
# sketches of synthesizers that were weighed up: not part of the app
rm -rf "$HERE/app/tools/new_heart"
# SEANCE's packs go on the SD card and are a release of their own (seance-instruments-N): not in the repository
rm -rf "$HERE/app/assets/seance/packs"
# system files and waves of FIZMO, JD-990 and MORPHINE: players bring their own
if find "$HERE/app" "$HERE/system" -type f \( -iname 'SystemCore*' -o -iname 'os110*' -o -iname '*FIZMO OS*' -o -iname 'recorded.bin' -o -iname 'wa.bin' -o -iname 'wb.bin' -o -iname 'wc.bin' -o -iname 'program.bin' \) | grep .; then echo "a system file or waves of an instrument are in the files above" >&2; exit 1; fi
# development-only device tools (they address the developer's own unit)
rm -f "$HERE/app/tools/deploy_brick.py" "$HERE/app/tools/backup_sessions.py" "$HERE/app/tools/set_wifi.py"

copy "$SYS" "$HERE/system" .dockerignore .gitignore Dockerfile README.md sources.lock.json \
  initramfs rootfs tools validation/HARDWARE.md validation/busybox.config

# Links to documents that stay in the development tree (research, and machines the manual tells of by itself)
find "$HERE/app/docs" "$HERE/app/README.md" -name '*.md' | while read -r f; do
  perl -0pi -e 's/\s*\(\[[^\]]*\]\((?:docs\/)?(?:research\/[^)]*|(?:LUNA|STEAMPIPE|MASK1)\.md)\)\)//g; s/, with its own page: docs\/(?:LUNA|STEAMPIPE|MASK1)\.md//g; s/ See docs\/LUNA\.md\.//g; s/ \(docs\/(?:LUNA|STEAMPIPE|MASK1)\.md[^)]*\)//g' "$f"
done

# Scrub local paths, and any private strings listed (tab-separated: string, placeholder) in the
# git-ignored .private-strings, such as the developer's device serial numbers.
PRIV=$HERE/.private-strings
find "$HERE/app" "$HERE/system" -type f \( -name '*.md' -o -name '*.json' -o -name '*.py' -o -name '*.sh' -o -name '*.txt' \) | while read -r f; do
  sed -i '' -e 's#/Users/[A-Za-z0-9_.-]*/development/#../#g' "$f"
  if [ -f "$PRIV" ]; then
    while IFS='	' read -r secret placeholder; do
      [ -n "$secret" ] && sed -i '' -e "s#$secret#<$placeholder>#g" "$f"
    done < "$PRIV"
  fi
done
if grep -rIl -e '/Users/' "$HERE/app" "$HERE/system" || { [ -f "$PRIV" ] && grep -rIlF -f <(cut -f 1 "$PRIV") "$HERE/app" "$HERE/system"; }; then
  echo "private strings remain in the files above" >&2; exit 1
fi
# CRITTER (DUET at first) is parked and not in public releases: its sections and lines stay out of what players read
no_critter() { awk '
  /^#+ / { head = $1; if (skip != "" && length(head) <= length(skip)) skip = ""; if (skip == "" && ($0 ~ /^## .* — (CRITTER|DUET):/ || $0 ~ /^##+ (In )?(CRITTER|DUET)/)) skip = head; if (skip != "") next; sub(/— (CRITTER|DUET); /, "— "); sub(/; (CRITTER|DUET).*$/, "") }
  skip != "" { next }
  { gsub(/, and in (CRITTER|DUET)[^.]*/, ""); gsub(/, FIREFLIES and (CRITTER|DUET)/, " and FIREFLIES"); gsub(/, (CRITTER|DUET) and /, " and "); gsub(/, CRITTER with a new [a-z]+/, "") }
  /^ *- .*(CRITTER|DUET)/ { next }
  { print }'; }
no_critter < "$APP/CHANGELOG.md" > "$HERE/CHANGELOG.md"
for f in LIFEBLOOD APPLIANCE-SHELL; do no_critter < "$HERE/app/docs/$f.md" > "$HERE/app/docs/$f.tmp"; mv "$HERE/app/docs/$f.tmp" "$HERE/app/docs/$f.md"; done
if grep -n -E 'CRITTER|DUET' "$HERE/CHANGELOG.md" "$HERE"/app/docs/*.md; then echo "CRITTER is still named in the lines above" >&2; exit 1; fi
echo "synced: app/ (build $(cat "$HERE/app/BUILD_NUMBER")), system/"
