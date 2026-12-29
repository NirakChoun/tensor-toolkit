# Tensor Toolkit

A small C23 library for looking inside numbers and working with tensors: integer and FP16 bits, Q8.8 fixed point, strided matrix views, and a tensor type that owns its memory.

I built it from a guided project to practice C: memory layout, ownership, and avoiding undefined behavior.

## Quick Start

You need `make` and a recent Clang.

```sh
make test
make build/inspect
./build/inspect 0x3E00
```

```text
decimal  15872
hex      0x0000000000003e00
low 16   0011111000000000
as int8  0
as uint8 0
as fp16  1.5 (normal)
x + x    fits int32
x * x    fits int32
```

The Makefile uses Homebrew Clang if it finds it, and otherwise the `clang` on your PATH. To pick another one, add `CC=...`.

On a Mac, install Homebrew Clang first (`brew install llvm`). With Apple clang 17 on macOS 26, every program built with AddressSanitizer hangs at startup, even an empty one.

## What's Inside

| Module | What it does |
| --- | --- |
| `bits` | Integer reinterpretation and overflow checks |
| `q88` | Q8.8 fixed point with rounding and saturation |
| `fp16` | Half-precision decoding and classification |
| `view` | Strided 2D views, slices, transpose, matmul |
| `tensor` | Owning tensor with checked allocation and append |
| `ops` | Elementwise ops chosen from a function table |

## Measured

| Matmul loop order | Time |
| --- | --- |
| i-j-k | 136.0 ms |
| i-k-j | 9.2 ms |

512 x 512 floats, Apple M2 Pro, Homebrew clang 23.1.5, `-O2`, one thread, best of 5 runs. Reproduce it with `make build/bench && ./build/bench`.

The i-k-j order reads memory row by row, so it uses every float in each cache line. Its inner loop is also easier for the compiler to vectorize. I haven't measured how much each effect contributes.

## Testing

`make test` runs every test with AddressSanitizer and UndefinedBehaviorSanitizer. The FP16 decoder is compared with the compiler's own FP16 type on all 65,536 bit patterns. GitHub Actions repeats the tests on Linux with warnings as errors.

## Limits

- At most 4 dimensions
- `float` data only
- One thread

## License

MIT
