#ifndef OOC_RING_STREAM_H
#define OOC_RING_STREAM_H

#include "ooc_export.h"
#include "ooc_stream.h"

#include <stddef.h>

OOC_EXTERN_C_BEGIN

/*
 * Concrete subclass of OocStream backed by a fixed-capacity ring buffer.
 * When writes exceed capacity, the oldest bytes are overwritten so the latest
 * `capacity` bytes are always retained.
 */
typedef struct OocRingStream OocRingStream;

/* Constructors */
OOC_API OocRingStream *ooc_ring_stream_create(size_t capacity);
OOC_API OocStream *ooc_ring_stream_create_as_stream(size_t capacity);

/* Safe upcast to abstract base handle */
OOC_API OocStream *ooc_ring_stream_as_stream(OocRingStream *self);

/* Subclass-specific accessor */
OOC_API size_t ooc_ring_stream_capacity(const OocRingStream *self);

OOC_EXTERN_C_END

#endif /* OOC_RING_STREAM_H */
