#ifndef SHELL_H
#define SHELL_H

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;

char **split_line(char *line);
char *get_env_value(const char *name);
char *find_in_path(const char *cmd);
int execute_command(char **args, char *name, int count);

#endif
