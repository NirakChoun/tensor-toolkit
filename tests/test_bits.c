#include "bits.h"
#include "check.h"
#include <string.h>

int main(void) {
  CHECK(as_uint8(200) == 200);
  CHECK(as_int8(200) == -56);
  CHECK(as_int8(-1) == -1);
  CHECK(as_uint8(-1) == 255);
  CHECK(as_uint8(256) == 0);

  CHECK(!add_overflows(INT32_MAX, 0));
  CHECK(add_overflows(INT32_MAX, 1));
  CHECK(add_overflows(INT32_MIN, -1));
  CHECK(!add_overflows(INT32_MIN, INT32_MAX));
  CHECK(mul_overflows(65536, 65536));
  CHECK(mul_overflows(INT32_MIN, -1));
  CHECK(!mul_overflows(-46340, 46340));

  char buf[9];
  to_binary(200, 8, buf);
  CHECK(strcmp(buf, "11001000") == 0);
  REPORT("bits");
}
