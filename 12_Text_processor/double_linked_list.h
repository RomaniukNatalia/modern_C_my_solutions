#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>

// Define the blob structure and typedef
typedef struct blob {
    char text[256]; // Adjust the size as needed
    struct blob *prev;
    struct blob *next;
} blob;

// Function prototypes for blob operations

// Function to get the maximum number of rows on the screen
int get_max_screen_rows();

//Inserts a new blob at the end of the list
void insert_blob(blob **head, const char *text);

//Deletes a blob with the given text
void delete_blob(blob **head, const char *text);

//Deletes duplicate blobs from the list
void delete_duplicates(blob **head) ;

// Function to print the blobs
void print_blobs(blob *head) ;

// Function to split a blob of text at a given point
void split_blob(blob **head, const char *text, int split_index) ;

// Function to join two consecutive blobs
void join_blobs(blob **head, blob *first_blob) ;

// Function to split text into blobs, one per line
void split_text_into_blobs(blob **head, const char *text) ;

// Function to print the blobs with a screen limit
void print_blobs_with_screen_limit(blob *head, int max_lines);

