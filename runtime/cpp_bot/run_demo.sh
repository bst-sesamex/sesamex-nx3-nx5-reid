#!/bin/sh
# Usage: sh run_demo.sh [a1000|c1200|-A1000|-C1200] [pair ...]
# Runs the same-person and different-person pairs from ../../test_data, prints the cosine distance, match
# result and post-warmup timing medians, and writes ../../test_data/resnet50-bot-reid_inferresult.jpg
# (or resnet50-bot-reid-a1000_inferresult.jpg on a1000).
set -e
cd "$(dirname "$0")"
CHIP=$(echo "${1:-c1200}" | tr '[:upper:]' '[:lower:]' | sed 's/^-//')
[ $# -gt 0 ] && shift
case "$CHIP" in
  a1000|c1200) ;;
  *) echo "usage: sh run_demo.sh [a1000|c1200]" >&2; exit 1 ;;
esac
if [ -n "${BSNN_ROOT:-}" ]; then
  export LD_LIBRARY_PATH="$BSNN_ROOT/lib:$LD_LIBRARY_PATH"
fi
V=resnet50-bot-reid
META=../../model/$CHIP/$V-$CHIP/$V.meta
T=../../test_data
BIN=build-$CHIP
if [ "$CHIP" = "a1000" ]; then
  OUT_SAME="$T/${V}-a1000_inferresult.jpg"
  OUT_DIFF="$T/${V}-a1000_diff_inferresult.jpg"
else
  OUT_SAME="$T/${V}_inferresult.jpg"
  OUT_DIFF="$T/${V}_diff_inferresult.jpg"
fi
echo "== $V ($CHIP) same-person pair"
"./$BIN/reid_pair" -m "$META" -i1 "$T/-1_c1s1_001351_04.jpg" -i2 "$T/-1_c1s1_001376_05.jpg" -o "$OUT_SAME" -w 10 -l 50
echo "== $V ($CHIP) different-person pair"
"./$BIN/reid_pair" -m "$META" -i1 "$T/-1_c1s1_001351_04.jpg" -i2 "$T/-1_c1s1_000401_03.jpg" -o "$OUT_DIFF" -w 10 -l 50
