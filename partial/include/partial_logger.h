#ifndef OOC_PARTIAL_LOGGER_H
#define OOC_PARTIAL_LOGGER_H

#include <stdbool.h>
#include <stddef.h>

/*
 * Opaque handle (encapsulation & abstraction):
 * Callers interact with high-level logging operations without knowing that
 * PartialLogger composes a PartialMemStream internally.
 */
typedef struct PartialLogger PartialLogger;

typedef enum PartialLogLevel {
    PARTIAL_LOG_INFO = 0,
    PARTIAL_LOG_WARN = 1,
    PARTIAL_LOG_ERROR = 2
} PartialLogLevel;

/* Constructor & destructor */
PartialLogger *partial_logger_create(const char *prefix, PartialLogLevel min_level);
void partial_logger_destroy(PartialLogger *self);

/* Logging methods */
bool partial_logger_log(PartialLogger *self, PartialLogLevel level, const char *message);
bool partial_logger_info(PartialLogger *self, const char *message);
bool partial_logger_warn(PartialLogger *self, const char *message);
bool partial_logger_error(PartialLogger *self, const char *message);

/* Level configuration & read-only accessors */
void partial_logger_set_min_level(PartialLogger *self, PartialLogLevel min_level);
PartialLogLevel partial_logger_min_level(const PartialLogger *self);
const char *partial_logger_contents(const PartialLogger *self);
size_t partial_logger_len(const PartialLogger *self);

#endif /* OOC_PARTIAL_LOGGER_H */
