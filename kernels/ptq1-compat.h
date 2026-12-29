#pragma once
#include <stdalign.h>
#include <stddef.h>
#include <stdlib.h>
#if defined(_WIN32)
#  include <windows.h>
#  include <malloc.h>
static inline void * ptq1_aligned_alloc(size_t align, size_t size) { return _aligned_malloc(size, align); }
static inline void ptq1_aligned_free(void * p) { _aligned_free(p); }
#  define aligned_alloc(align, size) ptq1_aligned_alloc((align), (size))
#  if defined(__MINGW32__) && !defined(THREAD_POWER_THROTTLING_CURRENT_VERSION)
typedef struct { ULONG Version; ULONG ControlMask; ULONG StateMask; } THREAD_POWER_THROTTLING_STATE;
#    define THREAD_POWER_THROTTLING_CURRENT_VERSION 1
#    define THREAD_POWER_THROTTLING_EXECUTION_SPEED 0x1
#  endif
#else
static inline void ptq1_aligned_free(void * p) { free(p); }
#endif
#if defined(_MSC_VER)
#  define PTQ_INLINE static __forceinline
#else
#  define PTQ_INLINE static inline __attribute__((always_inline))
#endif
