#include <stdbool.h>
#include <time.h>
#include <assert.h>
#include <math.h>
#include <unistd.h>  // getpid()
#include "quicksort_string_recursive.h"
#include "mergesort_string_iterative.h"

#define MAX_STRING_LENGTH 10
#define MAX_DATA_SIZE 1000000  // Adjust based on available memory

char* generate_random_string(int length) {
    static const char charset[] = "abcdefghijklmnopqrstuvwxyz";
    char *str = malloc((length + 1) * sizeof(char));
    for (int i = 0; i < length; i++) {
        str[i] = charset[random() % (sizeof(charset) - 1)];
        //str[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    str[length] = '\0';
    return str;
}

void generate_random_strings(char **array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = generate_random_string(MAX_STRING_LENGTH);
    }
}

void free_strings(char **array, int size) {
    for (int i = 0; i < size; i++) {
        free(array[i]);
    }
}

void compare_sorting_algorithms(int size, double *quicksort_time, double *mergesort_time) {
    char **array1 = malloc(size * sizeof(char *));
    char **array2 = malloc(size * sizeof(char *));
    assert(array1 != NULL && array2 != NULL);

    generate_random_strings(array1, size);

    for (int i = 0; i < size; i++) {
        array2[i] = strdup(array1[i]);
    }

    clock_t start, end;

    // Quicksort
    start = clock();
    quicksort_strings(array1, 0, size - 1);
    end = clock();
    *quicksort_time = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Mergesort
    start = clock();
    mergesort_for_any_size(array2, size);
    end = clock();
    *mergesort_time = ((double)(end - start)) / CLOCKS_PER_SEC;

    free_strings(array1, size);
    free_strings(array2, size);
    free(array1);
    free(array2);
}

int main() {
    //srand(time(NULL));
    // Seed the random number generator with the current time and process ID for better randomness
    srandom(time(NULL) ^ (getpid() << 16));

    int data_sizes[] = {100, 1000, 10000, 100000, 1000000};  // Adjust based on available memory and requirements
    int num_sizes = sizeof(data_sizes) / sizeof(data_sizes[0]);

    FILE *file = fopen("sorting_times.dat", "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file\n");
        return 1;
    }

    fprintf(file, "# Data Size (N) | Quicksort Time | Mergesort Time | N*log(N)\n");

    printf("%-13s | %-15s | %-15s | %-15s\n", "Data Size (N)", "Quicksort Time", "Mergesort Time", "N*log(N)");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < num_sizes; i++) {
        double quicksort_time, mergesort_time;
        compare_sorting_algorithms(data_sizes[i], &quicksort_time, &mergesort_time);

        double n_log_n = data_sizes[i] * log2(data_sizes[i]);

        fprintf(file, "%d %.6f %.6f %.6f\n", data_sizes[i], quicksort_time, mergesort_time, n_log_n);
        printf("%-13d | %-15.6f | %-15.6f | %-15.6f\n", data_sizes[i], quicksort_time, mergesort_time, n_log_n);
    }

    fclose(file);
    return 0;
}


//You can compile this program with the following command:
//gcc -Wall -Wextra -o mergesort_quicksort_strings mergesort_string_iterative.c quicksort_string_recursive.c main.c -lm
//./mergesort_quicksort_strings
//gnuplot plot_sorting_times.gnuplot