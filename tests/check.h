#ifndef CHECK_H
#define CHECK_H
#include <stdio.h>

static int failures = 0;

#define CHECK(cond)                                                            \
  do {                                                                         \
    if (!(cond)) {                                                             \
      printf("%s:%d FAILED: %s\n", __FILE__, __LINE__, #cond);                 \
      failures++;                                                              \
    }                                                                          \
  } while (0)

#define REPORT(name)                                                           \
  do {                                                                         \
    if (failures == 0)                                                         \
      printf("%s: all passed\n", name);                                        \
    return failures != 0;                                                      \
  } while (0)

#endif
