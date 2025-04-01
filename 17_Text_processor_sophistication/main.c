#include "headers.h"

// Signal handler for interruptions
void handle_signal(int sig) {
    fprintf(stderr, "Signal %d received. Terminating gracefully.\n", sig);
    exit(EXIT_SUCCESS);
}

int main() {
    // Set the locale to support wide characters
    setlocale(LC_ALL, "");

    int ret = EXIT_FAILURE;        // Default exit status
    
    // Initialize the head of the linked list
    blob *head = NULL;

    // Open the binary file for writing in UTF-8 format
    FILE* out_file = fopen("output.bin", "wb");
    if (out_file != NULL) {

    const wchar_t* message = L"\n|----------------------------------------------------------------------|\n";
    const wchar_t* message2 = L"\n|I. Extending text processor (challenge 12) to use multibyte characters|\n";
    fwrite(message, sizeof(wchar_t), wcslen(message), out_file);
    fwrite(message2, sizeof(wchar_t), wcslen(message2), out_file);
    fwrite(message, sizeof(wchar_t), wcslen(message), out_file);
    wprintf(message);
    wprintf(message2);
    wprintf(message);
    
    // Create some blobs of text with wide characters in Ukrainian
    insert_blob_multibyte(&head, L"Привіт, світе!");         // "Hello, World!" in Ukrainian
    insert_blob_multibyte(&head, L"Це тест.");               // "This is a test." in Ukrainian
    insert_blob_multibyte(&head, L"Привіт, світе!");         // "Hello, World!" in Ukrainian
    insert_blob_multibyte(&head, L"Це тест.");               // "This is a test." in Ukrainian
    insert_blob_multibyte(&head, L"Привіт, світе!");         // Duplicate
    insert_blob_multibyte(&head, L"Привіт");                 // Duplicate
    insert_blob_multibyte(&head, L"Ще один шматок тексту."); // "Another blob of text." in Ukrainian

    // Print the blobs
    wprintf(L"\nInitial blobs:\n");
    print_blobs_multibyte(head);
    print_blobs_to_binary_file(L"\nInitial blobs:\n", head, out_file);

    //==== Manipulations with blobs ====
    // Split the blob at a given index
    split_blob_multibyte(head, L"Привіт, світе!", 6);
    // Print the blobs after splitting
    wprintf(L"\nAfter splitting 'Привіт, світе!' at index 7:\n");
    print_blobs_multibyte(head);
    print_blobs_to_binary_file(L"\nAfter splitting 'Привіт, світе!' at index 7:\n", head, out_file);

    // Join two consecutive blobs
    join_blobs_multibyte(head, 0);
    join_blobs_multibyte(head, 2);
    // Print the blobs after joining
    wprintf(L"\nAfter joining two consecutive blobs at indexes 0 and 1, then 2 and 3:\n");
    print_blobs_multibyte(head);
    print_blobs_to_binary_file(L"\nAfter joining two consecutive blobs at indexes 0 and 1, then 2 and 3:\n", head, out_file);

    // Delete blob with the given text
    delete_blob_multibyte(head, L"Привіт");
    // Print the blobs after deletion
    wprintf(L"\nAfter deleting 'Привіт':\n");
    print_blobs_multibyte(head);
    print_blobs_to_binary_file(L"\nAfter deleting 'Привіт':\n", head, out_file);

    // Delete duplicate blobs
    delete_duplicates_multibyte(head);
    // Print the blobs after deleting duplicates
    wprintf(L"\nAfter deleting duplicates:\n");
    print_blobs_multibyte(head);
    print_blobs_to_binary_file(L"\nAfter deleting duplicates:\n", head, out_file);

    // Split text into blobs
    const wchar_t* text1 = L"Привіт, світе!\nЦе тест.\nПривіт, світе!\nЩе один шматок тексту.\nТекст, який буде розділений на окремі рядки.\nЦе останній рядок.\n";
    split_text_into_blobs_multibyte(&head, text1);
    // Print the blobs after splitting text
    wprintf(L"\nAfter splitting text \"%ls\" into individual lines:\n", text1);
    print_blobs_multibyte(head);
    print_blobs_to_binary_file(L"\nAfter splitting text 'Привіт, світе!\nЦе тест.\nПривіт, світе!\nЩе один шматок тексту.\nТекст, який буде розділений на окремі рядки.\nЦе останній рядок.\n' into individual lines:\n", head, out_file);

    // Substitute text of a blob with another text
    substitute_blob_text_multibyte(head, L"Ще один шматок тексту.", L"Another fragment of text.");
    // Print the blobs after substitution
    wprintf(L"\nAfter substitution of 'Ще один шматок тексту.' with 'Another fragment of text.':\n");
    print_blobs_multibyte(head);
    print_blobs_to_binary_file(L"\nAfter substitution of 'Ще один шматок тексту.' with 'Another fragment of text.':\n", head, out_file);

    // Print blobs with a screen limit
    int max_rows = get_max_screen_rows();
    wprintf(L"\nBlobs with a Terminal screen limit of lines - %d:\n", max_rows);
    print_blobs_with_screen_limit(head, max_rows);
    print_blobs_with_screen_limit_to_binary_file(L"\nBlobs with a Terminal screen limit of lines - ", head, max_rows, out_file);

    //II. Build and add the linked list in stdin stream
    const wchar_t* message3 = L"\n|II. Build the linked list and add the blobs in stdin stream|\n";
    fwrite(message, sizeof(wchar_t), wcslen(message), out_file);
    fwrite(message3, sizeof(wchar_t), wcslen(message3), out_file);
    fwrite(message, sizeof(wchar_t), wcslen(message), out_file);
    wprintf(message);
    wprintf(message3);
    wprintf(message);

        wchar_t buffer[BUF_SIZE] = {}; // Buffer for input
        
        //Set up signal handler to handle interruptions (e.g., Ctrl+C)
        signal(SIGINT, handle_signal);

        while(1){
            wprintf(L"\nENTER A STRING BLOB (or type 'exit' to quit): ");
            fgetws(buffer, BUF_SIZE, stdin);
            buffer[wcscspn(buffer, L"\n")] = L'\0'; // Remove newline character

            if (wcscmp(buffer, L"exit") == 0){
                wprintf(L"Exiting the loop.\n");
                break;
            }
            
            insert_blob_multibyte(&head, buffer);
            //print_blobs_to_binary_file(L"\nBlobs after insertion:\n", head, out_file);

            // Error handling for stdin read failures
            if (ferror(stdin)) {
                fwprintf(stderr, L"Error reading from stdin: ");
                perror(NULL);
                errno = 0; // Reset error code to avoid misleading future errors
            } else if (feof(stdin)) {
                fwprintf(stderr, L"End-of-file reached on stdin.\n");
                ret = EXIT_SUCCESS;
            }
        }
        print_blobs_to_binary_file(L"\nBlobs after insertion from stdin:\n", head, out_file);
    // Print the blobs
    wprintf(L"\nBlobs after insertion from stdin:\n");
    print_blobs_multibyte(head);

    // III. Seach list of words in the linked list
    const wchar_t* message4 = L"\n|III. Search the list of words in the linked list|\n";
    fwrite(message, sizeof(wchar_t), wcslen(message), out_file);
    fwrite(message4, sizeof(wchar_t), wcslen(message4), out_file);
    fwrite(message, sizeof(wchar_t), wcslen(message), out_file);
    wprintf(message);
    wprintf(message4);
    wprintf(message);
        
        int blobsCount = 0;
        wchar_t **words[BUF_SIZE] = {}; // Array of words
        int wordCount[BUF_SIZE] = {}; // Array to hold the count of each item
        int *wordOccurrences[BUF_SIZE]; // Array to hold the count of each item
        blob *current = head;
        int i = 0;
        while (current != NULL){
            
            words[i] = extractGeneral_multibyte(current->text, &wordCount[i], isAlphanumeric_multibyte); // Parse words
            wordOccurrences[i] = countOccurrences_multibyte(current->text, words[i], wordCount[i], matchWord_multibyte);
            current = current->next;
            i++;
            blobsCount++;
        }
        // Print the occurrences of each word in the string
        const wchar_t* message5 = L"\nOccurrences of each word in the string blobs:\n";
        wprintf(message5);
        for (int i = 0; i < blobsCount; i++) {
            wprintf(L"\nBLOB %d\n", i+1);
            for (int j = 0; j < wordCount[i]; j++) {
                wprintf(L"The word [%ls] occurs [%d] times\n", words[i][j], wordOccurrences[i][j]);
            }
        }
        // Print the occurrences of each word in the string to the binary file
        fwrite(message5, sizeof(wchar_t), wcslen(message5), out_file);
        for (int i = 0; i < blobsCount; i++) {
            wchar_t blobNumber[10];
            swprintf(blobNumber, sizeof(blobNumber) / sizeof(wchar_t), L"\nBLOB %d\n", i+1);
            fwrite(blobNumber, sizeof(wchar_t), wcslen(blobNumber), out_file);
            for (int j = 0; j < wordCount[i]; j++) {
                wchar_t wordOccurrencesStr[100];
                swprintf(wordOccurrencesStr, sizeof(wordOccurrencesStr) / sizeof(wchar_t), L"The word [%ls] occurs [%d] times\n", words[i][j], wordOccurrences[i][j]);
                fwrite(wordOccurrencesStr, sizeof(wchar_t), wcslen(wordOccurrencesStr), out_file);
            }
        }
        

    // IV. Replace all occurrences of a word with another
    const wchar_t* message6 = L"\n|IV. Replace all occurrences of a word with another|\n";
    fwrite(message, sizeof(wchar_t), wcslen(message), out_file);
    fwrite(message6, sizeof(wchar_t), wcslen(message6), out_file);
    fwrite(message, sizeof(wchar_t), wcslen(message), out_file);
    wprintf(message);
    wprintf(message6);
    wprintf(message);
        wchar_t *oldWords[BUF_SIZE] = {}; // Words to replace
        wchar_t *newWords[BUF_SIZE] = {}; // Words to replace with

        int index = 0;
        while(1){
            wprintf(L"\n\nENTER A WORD TO REPLACE (or type 'exit' to quit): ");
            oldWords[index] = (wchar_t*)malloc(BUF_SIZE * sizeof(wchar_t));
            fgetws(oldWords[index], BUF_SIZE, stdin);
            oldWords[index][wcscspn(oldWords[index], L"\n")] = L'\0'; // Remove newline character
            if (wcscmp(oldWords[index], L"exit") == 0){
                wprintf(L"Exiting the loop.\n");
                break;
            }
            wprintf(L"\nENTER A WORD TO REPLACE WITH: ");
            newWords[index] = (wchar_t*)malloc(BUF_SIZE * sizeof(wchar_t));
            fgetws(newWords[index], BUF_SIZE, stdin);
            newWords[index][wcscspn(newWords[index], L"\n")] = L'\0'; // Remove newline character
            index++;
            
            // Error handling for stdin read failures
            if (ferror(stdin)) {
                fwprintf(stderr, L"Error reading from stdin: ");
                perror(NULL);
                errno = 0; // Reset error code to avoid misleading future errors
            } else if (feof(stdin)) {
                fwprintf(stderr, L"End-of-file reached on stdin.\n");
                ret = EXIT_SUCCESS;
            }
        }
        //Print the words to replace and the words to replace with
        wprintf(L"\nWords to replace and words to replace with:\n");
        for (int i = 0; i < index; i++) {
            wprintf(L"Replace [%ls] with [%ls]\n", oldWords[i], newWords[i]);
        }
        // Print each old word and the replaced new word in the binary file
        for (int i = 0; i < index; i++) {
            wchar_t replaceWords[100];
            swprintf(replaceWords, sizeof(replaceWords) / sizeof(wchar_t), L"Replace [%ls] with [%ls]\n", oldWords[i], newWords[i]);
            fwrite(replaceWords, sizeof(wchar_t), wcslen(replaceWords), out_file);
        } 
        
        // Substitute all texts of a blobs with another texts
        blob *current2 = head; 
        while (current2 != NULL) {        
            wchar_t *newBlobText = replacePatterns_multibyte(current2->text, oldWords, newWords, index, matchWord_multibyte);
            substitute_blob_text_multibyte(head, current2->text, newBlobText);
            current2 = current2->next;
        }
        // Print the blobs after substitution
        wprintf(L"\nAfter substitution of words:\n");
        print_blobs_multibyte(head);
        print_blobs_to_binary_file(L"\nAfter substitution of words:\n", head, out_file);

        // V. Replace all occurrences of characters (from POSIX character classes) with custom strings
        
        const wchar_t* message7 = L"\n|V. Replace all occurrences of characters (from POSIX character classes) with custom strings|\n";
        fwrite(message, sizeof(wchar_t), wcslen(message), out_file);
        fwrite(message7, sizeof(wchar_t), wcslen(message7), out_file);
        fwrite(message, sizeof(wchar_t), wcslen(message), out_file);
        wprintf(message);
        wprintf(message7);
        wprintf(message);

        wchar_t pattern[] = L"[:digit:][:lower:][:upper:][:punct:]";
        wchar_t *replacementWords[] = {L"Digit", L"Lower", L"Upper", L"Punct"};
        int patternCount = 0;
        // Count the number of replacement words
        int replacementWordsCount = 4;

        // Extract patterns
        wchar_t **patterns = extractGeneral_multibyte(pattern, &patternCount, isNotClosingBracket_multibyte);
        if (patternCount != 4 || patterns == NULL) {
            wprintf(L"Error: The number of patterns extracted does not match the number of replacement words.\n");
            return 1;
        }
        // Print extracted patterns
        wprintf(L"Extracted patterns:\n");
        for (int i = 0; i < patternCount; i++) {
            wprintf(L"Pattern %d: %ls\n", i + 1, patterns[i]);
        }
        // Print the extracted patterns to the binary file
        fwrite(L"Extracted patterns:\n", sizeof(wchar_t), wcslen(L"Extracted patterns:\n"), out_file);
        for (int i = 0; i < patternCount; i++) {
            wchar_t patternStr[100];
            swprintf(patternStr, sizeof(patternStr) / sizeof(wchar_t), L"Pattern %d: %ls\n", i + 1, patterns[i]);
            fwrite(patternStr, sizeof(wchar_t), wcslen(patternStr), out_file);
        }

        int *patternOccurrences[BUF_SIZE]; // Array to hold the count of each item
        int patternsCount[BUF_SIZE]; // Array to hold the count of each item
        blob *current3 = head;

        for (int i = 0; i < blobsCount; i++){
            patternOccurrences[i] = countOccurrences_multibyte(current3->text, patterns, patternCount, matchPattern_multibyte);
            current3 = current3->next;
        }
        // Print the occurrences of each pattern in the strings of each blob
        wprintf(L"\nOccurrences of each pattern in the string blobs:\n");
        for (int i = 0; i < blobsCount; i++){
            wprintf(L"\nBLOB %d\n", i + 1);
            for (int j = 0; j < patternCount; j++){
                wprintf(L"The pattern [%ls] occurs [%d] times\n", patterns[j], patternOccurrences[i][j]);
            }
        }
        // Print the occurrences of each pattern in the strings of each blob to the binary file
        fwrite(L"\nOccurrences of each pattern in the string blobs:\n", sizeof(wchar_t), wcslen(L"\nOccurrences of each pattern in the string blobs:\n"), out_file);
        for (int i = 0; i < blobsCount; i++){
            wchar_t blobNumber[10];
            swprintf(blobNumber, sizeof(blobNumber) / sizeof(wchar_t), L"\nBLOB %d\n", i + 1);
            fwrite(blobNumber, sizeof(wchar_t), wcslen(blobNumber), out_file);
            for (int j = 0; j < patternCount; j++){
                wchar_t patternOccurrencesStr[100];
                swprintf(patternOccurrencesStr, sizeof(patternOccurrencesStr) / sizeof(wchar_t), L"The pattern [%ls] occurs [%d] times\n", patterns[j], patternOccurrences[i][j]);
                fwrite(patternOccurrencesStr, sizeof(wchar_t), wcslen(patternOccurrencesStr), out_file);
            }
        }

        // Replace all occurrences of characters (from POSIX character classes) with custom strings
        current3 = head;
        for (int i = 0; i < blobsCount; i++){
            wchar_t *newBlobText = replacePatterns_multibyte(current3->text, patterns, replacementWords, patternCount, NULL);
            substitute_blob_text_multibyte(head, current3->text, newBlobText);
            current3 = current3->next;
        }
        // Print patterns and corresponding replacement words
        wprintf(L"\nPatterns and corresponding replacement words:\n");
        for (int i = 0; i < patternCount; i++) {
            wprintf(L"Replace characters from POSIX class [%ls] with the word [%ls]\n", patterns[i], replacementWords[i]);
        }
        // Print each pattern and the replaced new word in the binary file
        fwrite(L"\nPatterns and corresponding replacement words:\n", sizeof(wchar_t), wcslen(L"\nPatterns and corresponding replacement words:\n"), out_file);
        for (int i = 0; i < patternCount; i++) {
            wchar_t replacePatterns[100];
            swprintf(replacePatterns, sizeof(replacePatterns) / sizeof(wchar_t), L"Replace characters from POSIX class [%ls] with the word [%ls]\n", patterns[i], replacementWords[i]);
            fwrite(replacePatterns, sizeof(wchar_t), wcslen(replacePatterns), out_file);
        }

        // Print the blobs after substitution
        wprintf(L"\nLinked list after substitution of patterns:\n");
        print_blobs_multibyte(head);
        print_blobs_to_binary_file(L"\nLinked list after substitution of patterns:\n", head, out_file);

    // Free the allocated memory
    for (int i = 0; i < blobsCount; i++) {
        free(words[i]);
        free(wordOccurrences[i]);
        free(patterns[i]);
        free(patternOccurrences[i]);
    }
    for (int i = 0; i < index; i++) {
        free(oldWords[i]);
        free(newWords[i]);
    }
    
    // Free the memory allocated for the blobs
    blob *current4 = head;
    while (current4 != NULL) {
        blob *temp = current4;
        current4 = current4->next;
        free(temp->text);
        free(temp);
    }
        fclose(out_file);
        wprintf(L"Data written to 'output.bin' successfully. Запис даних у файл 'output.bin' здійснено успішно!\n");
    } else {
        wprintf(L"Failed to open file for writing. Помилка відкриття файлу!\n");
        return 1;
    }

    // Read and print data from the binary file
    FILE* in_file = fopen("output.bin", "rb");
    if (in_file != NULL) {
        wprintf(L"\n|---------------------------------------------------------------------------------------------------|");
        wprintf(L"\n| READ AND PRINT WRITTEN DATA FROM BINARY FILE 'output.bin'|\n");
        wprintf(L"\n|---------------------------------------------------------------------------------------------------|\n");
        print_from_binary_file(in_file);
        fclose(in_file);
    } else {
        wprintf(L"Failed to open file for reading.\n");
        return 1;
    }


        return ret;
}

// Compile command:
// gcc -o main main.c split_blob_multibyte.c delete_blob_multibyte.c delete_dublicates_multibyte.c insert_blob_multibyte.c join_blobs_multibyte.c split_text_into_blobs_multibyte.c print_blobs_multibyte.c 16_Text_processing_in_streams_multibyte/countOccurrences_multibyte.c 16_Text_processing_in_streams_multibyte/extractSubstringsGeneric_multibyte.c 16_Text_processing_in_streams_multibyte/matchPosixClassCharsAndWords_multibyte.c 16_Text_processing_in_streams_multibyte/replacePosixClassCharsOrWords_multibyte.c subtitute_blob_text_multibyte.c -lm
// ./main