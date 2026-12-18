#include "ooc_formatter.h"

#include <stddef.h>

const char *ooc_log_level_name(OocLogLevel level) {
    switch (level) {
        case OOC_LOG_INFO:
            return "INFO";
        case OOC_LOG_WARN:
            return "WARN";
        case OOC_LOG_ERROR:
            return "ERROR";
        default:
            return "UNKNOWN";
    }
}

bool ooc_formatter_format(const OocFormatter *self,
                          OocStream *out,
                          OocLogLevel level,
                          const char *prefix,
                          const char *message) {
    if (self == NULL || self->vtable == NULL || self->vtable->format == NULL) {
        return false;
    }
    if (out == NULL || message == NULL) {
        return false;
    }
    return self->vtable->format(self->ctx, out, level, prefix, message);
}

void ooc_formatter_destroy(OocFormatter *self) {
    if (self == NULL) {
        return;
    }
    if (self->vtable != NULL && self->vtable->destroy != NULL) {
        self->vtable->destroy(self->ctx);
    }
    self->ctx = NULL;
    self->vtable = NULL;
}

static bool plain_format(const void *ctx,
                         OocStream *out,
                         OocLogLevel level,
                         const char *prefix,
                         const char *message) {
    const char *tag = ooc_log_level_name(level);
    (void)ctx;

    if (prefix != NULL && prefix[0] != '\0') {
        if (!ooc_stream_write_str(out, "[") ||
            !ooc_stream_write_str(out, prefix) ||
            !ooc_stream_write_str(out, "]")) {
            return false;
        }
    }

    return ooc_stream_write_str(out, "[") &&
           ooc_stream_write_str(out, tag) &&
           ooc_stream_write_str(out, "] ") &&
           ooc_stream_write_str(out, message) &&
           ooc_stream_write_str(out, "\n");
}

static bool kv_format(const void *ctx,
                      OocStream *out,
                      OocLogLevel level,
                      const char *prefix,
                      const char *message) {
    const char *tag = ooc_log_level_name(level);
    (void)ctx;

    if (!ooc_stream_write_str(out, "level=") ||
        !ooc_stream_write_str(out, tag)) {
        return false;
    }

    if (prefix != NULL && prefix[0] != '\0') {
        if (!ooc_stream_write_str(out, " prefix=") ||
            !ooc_stream_write_str(out, prefix)) {
            return false;
        }
    }

    return ooc_stream_write_str(out, " msg=\"") &&
           ooc_stream_write_str(out, message) &&
           ooc_stream_write_str(out, "\"\n");
}

static const OocFormatterVTable OOC_PLAIN_FORMATTER_VTABLE = {
    .format = plain_format,
    .destroy = NULL
};

static const OocFormatterVTable OOC_KV_FORMATTER_VTABLE = {
    .format = kv_format,
    .destroy = NULL
};

OocFormatter ooc_formatter_plain(void) {
    OocFormatter f = { NULL, &OOC_PLAIN_FORMATTER_VTABLE };
    return f;
}

OocFormatter ooc_formatter_kv(void) {
    OocFormatter f = { NULL, &OOC_KV_FORMATTER_VTABLE };
    return f;
}

OocFormatter ooc_formatter_from_kind(OocFormatterKind kind) {
    if (kind == OOC_FORMATTER_KEY_VALUE) {
        return ooc_formatter_kv();
    }
    return ooc_formatter_plain();
}
