#include <stdio.h>
#include <math.h>

// Define the example function F
double F(double x) {
    return sin(x);
}

// Implement the numerical derivative function
double f(double x) {
    double h = 1e-6; // A small step size
    return (F(x + h) - F(x - h)) / (2 * h); // Central difference formula
}

// Implement the numerical derivative function
double ff(double x, double (*F)(double)) {
    double h = 1e-6; // A small step size
    return (F(x + h) - F(x - h)) / (2 * h); // Central difference formula
}

int main() {
    double x = M_PI / 4; // Example point (π/4 radians)

    // Print the numerical derivative
    printf("Numerical derivative of sin(x) at x = %.6f: %.6f\n", x, ff(x, sin));

    // Print the exact derivative for comparison
    printf("Exact derivative at x = %.6f: %.6f\n\n", x, cos(x));

    // Print the numerical derivative
    printf("Numerical derivative of cos(x) at x = %.6f: %.6f\n", x, ff(x, cos));

    // Print the exact derivative for comparison
    printf("Exact derivative at x = %.6f: %.6f\n\n", x, -sin(x));

    // Print the numerical derivative
    printf("Numerical derivative of sqrt(x) at x = %.6f: %.6f\n", x, ff(x, sqrt));

    // Print the exact derivative for comparison
    printf("Exact derivative at x = %.6f: %.6f\n", x, 1 / (2 * sqrt(x)));

    return 0;
}

/*
gcc 2_Numerical_derivative.c -lm
./a.out
*/