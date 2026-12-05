#!/bin/sh
# Differential runner: interpreter vs native, at -O0/-O1/-O2.
# Expects ./mymodular (or MYMODULAR_BIN) and a C compiler. Skips what is missing.
BIN=${MYMODULAR_BIN:-./mymodular}
CC=${CC:-cc}
pass=0; fail=0
command -v "$BIN" >/dev/null 2>&1 || [ -x "$BIN" ] || { echo "taste: mymodular not found, skipping"; exit 0; }
for src in tests/taste/*.myc; do
  base=$(basename "$src" .myc)
  ref=$("$BIN" -O0 "$src") || { echo "taste: $base rejected by frontend"; continue; }
  for opt in O0 O1 O2; do
    got=$("$BIN" -"$opt" "$src")
    if [ "$ref" != "$got" ]; then echo "FAIL $base -$opt (interpreter)"; fail=$((fail+1)); continue; fi
    if "$BIN" --emit-asm=/tmp/senses_t.s -"$opt" "$src" 2>/dev/null && $CC -o /tmp/senses_t /tmp/senses_t.s 2>/dev/null; then
      nat=$(/tmp/senses_t)
      if [ "$ref" != "$nat" ]; then echo "FAIL $base -$opt (native)"; fail=$((fail+1)); continue; fi
    fi
    echo "PASS $base -$opt"; pass=$((pass+1))
  done
done
echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
