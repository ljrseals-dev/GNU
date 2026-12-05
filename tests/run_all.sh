#!/bin/sh
# Runs each sense check. Counts failures; does not stop at the first.
fail=0
for d in sight hearing touch smell; do
  for exp in tests/$d/*.expected; do
    [ -f "$exp" ] || continue
    base=${exp%.expected}
    ir=$base.ir
    flag=--$d
    got=$(./senses $flag "$ir" 2>&1)
    if [ "$got" = "$(cat "$exp")" ]; then echo "PASS $d $(basename "$base")"
    else echo "FAIL $d $(basename "$base")"; fail=$((fail+1)); fi
  done
done
echo "$fail failed"
[ "$fail" -eq 0 ]
