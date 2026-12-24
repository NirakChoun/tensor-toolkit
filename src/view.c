#include "view.h"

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
    for (size_t j = 0; j < v.cols; j++)
      if (*view_at(v, i, j) < m)
        m = *view_at(v, i, j);
  return m;
}

float view_max(view2d v) {
  float m = *view_at(v, 0, 0);
  for (size_t i = 0; i < v.rows; i++)
    for (size_t j = 0; j < v.cols; j++)
      if (*view_at(v, i, j) > m)
        m = *view_at(v, i, j);
  return m;
}
