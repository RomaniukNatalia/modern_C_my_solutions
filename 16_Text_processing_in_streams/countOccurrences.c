#include "headers.h"

// Generic function to count occurrences of items (words or patterns)
int *countOccurrences(const char *str, char **items, int itemCount, MatchFunction matchFunc) {
    int *count = (int *)malloc(itemCount * sizeof(int)); // Array to hold the count of each item
    if (count == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    // Initialize the count array
    for (int i = 0; i < itemCount; i++) {
        count[i] = 0;
    }

    // Iterate through the string and items to count occurrences
    for (int i = 0; i < itemCount; i++) {
        const char *ptr = str;
        while (*ptr != '\0') {
            if (matchFunc(ptr, items[i])) {
                count[i]++;
            }
            ptr++;
        }
    }

    return count;
}