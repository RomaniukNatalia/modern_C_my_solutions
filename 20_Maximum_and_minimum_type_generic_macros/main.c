#include "macros_20.h"

int main(void) {
    // Example 1: Both values are of a signed type (e.g., int).
    int a = -5, b = 3;
    int m1 = MAX(a, b);
    printf("\nint a = %d, b = %d\n", a, b);
    printf("MAX(%d, %d) = %d\n", a, b, m1);

    // Example 2: One value is unsigned (and hence never negative).
    unsigned int u = 8;
    int c = -10;
    int m2 = MAX(c, u);  // if c is negative, the answer will be u.
    printf("\nint c = %d, unsigned int u = %u\n", c, u);
    printf("MAX(%d, %u) = %d\n", c, u, m2);

    // Example 3: Both values are unsigned.
    unsigned int u1 = 12, u2 = 7;
    unsigned int m3 = MAX(u1, u2);
    printf("\nunsigned int u1 = %u, u2 = %u\n", u1, u2);
    printf("MAX(%u, %u) = %u\n", u1, u2, m3);

    /* Both arguments signed */
    printf("\nint a = %d, b = %d\n", a, b);
    printf("MIN(%d, %d) = %d\n", a, b, MIN(a, b));
    
    /* Mixed: one signed, one unsigned */
    printf("\nint a = %d, unsigned int u = %u\n", a, u);
    printf("MIN(%d, %u) = %d\n", a, u, MIN(a, u));

    printf("\nint b = %d, unsigned int u = %u\n", b, u);
    printf("MIN(%d, %u) = %d\n", b, u, MIN(b, u));
    
    /* Both unsigned */
    unsigned int u3 = 12, u4 = 7;
    printf("\nunsigned int u3 = %u, u4 = %u\n", u3, u4);
    printf("MIN(%u, %u) = %u\n", u3, u4, MIN(u3, u4));

    return EXIT_SUCCESS;
}

//To compile this code, use the following command:
// gcc -o macros_20 main.c
// To run the program, use the following command:
// ./macros_20