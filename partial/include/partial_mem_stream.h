#ifndef OOC_PARTIAL_MEM_STREAM_H
#define OOC_PARTIAL_MEM_STREAM_H

#include <stdbool.h>
#include <stddef.h>

/*
 * Opaque handle (encapsulation):
 * Callers only see this forward declaration; the struct layout is hidden in
 * partial_mem_stream.c so internal buffer invariants cannot be bypassed.
 */
typedef struct PartialMemStream PartialMemStream;

/* Constructor & destructor */
PartialMemStream *partial_mem_stream_create(size_t initial_capacity);
void partial_mem_stream_destroy(PartialMemStream *self);

/* Methods (first parameter is always `self`) */
bool partial_mem_stream_write(PartialMemStream *self, const void *data, size_t len);
bool partial_mem_stream_write_str(PartialMemStream *self, const char *str);
size_t partial_mem_stream_read(PartialMemStream *self, void *out_buf, size_t len);
void partial_mem_stream_rewind(PartialMemStream *self);

/* Read-only accessors (`const self`) */
size_t partial_mem_stream_len(const PartialMemStream *self);
size_t partial_mem_stream_capacity(const PartialMemStream *self);
size_t partial_mem_stream_tell(const PartialMemStream *self);
const char *partial_mem_stream_cstr(const PartialMemStream *self);

#endif /* OOC_PARTIAL_MEM_STREAM_H */
