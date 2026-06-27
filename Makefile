# Makefile du compresseur / decompresseur de Huffman.

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
SRC_DIR = src
SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/huffman.c
OBJECTS = $(SOURCES:.c=.o)
TARGET  = huffman

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c $(SRC_DIR)/huffman.h
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all run clean
