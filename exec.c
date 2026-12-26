#include "shell.h"

/**
 * run_child - Execute resolved command inside child process
 * @cmd_path: Resolved executable path
 * @args: NULL-terminated argument vector
 * @name: Shell program name (argv[0])
 * @count: Input line number
 */
static void run_child(char *cmd_path, char **args, char *name, int count)
{
	execve(cmd_path, args, environ);
	if (errno == EACCES)
		fprintf(stderr, "%s: %d: %s: Permission denied\n",
			name, count, args[0]);
	else
		perror(name);
	free(cmd_path);
	_exit(126);
}

/**
 * execute_command - Resolve command via PATH and execute in child process
 * @args: NULL-terminated argument vector
 * @name: Shell program name (argv[0])
 * @count: Input line number
 *
 * Return: Command exit status, or 127 if not found
 */
int execute_command(char **args, char *name, int count)
{
	char *cmd_path;
	pid_t pid;
	int status;

	if (args == NULL || args[0] == NULL)
		return (0);
	cmd_path = find_in_path(args[0]);
	if (cmd_path == NULL)
	{
		fprintf(stderr, "%s: %d: %s: not found\n", name, count, args[0]);
		return (127);
	}
	pid = fork();
	if (pid == -1)
	{
		perror(name);
		free(cmd_path);
		return (1);
	}
	if (pid == 0)
		run_child(cmd_path, args, name, count);
	free(cmd_path);
	if (waitpid(pid, &status, 0) == -1)
		return (1);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}
