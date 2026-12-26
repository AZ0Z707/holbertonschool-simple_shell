#include "shell.h"

/**
 * split_line - Split input into arguments
 * @line: Input string
 *
 * Return: Array of arguments, or NULL on failure
 */
char **split_line(char *line)
{
	char **args;
	char *token;
	size_t i = 0;

	if (line == NULL)
		return (NULL);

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
