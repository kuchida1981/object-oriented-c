#ifndef OOC_MEM_STREAM_H
#define OOC_MEM_STREAM_H

#include "ooc_export.h"
#include "ooc_stream.h"

#include <stddef.h>

OOC_EXTERN_C_BEGIN

/* Concrete subclass of OocStream backed by a dynamically growing buffer */
typedef struct OocMemStream OocMemStream;

/* Constructors */
OOC_API OocMemStream *ooc_mem_stream_create(size_t initial_capacity);
OOC_API OocStream *ooc_mem_stream_create_as_stream(size_t initial_capacity);

/* Safe upcast to abstract base handle */
OOC_API OocStream *ooc_mem_stream_as_stream(OocMemStream *self);

/* Subclass-specific accessors */
OOC_API const char *ooc_mem_stream_cstr(const OocMemStream *self);
OOC_API size_t ooc_mem_stream_capacity(const OocMemStream *self);

OOC_EXTERN_C_END

#endif /* OOC_MEM_STREAM_H */
