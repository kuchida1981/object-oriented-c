#ifndef OOC_TEST_HARNESS_H
#define OOC_TEST_HARNESS_H

#include <stddef.h>
#include <stdio.h>
#include <string.h>

/*
 * Minimal zero-dependency C11 unit test harness.
 * Intended to be included directly by a single test translation unit.
 */
static int ooc_tests_run = 0;
static int ooc_tests_failed = 0;
static int ooc_current_failed = 0;

#define TEST_FAIL_MSG(fmt, ...)                                                 \
    do {                                                                        \
        fprintf(stderr, "  [FAIL] %s:%d: " fmt "\n", __FILE__, __LINE__,        \
                __VA_ARGS__);                                                   \
        ooc_current_failed = 1;                                                 \
        return;                                                                 \
    } while (0)

#define TEST_ASSERT(cond)                                                       \
    do {                                                                        \
        if (!(cond)) {                                                          \
            TEST_FAIL_MSG("assertion failed: %s", #cond);                       \
        }                                                                       \
    } while (0)

#define TEST_ASSERT_NULL(ptr)                                                   \
    do {                                                                        \
        if ((ptr) != NULL) {                                                    \
            TEST_FAIL_MSG("expected NULL for %s", #ptr);                        \
        }                                                                       \
    } while (0)

#define TEST_ASSERT_NOT_NULL(ptr)                                               \
    do {                                                                        \
        if ((ptr) == NULL) {                                                    \
            TEST_FAIL_MSG("expected non-NULL for %s", #ptr);                    \
        }                                                                       \
    } while (0)

#define TEST_ASSERT_EQ_INT(expected, actual)                                    \
    do {                                                                        \
        int ooc_exp_ = (expected);                                              \
        int ooc_act_ = (actual);                                                \
        if (ooc_exp_ != ooc_act_) {                                             \
            TEST_FAIL_MSG("expected %d, got %d (%s)", ooc_exp_, ooc_act_,       \
                          #actual);                                             \
        }                                                                       \
    } while (0)

#define TEST_ASSERT_EQ_SIZE(expected, actual)                                   \
    do {                                                                        \
        size_t ooc_exp_ = (expected);                                           \
        size_t ooc_act_ = (actual);                                             \
        if (ooc_exp_ != ooc_act_) {                                             \
            TEST_FAIL_MSG("expected %zu, got %zu (%s)", ooc_exp_, ooc_act_,     \
                          #actual);                                             \
        }                                                                       \
    } while (0)

#define TEST_ASSERT_STR_EQ(expected, actual)                                    \
    do {                                                                        \
        const char *ooc_exp_ = (expected);                                      \
        const char *ooc_act_ = (actual);                                        \
        if (ooc_exp_ == NULL || ooc_act_ == NULL) {                             \
            TEST_FAIL_MSG("NULL string in comparison (expected=%s, actual=%s)", \
                          ooc_exp_ ? ooc_exp_ : "(null)",                       \
                          ooc_act_ ? ooc_act_ : "(null)");                      \
        }                                                                       \
        if (strcmp(ooc_exp_, ooc_act_) != 0) {                                  \
            TEST_FAIL_MSG("string mismatch:\n    expected: \"%s\"\n    actual:   \"%s\"", \
                          ooc_exp_, ooc_act_);                                  \
        }                                                                       \
    } while (0)

#define TEST_ASSERT_MEM_EQ(expected, actual, len)                               \
    do {                                                                        \
        const void *ooc_exp_ = (expected);                                      \
        const void *ooc_act_ = (actual);                                        \
        size_t ooc_len_ = (len);                                                \
        if (ooc_len_ > 0 && (ooc_exp_ == NULL || ooc_act_ == NULL)) {           \
            TEST_FAIL_MSG("NULL buffer in memory comparison (len=%zu)",         \
                          ooc_len_);                                            \
        }                                                                       \
        if (ooc_len_ > 0 && memcmp(ooc_exp_, ooc_act_, ooc_len_) != 0) {        \
            TEST_FAIL_MSG("memory mismatch over %zu bytes (%s)", ooc_len_,      \
                          #actual);                                             \
        }                                                                       \
    } while (0)

#define RUN_TEST(fn)                                                            \
    do {                                                                        \
        ooc_tests_run++;                                                        \
        ooc_current_failed = 0;                                                 \
        (fn)();                                                                 \
        if (ooc_current_failed) {                                               \
            ooc_tests_failed++;                                                 \
        } else {                                                                \
            printf("  [PASS] %s\n", #fn);                                       \
        }                                                                       \
    } while (0)

#define TEST_SUMMARY()                                                          \
    (printf("\nSummary: %d/%d tests passed\n",                                  \
            ooc_tests_run - ooc_tests_failed, ooc_tests_run),                   \
     (ooc_tests_failed == 0 ? 0 : 1))

#endif /* OOC_TEST_HARNESS_H */
