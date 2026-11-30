#!/bin/sh
# Runs the netincome container against valid, negative, and invalid inputs,
# verifying both printed output and non-zero exit codes on bad input.

# Default image can be overridden: ./test.sh netincome:1.1
IMAGE="${1:-netincome:1.0}"
FAILED=0

# check "<args>" "<expected_output>"
# Verifies that a valid invocation exits with status 0 and matches exact output.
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

# check_invalid "<args>"
# Verifies that non-numeric, malformed, or negative inputs are rejected (non-zero exit code).
check_invalid() {
  args="$1"

  if docker run --rm "$IMAGE" $args >/dev/null 2>&1; then
    echo "FAIL: '$args' should have been rejected but exited 0"
    FAILED=1
  else
    echo "PASS: '$args' rejected with non-zero exit code"
  fi
}

# --- Valid / baseline cases (update expected text to match your exact output) ---
check "50000 1"  "Total net income : KES 39029.15"
check "50000 12" "Total net income : KES 468349.80"

# --- Negative numbers (negative salary or negative months) ---
check_invalid "-50000 1"
check_invalid "50000 -1"
check_invalid "-50000 -12"

# --- Non-numeric / malformed inputs ("not letters" -> non-numeric / invalid tokens) ---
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