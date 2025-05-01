**Challenge 4 (Linear algebra).** *Some of the most important problems for which arrays are used stem from linear algebra.*

*Can you write functions that do vector-to-vector or matrix-to-vector products at this point? What about Gaussian elimination or iterative algorithms for matrix inversion?*

# Linear Algebra in C: Array Operations and Gaussian Elimination

This project demonstrates essential linear algebra operations implemented in C using arrays. It features functions for:
- Calculating the dot product (vector-to-vector product)
- Multiplying a matrix by a vector (matrix-to-vector product)
- Solving systems of linear equations using Gaussian elimination

Additionally, utility functions are provided for printing vectors and matrices.

## Overview

The code includes the following key functions:

<<<<<<< HEAD
- **`vector_to_vector_product`**  
  Calculates the dot product of two vectors of equal size by summing the product of their corresponding elements.

- **`matrix_to_vector_product`**  
  Multiplies a matrix by a vector. For each row of the matrix, it computes the dot product with the vector, yielding a result vector.

- **`gaussian_elimination`**  
=======
- **`double vector_to_vector_product(size_t size, double vector1[static size], double vector2[static size])`**  
  Calculates the dot product of two vectors of equal size by summing the product of their corresponding elements.

- **`void matrix_to_vector_product(size_t rows, size_t cols, double matrix[static rows][cols], double vector[static cols], double result[static rows])`**  
  Multiplies a matrix by a vector. For each row of the matrix, it computes the dot product with the vector, yielding a result vector.

- **`void gaussian_elimination(size_t n, double matrix[static n][n+1], double result[static n])`**  
>>>>>>> 36bb1c3a781efb1460eb2b439de84c69cea2d26d
  Solves a system of linear equations provided in augmented matrix form. The process involves:
  - **Forward Elimination:** Transforming the matrix into an upper triangular form.
  - **Back-Substitution:** Computing the solution vector from the triangular matrix.

- **Utility Functions:**  
<<<<<<< HEAD
  - `print_vector`: Prints the elements of a vector.
  - `print_matrix`: Prints a 2D array by printing each row as a vector.

The `main` function demonstrates these functions by:
=======
  - **`void print_vector(size_t size, double vector[static size])`**: Prints the elements of a vector.
  - **`void print_matrix(size_t rows, size_t cols, double matrix[static rows][cols])`**: Prints a 2D array by printing each row as a vector.

The **`main`** function demonstrates these functions by:
>>>>>>> 36bb1c3a781efb1460eb2b439de84c69cea2d26d
1. Computing and printing the vector-to-vector product of two 3-element vectors.
2. Performing a matrix-to-vector multiplication with a 4x3 matrix and a 3-element vector.
3. Solving a system of 3 linear equations via Gaussian elimination and verifying the solution with a check matrix multiplication.

## Compilation and Running the Program

Compile and run the code using GCC with the following commands:

```bash
gcc 6_Arrays_Linear_algebra_Gaussian_elimination.c -o 6_Arrays_Linear_algebra_Gaussian_elimination
./6_Arrays_Linear_algebra_Gaussian_elimination
```
The program outputs the results for each operation:
- The dot product of two vectors.
- The product of a matrix and a vector.
- The solution to a system of linear equations using Gaussian elimination.
- A verification of the Gaussian elimination solution.

## Output

```bash
Vector 1: 1 2 3 
Vector 2: 4 5 6 
Vector-to-vector product: 32

Matrix:
1 2 3 
4 5 6 
7 8 9 
10 11 12 
Vector: 4 5 6 
Matrix-to-vector product:
32 77 122 167 

Matrix:
2 1 -1 8 
-3 -1 2 -11 
-2 1 2 -3 
Gaussian Elimination Solutions: 2 3 -1 
Check matrix:
2 1 -1 
-3 -1 2 
-2 1 2 
Check solution: 2 3 -1 
Check product: 8 -11 -3 
```
