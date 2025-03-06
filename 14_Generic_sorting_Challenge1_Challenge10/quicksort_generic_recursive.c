#include "quicksort_generic_recursive.h"

// Sorts the array using quicksort algorithm
void quicksort(DATA arr[], size_t low, size_t high, int (*cmp)(const DATA, const DATA)) {
    if (low < high) {
        size_t pi = partition(arr, low, high, cmp);
        if (pi > 0) { // Check to prevent size_t from underflow !!!
            quicksort(arr, low, pi - 1, cmp);
        }
        quicksort(arr, pi + 1, high, cmp);
    }
}

// Partitions the array
size_t partition(DATA arr[], size_t low, size_t high, int (*cmp)(const DATA, const DATA)) {
    DATA pivot = arr[high];
    size_t i = low; // Use low as initial value for i
    for (size_t j = low; j < high; j++) {
        if (cmp(arr[j], pivot) < 0) {
            if (i != j) {
                DATA temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
            i++;
        }
    }
    DATA temp = arr[i];
    arr[i] = arr[high];
    arr[high] = temp;
    return i;
}


//int main() {
    // //DATA arr[] = {9, 3, 1, 7, 4, 6, 8, 2, 5, 0};
    // DATA arr[] = {4, 3, 1, 67, 55, 8, 0, 4, -5, 37, 7, 4, 2, 9, 1, -1,6,22,21,10,6,5,4,3,2,1,9,-8,3,-10,1};
    // size_t n = sizeof(arr) / sizeof(arr[0]);
    // printf("*****Unsorted array:*****\n");
    // wrt_int(arr, n);
    // quicksort(arr, 0, n - 1, cmp_int);
    // printf("\n*****Sorted array:*****\n");
    // wrt_int(arr, n);

    //DATA arr[] = {"dog", "cat", "bird", "fish", "tiger","elephant", "ant", "zebra", "lion",  "bear"};
//     DATA arr[] = {"orange","apple",  "banana", "kiwi", "grape", 
//                     "pear", "mango", "blueberry", "strawberry", "peach", 
//                     "pineapple", "papaya", "plum", "cherry", "blackberry"};
//     size_t n = sizeof(arr) / sizeof(arr[0]);
//     printf("*****Unsorted array:*****\n");
//     wrt_charptr(arr, n);
//     quicksort(arr, 0, n - 1, (int (*)(const DATA, const DATA))cmp_charptr);
//     printf("\n*****Sorted array:*****\n");
//     wrt_charptr(arr, n);
//     return 0;
// }
