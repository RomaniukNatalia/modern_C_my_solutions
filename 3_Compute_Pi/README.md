**Challenge 3 (π).** *Compute the N first decimal places of π*

# Compute π with the Bailey–Borwein–Plouffe (BBP) Formula

This project demonstrates how to approximate `π` using the BBP formula in C. The BBP formula offers a remarkable series expansion that converges rapidly and can compute `π` to many decimal places. This implementation compares the computed `π` with the constant `M_PI` from the standard math library.

## Overview

The core idea behind this program is to approximate `π` using the following series expansion (the BBP formula):
<<<<<<< HEAD

\[
\pi = \sum_{k=0}^{n-1} \frac{1}{16^k} \left( \frac{4}{8k+1} - \frac{2}{8k+4} - \frac{1}{8k+5} - \frac{1}{8k+6} \right)
\]

- **Function `compute_pi`:**  
=======
```Latex
\[
\pi = \sum_{k=0}^{n-1} \frac{1}{16^k} \left( \frac{4}{8k+1} - \frac{2}{8k+4} - \frac{1}{8k+5} - \frac{1}{8k+6} \right)
\]
```
- **`void compute_pi(int n)`**  
>>>>>>> 36bb1c3a781efb1460eb2b439de84c69cea2d26d
  This function iterates `n` times (where `n` corresponds to the desired precision or number of terms in the series) and sums the terms of the series to compute an approximation for π. The use of `pow(16, k)` in each term underscores the algorithm's reliance on powers of 16 to scale contributions for each term.

## Compilation and Running the Program

To compile the source code and run the program, use the GCC compiler with the math library linked:
```bash
gcc -o compute_pi 3_Compute_Pi.c -lm
./compute_pi
```
The `-lm` flag is required to link with the math library for functions like `pow()` and to access the constant `M_PI`.

## Example Input

The program will prompt you:

```
Enter the number of decimal places of π to compute:
```

Enter an appropriate integer value. The output will display your computed approximation of π to the desired precision and also show the value of `M_PI` for easy comparison.

## Example Output

```
Enter the number of decimal places of π to compute: 10
First 10 decimal places of π: 3.1415926536

M_PI from math.h: 3.1415926536
```

The actual values depend on the precision and the number of terms used in the series.

## References: The BBP Formula

The **Bailey–Borwein–Plouffe (BBP)** formula is an algorithm for calculating the nth digit of π in base 16 (hexadecimal) without needing to compute the preceding digits. This property makes the BBP formula uniquely interesting for digit extraction problems. Although in this implementation we sum `n` terms for approximation rather than extracting specific digits, the underlying series remains the same.

1) ["The BBP Algorithm for Pi" David H. Bailey, September 17, 2006](https://www.davidhbailey.com/dhbpapers/bbp-alg.pdf)
<<<<<<< HEAD
2) [Weisstein, Eric W. "BBP Formula." From MathWorld--A Wolfram Web Resource. https://mathworld.wolfram.com/BBPFormula.html](https://mathworld.wolfram.com/BBPFormula.html)
=======
2) [Weisstein, Eric W. "BBP Formula." From MathWorld--A Wolfram Web Resource. https://mathworld.wolfram.com/BBPFormula.html](https://mathworld.wolfram.com/BBPFormula.html)
>>>>>>> 36bb1c3a781efb1460eb2b439de84c69cea2d26d
