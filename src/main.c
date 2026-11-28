#include <stdio.h>
#include "parser.h"
#include "builtins.h"
#include "exec.h"

// Set maximum character length and maximum number of command and arguments accepted
#define  MAX_LINE 1024
#define MAX_ARGS 64

int main(void)
{
    char line[MAX_LINE];
    char *args[MAX_ARGS];

    while(1){
        printf("mysh> ");
        fflush(stdout);

        // user press Ctrl + D -> returns NULL
        if (fgets(line, sizeof(line), stdin) == NULL){
            printf("\n");
            break;
        }

        int argc = parse_line(line, args, MAX_ARGS);
        if (argc == 0)
        {
            continue;
        }

        // Temporary verification
        // for (int i = 0; args[i] != NULL; i++) {
        //     printf("args[%d]: \"%s\"\n", i, args[i]);
        // }

        if (handle_builtin(args)) {
            continue;
        }
        // printf("External command: %s\n", args[0]);

        execute_command(args);
    }
    return 0;
}