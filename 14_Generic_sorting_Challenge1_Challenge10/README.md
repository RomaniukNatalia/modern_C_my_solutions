**Challenge 14 (Generic sorting).** *Can you extend your sorting algorithms (challenge 1) to
other sort keys?
Can you condense your functions for different sort keys to functions that have the same signature
as qsort—that is, receive generic pointers to data, size information, and a comparison function
as parameters?
Can you extend the performance comparison of your sorting algorithms (challenge 10) to the C
library function qsort?*

## Code overview
1) The string sorting algorithms **mergesort_for_any_size** and **quicksort_strings** (see [Challenge 1](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/1_Sequential_sorting_algorithms) and [Challenge 10](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/10_Performance_comparison_of_sorting_algorithms_challenge1)) have been extended to the user-defined key data type **DATA** via **typedef**. Choose the data type by commenting out the one you don't want to use in **typedef_DATA.h**. Examples of integer arrays and string arrays are provided.
2) The code measures the execution time of both **quicksort**, **mergesort**, and the C library function **qsort**.
3) The results are printed including the theoretical ***N\*log(⁡N)*** values for each data size.

### Fuctions in the Code:
#### Mergesort: 
1) **`void mergesort_for_any_size(DATA key[], size_t sz, int (*cmp)(const DATA, const DATA))`**: This function sorts an array of **DATA** type using merge sort, regardless of the array size. It decomposes the array size into a sum of powers of 2, sorts the subarrays, and merges them back together.
2) **`void mergesort(DATA key[], size_t n, int (*cmp)(const DATA, const DATA))`**: This function sorts an array of **DATA** type using merge sort, where the array size is a power of 2. It merges subarrays of `key[]` into a subarray of `w[]` and writes `w` back into `key`.
3) **`void merge(DATA a[], DATA b[], DATA c[], size_t m, size_t n, int (*cmp)(const DATA, const DATA))`**: This function merges two sorted subarrays `a[]` of size `m` and `b[]` of size `n` into a single sorted subarray `c[]`.
4) **`void power_decomposition(size_t pow, size_t decomp[])`**: This function decomposes a positive integer into a sum of powers of 2. For example, 27 is decomposed into 16 + 8 + 2 + 1, and 31 is decomposed into 16 + 8 + 4 + 2 + 1.
#### Quicksort:
5) **`void quicksort(DATA arr[], size_t low, size_t high, int (*cmp)(const DATA, const DATA))`**: This function sorts an array of **DATA** type using the quicksort algorithm. It chooses the first element as the pivot, partitions the array, and recursively sorts the subarrays.
6) **`size_t partition(DATA arr[], size_t low, size_t high, int (*cmp)(const DATA, const DATA))`**: This function partitions the array for quicksort.
7) **`int cmp_charptr(const char* a, const char* b)`** and 
**`int cmp_charptr2(const void *a, const void *b)`**: These functions compare two strings for sorting. It is used by the **quicksort** and **qsort** functions to sort an array of strings.
8) **`int cmp_int(const int a, const int b)`** and 
**`int cmp_int2(const void *a, const void *b)`**: These functions compare two integers for sorting. It is used by the **quicksort** and **qsort** functions to sort an array of integers.
#### Comparison of sorting algorithms:
9) **`int generate_random_int()`**: Function to generate a random integer.
10) **`void generate_random_ints(int *array, size_t size)`**: Function to generate an array of random integers.
11) **`void compare_sorting_algorithms(size_t size, double *qsort_time, double *quicksort_time, double *mergesort_time)`**: Function to compare the sorting algorithms for integers.
12) **`char* generate_random_string(int length)`**: Function to generate a random string.
13) **`void generate_random_strings(char **array, int size)`**: Function to generate an array of random strings.
14) **`void free_strings(char **array, int size)`**: Function to free the memory allocated for the strings.
15) **`void compare_sorting_algorithms(int size, double *qsort_time, double *quicksort_time, double *mergesort_time)`**: Function to compare the sorting algorithms for strings.
#### Other functions: 
16) **`void wrt_int(int key[], size_t sz)`** and **`void wrt_charptr(char* key[], size_t sz)`**: These functions print the elements of the integers' or strings' array `key[]` of size `sz`.

### Input
This code generates random input data arrays for different data sizes. Choose the data type by commenting out the one you don't want to use in **typedef_DATA.h**!!!

### Output
This version of the program prints the comparison results in a table format, making it easy to observe the execution times and the theoretical N*log(⁡N) values:
- ***Data Size***: The size of the dataset.
- ***qsort Time***: The execution time for qsort (C library function).
- ***Quicksort Time***: The execution time for quicksort.
- ***Mergesort Time***: The execution time for mergesort.
- ***N\*log(N)***: The theoretical N*log(⁡N) value for comparison.

The results will be written to the files **"output/sorting_times_ints.dat"** and **"output/sorting_times_strings.dat"**. 

### Compiling and Running the Code
First of all, choose the data type by commenting out the one you don't want to use in **typedef_DATA.h**!!! You can compile this program with:
#### for Arrays of Integers:
```sh
gcc -Wall -Wextra -o mergesort_quicksort_ints mergesort_generic_iterative.c quicksort_generic_recursive.c main_ints.c -lm
./mergesort_quicksort_ints
```
#### for Arrays of Strings:
```sh
gcc -Wall -Wextra -o mergesort_quicksort_strings mergesort_generic_iterative.c quicksort_generic_recursive.c main_strings.c -lm
./mergesort_quicksort_strings
```
## Visualizing of Newton's method for Real-Valued Function using Gnuplot
Here are the gnuplot script **"plot_sorting_times_strings.gnuplot"** and **"plot_sorting_times_ints.gnuplot"** to plot the graphs with x-axis as the size of data ***N***, and y-axis as the ***execution time***. Each script will plot four graphs: ***N\*log(N)***, ***qsort Time***  ***mergesort time***, and ***quicksort time***. These scripts will generate a PNG files named **output/sorting_times_ints.png** and **output/sorting_times_strings.png**. To run this scripts, use the following commands in your terminal:
#### for Arrays of Integers:
```sh
gnuplot output/plot_sorting_times_ints.gnuplot
```
#### for Arrays of Strings:
```sh
gnuplot output/plot_sorting_times_strings.gnuplot
```
As we can see, for all algorithms and both types (integers and strings), a behavior is proportional to ***N\*log(N)***, where ***N*** is the number of elements that are sorted. See the following plot
![output/sorting_times_ints.png](https://github.com/RomaniukNatalia/modern_C_my_solutions/blob/main/14_Generic_sorting_Challenge1_Challenge10/output/sorting_times_ints.png)

![output/sorting_times_strings.png](https://github.com/RomaniukNatalia/modern_C_my_solutions/blob/main/14_Generic_sorting_Challenge1_Challenge10/output/sorting_times_strings.png)

