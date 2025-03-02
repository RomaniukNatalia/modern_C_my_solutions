**Challenge 13 (Generic derivative).** *Can you extend the real and complex derivatives (chal-
lenges 2 and 5) such that they receive the function F and the value x as a parameter?
Can you use the generic real derivatives to implement Newton’s method for finding roots?
Can you find the real zeros of polynomials?
Can you find the complex zeros of polynomials?*

## Code Overview
This repository contains an implementation of Newton's Method for finding roots of real- and complex-valued functions. The code demonstrates how to use Newton's Method to approximate roots of a given polynomial.

Here we use the macro **CMPLX** to create complex constants.
The functions **ccos**, **csin**, and **csqrt** are the complex number counterparts of the standard **cos**, **sin**, and **sqrt** functions used for real numbers. These functions are part of the C standard library for handling complex numbers, which is defined in ***<complex.h>***.
The **creal** and **cimag** functions are used to extract the real and imaginary parts of the complex numbers for printing. See my solutions
[2_Numerical_derivative.c](https://github.com/RomaniukNatalia/modern_C_my_solutions/blob/main/2_Numerical_derivative.c), [5_Complex_numbers_Numerical_derivative.c](https://github.com/RomaniukNatalia/modern_C_my_solutions/blob/main/5_Complex_numbers_Numerical_derivative.c).

### Functions
The code includes the following main components:
- **Numerical Derivative Function (Real and Complex)**
  - `double ff(double x, double (*F)(double))`: Calculates the numerical derivative of a real-valued function using the central difference formula.
  - `double complex ffc(double complex x, double complex (*F)(double complex))`: Calculates the numerical derivative of a complex-valued function using the central difference formula.
- **Newton's Method (Real and Complex)**
  - `double newton_method(double x0, double (*F)(double))`: Approximates a root of a real-valued function using Newton's Method.
  - `double complex newton_method_complex(double complex z0, double complex (*F)(double complex))`: Approximates a root of a complex-valued function using Newton's Method.
- **Example Polynomials**
  - `double poly(double x)`: Example polynomial for real-valued function \( f(x) = x^3 - 3x + 1 \).
  - `double complex poly_complex(double complex z)`: Example polynomial for complex-valued function \( f(z) = z^4 + 2z + 2 \).

### Input
In this example, the polynomial function **poly** for real numbers is defined as **f(x) = x^3 - 3x + 1**, and the polynomial function **poly_complex** for complex numbers is defined as **f(z) = z^4 + 2z + 2**. You can test the code with different polynomials by modifying the **poly** and **poly_complex** functions accordingly.

### Output
The code will print the roots of the example polynomials for both real and complex cases.   

### Compiling and Running the Code
    ```sh
    gcc -o newton_method main.c newtons_method.c derivative.c -lm -Wall
    ./newton_method
    ```
## Visualizing of Newton's method for Real-Valued Function using Gnuplot
Here is the **gnuplot** script **"newton_method_x3_3x_1.gnuplot"** to plot the graph of the function **f(x) = x^3 - 3x + 1** along with tangent lines at each step of Newton's method, using different colors and line types to make the plot more visually appealing and easier to interpret.
This script adds the three zeros (polynomial roots) of the function **f(x) = x^3 - 3x + 1** as red dots on the x-axis. To run this script, use the following command in your terminal:
```
gnuplot newton_method_x3_3x_1.gnuplot
```
![Newton Method Demonstration for f(x) = x^3 - 3x + 1](newton_method_x3_3x_1.png)

## References
For more information about Newton's method, see the following links:
- [math.libretexts.org](https://math.libretexts.org/Bookshelves/Calculus/Calculus_(OpenStax)/04%3A_Applications_of_Derivatives/4.09%3A_Newtons_Method)
- [en.wikipedia.org](https://en.wikipedia.org/wiki/Newton's_method)
