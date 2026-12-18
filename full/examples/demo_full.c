#include "ooc_formatter.h"
#include "ooc_logger.h"
#include "ooc_mem_stream.h"
#include "ooc_null_stream.h"
#include "ooc_ring_stream.h"
#include "ooc_static_poly.h"
#include "ooc_stream.h"

#include <stdbool.h>
#include <stdio.h>

int main(void) {
    printf("=== Full OOP in C: Inheritance, VTable, Interface, _Generic ===\n\n");

    /* 1. Single inheritance & dynamic polymorphism (vtable dispatch) */
    printf("[1] Dynamic polymorphism across OocStream* array:\n");
    OocStream *streams[3];
    streams[0] = ooc_mem_stream_create_as_stream(8u);
    streams[1] = ooc_ring_stream_create_as_stream(12u);
    streams[2] = ooc_null_stream_create_as_stream();

    for (size_t i = 0u; i < 3u; i++) {
        char preview[64];
        ooc_stream_write_str(streams[i], "UNIX-VFS-1979::payload");
        size_t n = ooc_stream_read(streams[i], preview, sizeof(preview) - 1u);
        preview[n] = '\0';

        printf("  %-14s | written=%2zu | retained=%2zu | read=\"%s\"\n",
               ooc_stream_type_name(streams[i]),
               ooc_stream_bytes_written(streams[i]),
               ooc_stream_len(streams[i]),
               preview);

        /* Virtual destructor releases each subclass safely */
        ooc_stream_destroy(streams[i]);
    }
    printf("\n");

    /* 2. Fat-pointer interface swapping + OocLogger composition */
    printf("[2] Fat-pointer OocFormatter swapping with OocLogger:\n");
    OocMemStream *plain_sink = ooc_mem_stream_create(128u);
    OocMemStream *kv_sink = ooc_mem_stream_create(128u);

    OocLogger *plain_log = ooc_logger_create(
        ooc_mem_stream_as_stream(plain_sink), false, "VFS", OOC_LOG_INFO, ooc_formatter_plain());
    OocLogger *kv_log = ooc_logger_create(
        ooc_mem_stream_as_stream(kv_sink), false, "VFS", OOC_LOG_WARN, ooc_formatter_kv());

    ooc_logger_info(plain_log, "mounted rootfs read-only");
    ooc_logger_warn(plain_log, "inode table 85% full");

    ooc_logger_info(kv_log, "filtered out at WARN");
    ooc_logger_warn(kv_log, "inode table 85% full");
    ooc_logger_error(kv_log, "superblock checksum mismatch");

    printf("  PlainFormatter:\n%s", ooc_mem_stream_cstr(plain_sink));
    printf("  KeyValueFormatter:\n%s\n", ooc_mem_stream_cstr(kv_sink));

    ooc_logger_destroy(plain_log);
    ooc_logger_destroy(kv_log);
    ooc_stream_destroy(ooc_mem_stream_as_stream(plain_sink));
    ooc_stream_destroy(ooc_mem_stream_as_stream(kv_sink));

    /* 3. Static polymorphism via C11 _Generic */
    printf("[3] Static polymorphism via C11 _Generic (ooc_stream_write_val):\n");
    OocMemStream *metrics = ooc_mem_stream_create(64u);
    OocStream *ms = ooc_mem_stream_as_stream(metrics);
    int pid = 1024;
    double load = 1.75;
    bool healthy = true;

    ooc_stream_write_val(ms, "pid=");
    ooc_stream_write_val(ms, pid);
    ooc_stream_write_val(ms, " load=");
    ooc_stream_write_val(ms, load);
    ooc_stream_write_val(ms, " healthy=");
    ooc_stream_write_val(ms, healthy);

    printf("  %s\n", ooc_mem_stream_cstr(metrics));
    ooc_stream_destroy(ms);

    return 0;
}
