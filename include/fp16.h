#ifndef FP16_H
#define FP16_H
#include <stdint.h>

typedef enum {
  FP_ZERO16,
  FP_SUBNORMAL16,
  FP_NORMAL16,
  FP_INF16,
  FP_NAN16
} fp16_class;

typedef struct {
  unsigned sign;     /* 0 or 1 */
  unsigned exponent; /* 0..31, still biased */
  unsigned mantissa; /* 0..1023 */
} fp16_fields;

fp16_fields fp16_split(uint16_t bits);
fp16_class fp16_classify(uint16_t bits);
double fp16_to_double(uint16_t bits);
const char *fp16_class_name(fp16_class c);
#endif
