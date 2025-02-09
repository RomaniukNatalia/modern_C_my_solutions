**Challenge 1 (Sequential sorting algorithms).** *Can you do*
1. *A merge sort (with recursion)*
2. *A quick sort (with recursion)*

*on arrays with sort keys such as double or strings to your liking?
Nothing is gained if you don’t know whether your programs are correct. Therefore, can you
provide a simple test routine that checks whether the resulting array really is sorted?
This test routine should just scan once through the array and should be much, much faster than
your sorting algorithms.*

The **is_sorted** function checks whether the array is sorted. The function iterates through the array and compares adjacent elements. If any element is greater than the next element, it returns false. If the entire array is in order, it returns true. The test results are printed after sorting the arrays with both **merge sort** (with time complexity *O(n\*log(n))* in all cases (best, average, and worst-case)) and **quicksort** (with time complexity *O(n\*log(n))* in the best and average cases, and *O(n^2)* in the worst case).

Functions in the Code:
1) **`mergesort_for_any_size(char *key[], int sz)`**: This function sorts an array of strings using merge sort, regardless of the array size. It decomposes the array size into a sum of powers of 2, sorts the subarrays, and merges them back together.
2) **`mergesort(char *key[], int n)`**: This function sorts an array of strings using merge sort, where the array size is a power of 2. It merges subarrays of `key[]` into a subarray of `w[]` and writes `w` back into `key`.
3) **`merge(char *a[], char *b[], char *c[], int m, int n)`**: This function merges two sorted subarrays `a[]` of size `m` and `b[]` of size `n` into a single sorted subarray `c[]`.
4) **`power_decomposition(int pow, int decomp[])`**: This function decomposes a positive integer into a sum of powers of 2. For example, 27 is decomposed into 16 + 8 + 2 + 1, and 31 is decomposed into 16 + 8 + 4 + 2 + 1.
5) **`wrt(char *key[], int sz)`**: This function prints the elements of the array `key[]` of size `sz`.
6) **`compare_strings(const void *a, const void *b)`**: This function compares two strings for sorting. It is used by the quicksort function to sort an array of strings.
7) **`quicksort_strings(char **array, int left, int right)`**: This function sorts an array of strings using the quicksort algorithm. It chooses the first element as the pivot, partitions the array, and recursively sorts the subarrays.

I've used my solutions from 
P403_Exercise_24_P391_Quicksort_forArrayOfString.c
I've used my solutions [P403_Exercise_24_P391_Quicksort_forArrayOfString.c](https://github.com/RomaniukNatalia/a-book-on-C-my-solutions/blob/main/Ch_8_The_Preprocessor/P403_Exercise_24_P391_Quicksort_forArrayOfString.c) and [P315_Exercise_16_Merge_Sort_for_array_of_any_size](https://github.com/RomaniukNatalia/a-book-on-C-my-solutions/tree/main/Ch_6_Arrays_Pointers_Strings/P315_Exercise_16_Merge_Sort_for_array_of_any_size) from **"A book on C" by Al Kelley and Ira Pohl**

You can compile this program with
```
gcc quicksort_string_recursive.c mergesort_string_iterative.c main.c
./a.out
```
