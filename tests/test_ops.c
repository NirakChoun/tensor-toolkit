#include "check.h"
#include "ops.h"
#include <math.h>

int main(void) {
  tensor a, b, c;
  CHECK(tensor_create(&a, 1, (size_t[]){3}) == T_OK);
  CHECK(tensor_create(&b, 1, (size_t[]){3}) == T_OK);
  CHECK(tensor_create(&c, 1, (size_t[]){3}) == T_OK);
  for (size_t i = 0; i < 3; i++) {
    a.data[i] = (float)i - 1; /* -1 0 1 */
    b.data[i] = 10;
  }
  CHECK(tensor_apply(OP_ADD, &a, &b, &c) == T_OK && c.data[0] == 9);
  CHECK(tensor_apply(OP_MUL, &a, &b, &c) == T_OK && c.data[2] == 10);
  CHECK(tensor_apply(OP_RELU, &a, NULL, &c) == T_OK && c.data[0] == 0);
  CHECK(tensor_apply(OP_ADD, &a, NULL, &c) == T_BAD_ARG);
  CHECK(tensor_apply(OP_COUNT, &a, &b, &c) == T_BAD_ARG);

  for (unsigned v = 0; v <= 0xFFFF; v++) {
    half_parts m = half_by_masks((uint16_t)v);
    half_parts u = half_by_union((uint16_t)v);
    half_parts p = half_by_memcpy((uint16_t)v);
    CHECK(m.sign == u.sign && m.exponent == u.exponent &&
          m.mantissa == u.mantissa);
    CHECK(m.sign == p.sign && m.exponent == p.exponent &&
          m.mantissa == p.mantissa);
  }

  /* NaN marks a broken value, so relu must not hide it. */
  a.data[0] = NAN;
  a.data[1] = -INFINITY;
  a.data[2] = INFINITY;
  CHECK(tensor_apply(OP_RELU, &a, NULL, &c) == T_OK);
  CHECK(isnan(c.data[0]) && c.data[1] == 0 && c.data[2] == INFINITY);

  /* The same number of elements isn't enough, the shapes must match. */
  tensor wide, tall, flat, same;
  CHECK(tensor_create(&wide, 2, (size_t[]){2, 3}) == T_OK);
  CHECK(tensor_create(&tall, 2, (size_t[]){3, 2}) == T_OK);
  CHECK(tensor_create(&flat, 1, (size_t[]){6}) == T_OK);
  CHECK(tensor_create(&same, 2, (size_t[]){2, 3}) == T_OK);
  CHECK(tensor_apply(OP_ADD, &wide, &same, &same) == T_OK);
  CHECK(tensor_apply(OP_ADD, &wide, &tall, &same) == T_BAD_ARG);
  CHECK(tensor_apply(OP_ADD, &wide, &same, &flat) == T_BAD_ARG);
  CHECK(tensor_apply(OP_RELU, &wide, NULL, &tall) == T_BAD_ARG);
  tensor_destroy(&wide);
  tensor_destroy(&tall);
  tensor_destroy(&flat);
  tensor_destroy(&same);

  tensor_destroy(&a);
  tensor_destroy(&b);
  tensor_destroy(&c);
  REPORT("ops");
}
