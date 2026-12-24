#define _POSIX_C_SOURCE 200809L
#include "view.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double now(void) {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);
  return (double)t.tv_sec + (double)t.tv_nsec * 1e-9;
}

static double best_of(int runs, bool (*f)(view2d, view2d, view2d), view2d a,
                      view2d b, view2d c) {
  double best = 1e30;
  for (int r = 0; r < runs; r++) {
    double t0 = now();
    f(a, b, c);
    double t = now() - t0;
    if (t < best)
      best = t;
  }
  return best;
}

int main(void) {
  size_t n = 512;
  float *m = malloc(3 * n * n * sizeof *m);
  if (!m)
    return 1;
  for (size_t i = 0; i < 2 * n * n; i++)
    m[i] = (float)(i % 7);
  view2d a = view_row_major(m, n, n);
  view2d b = view_row_major(m + n * n, n, n);
  view2d c = view_row_major(m + 2 * n * n, n, n);

  double ijk = best_of(5, matmul_ijk, a, b, c);
  float check = view_sum(c);
  double ikj = best_of(5, matmul_ikj, a, b, c);
  printf("ijk %.1f ms, ikj %.1f ms, same sum: %s\n", ijk * 1e3, ikj * 1e3,
         check == view_sum(c) ? "yes" : "no");
  free(m);
  return 0;
}
