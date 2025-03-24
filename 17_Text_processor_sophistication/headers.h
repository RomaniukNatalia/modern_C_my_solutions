#include <wchar.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <locale.h>

// Define the blob structure and typedef
typedef struct blob {
    wchar_t text[256]; // Adjust the size as needed
    struct blob *prev;
    struct blob *next;
} blob;

// Function prototypes for blob operations

// Function to get the maximum number of rows on the screen
int get_max_screen_rows();

// Function to insert a new blob of multibyte character text at the end of the list
void insert_blob_multibyte(blob **head, const wchar_t *text);

// Function to delete a blob with the given text (wide character version)
void delete_blob_multybite(blob **head, const wchar_t *text);

// Function to delete duplicate blobs from the list (wide character version)
void delete_duplicates_multibyte(blob **head);

// Function to print blobs with multibyte characters
void print_blobs_multybite(blob *head);

// Function to split a blob of text at a given point (wide character version)
void split_blob_multybite(blob **head, const wchar_t *text, int split_index);

// Function to join two consecutive blobs (wide character version)
void join_blobs_multybite(blob **head, blob *first_blob);

// Function to split text into blobs, one per line (wide character version)
void split_text_into_blobs_multybite(blob **head, const wchar_t *text);

// Function to print the blobs with a screen limit (wide character version)
void print_blobs_with_screen_limit(blob *head, int max_lines);