#include <string.h>

int parse_line(char *line, char **args, int max_args) {
    int count = 0;
    const char *delims = " \t\r\n";

    char *token = strtok(line, delims);
    while (token != NULL && count < max_args - 1) {
        args[count] = token;
        count++;
        token = strtok(NULL, delims);
    }

    args[count] = NULL;
    return count;
}