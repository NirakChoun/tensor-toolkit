#include "q88.h"
#include "check.h"
#include <math.h>

int main(void) {
    CHECK(q88_from_double(1.5) == 384);
    CHECK(q88_from_double(-0.25) == -64);
    CHECK(q88_from_double(1000.0) == INT16_MAX);
    CHECK(q88_from_double(-1000.0) == INT16_MIN);
    CHECK(q88_from_double(NAN) == 0);

    q88 a = q88_from_double(1.5), b = q88_from_double(-2.25);
    CHECK(q88_to_double(q88_add(a, b)) == -0.75);
    CHECK(q88_to_double(q88_mul(a, b)) == -3.375);

    q88 big = q88_from_double(100.0);
    CHECK(q88_add(big, big) == INT16_MAX);
    CHECK(q88_mul(big, q88_from_double(-100.0)) == INT16_MIN);

    /* Every product stays within half a step of the true answer. */
    double worst = 0;
    for (int i = -2000; i <= 2000; i += 7)
        for (int j = -2000; j <= 2000; j += 11) {
            double exact = (i / 256.0) * (j / 256.0);
            double err = fabs(q88_to_double(q88_mul((q88)i, (q88)j)) - exact);
            if (err > worst) worst = err;
        }
    CHECK(worst <= 0.5 / 256.0);
    REPORT("q88");
}
