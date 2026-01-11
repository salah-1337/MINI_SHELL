

#include "../includes/minishell.h"

int	ft_env(t_env *env)
{
	t_env_var	*cur;

	if (!env)
		return (1);
	cur = env->head;
	while (cur)
	{
		if (cur->value)
			printf("%s=%s\n", cur->key, cur->value);
		cur = cur->next;
	}
	return (0);
}
