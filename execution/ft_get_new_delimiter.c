
#include "../includes/minishell.h"

static char	*ft_append_delimiter_part(char *new_result, char *delimiter,
		int start, int end)
{
	char	*del;
	char	*tmp;

	del = ft_substr(delimiter, start, end - start);
	tmp = ft_strjoin(new_result, del);
	ft_malloc_adress(0, FREE_ONE, new_result);
	ft_malloc_adress(0, FREE_ONE, del);
	return (tmp);
}

static int	ft_process_quoted_section(char *delimiter, int *i,
		char **new_result)
{
	char	quote;
	int		start;

	quote = delimiter[(*i)++];
	start = *i;
	while (delimiter[*i] && delimiter[*i] != quote)
		(*i)++;
	if (delimiter[*i] == quote)
	{
		*new_result = ft_append_delimiter_part(*new_result, delimiter, start,
				*i);
		(*i)++;
		return (1);
	}
	return (0);
}

char	*ft_get_new_delimiter(char *delimiter)
{
	char	*new_result;
	int		i;
	int		start;

	i = 0;
	new_result = ft_strdup("");
	while (delimiter[i])
	{
		if (is_quote(delimiter[i]))
			ft_process_quoted_section(delimiter, &i, &new_result);
		else
		{
			start = i;
			while (delimiter[i] && !is_quote(delimiter[i]))
				i++;
			new_result = ft_append_delimiter_part(new_result, delimiter, start,
					i);
		}
	}
	return (new_result);
}
