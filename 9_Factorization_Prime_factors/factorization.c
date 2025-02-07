#include "factorization.h"

// Function to find the smallest prime factor of a number
size_t smallest_prime_factor(size_t n) {
    if (n <= 1) return n;
    if (n % 2 == 0) return 2;
    for (size_t i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return i;
    }
    return n;
}

// Function to print prime factors of a number
void print_prime_factors(size_t n) {
    printf("%zu:", n);
    if (n <= 1) {
        printf(" %zu\n", n);
        return;
    }
    while (n > 1) {
        size_t factor = smallest_prime_factor(n);
        printf(" %zu", factor);
        n /= factor;
    }
    printf("\n");
}

