**Challenge 9 (Factorization).** *Now that we’ve covered functions, see wether you can implement
a program factor that receives a number N on the command line and prints out*
```
N: F0 F1 F2 ...
```
*where F0 and so on are all the prime factors of N.
The core of your implementation should be a function that, given a value of type size_t, returns
its smallest prime factor.
Extend this program to receive a list of such numbers and output such a line for each of them.*

This is an implementation of a program in C that factors a given number into its prime factors and prints them out. This program also handles multiple numbers from the command line.

This program includes two main parts:
1) **smallest_prime_factor(size_t n)**: This function finds and returns the smallest prime factor of a given number n.
2) **print_prime_factors(size_t n)**: This function prints all prime factors of a given number n.

You can compile this program with 
```
gcc -Wall -Wextra -Wpedantic -Werror -std=c11 -o factorization main.c factorization.c
./factorization 10 20 30 40 50 60 70 80 90 100
```
