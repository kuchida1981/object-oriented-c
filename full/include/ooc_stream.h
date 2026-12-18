#ifndef OOC_STREAM_H
#define OOC_STREAM_H

#include "ooc_export.h"

#include <stdbool.h>
#include <stddef.h>

OOC_EXTERN_C_BEGIN

/*
 * Abstract base class handle (encapsulation + dynamic polymorphism):
 * Callers hold an opaque OocStream* and invoke operations uniformly;
 * concrete behavior is dispatched at runtime through an internal vtable.
 */
typedef struct OocStream OocStream;

/* Virtual methods (dynamically dispatched via vtable) */
OOC_API bool ooc_stream_write(OocStream *self, const void *data, size_t len);
OOC_API bool ooc_stream_write_str(OocStream *self, const char *str);
OOC_API size_t ooc_stream_read(OocStream *self, void *out_buf, size_t len);
OOC_API void ooc_stream_rewind(OocStream *self);
OOC_API size_t ooc_stream_len(const OocStream *self);
OOC_API const char *ooc_stream_type_name(const OocStream *self);

/* Virtual destructor: safely releases any concrete subclass */
OOC_API void ooc_stream_destroy(OocStream *self);

/* Non-virtual base class accessors (shared base state) */
OOC_API size_t ooc_stream_bytes_written(const OocStream *self);
OOC_API size_t ooc_stream_bytes_read(const OocStream *self);

OOC_EXTERN_C_END

#endif /* OOC_STREAM_H */
