#include "headers.h"

// Function to join two consecutive blobs (wide character version)
void join_blobs_multibyte(blob *head, int index_of_first_blob){
    blob *current = head;
    int i = 0;
    while (current != NULL) {
        if (i == index_of_first_blob) {
            if (current->next != NULL) {
                // Allocate memory for the combined text
                wchar_t *combined_text = (wchar_t *)malloc((wcslen(current->text) + wcslen(current->next->text) + 1) * sizeof(wchar_t));
                if (combined_text == NULL) {
                    fwprintf(stderr, L"Memory allocation failed for combined text.\n");
                    return;
                }

                // Copy the text from the first blob
                wcscpy(combined_text, current->text);

                // Concatenate the text from the second blob
                wcscat(combined_text, current->next->text);

                // Free the old texts
                free(current->text);
                free(current->next->text);

                // Update the text pointer
                current->text = combined_text;

                // Update the pointers
                blob *temp = current->next;
                current->next = current->next->next;
                if (current->next != NULL) {
                    current->next->prev = current;
                }

                free(temp);
                break;
            } else {
                fwprintf(stderr, L"Cannot join the last blob with the next blob.\n");
            }
        }
        i++;
        current = current->next;
    }
}