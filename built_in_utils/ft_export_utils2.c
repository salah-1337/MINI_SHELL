

#include "../includes/minishell.h"

static int	find_and_update_env(t_env *env, const char *key, const char *value)
{
	t_env_var	*tmp;

	if (!env || !key)
		return (0);
	tmp = env->head;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0)
		{
			if (tmp->value)
				ft_malloc_adress(0, FREE_ONE, tmp->value);
			if (value)
			{
				tmp->value = ft_strdup(value);
				if (!tmp->value)
					return (0);
			}
			else
				tmp->value = NULL;
			return (1);
		}
		tmp = tmp->next;
	}
	return (0);
}

int	add_env_node_2(t_env *env, const char *key, const char *value)
{
	t_env_var	*new;

	if (!env || !key)
		return (0);
	if (find_and_update_env(env, key, value))
		return (1);
	new = create_env_node(key, value);
	if (!new)
		return (0);
	append_env_node(env, new);
	return (1);
}

int	add_env_node_for_only_variable(t_env *env, const char *key)
{
	return (add_env_node_2(env, key, NULL));
}

int	has_no_equals(const char *str)
{
	return (ft_strchr(str, '=') == NULL);
}

int	ft_is_valid_value(const char *value)
{
	int		i;
	char	*forbidden_chars;
	int		j;

	if (!value)
		return (1);
	i = 0;
	forbidden_chars = "!()\\;&";
	while (value[i])
	{
		j = 0;
		while (forbidden_chars[j])
		{
			if (value[i] == forbidden_chars[j])
			{
				printf("bash: export: `%c': invalid character in value\n",
					value[i]);
				return (0);
			}
			j++;
		}
		i++;
	}
	return (1);
}
