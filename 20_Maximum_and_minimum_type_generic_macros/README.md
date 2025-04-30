**Challenge 20 (Maximum and minimum type-generic macros).** *Our **MAX** macro might leave room for optimization in the case where the types of `X` and `Y` have different signedness. Implement an improved version that uses your implemented traits (see [Challenge 19](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/19_Type_traits)) to make an appropriate case distinction that has a minimal number of comparisons for the respective cases. Here, the property that your traits are ICE is essential for optimization because then compilers will be able to eliminate branches that are unreachable for the given arguments.*

*Providing the same functionality for the minimum of two integer values `X` and `Y` is even more delicate because the mathematical result of such an operation does not always fit into the same type as the maximum operation. First, convince yourself that even if the types of `X` and `Y` are distinct, one of the two types is able to hold the result of the minimum operation. In fact, even if both types are unsigned, it is sufficient to use the narrower type of them as the result type of the operation. Write a macro **`minunsigned`** that returns an ICE of value zero of the narrower unsigned type if presented with two unsigned expressions or type names. Then use this to implement a macro **`minreturn`** that returns an ICE of value zero that has a type that is able to hold the minimum value of its two arguments. Finally, use that for the implementation of a minimum operation **`MIN`** that returns the mathematically correct value for all pairwise combinations of integer types.*

# Maximum and minimum type-generic macros

## Overview
This project provides a set of macros that enable safe and mathematically correct operations for integer types, particularly addressing comparisons between signed and unsigned values. The macros ensure proper evaluation, type safety, and branch elimination through integer constant expressions (ICE).

## Features
- **`isnegative(X)`**: Determines if a variable is negative.
- **`MAX(X, Y)`**: Computes the mathematically correct maximum of two integer values, considering signedness (see [Challenge 19](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/19_Type_traits)).
- **`minunsigned(UT1, UT2)`**: Returns an ICE of value zero for the narrower unsigned type between two unsigned expressions or type names.
- **`minreturn(X, Y)`**: Determines a safe ICE type that can correctly store the minimum value between two integer types.
- **`MIN(X, Y)`**: Computes the mathematically correct minimum of two integer operands, handling all pairwise combinations of signed and unsigned types.

## Implementation Details
- **Signed vs. Unsigned Handling:** The `MIN` macro ensures correctness when comparing mixed signed-unsigned integers.
- **Branch Elimination:** Macros use ICE-based evaluation to eliminate unnecessary branches at compile time.
- **Type Safety:** The macros leverage `__typeof__` and `__auto_type` to prevent accidental type conversions.

## Compilation and Execution

   ```bash
   gcc -o macros main.c
   ./macros
   ```

## Output
```plaintext
int a = -5, b = 3
MAX(-5, 3) = 3

int c = -10, unsigned int u = 8
MAX(-10, 8) = 8

unsigned int u1 = 12, u2 = 7
MAX(12, 7) = 12

int a = -5, b = 3
MIN(-5, 3) = -5

int a = -5, unsigned int u = 8
MIN(-5, 8) = -5

int b = 3, unsigned int u = 8
MIN(3, 8) = 3

unsigned int u3 = 12, u4 = 7
MIN(12, 7) = 7
```
