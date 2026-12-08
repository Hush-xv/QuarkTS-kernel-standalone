#!/bin/bash
# run_examples.sh - compile and run every module example.
# usage: bash run_examples.sh [gcc|cc|cross-gcc]
set -u
CC=${1:-gcc}
CFLAGS="-std=c99 -Wall -Wextra -O2"
ROOT="$(cd "$(dirname "$0")" && pwd)"
pass=0; fail=0; skip=0

for d in "$ROOT"/*/; do
    m="$(basename "$d")"
    [ -f "$d/example.c" ] || { continue; }
    if [ "$m" = "qfsm" ]; then
        echo "== $m : compile/link check only (runtime needs kernel task driver)"
    else
        echo "== $m"
    fi
    srcs=""
    for f in "$d"*.c; do
        b="$(basename "$f")"
        [ "$b" = "example.c" ] && continue
        srcs="$srcs $b"
    done
    ( cd "$d" && "$CC" $CFLAGS -I. $srcs example.c -o example_bin ) > /dev/null 2>&1
    if [ $? -ne 0 ]; then
        echo "   BUILD FAIL"; fail=$((fail+1)); continue
    fi
    if [ "$m" = "qfsm" ]; then
        echo "   link ok"; pass=$((pass+1)); continue
    fi
    ( cd "$d" && ./example_bin )
    if [ $? -eq 0 ]; then
        echo "   PASS"; pass=$((pass+1))
    else
        echo "   RUN FAIL (exit $?)"; fail=$((fail+1))
    fi
done
echo "-----------------------------"
echo "pass=$pass fail=$fail"
[ $fail -eq 0 ]
