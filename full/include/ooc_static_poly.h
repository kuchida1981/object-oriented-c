#ifndef OOC_STATIC_POLY_H
#define OOC_STATIC_POLY_H

#include "ooc_export.h"
#include "ooc_stream.h"

#include <stdbool.h>

OOC_EXTERN_C_BEGIN

/* Typed write functions exported on the C ABI */
OOC_API bool ooc_stream_write_i32(OocStream *self, int value);
OOC_API bool ooc_stream_write_f64(OocStream *self, double value);
OOC_API bool ooc_stream_write_cstr(OocStream *self, const char *value);
OOC_API bool ooc_stream_write_bool(OocStream *self, bool value);

OOC_EXTERN_C_END

/*
 * Compile-time (static) polymorphism via C11 _Generic:
 * Selects the matching typed write function at compile time with zero runtime
 * dispatch overhead. Note: in C11, `true`/`false` macros expand to `int`, so
 * pass a `bool` variable or `(bool)true` to hit the `_Bool` branch.
 */
#if !defined(__cplusplus)
#define ooc_stream_write_val(stream, val)      \
    _Generic((val),                            \
        _Bool:        ooc_stream_write_bool,   \
        int:          ooc_stream_write_i32,    \
        double:       ooc_stream_write_f64,    \
        char *:       ooc_stream_write_cstr,   \
        const char *: ooc_stream_write_cstr    \
    )((stream), (val))
#endif

#endif /* OOC_STATIC_POLY_H */
