
#include "../includes/minishell.h"

int	ft_find_closed_quote(char *str, char q)
{
	int	x;

	x = 1;
	while (str[x])
	{
		if (str[x] == q)
		{
			return (1);
		}
		x++;
	}
	return (0);
}

int	is_alphabet(int c)
{
	if ((c >= 65 && c <= 90) || (c >= 97 && c <= 122))
		return (1);
	return (0);
}

int	check_closed_quote(char *str)
{
	if (*str == '\'' || *str == '\"')
	{
		if (ft_find_closed_quote(str, *str) == 0)
		{
			write(2, "error in qoutes\n", 16);
			return (0);
		}
		else
			return (1);
	}
	return (1);
}
