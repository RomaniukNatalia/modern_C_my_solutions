#include "macros_19.h"

int main() {
    printf("|-----------------------------------------------|\n");
    printf("|I. Examples of usage of tozero and tonull macros|\n");
    printf("|-----------------------------------------------|\n");
    // Examples of using tozero
    int x = tozero(int);          // Zero for type int
    float y = tozero(float);      // Zero for type float
    double z = tozero(double);    // Zero for type double
    int zero_exp = tozero(42);    // Zero of the same type as the expression (int)

    // Examples of using tonull
    int *p = tonull(int *);       // Null pointer for type int *
    float *q = tonull(float *);   // Null pointer for type float *
    void *r = tonull(void *);     // Null pointer for type void *
    int *null_exp = tonull(p);    // Null pointer of the same type as the expression

    // Outputs
    printf("Zero of type int: %d\n", x);
    printf("Zero of type float: %f\n", y);
    printf("Zero of type double: %f\n", z);
    printf("Zero of type (expression 42): %d\n", zero_exp);
    printf("Null pointer of type int *: %p\n", (void *)p);
    printf("Null pointer of type float *: %p\n", (void *)q);
    printf("Null pointer of type void *: %p\n", r);
    printf("Null pointer of type (expression p): %p\n", (void *)null_exp);

    printf("|-----------------------------------------------|\n");
    printf("|II. Examples of usage of isinteger macro       |\n");
    printf("|-----------------------------------------------|\n");
    // Examples of isinteger macro usage

    // Integer types
    printf("Is int an integer type? %s\n", isinteger(42) ? "Yes" : "No");
    printf("Is short an integer type? %s\n", isinteger((short)42) ? "Yes" : "No");
    printf("Is long an integer type? %s\n", isinteger((long)42) ? "Yes" : "No");
    printf("Is long long an integer type? %s\n", isinteger((long long)42) ? "Yes" : "No");

    // Floating-point types
    printf("Is float an integer type? %s\n", isinteger(3.14f) ? "Yes" : "No");
    printf("Is double an integer type? %s\n", isinteger(3.14) ? "Yes" : "No");

    // Pointers
    int var = 42;
    printf("Is int * an integer type? %s\n", isinteger(&var) ? "Yes" : "No");

    // Character type
    printf("Is char an integer type? %s\n", isinteger('A') ? "Yes" : "No");

    // Non-integer type (e.g., void)
    printf("Is void an integer type? %s\n", isinteger((void *)0) ? "Yes" : "No");
    
    printf("|-------------------------------------|\n");
    printf("|III. Examples of usage of isvla macro|\n");
    printf("|-------------------------------------|\n");
    // Non-VLA example
    int fixed_array[10]; // Fixed-size array
    printf("Is fixed_array a VLA? %s\n", isvla(fixed_array) ? "Yes" : "No");

    // VLA example
    int n = 5;
    int vla_array[n]; // Variable-length array
    printf("Is vla_array a VLA? %s\n", isvla(vla_array) ? "Yes" : "No");

    // Non-array type
    int scalar = 42;
    printf("Is scalar a VLA? %s\n", isvla(scalar) ? "Yes" : "No");

    // Fixed-size array of structs
    struct example {
        int x;
    };
    struct example struct_array[10]; // Fixed-size array
    printf("Is struct_array a VLA? %s\n", isvla(struct_array) ? "Yes" : "No");

    printf("|------------------------------------------------------------------------------------------|\n");
    printf("|IV. Examples of usage of is_const_target, is_volatile_target, is_const, is_volatile macros|\n");
    printf("|------------------------------------------------------------------------------------------|\n");
    int xx = 42;
    int *pp = &xx;              /* pointer to non‑const int */
    const int *pp_const = &xx;    /* pointer to const int */
    int * const pptr = &xx;      /* const pointer to int */
    int * volatile vptr = &xx;   /* volatile pointer to int */

    printf("int xx = %d\n", xx);
    printf("int *pp = &xx;              /* pointer to non‑const int */\n");
    printf("const int *pp_const = &xx;    /* pointer to const int */\n");
    printf("int * const pptr = &xx;      /* const pointer to int */\n");
    printf("int * volatile vptr = &xx;   /* volatile pointer to int */\n");

    printf("\nFor pointer target types:\n");
    /* p points to int, so *(p) is int.
       Compare int* with const int* → not identical → returns 0. */
    printf("is_const_target(pp)       = %d\n", is_const_target(pp));       // Expect 0.
    /* p_const points to const int, so *(p_const) is const int.
       Then const(const int) collapses to const int: the types match → returns 1. */
    printf("is_const_target(pp_const) = %d\n", is_const_target(pp_const)); // Expect 1.
    /* p points to int, so *(p) is int.
       Compare int* with volatile int* → not identical → returns 0. */
    printf("is_volatile_target(pp)    = %d\n", is_volatile_target(pp));    // Expect 0.
    /* vptr is a volatile pointer to int, yet its target is int.
       Accordingly, *(vptr) is int; int* and volatile int* differ → returns 0. */
    printf("is_volatile_target(vptr)  = %d\n", is_volatile_target(vptr)); // Expect 0.

    printf("\nFor pointer itself:\n");
    /* p is an int* (unqualified);
       Compare int* with const int* → not identical → returns 0. */
    printf("is_const(pp)             = %d\n", is_const(pp));       // Expect 0.
    /* pptr is declared as int * const;
       Compare its type with const (int * const) → same type → returns 1. */
    printf("is_const(pptr)           = %d\n", is_const(pptr));    // Expect 1.
    /* p is an int* (unqualified);
       Compare int* with volatile int* → returns 0. */
    printf("is_volatile(pp)          = %d\n", is_volatile(pp));    // Expect 0.
    /* vptr is int * volatile;
       Compare its type with volatile (int * volatile) → same type → returns 1. */
    printf("is_volatile(vptr)        = %d\n", is_volatile(vptr)); // Expect 1.

    printf("|-----------------------------------------------------|\n");
    printf("|V. Examples of usage of is_potentially_negative macro|\n");
    printf("|-----------------------------------------------------|\n");
    printf("is_potentially_negative(int)            = %d\n", is_potentially_negative(int));           // Expected: 1
    printf("is_potentially_negative(unsigned int)   = %d\n", is_potentially_negative(unsigned int));  // Expected: 0

    /* Plain char is implementation-defined:
       On some systems plain char is signed (result 1), on others it is unsigned (result 0) */
    printf("is_potentially_negative(char)           = %d\n", is_potentially_negative(char));
    
    /* Explicit signed/unsigned char tests */
    printf("is_potentially_negative(signed char)    = %d\n", is_potentially_negative(signed char));   // Expected: 1
    printf("is_potentially_negative(unsigned char)  = %d\n", is_potentially_negative(unsigned char)); // Expected: 0

    /* Floating point types are signed types */
    printf("is_potentially_negative(float)          = %d\n", is_potentially_negative(float));         // Expected: 1
    printf("is_potentially_negative(double)         = %d\n", is_potentially_negative(double));        // Expected: 1
    printf("is_potentially_negative(long double)    = %d\n", is_potentially_negative(long double));   // Expected: 1

    printf("--------------------------------------------------------|\n");
    printf("|VI. Examples of usage of issigned and isunsigned macros|\n");
    printf("|-------------------------------------------------------|\n");
    /* Test signed types */
    printf("issigned(signed char)    = %d\n", issigned(signed char));   // 1
    printf("issigned(short)          = %d\n", issigned(short));         // 1
    printf("issigned(int)            = %d\n", issigned(int));           // 1
    printf("issigned(long)           = %d\n", issigned(long));          // 1
    printf("issigned(long long)      = %d\n", issigned(long long));     // 1

    /* Test unsigned types */
    printf("isunsigned(unsigned char)  = %d\n", isunsigned(unsigned char));   // 1
    printf("isunsigned(unsigned short) = %d\n", isunsigned(unsigned short));  // 1
    printf("isunsigned(unsigned int)   = %d\n", isunsigned(unsigned int));    // 1
    printf("isunsigned(unsigned long)  = %d\n", isunsigned(unsigned long));   // 1
    printf("isunsigned(unsigned long long) = %d\n", isunsigned(unsigned long long)); // 1

    /* Test types that should not be identified */
    printf("issigned(unsigned int)    = %d\n", issigned(unsigned int));   // 0
    printf("isunsigned(int)          = %d\n", isunsigned(int));         // 0
    printf("issigned(char)           = %d\n", issigned(char));          // 0 (plain char is not handled)
    printf("isunsigned(char)         = %d\n", isunsigned(char));        // 0
    printf("issigned(float)          = %d\n", issigned(float));         // 0 (floating-point)
    printf("isunsigned(float)        = %d\n", isunsigned(float));       // 0
    printf("issigned(void *)         = %d\n", issigned(void *));        // 0 (pointer)
    printf("isunsigned(void *)       = %d\n", isunsigned(void *));      // 0
    
    printf("|-----------------------------------------------------------|\n");
    printf("|VII. Examples of usage of is_void_target and is_void macros|\n");
    printf("|-----------------------------------------------------------|\n");
    void *vp = NULL;
    int *ip = NULL;
    printf("void *vp = NULL;\n");
    printf("int *ip = NULL;\n");

    /* Testing is_void_target: */
    printf("is_void_target(vp) = %d\n", is_void_target(vp));   // Expected: 1 (vp is void*)
    printf("is_void_target(ip) = %d\n", is_void_target(ip));   // Expected: 0 (ip is int*)

    /* Testing is_void:
       A call to a void-returning function is an expression of type void.
       Note: Although you cannot “print” a void value, the macro is only checking its type.
    */
    printf("\nvoid do_void(void){}\n");
    printf("is_void(do_void()) = %d\n", is_void(do_void()));   // Expected: 1

    /* A non-void expression: */
    int value = 123;

    printf("\nint value = 123;\n");
    printf("is_void(value)     = %d\n", is_void(value));        // Expected: 0

    return 0;
}
