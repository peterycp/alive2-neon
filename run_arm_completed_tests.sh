#!/usr/bin/env bash
set -u

TV=build-tv/alive-tv
LOG=arm_completed_tests.log

DIRS=(
  uqadd uqsub sabd
  fabd
  faddp fmaxp fminp fmaxnmp fminnmp
  fmax fmin fmaxnm fminnm
  fmaxv fminv fmaxnmv fminnmv
  fmulx frecps frsqrts fcvtxn
  frint32x frint32z frint64x frint64z
  fcvtas fcvtau fcvtms fcvtmu fcvtns fcvtnu fcvtps fcvtpu fcvtzs fcvtzu
)

: > "$LOG"

total=0
pass=0
fail=0
missing=0

for d in "${DIRS[@]}"; do
  dir="tests/alive-tv/arm/$d"
  echo "==================== $dir ====================" | tee -a "$LOG"

  if [ ! -d "$dir" ]; then
    echo "MISSING DIR: $dir" | tee -a "$LOG"
    missing=$((missing + 1))
    echo | tee -a "$LOG"
    continue
  fi

  shopt -s nullglob
  files=("$dir"/*.srctgt.ll)
  shopt -u nullglob

  if [ ${#files[@]} -eq 0 ]; then
    echo "NO TEST FILES: $dir" | tee -a "$LOG"
    missing=$((missing + 1))
    echo | tee -a "$LOG"
    continue
  fi

  for f in "${files[@]}"; do
    total=$((total + 1))
    echo "========== $f ==========" | tee -a "$LOG"

    out=$("$TV" "$f" 2>&1)
    echo "$out" | tee -a "$LOG"
    echo | tee -a "$LOG"

    if echo "$out" | grep -q "Transformation seems to be correct!"; then
      pass=$((pass + 1))
    else
      fail=$((fail + 1))
      echo "FAILED_FILE: $f" | tee -a "$LOG"
      echo | tee -a "$LOG"
    fi
  done
done

echo "==================== SUMMARY ====================" | tee -a "$LOG"
echo "TOTAL_TESTS=$total" | tee -a "$LOG"
echo "PASS=$pass" | tee -a "$LOG"
echo "FAIL=$fail" | tee -a "$LOG"
echo "MISSING_DIR_OR_EMPTY=$missing" | tee -a "$LOG"
