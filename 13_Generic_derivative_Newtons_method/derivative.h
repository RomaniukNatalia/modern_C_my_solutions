#ifndef DERIVATIVE_H
#define DERIVATIVE_H

#include <stdio.h>
#include <math.h>
#include <complex.h> // Include the complex number library (ccos, csin, csqrt)

// Implement the numerical derivative function
double ff(double x, double (*F)(double)) ;

// Implement the numerical derivative function in the complex domain
double complex ffc(double complex x, double complex (*F)(double complex)) ;

#endif
