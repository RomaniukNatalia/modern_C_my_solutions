#include "derivative.h"
#include "newtons_method.h"

int main() {
    // Use Newton’s method to approximate a root of f(x)=x^3−3*x+1 in the interval [1,2].
    //see https://en.wikipedia.org/wiki/Newton%27s_method
    printf("Newton's method for real-valued functions:\n");
    printf("Real root of the polynomial f(x)=x^3−3*x+1:\n");
    double x0 = 2.0; // Initial guess
    double real_root = newton_method(x0, poly);
    printf("\t- in the interval [1,2] with the initial guess x0 = %0.1f: x1= %.6f\n", x0, real_root);

    x0 = 0.8; // Initial guess
    real_root = newton_method(x0, poly);
    printf("\t- in the interval [0,1] with the initial guess x0 = %0.1f: x2= %.6f\n", x0, real_root);

    x0 = - 1.5; // Initial guess
    real_root = newton_method(x0, poly);
    printf("\t- in the interval [-2,-1] with the initial guess x0 = %0.1f: x3= %.6f\n", x0, real_root);
    printf("To see the graphical illustration of the Newton's method, please run the Gnuplot script:.\n");
    printf("\tnewton_method_x3_3x_1.gnuplot\n");
    printf("and see the output file newton_method_x3_3x_1.png\n");

    printf("\nNewton's method for complex-valued functions:\n");  
    printf("Complex root of the polynomial f(z) = z^4 + 2z + 2 with initial guess z0:\n");
    // Finding complex zeros of a polynomial
    double complex z0 = CMPLX(1.0, 1.0); // Initial guess
    double complex complex_root = newton_method_complex(z0, poly_complex);
    printf("\tz0 = 1.0 + 1.0 * I: z1= %.6f + %.6f * I\n", 
            creal(complex_root), cimag(complex_root));
   
    z0 = CMPLX(1.0, -1.0); // Initial guess
    complex_root = newton_method_complex(z0, poly_complex);
    printf("\tz0 = 1.0 - 1.0 * I: z2= %.6f + %.6f * I\n", 
            creal(complex_root), cimag(complex_root));
    
    z0 = CMPLX(-1.0, 1.0); // Initial guess
    complex_root = newton_method_complex(z0, poly_complex);
    printf("\tz0 = -1.0 + 1.0 * I: z3= %.6f + %.6f * I\n", 
            creal(complex_root), cimag(complex_root));

    z0 = CMPLX(-1.0, -1.0); // Initial guess
    complex_root = newton_method_complex(z0, poly_complex);
    printf("\tz0 = -1.0 - 1.0 * I: z4= %.6f + %.6f * I\n", 
            creal(complex_root), cimag(complex_root));
    
    return 0;
}

//To compile and run the code, use the following commands:
//gcc -o newton_method main.c newtons_method.c derivative.c -lm -Wall
//./newton_method