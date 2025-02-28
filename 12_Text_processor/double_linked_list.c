#include "double_linked_list.h"

// Function to get the maximum number of rows on the screen
int get_max_screen_rows() {
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    return w.ws_row;
}    

// Function to insert a new blob at the end of the list
void insert_blob(blob **head, const char *text) {
    // Create a new blob
    blob *new_blob = (blob *)malloc(sizeof(blob));
    strncpy(new_blob->text, text, sizeof(new_blob->text) - 1);
    new_blob->text[sizeof(new_blob->text) - 1] = '\0';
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

// Function to delete a blob with the given text
void delete_blob(blob **head, const char *text) {
    // If the list is empty, return
    if (*head == NULL) {
        return;
    }

    // Traverse the list to find the blob to delete
    blob *current = *head;
    while (current != NULL && strcmp(current->text, text) != 0) {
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

// Function to delete duplicate blobs from the list
void delete_duplicates(blob **head) {
    if (*head == NULL) {
        return;
    }

    blob *current = *head;
    while (current != NULL) {
        blob *runner = current->next;
        while (runner != NULL) {
            if (strcmp(current->text, runner->text) == 0) {
                // Duplicate found, remove it
                blob *duplicate = runner;
                runner = runner->next;

                if (duplicate->prev != NULL) {
                    duplicate->prev->next = duplicate->next;
                }
                if (duplicate->next != NULL) {
                    duplicate->next->prev = duplicate->prev;
                }

                free(duplicate);
            } else {
                runner = runner->next;
            }
        }
        current = current->next;
    }
}

// Function to print the blobs
void print_blobs(blob *head) {
    blob *current = head;
    while (current != NULL) {
        printf("Text: %s\n", current->text);
        current = current->next;
    }
}

// Function to split a blob of text at a given point
void split_blob(blob **head, const char *text, int split_index) {
    if (*head == NULL || split_index < 0) {
        return;
    }

    // Traverse the list to find the blob to split
    blob *current = *head;
    while (current != NULL && strcmp(current->text, text) != 0) {
        current = current->next;
    }

    // If the blob was not found, return
    if (current == NULL || split_index >= strlen(current->text)) {
        return;
    }

    // Create a new blob for the second part
    blob *new_blob = (blob *)malloc(sizeof(blob));
    strncpy(new_blob->text, current->text + split_index, sizeof(new_blob->text) - 1);
    new_blob->text[sizeof(new_blob->text) - 1] = '\0';
    new_blob->next = current->next;
    new_blob->prev = current;

    // Update the current blob's text and pointers
    current->text[split_index] = '\0';
    current->next = new_blob;
    if (new_blob->next != NULL) {
        new_blob->next->prev = new_blob;
    }
}

// Function to join two consecutive blobs
void join_blobs(blob **head, blob *first_blob) {
    if (first_blob == NULL || first_blob->next == NULL) {
        return;
    }

    blob *second_blob = first_blob->next;

    // Ensure the combined text fits in the buffer
    if (strlen(first_blob->text) + strlen(second_blob->text) < sizeof(first_blob->text)) {
        strcat(first_blob->text, second_blob->text);

        // Update the pointers
        first_blob->next = second_blob->next;
        if (second_blob->next != NULL) {
            second_blob->next->prev = first_blob;
        }

        // Free the memory of the second blob
        free(second_blob);
    }
}

// Function to split text into blobs, one per line
void split_text_into_blobs(blob **head, const char *text) {
    char buffer[256];
    int i = 0;

    while (*text) {
        if (*text == '\n' || *text == '\0') {
            buffer[i] = '\0';
            insert_blob(head, buffer);
            i = 0;
        } else {
            buffer[i++] = *text;
        }
        text++;
    }
    // Insert the last line if there's no newline at the end
    if (i > 0) {
        buffer[i] = '\0';
        insert_blob(head, buffer);
    }
}

// Function to print the blobs with a screen limit
void print_blobs_with_screen_limit(blob *head, int max_lines) {
    int line_count = 0;
    blob *current = head;

    while (current != NULL && line_count < max_lines) {
        printf("Text: %s\n", current->text);
        current = current->next;
        line_count++;
    }

    if (line_count == max_lines && current != NULL) {
        printf("... (Text truncated due to screen limit)\n");
    }
}
