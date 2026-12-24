#include "fp16.h"
#include <math.h>

fp16_fields fp16_split(uint16_t bits) {
  return (fp16_fields){
      .sign = (bits >> 15) & 0x1u,
      .exponent = (bits >> 10) & 0x1Fu,
      .mantissa = bits & 0x3FFu,
  };
}

fp16_class fp16_classify(uint16_t bits) {
  fp16_fields f = fp16_split(bits);
  if (f.exponent == 0)
    return f.mantissa ? FP_SUBNORMAL16 : FP_ZERO16;
  if (f.exponent == 31)
    return f.mantissa ? FP_NAN16 : FP_INF16;
  return FP_NORMAL16;
}

double fp16_to_double(uint16_t bits) {
  fp16_fields f = fp16_split(bits);
  double sign = f.sign ? -1.0 : 1.0;
  switch (fp16_classify(bits)) {
  case FP_ZERO16:
    return sign * 0.0;
  case FP_INF16:
    return sign * INFINITY;
  case FP_NAN16:
    return NAN;
  case FP_SUBNORMAL16:
    return sign * ldexp((double)f.mantissa, -24);
  case FP_NORMAL16:
    break;
  }
  return sign * ldexp(1024.0 + f.mantissa, (int)f.exponent - 25);
}

const char *fp16_class_name(fp16_class c) {
  static const char *const names[] = {"zero", "subnormal", "normal", "infinity",
                                      "nan"};
  return names[c];
}
