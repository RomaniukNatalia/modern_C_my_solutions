**Challenge 18 (Integer constant expressions).** *Macros that test an expression for a certain feature without evaluating it can be helpful to distinguish taken branches of code at compilation time. Therefore, in following, the macros you write should never evaluate their argument and, in general, by themselves, result in an integer constant expression of type bool:*
*• Write **`is_null_pointer_constant`** to test an expression **`X`** (that is either a zero integer constant or a **`void*`** pointer) if it is a null pointer constant. Use the fact that an expression of the form* 
```C
true ? (struct toto*)0 : (X)
```
*has type **`struct toto*`** if **`X`** is a null pointer constant but type **`void*`** if **`X`** is a pointer of type **`void*`** that is not a null pointer constant.*
*• Write **`is_zero_ice`** that detects whether the argument is an integer constant expression of value zero (**`ICEV0`**). Use the fact that such an **`ICEV0`** is a null pointer constant if it is cast to **`void*`** and that any other integer expression, even if cast to **`void*`**, is never a null pointer constant.*
*• Write **`isice`** that detects whether the argument is an integer constant expression.*

# Macro Utilities: Detecting Null Pointer Constants and Integer Constant Expressions

This repository provides a collection of utility macros written in C to detect **null pointer constants**, **Integer Constant Expressions (ICE)**, and **Integer Constant Expressions of Value 0 (ICEV0)**. These macros are designed to be robust, efficient, and compatible with strict type-checking.

### What are Null Pointer Constants?
A **null pointer constant** in C is an expression that evaluates to a null pointer. For example:
- `0`
- `true ? 0 : 0`
- `(void *)0`

Macros to detect null pointer constants can simplify debugging and testing by programmatically identifying such expressions.

### What is an Integer Constant Expression (ICE)?
An **Integer Constant Expression (ICE)** is any expression that evaluates to an integer constant at compile-time. For example:
- `0` (literal)
- `21 + 21` (constant evaluation)

### What is ICEV0?
An **Integer Constant Expression of Value 0 (ICEV0)** is a subset of ICE, where the value is specifically `0`.

## Macros Overview

### I. `is_null_pointer_constant(X)`
- **Purpose:** Detects if `X` is a **null pointer constant**.
- **Version 1:** Uses `_Generic` for type-checking.
- **Version 2 (Current):** Simplified version that avoids `_Generic`.

### II. `is_zero_ice(X)`
- **Purpose:** Detects if `X` is an **ICEV0**.
- **Version 1:** Does not rely on casting integers to pointers, avoiding warnings.
- **Version 2 (Current):** Uses `_Generic` to check if `X` is an integer constant expression.

### III. `isice(X)`
- **Purpose:** Detects if `X` is an **ICE**.
- **Version 1:** Uses `__builtin_constant_p` to check if `X` is a constant expression.
- **Version 2 (Current):** Incorporates `_Generic` for type-checking and constant evaluation.

---
## Compilation and Execution

   ```bash
   gcc -o macros macros.c
   ./macros
   ```

## Output
The output will display detailed results for null pointer constants, ICEV0, and ICE tests.

```plaintext
|----------------------------------------------|
| I. Example usage of is_null_pointer_constant |
|----------------------------------------------|
I.1. Is ptr1 a null pointer constant? Yes
I.2. Is void_ptr1 a null pointer constant? Yes
I.3. Is ptr2 a null pointer constant? Yes
I.3. Is void_ptr2 a null pointer constant? Yes
I.4. Is ptr3 a null pointer constant? Yes
I.4. Is void_ptr3 a null pointer constant? Yes
I.5. Is non_null_ptr a null pointer constant? No
I.6. Is struct_ptr a null pointer constant? No
I.7. Is non_null_ptr_arithmetic a null pointer constant? No
I.8. Is dynamic_ptr a null pointer constant? No
I.9. Is non_null_void_ptr a null pointer constant? No
|--------------------------------------------------------|
| II. Examples of Integer Constant Expression of Value 0 |
|--------------------------------------------------------|
II.1. Is literal 0 ICEV0? Yes
II.2. Is ternary 0 ICEV0? Yes
II.3. Is ptr (void * cast of 0) ICEV0? Yes
II.4. Is literal 1 ICEV0? No
II.5. Is dynamically computed x1 + x2 ICEV0? No
|---------------------------------------------------|
| III. Examples of Integer Constant Expression (ICE)|
|---------------------------------------------------|
III.1. Is literal 0 an ICE? Yes
III.2. Is literal 42 an ICE? Yes
III.3. Is 21 + 21 an ICE? Yes
III.4. Is dynamically computed x + y an ICE? No
III.5. Is pi cast to int an ICE? No
```
