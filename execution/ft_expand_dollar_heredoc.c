
#include "../includes/minishell.h"

static char	*get_expanded_variable(t_data *data, char *result, int i,
		int *var_end)
{
	char	*var_name;
	char	*value;
	int		length;

	*var_end = find_var_end(result, i);
	if (*var_end == i + 1)
		return (NULL);
	length = *var_end - i - 1;
	var_name = get_var_env_name(result, i, *var_end, length);
	if (!var_name)
		return (NULL);
	value = ft_get_value_of_var_from_env(data, var_name);
	ft_malloc_adress(0, FREE_ONE, var_name);
	return (value);
}

static int	process_variable_expansion(t_data *data, char **result, int *i)
{
	char	*value;
	char	*temp;
	int		var_end;

	value = get_expanded_variable(data, *result, (*i), &var_end);
	if (!value && var_end == (*i) + 1)
	{
		(*i)++;
		return (0);
	}
	temp = ft_replace_variable_in_string(*result, (*i), var_end, value);
	if (temp)
	{
		ft_malloc_adress(0, FREE_ONE, *result);
		*result = temp;
		if (value)
			(*i) = (*i) + ft_strlen(value);
		else
			(*i) = (*i);
		return (1);
	}
	(*i)++;
	return (0);
}

char	*ft_expand_dollar_heredoc(t_data *data, char *str)
{
	char	*result;
	int		i;

	if (!data || !str)
		return (NULL);
	result = ft_strdup(str);
	if (!result)
		return (NULL);
	i = 0;
	while (result[i])
	{
		if (result[i] == '$')
		{
			if (ft_skip_dollar(result, i))
			{
				i++;
				continue ;
			}
			if (process_variable_expansion(data, &result, &i))
				continue ;
		}
		else
			i++;
	}
	return (result);
}
