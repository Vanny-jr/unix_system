#include <string.h>

// Split raw input text into an array of word pointers
int parse_line(char *line, char **args, int max_args) {
    int count = 0;
    // Define the characters that separate words
    const char *delims = " \t\r\n";

    char *token = strtok(line, delims);
    // Loop while there are words and leave 1 slot at end for NULL
    while (token != NULL && count < max_args - 1) {
        args[count] = token;
        count++;
        token = strtok(NULL, delims);
    }

    // Place NULL at the end for execvp
    args[count] = NULL;
    return count;
}