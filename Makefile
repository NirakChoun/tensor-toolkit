# Homebrew Clang if it is installed, otherwise the clang on the PATH.
CC := $(or $(wildcard /opt/homebrew/opt/llvm/bin/clang),clang)
CFLAGS = -std=c2x -Wall -Wextra -Wpedantic -Wconversion -Iinclude
DEBUG  = -g -O0 -fsanitize=address,undefined -fno-sanitize-recover=undefined
LIB    = $(wildcard src/*.c)
HDR    = $(wildcard include/*.h tests/*.h)
TESTS  = $(patsubst tests/%.c,build/%,$(wildcard tests/*.c))

test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

build/test_%: tests/test_%.c $(LIB) $(HDR)
	@mkdir -p build
	@$(CC) $(CFLAGS) $(DEBUG) $< $(LIB) -o $@ -lm

build/inspect: main.c $(LIB) $(HDR)
	@mkdir -p build
	@$(CC) $(CFLAGS) $(DEBUG) main.c $(LIB) -o $@ -lm

build/bench: bench.c $(LIB) $(HDR)
	@mkdir -p build
	@$(CC) $(CFLAGS) -O2 bench.c $(LIB) -o $@ -lm

# The same benchmark without vectorizing, to see the loop order on its own.
build/bench-novec: bench.c $(LIB) $(HDR)
	@mkdir -p build
	@$(CC) $(CFLAGS) -O2 -fno-vectorize -fno-slp-vectorize bench.c $(LIB) -o $@ -lm

clean:
	@rm -rf build

.PHONY: test clean
