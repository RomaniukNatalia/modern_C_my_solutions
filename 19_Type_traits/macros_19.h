#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h> 
#include "../18_Integer_constant_expressions/macros_18.h"

// Challenge 19 (Type traits):
//I. ==============================================================

/**
 * Macro to provide a zero value of the same type as the given expression or type name.
 * @param XT The expression or type name.
 */
#define tozero(XT) \
    ((void)sizeof(XT), (typeof(XT))0)
    //((void)sizeof(XT), (__typeof__(XT))0)

/**
 * Macro to provide a null pointer value of the same type as the given pointer expression or type name.
 * @param XT The pointer expression or type name.
 */
#define tonull(XT) \
    ((void)sizeof(XT), (typeof(XT))NULL)
    //((void)sizeof(XT), (__typeof__(XT))NULL)

// II. =======================================================
/** First version of isinteger
 * Macro to determine if XT has an integer type.
 * Combines the tozero and is_zero_ice macros to test for integer types.
 */
// #define isinteger(XT) \
//     (__builtin_types_compatible_p(__typeof__(tozero(XT)), int) || \
//      __builtin_types_compatible_p(__typeof__(tozero(XT)), unsigned int) || \
//      __builtin_types_compatible_p(__typeof__(tozero(XT)), short) || \
//      __builtin_types_compatible_p(__typeof__(tozero(XT)), unsigned short) || \
//      __builtin_types_compatible_p(__typeof__(tozero(XT)), long) || \
//      __builtin_types_compatible_p(__typeof__(tozero(XT)), unsigned long) || \
//      __builtin_types_compatible_p(__typeof__(tozero(XT)), long long) || \
//      __builtin_types_compatible_p(__typeof__(tozero(XT)), unsigned long long) || \
//      __builtin_types_compatible_p(__typeof__(tozero(XT)), char) || \
//      __builtin_types_compatible_p(__typeof__(tozero(XT)), unsigned char))

/** Second version of isinteger
 * Macro to determine if XT has an integer type.
 * This version uses _Generic, tozero, and is_zero_ice to determine if the type is an integer.
 */
#define isinteger(XT) \
    _Generic((tozero(XT)), \
        int: is_zero_ice(tozero(XT)), \
        unsigned int: is_zero_ice(tozero(XT)), \
        short: is_zero_ice(tozero(XT)), \
        unsigned short: is_zero_ice(tozero(XT)), \
        long: is_zero_ice(tozero(XT)), \
        unsigned long: is_zero_ice(tozero(XT)), \
        long long: is_zero_ice(tozero(XT)), \
        unsigned long long: is_zero_ice(tozero(XT)), \
        char: is_zero_ice(tozero(XT)), \
        unsigned char: is_zero_ice(tozero(XT)), \
        default: 0)

//III. =======================================================
/**First version of isvla
 * Macro to detect whether XT is a Variable Length Array (VLA).
 * Checks if sizeof(XT) is NOT an integer constant expression using isice.
 * 
 */
#define isvla(XT) \
    (!isice(sizeof(XT)) && \
     (sizeof(XT) > 0) && \
     (__builtin_types_compatible_p(__typeof__(XT), int[sizeof(XT)]) || \
      __builtin_types_compatible_p(__typeof__(XT), unsigned int[sizeof(XT)]) || \
      __builtin_types_compatible_p(__typeof__(XT), short[sizeof(XT)]) || \
      __builtin_types_compatible_p(__typeof__(XT), unsigned short[sizeof(XT)]) || \
      __builtin_types_compatible_p(__typeof__(XT), long[sizeof(XT)]) || \
      __builtin_types_compatible_p(__typeof__(XT), unsigned long[sizeof(XT)]) || \
      __builtin_types_compatible_p(__typeof__(XT), long long[sizeof(XT)]) || \
      __builtin_types_compatible_p(__typeof__(XT), unsigned long long[sizeof(XT)]) || \
      __builtin_types_compatible_p(__typeof__(XT), char[sizeof(XT)]) || \
      __builtin_types_compatible_p(__typeof__(XT), unsigned char[sizeof(XT)])))

// Alternative version of isvla using __builtin_constant_p
//#define isvla(XT) (!__builtin_constant_p(sizeof(XT)))

// IV. =======================================================
/**
 * Macro to test if the target type of a pointer is const-qualified.
 * Evaluates true if the target type is const-qualified, otherwise false.
 */
#define is_const_target(XT) \
    __builtin_types_compatible_p( __typeof__(*(XT))*, const __typeof__(*(XT))* )

/**
 * Macro to test if the target type of a pointer is volatile-qualified.
 * Evaluates true if the target type is volatile-qualified, otherwise false.
 */
#define is_volatile_target(XT) \
    __builtin_types_compatible_p(__typeof__(*(XT))*, volatile __typeof__(*(XT))*)

/**
 * Macro to test if the argument itself is const-qualified.
 * Evaluates true if the argument is const-qualified, otherwise false.
 */
#define is_const(ptr) is_const_target(&(ptr))

/**
 * Macro to test if the argument itself is volatile-qualified.
 * Evaluates true if the argument is volatile-qualified, otherwise false.
 */
#define is_volatile(ptr) is_volatile_target(&(ptr))

// V. =======================================================
/* 
 * Macro that checks whether type T may represent negative values.
 * It works by comparing 0 and –1 converted to type T.
 * For signed types, 0 > (T)–1 is true, while for unsigned types (T)–1 becomes
 * a large positive number (due to modulo arithmetic), so 0 > (T)–1 is false.
 *
 * Note: Plain "char" may be signed or unsigned depending on the implementation.
 */
#define is_potentially_negative(T) (((T)0) > ((T)-1))

// VI. =======================================================
/* 
 * issigned(type)
 *   Evaluates to 1 if the given (unqualified) type is one of the signed integer types,
 *   and 0 otherwise.
 *
 * Note: plain char, floating-point types, pointers, or any user type not listed return 0.
 */
#define issigned(T) _Generic(((T)0),                        \
    signed char:       1,                                   \
    short:             1,                                   \
    int:               1,                                   \
    long:              1,                                   \
    long long:         1,                                   \
    unsigned char:     0,                                   \
    unsigned short:    0,                                   \
    unsigned int:      0,                                   \
    unsigned long:     0,                                   \
    unsigned long long:0,                                   \
    default:           0)

/* 
 * isunsigned(type)
 *   Evaluates to 1 if the given (unqualified) type is one of the unsigned integer types,
 *   and 0 otherwise.
 *
 * As above, types not explicitly listed (including plain char, floating-point, or pointer types)
 * return 0.
 */
#define isunsigned(T) _Generic(((T)0),                      \
    unsigned char:     1,                                   \
    unsigned short:    1,                                   \
    unsigned int:      1,                                   \
    unsigned long:     1,                                   \
    unsigned long long:1,                                   \
    signed char:       0,                                   \
    short:             0,                                   \
    int:               0,                                   \
    long:              0,                                   \
    long long:         0,                                   \
    default:           0)
// VII. =======================================================
/* 
 * is_void_target(ptr)
 *
 * Evaluates to 1 if (and only if) the pointer variable (ptr) is a pointer to void
 * (including cv‑qualified variants), and 0 otherwise.
 *
 * We use _Generic here to “match” only the following types:
 *   void *
 *   const void *
 *   volatile void *
 *   const volatile void *
 */
#define is_void_target(ptr) _Generic((ptr),         \
    void *:           1,                              \
    const void *:     1,                              \
    volatile void *:  1,                              \
    const volatile void *: 1,                         \
    default:          0)

/*
 * is_void(expr)
 *
 * Evaluates to 1 if the expression (expr) has type void and 0 otherwise.
 *
 * It compares the type of (expr) with void by means of __builtin_types_compatible_p.
 */
#define is_void(expr) __builtin_types_compatible_p(__typeof__(expr), void)

void do_void(void) {
    /* A function that returns void */
}

