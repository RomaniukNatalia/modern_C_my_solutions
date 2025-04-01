#include <errno.h>
#include <signal.h>
#include "headers_16.h"

//#define BUF_MAX 1024
enum { BUF_MAX = 1000 }; // Maximum buffer size

// Signal handler for interruptions
void handle_signal(int sig) {
    fprintf(stderr, "Signal %d received. Terminating gracefully.\n", sig);
    exit(EXIT_FAILURE);
}


int main() {
    //Set the locale to support wide characters
    setlocale(LC_ALL, "");
    //I. Read on stdin, dump modified text on stdout, and report diagnostics on stderr
    wprintf(L"\n|--------------------------------------------------------------------------------|");
    wprintf(L"\n|I. Read on stdin, dump modified text on stdout, and report diagnostics on stderr|");
    wprintf(L"\n|--------------------------------------------------------------------------------|\n");
    
    wchar_t buffer[BUF_MAX] = {}; // Buffer for input
    int ret = EXIT_FAILURE;        // Default exit status

    //Set up signal handler to handle interruptions (e.g., Ctrl+C)
    signal(SIGINT, handle_signal);

    //Read the input string from the user
    wprintf(L"\nENTER A STRING: ");
    fgetws(buffer, BUF_MAX, stdin);

    //Outputs to stdout with a basic modification
    buffer[wcscspn(buffer, L"\n")] = L'\0'; // Remove the newline character from the input
    wprintf(L"MODIFIED STRING: \"Modified: %ls\"\n", buffer);

    // Error handling for stdin read failures
    if (ferror(stdin)) {
        fwprintf(stderr, L"Error reading from stdin: ");
        perror(NULL);
        errno = 0; // Reset error code to avoid misleading future errors
    } else if (feof(stdin)) {
        fwprintf(stderr, L"End-of-file reached on stdin.\n");
        ret = EXIT_SUCCESS;
    }

    // II. Count the occurrences of each word in the string
    wprintf(L"\n|-----------------------------------------------------|");
    wprintf(L"\n|II. Count the occurrences of each word in the string|");
    wprintf(L"\n|-----------------------------------------------------|\n");

    int wordCount = 0;
    wchar_t **words = extractGeneral_multibyte(buffer, &wordCount, isAlphanumeric_multibyte); // Parse words
    wprintf(L"\nNumber of unique words: %d\n", wordCount);

    // Count the occurrences of each word in the string
    int *wordOccurrences = countOccurrences_multibyte(buffer, words, wordCount, matchWord_multibyte);

    // Print the occurrences of each word in the string
    wprintf(L"\nOccurrences of each word in the string:\n");
    for (int i = 0; i < wordCount; i++) {
        wprintf(L"The word [%ls] occurs [%d] times\n", words[i], wordOccurrences[i]);
    }

    // III. Replace all occurrences of a word with another
    wprintf(L"\n|---------------------------------------------------|");
    wprintf(L"\n|III. Replace all occurrences of a word with another|");
    wprintf(L"\n|---------------------------------------------------|\n");

    wchar_t *oldWords[] = {words[0], words[1], words[2], words[wordCount - 1]};
    wchar_t *newWords[] = {L"newWord1", L"newWord2", L"newWord3", L"newWordLast"};
    int oldWordsCount = sizeof(oldWords) / sizeof(oldWords[0]);

    wchar_t *result = replacePatterns_multibyte(buffer, oldWords, newWords, oldWordsCount, matchWord_multibyte);

    // Print the modified string
    for (int i = 0; i < oldWordsCount; i++) {
        wprintf(L"The word \"%ls\" will be replaced by \"%ls\"\n", oldWords[i], newWords[i]);
    }
    wprintf(L"NEW STRING: \"%ls\"\n", result);

    //free(result);

    // Replace all occurrences of characters (from POSIX character classes) with custom strings
wprintf(L"\n|------------------------------------------------------------------------------------------------------|");
wprintf(L"\n| IV. Replace all occurrences of characters (from POSIX character classes) with custom strings |");
wprintf(L"\n|------------------------------------------------------------------------------------------------------|\n");

wchar_t pattern[] = L"[:digit:][:lower:][:upper:][:punct:]";
wchar_t *replacementWords[] = {L"Digit", L"Lower", L"Upper", L"Punct"};
int patternCount = 0;

// Extract patterns
wchar_t **patterns = extractGeneral_multibyte(pattern, &patternCount, isNotClosingBracket_multibyte);
if (patternCount != 4 || patterns == NULL) {
    wprintf(L"Error: The number of patterns extracted does not match the number of replacement words.\n");
    // Free extracted patterns array (if allocated)
    if (patterns != NULL) {
        for (int i = 0; i < patternCount; i++) {
            free(patterns[i]);
        }
        free(patterns);
    }
    return -1;
}

// Print extracted patterns
// wprintf(L"Extracted patterns:\n");
// for (int i = 0; i < patternCount; i++) {
//     wprintf(L"Pattern %d: %ls\n", i + 1, patterns[i]);
// }

// Count occurrences
int *patternOccurrences = countOccurrences_multibyte(buffer, patterns, patternCount, matchPattern_multibyte);
if (patternOccurrences == NULL) {
    wprintf(L"Error: Failed to count pattern occurrences.\n");
    for (int i = 0; i < patternCount; i++) {
        free(patterns[i]);
    }
    free(patterns);
    return -1;
}

// Print occurrences
// for (int i = 0; i < patternCount; i++) {
//     wprintf(L"Pattern %d: %ls, Occurrences: %d\n", i + 1, patterns[i], patternOccurrences[i]);
// }

wchar_t *resultRepPat = replacePatterns_multibyte(buffer, patterns, replacementWords, patternCount, NULL);

    // Print patterns, occurrences, and replacements
    wprintf(L"\nPatterns, their occurrences, and replacements:\n");
    for (int i = 0; i < patternCount; i++) {
        wprintf(L"The character(s) (according to pattern [%ls]) occurs [%d] times and will be replaced by \"%ls\"\n",
                patterns[i], patternOccurrences[i], replacementWords[i]);
    }

    wprintf(L"NEW STRING: \"%ls\"\n", resultRepPat);

    // Free allocated memory
    for (int i = 0; i < patternCount; i++) {
        free(patterns[i]);
    }
    free(patterns);
    free(patternOccurrences);
    free(resultRepPat);

    return ret;
}


//To compile and run:
//gcc -o main main.c countOccurrences_multibyte.c extractSubstringsGeneric_multibyte.c matchPosixClassCharsAndWords_multibyte.c replacePosixClassCharsOrWords_multibyte.c -lm
//./main

/*Challenge 16 (Text processing in streams). For text processing in streams, can you read on stdin, dump modified text on stdout and report diagnostics on stderr. Count the occurrences of a list of words. Count the occurrences of a regexp. Replace all occurrences of a word with another?*/
/*Завдання 16 (Обробка тексту в потоках). Для обробки тексту в потоках можна читати на stdin, виводити змінений текст на stdout і звітувати про діагностику на stderr. Підрахуйте повторення списку слів. Підрахувати повторення регулярного виразу. Замінити всі входження слова іншим? */
//Завдання 17 (Складність текстового процесора) . Чи можете ви розширити свій текстовий процесор (завдання 12), щоб використовувати багатобайтові символи? Чи можете ви також розширити його для обробки регулярних виразів, як-от пошук слова, виконання простого запиту заміни одного слова на інше, виконання запиту заміни регулярним виразом щодо певного слова та застосування групування регулярних виразів?