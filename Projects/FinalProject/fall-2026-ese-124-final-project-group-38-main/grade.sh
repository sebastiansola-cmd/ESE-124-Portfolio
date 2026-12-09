#!/usr/bin/env bash
# ESE 124 Fall 2026 maze project: local autograder.
# Usage: ./grade.sh [MAZE_DIR] [EXPECTED_DIR]      (defaults: mazes expected)
# The TA runs the same script on hidden mazes:  ./grade.sh hidden hidden/expected
# A maze with an EXPECTED_DIR/<name>.err file must fail with exit code 1 and
# print an error to stderr. Every other maze is checked in bfs, dfs and
# compare mode (stdout must match exactly), plus --trace where an expected
# trace file exists. Play-mode cases are listed in EXPECTED_DIR/play.cases.

MAZES=${1:-mazes}
EXP=${2:-expected}
BIN=./maze
pass=0; total=0
TMP=$(mktemp -d 2>/dev/null || mktemp -d -t grade)
trap 'rm -rf "$TMP"' EXIT

check() {   # check LABEL EXPECTED_FILE CMD...
    local label=$1 want=$2; shift 2
    total=$((total + 1))
    if "$@" > "$TMP/out" 2> "$TMP/err" && diff -q "$want" "$TMP/out" > /dev/null; then
        pass=$((pass + 1)); printf "  PASS  %s\n" "$label"
    else
        printf "  FAIL  %s\n" "$label"
        if [ -s "$TMP/out" ] || [ -s "$TMP/err" ]; then
            diff "$want" "$TMP/out" | head -6 | sed 's/^/          /'
        fi
    fi
}

echo "== build"
total=$((total + 1))
if make -s maze > "$TMP/build" 2>&1; then
    pass=$((pass + 1)); echo "  PASS  make (no warnings with -Wall -Wextra -Werror)"
else
    echo "  FAIL  make"; sed 's/^/          /' "$TMP/build" | head -20
    echo "SCORE: $pass/$total checks"; exit 1
fi

echo "== unit tests"
for t in queue stack; do
    total=$((total + 1))
    if make -s "tests/test_$t" > "$TMP/build" 2>&1 && "./tests/test_$t" > "$TMP/out" 2>&1; then
        pass=$((pass + 1)); printf "  PASS  test_%s (%s)\n" "$t" "$(tail -1 "$TMP/out")"
    else
        printf "  FAIL  test_%s\n" "$t"; grep -h FAIL "$TMP/out" "$TMP/build" | head -5 | sed 's/^/          /'
    fi
done

for f in "$MAZES"/*.txt; do
    name=$(basename "$f" .txt)
    echo "== $name"
    if [ -f "$EXP/$name.err" ]; then
        total=$((total + 1))
        "$BIN" bfs "$f" > "$TMP/out" 2> "$TMP/err"; rc=$?
        if [ $rc -eq 1 ] && [ -s "$TMP/err" ] && [ ! -s "$TMP/out" ]; then
            pass=$((pass + 1)); echo "  PASS  bad file rejected: $(head -1 "$TMP/err")"
        else
            echo "  FAIL  bad file must print an error to stderr and exit 1 (got exit $rc)"
        fi
        continue
    fi
    for mode in bfs dfs compare; do
        [ -f "$EXP/$name.$mode.out" ] && check "$mode" "$EXP/$name.$mode.out" "$BIN" "$mode" "$f"
    done
    for mode in bfs dfs; do
        [ -f "$EXP/$name.$mode.trace.out" ] && check "$mode --trace" "$EXP/$name.$mode.trace.out" "$BIN" "$mode" "$f" --trace
    done
done

if [ -f "$EXP/play.cases" ]; then
    echo "== play mode (scripted)"
    while read -r id file start keys; do
        case "$id" in ''|\#*) continue ;; esac
        check "play $id ($file from $start, keys $keys)" "$EXP/play_$id.out" \
            "$BIN" play "$file" --start "$start" --keys "$keys"
    done < "$EXP/play.cases"
fi

echo
echo "SCORE: $pass/$total checks"
[ $pass -eq $total ]
