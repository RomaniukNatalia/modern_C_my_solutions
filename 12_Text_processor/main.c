#include "double_linked_list.h"

int main() {
    blob *head = NULL;

    // Create some blobs of text
    insert_blob(&head, "Hello, world!");
    insert_blob(&head, "This is a test.");
    insert_blob(&head, "Hello, world!"); // Duplicate
    insert_blob(&head, "Another blob of text.");

    printf("Blobs after insertion:\n");
    print_blobs(head);

    // Split a blob of text
    split_blob(&head, "Hello, world!", 5);

    printf("\nBlobs after splitting 'Hello, world!' at index 5:\n");
    print_blobs(head);

    // Join two consecutive blobs
    join_blobs(&head, head);

    printf("\nBlobs after joining the first two blobs:\n");
    print_blobs(head);
    printf("\n");

    // Delete duplicates
    delete_duplicates(&head);

    printf("Blobs after deleting duplicates:\n");
    print_blobs(head);

    // Create a single blob of multi-line text
    split_text_into_blobs(&head, "Hello, world!\nThis is a test.\nHello, world!\nAnother blob of text.");

    printf("\nBlobs after splitting text into individual lines:\n");
    print_blobs(head);

    // Join two consecutive blobs
    split_text_into_blobs(&head, "Hello, world!\nThis is a test.\nHello, world!\nAnother blob of text.");
    split_text_into_blobs(&head, "Hello, world!\nThis is a test.\nHello, world!\nAnother blob of text.");
    split_text_into_blobs(&head, "Hello, world!\nThis is a test.\nHello, world!\nAnother blob of text.");
    split_text_into_blobs(&head, "Hello, world!\nThis is a test.\nHello, world!\nAnother blob of text.");
    split_text_into_blobs(&head, "Hello, world!\nThis is a test.\nHello, world!\nAnother blob of text.");
    // Print blobs with a screen limit
    int max_rows = get_max_screen_rows();
    printf("\nMax screen rows: %d\n", max_rows);
    printf("Blobs with a screen limit of %d lines:\n", max_rows);
    print_blobs_with_screen_limit(head, max_rows);

    return 0;
}
//To compile: gcc -o main main.c double_linked_list.c
//To run: ./main
