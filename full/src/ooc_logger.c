#include "ooc_logger.h"

#include <stdlib.h>
#include <string.h>

struct OocLogger {
    OocStream *stream;
    bool owns_stream;
    char *prefix;
    OocLogLevel min_level;
    OocFormatter formatter;
};

static char *ooc_copy_cstr(const char *src) {
    size_t len = strlen(src);
    char *copy = (char *)malloc(len + 1u);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, src, len + 1u);
    return copy;
}

OocLogger *ooc_logger_create(OocStream *stream,
                             bool owns_stream,
                             const char *prefix,
                             OocLogLevel min_level,
                             OocFormatter formatter) {
    OocLogger *self;

    if (stream == NULL || formatter.vtable == NULL || formatter.vtable->format == NULL) {
        return NULL;
    }

    self = (OocLogger *)malloc(sizeof(*self));
    if (self == NULL) {
        return NULL;
    }

    if (prefix != NULL && prefix[0] != '\0') {
        self->prefix = ooc_copy_cstr(prefix);
        if (self->prefix == NULL) {
            free(self);
            return NULL;
        }
    } else {
        self->prefix = NULL;
    }

    self->stream = stream;
    self->owns_stream = owns_stream;
    self->min_level = min_level;
    self->formatter = formatter;
    return self;
}

OocLogger *ooc_logger_create_builtin(OocStream *stream,
                                     bool owns_stream,
                                     const char *prefix,
                                     OocLogLevel min_level,
                                     OocFormatterKind formatter_kind) {
    return ooc_logger_create(stream,
                             owns_stream,
                             prefix,
                             min_level,
                             ooc_formatter_from_kind(formatter_kind));
}

void ooc_logger_destroy(OocLogger *self) {
    if (self == NULL) {
        return;
    }

    ooc_formatter_destroy(&self->formatter);
    if (self->owns_stream) {
        ooc_stream_destroy(self->stream);
    }
    self->stream = NULL;
    free(self->prefix);
    self->prefix = NULL;
    free(self);
}

bool ooc_logger_log(OocLogger *self, OocLogLevel level, const char *message) {
    if (self == NULL || message == NULL) {
        return false;
    }
    if (level < self->min_level) {
        return true;
    }
    return ooc_formatter_format(&self->formatter,
                                self->stream,
                                level,
                                self->prefix,
                                message);
}

bool ooc_logger_info(OocLogger *self, const char *message) {
    return ooc_logger_log(self, OOC_LOG_INFO, message);
}

bool ooc_logger_warn(OocLogger *self, const char *message) {
    return ooc_logger_log(self, OOC_LOG_WARN, message);
}

bool ooc_logger_error(OocLogger *self, const char *message) {
    return ooc_logger_log(self, OOC_LOG_ERROR, message);
}

void ooc_logger_set_min_level(OocLogger *self, OocLogLevel min_level) {
    if (self == NULL) {
        return;
    }
    self->min_level = min_level;
}

OocLogLevel ooc_logger_min_level(const OocLogger *self) {
    return (self != NULL) ? self->min_level : OOC_LOG_INFO;
}

OocStream *ooc_logger_stream(const OocLogger *self) {
    return (self != NULL) ? self->stream : NULL;
}
