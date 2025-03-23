#include "headers.h"

// Generic function to replace patterns (characters and words) in a string with their corresponding replacements
char* replacePatterns(const char *str, char **patterns, char **replacements, int patternCount, int (*matchWord)(const char*, const char*)) {
    // Step 1: Count occurrences of each pattern in the string
    int *counts = countOccurrences(str, patterns, patternCount, matchWord ? matchWord : matchPosixClass);

    // Step 2: Calculate total extra space needed for the result string
    int totalExtraLength = 0;
    for (int i = 0; i < patternCount; i++) {
        int replacementLen = strlen(replacements[i]); // Length of replacement string
        int patternLen = matchWord ? strlen(patterns[i]) : 1; // Length of the pattern (1 for POSIX patterns)
        totalExtraLength += counts[i] * (replacementLen - patternLen); // Total extra space based on difference in lengths
    }

    // Step 3: Allocate memory for the resulting string
    int strLen = strlen(str); // Length of the original string
    char *result = (char *)malloc(strLen + totalExtraLength + 1); // Allocate memory for the new string

    if (result == NULL) { // Check if memory allocation was successful
        printf("Memory allocation failed\n");
        free(counts); // Free the counts array to avoid memory leaks
        exit(1); 
    }

    // Step 4: Perform the replacement process
    char *temp = result; // Pointer to traverse and build the resulting string
    for (int i = 0; i < strLen; i++) {
        int matchFound = 0; // Flag to indicate if a match was found
        for (int j = 0; j < patternCount; j++) {
            // Check for a match using either the exact match function or POSIX match logic
            if ((matchWord && matchWord(&str[i], patterns[j])) ||
                (!matchWord && matchPosixClass(&str[i], patterns[j]))) {
                int replacementLen = strlen(replacements[j]); 
                strcpy(temp, replacements[j]); // Copy the replacement string into the result
                temp += replacementLen; // Advance the result pointer
                matchFound = 1;

                // Skip additional characters in the input string for exact matches
                if (matchWord) {
                    int patternLen = strlen(patterns[j]); // Length of the matched pattern
                    i += patternLen - 1; // Skip the rest of the pattern in the input string
                }
                break; // Exit the inner loop as the match is handled
            }
        }
        if (!matchFound) { // If no match was found, copy the current character as is
            *temp++ = str[i];
        }
    }

    *temp = '\0'; // Null-terminate the resulting string
    free(counts); 
    return result; 
}