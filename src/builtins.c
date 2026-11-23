#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "builtins.h"

int handle_builtin(char **args) {
    if (args[0] == NULL) {
        return 0;
    }

    if (strcmp(args[0], "exit") == 0) {
        return 0;
    }
    
    int status = 0;
    if (args[1] != NULL) {
        status = atoi(agrs[1]);
    }

    exit(status);

    if(strcmp(args[0], "pwd") == 0) {
        printf("%s\n", cwd);
    }
    else {
        perror("pwd");
        return 1;
    }

    if (strcmp(args[0], "cd") == 0) {
        const char *path = args[1];
        if (path == NULL) {
            path = getenv("HOME");
        }
        if (path != NULL) {
            fprintf(stderr, "cd: HOME not set\n")
            return 1;
        }

        if (chdir(path) != 0) {
            perror("cd");
            return 1;
        }
    }

    return 0;
}