#include "ops.h"
#include <string.h>

typedef float (*op_fn)(float, float);

static float do_add(float x, float y) { return x + y; }
static float do_mul(float x, float y) { return x * y; }
static float do_relu(float x, float y) {
  (void)y;
  return x < 0 ? 0 : x; /* NaN < 0 is false, so NaN stays NaN */
}

static const struct {
  op_fn fn;
  int inputs;
} table[OP_COUNT] = {
    [OP_ADD] = {do_add, 2},
    [OP_MUL] = {do_mul, 2},
    [OP_RELU] = {do_relu, 1},
};

static bool same_shape(const tensor *a, const tensor *b) {
  if (a->rank != b->rank)
    return false;
  for (size_t d = 0; d < a->rank; d++)
    if (a->shape[d] != b->shape[d])
      return false;
  return true;
}

t_status tensor_apply(op_kind op, const tensor *a, const tensor *b,
                      tensor *out) {
  if ((unsigned)op >= OP_COUNT)
    return T_BAD_ARG;
  if (!same_shape(a, out))
    return T_BAD_ARG;
  bool binary = table[op].inputs == 2;
  if (binary && (!b || !same_shape(a, b)))
    return T_BAD_ARG;
  for (size_t i = 0; i < a->count; i++)
    out->data[i] = table[op].fn(a->data[i], binary ? b->data[i] : 0);
  return T_OK;
}

half_parts half_by_masks(uint16_t bits) {
  return (half_parts){(bits >> 15) & 1u, (bits >> 10) & 0x1Fu, bits & 0x3FFu};
}

struct half_layout {
  unsigned mantissa : 10;
  unsigned exponent : 5;
  unsigned sign : 1;
};

half_parts half_by_union(uint16_t bits) {
  union {
    uint32_t raw;
    struct half_layout f;
  } u = {.raw = bits};
  return (half_parts){u.f.sign, u.f.exponent, u.f.mantissa};
}

half_parts half_by_memcpy(uint16_t bits) {
  uint32_t raw = bits;
  struct half_layout f;
  static_assert(sizeof f == sizeof raw);
  memcpy(&f, &raw, sizeof f);
  return (half_parts){f.sign, f.exponent, f.mantissa};
}
