#include <stdio.h>
#include <stdbool.h>
#include "quicksort_string_recursive.h"
#include "mergesort_string_iterative.h"

bool is_sorted(char *arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        if (strcmp(arr[i], arr[i + 1]) > 0) {
            return false;
        }
    }
    return true;
}

int main() {
    char *arr[] = {"apple", "orange", "banana", "kiwi", "grape", 
                    "pear", "mango", "blueberry", "strawberry", "peach", 
                    "pineapple", "papaya", "plum", "cherry", "blackberry"};
    int n = sizeof(arr) / sizeof(arr[0]);
    printf("|------------------------------|\n");
    printf("|****Merge sort for strings****|\n");
    printf("|------------------------------|\n");
    printf("*****Unsorted array:*****\n");
    wrt(arr, n);
    mergesort_for_any_size(arr, n);
    printf("\n*****Sorted array:*****\n");
    wrt(arr, n);

    // Test if array is sorted
    if (is_sorted(arr, n)) {
        printf("!!!!Array is correctly sorted.!!!!\n");
    } else {
        printf("!!!!Array is NOT correctly sorted.!!!!\n");
    }

    char *arr2[] = {"apple", "orange", "banana", "kiwi", "grape", 
                    "pear", "mango", "blueberry", "strawberry", "peach", 
                    "pineapple", "papaya", "plum", "cherry", "blackberry"};
    int n2 = sizeof(arr2) / sizeof(arr2[0]);
    printf("|------------------------------|\n");
    printf("|****Quick sort for strings****|\n");
    printf("|------------------------------|\n");
    printf("*****Unsorted array:*****\n");
    wrt(arr2, n2);
    quicksort_strings(arr2, 0, n2 - 1);
    printf("\n*****Sorted array:*****\n");
    wrt(arr2, n2);

    // Test if array is sorted
    if (is_sorted(arr, n)) {
        printf("!!!!Array is correctly sorted.!!!!\n");
    } else {
        printf("!!!!Array is NOT correctly sorted.!!!!\n");
    }
    return 0;
}

//You can compile this program with the following command:
//gcc -Wall -Wextra -o mergesort_quicksort_strings mergesort_string_iterative.c quicksort_string_recursive.c main.c
//./mergesort_quicksort_strings