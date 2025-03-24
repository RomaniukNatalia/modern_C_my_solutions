#include "headers.h"

// Function to insert a new blob of multibyte character text at the end of the list
void insert_blob_multibyte(blob **head, const wchar_t *text) {
    // Create a new blob
    blob *new_blob = (blob *)malloc(sizeof(blob));
    wcsncpy(new_blob->text, text, sizeof(new_blob->text) / sizeof(wchar_t) - 1);// Copy the text
    new_blob->text[sizeof(new_blob->text) / sizeof(wchar_t) - 1] = L'\0';// Null-terminate the string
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
