#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <stdio.h>
#include "exec.h"


void execute_command(char **args) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return;
    }
    
    if (pid == 0) {
        execvp(args[0], args);
        perror(args[0]);
        _exit(127);
    }

    if (pid > 0) {
        int status;
        waitpid(pid, &status, 0);
        if ((waitpid(pid, &status, 0)) == -1) {
            perror("waitpid");
        }
    }
}