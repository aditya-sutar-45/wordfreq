CC ?= gcc
CFLAGS ?= -Wall -Wextra -std=c11
CPPFLAGS ?=
LDFLAGS ?=
LDLIBS ?=

TARGET := wordfreq
SOURCES := main.c wordlist.c
HEADERS := wordlist.h

.PHONY: all build run clean

all: $(TARGET)

build: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) -o $@ $(SOURCES) $(LDLIBS)

run: $(TARGET)
	./$(TARGET) $(ARGS)

clean:
	rm -f $(TARGET)
