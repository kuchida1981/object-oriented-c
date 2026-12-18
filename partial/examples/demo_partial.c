#include "partial_logger.h"
#include "partial_mem_stream.h"

#include <stdio.h>

int main(void) {
    printf("=== Partial OOP in C: MemStream & Logger Demo ===\n\n");

    /* 1. Direct use of PartialMemStream (opaque handle, ctor/dtor, methods) */
    PartialMemStream *stream = partial_mem_stream_create(8u);
    if (stream == NULL) {
        fprintf(stderr, "Failed to create PartialMemStream\n");
        return 1;
    }

    partial_mem_stream_write_str(stream, "UNIX-style ");
    partial_mem_stream_write_str(stream, "handle-oriented C stream.");

    printf("[MemStream] len=%zu, capacity=%zu\n",
           partial_mem_stream_len(stream),
           partial_mem_stream_capacity(stream));

    char buf[64];
    size_t n = partial_mem_stream_read(stream, buf, sizeof(buf) - 1u);
    buf[n] = '\0';
    printf("[MemStream] read(%zu bytes): \"%s\"\n\n", n, buf);

    partial_mem_stream_destroy(stream);

    /* 2. PartialLogger (composition: owns a PartialMemStream internally) */
    PartialLogger *logger = partial_logger_create("KERNEL", PARTIAL_LOG_WARN);
    if (logger == NULL) {
        fprintf(stderr, "Failed to create PartialLogger\n");
        return 1;
    }

    partial_logger_info(logger, "probing memory bus (filtered out at WARN)");
    partial_logger_warn(logger, "legacy device fallback enabled");
    partial_logger_error(logger, "failed to mount secondary volume");

    partial_logger_set_min_level(logger, PARTIAL_LOG_INFO);
    partial_logger_info(logger, "recovery completed");

    printf("[Logger] accumulated output (%zu bytes):\n%s",
           partial_logger_len(logger),
           partial_logger_contents(logger));

    partial_logger_destroy(logger);
    return 0;
}
