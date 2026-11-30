#!/bin/sh
# End-to-end Docker test script for the netincome image
IMAGE="${1:-netincome:1.0}"
FAILED=0


# Verifies exit code 0 and exact stdout for valid inputs
check() {
  args="$1"
  expected="$2"

  # Intentional word splitting on $args so each argument is passed separately
  out=$(docker run --rm "$IMAGE" $args 2>/dev/null)
  rc=$?

  if [ "$rc" -eq 0 ] && [ "$out" = "$expected" ]; then
    echo "PASS: '$args' -> $out"
  else
    echo "FAIL: '$args' (rc=$rc) -> got '$out', expected '$expected'"
    FAILED=1
  fi
}

# check_invalid args
# Verifies a non-zero exit code for invalid inputs.
check_invalid() {
  args="$1"

  if docker run --rm "$IMAGE" $args >/dev/null 2>&1; then
    echo "FAIL: '$args' should have been rejected but exited 0"
    FAILED=1
  else
    echo "PASS: '$args' rejected with non-zero exit code"
  fi
}

# Valid Inputs
check "50000 1"  "Total net income : KES 39029.15"
check "50000 12" "Total net income : KES 468349.80"

# Decimal salaries 
check "50000.50 1" "Total net income : KES 39029.47"

# Wrong argument counts
check_invalid ""
check_invalid "50000"
check_invalid "50000 1 12"

# Zero values 
check_invalid "0 1" "Total net income : KES 0.00"
check_invalid "50000 0"

# Negative numbers
check_invalid "-50000 1"
check_invalid "50000 -1"
check_invalid "-50000 -12"

# Non-numeric / malformed inputs 
check_invalid "abc 1"
check_invalid "50000 xyz"
check_invalid "50000abc 1"
check_invalid ""

if [ "$FAILED" -eq 0 ]; then
  echo "All tests passed"
else
  echo "Some tests failed"
fi

exit "$FAILED"