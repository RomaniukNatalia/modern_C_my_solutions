#include "macros_18.h"

int main() {
    // I. Example usage of is_null_pointer_constant
    // Examples of Null Pointer Constants
    
    //1. Integer Literal 0:
    int *ptr1 = 0; // ptr1 is a null pointer constant
    //2. Void Pointer Explicitly Initialized to 0:
    void *void_ptr1 = 0; // void_ptr1 is also a null pointer constant
    //3. Cast of 0:
    int *ptr2 = (int *)0; // ptr2 is a null pointer constant due to the cast
    void *void_ptr2 = (void *)0; // Similar for void_ptr2
    //4. Expression Evaluating to 0:
    int *ptr3 = true ? 0 : 0; // ptr3 is a null pointer constant
    void *void_ptr3 = true ? 0 : 0; // Similar for void_ptr3

    // Outputs
    printf("|----------------------------------------------|\n");
    printf("| I. Example usage of is_null_pointer_constant |\n");
    printf("|----------------------------------------------|\n");
    printf("I.1. Is ptr1 a null pointer constant? %s\n", is_null_pointer_constant(ptr1) ? "Yes" : "No");
    printf("I.2. Is void_ptr1 a null pointer constant? %s\n", is_null_pointer_constant(void_ptr1) ? "Yes" : "No");
    printf("I.3. Is ptr2 a null pointer constant? %s\n", is_null_pointer_constant(ptr2) ? "Yes" : "No");
    printf("I.3. Is void_ptr2 a null pointer constant? %s\n", is_null_pointer_constant(void_ptr2) ? "Yes" : "No");
    printf("I.4. Is ptr3 a null pointer constant? %s\n", is_null_pointer_constant(ptr3) ? "Yes" : "No");
    printf("I.4. Is void_ptr3 a null pointer constant? %s\n", is_null_pointer_constant(void_ptr3) ? "Yes" : "No");

    //Examples of Non-Null Pointer Constants
    //5. Valid Non-NULL Pointer
    int valid_var = 42; // A valid integer variable
    int *non_null_ptr = &valid_var; // Pointer initialized to valid_var's address
    //6. Pointer to Dynamically Allocated Memory:
    int *dynamic_ptr = malloc(sizeof(int)); // Dynamically allocated pointer
    if (dynamic_ptr != NULL){
        *dynamic_ptr = 100; // Assign some value to avoid uninitialized memory warnings
    }
    //7. Pointer to Struct
    struct example{
        int field;
    };
    struct example e;
    struct example *struct_ptr = &e; // Valid pointer to a struct
    //8. Cast to Void Pointer
    int var = 10;
    void *non_null_void_ptr = (void *)&var; // Void pointer cast to a valid address
    //9. Pointer Arithmetic
    int arr[] = {1, 2, 3};
    int *array_ptr = arr;
    int *non_null_ptr_arithmetic = array_ptr + 1; // Pointer to the second element of the array

    // Outputs
    // Testing the macro
    printf("I.5. Is non_null_ptr a null pointer constant? %s\n", is_null_pointer_constant(non_null_ptr) ? "Yes" : "No");
    printf("I.6. Is struct_ptr a null pointer constant? %s\n", is_null_pointer_constant(struct_ptr) ? "Yes" : "No");
    printf("I.7. Is non_null_ptr_arithmetic a null pointer constant? %s\n", is_null_pointer_constant(non_null_ptr_arithmetic) ? "Yes" : "No");
    printf("I.8. Is dynamic_ptr a null pointer constant? %s\n", is_null_pointer_constant(dynamic_ptr) ? "Yes" : "No");
    printf("I.9. Is non_null_void_ptr a null pointer constant? %s\n", is_null_pointer_constant(non_null_void_ptr) ? "Yes" : "No");

    // II. Examples of Integer Constant Expression of Value 0 (ICEV0)
    printf("|--------------------------------------------------------|\n");
    printf("| II. Examples of Integer Constant Expression of Value 0 |\n");
    printf("|--------------------------------------------------------|\n");
    // 1. Literal 0
    printf("II.1. Is literal 0 ICEV0? %s\n", is_zero_ice(0) ? "Yes" : "No");
    // 2. Ternary expression resulting in 0
    printf("II.2. Is ternary 0 ICEV0? %s\n", is_zero_ice(true ? 0 : 0) ? "Yes" : "No");
    // 3. Pointer cast to void *
    void *ptr = (void *)0;
    printf("II.3. Is ptr (void * cast of 0) ICEV0? %s\n", is_zero_ice(ptr) ? "Yes" : "No");

    // Examples of Non-ICEV0
    // 4. Non-zero integer expression
    printf("II.4. Is literal 1 ICEV0? %s\n", is_zero_ice(1) ? "Yes" : "No");
    // 5. Dynamically computed integer (not a constant)
    int x1 = 0;
    int x2 = 1;
    int x3 = x1 + x2; // Dynamically computed
    printf("II.5. Is dynamically computed x1 + x2 ICEV0? %s\n", is_zero_ice(x3) ? "Yes" : "No");

    // III. Examples of Integer Constant Expression (ICE)
    printf("|---------------------------------------------------|\n");
    printf("| III. Examples of Integer Constant Expression (ICE)|\n");
    printf("|---------------------------------------------------|\n");
    // 1. Literal integer constant
    printf("III.1. Is literal 0 an ICE? %s\n", isice(0) ? "Yes" : "No");
    // 2. Non-zero integer constant
    printf("III.2. Is literal 42 an ICE? %s\n", isice(42) ? "Yes" : "No");
    // 3. Expression resulting in an integer constant
    printf("III.3. Is 21 + 21 an ICE? %s\n", isice(21 + 21) ? "Yes" : "No");

    // Examples of Non-ICE
    // 4. Dynamically computed integer
    int x = 10;
    int y = 20;
    int dynamic = x + y; // Dynamically computed
    printf("III.4. Is dynamically computed x + y an ICE? %s\n", isice(dynamic) ? "Yes" : "No");
    // 5. Floating-point constant cast to integer
    double pi = 3.14;
    printf("III.5. Is pi cast to int an ICE? %s\n", isice((int)pi) ? "Yes" : "No");
    
    return 0;
}
