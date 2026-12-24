#include "bits.h"

uint8_t as_uint8(int64_t v) { return (uint8_t)v; }

int8_t as_int8(int64_t v) {
  uint8_t low = (uint8_t)v;
  return (int8_t)(low < 128 ? low : low - 256);
}

bool add_overflows(int32_t a, int32_t b) {
  if (b > 0)
    return a > INT32_MAX - b;
  return a < INT32_MIN - b;
}

bool mul_overflows(int32_t a, int32_t b) {
  int64_t wide = (int64_t)a * b;
  return wide > INT32_MAX || wide < INT32_MIN;
}

void to_binary(uint64_t v, int width, char *out) {
  for (int i = 0; i < width; i++) {
    int shift = width - 1 - i;
    out[i] = ((v >> shift) & 1u) ? '1' : '0';
  }
  out[width] = '\0';
}
