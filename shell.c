#include "shell.h"
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>

void compile_tree(void) {
    pid_t pid = fork();

    if (pid == 0) {
        char *args[] = {"gcc", "tree.c", "-o", "tree", NULL};
        execvp("gcc", args);
        perror("gcc failed");
        exit(1);
    }

    int status;
    waitpid(pid, &status, 0);

    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
        printf("Compilation failed\n");
        exit(1);
    }
}

int handle_cd(char **args) {
    if (args[1] == NULL) {
        printf("cd: missing argument\n");
        return 1;
    }

    if (chdir(args[1]) != 0) {
        perror("cd failed");
    }

    return 0;
}

int handle_redirect(char **args, int *redirect, char **filename) {
    *redirect = 0;

    for (int j = 0; args[j] != NULL; j++) {
        if (strcmp(args[j], ">") == 0) {
            *redirect = 1;
            *filename = args[j + 1];
            args[j] = NULL;
            return 1;
        }
    }

    return 0;
}

int find_pipe(char **args) {
    for (int j = 0; args[j] != NULL; j++) {
        if (strcmp(args[j], "|") == 0) {
            args[j] = NULL;
            return j;
        }
    }
    return -1;
}




