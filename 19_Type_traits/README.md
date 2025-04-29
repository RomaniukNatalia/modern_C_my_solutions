**Challenge 19 (Type traits).** *The typeof operator and _Generic in combination are quite powerful and can be used to provide type traits—that is, operations that can be used at compile time to query certain properties of types. This then allows us to implement type-generic features (such as the maximum or minimum of two values) more efficiently if the types of argument values fulfill certain conditions. In the following, the type-trait macros that you write should be able to accept as the argument XT either an expression (without exposed comma) or a type name and result in values of type bool that are themselves integer constant expressions:*
 - **I.** *As a warmup, write a macro **`tozero`** that uses **`typeof`** to provide a zero of the type of a given arithmetic expression or type name and a similar one **`tonull`** that provides a null pointer for pointer expressions or types. The result should never evaluate the argument **`XT`** and be an integer, arithmetic, or address constant expression, respectively, regardless of the circumstances.*
- **II.** **C23** *has many integer types (at least 139), so a complete listing of these types in generic selections is not feasible. Use **`tozero`** and **`is_zero_ice`** from [challenge 18]{https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/18_Integer_constant_expressions} to test whether XT has an integer type **`isinteger`**.*
- **III.** *Use **`isice`** from [challenge 18]{https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/18_Integer_constant_expressions} to detect whether **`XT`** is a **`VLA`**, **`isvla`**. Use the fact that **`sizeof`** for a **`VLA`** is never an integer constant expression.*
- **IV.** *For pointer types, write macros that test whether the target type is const- or volatile-qualified (**`is_const_target`** and **`is_volatile_target`**, respectively). Use these macros to test whether the argument itself is qualified, **`is_const`** and **`is_volatile`**.*
- **V.** *Write a macro **`is_potentially_negative`** that checks whether the type may admit negative values. Test your macro on signed and unsigned integer types, **char**, and real floating point types.*
- **VI.** *Write macros **`issigned`** and **`isunsigned`** that check whether the type is signed or unsigned, respectively. Floating point types, pointers, or **char** should never be identified as signed or unsigned.*
- **VII.** *Write test macros **`is_void_target`** for void pointers and **`is_void`** for void
expressions.*

# Type Traits Macros

This project provides a set of preprocessor macros for analyzing type traits in C. These macros help determine the characteristics of a given type, such as whether it is an integer, a variable-length array (VLA), or has specific qualifiers (e.g., `const`, `volatile`).

## Features

- **Zero and Null Macros**:
  - `tozero(XT)`: Returns a zero value of the same type as `XT`.
  - `tonull(XT)`: Returns a `NULL` pointer of the same type as `XT`.

- **Integer Type Checks**:
  - `isinteger(XT)`: Determines whether `XT` has an integer type.

- **Variable Length Array (VLA) Detection**:
  - `isvla(XT)`: Detects if `XT` is a variable-length array.

- **Qualifier Tests**:
  - `is_const_target(XT)`: Checks if the target type of a pointer is `const`.
  - `is_volatile_target(XT)`: Checks if the target type of a pointer is `volatile`.
  - `is_const(ptr)`: Determines if the argument itself is `const`.
  - `is_volatile(ptr)`: Determines if the argument itself is `volatile`.

- **Signed and Unsigned Type Detection**:
  - `is_potentially_negative(T)`: Evaluates if a type may represent negative values.
  - `issigned(T)`: Determines if the given type is signed.
  - `isunsigned(T)`: Determines if the given type is unsigned.

- **Void Type Detection**:
  - `is_void_target(ptr)`: Checks if a pointer is of type `void *`.
  - `is_void(expr)`: Determines if an expression has type `void`.

## Macros Overview

## I.1. `tozero(XT)`
- **Purpose:** Provides a zero value of the same type as `XT`.
- **Version 1:** Uses `typeof(XT)` for type preservation.
- **Version 2 (Current):** Ensures correct type matching using `typeof(XT)`, avoiding errors.

## I.2. `tonull(XT)`
- **Purpose:** Provides a `NULL` pointer value of the same type as `XT`.
- **Version 1:** Uses `typeof(XT)` for accurate type representation.
- **Version 2 (Current):** Maintains type compatibility while ensuring `NULL` safety.

## II. `isinteger(XT)`
- **Purpose:** Checks if `XT` has an integer type.
- **Version 1:** Uses `__builtin_types_compatible_p` to match integer types.
- **Version 2 (Current):** Uses `_Generic` for a more structured type-checking mechanism.

## III. `isvla(XT)`
- **Purpose:** Detects if `XT` is a **Variable Length Array (VLA)**.
- **Version 1:** Uses `sizeof(XT)` and `isice(sizeof(XT))` for analysis.
- **Version 2 (Current):** Simplified version leveraging `__builtin_constant_p` for improved accuracy.

## IV.1. `is_const_target(XT)`
- **Purpose:** Checks if the target type of a pointer is `const`.
- **Version 1:** Uses `__builtin_types_compatible_p` for verification.
- **Version 2 (Current):** Optimized detection using `__typeof__(*(XT))*`.

## IV.2. `is_volatile_target(XT)`
- **Purpose:** Checks if the target type of a pointer is `volatile`.
- **Version 1:** Uses `__builtin_types_compatible_p` for volatile type checks.
- **Version 2 (Current):** Ensures precise matching using `__typeof__(*(XT))*`.

## IV.3. `is_const(ptr)`
- **Purpose:** Determines whether the argument itself is `const`.
- **Version 1:** Relies on pointer referencing.
- **Version 2 (Current):** Simplifies by using `is_const_target(&(ptr))`.

## IV.4. `is_volatile(ptr)`
- **Purpose:** Determines whether the argument itself is `volatile`.
- **Version 1:** Uses pointer referencing.
- **Version 2 (Current):** Calls `is_volatile_target(&(ptr))` for improved precision.

## V. `is_potentially_negative(T)`
- **Purpose:** Determines if a type may represent negative values.
- **Version 1:** Uses direct comparisons between `0` and `(T)-1`.
- **Version 2 (Current):** Refined logic based on modulo arithmetic effects.

## VI.1. `issigned(T)`
- **Purpose:** Evaluates if `T` is a signed integer type.
- **Version 1:** Uses `_Generic` with signed types.
- **Version 2 (Current):** Preserves signed detection using structured type-matching.

## VI.2. `isunsigned(T)`
- **Purpose:** Evaluates if `T` is an unsigned integer type.
- **Version 1:** Uses `_Generic` with unsigned types.
- **Version 2 (Current):** Optimized version using structured type checking.

## VII.1. `is_void_target(ptr)`
- **Purpose:** Checks if `ptr` is a pointer to `void`.
- **Version 1:** Uses `_Generic` to match `void *`.
- **Version 2 (Current):** Refines type detection by including `const/volatile void *`.

## VII.2. `is_void(expr)`
- **Purpose:** Determines if `expr` has type `void`.
- **Version 1:** Uses `__builtin_types_compatible_p` to compare with `void`.
- **Version 2 (Current):** Ensures correctness with refined type checking.

## Compilation and Execution

   ```bash
   gcc -o macros main.c
   ./macros
   ```

## Output
```plaintext
|-----------------------------------------------|
|I. Examples of usage of tozero and tonull macros|
|-----------------------------------------------|
Zero of type int: 0
Zero of type float: 0.000000
Zero of type double: 0.000000
Zero of type (expression 42): 0
Null pointer of type int *: (nil)
Null pointer of type float *: (nil)
Null pointer of type void *: (nil)
Null pointer of type (expression p): (nil)
|-----------------------------------------------|
|II. Examples of usage of isinteger macro       |
|-----------------------------------------------|
Is int an integer type? Yes
Is short an integer type? Yes
Is long an integer type? Yes
Is long long an integer type? Yes
Is float an integer type? No
Is double an integer type? No
Is int * an integer type? No
Is char an integer type? Yes
Is void an integer type? No
|-------------------------------------|
|III. Examples of usage of isvla macro|
|-------------------------------------|
Is fixed_array a VLA? No
Is vla_array a VLA? Yes
Is scalar a VLA? No
Is struct_array a VLA? No
|------------------------------------------------------------------------------------------|
|IV. Examples of usage of is_const_target, is_volatile_target, is_const, is_volatile macros|
|------------------------------------------------------------------------------------------|
int xx = 42
int *pp = &xx;              /* pointer to non‑const int */
const int *pp_const = &xx;    /* pointer to const int */
int * const pptr = &xx;      /* const pointer to int */
int * volatile vptr = &xx;   /* volatile pointer to int */

For pointer target types:
is_const_target(pp)       = 0
is_const_target(pp_const) = 1
is_volatile_target(pp)    = 0
is_volatile_target(vptr)  = 0

For pointer itself:
is_const(pp)             = 0
is_const(pptr)           = 1
is_volatile(pp)          = 0
is_volatile(vptr)        = 1
|-----------------------------------------------------|
|V. Examples of usage of is_potentially_negative macro|
|-----------------------------------------------------|
is_potentially_negative(int)            = 1
is_potentially_negative(unsigned int)   = 0
is_potentially_negative(char)           = 1
is_potentially_negative(signed char)    = 1
is_potentially_negative(unsigned char)  = 0
is_potentially_negative(float)          = 1
is_potentially_negative(double)         = 1
is_potentially_negative(long double)    = 1
--------------------------------------------------------|
|VI. Examples of usage of issigned and isunsigned macros|
|-------------------------------------------------------|
issigned(signed char)    = 1
issigned(short)          = 1
issigned(int)            = 1
issigned(long)           = 1
issigned(long long)      = 1
isunsigned(unsigned char)  = 1
isunsigned(unsigned short) = 1
isunsigned(unsigned int)   = 1
isunsigned(unsigned long)  = 1
isunsigned(unsigned long long) = 1
issigned(unsigned int)    = 0
isunsigned(int)          = 0
issigned(char)           = 0
isunsigned(char)         = 0
issigned(float)          = 0
isunsigned(float)        = 0
issigned(void *)         = 0
isunsigned(void *)       = 0
|-----------------------------------------------------------|
|VII. Examples of usage of is_void_target and is_void macros|
|-----------------------------------------------------------|
void *vp = NULL;
int *ip = NULL;
is_void_target(vp) = 1
is_void_target(ip) = 0

void do_void(void){}
is_void(do_void()) = 1

int value = 123;
is_void(value)     = 0
```
