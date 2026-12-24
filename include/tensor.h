#ifndef TENSOR_H
#define TENSOR_H
#include <stddef.h>

#define TENSOR_MAX_RANK 4

typedef enum {
  T_OK,
  T_BAD_ARG,
  T_OVERFLOW,
  T_NO_MEMORY,
  T_OUT_OF_RANGE
} t_status;

/* Owns `data`. Create with tensor_create, release with tensor_destroy.
   Don't copy the struct: two copies would both think they own the data. */
typedef struct {
  size_t rank;
  size_t shape[TENSOR_MAX_RANK];
  size_t stride[TENSOR_MAX_RANK]; /* in elements, row-major */
  size_t count;                   /* elements in use */
  size_t capacity;                /* elements allocated */
  float *data;
} tensor;

t_status tensor_create(tensor *t, size_t rank,
                       const size_t *shape); /* zero-filled */
void tensor_destroy(tensor *t);              /* safe to repeat */

t_status tensor_get(const tensor *t, const size_t *index, float *out);
t_status tensor_set(tensor *t, const size_t *index, float value);
t_status tensor_append(tensor *t, float value); /* rank 1 only */
t_status tensor_dot(const tensor *a, const tensor *b, float *out);
#endif
