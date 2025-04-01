#include "headers_16.h"

// Generic function to count occurrences of items (words or patterns) in a wide-character string
int *countOccurrences_multibyte(const wchar_t *str, wchar_t **items, int itemCount, int (*matchFunc)(const wchar_t *, const wchar_t *)) {
    if (str == NULL || items == NULL || matchFunc == NULL || itemCount <= 0) {
        wprintf(L"Invalid input arguments\n");
        return NULL;
    }

    int *count = (int *)malloc(itemCount * sizeof(int)); // Array to hold the count of each item
    if (count == NULL) {
        wprintf(L"Memory allocation failed\n");
        exit(1);
    }

    // Initialize the count array
    for (int i = 0; i < itemCount; i++) {
        count[i] = 0;
    }

    // Iterate through the wide-character string and items to count occurrences
    for (int i = 0; i < itemCount; i++) {
        const wchar_t *ptr = str;
        while (*ptr != L'\0') {
            // if (matchFunc(ptr, items[i])){
            //     count[i]++;
            // }
            //     ptr++;
            if (matchFunc(ptr, items[i])){
                count[i]++;
                ptr++; // Advance by one character
            }else{
                ptr++; // Always advance the pointer
            }
        }
    }

    return count;
}


