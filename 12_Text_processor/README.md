**Challenge 12 (text processor).** *For a text processor, can you use a doubly linked list to store text? The idea is to represent a “blob” of text through a struct that contains a string (for the text) and pointers to preceding and following blobs.
Can you build a function that splits a text blob in two at a given point?
One that joins two consecutive text blobs?
One that runs through the entire text and puts it in the form of one blob per line?
Can you create a function that prints the entire text or prints until the text is cut off due to the screen size?*

This code implements a doubly linked list where each node (or "blob") contains a string. The list can handle insertion, deletion, and duplicate removal operations while preserving the structure and order of the text blobs.

Summary of the new functions:
- **void insert_blob(blob \*\*head, const char \*text)**: This function inserts a new blob at the end of the list.
- **void delete_blob(blob \*\*head, const char \*text)**: This function deletes a blob with the given text.
- **void delete_duplicates(blob \*\*head)**: This function deletes duplicate blobs from the list.
- **void print_blobs(blob *head)**: Function to print the blobs.
- **void split_blob(blob \*\*head, const char \*text, int split_index)**: This function splits a text blob at a given point specified by ***split_index*** and creates a new blob for the second part.
- **void join_blobs(blob \*\*head, blob \*first_blob)**: This function joins two consecutive text blobs into one, appending the text of the second blob to the first and removing the second blob from the list.
- **void split_text_into_blobs(blob \*\*head, const char \*text)**: This function takes a single string of text and splits it into multiple blobs, one for each line of text, inserting each line as a new blob in the doubly linked list.
- **void print_blobs_with_screen_limit(blob \*head, int max_lines)**: This function prints the entire text or prints until the text is cut off due to the screen size limit specified by ***max_lines***.
- **int get_max_screen_rows()**: This function uses the **ioctl** system call with the **TIOCGWINSZ** request to get the terminal window size and returns the number of rows (***w.ws_row***).

You can compile this program with
```
gcc -o main main.c double_linked_list.c
./main
```
See my solution
![P487_Exercise15_Doubly_Linked_Linear_List](https://github.com/RomaniukNatalia/a-book-on-C-my-solutions/tree/main/Ch_10_Structures_and_List_Processing/P487_Exercise15_Doubly_Linked_Linear_List)
