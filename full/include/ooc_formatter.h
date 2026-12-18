#ifndef OOC_FORMATTER_H
#define OOC_FORMATTER_H

#include "ooc_export.h"
#include "ooc_stream.h"

#include <stdbool.h>

OOC_EXTERN_C_BEGIN

typedef enum OocLogLevel {
    OOC_LOG_INFO = 0,
    OOC_LOG_WARN = 1,
    OOC_LOG_ERROR = 2
} OocLogLevel;

/* FFI-friendly selector for built-in formatter implementations */
typedef enum OocFormatterKind {
    OOC_FORMATTER_PLAIN = 0,
    OOC_FORMATTER_KEY_VALUE = 1
} OocFormatterKind;

/*
 * Fat-pointer interface pattern:
 * Unlike OocStream (single inheritance via struct embedding), any independent
 * type can implement OocFormatter simply by providing a context pointer and a
 * vtable implementing `format` (and optionally `destroy`).
 */
typedef struct OocFormatterVTable {
    bool (*format)(const void *ctx,
                   OocStream *out,
                   OocLogLevel level,
                   const char *prefix,
                   const char *message);
    void (*destroy)(void *ctx);
} OocFormatterVTable;

typedef struct OocFormatter {
    void *ctx;
    const OocFormatterVTable *vtable;
} OocFormatter;

/* Utility & interface dispatch helpers */
OOC_API const char *ooc_log_level_name(OocLogLevel level);
OOC_API bool ooc_formatter_format(const OocFormatter *self,
                                  OocStream *out,
                                  OocLogLevel level,
                                  const char *prefix,
                                  const char *message);
OOC_API void ooc_formatter_destroy(OocFormatter *self);

/* Built-in concrete formatter factories */
OOC_API OocFormatter ooc_formatter_plain(void);
OOC_API OocFormatter ooc_formatter_kv(void);
OOC_API OocFormatter ooc_formatter_from_kind(OocFormatterKind kind);

OOC_EXTERN_C_END

#endif /* OOC_FORMATTER_H */
