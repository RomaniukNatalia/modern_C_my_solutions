**Challenge 15 (Text processing in strings).** We’ve covered quite a bit about text processing,
so let’s see if we can actually use it.
Can you search for a given word in a string?
Can you replace a word in a string and return a copy with the new contents?
Can you implement some regular expression-matching functions for strings? For example, find
a character class such as **[A-Q]** or **[^0-9]** and match with * (meaning “anything”) or ?
(meaning “any character”).
Or can you implement a regular expression-matching function for **POSIX character classes** such
as **[[:alpha:]]**, **[[:digit:]]**, and so on?
Can you stitch all these functionalities together to search for a regexp in a string?
Do query-replace with regexp against a specific word?
Extend a regexp with grouping?
Extend query-replace with grouping?*

## Code overview
This project demonstrates a versatile C program for text manipulation. The core functionality allows replacing characters in a string that match specific POSIX character class patterns (e.g., digits, lowercase letters, uppercase letters) with corresponding replacement words.

The program includes:
- Extraction of substrings from a regular expression pattern.
- Matching characters against POSIX character classes.
- Replacing matched patterns with defined replacement words.

### Features
- **Multi-pattern Support**: Replace multiple POSIX character class patterns in a single run.
- **Custom Replacement Words**: Assign unique words for each pattern.
- **Dynamic Memory Allocation**: Handles input of varying lengths.
- **Detailed Replacement Info**: Outputs the rules used for replacements.

### Fuctions in the Code:
1) **`char **extractSubstrings(const char *pattern, int *count)`**: Function to extract substrings from the regular expression pattern. Example: Pattern **[:digit:][:lower:][:upper:]** results in **[:digit:]**, **[:lower:]**, and **[:upper:]**.
2) **`int matchPosixClass(char c, const char *pattern)`**: Function to check if a character matches a POSIX character class. Handles standard classes like **[:digit:]**, **[:lower:]**, **[:upper:]**, and more. Includes functionality for negated classes, ranges, and other advanced cases.
3) **`char* replaceWord(const char *str, char **patterns, char **newWords, int patternCount)`**: Function to replace occurrences of patterns from POSIX character classes with corresponding **newWords** in **str** and return a new string.

### How It Works
1. The user provides an input string.
2. Predefined POSIX class patterns and replacement words are applied.
3. Characters matching the patterns are replaced by the corresponding words.
4. Outputs both the modified string and the replacement rules.

## Compiling and Running the Code
You can compile this program with:
```sh
gcc main.c extractSubstrings.c matchPosixClass.c replaceWord.c -o main
./main
```
### Example
**Input:**
```plaintext
Enter a string: 123abcDEF
```
**Output:**
```plaintext
Characters will be replaced by a New Word: D according to Pattern: [:digit:] 
Characters will be replaced by a New Word: L according to Pattern: [:lower:] 
Characters will be replaced by a New Word: U according to Pattern: [:upper:] 
New string: DDDLLLUUU
```
## References:
[en.wikibooks.org/wiki/Regular_Expressions/POSIX_Basic_Regular_Expressions](https://en.wikibooks.org/wiki/Regular_Expressions/POSIX_Basic_Regular_Expressions)

[www.gnu.org/software/gawk/manual/html_node/Bracket-Expressions.html](https://www.gnu.org/software/gawk/manual/html_node/Bracket-Expressions.html)

