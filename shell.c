#include "shell.h"

/**
 * split_line - Split input into arguments
 * @line: Input string
 *
 * Return: Array of arguments
 */
char **split_line(char *line)
{
	char **args;
	char *token;
	size_t i = 0;

	args = malloc(sizeof(char *) * (strlen(line) + 1));
	if (args == NULL)
		return (NULL);

	token = strtok(line, " \t\r\n");
	while (token != NULL)
	{
		args[i++] = token;
		token = strtok(NULL, " \t\r\n");
	}
	args[i] = NULL;

	return (args);
}

/**
 * execute_command - Execute command in a child process
 * @args: Command arguments
 * @name: Shell program name
 * @count: Input line number
 *
 * Return: Command exit status
 */
int execute_command(char **args, char *name, int count)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror(name);
		return (1);
	}
	if (pid == 0)
	{
		execve(args[0], args, environ);
		if (errno == EACCES)
		{
			fprintf(stderr, "%s: %d: %s: Permission denied\n",
				name, count, args[0]);
			_exit(126);
		}
		fprintf(stderr, "%s: %d: %s: not found\n",
			name, count, args[0]);
		_exit(127);
	}
	if (waitpid(pid, &status, 0) == -1)
		return (1);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (1);
}
