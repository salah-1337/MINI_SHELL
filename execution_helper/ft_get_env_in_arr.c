
#include "../includes/minishell.h"

char	**ft_get_env_in_arr(t_env_var *lst)
{
	char	**env_in_arr;
	int		i;
	int		env_len;
	char	*tmp_key;
	char	*full_path;

	i = 0;
	env_len = ft_lst_size_env(lst);
	env_in_arr = ft_malloc_adress(((env_len + 1) * sizeof(char *)), ALLOCATE,
			0);
	while (lst)
	{
		tmp_key = ft_strjoin(lst->key, "=");
		if (lst->value)
		{
			full_path = ft_strjoin(tmp_key, lst->value);
		}
		env_in_arr[i] = ft_strdup(full_path);
		i++;
		lst = lst->next;
	}
	env_in_arr[env_len] = NULL;
	return (env_in_arr);
}
