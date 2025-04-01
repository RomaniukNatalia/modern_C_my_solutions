#include "headers.h"

// Function to delete duplicate blobs from the list (wide character version)
void delete_duplicates_multibyte(blob *head) {
    if (head == NULL) {
        return;
    }

    blob *current = head;
    while (current != NULL) {
        blob *runner = current->next;
        while (runner != NULL) {
            if (wcscmp(current->text, runner->text) == 0) { // Compare wide strings
                // Duplicate found, remove it
                blob *duplicate = runner;
                runner = runner->next;

                if (duplicate->prev != NULL) {
                    duplicate->prev->next = duplicate->next;
                }
                if (duplicate->next != NULL) {
                    duplicate->next->prev = duplicate->prev;
                }

                free(duplicate->text);
                free(duplicate);
            } else {
                runner = runner->next;
            }
        }
        current = current->next;
    }
}