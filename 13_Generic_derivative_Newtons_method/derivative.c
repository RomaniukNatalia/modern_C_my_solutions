#include "derivative.h"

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
