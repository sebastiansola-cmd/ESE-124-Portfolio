CC      ?= cc
CFLAGS  ?= -std=c11 -Wall -Wextra -Werror -O2
override CPPFLAGS += -Iinclude
override CPPFLAGS += -Ipart_b
SRC      = src/maze.c src/queue.c src/stack.c src/search.c src/term.c src/game.c src/main.c
HDR      = $(wildcard include/*.h)
SRC     += part_b/gen.c
HDR     += $(wildcard part_b/*.h)

.PHONY: all test grade asan clean

all: maze

maze: $(SRC) $(HDR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $(SRC)

tests/test_queue: tests/test_queue.c src/queue.c $(HDR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ tests/test_queue.c src/queue.c

tests/test_stack: tests/test_stack.c src/stack.c $(HDR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ tests/test_stack.c src/stack.c

test: tests/test_queue tests/test_stack
	./tests/test_queue
	./tests/test_stack

grade: maze tests/test_queue tests/test_stack
	./grade.sh

# Memory check (Part B, E2): rebuilds with AddressSanitizer + UBSan.
asan:
	$(MAKE) clean
	$(MAKE) maze tests/test_queue tests/test_stack CFLAGS="-std=c11 -Wall -Wextra -Werror -g -O1 -fsanitize=address,undefined"

clean:
	rm -rf maze maze.exe tests/test_queue tests/test_stack *.dSYM tests/*.dSYM

PARTB_TEST = part_b/tests/test_partb
BENCH      = part_b/bench/bench
STRICT     = -std=c11 -Wall -Wextra -Werror
CORE       = src/maze.c src/queue.c src/stack.c src/search.c part_b/gen.c

.PHONY: partb-test gcc clang memcheck bench clean-partb

$(PARTB_TEST): part_b/tests/test_partb.c $(CORE) $(HDR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ part_b/tests/test_partb.c $(CORE)

partb-test: $(PARTB_TEST)
	./$(PARTB_TEST)

$(BENCH): part_b/bench/bench.c $(CORE) $(HDR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ part_b/bench/bench.c $(CORE)

bench: $(BENCH)
	./$(BENCH)

gcc:
	$(MAKE) clean
	$(MAKE) maze tests/test_queue tests/test_stack $(PARTB_TEST) $(BENCH) CC=gcc CFLAGS="$(STRICT) -O2"

clang:
	$(MAKE) clean
	$(MAKE) maze tests/test_queue tests/test_stack $(PARTB_TEST) $(BENCH) CC=clang CFLAGS="$(STRICT) -O2"

memcheck:
	./part_b/e2_memory/memcheck.sh

clean: clean-partb

clean-partb:
	rm -f $(PARTB_TEST) $(BENCH)
