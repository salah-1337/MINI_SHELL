
#include "../includes/minishell.h"

static int	ft_unset(t_env *env, char *key)
{
	t_env_var	*prev;
	t_env_var	*cur;

	if (!env || !key)
		return (1);
	prev = NULL;
	cur = env->head;
	while (cur)
	{
		if (ft_strcmp(key, cur->key) == 0)
		{
			if (prev == NULL)
				env->head = cur->next;
			else
				prev->next = cur->next;
			ft_malloc_adress(0, FREE_ONE, cur->key);
			if (cur->value)
				ft_malloc_adress(0, FREE_ONE, cur->value);
			ft_malloc_adress(0, FREE_ONE, cur);
			return (0);
		}
		prev = cur;
		cur = cur->next;
	}
	return (0);
}

int	ft_unset_loop(t_data *data, char **args)
{
	int	i;
	int	res;

	res = 0;
	i = 0;
	while (args[i] != NULL)
	{
		res = ft_unset(&data->to_env, args[i]);
		i++;
	}
	return (res);
}
