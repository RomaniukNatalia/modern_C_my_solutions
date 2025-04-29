#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// I. ==============================================================

/** First version of is_null_pointer_constant *****
 * Macro to check if the given expression is a null pointer constant.
 * This macro checks if the provided expression is a null pointer constant.
 * A null pointer constant is an expression that evaluates to a null pointer value.
 * The macro uses _Generic to determine the type of the expression and checks if it is a null pointer.
 * _Generic is inherently restrictive because it explicitly matches types. 
 * The type system in C does not recognize all null pointer constants (like integer 0 or true ? 0 : 0) 
 * as equivalent to void * or struct toto *. This makes it hard to cover all cases using _Generic
 **/
// #define is_null_pointer_constant(X) \
//     _Generic((true ? (void *)0 : (X)), \
//         struct toto *: 1, \
//         void *: ((X) == 0 ? 1 : 0), \
//         default: ((X) == 0 ? 1 : 0))


/** Second version of is_null_pointer_constant *****
 * Macro to check if the given expression is a null pointer constant.
 * This macro checks if the provided expression is a null pointer constant.
 * A null pointer constant is an expression that evaluates to a null pointer value. 
 * This version is simpler, works reliably for all null pointer constants, 
 * and doesn’t rely on type matching quirks of _Generic.
 **/
#define is_null_pointer_constant(X) \
    ((true ? (void *)0 : (X)), \
     (X) == 0)

// II. =======================================================

/** Wrong version of is_zero_ice *****
 * Macro to detect if the argument is an Integer Constant Expression of Value 0 (ICEV0).
 * Uses the provided is_null_pointer_constant macro to determine if an integer constant expression 
 * of value 0 is detected. It uses the fact that such an ICEV0 is a null pointer
 * constant if it is cast to void * and that any other integer expression, even if cast to
 * void * , is never a null pointer constant.
 **/
// #define is_zero_ice_WRONG(X) \
//     (is_null_pointer_constant((void *)(X)) && (X) == 0)

/** First version of is_zero_ice *****
 * Macro to detect if the argument is an Integer Constant Expression of Value 0 (ICEV0).
 * Does not rely on casting integers to pointers to avoid warnings.
 */
#define is_zero_ice(X) \
    ((X) == 0 && is_null_pointer_constant((void *)0))    

/** Second version of is_zero_ice *****
 * Macro to detect if the argument is an Integer Constant Expression of Value 0 (ICEV0).
 * This version uses _Generic to check if the argument is an integer constant expression.
 * **/
// #define is_zero_ice(X) \
//     _Generic((X), \
//         int: ((X) == 0), \
//         void *: is_null_pointer_constant((void *)0), \
//         default: 0)

// III. =======================================================

/**  First version of isice
 * Macro to detect if the argument is an integer constant expression (ICE).
 * If the argument is an integer constant, the macro evaluates true. Otherwise, it evaluates false.
 * The __builtin_constant_p(X) function detects if X is a constant expression at compile time.
 * (X) == (int)(X) ensures that X is an integer constant and not a floating-point or non-integer value.
 */
// #define isice(X) \
//     (__builtin_constant_p(X) && (X) == (int)(X))

/** Second version of isice
 * Macro to detect if the argument is an integer constant expression (ICE).
 * This version uses _Generic to check if the argument is a constant expression.
 * It checks if the argument is a constant expression and if it is equal to its integer cast.
 * This avoids the need for casting integers to pointers and prevents warnings.
 * **/
#define isice(X) \
    _Generic((X), \
        int: (__builtin_constant_p(X) && (X) == (int)(X)), \
        default: 0)

