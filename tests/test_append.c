#include "tensor.h"
#include "check.h"

int main(void) {
    tensor a, b;
    CHECK(tensor_create(&a, 1, (size_t[]){1}) == T_OK);
    CHECK(tensor_create(&b, 1, (size_t[]){1}) == T_OK);
    a.data[0] = b.data[0] = 1;
    for (int i = 2; i <= 100; i++) {
        CHECK(tensor_append(&a, (float)i) == T_OK);
        CHECK(tensor_append(&b, 1) == T_OK);
    }
    CHECK(a.count == 100 && a.capacity == 128);

    float d = 0;
    CHECK(tensor_dot(&a, &b, &d) == T_OK && d == 5050);
    CHECK(tensor_append(&b, 1) == T_OK);
    CHECK(tensor_dot(&a, &b, &d) == T_BAD_ARG);

    tensor m;
    CHECK(tensor_create(&m, 2, (size_t[]){2, 2}) == T_OK);
    CHECK(tensor_append(&m, 1) == T_BAD_ARG);
    tensor_destroy(&m);
    tensor_destroy(&a);
    tensor_destroy(&b);
    REPORT("append");
}
