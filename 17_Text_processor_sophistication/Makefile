# Makefile

CC = gcc
CFLAGS = -lm
TARGET = main

SRCS = main.c \
       split_blob_multibyte.c \
       delete_blob_multibyte.c \
       delete_dublicates_multibyte.c \
       insert_blob_multibyte.c \
       join_blobs_multibyte.c \
       split_text_into_blobs_multibyte.c \
       print_blobs_multibyte.c \
       16_Text_processing_in_streams_multibyte/countOccurrences_multibyte.c \
       16_Text_processing_in_streams_multibyte/extractSubstringsGeneric_multibyte.c \
       16_Text_processing_in_streams_multibyte/matchPosixClassCharsAndWords_multibyte.c \
       16_Text_processing_in_streams_multibyte/replacePosixClassCharsOrWords_multibyte.c \
       subtitute_blob_text_multibyte.c

OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(CFLAGS)

%.o: %.c
	$(CC) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)