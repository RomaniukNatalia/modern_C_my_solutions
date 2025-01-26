/*
Challenge 5 (complex numbers). Can you extend the derivative (Challenge 2) to the complex
domain: that is, functions that receive and return double complex values?
*/
#include <stdio.h>
#include <math.h>
#include <complex.h> // Include the complex number library (ccos, csin, csqrt)

// Implement the numerical derivative function
double ff(double x, double (*F)(double)) {
    double h = 1e-6; // A small step size
    return (F(x + h) - F(x - h)) / (2 * h); // Central difference formula
}

// Implement the numerical derivative function in the complex domain
double complex ffc(double complex x, double complex (*F)(double complex)) {
    double h = 1e-6; // A small step size
    return (F(x + h) - F(x - h)) / (2 * h); // Central difference formula
}

int main() {
    double complex z = M_PI / 4 + I * M_PI / 4; // Example point (π/4 + iπ/4)
    /*The functions ccos, csin, and csqrt are the complex number counterparts of the standard cos,
     sin, and sqrt functions used for real numbers. These functions are part of the C standard library 
     for handling complex numbers, which is defined in <complex.h>.
     The creal and cimag functions are used to extract the real and imaginary parts of the complex numbers for printing.
     */

    // Print the numerical derivative in the complex domain
    printf("Numerical derivative of csin(z) at z = %.6f + %.6f * I: csin'(z) = %.6f + %.6f * I\n", creal(z), cimag(z), creal(ffc(z, csin)), cimag(ffc(z, csin)));

    // Print the exact derivative for comparison
    printf("Exact derivative at z = %.6f + %.6f * I: csin'(z) = ccos(z) = %.6f + %.6f * I\n\n", creal(z), cimag(z), creal(ccos(z)), cimag(ccos(z)));

    // Print the numerical derivative in the complex domain
    printf("Numerical derivative of ccos(z) at z = %.6f + %.6f * I: ccos'(z) = %.6f + %.6f * I\n", creal(z), cimag(z), creal(ffc(z, ccos)), cimag(ffc(z, ccos)));

    // Print the exact derivative for comparison
    printf("Exact derivative at z = %.6f + %.6f * I: ccos'(z) = -csin(z) = %.6f + %.6f * I\n\n", creal(z), cimag(z), creal(-csin(z)), cimag(-csin(z)));

    // Print the numerical derivative in the complex domain
    printf("Numerical derivative of csqrt(z) at z = %.6f + %.6f * I: csqrt'(z) = %.6f + %.6f * I\n", creal(z), cimag(z), creal(ffc(z, csqrt)), cimag(ffc(z, csqrt)));

    // Print the exact derivative for comparison
    printf("Exact derivative at z = %.6f + %.6f * I: csqrt'(z) = 1 / (2 * csqrt(z)) = %.6f + %.6f * I\n", creal(z), cimag(z), creal(1 / (2 * csqrt(z))), cimag(1 / (2 * csqrt(z))));

    return 0;
}

/*
gcc 5_Complex_numbers_Numerical_derivative.c -lm -Wall 
./a.out
*/