#include "ooc_null_stream.h"
#include "ooc_stream_internal.h"

#include <stdlib.h>

struct OocNullStream {
    OocStream base; /* Single inheritance: must be first member */
};

static bool null_v_write(OocStream *base, const void *data, size_t len) {
    (void)base;
    (void)data;
    (void)len;
    return true;
}

static size_t null_v_read(OocStream *base, void *out_buf, size_t len) {
    (void)base;
    (void)out_buf;
    (void)len;
    return 0u;
}

static void null_v_rewind(OocStream *base) {
    (void)base;
}

static size_t null_v_len(const OocStream *base) {
    (void)base;
    return 0u;
}

static const char *null_v_type_name(const OocStream *base) {
    (void)base;
    return "OocNullStream";
}

static void null_v_destroy(OocStream *base) {
    OocNullStream *self = (OocNullStream *)base;
    free(self);
}

static const OocStreamVTable OOC_NULL_STREAM_VTABLE = {
    .write = null_v_write,
    .read = null_v_read,
    .rewind = null_v_rewind,
    .len = null_v_len,
    .type_name = null_v_type_name,
    .destroy = null_v_destroy
};

OocNullStream *ooc_null_stream_create(void) {
    OocNullStream *self = (OocNullStream *)malloc(sizeof(*self));
    if (self == NULL) {
        return NULL;
    }

    ooc_stream_init(&self->base, &OOC_NULL_STREAM_VTABLE);
    return self;
}

OocStream *ooc_null_stream_create_as_stream(void) {
    OocNullStream *self = ooc_null_stream_create();
    return (self != NULL) ? &self->base : NULL;
}

OocStream *ooc_null_stream_as_stream(OocNullStream *self) {
    return (self != NULL) ? &self->base : NULL;
}
