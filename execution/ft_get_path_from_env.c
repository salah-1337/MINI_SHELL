
#include "../includes/minishell.h"

char	*ft_get_path_from_env(t_data *data)
{
	t_env_var	*cur;

	cur = data->to_env.head;
	while (cur)
	{
		if (ft_strcmp(cur->key, "PATH") == 0)
			return (ft_strdup(cur->value));
		cur = cur->next;
	}
	return (NULL);
}
