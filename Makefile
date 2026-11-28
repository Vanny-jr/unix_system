CC = gcc

# Configure strict compilation rules tailored for building a Unix shell
CFLAGS = -Wall -Wextra -Werror -std=c11 -D_POSIX_C_SOURCE=200809L -g -Iinclude

# List all .c source file
SRCS = src/main.c src/parse.c src/builtins.c src/exec.c
# Specifies the output path and name of compiled binary
TARGET = build/mysh


# Create rules 
all: $(TARGET)

$(TARGET): $(SRCS)
		@mkdir -p build
		$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

run: all
		./$(TARGET)

clean:
		rm -rf build/*

.PHONY: all run clean