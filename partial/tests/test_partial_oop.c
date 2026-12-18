#include "partial_logger.h"
#include "partial_mem_stream.h"
#include "test_harness.h"

#include <string.h>

static void test_mem_stream_lifecycle(void) {
    PartialMemStream *s = partial_mem_stream_create(16u);
    TEST_ASSERT_NOT_NULL(s);
    TEST_ASSERT_EQ_SIZE(0u, partial_mem_stream_len(s));
    TEST_ASSERT_EQ_SIZE(16u, partial_mem_stream_capacity(s));
    TEST_ASSERT_EQ_SIZE(0u, partial_mem_stream_tell(s));
    TEST_ASSERT_STR_EQ("", partial_mem_stream_cstr(s));

    partial_mem_stream_destroy(s);
    /* Destroying NULL must be a safe no-op */
    partial_mem_stream_destroy(NULL);
}

static void test_mem_stream_zero_initial_capacity(void) {
    PartialMemStream *s = partial_mem_stream_create(0u);
    TEST_ASSERT_NOT_NULL(s);
    TEST_ASSERT(partial_mem_stream_capacity(s) > 0u);
    TEST_ASSERT_EQ_SIZE(0u, partial_mem_stream_len(s));

    partial_mem_stream_destroy(s);
}

static void test_mem_stream_growth_and_sequential_read(void) {
    PartialMemStream *s = partial_mem_stream_create(4u);
    TEST_ASSERT_NOT_NULL(s);

    TEST_ASSERT(partial_mem_stream_write_str(s, "hello"));
    TEST_ASSERT(partial_mem_stream_write_str(s, ", "));
    TEST_ASSERT(partial_mem_stream_write_str(s, "nostalgic C!"));

    TEST_ASSERT_EQ_SIZE(19u, partial_mem_stream_len(s));
    TEST_ASSERT(partial_mem_stream_capacity(s) >= 19u);
    TEST_ASSERT_STR_EQ("hello, nostalgic C!", partial_mem_stream_cstr(s));

    char chunk[8];
    size_t n1 = partial_mem_stream_read(s, chunk, 5u);
    TEST_ASSERT_EQ_SIZE(5u, n1);
    TEST_ASSERT_MEM_EQ("hello", chunk, 5u);
    TEST_ASSERT_EQ_SIZE(5u, partial_mem_stream_tell(s));

    char rest[32];
    size_t n2 = partial_mem_stream_read(s, rest, sizeof(rest));
    TEST_ASSERT_EQ_SIZE(14u, n2);
    TEST_ASSERT_MEM_EQ(", nostalgic C!", rest, 14u);
    TEST_ASSERT_EQ_SIZE(19u, partial_mem_stream_tell(s));

    /* Reading at EOF must return 0 and keep state valid */
    size_t n3 = partial_mem_stream_read(s, rest, sizeof(rest));
    TEST_ASSERT_EQ_SIZE(0u, n3);
    TEST_ASSERT_EQ_SIZE(19u, partial_mem_stream_tell(s));

    /* Rewind allows reading from the beginning again */
    partial_mem_stream_rewind(s);
    TEST_ASSERT_EQ_SIZE(0u, partial_mem_stream_tell(s));

    char all[32];
    size_t n4 = partial_mem_stream_read(s, all, sizeof(all));
    TEST_ASSERT_EQ_SIZE(19u, n4);
    TEST_ASSERT_MEM_EQ("hello, nostalgic C!", all, 19u);

    partial_mem_stream_destroy(s);
}

static void test_mem_stream_binary_bytes(void) {
    PartialMemStream *s = partial_mem_stream_create(2u);
    TEST_ASSERT_NOT_NULL(s);

    const unsigned char payload[5] = { 0x41u, 0x00u, 0x7Fu, 0xFFu, 0x0Au };
    TEST_ASSERT(partial_mem_stream_write(s, payload, sizeof(payload)));
    TEST_ASSERT_EQ_SIZE(5u, partial_mem_stream_len(s));

    unsigned char out[5] = { 0 };
    TEST_ASSERT_EQ_SIZE(5u, partial_mem_stream_read(s, out, sizeof(out)));
    TEST_ASSERT_MEM_EQ(payload, out, sizeof(payload));

    partial_mem_stream_destroy(s);
}

static void test_mem_stream_null_and_invalid_args(void) {
    char buf[8];

    TEST_ASSERT(!partial_mem_stream_write(NULL, "abc", 3u));
    TEST_ASSERT(!partial_mem_stream_write_str(NULL, "abc"));
    TEST_ASSERT_EQ_SIZE(0u, partial_mem_stream_read(NULL, buf, sizeof(buf)));
    partial_mem_stream_rewind(NULL);
    TEST_ASSERT_EQ_SIZE(0u, partial_mem_stream_len(NULL));
    TEST_ASSERT_EQ_SIZE(0u, partial_mem_stream_capacity(NULL));
    TEST_ASSERT_EQ_SIZE(0u, partial_mem_stream_tell(NULL));
    TEST_ASSERT_NULL(partial_mem_stream_cstr(NULL));

    PartialMemStream *s = partial_mem_stream_create(8u);
    TEST_ASSERT_NOT_NULL(s);
    TEST_ASSERT(!partial_mem_stream_write(s, NULL, 4u));
    TEST_ASSERT(partial_mem_stream_write(s, NULL, 0u));
    TEST_ASSERT(!partial_mem_stream_write_str(s, NULL));
    TEST_ASSERT_EQ_SIZE(0u, partial_mem_stream_read(s, NULL, 4u));
    TEST_ASSERT_EQ_SIZE(0u, partial_mem_stream_len(s));

    partial_mem_stream_destroy(s);
}

static void test_logger_level_filtering_and_formatting(void) {
    PartialLogger *logger = partial_logger_create("SYS", PARTIAL_LOG_WARN);
    TEST_ASSERT_NOT_NULL(logger);
    TEST_ASSERT_EQ_INT((int)PARTIAL_LOG_WARN, (int)partial_logger_min_level(logger));
    TEST_ASSERT_EQ_SIZE(0u, partial_logger_len(logger));
    TEST_ASSERT_STR_EQ("", partial_logger_contents(logger));

    TEST_ASSERT(partial_logger_info(logger, "boot sequence started"));
    TEST_ASSERT(partial_logger_warn(logger, "low memory threshold"));
    TEST_ASSERT(partial_logger_error(logger, "disk write failed"));

    const char *expected =
        "[SYS][WARN] low memory threshold\n"
        "[SYS][ERROR] disk write failed\n";
    TEST_ASSERT_STR_EQ(expected, partial_logger_contents(logger));
    TEST_ASSERT_EQ_SIZE(strlen(expected), partial_logger_len(logger));

    partial_logger_destroy(logger);
}

static void test_logger_no_prefix_and_level_change(void) {
    PartialLogger *logger = partial_logger_create(NULL, PARTIAL_LOG_ERROR);
    TEST_ASSERT_NOT_NULL(logger);

    TEST_ASSERT(partial_logger_warn(logger, "ignored warning"));
    TEST_ASSERT_EQ_SIZE(0u, partial_logger_len(logger));

    partial_logger_set_min_level(logger, PARTIAL_LOG_INFO);
    TEST_ASSERT_EQ_INT((int)PARTIAL_LOG_INFO, (int)partial_logger_min_level(logger));

    TEST_ASSERT(partial_logger_info(logger, "ready"));
    TEST_ASSERT_STR_EQ("[INFO] ready\n", partial_logger_contents(logger));

    partial_logger_destroy(logger);
}

static void test_logger_null_guards_and_lifecycle(void) {
    TEST_ASSERT(!partial_logger_log(NULL, PARTIAL_LOG_INFO, "msg"));
    TEST_ASSERT(!partial_logger_info(NULL, "msg"));
    TEST_ASSERT(!partial_logger_warn(NULL, "msg"));
    TEST_ASSERT(!partial_logger_error(NULL, "msg"));
    partial_logger_set_min_level(NULL, PARTIAL_LOG_ERROR);
    TEST_ASSERT_EQ_INT((int)PARTIAL_LOG_INFO, (int)partial_logger_min_level(NULL));
    TEST_ASSERT_NULL(partial_logger_contents(NULL));
    TEST_ASSERT_EQ_SIZE(0u, partial_logger_len(NULL));
    partial_logger_destroy(NULL);

    PartialLogger *logger = partial_logger_create("", PARTIAL_LOG_INFO);
    TEST_ASSERT_NOT_NULL(logger);
    TEST_ASSERT(!partial_logger_info(logger, NULL));
    TEST_ASSERT_EQ_SIZE(0u, partial_logger_len(logger));
    partial_logger_destroy(logger);
}

int main(void) {
    printf("Running Partial OOP unit tests...\n");

    RUN_TEST(test_mem_stream_lifecycle);
    RUN_TEST(test_mem_stream_zero_initial_capacity);
    RUN_TEST(test_mem_stream_growth_and_sequential_read);
    RUN_TEST(test_mem_stream_binary_bytes);
    RUN_TEST(test_mem_stream_null_and_invalid_args);
    RUN_TEST(test_logger_level_filtering_and_formatting);
    RUN_TEST(test_logger_no_prefix_and_level_change);
    RUN_TEST(test_logger_null_guards_and_lifecycle);

    return TEST_SUMMARY();
}
