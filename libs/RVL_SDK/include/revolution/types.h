#pragma once

typedef signed char s8;
typedef signed short s16;
typedef signed long s32;
typedef signed long long s64;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef unsigned long long u64;

typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile u64 vu64;
typedef volatile s8 vs8;
typedef volatile s16 vs16;
typedef volatile s32 vs32;
typedef volatile s64 vs64;

typedef float f32;
typedef double f64;
typedef volatile f32 vf32;
typedef volatile f64 vf64;

typedef int BOOL;

#ifndef NULL
#ifdef __cplusplus
#define NULL 0
#else
#define NULL ((void *)0)
#endif
#endif

#if defined(__INTELLISENSE__) || defined(__CLANGD__)
// TODO(KooShnoo): are we happy with this name?
#define __EDITOR_CHECKING__
#endif

// C++11 language features
#if defined(__cplusplus) && __cplusplus < 201103L
#ifdef __CWCC__
#define override
#define noexcept throw()
#define nullptr NULL
#elif defined(__EDITOR_CHECKING__)

#define allow_cpp11(expr) \
    _Pragma("clang diagnostic push") \
    _Pragma("clang diagnostic ignored \"-Wc++11-extensions\"") \
    expr \
    _Pragma("clang diagnostic pop") 

#define allow_cpp17(expr) \
    _Pragma("clang diagnostic push") \
    _Pragma("clang diagnostic ignored \"-Wc++17-extensions\"") \
    expr \
    _Pragma("clang diagnostic pop") 

#define override allow_cpp11(override)
#define auto allow_cpp11(auto)
const auto nullptr = __nullptr;
#else
// building with a non-codewarrior compiler is not supported yet
#error "non codewarrior compiler unsupported"
#endif
#endif

// Main static assert macro
#ifdef __EDITOR_CHECKING__
  #if !__has_extension(c_static_assert)
    #error "language server lacks `_Static_assert` support"
  #endif
  #define static_assert(cond) allow_cpp17(_Static_assert(cond))
#else
  #define STATIC_ASSERT_CONCAT(a, b) a##b
  #define STATIC_ASSERT_MAKE_NAME(line) STATIC_ASSERT_CONCAT(static_assertion_failed_at_line_, line)
  #define static_assert(cond) \
      typedef char STATIC_ASSERT_MAKE_NAME(__LINE__)[(cond) ? 1 : -1]
#endif

#define scoped_enum(name) namespace name { enum {
#define scoped_enum_end() };}


#ifdef __CWCC__
// codewarrior-specific syntax
#define AT_ADDRESS(addr) : (addr)
#define ASM_BLOCK asm
#elif defined(__EDITOR_CHECKING__)
// dummy implementations for editor tooling
#define AT_ADDRESS(addr)
#define asm
#define ASM_BLOCK(...)
#define __attribute__(x)
#define __declspec(x)
#else
// building with a non-codewarrior compiler is not supported yet
#error "workarounds for codewarrior's language extensions unimplemented"
#endif

#define NO_INLINE __attribute__((noinline))

#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif

#define ROUND_UP(x, align) (((x) + (align)-1) & (-(align)))
#define ROUND_UP_PTR(x, align)                                                 \
  ((void *)((((u32)(x)) + (align)-1) & (~((align)-1))))
