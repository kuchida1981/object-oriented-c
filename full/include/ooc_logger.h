#ifndef OOC_LOGGER_H
#define OOC_LOGGER_H

#include "ooc_export.h"
#include "ooc_formatter.h"
#include "ooc_stream.h"

#include <stdbool.h>

OOC_EXTERN_C_BEGIN

/*
 * Opaque logger class demonstrating composition of an abstract base class
 * (OocStream*) and a fat-pointer interface (OocFormatter).
 */
typedef struct OocLogger OocLogger;

/*
 * Creates a logger writing to `stream` using `formatter`.
 * Ownership of `stream` (when `owns_stream` is true) and `formatter` transfers
 * to the logger only if creation succeeds (returns non-NULL).
 */
OOC_API OocLogger *ooc_logger_create(OocStream *stream,
                                     bool owns_stream,
                                     const char *prefix,
                                     OocLogLevel min_level,
                                     OocFormatter formatter);

/*
 * FFI-friendly factory using an enum selector instead of passing OocFormatter
 * by value, so foreign-language callers only need opaque pointers & primitives.
 */
OOC_API OocLogger *ooc_logger_create_builtin(OocStream *stream,
                                             bool owns_stream,
                                             const char *prefix,
                                             OocLogLevel min_level,
                                             OocFormatterKind formatter_kind);

/* Destructor: releases formatter, owned stream (if any), and logger itself */
OOC_API void ooc_logger_destroy(OocLogger *self);

/* Logging methods */
OOC_API bool ooc_logger_log(OocLogger *self, OocLogLevel level, const char *message);
OOC_API bool ooc_logger_info(OocLogger *self, const char *message);
OOC_API bool ooc_logger_warn(OocLogger *self, const char *message);
OOC_API bool ooc_logger_error(OocLogger *self, const char *message);

/* Configuration & accessors */
OOC_API void ooc_logger_set_min_level(OocLogger *self, OocLogLevel min_level);
OOC_API OocLogLevel ooc_logger_min_level(const OocLogger *self);
OOC_API OocStream *ooc_logger_stream(const OocLogger *self);

OOC_EXTERN_C_END

#endif /* OOC_LOGGER_H */
