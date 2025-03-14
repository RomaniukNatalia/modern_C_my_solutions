#ifndef HEADERS_H
#define HEADERS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to extract substrings from the regular expression pattern
char **extractSubstrings(const char *pattern, int *count);

// Function to check if a character matches a POSIX character class
int matchPosixClass(char c, const char *pattern);

// Function to replace occurrences of patterns from POSIX character classes with corresponding newWords in str and return a new string
char* replaceWord(const char *str, char **patterns, char **newWords, int patternCount);

#endif