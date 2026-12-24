#include "check.h"
#include "ops.h"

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
  tensor_destroy(&a);
  tensor_destroy(&b);
  tensor_destroy(&c);
  REPORT("ops");
}
