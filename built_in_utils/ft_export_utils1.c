

#include "../includes/minishell.h"

int	ft_isdigit(int c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

int	ft_isalnum(int c)
{
	if (is_alphabet(c) || ft_isdigit(c))
		return (1);
	return (0);
}

t_env_var	*create_env_node(const char *key, const char *value)
{
	t_env_var	*new;

	new = NULL;
	if (!key)
		return (NULL);
	new = ft_malloc_adress(sizeof(t_env_var), ALLOCATE, 0);
	new->key = ft_strdup(key);
	if (!new->key)
		return (ft_malloc_adress(0, FREE_ONE, new), NULL);
	if (value)
	{
		new->value = ft_strdup(value);
		if (!new->value)
		{
			ft_malloc_adress(0, FREE_ONE, new->key);
			ft_malloc_adress(0, FREE_ONE, new);
			return (NULL);
		}
	}
	else
		new->value = NULL;
	new->next = NULL;
	return (new);
}

void	append_env_node(t_env *env, t_env_var *new)
{
	t_env_var	*tmp;

	if (!env->head)
	{
		env->head = new;
		return ;
	}
	tmp = env->head;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}
