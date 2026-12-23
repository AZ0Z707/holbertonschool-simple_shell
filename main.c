#include "shell.h"

/**
 * main - Entry point of the simple shell
 * @argc: Argument count
 * @argv: Argument vector
 *
 * Return: Exit status
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char **args;
	size_t size = 0;
	int count = 0, status = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
		{
			printf("($) ");
			fflush(stdout);
		}
		if (getline(&line, &size, stdin) == -1)
			break;
		count++;
		args = split_line(line);
		if (args == NULL)
		{
			status = 1;
			break;
		}
		if (args[0] && strcmp(args[0], "exit") == 0)
		{
			free(args);
			free(line);
			return (status);
		}
		if (args[0])
			status = execute_command(args, argv[0], count);
		free(args);
	}
	if (isatty(STDIN_FILENO))
		printf("\n");
	free(line);
	return (status);
}
