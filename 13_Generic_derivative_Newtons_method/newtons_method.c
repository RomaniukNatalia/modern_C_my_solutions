#include "newtons_method.h"

// Newton's method for real numbers
double newton_method(double x0, double (*F)(double)) {
    double tol = 1e-6;
    int max_iter = 1000;
    int iter = 0;
    double x = x0;
    while (fabs(F(x)) > tol && iter < max_iter) {
        x = x - F(x) / ff(x, F);
        iter++;
    }
    return x;
}

// Newton's method for complex numbers
double complex newton_method_complex(double complex z0, double complex (*F)(double complex)) {
    double tol = 1e-6;
    int max_iter = 1000;
    int iter = 0;
    double complex z = z0;
    while (cabs(F(z)) > tol && iter < max_iter) {
        z = z - F(z) / ffc(z, F);
        iter++;
    }
    return z;
}

// Example polynomial for real numbers
double poly(double x) {
    return pow(x, 3) - 3 * x + 1; // Example: f(x) = x^3 - 3x + 1
}

// Example polynomial for complex numbers
double complex poly_complex(double complex z) {
    return cpow(z, 4) + 2 * cpow(z, 1) + 2; // Example: f(z) = z^4 + 2z + 2
}

