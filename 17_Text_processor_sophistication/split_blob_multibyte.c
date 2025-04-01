#include "headers.h"

// Function to split a blob of text at a given point (wide character version)
void split_blob_multibyte(blob *head, const wchar_t *text, int split_index) {
    blob *current = head;
    while (current != NULL) {
        if (wcscmp(current->text, text) == 0) {
            // Check if the split index is within the length of the text
            if (split_index >= 0 && split_index < wcslen(current->text)) {
                // Allocate memory for the new text
                wchar_t *new_text1 = (wchar_t *)malloc((split_index + 1) * sizeof(wchar_t));
                wchar_t *new_text2 = (wchar_t *)malloc((wcslen(current->text) - split_index + 1) * sizeof(wchar_t));
                if (new_text1 == NULL || new_text2 == NULL) {
                    fwprintf(stderr, L"Memory allocation failed for new text.\n");
                    return;
                }

                // Copy the first part of the text
                wcsncpy(new_text1, current->text, split_index);
                new_text1[split_index] = L'\0';

                // Copy the second part of the text
                wcscpy(new_text2, current->text + split_index);

                // Free the old text
                free(current->text);

                // Update the text pointers
                current->text = new_text1;

                // Create a new blob for the second part of the text
                blob *new_blob = (blob *)malloc(sizeof(blob));
                if (new_blob == NULL) {
                    fwprintf(stderr, L"Memory allocation failed for new blob.\n");
                    return;
                }

                new_blob->text = new_text2;
                new_blob->next = current->next;
                new_blob->prev = current;

                if (current->next != NULL) {
                    current->next->prev = new_blob;
                }

                current->next = new_blob;
            } else {
                fwprintf(stderr, L"Split index out of range.\n");
            }
        }
        current = current->next;
    }
}