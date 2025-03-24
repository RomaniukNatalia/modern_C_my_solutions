#include "headers.h"

// Function to print blobs with multibyte characters
void print_blobs_multybite(blob *head) {
    blob *current = head;
    while (current != NULL) {
        wprintf(L"Text: %ls\n", current->text);
        current = current->next;
    }
}

// Function to get the maximum number of rows on the screen
int get_max_screen_rows() {
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return w.ws_row;
}    

// Function to print the blobs with a screen limit (wide character version)
void print_blobs_with_screen_limit(blob *head, int max_lines) {
    int line_count = 0;
    blob *current = head;

    while (current != NULL && line_count < max_lines) {
        wprintf(L"Text: %ls\n", current->text); // Use wide character output function
        current = current->next;
        line_count++;
    }

    if (line_count == max_lines && current != NULL) {
        wprintf(L"... (Text truncated due to screen limit)\n"); // Wide character ellipsis
    }
}
