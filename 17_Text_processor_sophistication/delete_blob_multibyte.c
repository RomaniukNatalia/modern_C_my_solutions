#include "headers.h"

// Function to delete all blobs with the given text (wide character version)
void delete_blob_multibyte(blob *head, const wchar_t *text) {
    blob *current = head;
    while (current != NULL) {
        if (wcscmp(current->text, text) == 0) {
            blob *temp = current;
            current = current->next;

            if (temp->prev != NULL) {
                temp->prev->next = temp->next;
            }
            if (temp->next != NULL) {
                temp->next->prev = temp->prev;
            }

            free(temp->text);
            free(temp);
        } else {
            current = current->next;
        }
    }
}
