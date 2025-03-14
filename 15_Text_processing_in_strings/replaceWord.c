#include "headers.h"

// Function to replace occurrences of patterns from POSIX character classes with corresponding newWords in str and return a new string
char* replaceWord(const char *str, char **patterns, char **newWords, int patternCount) {
    char *result; // Resulting string with replacements
    char *temp; // Temporary pointer to result to traverse and build the result string
    int i, cnt = 0; // Counter and index
    int newLen, patternLen; // Length of newWord and pattern
    int strLen = strlen(str); // Length of str

    // Count the number of matches in str
    for (i = 0; i < strLen; i++) {
        for (int j = 0; j < patternCount; j++) {
            if (matchPosixClass(str[i], patterns[j])) {
                cnt++;
                break;
            }
        }
    }

    // Allocate memory for the new string
    result = (char *)malloc(strLen + cnt * 100 + 1); // Allocate extra space for replacements

    // Check if memory allocation was successful
    if (result == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    temp = result;
    for (i = 0; i < strLen; i++) {
        int matchFound = 0;
        for (int j = 0; j < patternCount; j++) {
            if (matchPosixClass(str[i], patterns[j])) {
                newLen = strlen(newWords[j]);
                strcpy(temp, newWords[j]);
                temp += newLen;
                matchFound = 1;
                break;
            }
        }
        if (!matchFound) {
            *temp++ = str[i];
        }
    }

    *temp = '\0';
    return result;
}