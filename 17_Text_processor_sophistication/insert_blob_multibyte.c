#include "headers.h"

// Function to insert a new blob of multibyte character text at the end of the list
void insert_blob_multibyte(blob **head, const wchar_t *text) {
    // Create a new blob
    blob *new_blob = (blob *)malloc(sizeof(blob));
    if (new_blob == NULL) {
        fwprintf(stderr, L"Memory allocation failed for new blob.\n");
        return;
    }

    // Allocate memory for the text
    new_blob->text = (wchar_t *)malloc((wcslen(text) + 1) * sizeof(wchar_t));
    if (new_blob->text == NULL) {
        fwprintf(stderr, L"Memory allocation failed for new text.\n");
        free(new_blob);
        return;
    }

    // Copy the text
    wcscpy(new_blob->text, text);

    new_blob->next = NULL;
    new_blob->prev = NULL;

    // If the list is empty, make the new blob the head
    if (*head == NULL) {
        *head = new_blob;
        return;
    }

    // Traverse to the end of the list
    blob *current = *head;
    while (current->next != NULL) {
        current = current->next;
    }

    // Insert the new blob at the end
    current->next = new_blob;
    new_blob->prev = current;
}