#ifndef OOC_NULL_STREAM_H
#define OOC_NULL_STREAM_H

#include "ooc_export.h"
#include "ooc_stream.h"

OOC_EXTERN_C_BEGIN

/*
 * Concrete subclass of OocStream modeled after UNIX /dev/null:
 * Writes succeed and are discarded while base `bytes_written` still increments.
 */
typedef struct OocNullStream OocNullStream;

/* Constructors */
OOC_API OocNullStream *ooc_null_stream_create(void);
OOC_API OocStream *ooc_null_stream_create_as_stream(void);

/* Safe upcast to abstract base handle */
OOC_API OocStream *ooc_null_stream_as_stream(OocNullStream *self);

OOC_EXTERN_C_END

#endif /* OOC_NULL_STREAM_H */
