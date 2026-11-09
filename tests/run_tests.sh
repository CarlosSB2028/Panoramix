#!/usr/bin/env bash
# Build panoramix, check argument handling, then run it repeatedly to detect deadlocks.
set -u
cd "$(dirname "$0")/.."
make >/dev/null || { echo "build failed"; exit 1; }
fail=0
check() { # name expected_rc cmd...
  local name=$1 exp=$2; shift 2
  "$@" >/dev/null 2>&1; local rc=$?
  if [ "$rc" -eq "$exp" ]; then echo "PASS $name"; else echo "FAIL $name (rc=$rc, expected $exp)"; fail=1; fi
}
check "no args"            84 ./panoramix
check "zero value"         84 ./panoramix 0 1 1 1
check "negative value"     84 ./panoramix 1 -2 1 1
check "valid run"           0 ./panoramix 3 5 3 2
runs=${1:-100}; timeouts=0
for _ in $(seq "$runs"); do
  timeout 5 ./panoramix 10 3 5 4 >/dev/null 2>&1; [ $? -eq 124 ] && timeouts=$((timeouts+1))
done
if [ "$timeouts" -eq 0 ]; then echo "PASS no deadlock in $runs runs"; else echo "FAIL $timeouts/$runs runs timed out"; fail=1; fi
exit $fail
