#include "tensor.h"
#include "check.h"
#include <stdint.h>

int main(void) {
    tensor t;
    CHECK(tensor_create(&t, 3, (size_t[]){2, 3, 4}) == T_OK);
    CHECK(t.count == 24);
    CHECK(t.stride[0] == 12 && t.stride[1] == 4 && t.stride[2] == 1);

    float x = -1;
    CHECK(tensor_get(&t, (size_t[]){1, 2, 3}, &x) == T_OK && x == 0);
    CHECK(tensor_set(&t, (size_t[]){1, 2, 3}, 7) == T_OK);
    CHECK(t.data[23] == 7);
    CHECK(tensor_get(&t, (size_t[]){0, 3, 0}, &x) == T_OUT_OF_RANGE);
    tensor_destroy(&t);
    tensor_destroy(&t);                      /* harmless the second time */

    CHECK(tensor_create(&t, 2, (size_t[]){SIZE_MAX, 2}) == T_OVERFLOW);
    CHECK(tensor_create(&t, 1, (size_t[]){SIZE_MAX / 2}) == T_OVERFLOW);
    CHECK(tensor_create(&t, 2, (size_t[]){4, 0}) == T_BAD_ARG);
    CHECK(tensor_create(&t, 9, (size_t[]){1}) == T_BAD_ARG);
    CHECK(t.data == NULL);
    REPORT("tensor");
}
