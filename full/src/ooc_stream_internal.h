#ifndef OOC_STREAM_INTERNAL_H
#define OOC_STREAM_INTERNAL_H

#include "ooc_stream.h"

/*
 * Protected inheritance layout (internal to full/src/):
 * Keeping this header private preserves encapsulation on the public C ABI
 * while allowing concrete subclasses to embed `OocStream base;` as their
 * first struct member (C11 6.7.2.1p15 guarantees pointer interconvertibility).
 */
typedef struct OocStreamVTable {
    bool (*write)(OocStream *self, const void *data, size_t len);
    size_t (*read)(OocStream *self, void *out_buf, size_t len);
    void (*rewind)(OocStream *self);
    size_t (*len)(const OocStream *self);
    const char *(*type_name)(const OocStream *self);
    void (*destroy)(OocStream *self);
} OocStreamVTable;

struct OocStream {
    const OocStreamVTable *vtable;
    size_t bytes_written;
    size_t bytes_read;
};

/* Base constructor helper invoked by subclass constructors */
void ooc_stream_init(OocStream *self, const OocStreamVTable *vtable);

#endif /* OOC_STREAM_INTERNAL_H */
