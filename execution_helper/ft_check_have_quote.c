
#include "../includes/minishell.h"

bool	ft_check_have_quote(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '"' || str[i] == 39)
			return (true);
		i++;
	}
	return (false);
}
