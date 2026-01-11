

#include "../includes/minishell.h"

static int	validate_export_args(char *arg)
{
	char	*equals_pos;

	if (!arg)
		return (-1);
	if (!arg[0] && arg[0] == '\0')
		return (write(2, "export: `': not a valid identifier\n", 35), -1);
	equals_pos = ft_strchr(arg, '=');
	if (equals_pos && equals_pos[0] == arg[0])
	{
		ft_print_error_export(arg);
		return (-1);
	}
	return (1);
}

static int	handle_variable_only_export(t_data *data, char *key)
{
	if (ft_check_variable_is_valid(key) != -1)
	{
		if (add_env_node_for_only_variable(&(data->to_env), key))
			return (1);
		else
		{
			printf("export: failed to add `%s'\n", key);
			return (-1);
		}
	}
	else
		return (-1);
}

static int	handle_key_value_export(t_data *data, char *key, char *value)
{
	if (ft_check_variable_is_valid(key) != -1)
	{
		if (value && !ft_is_valid_value(value))
			return (0);
		if (add_env_node_2(&(data->to_env), key, value))
			return (1);
		else
		{
			if (value)
				printf("export: failed to add `%s=%s'\n", key, value);
			else
				printf("export: failed to add `%s='\n", key);
			return (-1);
		}
	}
	else
		return (-1);
}

static int	check_key_in_env(t_env *env, const char *key)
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
				return (1);
		}
		tmp = tmp->next;
	}
	return (0);
}

int	process_single_export_arg(t_data *data, char *arg)
{
	char	*key;
	char	*value;
	int		result;

	result = 0;
	if (validate_export_args(arg) == -1)
		return (-1);
	ft_split_env_entry(arg, &key, &value);
	if (!key)
		return (0);
	if (has_no_equals(arg) && check_key_in_env(&(data->to_env), key) == 0)
		result = handle_variable_only_export(data, key);
	else if (!has_no_equals(arg))
		result = handle_key_value_export(data, key, value);
	if (key)
		ft_malloc_adress(0, FREE_ONE, key);
	if (value)
		ft_malloc_adress(0, FREE_ONE, value);
	return (result);
}
