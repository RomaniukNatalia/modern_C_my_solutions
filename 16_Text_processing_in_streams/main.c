#include "headers.h"
#include <errno.h>
#include <signal.h>

enum { buf_max = 1000 }; // Maximum buffer size

// Signal handler for interruptions
void handle_signal(int sig) {
    fprintf(stderr, "Signal %d received. Terminating gracefully.\n", sig);
    exit(EXIT_FAILURE);
}

// Main function to demonstrate the functionality
int main() {
    // I. Read on stdin, dump modified text on stdout, and report diagnostics on stderr 
    printf("\n|--------------------------------------------------------------------------------|");
    printf("\n|I. Read on stdin, dump modified text on stdout, and report diagnostics on stderr|");
    printf("\n|--------------------------------------------------------------------------------|");
    char buffer[buf_max] = {}; // Buffer for input
    int ret = EXIT_FAILURE;    // Default exit status

    // Set up signal handler to handle interruptions (e.g., Ctrl+C)
    signal(SIGINT, handle_signal);

    // Read the input string from the user
    printf("\nENTER A STRING: ");
    fgets(buffer, buf_max, stdin);
    //fgets(buffer, sizeof(buffer), stdin);
    // Outputs to stdout with a basic modification (e.g., prepending "Modified: ")
    printf("MODIFIED STRING: ");
    buffer[strcspn(buffer, "\n")] = '\0'; // Remove the newline character from the input
    fprintf(stdout, "\"MODIFIED STRING: %s\"", buffer);
    // Flush stdout for immediate display in interactive programs
    fflush(stdout);

    if (ferror(stdin)) {
        // Error handling for stdin read failures
        fprintf(stderr, "Error reading from stdin: ");
        perror(NULL); // Provides a detailed error message
        errno = 0;    // Reset error code to avoid misleading future errors
    } else if (feof(stdin)) {
        // Gracefully handle end-of-file (EOF)
        fprintf(stderr, "End-of-file reached on stdin.\n");
        ret = EXIT_SUCCESS; // Mark successful execution
    }

    //II. Count the occurrences of each word in the string
    printf("\n|-----------------------------------------------------|");
    printf("\n|II. Count the occurrences of each word in the string|");
    printf("\n|-----------------------------------------------------|");
    
    int i;
    int  wordCount = 0;
    char **words = extractGeneral(buffer, &wordCount, isAlphanumeric); // Parse words
    printf("\nNumber of unique words: %d\n",  wordCount); 
   
    //Count the occurrences of each word in the string
    int *wordOccurrences = countOccurrences(buffer, words, wordCount, matchWord);

    // Print the occurrences of each word in the string
    printf("\nOccurrences of each word in the string: \n");
    for(int i = 0; i <  wordCount; i++){
        printf("The word [%s] occurs [%d] times\n", words[i], wordOccurrences[i]);
    }
    
    // III. Replace all occurrences of a word with another
    printf("\n|---------------------------------------------------|");
    printf("\n|III. Replace all occurrences of a word with another|");
    printf("\n|---------------------------------------------------|");

    char *oldWords4[] = {words[0], words[1], words[2], words[wordCount - 1]}; // Words to replace
    char *newWords4[] = {"words[0]", "words[1]", "words[2]", "words[wordCount - 1]"}; // Words to replace patterns with 
    int oldWordsCount4 = sizeof(oldWords4) / sizeof(oldWords4[0]);

    char *result = replacePatterns(buffer, oldWords4, newWords4, oldWordsCount4, matchWord);
    // Print the word and the new word for replacement
    for(int i = 0; i < oldWordsCount4; i++)
    printf("\nThe word \"%s\" will be replaced by a new word \"%s\"", oldWords4[i], newWords4[i]);
    printf("\nNEW STRING: \"%s\"\n", result);// Print the modified string
    
    free(result); // Free the allocated memory for result
    
    // IV. Replace all occurrences of a characters (from POSIX character classes) with custom strings
    printf("\n|------------------------------------------------------------------------------------------------------|");
    printf("\n|IV. Replace all counted occurrences of a characters (from POSIX character classes) with custom strings|");
    printf("\n|------------------------------------------------------------------------------------------------------|");

    char pattern[1000]; // String to hold the pattern
    strcpy(pattern, "[:digit:][:lower:][:upper:][:punct:][:digit:][:upper:]"); // Regular expression pattern
    char *newWords[] = { "Digit", "Lower", "Upper", "Punct"}; // Words to replace patterns with
    
    int patternCount = 0; // Number of patterns
    char **patterns = extractGeneral(pattern, &patternCount, isNotClosingBracket); // Parse patterns
    // Count the occurrences of each pattern in the string
    int *patternOccurrences = countOccurrences(buffer, patterns, patternCount, matchPattern);
    // POSIX-based replacement
    result = replacePatterns(buffer, patterns, newWords, patternCount, NULL);

    //Print the patterns, their numbers of occurrences and the new words for replacement
    printf("\nPatterns, their numbers of occurrences and the new words for replacement: \n");
    for(int i = 0; i < patternCount; i++){
        printf("The pattern [%s] occurs [%d] times and will be replaced by a new word \"%s\"\n", 
                patterns[i], patternOccurrences[i], newWords[i]);
    }

    // Print the modified string
    printf("NEW STRING: \"%s\"\n", result);
 
    // Free the allocated memory for result
    free(result);
    free(patterns);
    free(words);
    free(wordOccurrences);
    free(patternOccurrences);
    
    return ret;
}

//To compile and run:
//gcc -o main main.c matchPosixClassCharsAndWords.c countOccurrences.c extractSubstringsGeneric.c replacePosixClassCharsOrWords.c -lm
//./main

/*Challenge 16 (Text processing in streams). For text processing in streams, can you read on stdin, dump modified text on stdout and report diagnostics on stderr. Count the occurrences of a list of words. Count the occurrences of a regexp. Replace all occurrences of a word with another?*/