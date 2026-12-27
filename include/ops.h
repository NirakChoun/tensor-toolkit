#ifndef OPS_H
#define OPS_H
#include "tensor.h"
#include <stdint.h>

typedef enum { OP_ADD, OP_MUL, OP_RELU, OP_COUNT } op_kind;

/* a, b and out must have the same shape. out may be a or b.
   b may be NULL for relu, which ignores it. NaN stays NaN. */
t_status tensor_apply(op_kind op, const tensor *a, const tensor *b,
                      tensor *out);

typedef struct {
  unsigned sign, exponent, mantissa;
} half_parts;
half_parts half_by_masks(uint16_t bits);
half_parts half_by_union(uint16_t bits);
half_parts half_by_memcpy(uint16_t bits);
#endif
