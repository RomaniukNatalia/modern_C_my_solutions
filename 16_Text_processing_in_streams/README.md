**Challenge 16 (Text processing in streams).** For text processing in streams, can you read
on stdin, dump modified text on ***stdout*** and report diagnostics on ***stderr***? Count the
occurrences of a list of words? Count the occurrences of a regexp? Replace all occurrences of a
word with another?*

## Code overview
This program is a versatile text processing utility that provides functionalities such as pattern extraction, counting occurrences of words and patterns, and replacing them with user-defined values. It processes input text, reports diagnostics, and demonstrates its functionality via a comprehensive example. This code is an extension and addition to the functionality of the code for [Challenge 15](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/15_Text_processing_in_strings).

The program performs the following tasks:
- Prompts the user to input a string.
- Outputs the modified string.
- Counts occurrences of words or patterns.
- Performs replacements and displays the updated string.

### Key Features:
- **Text Modification**: Reads from standard input and outputs modified text while reporting diagnostics.
- **Word Occurrence Counting**: Identifies unique words and counts their occurrences in the input string.
- **Word Replacement**: Replaces specified words with user-defined replacements.
- **Pattern Replacement**: Matches characters from POSIX character classes and replaces them with custom strings.

### Fuctions in the Code:
1) **`int wordExists(char **array, int n, const char *item)`**: Helper function to check if an item exists in the array.
2) **`int isNotClosingBracket(char c)`**: Condition function for parsing patterns (e.g., '[:...:]').
3) **`int isAlphanumeric(char c)`**: Condition function for parsing words (alphanumeric characters).
4) **`const char *genericParse(const char *input, char **output, Condition condition)`**: Generic parser function.
5) **`char **extractGeneral(const char *input, int *count, Condition condition)`**: This function extracts substrings from a given input string based on a given condition.
6) **`int matchWord(const char *str, const char *word)`**: Helper function to check word matching in `countOccurrences`.
7) **`int matchPosixClass(const char *c, const char *pattern)`**: Function to check if a character matches a POSIX character class.
8) **`int matchPattern(const char *str, const char *pattern)`**: Helper function to check pattern matching in `countOccurrences`.
9) **`int *countOccurrences(const char *str, char **items, int itemCount, MatchFunction matchFunc)`**: Generic function to count occurrences of items (words or patterns).
10) **`char* replacePatterns(const char *str, char **patterns, char **replacements, int patternCount, int (*isExactMatch)(const char*, const char*))`**: Generic function to replace patterns (characters and words) in a string with their corresponding replacements.

### How It Works
This file demonstrates the functionalities with examples:
1. Reading input text and performing basic modification.
2. Counting the occurrences of words or patterns.
3. Replacing specific words or patterns with user-defined values.
4. Reporting diagnostics and handling interruptions.

## Compiling and Running the Code
You can compile this program with:
```sh
gcc -o main main.c matchPosixClassCharsAndWords.c countOccurrences.c extractSubstringsGeneric.c replacePosixClassCharsOrWords.c -lm
./main
```
### Example
**Input:**
```plaintext
ENTER A STRING: on stdin, dump modified text on stdout, and report diagnostics on stderr? Count the
```
**Output:**
```plaintext
|--------------------------------------------------------------------------------|
|I. Read on stdin, dump modified text on stdout, and report diagnostics on stderr|
|--------------------------------------------------------------------------------|
ENTER A STRING: on stdin, dump modified text on stdout, and report diagnostics on stderr? Count the
MODIFIED STRING: "MODIFIED STRING: on stdin, dump modified text on stdout, and report diagnostics on stderr? Count the"
|-----------------------------------------------------|
|II. Count the occurrences of each word in the string|
|-----------------------------------------------------|
Number of unique words: 12

Occurrences of each word in the string: 
The word [on] occurs [3] times
The word [stdin] occurs [1] times
The word [dump] occurs [1] times
The word [modified] occurs [1] times
The word [text] occurs [1] times
The word [stdout] occurs [1] times
The word [and] occurs [1] times
The word [report] occurs [1] times
The word [diagnostics] occurs [1] times
The word [stderr] occurs [1] times
The word [Count] occurs [1] times
The word [the] occurs [1] times

|---------------------------------------------------|
|III. Replace all occurrences of a word with another|
|---------------------------------------------------|
The word "on" will be replaced by a new word "words[0]"
The word "stdin" will be replaced by a new word "words[1]"
The word "dump" will be replaced by a new word "words[2]"
The word "the" will be replaced by a new word "words[wordCount - 1]"
NEW STRING: "words[0] words[1], words[2] modified text words[0] stdout, and report diagnostics words[0] stderr? Count words[wordCount - 1]"

|------------------------------------------------------------------------------------------------------|
|IV. Replace all counted occurrences of a characters (from POSIX character classes) with custom strings|
|------------------------------------------------------------------------------------------------------|
Patterns, their numbers of occurrences and the new words for replacement: 
The pattern [[:digit:]] occurs [0] times and will be replaced by a new word "Digit"
The pattern [[:lower:]] occurs [66] times and will be replaced by a new word "Lower"
The pattern [[:upper:]] occurs [1] times and will be replaced by a new word "Upper"
The pattern [[:punct:]] occurs [3] times and will be replaced by a new word "Punct"
NEW STRING: "LowerLower LowerLowerLowerLowerLowerPunct LowerLowerLowerLower LowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLower LowerLower LowerLowerLowerLowerLowerLowerPunct LowerLowerLower LowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLowerLowerLowerLowerLowerLower LowerLower LowerLowerLowerLowerLowerLowerPunct UpperLowerLowerLowerLower LowerLowerLower"
```
