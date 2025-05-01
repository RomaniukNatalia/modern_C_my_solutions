/*We can use algorithms like the Gauss-Legendre 
algorithm or the Bailey–Borwein–Plouffe (BBP) formula.*/
#include <stdio.h>
#include <math.h>

void compute_pi(int n) {
    double pi = 0.0;
    for (int k = 0; k < n; ++k) {
        double term = (1.0 / pow(16, k)) * (
            (4.0 / (8 * k + 1)) - 
            (2.0 / (8 * k + 4)) - 
            (1.0 / (8 * k + 5)) - 
            (1.0 / (8 * k + 6))
        );
        pi += term;
    }
    printf("First %d decimal places of π: ", n);
    printf("%.*lf\n", n, pi); // Adjust precision as needed
}

int main() {
    int n;
    printf("Enter the number of decimal places of π to compute: ");
    scanf("%d", &n);
    compute_pi(n);
    printf("\nM_PI from math.h: %.*lf\n", n, M_PI); // Compare with math.h
    return 0;
}
/*
gcc -o compute_pi 3_Compute_Pi.c -lm
./compute_pi

*/
