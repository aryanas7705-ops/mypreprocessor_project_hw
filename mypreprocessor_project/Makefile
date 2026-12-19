CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -pedantic

TARGET = mypreprocessor
OBJECTS = main.o comment_removal.o file_inclusion.o macro_handler.o

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

main.o: main.c file_inclusion.h preprocessor.h
	$(CC) $(CFLAGS) -c main.c

comment_removal.o: comment_removal.c comment_removal.h
	$(CC) $(CFLAGS) -c comment_removal.c

file_inclusion.o: file_inclusion.c file_inclusion.h comment_removal.h macro_handler.h
	$(CC) $(CFLAGS) -c file_inclusion.c

macro_handler.o: macro_handler.c macro_handler.h preprocessor.h
	$(CC) $(CFLAGS) -c macro_handler.c

test: $(TARGET)
	sh ./tests/run_tests.sh

clean:
	rm -f $(OBJECTS) $(TARGET) inputfile.i tests/*.i

.PHONY: all test clean
