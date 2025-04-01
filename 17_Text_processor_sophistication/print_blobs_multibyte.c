#include "headers.h"

// Function to print blobs with multibyte characters
void print_blobs_multibyte(blob *head) {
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

// Function to print information from a binary file
void print_from_binary_file(FILE* in_file) {
    if (in_file != NULL) {
        wchar_t buffer[256]; // Adjust the size as needed
        size_t read_size;
        while ((read_size = fread(buffer, sizeof(wchar_t), 255, in_file)) > 0) {
            buffer[read_size] = L'\0'; // Null-terminate the buffer
            wprintf(L"%ls", buffer);   // Use wide character output function
        }
    } else {
        wprintf(L"Failed to open file for reading.\n");
    }
}


//Function to print blobs with multibyte characters into a binary file
void print_blobs_to_binary_file(const wchar_t* message, blob *head, FILE *out_file) {
    if (head == NULL || out_file == NULL) {
        wprintf(L"Invalid head pointer or output file.\n");
        return;
    }
    if(message != NULL) {
        fwrite(message, sizeof(wchar_t), wcslen(message), out_file);
    }
    blob *current = head;
    while (current != NULL) {
        size_t len = wcslen(current->text);
        fwrite(L"Text: ", sizeof(wchar_t), 6, out_file);
        fwrite(current->text, sizeof(wchar_t), wcslen(current->text), out_file);

        // Add a newline or separator after each blob for better readability
        wchar_t newline = L'\n';
        fwrite(&newline, sizeof(wchar_t), 1, out_file);

        current = current->next;
    }
}

// Function to print the blobs with a screen limit (wide character version) into a binary file
void print_blobs_with_screen_limit_to_binary_file(const wchar_t* message, blob *head, int max_lines, FILE *out_file) {
    if (head == NULL || out_file == NULL) {
        wprintf(L"Invalid head pointer or output file.\n");
        return;
    }
    if(message != NULL) {
        fwrite(message, sizeof(wchar_t), wcslen(message), out_file);
    }
    wchar_t max_lines_str[10]; // Adjust the size as needed
    swprintf(max_lines_str, sizeof(max_lines_str) / sizeof(wchar_t), L"%d", max_lines);
    fwrite(max_lines_str, sizeof(wchar_t), wcslen(max_lines_str), out_file);
    fwrite(L"\n", sizeof(wchar_t), 1, out_file);
    
    int line_count = 0;
    blob *current = head;

    while (current != NULL && line_count < max_lines) {
        fwrite(L"Text: ", sizeof(wchar_t), 6, out_file);
        fwrite(current->text, sizeof(wchar_t), wcslen(current->text), out_file);
        wchar_t newline = L'\n';
        fwrite(&newline, sizeof(wchar_t), 1, out_file);
        current = current->next;
        line_count++;
    }

    if (line_count == max_lines && current != NULL) {
        wchar_t ellipsis[] = L"... (Text truncated due to Terminal screen limit)\n";
        fwrite(ellipsis, sizeof(wchar_t), wcslen(ellipsis), out_file);
    }
}