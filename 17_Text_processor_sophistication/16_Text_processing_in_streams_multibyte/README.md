**Challenge 16 (Text processing in streams).** *For text processing in streams, can you read
on stdin, dump modified text on ***stdout*** and report diagnostics on ***stderr***? Count the
occurrences of a list of words? Count the occurrences of a ***regexp***? Replace all occurrences of a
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
ENTER A STRING: Invoice Number: INV-9876/2025# | Customer: Jane_Smith@shop.shop.shop.co | Order Code: Product-Product-456!$ | Order Date: 2025-03-23 15:30:45 | Delivery Status: Delivered, delivered, DELIVERED! || Invoice Number: BXN-1234/2025# | Customer: alice.alice@wonderland.wonderland.co | Order Code: Magic-Magic-Magic-789!$ | Order Date: 2025-03-23 16:45:12 | Delivery Status: Pending, pending, PENDING!
MODIFIED STRING: "MODIFIED STRING: Invoice Number: INV-9876/2025# | Customer: Jane_Smith@shop.shop.shop.co | Order Code: Product-Product-456!$ | Order Date: 2025-03-23 15:30:45 | Delivery Status: Delivered, delivered, DELIVERED! || Invoice Number: BXN-1234/2025# | Customer: alice.alice@wonderland.wonderland.co | Order Code: Magic-Magic-Magic-789!$ | Order Date: 2025-03-23 16:45:12 | Delivery Status: Pending, pending, PENDING!"
|-----------------------------------------------------|
|II. Count the occurrences of each word in the string|
|-----------------------------------------------------|
Number of unique words: 36

Occurrences of each word in the string: 
The word [Invoice] occurs [2] times
The word [Number] occurs [2] times
The word [INV] occurs [1] times
The word [9876] occurs [1] times
The word [2025] occurs [4] times
The word [Customer] occurs [2] times
The word [Jane] occurs [1] times
The word [Smith] occurs [1] times
The word [shop] occurs [3] times
The word [co] occurs [2] times
The word [Order] occurs [4] times
The word [Code] occurs [2] times
The word [Product] occurs [2] times
The word [456] occurs [1] times
The word [Date] occurs [2] times
The word [03] occurs [2] times
The word [23] occurs [2] times
The word [15] occurs [1] times
The word [30] occurs [1] times
The word [45] occurs [2] times
The word [Delivery] occurs [2] times
The word [Status] occurs [2] times
The word [Delivered] occurs [1] times
The word [delivered] occurs [1] times
The word [DELIVERED] occurs [1] times
The word [BXN] occurs [1] times
The word [1234] occurs [1] times
The word [alice] occurs [2] times
The word [wonderland] occurs [2] times
The word [Magic] occurs [3] times
The word [789] occurs [1] times
The word [16] occurs [1] times
The word [12] occurs [1] times
The word [Pending] occurs [1] times
The word [pending] occurs [1] times
The word [PENDING] occurs [1] times

|---------------------------------------------------|
|III. Replace all occurrences of a word with another|
|---------------------------------------------------|
The word "Invoice" will be replaced by a new word "words[0]"
The word "Number" will be replaced by a new word "words[1]"
The word "INV" will be replaced by a new word "words[2]"
The word "PENDING" will be replaced by a new word "words[wordCount - 1]"
NEW STRING: "words[0] words[1]: words[2]-9876/2025# | Customer: Jane_Smith@shop.shop.shop.co | Order Code: Product-Product-456!$ | Order Date: 2025-03-23 15:30:45 | Delivery Status: Delivered, delivered, DELIVERED! || words[0] words[1]: BXN-1234/2025# | Customer: alice.alice@wonderland.wonderland.co | Order Code: Magic-Magic-Magic-789!$ | Order Date: 2025-03-23 16:45:12 | Delivery Status: Pending, pending, words[wordCount - 1]!"

|------------------------------------------------------------------------------------------------------|
|IV. Replace all counted occurrences of a characters (from POSIX character classes) with custom strings|
|------------------------------------------------------------------------------------------------------|
Patterns, their numbers of occurrences and the new words for replacement: 
The pattern [[:digit:]] occurs [50] times and will be replaced by a new word "Digit"
The pattern [[:lower:]] occurs [195] times and will be replaced by a new word "Lower"
The pattern [[:upper:]] occurs [49] times and will be replaced by a new word "Upper"
The pattern [[:punct:]] occurs [58] times and will be replaced by a new word "Punct"
NEW STRING: "UpperLowerLowerLowerLowerLowerLower UpperLowerLowerLowerLowerLowerPunct UpperUpperUpperPunctDigitDigitDigitDigitPunctDigitDigitDigitDigitPunct Punct UpperLowerLowerLowerLowerLowerLowerLowerPunct UpperLowerLowerLowerPunctUpperLowerLowerLowerLowerPunctLowerLowerLowerLowerPunctLowerLowerLowerLowerPunctLowerLowerLowerLowerPunctLowerLower Punct UpperLowerLowerLowerLower UpperLowerLowerLowerPunct UpperLowerLowerLowerLowerLowerLowerPunctUpperLowerLowerLowerLowerLowerLowerPunctDigitDigitDigitPunctPunct Punct UpperLowerLowerLowerLower UpperLowerLowerLowerPunct DigitDigitDigitDigitPunctDigitDigitPunctDigitDigit DigitDigitPunctDigitDigitPunctDigitDigit Punct UpperLowerLowerLowerLowerLowerLowerLower UpperLowerLowerLowerLowerLowerPunct UpperLowerLowerLowerLowerLowerLowerLowerLowerPunct LowerLowerLowerLowerLowerLowerLowerLowerLowerPunct UpperUpperUpperUpperUpperUpperUpperUpperUpperPunct PunctPunct UpperLowerLowerLowerLowerLowerLower UpperLowerLowerLowerLowerLowerPunct UpperUpperUpperPunctDigitDigitDigitDigitPunctDigitDigitDigitDigitPunct Punct UpperLowerLowerLowerLowerLowerLowerLowerPunct LowerLowerLowerLowerLowerPunctLowerLowerLowerLowerLowerPunctLowerLowerLowerLowerLowerLowerLowerLowerLowerLowerPunctLowerLowerLowerLowerLowerLowerLowerLowerLowerLowerPunctLowerLower Punct UpperLowerLowerLowerLower UpperLowerLowerLowerPunct UpperLowerLowerLowerLowerPunctUpperLowerLowerLowerLowerPunctUpperLowerLowerLowerLowerPunctDigitDigitDigitPunctPunct Punct UpperLowerLowerLowerLower UpperLowerLowerLowerPunct DigitDigitDigitDigitPunctDigitDigitPunctDigitDigit DigitDigitPunctDigitDigitPunctDigitDigit Punct UpperLowerLowerLowerLowerLowerLowerLower UpperLowerLowerLowerLowerLowerPunct UpperLowerLowerLowerLowerLowerLowerPunct LowerLowerLowerLowerLowerLowerLowerPunct UpperUpperUpperUpperUpperUpperUpperPunct"
```
### Example 
```

|--------------------------------------------------------------------------------|
|I. Read on stdin, dump modified text on stdout, and report diagnostics on stderr|
|--------------------------------------------------------------------------------|

ENTER A STRING: Завдання 16 (Обробка тексту в потоках). Для обробки тексту в потоках можна читати на stdin, виводити змінений текст на stdout і звітувати про діагностику на stderr. Підрахуйте повторення списку слів. Підрахувати повторення регулярного виразу. Замінити всі входження слова іншим?
MODIFIED STRING: "Modified: Завдання 16 (Обробка тексту в потоках). Для обробки тексту в потоках можна читати на stdin, виводити змінений текст на stdout і звітувати про діагностику на stderr. Підрахуйте повторення списку слів. Підрахувати повторення регулярного виразу. Замінити всі входження слова іншим?"

|-----------------------------------------------------|
|II. Count the occurrences of each word in the string|
|-----------------------------------------------------|

Number of unique words: 33

Occurrences of each word in the string:
The word [Завдання] occurs [1] times
The word [16] occurs [1] times
The word [Обробка] occurs [1] times
The word [тексту] occurs [2] times
The word [в] occurs [3] times
The word [потоках] occurs [2] times
The word [Для] occurs [1] times
The word [обробки] occurs [1] times
The word [можна] occurs [1] times
The word [читати] occurs [1] times
The word [на] occurs [4] times
The word [stdin] occurs [1] times
The word [виводити] occurs [1] times
The word [змінений] occurs [1] times
The word [текст] occurs [1] times
The word [stdout] occurs [1] times
The word [і] occurs [2] times
The word [звітувати] occurs [1] times
The word [про] occurs [1] times
The word [діагностику] occurs [1] times
The word [stderr] occurs [1] times
The word [Підрахуйте] occurs [1] times
The word [повторення] occurs [2] times
The word [списку] occurs [1] times
The word [слів] occurs [1] times
The word [Підрахувати] occurs [1] times
The word [регулярного] occurs [1] times
The word [виразу] occurs [1] times
The word [Замінити] occurs [1] times
The word [всі] occurs [1] times
The word [входження] occurs [1] times
The word [слова] occurs [1] times
The word [іншим] occurs [1] times

|---------------------------------------------------|
|III. Replace all occurrences of a word with another|
|---------------------------------------------------|
The word "Завдання" will be replaced by "newWord1"
The word "16" will be replaced by "newWord2"
The word "Обробка" will be replaced by "newWord3"
The word "іншим" will be replaced by "newWordLast"
NEW STRING: "newWord1 newWord2 (newWord3 тексту в потоках). Для обробки тексту в потоках можна читати на stdin, виводити змінений текст на stdout і звітувати про діагностику на stderr. Підрахуйте повторення списку слів. Підрахувати повторення регулярного виразу. Замінити всі входження слова newWordLast?"

|------------------------------------------------------------------------------------------------------|
| IV. Replace all occurrences of characters (from POSIX character classes) with custom strings |
|------------------------------------------------------------------------------------------------------|

Patterns, their occurrences, and replacements:
The character(s) (according to pattern [[:digit:]]) occurs [2] times and will be replaced by "Digit"
The character(s) (according to pattern [[:lower:]]) occurs [224] times and will be replaced by "Lower"
The character(s) (according to pattern [[:upper:]]) occurs [6] times and will be replaced by "Upper"
The character(s) (according to pattern [[:punct:]]) occurs [8] times and will be replaced by "Punct"
NEW STRING: "UpperLowerLowerLowerLowerLowerLowerLower DigitDigit PunctUpperLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLower Lower LowerLowerLowerLowerLowerLowerLowerPunctPunct UpperLowerLower LowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLower Lower LowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLower LowerLowerLowerLowerLowerLower LowerLower LowerLowerLowerLowerLowerPunct LowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLower LowerLower LowerLowerLowerLowerLowerLower Lower LowerLowerLowerLowerLowerLowerLowerLowerLower LowerLowerLower LowerLowerLowerLowerLowerLowerLowerLowerLowerLowerLower LowerLower LowerLowerLowerLowerLowerLowerPunct UpperLowerLowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLower LowerLowerLowerLowerPunct UpperLowerLowerLowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLowerPunct UpperLowerLowerLowerLowerLowerLowerLower LowerLowerLower LowerLowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLower LowerLowerLowerLowerLowerPunct"
```