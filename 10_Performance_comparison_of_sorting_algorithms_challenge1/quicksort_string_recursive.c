#include "quicksort_string_recursive.h"
#include "mergesort_string_iterative.h"


// Comparison function for sorting strings
int compare_strings(const void *a, const void *b) {
    const char *str1 = *(const char **)a;
    const char *str2 = *(const char **)b;
    return strcmp(str1, str2);
}

// Quicksort function for an array of strings
void quicksort_strings(char **array, int left, int right){
  if (left < right){
    int pivot = left; // Choose the first element as the pivot
    int i = left + 1;
    int j = right;

    while (i <= j){
      while (i <= j && strcmp(array[i], array[pivot]) <= 0)
        i++;
      while (i <= j && strcmp(array[j], array[pivot]) > 0)
        j--;
      if (i < j){
        // Swap array[i] and array[j]
        char *temp = array[i];
        array[i] = array[j];
        array[j] = temp;
      }
    }

    // Swap pivot with array[j]
    char *temp = array[pivot];
    array[pivot] = array[j];
    array[j] = temp;

    // Recursively sort the subarrays
    quicksort_strings(array, left, j - 1);
    quicksort_strings(array, j + 1, right);
  }
}

/*int main() {
    char *arr[] = {"apple", "orange", "banana", "kiwi", "grape", 
                    "pear", "mango", "blueberry", "strawberry", "peach", 
                    "pineapple", "papaya", "plum", "cherry", "blackberry"};
    int n = sizeof(arr) / sizeof(arr[0]);
    printf("*****Unsorted array:*****\n");
    wrt(arr, n);
    quicksort_strings(arr, 0, n - 1);
    printf("\n*****Sorted array:*****\n");
    wrt(arr, n);
    return 0;
}
*/