#include "ooc_ring_stream.h"
#include "ooc_stream_internal.h"

#include <stdlib.h>
#include <string.h>

#define OOC_RING_STREAM_DEFAULT_CAP ((size_t)64)

struct OocRingStream {
    OocStream base; /* Single inheritance: must be first member */
    unsigned char *buf;
    size_t cap;
    size_t head;
    size_t count;
    size_t read_offset;
};

static bool ring_v_write(OocStream *base, const void *data, size_t len) {
    OocRingStream *self = (OocRingStream *)base;
    const unsigned char *src = (const unsigned char *)data;
    size_t i;

    if (len >= self->cap) {
        memcpy(self->buf, src + (len - self->cap), self->cap);
        self->head = 0u;
        self->count = self->cap;
        self->read_offset = 0u;
        return true;
    }

    for (i = 0u; i < len; i++) {
        if (self->count < self->cap) {
            size_t write_idx = (self->head + self->count) % self->cap;
            self->buf[write_idx] = src[i];
            self->count++;
        } else {
            self->buf[self->head] = src[i];
            self->head = (self->head + 1u) % self->cap;
            if (self->read_offset > 0u) {
                self->read_offset--;
            }
        }
    }

    return true;
}

static size_t ring_v_read(OocStream *base, void *out_buf, size_t len) {
    OocRingStream *self = (OocRingStream *)base;
    unsigned char *dst = (unsigned char *)out_buf;
    size_t avail;
    size_t to_read;
    size_t i;

    if (self->read_offset >= self->count) {
        return 0u;
    }

    avail = self->count - self->read_offset;
    to_read = (len < avail) ? len : avail;

    for (i = 0u; i < to_read; i++) {
        size_t idx = (self->head + self->read_offset + i) % self->cap;
        dst[i] = self->buf[idx];
    }

    self->read_offset += to_read;
    return to_read;
}

static void ring_v_rewind(OocStream *base) {
    OocRingStream *self = (OocRingStream *)base;
    self->read_offset = 0u;
}

static size_t ring_v_len(const OocStream *base) {
    const OocRingStream *self = (const OocRingStream *)base;
    return self->count;
}

static const char *ring_v_type_name(const OocStream *base) {
    (void)base;
    return "OocRingStream";
}

static void ring_v_destroy(OocStream *base) {
    OocRingStream *self = (OocRingStream *)base;
    free(self->buf);
    self->buf = NULL;
    free(self);
}

static const OocStreamVTable OOC_RING_STREAM_VTABLE = {
    .write = ring_v_write,
    .read = ring_v_read,
    .rewind = ring_v_rewind,
    .len = ring_v_len,
    .type_name = ring_v_type_name,
    .destroy = ring_v_destroy
};

OocRingStream *ooc_ring_stream_create(size_t capacity) {
    size_t cap = (capacity > 0u) ? capacity : OOC_RING_STREAM_DEFAULT_CAP;
    OocRingStream *self = (OocRingStream *)malloc(sizeof(*self));
    if (self == NULL) {
        return NULL;
    }

    self->buf = (unsigned char *)malloc(cap);
    if (self->buf == NULL) {
        free(self);
        return NULL;
    }

    ooc_stream_init(&self->base, &OOC_RING_STREAM_VTABLE);
    self->cap = cap;
    self->head = 0u;
    self->count = 0u;
    self->read_offset = 0u;
    return self;
}

OocStream *ooc_ring_stream_create_as_stream(size_t capacity) {
    OocRingStream *self = ooc_ring_stream_create(capacity);
    return (self != NULL) ? &self->base : NULL;
}

OocStream *ooc_ring_stream_as_stream(OocRingStream *self) {
    return (self != NULL) ? &self->base : NULL;
}

size_t ooc_ring_stream_capacity(const OocRingStream *self) {
    return (self != NULL) ? self->cap : 0u;
}
