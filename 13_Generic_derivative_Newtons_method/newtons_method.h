#ifndef NEWTONS_METHOD_H
#define NEWTONS_METHOD_H

#include "derivative.h"

// Newton's method for real numbers
double newton_method(double x0, double (*F)(double)) ;

// Newton's method for complex numbers
double complex newton_method_complex(double complex z0, double complex (*F)(double complex)) ;

// Example polynomial for real numbers
double poly(double x) ;

// Example polynomial for complex numbers
double complex poly_complex(double complex z) ;

#endif