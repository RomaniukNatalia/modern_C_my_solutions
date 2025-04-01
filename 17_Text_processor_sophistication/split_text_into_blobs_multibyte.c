#include "headers.h"

// Function to split text into blobs, one per line (wide character version)
void split_text_into_blobs_multibyte(blob **head, const wchar_t *text) {
    wchar_t buffer[BUF_SIZE];// Wide character buffer
    int i = 0;

    while (*text) {
        if (*text == L'\n' || *text == L'\0') {
            buffer[i] = L'\0'; // Terminate the wide string
            insert_blob_multibyte(head, buffer); // Insert the blob with wide text
            i = 0;
        } else {
            buffer[i++] = *text;
        }
        text++;
    }
    // Insert the last line if there's no newline at the end
    if (i > 0) {
        buffer[i] = L'\0'; // Terminate the wide string
        insert_blob_multibyte(head, buffer); // Insert the final blob
    }
}