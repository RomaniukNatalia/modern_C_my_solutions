#ifndef HEADERS_H
#define HEADERS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef int (*Condition)(char); // Type definition for a condition function
typedef int (*MatchFunction)(const char *, const char *); // Function pointer type for matching logic

// Helper function to check if an item exists in the array
int wordExists(char **array, int n, const char *item);

// Condition function for parsing patterns (e.g., '[...]')
int isNotClosingBracket(char c);

// Condition function for parsing words (alphanumeric characters)
int isAlphanumeric(char c);

// Generic parser function
const char *genericParse(const char *input, char **output, Condition condition);

// General extraction function
char **extractGeneral(const char *input, int *count, Condition condition);

// Helper function to check word matching in `countOccurrences`
int matchWord(const char *str, const char *word);

// Function to check if a character matches a POSIX character class
int matchPosixClass(const char *c, const char *pattern);

// Helper function to check pattern matching in `countOccurrences`
int matchPattern(const char *str, const char *pattern);

// Generic function to count occurrences of items (words or patterns)
int *countOccurrences(const char *str, char **items, int itemCount, MatchFunction matchFunc);

// Generic function to replace patterns (characters and words) in a string with their corresponding replacements
char* replacePatterns(const char *str, char **patterns, char **replacements, int patternCount, int (*isExactMatch)(const char*, const char*));

#endif