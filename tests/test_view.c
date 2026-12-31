#include "check.h"
#include "view.h"
#include <math.h>

int main(void) {
  float d[6] = {0, 1, 2, 3, 4, 5};

  view2d r = view_row_major(d, 2, 3);
  CHECK(*view_at(r, 1, 0) == 3);
  CHECK(*view_at(r, 0, 2) == 2);

  view2d c = view_col_major(d, 2, 3);
  CHECK(*view_at(c, 1, 0) == 1);
  CHECK(*view_at(c, 0, 2) == 4);

  view2d t = view_transpose(r);
  CHECK(t.rows == 3 && t.cols == 2);
  CHECK(*view_at(t, 2, 1) == 5);
  CHECK(view_at(t, 2, 1) == view_at(r, 1, 2)); /* same address */

  CHECK(view_sum(r) == 15);
  CHECK(view_sum(view_row(r, 1)) == 12);
  CHECK(view_sum(view_col(r, 2)) == 7);
  CHECK(view_min(view_row(r, 1)) == 3);
  CHECK(view_max(view_col(t, 0)) == 2);

  *view_at(view_row(r, 0), 0, 1) = 10; /* write through a slice */
  CHECK(d[1] == 10);

  for (size_t at = 0; at < 4; at++) { /* NaN wins from every position */
    float e[4] = {1, 2, 3, 4};
    e[at] = NAN;
    CHECK(isnan(view_min(view_row_major(e, 2, 2))));
    CHECK(isnan(view_max(view_row_major(e, 2, 2))));
  }
  REPORT("view");
}
