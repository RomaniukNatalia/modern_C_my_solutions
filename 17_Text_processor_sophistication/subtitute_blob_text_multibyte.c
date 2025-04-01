#include "headers.h"

// Function to substitute a blob of text with a new text (wide character version)
void substitute_blob_text_multibyte(blob *head, wchar_t *oldText, wchar_t *newText){
    blob *current = head;
    while (current != NULL) {
        if (wcscmp(current->text, oldText) == 0) {
            // Allocate memory for the new text
            wchar_t *new_text = (wchar_t *)malloc((wcslen(newText) + 1) * sizeof(wchar_t));
            if (new_text == NULL) {
                fwprintf(stderr, L"Memory allocation failed for new text.\n");
                return;
            }

            // Copy the new text
            wcscpy(new_text, newText);

            // Free the old text
            free(current->text);

            // Update the text pointer
            current->text = new_text;
        }
        current = current->next;
    }
}
