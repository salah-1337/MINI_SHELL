
#include "../includes/minishell.h"

static int	ft_add_env_node(t_env *env, const char *key, const char *value)
{
	t_env_var	*new;
	t_env_var	*tmp;

	if (!key || !value)
		return (0);
	new = ft_malloc_adress(sizeof(t_env_var), ALLOCATE, 0);
	if (!new)
		return (0);
	new->key = ft_strdup(key);
	if (!new->key)
		return (ft_malloc_adress(0, FREE_ONE, new), 0);
	new->value = ft_strdup(value);
	if (!new->value)
	{
		ft_malloc_adress(0, FREE_ONE, new->key);
		return (ft_malloc_adress(0, FREE_ONE, new), 0);
	}
	new->next = NULL;
	if (!env->head)
		return (env->head = new, 1);
	tmp = env->head;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
	return (1);
}

void	ft_add_env_with_validation(t_env *env, char *key, char *value,
		int *success_variable_added)
{
	if (key && value)
	{
		if (ft_add_env_node(env, key, value) == 1)
			(*success_variable_added)++;
		else
			printf("init_env: failed to add env varibel `%s=%s'\n", key, value);
	}
}
