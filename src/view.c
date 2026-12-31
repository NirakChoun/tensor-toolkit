#include "view.h"
#include <math.h>

view2d view_row_major(float *data, size_t rows, size_t cols) {
  return (view2d){data, rows, cols, cols, 1};
}

view2d view_col_major(float *data, size_t rows, size_t cols) {
  return (view2d){data, rows, cols, 1, rows};
}

view2d view_transpose(view2d v) {
  return (view2d){v.data, v.cols, v.rows, v.col_stride, v.row_stride};
}

view2d view_row(view2d v, size_t i) {
  return (view2d){view_at(v, i, 0), 1, v.cols, v.row_stride, v.col_stride};
}

view2d view_col(view2d v, size_t j) {
  return (view2d){view_at(v, 0, j), v.rows, 1, v.row_stride, v.col_stride};
}

float view_sum(view2d v) {
  float s = 0;
  for (size_t i = 0; i < v.rows; i++)
    for (size_t j = 0; j < v.cols; j++)
      s += *view_at(v, i, j);
  return s;
}

float view_min(view2d v) {
  float m = *view_at(v, 0, 0);
  for (size_t i = 0; i < v.rows; i++)
    for (size_t j = 0; j < v.cols; j++) {
      float x = *view_at(v, i, j);
      if (isnan(x))
        return x; /* every comparison with NaN is false, so check it first */
      if (x < m)
        m = x;
    }
  return m;
}

float view_max(view2d v) {
  float m = *view_at(v, 0, 0);
  for (size_t i = 0; i < v.rows; i++)
    for (size_t j = 0; j < v.cols; j++) {
      float x = *view_at(v, i, j);
      if (isnan(x))
        return x; /* every comparison with NaN is false, so check it first */
      if (x > m)
        m = x;
    }
  return m;
}

static bool fits(view2d a, view2d b, view2d c) {
  return a.cols == b.rows && c.rows == a.rows && c.cols == b.cols;
}

bool matmul_ijk(view2d a, view2d b, view2d c) {
  if (!fits(a, b, c))
    return false;
  for (size_t i = 0; i < a.rows; i++)
    for (size_t j = 0; j < b.cols; j++) {
      float s = 0;
      for (size_t k = 0; k < a.cols; k++)
        s += *view_at(a, i, k) * *view_at(b, k, j);
      *view_at(c, i, j) = s;
    }
  return true;
}

bool matmul_ikj(view2d a, view2d b, view2d c) {
  if (!fits(a, b, c))
    return false;
  for (size_t i = 0; i < c.rows; i++)
    for (size_t j = 0; j < c.cols; j++)
      *view_at(c, i, j) = 0;
  for (size_t i = 0; i < a.rows; i++)
    for (size_t k = 0; k < a.cols; k++) {
      float x = *view_at(a, i, k);
      for (size_t j = 0; j < b.cols; j++)
        *view_at(c, i, j) += x * *view_at(b, k, j);
    }
  return true;
}
