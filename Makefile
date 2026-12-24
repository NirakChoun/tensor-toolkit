CC := /opt/homebrew/opt/llvm/bin/clang
CFLAGS = -std=c2x -Wall -Wextra -Wpedantic -Wconversion -Iinclude
DEBUG  = -g -O0 -fsanitize=address,undefined
LIB    = $(wildcard src/*.c)
HDR    = $(wildcard include/*.h)
TESTS  = $(patsubst tests/%.c,build/%,$(wildcard tests/*.c))

test: $(TESTS)
	@for t in $(TESTS); do ./$$t || exit 1; done

build/test_%: tests/test_%.c $(LIB) $(HDR)
	@mkdir -p build
	@$(CC) $(CFLAGS) $(DEBUG) $< $(LIB) -o $@ -lm

clean:
	@rm -rf build

.PHONY: test clean
