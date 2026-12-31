#ifndef VIEW_H
#define VIEW_H
#include <stdbool.h>
#include <stddef.h>

/* Borrows memory. Never frees it. Strides are counted in elements. */
typedef struct {
  float *data;
  size_t rows, cols;
  size_t row_stride, col_stride;
} view2d;

view2d view_row_major(float *data, size_t rows, size_t cols);
view2d view_col_major(float *data, size_t rows, size_t cols);
view2d view_transpose(view2d v);
view2d view_row(view2d v, size_t i);
view2d view_col(view2d v, size_t j);

static inline float *view_at(view2d v, size_t i, size_t j) {
  return v.data + i * v.row_stride + j * v.col_stride;
}

float view_sum(view2d v);
/* Both need at least one element, and return NaN if any element is NaN. */
float view_min(view2d v);
float view_max(view2d v);

/* c must not overlap a or b. Returns false if the shapes don't fit. */
bool matmul_ijk(view2d a, view2d b, view2d c);
bool matmul_ikj(view2d a, view2d b, view2d c);
#endif
