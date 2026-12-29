#include "check.h"
#include "fp16.h"
#include <math.h>
#include <string.h>

int main(void) {
  CHECK(fp16_to_double(0x3C00) == 1.0);
  CHECK(fp16_to_double(0x3E00) == 1.5);
  CHECK(fp16_to_double(0xC000) == -2.0);
  CHECK(fp16_to_double(0x7BFF) == 65504.0);         /* largest */
  CHECK(fp16_to_double(0x0400) == ldexp(1.0, -14)); /* smallest normal */
  CHECK(fp16_to_double(0x0001) == ldexp(1.0, -24)); /* smallest subnormal */
  CHECK(isinf(fp16_to_double(0x7C00)));
  CHECK(isnan(fp16_to_double(0x7E00)));
  CHECK(signbit(fp16_to_double(0x8000))); /* negative zero */

  /* Within the positive finite range, larger bits mean a larger value. */
  for (uint16_t b = 1; b < 0x7C00; b++)
    CHECK(fp16_to_double(b) > fp16_to_double((uint16_t)(b - 1)));

#ifdef __FLT16_MANT_DIG__
  /* The compiler has its own FP16 type. Compare all 65,536 bit patterns. */
  for (unsigned v = 0; v <= 0xFFFF; v++) {
    uint16_t bits = (uint16_t)v;
    _Float16 half;
    memcpy(&half, &bits, sizeof half);
    double expected = (double)half, actual = fp16_to_double(bits);
    if (isnan(expected))
      CHECK(isnan(actual));
    else
      CHECK(actual == expected && !signbit(actual) == !signbit(expected));
  }
#endif
  REPORT("fp16");
}
