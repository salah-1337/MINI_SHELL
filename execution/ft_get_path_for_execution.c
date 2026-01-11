
#include "../includes/minishell.h"

char	**ft_get_path_for_execution(t_data *data)
{
	char	**path;

	path = NULL;
	path = split_cmd(ft_get_path_from_env(data), ":");
	if (!path)
	{
		path = ft_malloc_adress(sizeof(char *), ALLOCATE, 0);
		if (path)
			path[0] = NULL;
		else
		{
			write(2, "Memory allocation failed\n", 25);
			return (NULL);
		}
	}
	return (path);
}
