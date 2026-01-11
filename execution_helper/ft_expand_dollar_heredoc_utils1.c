
#include "../includes/minishell.h"

char	*ft_get_value_of_var_from_env(t_data *data, char *var_name)
{
	t_env_var	*var;

	if (!data || !var_name)
		return (NULL);
	var = data->to_env.head;
	while (var)
	{
		if (ft_strcmp(var->key, var_name) == 0)
		{
			if (var->value)
				return (ft_strdup(var->value));
			return (ft_strdup(""));
		}
		var = var->next;
	}
	return (NULL);
}

char	*get_var_env_name(char *str, int start, int end, int length)
{
	char	*ptr;
	int		i;

	if (!str || start < 0 || end <= start || length <= 0)
		return (NULL);
	ptr = ft_malloc_adress((length + 1) * sizeof(char), ALLOCATE, 0);
	i = 0;
	start++;
	while (start < end)
	{
		ptr[i] = str[start];
		start++;
		i++;
	}
	ptr[i] = '\0';
	return (ptr);
}

static int	is_var_char(char c)
{
	if (ft_isalnum(c))
		return (1);
	if (c == '_')
		return (1);
	return (0);
}

int	find_var_end(char *str, int start)
{
	int	i;

	i = start + 1;
	while (str[i])
	{
		if (!is_var_char(str[i]))
			break ;
		i++;
	}
	return (i);
}

void	copy_before_var(char *result, char *str, int before_len)
{
	int	i;

	i = 0;
	while (i < before_len)
	{
		result[i] = str[i];
		i++;
	}
}
