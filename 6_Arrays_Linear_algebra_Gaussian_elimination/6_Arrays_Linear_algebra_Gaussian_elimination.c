/*Challenge 6 (Linear algebra). Some of the most important problems for which arrays are
used stem from linear algebra.
Can you write functions that do vector-to-vector or matrix-to-vector products at this point?
What about Gaussian elimination or iterative algorithms for matrix inversion?
*/
#include <stdio.h>

double vector_to_vector_product(size_t size, double vector1[static size], double vector2[static size]) {
    double result = 0.0;
    for (int i = 0; i < size; i++) {
        result += vector1[i] * vector2[i];
    }
    return result;
}

void matrix_to_vector_product(size_t rows, size_t cols, double matrix[static rows][cols], double vector[static cols], double result[static rows]) {
    for (int i = 0; i < rows; i++) {
        result[i] = 0.0;
        for (int j = 0; j < cols; j++) {
            result[i] += matrix[i][j] * vector[j];
        }
    }
}

void gaussian_elimination(size_t n, double matrix[static n][n+1], double result[static n]) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double ratio = matrix[j][i] / matrix[i][i];
            for (int k = i; k <= n; k++) {
                matrix[j][k] -= ratio * matrix[i][k];
            }
        }
    }

    for (int i = n - 1; i >= 0; i--) {
        result[i] = matrix[i][n];
        for (int j = i + 1; j < n; j++) {
            result[i] -= matrix[i][j] * result[j];
        }
        result[i] /= matrix[i][i];
    }
}

void print_vector(size_t size, double vector[static size]) {
    for (int i = 0; i < size; i++) {
        printf("%g ", vector[i]);
    }
    printf("\n");
}

void print_matrix(size_t rows, size_t cols, double matrix[static rows][cols]) {
    for (int i = 0; i < rows; i++) {
        print_vector(cols, matrix[i]);
    }
}

int main() {
    //double vector1[] = {1.0, 2.0, 3.0, 4.0};
    double vector1[] = {1.0, 2.0, 3.0};
    double vector2[] = {4.0, 5.0, 6.0};
    size_t size1 = sizeof(vector1) / sizeof(vector1[0]);
    size_t size2 = sizeof(vector2) / sizeof(vector2[0]);
    if (size1 != size2) {
        printf("Vectors must have the same size\n");
        return 1;
    }
    
    double result = vector_to_vector_product(size1, vector1, vector2);
    printf("Vector 1: ");
    print_vector(size1, vector1);
    printf("Vector 2: ");
    print_vector(size2, vector2);
    printf("Vector-to-vector product: %g\n\n", result);

    double matrix[][3] = {
        {1.0, 2.0, 3.0},
        {4.0, 5.0, 6.0},
        {7.0, 8.0, 9.0},
        {10.0, 11.0, 12.0},
    };
    size_t rows = sizeof(matrix) / sizeof(matrix[0]);
    size_t cols = sizeof(matrix[0]) / sizeof(matrix[0][0]);
    double product[rows];
    if(cols != size2) {
        printf("Matrix columns must be equal to vector size\n");
        return 1;
    }
    matrix_to_vector_product(rows, cols, matrix, vector2, product);
    printf("Matrix:\n");
    print_matrix(rows, cols, matrix);
    printf("Vector: ");
    print_vector(cols, vector2);
    printf("Matrix-to-vector product:\n");
    print_vector(rows, product);

    double matrix2[][4] = {
        {2.0, 1.0, -1.0, 8.0},
        {-3.0, -1.0, 2.0, -11.0},
        {-2.0, 1.0, 2.0, -3.0}
    };
    size_t n = sizeof(matrix2) / sizeof(matrix2[0]);
    double solution[n];
    printf("\nMatrix:\n");
    print_matrix(n, n + 1, matrix2);
    gaussian_elimination(n, matrix2, solution);
    printf("Gaussian Elimination Solutions: ");
    print_vector(n, solution);

    // Check the solution
    double check_matrix[][3] = {
        {2.0, 1.0, -1.0},
        {-3.0, -1.0, 2.0},
        {-2.0, 1.0, 2.0}
    };
    double check_product[n];
    matrix_to_vector_product(n, n, check_matrix, solution, check_product);

    printf("Check matrix:\n");
    print_matrix(n, n, check_matrix);
    printf("Check solution: ");
    print_vector(n, solution);
    printf("Check product: ");
    print_vector(n, check_product); 

    return 0;
}


/*
gcc 6_Arrays_Linear_algebra_Gaussian_elimination.c -o 6_Arrays_Linear_algebra_Gaussian_elimination
./6_Arrays_Linear_algebra_Gaussian_elimination
*/
