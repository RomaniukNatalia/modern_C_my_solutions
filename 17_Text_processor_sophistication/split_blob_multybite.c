#include "headers.h"

#include <wchar.h>

// Function to split a blob of text at a given point (wide character version)
void split_blob_multybite(blob **head, const wchar_t *text, int split_index) {
    if (*head == NULL || split_index < 0) {
        return;
    }

    // Traverse the list to find the blob to split
    blob *current = *head;
    while (current != NULL && wcscmp(current->text, text) != 0) {
        current = current->next;
    }

    // If the blob was not found, return
    if (current == NULL || split_index >= wcslen(current->text)) {
        return;
    }

    // Create a new blob for the second part
    blob *new_blob = (blob *)malloc(sizeof(blob));
    wcsncpy(new_blob->text, current->text + split_index, sizeof(new_blob->text) / sizeof(wchar_t) - 1);
    new_blob->text[sizeof(new_blob->text) / sizeof(wchar_t) - 1] = L'\0';
    new_blob->next = current->next;
    new_blob->prev = current;

    // Update the current blob's text and pointers
    current->text[split_index] = L'\0';
    current->next = new_blob;
    if (new_blob->next != NULL) {
        new_blob->next->prev = new_blob;
    }
}
