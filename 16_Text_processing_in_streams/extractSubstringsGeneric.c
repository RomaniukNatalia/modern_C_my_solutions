#include "headers.h"

// Helper function to check if an item exists in the array
int wordExists(char **array, int n, const char *item) {
    for (int i = 0; i < n; i++) {
        if (strcmp(array[i], item) == 0) {
            return 1; // Item exists
        }
    }
    return 0; // Item does not exist
}

// Condition function for parsing patterns (e.g., '[...]')
int isNotClosingBracket(char c) {
    return c != ']';
}

// Condition function for parsing words (alphanumeric characters)
int isAlphanumeric(char c) {
    return isalnum(c);
}

// Generic parser function
const char *genericParse(const char *input, char **output, Condition condition) {
    while (*input && !condition(*input)) input++; 
    const char *start = input;
    while (*input && condition(*input)) input++; // Skip until condition is met
    if (*input == ']') input++; // For patterns, move past the closing symbol (e.g., ']')
        
    int len = input - start;
    if (len > 0) {
        *output = malloc((len + 1) * sizeof(char)); // Allocate memory for the extracted item
        strncpy(*output, start, len);
        (*output)[len] = '\0';
    } else {
        *output = NULL; // No valid item parsed
    }

    return input;
}

//This function extracts substrings from a given input string based on a given condition.
char **extractGeneral(const char *input, int *count, Condition condition) {
    int n = 0;
    char **result = malloc(100 * sizeof(char *)); // Allocate memory for result pointers
    const char *p = input;

    while (*p) {
        char *item = NULL;
        p = genericParse(p, &item, condition); // Use the generic parser
        if (item && !wordExists(result, n, item)) {
            result[n++] = item;
        } else if (item) {
            free(item); // Free memory if item already exists
        }
    }

    *count = n;
    return result;
}

