#include "headers_16.h"

// Helper function to check if an item exists in the array
int wordExists_multibyte(wchar_t **array, int n, const wchar_t *item) {
    for (int i = 0; i < n; i++) {
        if (wcscmp(array[i], item) == 0) {
            return 1; // Item exists
        }
    }
    return 0; // Item does not exist
}

// Condition function for parsing patterns (e.g., '[...]')
int isNotClosingBracket_multibyte(wchar_t c) {
    return c != L']';
}

// Condition function for parsing words (alphanumeric characters)
int isAlphanumeric_multibyte(wchar_t c) {
    return iswalnum(c);
}

// Generic parser function
const wchar_t *genericParse_multibyte(const wchar_t *input, wchar_t **output, int (*condition)(wchar_t)) {
    while (*input && !condition(*input)) input++;
    const wchar_t *start = input;
    while (*input && condition(*input)) input++; // Skip until condition is met
    if (*input == L']') input++; // For patterns, move past the closing symbol (e.g., ']')
    
    int len = input - start;
    if (len > 0) {
        *output = malloc((len + 1) * sizeof(wchar_t)); // Allocate memory for the extracted item
        wcsncpy(*output, start, len);
        (*output)[len] = L'\0';
    } else {
        *output = NULL; // No valid item parsed
    }

    return input;
}

wchar_t **extractGeneral_multibyte(const wchar_t *input, int *count, int (*condition)(wchar_t)) {
    int n = 0;
    int capacity = 100;
    wchar_t **result = malloc(capacity * sizeof(wchar_t *)); // Allocate memory for result pointers
    if (!result) {
        wprintf(L"Memory allocation failed\n");
        return NULL;
    }

    const wchar_t *p = input;
    while (*p) {
        wchar_t *item = NULL;
        p = genericParse_multibyte(p, &item, condition); // Use the generic parser
        if (item && !wordExists_multibyte(result, n, item)) {
            if (n >= capacity) {
                capacity *= 2; // Double the capacity
                wchar_t **temp = realloc(result, capacity * sizeof(wchar_t *));
                if (!temp) {
                    wprintf(L"Memory reallocation failed\n");
                    free(item);
                    break;
                }
                result = temp;
            }
            result[n++] = item;
        } else if (item) {
            free(item); // Free memory if item already exists
        }
    }

    *count = n;
    return result;
}



