#ifndef Q88_H
#define Q88_H
#include <stdint.h>

typedef int16_t q88; /* real value = stored / 256 */
#define Q88_ONE 256

q88 q88_from_double(double x); /* rounds, then saturates; NaN gives 0 */
double q88_to_double(q88 x);
q88 q88_add(q88 a, q88 b);
q88 q88_sub(q88 a, q88 b);
q88 q88_mul(q88 a, q88 b);
#endif
