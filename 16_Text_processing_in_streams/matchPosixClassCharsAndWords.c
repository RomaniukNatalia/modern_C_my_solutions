#include "headers.h"

// Helper function to check word matching in `countWordsListOccurrences`
int matchWord(const char *str, const char *word) {
    int len = strlen(word);
    return strncmp(str, word, len) == 0 &&
           (str[len] == '\0' || ispunct(str[len]) || isspace(str[len]));
}

// Function to check if a character matches a POSIX character class
// int matchPosixClass(char c, const char *pattern) {
//     if (strcmp(pattern, "[:alnum:]") == 0) return isalnum(c);
//     if (strcmp(pattern, "[:alpha:]") == 0) return isalpha(c);
//     if (strcmp(pattern, "[:blank:]") == 0) return (c == ' ' || c == '\t');
//     if (strcmp(pattern, "[:cntrl:]") == 0) return iscntrl(c);
//     if (strcmp(pattern, "[:digit:]") == 0) return isdigit(c);
//     if (strcmp(pattern, "[:graph:]") == 0) return isgraph(c);
//     if (strcmp(pattern, "[:lower:]") == 0) return islower(c);
//     if (strcmp(pattern, "[:print:]") == 0) return isprint(c);
//     if (strcmp(pattern, "[:punct:]") == 0) return ispunct(c);
//     if (strcmp(pattern, "[:space:]") == 0) return isspace(c);
//     if (strcmp(pattern, "[:upper:]") == 0) return isupper(c);
//     if (strcmp(pattern, "[:xdigit:]") == 0) return isxdigit(c);
//     return 0;
// }
int matchPosixClass(const char *c, const char *pattern) {
    if (strcmp(pattern, "[:alnum:]") == 0) return isalnum(*c);
    if (strcmp(pattern, "[:alpha:]") == 0) return isalpha(*c);
    if (strcmp(pattern, "[:blank:]") == 0) return (*c == ' ' || *c == '\t');
    if (strcmp(pattern, "[:cntrl:]") == 0) return iscntrl(*c);
    if (strcmp(pattern, "[:digit:]") == 0) return isdigit(*c);
    if (strcmp(pattern, "[:graph:]") == 0) return isgraph(*c);
    if (strcmp(pattern, "[:lower:]") == 0) return islower(*c);
    if (strcmp(pattern, "[:print:]") == 0) return isprint(*c);
    if (strcmp(pattern, "[:punct:]") == 0) return ispunct(*c);
    if (strcmp(pattern, "[:space:]") == 0) return isspace(*c);
    if (strcmp(pattern, "[:upper:]") == 0) return isupper(*c);
    if (strcmp(pattern, "[:xdigit:]") == 0) return isxdigit(*c);
    return 0;
}


// Helper function to check pattern matching in `countWordPatternOccurrences`
int matchPattern(const char *str, const char *pattern) {
    return matchPosixClass(str, pattern);
}