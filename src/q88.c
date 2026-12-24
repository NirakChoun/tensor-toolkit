#include "q88.h"
#include <math.h>

static q88 saturate(int32_t v) {
  if (v > INT16_MAX)
    return INT16_MAX;
  if (v < INT16_MIN)
    return INT16_MIN;
  return (q88)v;
}

q88 q88_add(q88 a, q88 b) { return saturate((int32_t)a + b); }
q88 q88_sub(q88 a, q88 b) { return saturate((int32_t)a - b); }
q88 q88_mul(q88 a, q88 b) {
  int32_t wide = (int32_t)a * b; /* scale is now 65536 */
  int32_t half = wide >= 0 ? Q88_ONE / 2 : -(Q88_ONE / 2);
  return saturate((wide + half) / Q88_ONE); /* back to 256, rounded */
}
q88 q88_from_double(double x) {
  if (isnan(x))
    return 0;
  double scaled = round(x * Q88_ONE);
  if (scaled > INT16_MAX)
    return INT16_MAX;
  if (scaled < INT16_MIN)
    return INT16_MIN;
  return (q88)scaled;
}

double q88_to_double(q88 x) { return (double)x / Q88_ONE; }
