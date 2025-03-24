#include "headers.h"

// Function to delete a blob with the given text (wide character version)
void delete_blob_multybite(blob **head, const wchar_t *text) {
    // If the list is empty, return
    if (*head == NULL) {
        return;
    }

    // Traverse the list to find the blob to delete
    blob *current = *head;
    while (current != NULL && wcscmp(current->text, text) != 0) {
        current = current->next;
    }

    // If the blob was not found, return
    if (current == NULL) {
        return;
    }

    // If the blob to delete is the head
    if (current == *head) {
        *head = current->next;
    }

    // Update the pointers
    if (current->prev != NULL) {
        current->prev->next = current->next;
    }
    if (current->next != NULL) {
        current->next->prev = current->prev;
    }

    // Free the memory
    free(current);
}
