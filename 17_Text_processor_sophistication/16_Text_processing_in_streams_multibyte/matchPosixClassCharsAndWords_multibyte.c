#include "headers_16.h"

// Helper function to check word matching in `countWordsListOccurrences`
int matchWord_multibyte(const wchar_t *str, const wchar_t *word) {
    int len = wcslen(word);
    return wcsncmp(str, word, len) == 0 &&
           (str[len] == L'\0' || iswpunct(str[len]) || iswspace(str[len]));
}

int matchPosixClass_multibyte(const wchar_t *c, const wchar_t *pattern) {
    if (c == NULL || pattern == NULL) return 0;

    if (wcscmp(pattern, L"[:alnum:]") == 0) return iswalnum(*c);
    if (wcscmp(pattern, L"[:alpha:]") == 0) return iswalpha(*c);
    if (wcscmp(pattern, L"[:blank:]") == 0) return (*c == L' ' || *c == L'\t');
    if (wcscmp(pattern, L"[:cntrl:]") == 0) return iswcntrl(*c);
    if (wcscmp(pattern, L"[:digit:]") == 0) return iswdigit(*c);
    if (wcscmp(pattern, L"[:graph:]") == 0) return iswgraph(*c);
    if (wcscmp(pattern, L"[:lower:]") == 0) return iswlower(*c);
    if (wcscmp(pattern, L"[:print:]") == 0) return iswprint(*c);
    if (wcscmp(pattern, L"[:punct:]") == 0) return iswpunct(*c);
    if (wcscmp(pattern, L"[:space:]") == 0) return iswspace(*c);
    if (wcscmp(pattern, L"[:upper:]") == 0) return iswupper(*c);
    if (wcscmp(pattern, L"[:xdigit:]") == 0) return iswxdigit(*c);

    wprintf(L"Unhandled pattern: %ls\n", pattern);
    return 0; // Default case
}

// Helper function to check pattern matching in `countWordPatternOccurrences`
int matchPattern_multibyte(const wchar_t *str, const wchar_t *pattern) {
    return matchPosixClass_multibyte(str, pattern);
}
