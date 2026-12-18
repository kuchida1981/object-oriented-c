#include "ooc_mem_stream.h"
#include "ooc_stream_internal.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define OOC_MEM_STREAM_DEFAULT_CAP ((size_t)64)

/*
 * Single inheritance in C:
 * `OocStream base` MUST remain the very first member so `OocMemStream*` and
 * `OocStream*` can be converted cleanly in compliance with C11 6.7.2.1p15.
 */
struct OocMemStream {
    OocStream base;
    unsigned char *data;
    size_t len;
    size_t cap;
    size_t read_pos;
};

static bool ooc_mem_stream_reserve(OocMemStream *self, size_t required) {
    size_t new_cap;
    unsigned char *grown;

    if (required <= self->cap) {
        return true;
    }
    if (required > SIZE_MAX - 1u) {
        return false;
    }

    new_cap = (self->cap > 0u) ? self->cap : OOC_MEM_STREAM_DEFAULT_CAP;
    while (new_cap < required) {
        if (new_cap > (SIZE_MAX - 1u) / 2u) {
            new_cap = required;
            break;
        }
        new_cap *= 2u;
    }

    grown = (unsigned char *)realloc(self->data, new_cap + 1u);
    if (grown == NULL) {
        return false;
    }

    self->data = grown;
    self->cap = new_cap;
    return true;
}

/* vtable method overrides */
static bool mem_v_write(OocStream *base, const void *data, size_t len) {
    OocMemStream *self = (OocMemStream *)base;

    if (len > SIZE_MAX - self->len) {
        return false;
    }
    if (!ooc_mem_stream_reserve(self, self->len + len)) {
        return false;
    }

    memcpy(self->data + self->len, data, len);
    self->len += len;
    self->data[self->len] = '\0';
    return true;
}

static size_t mem_v_read(OocStream *base, void *out_buf, size_t len) {
    OocMemStream *self = (OocMemStream *)base;
    size_t avail;
    size_t to_read;

    if (self->read_pos >= self->len) {
        return 0u;
    }

    avail = self->len - self->read_pos;
    to_read = (len < avail) ? len : avail;

    memcpy(out_buf, self->data + self->read_pos, to_read);
    self->read_pos += to_read;
    return to_read;
}

static void mem_v_rewind(OocStream *base) {
    OocMemStream *self = (OocMemStream *)base;
    self->read_pos = 0u;
}

static size_t mem_v_len(const OocStream *base) {
    const OocMemStream *self = (const OocMemStream *)base;
    return self->len;
}

static const char *mem_v_type_name(const OocStream *base) {
    (void)base;
    return "OocMemStream";
}

static void mem_v_destroy(OocStream *base) {
    OocMemStream *self = (OocMemStream *)base;
    free(self->data);
    self->data = NULL;
    free(self);
}

static const OocStreamVTable OOC_MEM_STREAM_VTABLE = {
    .write = mem_v_write,
    .read = mem_v_read,
    .rewind = mem_v_rewind,
    .len = mem_v_len,
    .type_name = mem_v_type_name,
    .destroy = mem_v_destroy
};

OocMemStream *ooc_mem_stream_create(size_t initial_capacity) {
    size_t cap = (initial_capacity > 0u) ? initial_capacity : OOC_MEM_STREAM_DEFAULT_CAP;
    OocMemStream *self;

    if (cap > SIZE_MAX - 1u) {
        return NULL;
    }

    self = (OocMemStream *)malloc(sizeof(*self));
    if (self == NULL) {
        return NULL;
    }

    self->data = (unsigned char *)malloc(cap + 1u);
    if (self->data == NULL) {
        free(self);
        return NULL;
    }

    ooc_stream_init(&self->base, &OOC_MEM_STREAM_VTABLE);
    self->data[0] = '\0';
    self->len = 0u;
    self->cap = cap;
    self->read_pos = 0u;
    return self;
}

OocStream *ooc_mem_stream_create_as_stream(size_t initial_capacity) {
    OocMemStream *self = ooc_mem_stream_create(initial_capacity);
    return (self != NULL) ? &self->base : NULL;
}

OocStream *ooc_mem_stream_as_stream(OocMemStream *self) {
    return (self != NULL) ? &self->base : NULL;
}

const char *ooc_mem_stream_cstr(const OocMemStream *self) {
    return (self != NULL) ? (const char *)self->data : NULL;
}

size_t ooc_mem_stream_capacity(const OocMemStream *self) {
    return (self != NULL) ? self->cap : 0u;
}
