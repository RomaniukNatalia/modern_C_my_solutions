#ifndef HEADERS_H
#define HEADERS_H

#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <locale.h>
#include <string.h>
#include <sys/ioctl.h> // For struct winsize and ioctl
#include <unistd.h> 
#include <signal.h>
#include <errno.h>
#include "16_Text_processing_in_streams_multibyte/headers_16.h"

#define BUF_SIZE 1000 // Maximum buffer size

// Signal handler for interruptions
void handle_signal(int sig);

// Define the structure of the blob with wide characters (multibyte)
typedef struct blob {
    wchar_t *text;
    struct blob *next;
    struct blob *prev; // If it's a doubly linked list
} blob;

// Function to insert a new blob of multibyte character text at the end of the list
void insert_blob_multibyte(blob **head, const wchar_t *text); 

// Function to substitute a blob of text with a new text (wide character version)
void substitute_blob_text_multibyte(blob *head, wchar_t *oldText, wchar_t *newText);

// Function to split a blob of text at a given point (wide character version)
void split_blob_multibyte(blob *head, const wchar_t *text, int split_index);

// Function to join two consecutive blobs (wide character version)
void join_blobs_multibyte(blob *head, int index_of_first_blob);

// Function to delete all blobs with the given text (wide character version)
void delete_blob_multibyte(blob *head, const wchar_t *text); 

// Function to delete duplicate blobs from the list (wide character version)
void delete_duplicates_multibyte(blob *head);

// Function to split text into blobs, one per line (wide character version)
void split_text_into_blobs_multibyte(blob **head, const wchar_t *text);

// Function to print blobs with multibyte characters
void print_blobs_multibyte(blob *head);

// Function to get the maximum number of rows on the screen
int get_max_screen_rows();

// Function to print the blobs with a screen limit (wide character version)
void print_blobs_with_screen_limit(blob *head, int max_lines);

// Function to print information from a binary file
void print_from_binary_file(FILE* in_file);

//Function to print blobs with multibyte characters into a binary file
void print_blobs_to_binary_file(const wchar_t* message, blob *head, FILE *out_file);

// Function to print the blobs with a screen limit (wide character version) into a binary file
void print_blobs_with_screen_limit_to_binary_file(const wchar_t* message, blob *head, int max_lines, FILE *out_file);

#endif