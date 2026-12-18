#include "ooc_static_poly.h"

#include <stdio.h>

bool ooc_stream_write_i32(OocStream *self, int value) {
    char buf[32];
    int n = snprintf(buf, sizeof(buf), "%d", value);
    if (n < 0 || (size_t)n >= sizeof(buf)) {
        return false;
    }
    return ooc_stream_write(self, buf, (size_t)n);
}

bool ooc_stream_write_f64(OocStream *self, double value) {
    char buf[64];
    int n = snprintf(buf, sizeof(buf), "%.2f", value);
    if (n < 0 || (size_t)n >= sizeof(buf)) {
        return false;
    }
    return ooc_stream_write(self, buf, (size_t)n);
}

bool ooc_stream_write_cstr(OocStream *self, const char *value) {
    return ooc_stream_write_str(self, value);
}

bool ooc_stream_write_bool(OocStream *self, bool value) {
    return ooc_stream_write_str(self, value ? "true" : "false");
}
