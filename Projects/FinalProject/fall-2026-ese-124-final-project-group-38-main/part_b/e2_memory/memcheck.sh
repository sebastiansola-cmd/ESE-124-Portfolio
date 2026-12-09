#!/usr/bin/env bash
# Part B, E2: runs every program and mode under AddressSanitizer + UBSan
# ("asan") or Valgrind ("valgrind"). Exit code 0 means no memory errors and
# no leaks. Run from the repository root:
#     part_b/e2_memory/memcheck.sh asan        (or: make memcheck)
#     part_b/e2_memory/memcheck.sh valgrind    (or: make valgrind)
# The report is saved to part_b/e2_memory/<mode>_report.txt
set -u
MODE=${1:-asan}
OUT=part_b/e2_memory/${MODE}_report.txt
TMP=part_b/e2_memory/.work
mkdir -p "$TMP"
trap 'rm -rf "$TMP"' EXIT
fail=0
runs=0

case "$MODE" in
asan)
    FLAGS="-std=c11 -Wall -Wextra -Werror -g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer"
    export ASAN_OPTIONS=detect_leaks=1:halt_on_error=1
    export UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1
    RUN=()
    TOOL="AddressSanitizer + LeakSanitizer + UndefinedBehaviorSanitizer"
    ;;
valgrind)
    FLAGS="-std=c11 -Wall -Wextra -Werror -g -O0"
    RUN=(valgrind --quiet --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=99)
    TOOL="$(valgrind --version) (memcheck, --leak-check=full)"
    ;;
*)
    echo "usage: $0 asan|valgrind"
    exit 2
    ;;
esac

check() {   # check EXPECTED_EXIT CMD...
    local want=$1
    shift
    runs=$((runs + 1))
    ${RUN[@]+"${RUN[@]}"} "$@" > /dev/null 2> "$TMP/err"
    local rc=$?
    if [ "$rc" -ne "$want" ] || grep -qE "ERROR: |runtime error|definitely lost|indirectly lost|Invalid (read|write|free)|uninitialised" "$TMP/err"; then
        fail=$((fail + 1))
        echo "  FAIL  $* (exit $rc, expected $want)"
        head -20 "$TMP/err" | sed 's/^/        /'
    else
        echo "  ok    $*"
    fi
}

{
    echo "E2 memory check: $TOOL"
    echo "compiler: $(${CC:-cc} --version | head -1)"
    echo "flags:    $FLAGS"
    echo

    make -s clean
    make -s maze tests/test_queue tests/test_stack part_b/tests/test_partb CFLAGS="$FLAGS" || exit 1
    ./maze gen 1000 1000 1 > "$TMP/gen_1000x1000.txt"
    ./maze gen 201 201 5 > "$TMP/gen_201x201.txt"

    echo "== unit tests"
    check 0 ./tests/test_queue
    check 0 ./tests/test_stack
    check 0 ./part_b/tests/test_partb

    echo "== public mazes, every mode"
    for f in mazes/m1_small.txt mazes/m2_loops.txt mazes/m3_no_exit.txt mazes/m4_ragged.txt; do
        for mode in bfs dfs compare; do
            check 0 ./maze "$mode" "$f"
        done
        check 0 ./maze bfs "$f" --trace
        check 0 ./maze dfs "$f" --trace
    done

    echo "== bad input must fail cleanly"
    check 1 ./maze bfs mazes/m5_bad.txt
    check 1 ./maze bfs mazes/does_not_exist.txt
    check 1 ./maze play mazes/m1_small.txt --start 0,0 --keys d
    check 2 ./maze gen 4 10 1

    echo "== play mode (scripted)"
    check 0 ./maze play mazes/m1_small.txt --start 5,2 --keys adaddddwwwwddd
    check 0 ./maze play mazes/m1_small.txt --start 1,1 --keys wawq
    check 0 ./maze play mazes/m4_ragged.txt --start 1,1 --keys SDDDDDW

    echo "== P1 generator and large mazes (malloc'd at any size)"
    check 0 ./maze gen 1000 1000 1
    for f in "$TMP/gen_201x201.txt" "$TMP/gen_1000x1000.txt"; do
        check 0 ./maze bfs "$f"
        check 0 ./maze dfs "$f"
        check 0 ./maze compare "$f"
    done

    echo
    if [ "$fail" -eq 0 ]; then
        echo "RESULT: $runs runs, 0 memory errors, 0 leaks"
    else
        echo "RESULT: $fail of $runs runs FAILED"
    fi
    make -s clean
} 2>&1 | tee "$OUT"

grep -q "^RESULT: .* 0 memory errors, 0 leaks" "$OUT"
