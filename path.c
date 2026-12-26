#include "shell.h"

/**
 * get_env_value - Retrieve the value of an environment variable
 * @name: Variable name
 *
 * Return: Pointer to value inside environ, or NULL if not found
 */
char *get_env_value(const char *name)
{
	size_t len;
	size_t i;

	if (name == NULL || environ == NULL)
		return (NULL);

	len = strlen(name);
	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
	}
	return (NULL);
}

/**
 * build_candidate - Join a PATH directory and command name
 * @dir: Directory entry (empty string treated as ".")
 * @cmd: Command name
 *
 * Return: Newly allocated path string, or NULL on failure
 */
static char *build_candidate(const char *dir, const char *cmd)
{
	size_t dir_len, cmd_len;
	int use_dot = (dir[0] == '\0');
	char *full;

	dir_len = use_dot ? 1 : strlen(dir);
	cmd_len = strlen(cmd);

	full = malloc(dir_len + cmd_len + 2);
	if (full == NULL)
		return (NULL);

	if (use_dot)
		full[0] = '.';
	else
		memcpy(full, dir, dir_len);

	full[dir_len] = '/';
	memcpy(full + dir_len + 1, cmd, cmd_len + 1);
	return (full);
}

/**
 * scan_path - Scan colon-separated PATH directories for an executable
 * @cmd: Command name without '/'
 * @path_env: Value of PATH environment variable
 *
 * Return: Newly allocated executable path, or NULL if not found
 */
static char *scan_path(const char *cmd, const char *path_env)
{
	char *copy, *start, *colon, *candidate;

	copy = strdup(path_env);
	if (copy == NULL)
		return (NULL);

	start = copy;
	while (1)
	{
		colon = strchr(start, ':');
		if (colon != NULL)
			*colon = '\0';
		candidate = build_candidate(start, cmd);
		if (candidate != NULL && access(candidate, X_OK) == 0)
		{
			free(copy);
			return (candidate);
		}
		free(candidate);
		if (colon == NULL)
			break;
		start = colon + 1;
	}
	free(copy);
	return (NULL);
}

/**
 * find_in_path - Resolve a command to an executable path
 * @cmd: Command name or explicit path
 *
 * Return: Newly allocated executable path, or NULL if not found
 */
char *find_in_path(const char *cmd)
{
	char *path_env;

	if (cmd == NULL || *cmd == '\0')
		return (NULL);
	if (strchr(cmd, '/') != NULL)
	{
		if (access(cmd, F_OK) == 0)
			return (strdup(cmd));
		return (NULL);
	}
	path_env = get_env_value("PATH");
	if (path_env == NULL || *path_env == '\0')
		return (NULL);
	return (scan_path(cmd, path_env));
}
