**Challenge 10 (Performance comparison of sorting algorithms).** *Can you compare the time efficiency of your sorting programs (challenge 1) with data sizes of several orders of magnitude?
Be careful to check that you have some randomness in the creation of the data and that the data size does not exceed the available memory of your computer.
For both algorithms, you should roughly observe a behavior that is proportional to N log N ,
where N is the number of elements that are sorted.*

This code:
1) Generates random strings for different data sizes.
2) Measures the execution time of both quicksort and mergesort.
3) Prints the results, including the theoretical Nlog⁡NN \log N values for each data size.

This version of the program prints the comparison results in a table format, making it easy to observe the execution times and the theoretical N*log(⁡N) values:
- ***Data Size***: The size of the dataset.
- ***Quicksort Time***: The execution time for quicksort.
- ***Mergesort Time***: The execution time for mergesort.
- ***N\*log(N)***: The theoretical Nlog⁡NN \log N value for comparison.

You can compile this program with
```
gcc -Wall -Wextra -o mergesort_quicksort_strings mergesort_string_iterative.c quicksort_string_recursive.c main.c -lm
./mergesort_quicksort_strings
```

Here is the gnuplot script **"plot_sorting_times.gnuplot"** to plot the graph with x-axis as the size of data ***N***, and y-axis as the ***execution time***. The script will plot three graphs: ***N\*log(N)***,  ***mergesort time***, and ***quicksort time***. This script will generate a PNG file named **sorting_times.png**. To run this script, use the following command in your terminal:
```
gnuplot plot_sorting_times.gnuplot
```
As we can see, for both algorithms, a behavior is proportional to ***N\*log(N)***,
where ***N*** is the number of elements that are sorted. See the following plot
![Performance comparison of sorting algorithms](https://github.com/RomaniukNatalia/modern_C_my_solutions/blob/main/10_Performance_comparison_of_sorting_algorithms_challenge1/sorting_times.png)

Here, the solution for [Challenge 1](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/1_Sequential_sorting_algorithms) has been used.
