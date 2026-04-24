#include "shell.h"
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>




int main(){
    
    compile_tree();

    char input[100];

    while (1) {

        printf ("> ");
        fgets(input, sizeof(input), stdin);

        // remove \n
        input[strcspn(input, "\n")] = 0;

        char *args[100];
        int i = 0;
        char *token = strtok(input, " ");

        while (token != NULL) {
            args[i++] = token;
            token = strtok(NULL, " ");
        }

        args[i] = NULL;

        if (args[0] == NULL) {
            continue;
        }



        if (strcmp(args[0], "exit") == 0) {
            if (args[1] != NULL) {
                printf("exit: too many arguments\n");
                continue;
            }
            exit(0);
        }


        if (strcmp(args[0], "cd") == 0) {
            handle_cd(args);
            continue;

        }

        int pipe_index = find_pipe(args);

        if (pipe_index != -1) {
            char **left_args = args;
            char **right_args = &args[pipe_index + 1];

            int pipefd[2];
            if (pipe(pipefd) == -1) {
                perror("pipe failed");
                continue;
            }

            pid_t pid_pipe = fork();

            if (pid_pipe < 0) {
                perror("fork failed");
                continue;
            }

            if (pid_pipe == 0) {
                dup2(pipefd[1], STDOUT_FILENO);
                close(pipefd[0]);
                close(pipefd[1]);

                if (strcmp(left_args[0], "tree") == 0) {
                    if (left_args[1] != NULL) {
                        printf("tree: too many arguments\n");
                        exit(1);
                    }
                    execvp("./tree", left_args);
                }

                else {
                    execvp(left_args[0], left_args);
                }
                perror("exec failed");
                exit(1);
            }

            pid_t pid_pipe2 = fork();

            if (pid_pipe2 < 0) {
                perror("fork failed");
                continue;
            }

            if (pid_pipe2 == 0) {
                dup2(pipefd[0], STDIN_FILENO);
                close(pipefd[1]);
                close(pipefd[0]);

                int redirect_right = 0;
                char *filename_right = NULL;
                handle_redirect(right_args, &redirect_right, &filename_right);

                if (redirect_right) {
                    int fd = open(filename_right, O_CREAT | O_WRONLY | O_TRUNC, 0644);
                    if (fd < 0) {
                        perror("open failed");
                        exit(1);
                    }

                    dup2(fd, STDOUT_FILENO);
                    close(fd);
                }
                
                if (strcmp(right_args[0], "tree") == 0) {
                    if (right_args[1] != NULL) {
                        printf("tree: too many arguments\n");
                        exit(1);
                    }
                    execvp("./tree", right_args);
                }

                else {
                    execvp(right_args[0], right_args);
                }
                perror("exec failed");
                exit(1);
            }

            close(pipefd[0]);
            close(pipefd[1]);
            waitpid(pid_pipe, NULL, 0);
            waitpid(pid_pipe2, NULL, 0);
            continue;
        }

        int redirect = 0;
        char *filename = NULL;

        handle_redirect(args, &redirect, &filename);

        pid_t pid = fork();

        if (pid < 0) {
            perror("fork failed");
            exit(1);
        }

        if (pid == 0) {
            if (redirect) {
                int fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
                if (fd < 0) {
                    perror("open failed");
                    exit(1);
                }

                dup2(fd, STDOUT_FILENO);
                close(fd);
            }

            if (strcmp(args[0], "tree") == 0) {
                if (args[1] != NULL) {
                    printf("tree: too many arguments\n");
                    exit(1);
                }

                execvp("./tree", args);
            }

            else {
                execvp(args[0], args);
            }

            perror("exec failed");
            exit(1);

        }

        else {
            waitpid(pid, NULL, 0);
        }

    }

    return 0;

}
