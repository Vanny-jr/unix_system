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


static void execute_pipe(char **left_args, char**right_args) {
    int fd[2];
    if (pipe(fd) < 0) {
        perror("pipe");
        return;
    }

    pid_t pid1 = fork();
    if (pid1 < 0) {
        perror("fork");
        close(fd[0]);
        close(fd[1]);
        return;
    }

    if (pid1 == 0) {
        // Close the unused read end 
        close(fd[0]);
        // point stdout to write end
        if ((dup2(fd[1], STDOUT_FILENO) < 0)) {
            perror("dup2");
            close(fd[1]);
            _exit(1);
        }

        // close the extra write descriptor that STDOUT_FILENO points to
        close(fd[1]);
        setup_redirection(left_args);
        if (left_args[0] == NULL) {
            close(fd[0]);
            _exit(0);
        }
        execvp(left_args[0], left_args);
        perror(left_args[0]);
        _exit(127);
    }

    pid_t pid2 = fork();
    if (pid2 < 0) {
        perror("pid2");
        close(fd[0]);
        close(fd[1]);
        waitpid(pid1, NULL, 0);
        return;
    }

    if(pid2 == 0) {
        // close the write end(it is unwanted)
        close(fd[1]);
        if ((dup2(fd[0], STDIN_FILENO) < 0)) {
            perror("dup2");
            close(fd[1]);
            _exit(1);
        }

        //close the read end that is extra and STDIN_FILENO points to
        close(fd[0]);
        setup_redirection(right_args);
        if ((right_args[0] == NULL)) {
            close(fd[1]);
            _exit(0);
        }

        execvp(right_args[0], right_args);
        perror(right_args[0]);
        _exit(127);
    }

    close(fd[0]);
    close(fd[1]);

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
   
}



void execute_command(char **args) {

    int pipe_idx = -1;
    for (int i = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], "|") == 0) {
            pipe_idx = i;
            break;
        }
    }

    if (pipe_idx != -1) {
        if(pipe_idx == 0 || args[pipe_idx + 1] == NULL) {
            fprintf(stderr, "mysh: invalid null command\n");
            return;
        }


        char **left_args = args;
        char **right_args = &args[pipe_idx + 1];
        args[pipe_idx] = NULL;
        execute_pipe(left_args, right_args);
        return;
    }
    // fork process
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return;
    }
    
    // Child process
    if (pid == 0) {
        setup_redirection(args);
        if (args[0] == NULL) {
            _exit(0);
        }

        execvp(args[0], args);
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

