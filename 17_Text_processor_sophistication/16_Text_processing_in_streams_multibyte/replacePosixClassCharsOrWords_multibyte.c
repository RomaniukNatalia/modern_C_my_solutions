#include "headers_16.h"

// Generic function to replace patterns (characters and words) in a string with their corresponding replacements
wchar_t* replacePatterns_multibyte(const wchar_t *str, wchar_t **patterns, wchar_t **replacements, int patternCount, int (*matchWord_multibyte)(const wchar_t*, const wchar_t*)) {
    // Step 1: Count occurrences of each pattern in the string
    int *counts = countOccurrences_multibyte(str, patterns, patternCount, matchWord_multibyte ? matchWord_multibyte : matchPosixClass_multibyte);

    // Step 2: Calculate total extra space needed for the result string
    int totalExtraLength = 0;
    for (int i = 0; i < patternCount; i++) {
        int replacementLen = wcslen(replacements[i]); // Length of replacement string
        int patternLen = matchWord_multibyte ? wcslen(patterns[i]) : 1; // Length of the pattern (1 for character patterns)
        totalExtraLength += counts[i] * abs(replacementLen - patternLen); // Total extra space based on length difference
        //wprintf(L"Pattern %ls, Counts: %d, Replacement Length: %d, Pattern Length: %d\n", patterns[i], counts[i], replacementLen, patternLen);
    }

    // Step 3: Allocate memory for the resulting string
    int strLen = wcslen(str); // Length of the original string
    wchar_t *result = malloc((strLen + totalExtraLength + 1) * sizeof(wchar_t));//
    // wprintf(L"String length: %d, Total Extra Length: %d, Allocated Size: %d,  sizeof(wchar_t)=%d\n",
    //     strLen, totalExtraLength, (strLen + totalExtraLength + 1),  sizeof(wchar_t));

    if (result == NULL) { // Check if memory allocation was successful
        wprintf(L"Memory allocation failed\n");
        free(counts); // Free the counts array to avoid memory leaks
        exit(1);
    }

    // Step 4: Perform the replacement process
    wchar_t *temp = result; // Pointer to traverse and build the resulting string
    for (int i = 0; i < strLen; i++) {
        int matchFound = 0; // Flag to indicate if a match was found
        for (int j = 0; j < patternCount; j++) {
            // Check for a match using the exact match function
            if ((matchWord_multibyte&&matchWord_multibyte(&str[i], patterns[j])) || 
                (!matchWord_multibyte&&matchPosixClass_multibyte(&str[i], patterns[j]))) {
                //wprintf(L"Matching character: %lc, Pattern: %ls, Match Result: %d\n", str[i], patterns[j], matchPosixClass_multibyte(&str[i], patterns[j]));    
                int replacementLen = wcslen(replacements[j]); 
                wcscpy(temp, replacements[j]); // Copy the replacement string into the result
                temp += replacementLen; // Advance the result pointer
                matchFound = 1;

                // Skip additional characters in the input string for exact matches
                if(matchWord_multibyte) {
                    int patternLen = wcslen(patterns[j]); // Length of the matched pattern
                    i += patternLen - 1; // Skip the rest of the pattern in the input string
                }
                break; // Exit the inner loop as the match is handled
            }
        }
        if (!matchFound) { // If no match was found, copy the current character as is
            *temp++ = str[i];
        }
    }

    *temp = L'\0'; // Null-terminate the resulting string
    free(counts);
    return result;
}
