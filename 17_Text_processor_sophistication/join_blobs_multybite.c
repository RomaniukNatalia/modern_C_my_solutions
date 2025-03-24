#include "headers.h"

// Function to join two consecutive blobs (wide character version)
void join_blobs_multybite(blob **head, blob *first_blob) {
    if (first_blob == NULL || first_blob->next == NULL) {
        return;
    }

    blob *second_blob = first_blob->next;

    // Ensure the combined text fits in the buffer
    if (wcslen(first_blob->text) + wcslen(second_blob->text) < sizeof(first_blob->text) / sizeof(wchar_t)) {
        wcscat(first_blob->text, second_blob->text);

        // Update the pointers
        first_blob->next = second_blob->next;
        if (second_blob->next != NULL) {
            second_blob->next->prev = first_blob;
        }

        // Free the memory of the second blob
        free(second_blob);
    }
}
