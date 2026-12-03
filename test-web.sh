#!/bin/sh
# End-to-end HTTP test script for the running web app (curl -> server.py -> Docker -> netincome).
# Requires server running at http://localhost:8000

URL="http://localhost:8000"
FAILED=0

# Sends a GET request to $URL$2 and checks that the response contains literal text.
check() {
  reply=$(curl -s "$URL$2")

  if echo "$reply" | grep -qF -- "$3"; then
    echo "PASS: $1"
  else 
    echo "FAIL: $1 -> got '$reply', expected it to contain '$3'"
    FAILED=1
  fi
}

# Smoke check
check "home page loads"        "/"                                   "Net Income Calculator"

# Valid calculation cases
check "50000 for 1 month"      "/calculate?salary=50000&months=1"    "Total net income : KES 39029.15"
check "50000 for 12 months"    "/calculate?salary=50000&months=12"   "Total net income : KES 468349.80"
check "100000 for 1 month"     "/calculate?salary=100000&months=1"   "Total net income : KES 70441.65"

# Edge cases (0 salary allowed; low salary below PAYE threshold)
check "salary 0"               "/calculate?salary=0&months=12"       "Total net income : KES 0.00"
check "low salary 20000"       "/calculate?salary=20000&months=1"    "Total net income : KES 17950.00"

# Invalid input cases (expects JSON error response)
check "abc is rejected"        "/calculate?salary=abc&months=2"      "\"ok\": false"
check "negative salary"        "/calculate?salary=-5000&months=1"    "\"ok\": false"
check "0 months is rejected"   "/calculate?salary=50000&months=0"    "\"ok\": false"
check "1.5 months is rejected" "/calculate?salary=50000&months=1.5"  "\"ok\": false"

# Exit with non-zero status on any failure for CI compatibility
if [ "$FAILED" -eq 0 ]; then
  echo "All website tests passed"
else
  echo "Some website tests failed"
fi

exit $FAILED
