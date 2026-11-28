#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include "exec.h"


static void setup_redirection(char **args) {
    for (int i = 0; args[i] != NULL;) {
        // Check for the three operators "<",">",">>"
        int is_in = (strcmp(args[i], "<") == 0);
        int is_out = (strcmp(args[i], ">") == 0);
        int is_append = (strcmp(args[i], ">>") == 0);
        // if none is true, increment i and continue
        if (!is_in && !is_out && !is_append) {
            i++;
            continue;
        }

        // Validating missing filename edge case
        if (args[i + 1] == NULL ){
        fprintf(stderr, "mysh: syntax error near unexpected token\n");
        _exit(1);
        }

        // Open the Target file
        int fd = -1;   
        if (is_in) {
            fd = open(args[i + 1], O_RDONLY );
        }
        else if(is_out) {
            fd = open(args[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
        }
        else {
            fd = open(args[i + 1], O_WRONLY | O_CREAT | O_APPEND, 0644);
        }

        // Handle open() errors
        if(fd < 0) {
            perror(args[i + 1]);
            _exit(1);
        }

        // Determine target slot
        int target_fd = is_in ? STDIN_FILENO : STDOUT_FILENO;

        // Duplicate and check for errors
        if (dup2(fd, target_fd) < 0) {
            perror("dup2");
            close(fd);
            _exit(1);
        }

        // Handle commands on how user gives them
        for (int j = i; args[j] != NULL; j++) {
            args[j] = args[j + 2];
            
            if (args[j] == NULL) {
                break;
            }
        }
    }

}

void execute_command(char **args) {
    // fork process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return;
    }
    
    // Child process
    if (pid == 0) {
        setup_redirection(args);
        execvp(args[0], args);
        if (args[0] == NULL) {
            _exit(0);
        }
        perror(args[0]);
        _exit(127);
    }

    // Parent process
    if (pid > 0) {
        int status;
        if ((waitpid(pid, &status, 0)) == -1) {
            perror("waitpid");
        }
    }
}

