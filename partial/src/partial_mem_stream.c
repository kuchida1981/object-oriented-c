#include "partial_mem_stream.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define PARTIAL_MEM_STREAM_DEFAULT_CAP ((size_t)64)

/* Private class representation (hidden from public header) */
struct PartialMemStream {
    unsigned char *data;
    size_t len;
    size_t cap;
    size_t read_pos;
};

/* Internal two-phase lifecycle helpers: init / deinit */
static bool partial_mem_stream_init(PartialMemStream *self, size_t initial_capacity) {
    size_t cap = (initial_capacity > 0u) ? initial_capacity : PARTIAL_MEM_STREAM_DEFAULT_CAP;

    if (cap > SIZE_MAX - 1u) {
        return false;
    }

    self->data = (unsigned char *)malloc(cap + 1u);
    if (self->data == NULL) {
        return false;
    }

    self->data[0] = '\0';
    self->len = 0u;
    self->cap = cap;
    self->read_pos = 0u;
    return true;
}

static void partial_mem_stream_deinit(PartialMemStream *self) {
    free(self->data);
    self->data = NULL;
    self->len = 0u;
    self->cap = 0u;
    self->read_pos = 0u;
}

static bool partial_mem_stream_reserve(PartialMemStream *self, size_t required) {
    size_t new_cap;
    unsigned char *grown;

    if (required <= self->cap) {
        return true;
    }
    if (required > SIZE_MAX - 1u) {
        return false;
    }

    new_cap = (self->cap > 0u) ? self->cap : PARTIAL_MEM_STREAM_DEFAULT_CAP;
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

PartialMemStream *partial_mem_stream_create(size_t initial_capacity) {
    PartialMemStream *self = (PartialMemStream *)malloc(sizeof(*self));
    if (self == NULL) {
        return NULL;
    }

    if (!partial_mem_stream_init(self, initial_capacity)) {
        free(self);
        return NULL;
    }

    return self;
}

void partial_mem_stream_destroy(PartialMemStream *self) {
    if (self == NULL) {
        return;
    }
    partial_mem_stream_deinit(self);
    free(self);
}

bool partial_mem_stream_write(PartialMemStream *self, const void *data, size_t len) {
    if (self == NULL) {
        return false;
    }
    if (len == 0u) {
        return true;
    }
    if (data == NULL) {
        return false;
    }
    if (len > SIZE_MAX - self->len) {
        return false;
    }

    if (!partial_mem_stream_reserve(self, self->len + len)) {
        return false;
    }

    memcpy(self->data + self->len, data, len);
    self->len += len;
    self->data[self->len] = '\0';
    return true;
}

bool partial_mem_stream_write_str(PartialMemStream *self, const char *str) {
    if (self == NULL || str == NULL) {
        return false;
    }
    return partial_mem_stream_write(self, str, strlen(str));
}

size_t partial_mem_stream_read(PartialMemStream *self, void *out_buf, size_t len) {
    size_t available;
    size_t to_read;

    if (self == NULL || len == 0u || out_buf == NULL) {
        return 0u;
    }
    if (self->read_pos >= self->len) {
        return 0u;
    }

    available = self->len - self->read_pos;
    to_read = (len < available) ? len : available;

    memcpy(out_buf, self->data + self->read_pos, to_read);
    self->read_pos += to_read;
    return to_read;
}

void partial_mem_stream_rewind(PartialMemStream *self) {
    if (self == NULL) {
        return;
    }
    self->read_pos = 0u;
}

size_t partial_mem_stream_len(const PartialMemStream *self) {
    return (self != NULL) ? self->len : 0u;
}

size_t partial_mem_stream_capacity(const PartialMemStream *self) {
    return (self != NULL) ? self->cap : 0u;
}

size_t partial_mem_stream_tell(const PartialMemStream *self) {
    return (self != NULL) ? self->read_pos : 0u;
}

const char *partial_mem_stream_cstr(const PartialMemStream *self) {
    return (self != NULL) ? (const char *)self->data : NULL;
}
