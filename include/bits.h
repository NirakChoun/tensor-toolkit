#ifndef BITS_H
#define BITS_H
#include <stdbool.h>
#include <stdint.h>

int8_t as_int8(int64_t v);
uint8_t as_uint8(int64_t v);

bool add_overflows(int32_t a, int32_t b);
bool mul_overflows(int32_t a, int32_t b);

void to_binary(uint64_t v, int width, char *out);
#endif
