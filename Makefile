CC = gcc

// Configure strict compilation rules tailored for building a Unix shell
CFLAGS = -Walls -Wextra -Werror -std=c11 -D_POSIX_C_SOURCE=200809L -g -Iinclude

SRCS = src/main.c
TARGET = build/mysh


// Create rules 
all: $(TARGET)

$(TARGET): $(SRCS)
		@mkdir -p build
		$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

run: all
		./$(TARGET)

clean:
		rm -rf build/*

.PHONY: all run clean