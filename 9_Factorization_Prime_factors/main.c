#include "factorization.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <number> [<number> ...]\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        size_t n = strtoull(argv[i], NULL, 10);
        print_prime_factors(n);
    }

    return 0;
}
//gcc -Wall -Wextra -Wpedantic -Werror -std=c11 -o factorization main.c factorization.c
//./factorization 10 20 30 40 50 60 70 80 90 91 92 93 94 95 96 97 98 99 100