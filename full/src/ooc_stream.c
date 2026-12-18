#include "ooc_stream_internal.h"

#include <string.h>

void ooc_stream_init(OocStream *self, const OocStreamVTable *vtable) {
    if (self == NULL) {
        return;
    }
    self->vtable = vtable;
    self->bytes_written = 0u;
    self->bytes_read = 0u;
}

bool ooc_stream_write(OocStream *self, const void *data, size_t len) {
    if (self == NULL || self->vtable == NULL || self->vtable->write == NULL) {
        return false;
    }
    if (len == 0u) {
        return true;
    }
    if (data == NULL) {
        return false;
    }

    if (!self->vtable->write(self, data, len)) {
        return false;
    }

    self->bytes_written += len;
    return true;
}

bool ooc_stream_write_str(OocStream *self, const char *str) {
    if (self == NULL || str == NULL) {
        return false;
    }
    return ooc_stream_write(self, str, strlen(str));
}

size_t ooc_stream_read(OocStream *self, void *out_buf, size_t len) {
    size_t n;

    if (self == NULL || self->vtable == NULL || self->vtable->read == NULL) {
        return 0u;
    }
    if (len == 0u || out_buf == NULL) {
        return 0u;
    }

    n = self->vtable->read(self, out_buf, len);
    self->bytes_read += n;
    return n;
}

void ooc_stream_rewind(OocStream *self) {
    if (self == NULL || self->vtable == NULL || self->vtable->rewind == NULL) {
        return;
    }
    self->vtable->rewind(self);
}

size_t ooc_stream_len(const OocStream *self) {
    if (self == NULL || self->vtable == NULL || self->vtable->len == NULL) {
        return 0u;
    }
    return self->vtable->len(self);
}

const char *ooc_stream_type_name(const OocStream *self) {
    if (self == NULL || self->vtable == NULL || self->vtable->type_name == NULL) {
        return NULL;
    }
    return self->vtable->type_name(self);
}

void ooc_stream_destroy(OocStream *self) {
    if (self == NULL || self->vtable == NULL || self->vtable->destroy == NULL) {
        return;
    }
    self->vtable->destroy(self);
}

size_t ooc_stream_bytes_written(const OocStream *self) {
    return (self != NULL) ? self->bytes_written : 0u;
}

size_t ooc_stream_bytes_read(const OocStream *self) {
    return (self != NULL) ? self->bytes_read : 0u;
}
