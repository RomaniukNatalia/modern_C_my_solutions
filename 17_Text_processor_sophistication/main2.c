#include "headers.h"

int main() {
    // Set the locale to support wide characters
    setlocale(LC_ALL, "");

    blob *head = NULL;

    // Create some blobs of text with wide characters in Ukrainian
    insert_blob_multibyte(&head, L"1Привіт, світе!"); // "Hello, World!" in Ukrainian
    insert_blob_multibyte(&head, L"2Це тест.");      // "This is a test." in Ukrainian
    insert_blob_multibyte(&head, L"3Привіт, світе!"); // Duplicate
    insert_blob_multibyte(&head, L"1Привіт"); // Duplicate
    insert_blob_multibyte(&head, L"5Ще один шматок тексту."); // "Another blob of text." in Ukrainian

    wprintf(L"Blobs after insertion:\n");
    print_blobs_multybite(head);

    // Split a blob of text
    split_blob_multybite(&head, L"1Привіт, світе!", 7);

    wprintf(L"\nBlobs after splitting '1Привіт, світе!' at index 7:\n");
    print_blobs_multybite(head);

    // Join two consecutive blobs
    join_blobs_multybite(&head->next, head->next->next);

    wprintf(L"\nBlobs after joining the third and fourth two blobs:\n");
    print_blobs_multybite(head);
    wprintf(L"\n");

    // Delete duplicates
    delete_duplicates_multibyte(&head);

    wprintf(L"Blobs after deleting duplicates:\n");
    print_blobs_multybite(head);

    // Create a single blob of multi-line text with wide characters in Ukrainian
    split_text_into_blobs_multybite(&head, L"6Привіт, світе!\n7Це тест.\n8Привіт, світе!\n9Ще один шматок тексту.\n10Привіт, світе!\n11Це тест.\n12Привіт, світе!\n13Ще один шматок тексту.");

    wprintf(L"\nBlobs after splitting text into individual lines:\n");
    print_blobs_multybite(head);

    // Print blobs with a screen limit
    int max_rows = get_max_screen_rows();
    wprintf(L"\nMax screen rows: %d\n", max_rows);
    wprintf(L"Blobs with a screen limit of %d lines:\n", max_rows);
    print_blobs_with_screen_limit(head, max_rows);

    return 0;
}

//to compile:
//gcc -o main main2.c split_blob_multybite.c delete_blob_multybite.c delete_dublicates_multybite.c insert_blob_multybite.c join_blobs_multybite.c split_text_into_blobs_multybite.c print_blobs_multybite.c 
//to run: ./main