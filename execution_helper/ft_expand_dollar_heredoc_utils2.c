
#include "../includes/minishell.h"

static void	copy_value_to_result(char *result, char *value, int *index)
{
	int	j;

	if (!value)
		return ;
	j = 0;
	while (value[j])
	{
		result[*index] = value[j];
		(*index)++;
		j++;
	}
}

static void	copy_after_var(char *result, char *str, int var_end, int *index)
{
	int	k;

	k = var_end;
	while (str[k])
	{
		result[*index] = str[k];
		(*index)++;
		k++;
	}
}

char	*ft_replace_variable_in_string(char *str, int var_start, int var_end,
		char *value)
{
	char	*result;
	int		before_len;
	int		value_len;
	int		total_len;
	int		index;

	if (!str)
		return (NULL);
	before_len = var_start;
	if (value)
		value_len = ft_strlen(value);
	else
		value_len = 0;
	total_len = before_len + value_len + ft_strlen(str) - var_end;
	result = ft_malloc_adress((total_len + 1) * sizeof(char), ALLOCATE, 0);
	index = before_len;
	copy_before_var(result, str, before_len);
	copy_value_to_result(result, value, &index);
	copy_after_var(result, str, var_end, &index);
	result[index] = '\0';
	return (result);
}

int	ft_skip_dollar(char *str, int i)
{
	if (str[i + 1] == '$')
		return (1);
	if (str[i + 1] == '\'')
		return (1);
	if (str[i + 1] == '"')
		return (1);
	return (0);
}
