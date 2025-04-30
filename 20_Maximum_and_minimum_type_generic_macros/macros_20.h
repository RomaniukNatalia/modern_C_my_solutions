#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h> 
#include "../19_Type_traits/macros_19.h"

/* This macro is used to determine if a variable is negative.
 * It is a simple comparison that checks if the value is less than zero.
 * This macro is used in the MAX macro to determine if a value can be negative.
 */
#define isnegative(X) ((X) < 0)

/*
 * Improved MAX macro.
 *
 * We capture the two operands as _x and _y to ensure they’re evaluated only once.
 * Then we check—using isice—whether each operand is an ICE. (Only ICE of type int
 * will yield 1; non‑ICE or other types yield 0.) In combination with our trait
 * is_potentially_negative, we compute whether (at compile time) the type of _x or _y
 * can represent negative values.
 *
 * The branch structure is:
 *   • If one operand can be negative and the other “cannot” (i.e. is unsigned),
 *     then if the “potentially negative” value indeed is negative we immediately
 *     choose the non‑negative value. Otherwise, a normal comparison is made.
 *   • If both operands have the same signedness (both can be negative or both
 *     are unsigned), we simply choose the greater value.
 *
 * Since our properties are ICE whenever isice returns 1, compilers can eliminate
 * unreachable branches.
 */
#define MAX(X, Y)                                                             \
({                                                                            \
    __auto_type _x = (X);                                                     \
    __auto_type _y = (Y);                                                     \
    /* Check whether _x and _y are ICE (for integer types) */                 \
    const int _x_is_ice = isice(_x);                                          \
    const int _y_is_ice = isice(_y);                                          \
    /* Compute whether the types can be negative. In our context, these yield */\
    /* ICE values if the expressions are ICE, which aids branch elimination.  */\
    const int _x_can_be_neg = _x_is_ice ? is_potentially_negative(__typeof__(_x)) \
                                        : is_potentially_negative(__typeof__(_x));\
    const int _y_can_be_neg = _y_is_ice ? is_potentially_negative(__typeof__(_y)) \
                                        : is_potentially_negative(__typeof__(_y));\
    (_x_can_be_neg && !_y_can_be_neg)                                          \
        ? (isnegative(_x) ? _y : (_x < _y ? _y : _x))                          \
        : (!_x_can_be_neg && _y_can_be_neg)                                   \
             ? (isnegative(_y) ? _x : (_x < _y ? _y : _x))                     \
             : (_x < _y ? _y : _x);                                            \
})

/*
 * The minunsigned macro is used to determine the minimum of two unsigned
 * integer types. It uses the sizeof operator to compare the sizes of the two
 * types and returns the smaller one. The tozero macro is used to ensure that
 * the result is always non-negative.
 */
#define minunsigned(UT1, UT2) \
    ((sizeof(UT1) <= sizeof(UT2)) ? tozero(UT1) : tozero(UT2))

/*
    * The minreturn macro is used to determine the minimum of two values of
    * different types. It uses the issigned macro to check if the types are signed
    * or unsigned and returns the appropriate type based on the comparison.
    */
#define minreturn(X, Y) \
    ( (!issigned(__typeof__(X)) && !issigned(__typeof__(Y))) ?            \
         /* Both are unsigned: use the narrower unsigned type */           \
         minunsigned(__typeof__(X), __typeof__(Y)) :                         \
         /* At least one is signed: choose the signed one that is "wider"    \
            or, if only one is signed, choose that type. */                    \
         (issigned(__typeof__(X)) && ( !issigned(__typeof__(Y)) ||            \
          (sizeof(__typeof__(X)) >= sizeof(__typeof__(Y)) )) ?                \
             tozero(__typeof__(X)) :                                          \
             tozero(__typeof__(Y)) )                                          \
    )
/* The macro MIN computes the mathematically correct minimum of two integer
 * operands X and Y, even if they have different types. 
 * It captures the operands once, uses minreturn to determine a safe (and ICE) "zero"
 * whose type (result_t) is capable of holding the minimum.
 * This ensures proper signed vs. unsigned handling by: 
 * - Performing normal comparison when both values are signed. 
 * - Ensuring explicit signed-to-unsigned typecasting when mixed types are involved.
 */
#define MIN(X, Y) \
({ \
    __auto_type _x = (X); \
    __auto_type _y = (Y); \
    ((__typeof__(minreturn(_x, _y)))((issigned(__typeof__(_x)) && issigned(__typeof__(_y))) ? \
      ((_x < _y) ? _x : _y) : \
      (issigned(__typeof__(_x)) ? ((_x < (typeof(_x))_y) ? _x : _y) : \
      (( (typeof(_y))_x < _y) ? _x : _y)))); \
})





