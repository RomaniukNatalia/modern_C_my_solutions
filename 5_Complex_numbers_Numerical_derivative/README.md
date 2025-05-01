**Challenge 4 (Complex numbers).** *Can you extend the derivative ([Challenge 2](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/2_Numerical_derivative)) to the complex domain: that is, functions that receive and return double complex values?*

# Complex Numbers Numerical Derivative

This project extends a numerical differentiation technique to the complex domain. Using the central difference formula, the program approximates the derivative of functions that accept and return `double complex` values. In addition to a numerical derivative function for real values (`ff`), the code provides a counterpart for complex functions (`ffc`).

## Overview

The main focus of this project is to demonstrate how numerical differentiation can be applied to complex-valued functions. The code computes the derivative for several complex functions:

- **`csin` (Complex Sine):**  
  The numerical derivative is compared with its exact derivative, which is `ccos`.

- **`ccos` (Complex Cosine):**  
  The numerical derivative is compared with its exact derivative, `-csin`.

- **`csqrt` (Complex Square Root):**  
  The numerical derivative is compared with its exact derivative, `1 / (2 * csqrt(z))`.

The central difference formula is implemented in the `ffc` function:

\[
\text{ffc}(z) = \frac{F(z+h) - F(z-h)}{2h}
\]

Here, a small step size \( h = 1 \times 10^{-6} \) is used, which provides a good trade-off between accuracy and numerical stability.

## Key Functions

<<<<<<< HEAD
- **`ff` (Real Derivative):**  
  This function approximates the derivative of a real-valued function using the central difference method. Although provided for reference, it plays no direct role in this complex analysis challenge.

- **`ffc` (Complex Derivative):**  
  This function extends the central difference formula to functions in the complex domain. It takes a complex number `x` and a function pointer (`F`) that accepts and returns `double complex` values, then returns the approximated derivative at `x`.

- **`main` Function:**  
=======
- **`double ff(double x, double (*F)(double))`**  
  This function approximates the derivative of a real-valued function using the central difference method. Although provided for reference, it plays no direct role in this complex analysis challenge.

- **`double complex ffc(double complex x, double complex (*F)(double complex))`**  
  This function extends the central difference formula to functions in the complex domain. It takes a complex number `x` and a function pointer (`F`) that accepts and returns `double complex` values, then returns the approximated derivative at `x`.

- **`main`**  
>>>>>>> 36bb1c3a781efb1460eb2b439de84c69cea2d26d
  The `main` function defines a complex number `z` (set to \( \pi/4 + i\pi/4 \) using the `CMPLX` macro) and computes both the numerical and exact derivatives for `csin`, `ccos`, and `csqrt`. The results are printed by separating the real and imaginary parts using the `creal` and `cimag` functions.

## Compilation and Running the Program

To compile the program, use the following GCC command:

```bash
gcc 5_Complex_numbers_Numerical_derivative.c -lm -Wall -o complex_derivative
./complex_derivative
```

The program will print the numerical derivative of `csin(z)`, `ccos(z)`, and `csqrt(z)` at the point \( z = \pi/4 + i\pi/4 \), along with the exact derivatives for comparison.

### Sample Output

```bash
Numerical derivative of csin(z) at z = 0.785398 + 0.785398 * I: csin'(z) = 0.936640 + -0.614243 * I
Exact derivative at z = 0.785398 + 0.785398 * I: csin'(z) = ccos(z) = 0.936640 + -0.614243 * I

Numerical derivative of ccos(z) at z = 0.785398 + 0.785398 * I: ccos'(z) = -0.936640 + -0.614243 * I
Exact derivative at z = 0.785398 + 0.785398 * I: ccos'(z) = -csin(z) = -0.936640 + -0.614243 * I

Numerical derivative of csqrt(z) at z = 0.785398 + 0.785398 * I: csqrt'(z) = 0.438312 + -0.181555 * I
Exact derivative at z = 0.785398 + 0.785398 * I: csqrt'(z) = 1 / (2 * csqrt(z)) = 0.438312 + -0.181555 * I
```

## Additional Notes

- The complex number library (`<complex.h>`) provides functions such as `csin`, `ccos`, `csqrt`, `creal`, and `cimag` to handle complex arithmetic and to facilitate clear output formatting.
- The central difference formula, while simple, is an effective numerical method that can be generalized to the complex domain with minimal adjustments.
- The provided approach can be adapted to other complex functions with known analytic derivatives, which serves as a useful tool in numerical analysis.
