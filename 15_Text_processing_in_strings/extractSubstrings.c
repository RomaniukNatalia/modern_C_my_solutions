#include "headers.h"

// Function to extract substrings from the regular expression pattern
char **extractSubstrings(const char *pattern, int *count) {
    int n = 0;
    const char *p = pattern;
    char **substrings = malloc(100 * sizeof(char *)); // Allocate memory for substring pointers

    while (*p) {
        if (*p == '[') {
            const char *start = p;
            while (*p && *p != ']') p++;
            if (*p == ']') p++;
            int len = p - start;
            char *substr = malloc((len + 1) * sizeof(char)); // Allocate memory for substring
            strncpy(substr, start, len);
            substr[len] = '\0';
            substrings[n++] = substr;
        } else {
            p++;
        }
    }

    *count = n;
    return substrings;
}