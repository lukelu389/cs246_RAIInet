#!/bin/bash
# Runs every tests/NAME.in with the options in tests/NAME.args and compares the
# output (stdout and stderr) with tests/NAME.out. Tests run from inside tests/,
# so placement and sequence files are found by their plain names.
cd "$(dirname "$0")/tests" || exit 1
pass=0
fail=0
for input in *.in; do
  name=${input%.in}
  args=""
  if [ -f "$name.args" ]; then args=$(cat "$name.args"); fi
  if diff <(../raiinet $args < "$input" 2>&1) "$name.out" > /dev/null; then
    pass=$((pass + 1))
  else
    echo "FAIL: $name   (see: cd tests && ../raiinet $args < $input | diff - $name.out)"
    fail=$((fail + 1))
  fi
done
echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
