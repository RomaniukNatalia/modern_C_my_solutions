//Choose the data type by commenting out the one you don't want to use in typedef_DATA.h !!!
#include <time.h>
#include <assert.h>
#include <math.h>
#include <unistd.h>  // getpid()
#include <errno.h>
#include <limits.h>
#include "quicksort_generic_recursive.h"
#include "mergesort_generic_iterative.h"

#define INT_MIN_VALUE INT_MIN  //-2147483648=-2^31
#define INT_MAX_VALUE INT_MAX  // 2147483647=2^31-1

// Function to generate a random integer
int generate_random_int();
// Function to generate an array of random integers
void generate_random_ints(int *array, size_t size);
// Function to compare the sorting algorithms for integers
void compare_sorting_algorithms(size_t size, 
                                double *qsort_time, 
                                double *quicksort_time, 
                                double *mergesort_time) ;

int main() {
    //srand(time(NULL));
    // Seed the random number generator with the current time and process ID for better randomness
    srandom(time(NULL) ^ (getpid() << 16));

    size_t data_sizes[] = {100, 1000, 10000, 100000, 1000000};  // Adjust based on available memory and requirements
    size_t num_sizes = sizeof(data_sizes) / sizeof(data_sizes[0]);

    FILE * restrict file = fopen("output/sorting_times_ints.dat", "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file\n");
        return 1;
    }

    fprintf(file, " Comparing C library function qsort, Quicksort and Mergesort for Sorting Arrays of Random INTEGERS\n");
    fprintf(file, "# Data Size (N) | Quicksort Time | Mergesort Time | N*log(N)\n");

    printf("Comparing C library Function qsort, Quicksort and Mergesort for Sorting Arrays of Random INTEGERS\n");
    printf("%-13s | %-15s | %-15s | %-15s | %-15s\n", "Data Size (N)", "qsort Time", "Quicksort Time", "Mergesort Time", "N*log(N)");
    printf("--------------------------------------------------------------------------------------\n");

    for (size_t i = 0; i < num_sizes; i++) {
        double qsort_time, quicksort_time, mergesort_time;
        compare_sorting_algorithms(data_sizes[i], &qsort_time, &quicksort_time, &mergesort_time);

        double n_log_n = data_sizes[i] * log2(data_sizes[i]);

        fprintf(file, "%ld %.6f %.6f %.6f %.6f\n", 
                data_sizes[i], qsort_time, quicksort_time, mergesort_time, n_log_n);
        printf("%-13ld | %-15.6f | %-15.6f | %-15.6f | %-15.6f\n", 
                data_sizes[i], qsort_time, quicksort_time, mergesort_time, n_log_n);
    }

    fclose(file);
    printf("\nThis test was successful! The results have been written to the file \"output/sorting_times_ints.dat\".\n");
    printf("To see the graphical representation of the results, run the gnuplot script \"plot_sorting_times_strings.gnuplot\".\n");
    printf("This script will generate a PNG file named \"output/sorting_times_ints.png\". \nTo run this script, use the following command in your terminal:\n");
    printf("gnuplot output/plot_sorting_times_ints.gnuplot\n");
    
    return 0;
}

//Choose the data type by commenting out the one you don't want to use in typedef_DATA.h !!!
//You can compile this program with the following command:
//gcc -Wall -Wextra -o mergesort_quicksort_ints mergesort_generic_iterative.c quicksort_generic_recursive.c main_ints.c -lm
//Run the program:
//./mergesort_quicksort_ints
//gnuplot plot_sorting_times_ints.gnuplot

// Function to generate a random integer
int generate_random_int() {
    return rand() % (INT_MAX_VALUE - 1) + INT_MIN_VALUE;
}

// Function to generate an array of random integers
void generate_random_ints(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = generate_random_int();
    }
}

// Function to compare the sorting algorithms for integers
void compare_sorting_algorithms(size_t size, 
                                double *qsort_time, 
                                double *quicksort_time, 
                                double *mergesort_time) {
    int *array1 = malloc(size * sizeof(int));
    int *array2 = malloc(size * sizeof(int));
    int *array3 = malloc(size * sizeof(int));
    assert(array1 != NULL && array2 != NULL && array3 != NULL);

    generate_random_ints(array1, size);

    for (size_t i = 0; i < size; i++) {
        array2[i] = array1[i];
        array3[i] = array1[i];
    }

    clock_t start, end;

    //qsort
    start = clock();
    qsort(array1, size, sizeof(int), cmp_int2);
    end = clock();
    *qsort_time = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Quicksort
    start = clock();
    quicksort(array2, 0, size - 1, (int (*)(const DATA, const DATA))cmp_int);
    end = clock();
    *quicksort_time = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Mergesort
    start = clock();
    mergesort_for_any_size(array3, size, (int (*)(const DATA, const DATA))cmp_int);
    end = clock();
    *mergesort_time = ((double)(end - start)) / CLOCKS_PER_SEC;

    free(array1);
    free(array2);
    free(array3);
}