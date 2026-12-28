#ifndef TEST_UTIL_H
#define TEST_UTIL_H

#include <math.h>
#include <stdio.h>

extern int test_failures;
extern int test_checks;

#define CHECK(cond)                                                          \
  do {                                                                       \
    test_checks++;                                                           \
    if (!(cond)) {                                                           \
      test_failures++;                                                       \
      printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);               \
    }                                                                        \
  } while (0)

#define CHECK_NEAR(actual, expected, eps)                                    \
  do {                                                                       \
    test_checks++;                                                           \
    double _a = (actual);                                                    \
    double _e = (expected);                                                  \
    if (fabs(_a - _e) > (eps)) {                                             \
      test_failures++;                                                       \
      printf("  FAIL %s:%d: %s = %.9f, expected %.9f\n", __FILE__, __LINE__, \
             #actual, _a, _e);                                               \
    }                                                                        \
  } while (0)

#define TEST_SUMMARY(name)                                                   \
  do {                                                                       \
    printf("%s: %d checks passed, %d failed\n", name, test_checks,           \
           test_failures);                                                   \
    return test_failures ? 1 : 0;                                            \
  } while (0)

#endif
