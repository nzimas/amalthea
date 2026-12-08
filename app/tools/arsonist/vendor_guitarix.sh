#!/bin/bash
# Copies the Guitarix units ARSONIST's rig uses (GPL-2+, github.com/brummer10/guitarix) into third_party/guitarix.
# Usage: tools/arsonist/vendor_guitarix.sh <guitarix checkout>/trunk
set -euo pipefail
G="${1:?guitarix trunk}"; L="$G/src/LV2"; R="$(cd "$(dirname "$0")/../.." && pwd)"; D="$R/third_party/guitarix"
rm -rf "$D"; mkdir -p "$D/dsp" "$D/faust" "$D/units" "$D/zita"
cp "$G/COPYING" "$D/COPYING"
for f in gx_common.h gx_compiler.h gx_pluginlv2.h gx_resampler.h gx_resampler.cc valve.h trany.h cab_data.cc; do cp "$L/DSP/$f" "$D/dsp/"; done
cp -R "$L/DSP/tube_tables" "$D/dsp/"
cp "$L/faust/clipping.h" "$L"/faust/clipt*.cc "$D/faust/"
for u in bossds1 mxrdist muff hornet rangem scream overdrive gxmetal_amp gxmetal_head \
         gxamp gxamp2 gxamp3 gxamp4 gxamp5 gxamp6 gxamp7 gxamp8 gxamp9 gxamp10 gxamp11 gxamp12 gxamp13 gxamp14 gxamp15 gxamp16 gxamp17 gxamp18; do
  cp "$L/faust-generated/$u.cc" "$D/units/"; done
for t in default bassman twin princeton jcm800 jcm2000 mlead m2199 ac30 soldano mesa jtm45 ac15 peavey ibanez roland ampeg ampeg_rev sovtek bogner groove crunch fender_blues fender_default fender_deville gibsen engl; do
  cp "$L/faust-generated/tonestack_$t.cc" "$D/units/"; done
cp "$L/gxts9.lv2/ts9sim.cc" "$L/gxts9.lv2/ts9nonlin.h" "$L/gxts9.lv2/ts9nonlin.cc" "$D/units/"
Z="$G/src/zita-resampler-1.1.0"; cp "$Z/resampler.cc" "$Z/resampler-table.cc" "$D/zita/"; mkdir -p "$D/zita/zita-resampler"; cp "$Z"/zita-resampler/*.h "$D/zita/zita-resampler/"
cat > "$D/README.md" <<'TXT'
# Guitarix units for ARSONIST

Copied from Guitarix (https://github.com/brummer10/guitarix, GPL-2.0-or-later, see COPYING) by
tools/arsonist/vendor_guitarix.sh: the Faust-generated pedals, tube amps, tone stacks and cabinet impulse responses
of its LV2 plug-ins, and zita-resampler (GPL). src/arsonist_rig.cpp wraps them; they are not modified.
TXT
echo "vendored into $D: $(find "$D" -type f | wc -l) files, $(du -sh "$D" | cut -f1)"
# Some headers have no include guards and several units include them: wrappers with #pragma once come first on the
# include path (src/arsonist_rig.cpp's build flags).
mkdir -p "$D/guard"; for p in faust/clipping.h dsp/valve.h dsp/trany.h; do printf '#pragma once\n#include "../%s"\n' "$p" > "$D/guard/$(basename "$p")"; done
printf '#pragma once\n// valve.h defines the same table1d: trany.h'"'"'s is renamed here.\n#define table1d trany_table1d\n#define table1d_imp trany_table1d_imp\n#include "../dsp/trany.h"\n#undef table1d\n#undef table1d_imp\n' > "$D/guard/trany.h"
