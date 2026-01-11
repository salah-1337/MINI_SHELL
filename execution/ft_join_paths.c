
#include "../includes/minishell.h"

char	*ft_join_paths(char *path, char *cmd)
{
	char	*full_path;
	int		i;
	int		j;

	i = 0;
	j = 0;
	full_path = ft_malloc_adress((ft_strlen(path) + ft_strlen(cmd) + 2),
			ALLOCATE, 0);
	while (path[i])
	{
		full_path[i] = path[i];
		i++;
	}
	full_path[i] = '/';
	i++;
	while (cmd[j])
	{
		full_path[i + j] = cmd[j];
		j++;
	}
	full_path[i + j] = '\0';
	return (full_path);
}
