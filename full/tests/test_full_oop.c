#include "ooc_formatter.h"
#include "ooc_logger.h"
#include "ooc_mem_stream.h"
#include "ooc_null_stream.h"
#include "ooc_ring_stream.h"
#include "ooc_static_poly.h"
#include "ooc_stream.h"
#include "test_harness.h"

#include <stdlib.h>
#include <string.h>

static void test_polymorphic_stream_array(void) {
    OocStream *streams[3];
    size_t i;

    streams[0] = ooc_mem_stream_create_as_stream(4u);
    streams[1] = ooc_ring_stream_create_as_stream(8u);
    streams[2] = ooc_null_stream_create_as_stream();

    for (i = 0u; i < 3u; i++) {
        TEST_ASSERT_NOT_NULL(streams[i]);
        TEST_ASSERT(ooc_stream_write_str(streams[i], "0123456789"));
        TEST_ASSERT_EQ_SIZE(10u, ooc_stream_bytes_written(streams[i]));
    }

    TEST_ASSERT_STR_EQ("OocMemStream", ooc_stream_type_name(streams[0]));
    TEST_ASSERT_STR_EQ("OocRingStream", ooc_stream_type_name(streams[1]));
    TEST_ASSERT_STR_EQ("OocNullStream", ooc_stream_type_name(streams[2]));

    TEST_ASSERT_EQ_SIZE(10u, ooc_stream_len(streams[0]));
    TEST_ASSERT_EQ_SIZE(8u, ooc_stream_len(streams[1]));
    TEST_ASSERT_EQ_SIZE(0u, ooc_stream_len(streams[2]));

    /* Release every concrete subclass uniformly through the virtual destructor */
    for (i = 0u; i < 3u; i++) {
        ooc_stream_destroy(streams[i]);
    }
}

static void test_mem_stream_inheritance_and_growth(void) {
    OocMemStream *mem = ooc_mem_stream_create(4u);
    OocStream *base = ooc_mem_stream_as_stream(mem);
    char buf[32];

    TEST_ASSERT_NOT_NULL(mem);
    TEST_ASSERT_NOT_NULL(base);
    TEST_ASSERT_EQ_SIZE(4u, ooc_mem_stream_capacity(mem));

    TEST_ASSERT(ooc_stream_write_str(base, "classic "));
    TEST_ASSERT(ooc_stream_write_str(base, "vtable C11"));

    TEST_ASSERT_EQ_SIZE(18u, ooc_stream_len(base));
    TEST_ASSERT_EQ_SIZE(18u, ooc_stream_bytes_written(base));
    TEST_ASSERT(ooc_mem_stream_capacity(mem) >= 18u);
    TEST_ASSERT_STR_EQ("classic vtable C11", ooc_mem_stream_cstr(mem));

    TEST_ASSERT_EQ_SIZE(7u, ooc_stream_read(base, buf, 7u));
    TEST_ASSERT_MEM_EQ("classic", buf, 7u);
    TEST_ASSERT_EQ_SIZE(7u, ooc_stream_bytes_read(base));

    ooc_stream_rewind(base);
    TEST_ASSERT_EQ_SIZE(18u, ooc_stream_read(base, buf, sizeof(buf)));
    TEST_ASSERT_MEM_EQ("classic vtable C11", buf, 18u);
    TEST_ASSERT_EQ_SIZE(25u, ooc_stream_bytes_read(base));

    ooc_stream_destroy(base);
}

static void test_ring_stream_overflow_and_rewind(void) {
    /* Case 1: Single write larger than capacity keeps latest 8 bytes */
    OocRingStream *ring = ooc_ring_stream_create(8u);
    OocStream *base = ooc_ring_stream_as_stream(ring);
    char buf[16];

    TEST_ASSERT_NOT_NULL(ring);
    TEST_ASSERT_EQ_SIZE(8u, ooc_ring_stream_capacity(ring));
    TEST_ASSERT(ooc_stream_write_str(base, "0123456789"));
    TEST_ASSERT_EQ_SIZE(8u, ooc_stream_len(base));
    TEST_ASSERT_EQ_SIZE(10u, ooc_stream_bytes_written(base));

    TEST_ASSERT_EQ_SIZE(8u, ooc_stream_read(base, buf, sizeof(buf)));
    TEST_ASSERT_MEM_EQ("23456789", buf, 8u);
    TEST_ASSERT_EQ_SIZE(0u, ooc_stream_read(base, buf, sizeof(buf)));

    ooc_stream_rewind(base);
    TEST_ASSERT_EQ_SIZE(8u, ooc_stream_read(base, buf, sizeof(buf)));
    TEST_ASSERT_MEM_EQ("23456789", buf, 8u);
    ooc_stream_destroy(base);

    /* Case 2: Wrap-around overwrite while read cursor is mid-buffer */
    ring = ooc_ring_stream_create(4u);
    base = ooc_ring_stream_as_stream(ring);
    TEST_ASSERT(ooc_stream_write_str(base, "ab"));
    TEST_ASSERT_EQ_SIZE(1u, ooc_stream_read(base, buf, 1u));
    TEST_ASSERT_MEM_EQ("a", buf, 1u);

    TEST_ASSERT(ooc_stream_write_str(base, "cde"));
    TEST_ASSERT_EQ_SIZE(4u, ooc_stream_len(base));
    TEST_ASSERT_EQ_SIZE(5u, ooc_stream_bytes_written(base));

    /* Oldest byte 'a' was overwritten; remaining unread starts at 'b' */
    TEST_ASSERT_EQ_SIZE(4u, ooc_stream_read(base, buf, sizeof(buf)));
    TEST_ASSERT_MEM_EQ("bcde", buf, 4u);
    ooc_stream_destroy(base);

    /* Case 3: Zero capacity falls back to a positive default */
    ring = ooc_ring_stream_create(0u);
    TEST_ASSERT_NOT_NULL(ring);
    TEST_ASSERT(ooc_ring_stream_capacity(ring) > 0u);
    ooc_stream_destroy(ooc_ring_stream_as_stream(ring));
}

static void test_null_stream_sink(void) {
    OocNullStream *null_s = ooc_null_stream_create();
    OocStream *base = ooc_null_stream_as_stream(null_s);
    char buf[16];

    TEST_ASSERT_NOT_NULL(null_s);
    TEST_ASSERT_NOT_NULL(base);
    TEST_ASSERT(ooc_stream_write(base, "0123456789ab", 12u));
    TEST_ASSERT_EQ_SIZE(0u, ooc_stream_len(base));
    TEST_ASSERT_EQ_SIZE(0u, ooc_stream_read(base, buf, sizeof(buf)));
    TEST_ASSERT_EQ_SIZE(12u, ooc_stream_bytes_written(base));
    TEST_ASSERT_EQ_SIZE(0u, ooc_stream_bytes_read(base));

    ooc_stream_rewind(base);
    ooc_stream_destroy(base);
}

static void test_stream_null_guards(void) {
    char buf[8];

    TEST_ASSERT(!ooc_stream_write(NULL, "abc", 3u));
    TEST_ASSERT(!ooc_stream_write_str(NULL, "abc"));
    TEST_ASSERT_EQ_SIZE(0u, ooc_stream_read(NULL, buf, sizeof(buf)));
    ooc_stream_rewind(NULL);
    TEST_ASSERT_EQ_SIZE(0u, ooc_stream_len(NULL));
    TEST_ASSERT_NULL(ooc_stream_type_name(NULL));
    TEST_ASSERT_EQ_SIZE(0u, ooc_stream_bytes_written(NULL));
    TEST_ASSERT_EQ_SIZE(0u, ooc_stream_bytes_read(NULL));
    ooc_stream_destroy(NULL);

    TEST_ASSERT_NULL(ooc_mem_stream_as_stream(NULL));
    TEST_ASSERT_NULL(ooc_mem_stream_cstr(NULL));
    TEST_ASSERT_EQ_SIZE(0u, ooc_mem_stream_capacity(NULL));
    TEST_ASSERT_NULL(ooc_ring_stream_as_stream(NULL));
    TEST_ASSERT_EQ_SIZE(0u, ooc_ring_stream_capacity(NULL));
    TEST_ASSERT_NULL(ooc_null_stream_as_stream(NULL));
}

static void test_formatter_plain_and_kv(void) {
    OocMemStream *plain_mem = ooc_mem_stream_create(64u);
    OocMemStream *kv_mem = ooc_mem_stream_create(64u);
    OocFormatter plain = ooc_formatter_plain();
    OocFormatter kv = ooc_formatter_kv();

    TEST_ASSERT(ooc_formatter_format(&plain,
                                     ooc_mem_stream_as_stream(plain_mem),
                                     OOC_LOG_WARN,
                                     "SYS",
                                     "low memory"));
    TEST_ASSERT_STR_EQ("[SYS][WARN] low memory\n", ooc_mem_stream_cstr(plain_mem));

    TEST_ASSERT(ooc_formatter_format(&kv,
                                     ooc_mem_stream_as_stream(kv_mem),
                                     OOC_LOG_WARN,
                                     "SYS",
                                     "low memory"));
    TEST_ASSERT_STR_EQ("level=WARN prefix=SYS msg=\"low memory\"\n",
                       ooc_mem_stream_cstr(kv_mem));

    ooc_formatter_destroy(&plain);
    ooc_formatter_destroy(&kv);
    ooc_stream_destroy(ooc_mem_stream_as_stream(plain_mem));
    ooc_stream_destroy(ooc_mem_stream_as_stream(kv_mem));
}

typedef struct CustomFmtCtx {
    const char *sep;
    int *destroyed_flag;
} CustomFmtCtx;

static bool custom_fmt_format(const void *ctx,
                              OocStream *out,
                              OocLogLevel level,
                              const char *prefix,
                              const char *message) {
    const CustomFmtCtx *self = (const CustomFmtCtx *)ctx;
    return ooc_stream_write_str(out, prefix ? prefix : "-") &&
           ooc_stream_write_str(out, self->sep) &&
           ooc_stream_write_str(out, ooc_log_level_name(level)) &&
           ooc_stream_write_str(out, self->sep) &&
           ooc_stream_write_str(out, message) &&
           ooc_stream_write_str(out, "\n");
}

static void custom_fmt_destroy(void *ctx) {
    CustomFmtCtx *self = (CustomFmtCtx *)ctx;
    if (self != NULL && self->destroyed_flag != NULL) {
        *(self->destroyed_flag) = 1;
    }
    free(self);
}

static const OocFormatterVTable CUSTOM_FMT_VTABLE = {
    .format = custom_fmt_format,
    .destroy = custom_fmt_destroy
};

static void test_custom_formatter_and_owning_logger(void) {
    int formatter_destroyed = 0;
    CustomFmtCtx *ctx = (CustomFmtCtx *)malloc(sizeof(*ctx));
    OocStream *owned_stream = ooc_mem_stream_create_as_stream(32u);
    OocFormatter custom_fmt;
    OocLogger *logger;
    char buf[64];
    size_t n;

    TEST_ASSERT_NOT_NULL(ctx);
    ctx->sep = " | ";
    ctx->destroyed_flag = &formatter_destroyed;
    custom_fmt.ctx = ctx;
    custom_fmt.vtable = &CUSTOM_FMT_VTABLE;

    logger = ooc_logger_create(owned_stream, true, "APP", OOC_LOG_INFO, custom_fmt);
    TEST_ASSERT_NOT_NULL(logger);
    TEST_ASSERT(ooc_logger_info(logger, "started"));

    n = ooc_stream_read(ooc_logger_stream(logger), buf, sizeof(buf) - 1u);
    buf[n] = '\0';
    TEST_ASSERT_STR_EQ("APP | INFO | started\n", buf);

    /* Destroying owning logger frees both custom formatter ctx and owned stream */
    ooc_logger_destroy(logger);
    TEST_ASSERT_EQ_INT(1, formatter_destroyed);
}

static void test_logger_borrowed_ring_stream_and_ffi_factory(void) {
    /* Pure opaque-pointer C ABI path (as used from Python / Java / C#) */
    OocStream *ring = ooc_ring_stream_create_as_stream(128u);
    OocLogger *logger = ooc_logger_create_builtin(
        ring, false, "KERN", OOC_LOG_WARN, OOC_FORMATTER_KEY_VALUE);
    char buf[128];
    size_t n;

    TEST_ASSERT_NOT_NULL(ring);
    TEST_ASSERT_NOT_NULL(logger);
    TEST_ASSERT_EQ_INT((int)OOC_LOG_WARN, (int)ooc_logger_min_level(logger));

    TEST_ASSERT(ooc_logger_info(logger, "suppressed"));
    TEST_ASSERT(ooc_logger_error(logger, "panic"));

    /* Destroy non-owning logger: external ring stream must remain alive */
    ooc_logger_destroy(logger);

    n = ooc_stream_read(ring, buf, sizeof(buf) - 1u);
    buf[n] = '\0';
    TEST_ASSERT_STR_EQ("level=ERROR prefix=KERN msg=\"panic\"\n", buf);

    ooc_stream_destroy(ring);
}

static void test_logger_null_guards(void) {
    OocFormatter empty_fmt = { NULL, NULL };
    OocStream *null_s = ooc_null_stream_create_as_stream();

    TEST_ASSERT_NULL(ooc_logger_create(NULL, false, "X", OOC_LOG_INFO, ooc_formatter_plain()));
    TEST_ASSERT_NULL(ooc_logger_create(null_s, false, "X", OOC_LOG_INFO, empty_fmt));
    TEST_ASSERT_NULL(ooc_logger_create_builtin(NULL, false, "X", OOC_LOG_INFO, OOC_FORMATTER_PLAIN));

    TEST_ASSERT(!ooc_logger_log(NULL, OOC_LOG_INFO, "msg"));
    TEST_ASSERT(!ooc_logger_info(NULL, "msg"));
    TEST_ASSERT(!ooc_logger_warn(NULL, "msg"));
    TEST_ASSERT(!ooc_logger_error(NULL, "msg"));
    ooc_logger_set_min_level(NULL, OOC_LOG_ERROR);
    TEST_ASSERT_EQ_INT((int)OOC_LOG_INFO, (int)ooc_logger_min_level(NULL));
    TEST_ASSERT_NULL(ooc_logger_stream(NULL));
    ooc_logger_destroy(NULL);

    ooc_stream_destroy(null_s);
}

static void test_static_polymorphism_generic(void) {
    OocMemStream *mem = ooc_mem_stream_create(64u);
    OocStream *s = ooc_mem_stream_as_stream(mem);
    int count = 42;
    double ratio = 3.25;
    bool ready = true;
    bool failed = false;
    const char *label = "ok";

    TEST_ASSERT(ooc_stream_write_val(s, "count="));
    TEST_ASSERT(ooc_stream_write_val(s, count));
    TEST_ASSERT(ooc_stream_write_val(s, " ratio="));
    TEST_ASSERT(ooc_stream_write_val(s, ratio));
    TEST_ASSERT(ooc_stream_write_val(s, " ready="));
    TEST_ASSERT(ooc_stream_write_val(s, ready));
    TEST_ASSERT(ooc_stream_write_val(s, " failed="));
    TEST_ASSERT(ooc_stream_write_val(s, failed));
    TEST_ASSERT(ooc_stream_write_val(s, " label="));
    TEST_ASSERT(ooc_stream_write_val(s, label));

    TEST_ASSERT_STR_EQ("count=42 ratio=3.25 ready=true failed=false label=ok",
                       ooc_mem_stream_cstr(mem));

    /* NULL stream guard on typed write functions */
    TEST_ASSERT(!ooc_stream_write_val(NULL, count));
    TEST_ASSERT(!ooc_stream_write_val(NULL, ratio));
    TEST_ASSERT(!ooc_stream_write_val(NULL, ready));
    TEST_ASSERT(!ooc_stream_write_val(NULL, label));

    ooc_stream_destroy(s);
}

int main(void) {
    printf("Running Full OOP unit tests...\n");

    RUN_TEST(test_polymorphic_stream_array);
    RUN_TEST(test_mem_stream_inheritance_and_growth);
    RUN_TEST(test_ring_stream_overflow_and_rewind);
    RUN_TEST(test_null_stream_sink);
    RUN_TEST(test_stream_null_guards);
    RUN_TEST(test_formatter_plain_and_kv);
    RUN_TEST(test_custom_formatter_and_owning_logger);
    RUN_TEST(test_logger_borrowed_ring_stream_and_ffi_factory);
    RUN_TEST(test_logger_null_guards);
    RUN_TEST(test_static_polymorphism_generic);

    return TEST_SUMMARY();
}
