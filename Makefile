CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = wordfreq

build: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) -o $(TARGET) main.c

run: build
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: build run clean
