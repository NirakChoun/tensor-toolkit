#include "bits.h"
#include "fp16.h"
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

static bool parse(const char *text, int64_t *out) {
  char *end;
  errno = 0;
  long long v = strtoll(text, &end, 0);
  if (end == text || *end != '\0' || errno == ERANGE)
    return false;
  *out = v;
  return true;
}

int main(int argc, char **argv) {
  int64_t v;
  if (argc != 2 || !parse(argv[1], &v)) {
    fprintf(stderr, "usage: inspect <integer>\n");
    return 1;
  }
  char bin[17];
  to_binary((uint64_t)v & 0xFFFFu, 16, bin);

  printf("decimal  %" PRId64 "\n", v);
  printf("hex      0x%016" PRIx64 "\n", (uint64_t)v);
  printf("low 16   %s\n", bin);
  printf("as int8  %d\n", as_int8(v));
  printf("as uint8 %u\n", as_uint8(v));

  uint16_t half = (uint16_t)v;
  printf("as fp16  %g (%s)\n", fp16_to_double(half),
         fp16_class_name(fp16_classify(half)));

  if (v >= INT32_MIN && v <= INT32_MAX) {
    int32_t x = (int32_t)v;
    printf("x + x    %s\n",
           add_overflows(x, x) ? "overflows int32" : "fits int32");
    printf("x * x    %s\n",
           mul_overflows(x, x) ? "overflows int32" : "fits int32");
  }
  return 0;
}
