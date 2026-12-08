#!/bin/bash
# extract_module.sh - extract a single QuarkTS module with its dependency closure.
#
# usage: extract_module.sh <module> [kernel_src] [out_root]
#   <module>     module base name without extension, e.g. qfsm
#   [kernel_src] kernel dir containing *.c and include/*.h
#                (default: /c/Users/biban/Desktop/QuarkTS/src/os)
#   [out_root]   output root (default: .) -> creates <out_root>/<module>/
#
# Copies the module .c/.h plus every transitively included header
# (qconfig.h pulled from ../config), then reports link-time deps:
# kernel .c files that define qXxx() symbols called by the module.

set -u
MOD=${1:?usage: extract_module.sh <module> [kernel_src] [out_root]}
SRC=${2:-/c/Users/biban/Desktop/QuarkTS/src/os}
ROOT=${3:-.}
CFG="$(dirname "$SRC")/config/qconfig.h"
OUT="$ROOT/$MOD"
TMP="$(mktemp -d)"

locate() {
    if [ "$1" = "qconfig.h" ] && [ -f "$CFG" ]; then echo "$CFG"
    elif [ -f "$SRC/$1" ]; then echo "$SRC/$1"
    elif [ -f "$SRC/include/$1" ]; then echo "$SRC/include/$1"
    fi
}

# 1. calls table: "<file.c> <symbol>" for every qXxx( occurrence
for f in "$SRC"/*.c; do
    grep -ohE '\bq[A-Z][A-Za-z0-9_]*[[:space:]]*\(' "$f" | tr -d ' (' | sort -u \
        | sed "s|^|$(basename "$f") |"
done > "$TMP/calls.txt"

# 2. definitions table: "<symbol> <file.c>" (column-0 lines, not prototypes)
grep -E '^[A-Za-z_][^;]*\bq[A-Z][A-Za-z0-9_]*[[:space:]]*\(' "$SRC"/*.c \
    | sed -E 's/^([^:]+):.*\b(q[A-Z][A-Za-z0-9_]*)[[:space:]]*\(.*/\2 \1/' \
    | awk '{ n = split( $2, p, "/" ); print $1, p[n] }' \
    | sort -u > "$TMP/defs.txt"

# 3. header macros: no .c needed
grep -ohE '#define[[:space:]]+q[A-Za-z0-9_]+' "$SRC"/include/*.h \
    | sed -E 's/#define[[:space:]]+//' | sort -u > "$TMP/hmacros.txt"

# 4. BFS over #include "..." closure, copy files
declare -A SEEN
QUEUE=("$MOD.c" "$MOD.h")
i=0
while [ $i -lt ${#QUEUE[@]} ]; do
    f="${QUEUE[$i]}"; i=$((i+1))
    [ -n "${SEEN[$f]:-}" ] && continue
    p="$(locate "$f")"
    [ -z "$p" ] && continue
    SEEN[$f]=1
    mkdir -p "$OUT"
    cp "$p" "$OUT/"
    for h in $(sed -n 's/.*#include[[:space:]]*"\([^"]*\)".*/\1/p' "$p"); do
        QUEUE+=("$h")
    done
done

# 5. link deps: foreign symbols -> defining .c (transitive closure)
LINK=""
changed=1
while [ $changed -eq 1 ]; do
    changed=0
    grep "^$MOD\.c " "$TMP/calls.txt" | awk '{print $2}' | sort -u > "$TMP/m.txt"
    awk -v f="$MOD.c" '$2==f {print $1}' "$TMP/defs.txt" | sort -u > "$TMP/dm.txt"
    for extra in $LINK; do
        grep "^$extra " "$TMP/calls.txt" | awk '{print $2}' | sort -u >> "$TMP/m.txt"
    done
    sort -u "$TMP/m.txt" -o "$TMP/m.txt"
    comm -23 "$TMP/m.txt" "$TMP/dm.txt" | comm -23 - "$TMP/hmacros.txt" > "$TMP/f.txt"
    while read -r s; do
        [ -z "$s" ] && continue
        for d in $(awk -v s="$s" '$1==s {print $2}' "$TMP/defs.txt" | sort -u); do
            case " $LINK " in *" $d "*) continue ;; esac
            case "$d" in "$MOD.c") continue ;; esac
            LINK="$LINK $d"; changed=1
        done
    done < "$TMP/f.txt"
done

# 6. copy .c files needed at link time
for d in $LINK; do
    cp "$SRC/$d" "$OUT/"
done

rm -rf "$TMP"
echo "[$MOD] folder : $OUT"
echo "[$MOD] sources :$LINK"
