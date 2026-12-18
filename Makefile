CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c17
TARGET = boot-inspector
SOURCE = src/main.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
