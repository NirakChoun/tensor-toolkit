#include "view.h"
#include "check.h"

int main(void) {
    float a[6] = {1, 2, 3, 4, 5, 6};        /* 2 x 3 */
    float b[6] = {7, 8, 9, 10, 11, 12};     /* 3 x 2 */
    float c[4], d[4];
    view2d A = view_row_major(a, 2, 3), B = view_row_major(b, 3, 2);

    CHECK(matmul_ijk(A, B, view_row_major(c, 2, 2)));
    CHECK(c[0] == 58 && c[1] == 64 && c[2] == 139 && c[3] == 154);

    CHECK(matmul_ikj(A, B, view_row_major(d, 2, 2)));
    for (int i = 0; i < 4; i++) CHECK(c[i] == d[i]);

    CHECK(!matmul_ijk(A, A, view_row_major(c, 2, 2)));   /* 3 != 2 */
    REPORT("matmul");
}
