**Challenge 17 (Text processor sophistication).** *Can you extend your text processor (challenge 12) to use multibyte characters? Can you also extend it to do regular expression processing, such as searching for a word, running a simple query-replace of one word against another, performing a query-replace with a regex against a specific word, and applying regexp grouping?*

# Multibyte Text Processing Library

This library provides a set of functions for handling and processing streams of multibyte characters in C. The text processor (from [Challenge 12](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/12_Text_processor) and [Challenge 16](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/16_Text_processing_in_streams)) has been extended to use multibyte characters  of type `wchar_t` storing a text in a doubly linked list. The focus is on managing blobs of text, which are linked structures containing multibyte strings. The library enables text manipulation operations such as insertion, deletion, substitution, splitting, joining, and more.

## Features

- **Multibyte Character Support**: Handle wide characters (`wchar_t`) effectively for text processing.
- **Text Manipulation**:
  - Insert, substitute, split, or join blobs of multibyte text.
  - Delete specific blobs or duplicates.
  - Split text into blobs by lines.
- **File Operations**:
  - Write into binary files and read from them the multibyte text.
- **Screen Output**:
  - Display text blobs with screen height limitations.
- **Signal Handling**:
  - Gracefully handle interruptions using signal handlers.

## Code Structure

- **Blob Management**: Doubly linked list structure for managing text blobs.
- **Text Operations**: Functions for manipulating multibyte strings within the blobs.
- **File I/O**: Functions to read and display multibyte text from binary files.

## Summary of the functions:
### Blob Management
These functions manage the doubly linked list structure used for handling text blobs.

1) **`void insert_blob_multibyte(blob **head, const wchar_t *text)`**: Inserts a new blob of multibyte character text at the end of the list.

2) **`void delete_blob_multibyte(blob *head, const wchar_t *text)`**: Deletes all blobs containing the specified text (wide character version).

3) **`void delete_duplicates_multibyte(blob *head)`**: Removes duplicate blobs from the list (wide character version).

4) **`void split_text_into_blobs_multibyte(blob **head, const wchar_t *text)`**: Splits a block of text into multiple blobs, one per line (wide character version).

5) **`void print_blobs_multibyte(blob *head)`**: Prints all blobs with their multibyte character content.

### Text Operations
These functions are used to manipulate multibyte strings within the text blobs.

1) **`void substitute_blob_text_multibyte(blob *head, wchar_t *oldText, wchar_t *newText)`**: Substitutes a blob of text with new text (wide character version).

2) **`void split_blob_multibyte(blob *head, const wchar_t *text, int split_index)`**: Splits a blob of text at a given index (wide character version).

3) **`void join_blobs_multibyte(blob *head, int index_of_first_blob)`**: Joins two consecutive blobs into one (wide character version).

4) **`int get_max_screen_rows()`**: Determines the maximum number of rows available on the screen.

5) **`void print_blobs_with_screen_limit(blob *head, int max_lines)`**: Prints blobs with multibyte characters up to a screen row limit.

### File I/O
These functions handle reading and writing multibyte text from and to binary files.

1) **`void print_from_binary_file(FILE* in_file)`**: Reads and prints multibyte character text from a binary file.

2) **`void print_blobs_to_binary_file(const wchar_t* message, blob *head, FILE *out_file)`**: Writes blobs with multibyte character content into a binary file along with a message.

3) **`void print_blobs_with_screen_limit_to_binary_file(const wchar_t* message, blob *head, int max_lines, FILE *out_file)`**: Writes blobs with a screen row limit into a binary file along with a message (wide character version).

## Extended Functions to Do Regular Expression Processing from Challenge 16

### Helper Functions

1) **`int wordExists_multibyte(wchar_t **array, int n, const wchar_t *item)`**: Checks if a specified multibyte character string exists within an array of wide-character strings.

2) **`int isNotClosingBracket_multibyte(wchar_t c)`**: Evaluates whether a given wide character is not a closing bracket (e.g., `[...]`).

3) **`int isAlphanumeric_multibyte(wchar_t c)`**: Determines if the provided wide character is alphanumeric.

4) **`int matchWord_multibyte(const wchar_t *str, const wchar_t *word)`**: Compares a multibyte string with a specific word for equality.

5) **`int matchPosixClass_multibyte(const wchar_t *c, const wchar_t *pattern)`**: Checks if a wide character matches a given POSIX character class pattern.

6) **`int matchPattern_multibyte(const wchar_t *str, const wchar_t *pattern)`**: Verifies if a multibyte string matches a provided pattern.

### Parsing and Extraction Functions

1) **`const wchar_t *genericParse_multibyte(const wchar_t *input, wchar_t **output, int (*condition)(wchar_t))`**: A generic parser function that extracts content from an input string based on a specified condition.

2) **`wchar_t **extractGeneral_multibyte(const wchar_t *input, int *count, int (*condition)(wchar_t))`**: Extracts substrings from a multibyte input string according to a defined condition, returning an array of wide-character strings.

### Counting and Replacement Functions

1) **`int *countOccurrences_multibyte(const wchar_t *str, wchar_t **items, int itemCount, int (*matchFunc)(const wchar_t *, const wchar_t *))`**: Counts the occurrences of specified items (words OR characters from POSIX classes' patterns) in a wide-character string using a custom matching function.

2) **`wchar_t* replacePatterns_multibyte(const wchar_t *str, wchar_t **patterns, wchar_t **replacements, int patternCount, int (*matchWord)(const wchar_t*, const wchar_t*))`**: Replaces patterns (words OR characters from POSIX classes' patterns) in a multibyte string with corresponding replacement strings, using a custom word-matching function.

## Compile and run the file

```bash
make
make run
```
OR
```
gcc -o main main.c split_blob_multibyte.c delete_blob_multibyte.c delete_dublicates_multibyte.c insert_blob_multibyte.c join_blobs_multibyte.c split_text_into_blobs_multibyte.c print_blobs_multibyte.c 16_Text_processing_in_streams_multibyte/countOccurrences_multibyte.c 16_Text_processing_in_streams_multibyte/extractSubstringsGeneric_multibyte.c 16_Text_processing_in_streams_multibyte/matchPosixClassCharsAndWords_multibyte.c 16_Text_processing_in_streams_multibyte/replacePosixClassCharsOrWords_multibyte.c subtitute_blob_text_multibyte.c -lm
./main
```
## References
See my solutions:
[P487_Exercise15_Doubly_Linked_Linear_List](https://github.com/RomaniukNatalia/a-book-on-C-my-solutions/tree/main/Ch_10_Structures_and_List_Processing/P487_Exercise15_Doubly_Linked_Linear_List)
[Challenge 12](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/12_Text_processor)
[Challenge 16](https://github.com/RomaniukNatalia/modern_C_my_solutions/tree/main/16_Text_processing_in_streams)

## Example
```plaintext
make
gcc -c main.c -o main.o
gcc -c split_blob_multibyte.c -o split_blob_multibyte.o
gcc -c delete_blob_multibyte.c -o delete_blob_multibyte.o
gcc -c delete_dublicates_multibyte.c -o delete_dublicates_multibyte.o
gcc -c insert_blob_multibyte.c -o insert_blob_multibyte.o
gcc -c join_blobs_multibyte.c -o join_blobs_multibyte.o
gcc -c split_text_into_blobs_multibyte.c -o split_text_into_blobs_multibyte.o
gcc -c print_blobs_multibyte.c -o print_blobs_multibyte.o
gcc -c subtitute_blob_text_multibyte.c -o subtitute_blob_text_multibyte.o
gcc -o main main.o split_blob_multibyte.o delete_blob_multibyte.o delete_dublicates_multibyte.o insert_blob_multibyte.o join_blobs_multibyte.o split_text_into_blobs_multibyte.o print_blobs_multibyte.o 16_Text_processing_in_streams_multibyte/countOccurrences_multibyte.o 16_Text_processing_in_streams_multibyte/extractSubstringsGeneric_multibyte.o 16_Text_processing_in_streams_multibyte/matchPosixClassCharsAndWords_multibyte.o 16_Text_processing_in_streams_multibyte/replacePosixClassCharsOrWords_multibyte.o subtitute_blob_text_multibyte.o -lm
```

```plaintext
 make run
./main

|----------------------------------------------------------------------|

|I. Extending text processor (challenge 12) to use multibyte characters|

|----------------------------------------------------------------------|

Initial blobs:
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Привіт
Text: Ще один шматок тексту.

After splitting 'Привіт, світе!' at index 7:
Text: Привіт
Text: , світе!
Text: Це тест.
Text: Привіт
Text: , світе!
Text: Це тест.
Text: Привіт
Text: , світе!
Text: Привіт
Text: Ще один шматок тексту.

After joining two consecutive blobs at indexes 0 and 1, then 2 and 3:
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Це тест.
Text: Привіт
Text: , світе!
Text: Привіт
Text: Ще один шматок тексту.

After deleting 'Привіт':
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Це тест.
Text: , світе!
Text: Ще один шматок тексту.

After deleting duplicates:
Text: Привіт, світе!
Text: Це тест.
Text: , світе!
Text: Ще один шматок тексту.

After splitting text "Привіт, світе!
Це тест.
Привіт, світе!
Ще один шматок тексту.
Текст, який буде розділений на окремі рядки.
Це останній рядок.
" into individual lines:
Text: Привіт, світе!
Text: Це тест.
Text: , світе!
Text: Ще один шматок тексту.
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Ще один шматок тексту.
Text: Текст, який буде розділений на окремі рядки.
Text: Це останній рядок.

After substitution of 'Ще один шматок тексту.' with 'Another fragment of text.':
Text: Привіт, світе!
Text: Це тест.
Text: , світе!
Text: Another fragment of text.
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Another fragment of text.
Text: Текст, який буде розділений на окремі рядки.
Text: Це останній рядок.

Blobs with a Terminal screen limit of lines - 22:
Text: Привіт, світе!
Text: Це тест.
Text: , світе!
Text: Another fragment of text.
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Another fragment of text.
Text: Текст, який буде розділений на окремі рядки.
Text: Це останній рядок.

|----------------------------------------------------------------------|

|II. Build the linked list and add the blobs in stdin stream|

|----------------------------------------------------------------------|

ENTER A STRING BLOB (or type 'exit' to quit): Привіт, це не останній рядок.

ENTER A STRING BLOB (or type 'exit' to quit): Все працює гарно.

ENTER A STRING BLOB (or type 'exit' to quit): exit
Exiting the loop.

Blobs after insertion from stdin:
Text: Привіт, світе!
Text: Це тест.
Text: , світе!
Text: Another fragment of text.
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Another fragment of text.
Text: Текст, який буде розділений на окремі рядки.
Text: Це останній рядок.
Text: Привіт, це не останній рядок.
Text: Все працює гарно.

|----------------------------------------------------------------------|

|III. Search the list of words in the linked list|

|----------------------------------------------------------------------|

Occurrences of each word in the string blobs:

BLOB 1
The word [Привіт] occurs [1] times
The word [світе] occurs [1] times

BLOB 2
The word [Це] occurs [1] times
The word [тест] occurs [1] times

BLOB 3
The word [світе] occurs [1] times

BLOB 4
The word [Another] occurs [1] times
The word [fragment] occurs [1] times
The word [of] occurs [1] times
The word [text] occurs [1] times

BLOB 5
The word [Привіт] occurs [1] times
The word [світе] occurs [1] times

BLOB 6
The word [Це] occurs [1] times
The word [тест] occurs [1] times

BLOB 7
The word [Привіт] occurs [1] times
The word [світе] occurs [1] times

BLOB 8
The word [Another] occurs [1] times
The word [fragment] occurs [1] times
The word [of] occurs [1] times
The word [text] occurs [1] times

BLOB 9
The word [Текст] occurs [1] times
The word [який] occurs [1] times
The word [буде] occurs [1] times
The word [розділений] occurs [1] times
The word [на] occurs [1] times
The word [окремі] occurs [1] times
The word [рядки] occurs [1] times

BLOB 10
The word [Це] occurs [1] times
The word [останній] occurs [1] times
The word [рядок] occurs [1] times

BLOB 11
The word [Привіт] occurs [1] times
The word [це] occurs [1] times
The word [не] occurs [1] times
The word [останній] occurs [1] times
The word [рядок] occurs [1] times

BLOB 12
The word [Все] occurs [1] times
The word [працює] occurs [1] times
The word [гарно] occurs [1] times

|----------------------------------------------------------------------|

|IV. Replace all occurrences of a word with another|

|----------------------------------------------------------------------|


ENTER A WORD TO REPLACE (or type 'exit' to quit): Привіт

ENTER A WORD TO REPLACE WITH: Вітаю


ENTER A WORD TO REPLACE (or type 'exit' to quit): світе

ENTER A WORD TO REPLACE WITH: люди


ENTER A WORD TO REPLACE (or type 'exit' to quit): exit
Exiting the loop.

Words to replace and words to replace with:
Replace [Привіт] with [Вітаю]
Replace [світе] with [люди]

After substitution of words:
Text: Вітаю, люди!
Text: Це тест.
Text: , люди!
Text: Another fragment of text.
Text: Вітаю, люди!
Text: Це тест.
Text: Вітаю, люди!
Text: Another fragment of text.
Text: Текст, який буде розділений на окремі рядки.
Text: Це останній рядок.
Text: Вітаю, це не останній рядок.
Text: Все працює гарно.

|----------------------------------------------------------------------|

|V. Replace all occurrences of characters (from POSIX character classes) with custom strings|

|----------------------------------------------------------------------|
Extracted patterns:
Pattern 1: [:digit:]
Pattern 2: [:lower:]
Pattern 3: [:upper:]
Pattern 4: [:punct:]

Occurrences of each pattern in the string blobs:

BLOB 1
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [8] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [2] times

BLOB 2
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [5] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [1] times

BLOB 3
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [4] times
The pattern [[:upper:]] occurs [0] times
The pattern [[:punct:]] occurs [2] times

BLOB 4
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [20] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [1] times

BLOB 5
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [8] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [2] times

BLOB 6
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [5] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [1] times

BLOB 7
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [8] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [2] times

BLOB 8
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [20] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [1] times

BLOB 9
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [35] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [2] times

BLOB 10
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [14] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [1] times

BLOB 11
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [21] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [2] times

BLOB 12
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [13] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [1] times

Patterns and corresponding replacement words:
Replace characters from POSIX class [[:digit:]] with the word [Digit]
Replace characters from POSIX class [[:lower:]] with the word [Lower]
Replace characters from POSIX class [[:upper:]] with the word [Upper]
Replace characters from POSIX class [[:punct:]] with the word [Punct]

Linked list after substitution of patterns:
Text: UpperLowerLowerLowerLowerPunct LowerLowerLowerLowerPunct
Text: UpperLower LowerLowerLowerLowerPunct
Text: Punct LowerLowerLowerLowerPunct
Text: UpperLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLowerLowerLower LowerLower LowerLowerLowerLowerPunct
Text: UpperLowerLowerLowerLowerPunct LowerLowerLowerLowerPunct
Text: UpperLower LowerLowerLowerLowerPunct
Text: UpperLowerLowerLowerLowerPunct LowerLowerLowerLowerPunct
Text: UpperLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLowerLowerLower LowerLower LowerLowerLowerLowerPunct
Text: UpperLowerLowerLowerLowerPunct LowerLowerLowerLower LowerLowerLowerLower LowerLowerLowerLowerLowerLowerLowerLowerLowerLower LowerLower LowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerPunct
Text: UpperLower LowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerPunct
Text: UpperLowerLowerLowerLowerPunct LowerLower LowerLower LowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerPunct
Text: UpperLowerLower LowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerPunct
Data written to 'output.bin' successfully. Запис даних у файл 'output.bin' здійснено успішно!

|---------------------------------------------------------------------------------------------------|
| READ AND PRINT WRITTEN DATA FROM BINARY FILE 'output.bin'|

|---------------------------------------------------------------------------------------------------|

|----------------------------------------------------------------------|

|I. Extending text processor (challenge 12) to use multibyte characters|

|----------------------------------------------------------------------|

Initial blobs:
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Привіт
Text: Ще один шматок тексту.

After splitting 'Привіт, світе!' at index 7:
Text: Привіт
Text: , світе!
Text: Це тест.
Text: Привіт
Text: , світе!
Text: Це тест.
Text: Привіт
Text: , світе!
Text: Привіт
Text: Ще один шматок тексту.

After joining two consecutive blobs at indexes 0 and 1, then 2 and 3:
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Це тест.
Text: Привіт
Text: , світе!
Text: Привіт
Text: Ще один шматок тексту.

After deleting 'Привіт':
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Це тест.
Text: , світе!
Text: Ще один шматок тексту.

After deleting duplicates:
Text: Привіт, світе!
Text: Це тест.
Text: , світе!
Text: Ще один шматок тексту.

After splitting text 'Привіт, світе!
Це тест.
Привіт, світе!
Ще один шматок тексту.
Текст, який буде розділений на окремі рядки.
Це останній рядок.
' into individual lines:
Text: Привіт, світе!
Text: Це тест.
Text: , світе!
Text: Ще один шматок тексту.
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Ще один шматок тексту.
Text: Текст, який буде розділений на окремі рядки.
Text: Це останній рядок.

After substitution of 'Ще один шматок тексту.' with 'Another fragment of text.':
Text: Привіт, світе!
Text: Це тест.
Text: , світе!
Text: Another fragment of text.
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Another fragment of text.
Text: Текст, який буде розділений на окремі рядки.
Text: Це останній рядок.

Blobs with a Terminal screen limit of lines - 22
Text: Привіт, світе!
Text: Це тест.
Text: , світе!
Text: Another fragment of text.
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Another fragment of text.
Text: Текст, який буде розділений на окремі рядки.
Text: Це останній рядок.

|----------------------------------------------------------------------|

|II. Build the linked list and add the blobs in stdin stream|

|----------------------------------------------------------------------|

Blobs after insertion from stdin:
Text: Привіт, світе!
Text: Це тест.
Text: , світе!
Text: Another fragment of text.
Text: Привіт, світе!
Text: Це тест.
Text: Привіт, світе!
Text: Another fragment of text.
Text: Текст, який буде розділений на окремі рядки.
Text: Це останній рядок.
Text: Привіт, це не останній рядок.
Text: Все працює гарно.

|----------------------------------------------------------------------|

|III. Search the list of words in the linked list|

|----------------------------------------------------------------------|

Occurrences of each word in the string blobs:

BLOB 1
The word [Привіт] occurs [1] times
The word [світе] occurs [1] times

BLOB 2
The word [Це] occurs [1] times
The word [тест] occurs [1] times

BLOB 3
The word [світе] occurs [1] times

BLOB 4
The word [Another] occurs [1] times
The word [fragment] occurs [1] times
The word [of] occurs [1] times
The word [text] occurs [1] times

BLOB 5
The word [Привіт] occurs [1] times
The word [світе] occurs [1] times

BLOB 6
The word [Це] occurs [1] times
The word [тест] occurs [1] times

BLOB 7
The word [Привіт] occurs [1] times
The word [світе] occurs [1] times

BLOB 8
The word [Another] occurs [1] times
The word [fragment] occurs [1] times
The word [of] occurs [1] times
The word [text] occurs [1] times

BLOB 9
The word [Текст] occurs [1] times
The word [який] occurs [1] times
The word [буде] occurs [1] times
The word [розділений] occurs [1] times
The word [на] occurs [1] times
The word [окремі] occurs [1] times
The word [рядки] occurs [1] times

BLOB 10
The word [Це] occurs [1] times
The word [останній] occurs [1] times
The word [рядок] occurs [1] times

BLOB 11
The word [Привіт] occurs [1] times
The word [це] occurs [1] times
The word [не] occurs [1] times
The word [останній] occurs [1] times
The word [рядок] occurs [1] times

BLOB 12
The word [Все] occurs [1] times
The word [працює] occurs [1] times
The word [гарно] occurs [1] times

|----------------------------------------------------------------------|

|IV. Replace all occurrences of a word with another|

|----------------------------------------------------------------------|
Replace [Привіт] with [Вітаю]
Replace [світе] with [люди]

After substitution of words:
Text: Вітаю, люди!
Text: Це тест.
Text: , люди!
Text: Another fragment of text.
Text: Вітаю, люди!
Text: Це тест.
Text: Вітаю, люди!
Text: Another fragment of text.
Text: Текст, який буде розділений на окремі рядки.
Text: Це останній рядок.
Text: Вітаю, це не останній рядок.
Text: Все працює гарно.

|----------------------------------------------------------------------|

|V. Replace all occurrences of characters (from POSIX character classes) with custom strings|

|----------------------------------------------------------------------|
Extracted patterns:
Pattern 1: [:digit:]
Pattern 2: [:lower:]
Pattern 3: [:upper:]
Pattern 4: [:punct:]

Occurrences of each pattern in the string blobs:

BLOB 1
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [8] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [2] times

BLOB 2
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [5] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [1] times

BLOB 3
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [4] times
The pattern [[:upper:]] occurs [0] times
The pattern [[:punct:]] occurs [2] times

BLOB 4
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [20] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [1] times

BLOB 5
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [8] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [2] times

BLOB 6
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [5] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [1] times

BLOB 7
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [8] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [2] times

BLOB 8
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [20] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [1] times

BLOB 9
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [35] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [2] times

BLOB 10
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [14] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [1] times

BLOB 11
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [21] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [2] times

BLOB 12
The pattern [[:digit:]] occurs [0] times
The pattern [[:lower:]] occurs [13] times
The pattern [[:upper:]] occurs [1] times
The pattern [[:punct:]] occurs [1] times

Patterns and corresponding replacement words:
Replace characters from POSIX class [[:digit:]] with the word [Digit]
Replace characters from POSIX class [[:lower:]] with the word [Lower]
Replace characters from POSIX class [[:upper:]] with the word [Upper]
Replace characters from POSIX class [[:punct:]] with the word [Punct]

Linked list after substitution of patterns:
Text: UpperLowerLowerLowerLowerPunct LowerLowerLowerLowerPunct
Text: UpperLower LowerLowerLowerLowerPunct
Text: Punct LowerLowerLowerLowerPunct
Text: UpperLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLowerLowerLower LowerLower LowerLowerLowerLowerPunct
Text: UpperLowerLowerLowerLowerPunct LowerLowerLowerLowerPunct
Text: UpperLower LowerLowerLowerLowerPunct
Text: UpperLowerLowerLowerLowerPunct LowerLowerLowerLowerPunct
Text: UpperLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerLowerLowerLower LowerLower LowerLowerLowerLowerPunct
Text: UpperLowerLowerLowerLowerPunct LowerLowerLowerLower LowerLowerLowerLower LowerLowerLowerLowerLowerLowerLowerLowerLowerLower LowerLower LowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerPunct
Text: UpperLower LowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerPunct
Text: UpperLowerLowerLowerLowerPunct LowerLower LowerLower LowerLowerLowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerPunct
Text: UpperLowerLower LowerLowerLowerLowerLowerLower LowerLowerLowerLowerLowerPunct
```