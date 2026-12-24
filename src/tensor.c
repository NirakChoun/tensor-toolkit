#include "tensor.h"
#include <stdint.h>
#include <stdlib.h>

static bool mul_size(size_t a, size_t b, size_t *out) {
  if (b != 0 && a > SIZE_MAX / b)
    return false;
  *out = a * b;
  return true;
}

t_status tensor_create(tensor *t, size_t rank, const size_t *shape) {
  *t = (tensor){0};
  if (rank == 0 || rank > TENSOR_MAX_RANK)
    return T_BAD_ARG;

  size_t count = 1;
  for (size_t d = rank; d-- > 0;) {
    if (shape[d] == 0)
      return T_BAD_ARG;
    t->shape[d] = shape[d];
    t->stride[d] = count;
    if (!mul_size(count, shape[d], &count))
      return T_OVERFLOW;
  }
  size_t bytes;
  if (!mul_size(count, sizeof(float), &bytes))
    return T_OVERFLOW;

  float *data = calloc(count, sizeof(float));
  if (!data)
    return T_NO_MEMORY;
  t->rank = rank;
  t->count = t->capacity = count;
  t->data = data;
  return T_OK;
}

void tensor_destroy(tensor *t) {
  if (!t)
    return;
  free(t->data);
  *t = (tensor){0};
}

static t_status locate(const tensor *t, const size_t *index, size_t *offset) {
  size_t at = 0;
  for (size_t d = 0; d < t->rank; d++) {
    if (index[d] >= t->shape[d])
      return T_OUT_OF_RANGE;
    at += index[d] * t->stride[d];
  }
  *offset = at;
  return T_OK;
}

t_status tensor_get(const tensor *t, const size_t *index, float *out) {
  size_t at;
  t_status s = locate(t, index, &at);
  if (s == T_OK)
    *out = t->data[at];
  return s;
}

t_status tensor_set(tensor *t, const size_t *index, float value) {
  size_t at;
  t_status s = locate(t, index, &at);
  if (s == T_OK)
    t->data[at] = value;
  return s;
}
