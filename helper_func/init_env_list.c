
#include "../includes/minishell.h"

static void	ft_cleanup_var(char *key, char *value)
{
	if (key)
		ft_malloc_adress(0, FREE_ONE, key);
	if (value)
		ft_malloc_adress(0, FREE_ONE, value);
}

static int	split_env_entry(const char *entry, char **key, char **value)
{
	char	*equal_sign;
	size_t	key_len;

	if (!entry || !key || !value)
		return (0);
	*key = NULL;
	*value = NULL;
	equal_sign = ft_strchr(entry, '=');
	if (!equal_sign)
		return (0);
	key_len = equal_sign - entry;
	if (key_len == 0)
		return (0);
	*key = ft_strndup(entry, key_len);
	if (!*key)
		return (0);
	*value = ft_strdup(equal_sign + 1);
	if (!*value)
	{
		ft_malloc_adress(0, FREE_ONE, *key);
		*key = NULL;
		return (0);
	}
	return (1);
}

static void	init_loop_vars(int *total_variable, char **key, char **value)
{
	(*total_variable)++;
	*key = NULL;
	*value = NULL;
}

static int	ft_process_env_entry(t_env *env, char *env_entry,
		int *success_variable_added)
{
	char	*key;
	char	*value;
	int		total_variable;

	init_loop_vars(&total_variable, &key, &value);
	if (split_env_entry(env_entry, &key, &value))
	{
		if (key && value)
			ft_add_env_with_validation(env, key, value, success_variable_added);
		else
			printf("init_env: invalid key value`%s'\n", env_entry);
	}
	ft_cleanup_var(key, value);
	return (1);
}

int	init_env_list(t_env *env, char **envp)
{
	int	i;
	int	total_variable;
	int	success_variable_added;

	if (!env || !envp)
		return (0);
	total_variable = 0;
	success_variable_added = 0;
	env->head = NULL;
	i = 0;
	while (envp[i])
	{
		ft_process_env_entry(env, envp[i], &success_variable_added);
		i++;
	}
	return (success_variable_added > 0 || total_variable == 0);
}
