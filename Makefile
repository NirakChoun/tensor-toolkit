CC := /opt/homebrew/opt/llvm/bin/clang
CFLAGS = -std=c2x -Wall -Wextra -Wpedantic -Wconversion -Iinclude
DEBUG  = -g -O0 -fsanitize=address,undefined -fno-sanitize-recover=undefined
LIB    = $(filter-out src/main.c,$(wildcard src/*.c))
HDR    = $(wildcard include/*.h tests/*.h)
TESTS  = $(patsubst tests/%.c,build/%,$(wildcard tests/*.c))

test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

build/test_%: tests/test_%.c $(LIB) $(HDR)
	@mkdir -p build
	@$(CC) $(CFLAGS) $(DEBUG) $< $(LIB) -o $@ -lm

clean:
	@rm -rf build

.PHONY: test clean

build/inspect: main.c $(LIB) $(HDR)
	@mkdir -p build
	@$(CC) $(CFLAGS) $(DEBUG) main.c $(LIB) -o $@ -lm

build/bench: bench.c $(LIB) $(HDR)
	@mkdir -p build
	@$(CC) $(CFLAGS) -O2 bench.c $(LIB) -o $@ -lm
