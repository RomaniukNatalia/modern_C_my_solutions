**Challenge 2 (Numerical derivatives).** *Something we’ll deal with a lot is the concept of numerical algorithms. To get your hands dirty, see whether you can implement the numerical derivative **`double f(double x)`** of a function **`double F(double x)`**.* 

*Implement this with an example **`F`** for the function you use for this exercise. A good primary choice for **`F`** would be a function for which you know the derivative, such as sin, cos, or sqrt. Doing so allows you to check your results for correctness.*

# Numerical Derivative Calculator

This project demonstrates how to compute the numerical derivative of a function using the central difference formula in C. The code compares the numerical derivative with the analytical (exact) derivative for common functions such as `sin()`, `cos()`, and `sqrt()`.

## Overview

The main components of this project are:

<<<<<<< HEAD
- **`ff` function:**  
  Implements the central difference formula to approximate the derivative. It accepts a value `x` and a pointer to the function `F` for which the derivative is to be computed. A small step size (`h = 1e-6`) is used to ensure a close approximation.
  
- **`main` function:**  
=======
- **`double ff(double x, double (*F)(double))`**  
  Function implements the central difference formula to approximate the derivative. It accepts a value `x` and a pointer to the function `F` for which the derivative is to be computed. A small step size (`h = 1e-6`) is used to ensure a close approximation.
  
- **`main` function**  
>>>>>>> 36bb1c3a781efb1460eb2b439de84c69cea2d26d
  Demonstrates the use of `ff` by computing the derivative for three functions at `x = π/4`:
  - For `sin(x)`, it compares the numerical derivative with the exact derivative, `cos(x)`.
  - For `cos(x)`, it compares the numerical derivative with the exact derivative, `-sin(x)`.
  - For `sqrt(x)`, it compares the numerical derivative with the exact derivative, `1/(2√(x))`.

The central difference formula used is:
<<<<<<< HEAD
  
\[
\text{derivative} \approx \frac{F(x + h) - F(x - h)}{2h}
\]

=======
```Latex
\[
\text{derivative} \approx \frac{F(x + h) - F(x - h)}{2h}
\]
```
>>>>>>> 36bb1c3a781efb1460eb2b439de84c69cea2d26d
This method offers a balanced approach by considering the function values on both sides of the point `x`.

## Compilation and Running the Program

To compile the code with GCC and link the math library and run the executable, use the following commands:
```bash
gcc 2_Numerical_derivative.c -lm
./a.out
```

## Output
```bash
Numerical derivative of sin(x) at x = 0.785398: 0.707107
Exact derivative at x = 0.785398: 0.707107

Numerical derivative of cos(x) at x = 0.785398: -0.707107
Exact derivative at x = 0.785398: -0.707107

Numerical derivative of sqrt(x) at x = 0.785398: 0.564190
Exact derivative at x = 0.785398: 0.564190
```

