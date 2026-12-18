#ifndef OOC_EXPORT_H
#define OOC_EXPORT_H

/*
 * Cross-platform C ABI symbol visibility & C++ compatibility macros.
 * Only functions marked with OOC_API are exported from the ooc_full shared
 * library (default visibility is hidden).
 */
#if defined(_WIN32) || defined(__CYGWIN__)
#  if defined(OOC_FULL_BUILDING)
#    define OOC_API __declspec(dllexport)
#  else
#    define OOC_API __declspec(dllimport)
#  endif
#elif defined(__GNUC__) || defined(__clang__)
#  define OOC_API __attribute__((visibility("default")))
#else
#  define OOC_API
#endif

#ifdef __cplusplus
#  define OOC_EXTERN_C_BEGIN extern "C" {
#  define OOC_EXTERN_C_END   }
#else
#  define OOC_EXTERN_C_BEGIN
#  define OOC_EXTERN_C_END
#endif

#endif /* OOC_EXPORT_H */
