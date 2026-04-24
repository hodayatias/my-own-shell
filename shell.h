#ifndef SHELL_H
#define SHELL_H

void compile_tree(void);
int handle_cd(char **args);
int handle_redirect(char **args, int *redirect, char **filename);
int find_pipe(char **args);

#endif