#ifndef HEADERS_16_H
#define HEADERS_16_H

#include <wchar.h>
#include <wctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <locale.h>

typedef int (*Condition)(wchar_t); // Type definition for a condition function
typedef int (*MatchFunction)(const wchar_t *, const wchar_t *); // Function pointer type for matching logic

// Helper function to check if an item exists in the array
int wordExists_multibyte(wchar_t **array, int n, const wchar_t *item); 

// Condition function for parsing patterns (e.g., '[...]')
int isNotClosingBracket_multibyte(wchar_t c);

// Condition function for parsing words (alphanumeric characters)
int isAlphanumeric_multibyte(wchar_t c);

// Generic parser function
const wchar_t *genericParse_multibyte(const wchar_t *input, wchar_t **output, int (*condition)(wchar_t));

// Function to extract substrings from a given input string based on a given condition
wchar_t **extractGeneral_multibyte(const wchar_t *input, int *count, int (*condition)(wchar_t));

// Helper function to check word matching in `countWordsListOccurrences`
int matchWord_multibyte(const wchar_t *str, const wchar_t *word);

// Function to check if a character matches a POSIX character class
int matchPosixClass_multibyte(const wchar_t *c, const wchar_t *pattern);

// Helper function to check pattern matching in `countWordPatternOccurrences`
int matchPattern_multibyte(const wchar_t *str, const wchar_t *pattern); 

// Generic function to count occurrences of items (words or patterns) in a wide-character string
int *countOccurrences_multibyte(const wchar_t *str, wchar_t **items, int itemCount, int (*matchFunc)(const wchar_t *, const wchar_t *));

// Generic function to replace patterns (characters and words) in a string with their corresponding replacements
wchar_t* replacePatterns_multibyte(const wchar_t *str, wchar_t **patterns, wchar_t **replacements, int patternCount, int (*matchWord)(const wchar_t*, const wchar_t*));

#endif