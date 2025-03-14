#include "headers.h"

// Main function to demonstrate the functionality
int main() {
    char str[1000]; // String to hold the input
    char pattern[1000]; // String to hold the pattern
    int patternCount, i;
    strcpy(pattern, "[:digit:][:lower:][:upper:]"); // Regular expression pattern
    //char *patterns[] = { "[:digit:]", "[:lower:]"}; // POSIX character class patterns
    char *newWords[] = { "D", "L", "U"}; // Words to replace patterns with
    //int patternCount = sizeof(patterns) / sizeof(patterns[0]);
    char *result; // Pointer to hold the result string

    // Read the input string from the user
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove the newline character from the input

    // Extract patterns from the pattern
    char **patterns = extractSubstrings(pattern, &patternCount);

    // Perform replacement
    result = replaceWord(str, patterns, newWords, patternCount);

    //Print the patterns and the new words
    for(int i = 0; i < patternCount; i++){
        printf("Characters will be replaced by a New Word: %s according to Pattern: %s \n", newWords[i], patterns[i]);
    }

    // Print the modified string
    printf("New string: %s\n", result);

    // Free the allocated memory for result
    free(result);

    return 0;
}

//To compile and run:
//gcc main.c extractSubstrings.c matchPosixClass.c replaceWord.c -o main
//./main