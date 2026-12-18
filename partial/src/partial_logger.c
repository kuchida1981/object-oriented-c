#include "partial_logger.h"
#include "partial_mem_stream.h"

#include <stdlib.h>
#include <string.h>

#define PARTIAL_LOGGER_INITIAL_STREAM_CAP ((size_t)128)

/*
 * Private class representation demonstrating composition:
 * PartialLogger owns a PartialMemStream instance and manages its lifetime.
 */
struct PartialLogger {
    PartialMemStream *stream;
    char *prefix;
    PartialLogLevel min_level;
};

static char *partial_copy_cstr(const char *src) {
    size_t len = strlen(src);
    char *copy = (char *)malloc(len + 1u);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, src, len + 1u);
    return copy;
}

static const char *partial_level_tag(PartialLogLevel level) {
    switch (level) {
        case PARTIAL_LOG_INFO:
            return "INFO";
        case PARTIAL_LOG_WARN:
            return "WARN";
        case PARTIAL_LOG_ERROR:
            return "ERROR";
        default:
            return "UNKNOWN";
    }
}

static bool partial_logger_init(PartialLogger *self,
                                const char *prefix,
                                PartialLogLevel min_level) {
    self->stream = partial_mem_stream_create(PARTIAL_LOGGER_INITIAL_STREAM_CAP);
    if (self->stream == NULL) {
        return false;
    }

    if (prefix != NULL && prefix[0] != '\0') {
        self->prefix = partial_copy_cstr(prefix);
        if (self->prefix == NULL) {
            partial_mem_stream_destroy(self->stream);
            self->stream = NULL;
            return false;
        }
    } else {
        self->prefix = NULL;
    }

    self->min_level = min_level;
    return true;
}

static void partial_logger_deinit(PartialLogger *self) {
    partial_mem_stream_destroy(self->stream);
    self->stream = NULL;
    free(self->prefix);
    self->prefix = NULL;
}

PartialLogger *partial_logger_create(const char *prefix, PartialLogLevel min_level) {
    PartialLogger *self = (PartialLogger *)malloc(sizeof(*self));
    if (self == NULL) {
        return NULL;
    }

    if (!partial_logger_init(self, prefix, min_level)) {
        free(self);
        return NULL;
    }

    return self;
}

void partial_logger_destroy(PartialLogger *self) {
    if (self == NULL) {
        return;
    }
    partial_logger_deinit(self);
    free(self);
}

bool partial_logger_log(PartialLogger *self, PartialLogLevel level, const char *message) {
    const char *tag;

    if (self == NULL || message == NULL) {
        return false;
    }
    if (level < self->min_level) {
        return true;
    }

    tag = partial_level_tag(level);

    if (self->prefix != NULL) {
        if (!partial_mem_stream_write_str(self->stream, "[") ||
            !partial_mem_stream_write_str(self->stream, self->prefix) ||
            !partial_mem_stream_write_str(self->stream, "]")) {
            return false;
        }
    }

    return partial_mem_stream_write_str(self->stream, "[") &&
           partial_mem_stream_write_str(self->stream, tag) &&
           partial_mem_stream_write_str(self->stream, "] ") &&
           partial_mem_stream_write_str(self->stream, message) &&
           partial_mem_stream_write_str(self->stream, "\n");
}

bool partial_logger_info(PartialLogger *self, const char *message) {
    return partial_logger_log(self, PARTIAL_LOG_INFO, message);
}

bool partial_logger_warn(PartialLogger *self, const char *message) {
    return partial_logger_log(self, PARTIAL_LOG_WARN, message);
}

bool partial_logger_error(PartialLogger *self, const char *message) {
    return partial_logger_log(self, PARTIAL_LOG_ERROR, message);
}

void partial_logger_set_min_level(PartialLogger *self, PartialLogLevel min_level) {
    if (self == NULL) {
        return;
    }
    self->min_level = min_level;
}

PartialLogLevel partial_logger_min_level(const PartialLogger *self) {
    return (self != NULL) ? self->min_level : PARTIAL_LOG_INFO;
}

const char *partial_logger_contents(const PartialLogger *self) {
    return (self != NULL) ? partial_mem_stream_cstr(self->stream) : NULL;
}

size_t partial_logger_len(const PartialLogger *self) {
    return (self != NULL) ? partial_mem_stream_len(self->stream) : 0u;
}
