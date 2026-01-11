

#include "../includes/minishell.h"

int	ft_atoi(const char *nptr, int *flag)
{
	const char	*ptr;
	int			sign;
	long double	res;

	ptr = (const char *)nptr;
	res = 0;
	sign = 1;
	while (*ptr == ' ' || (*ptr >= 9 && *ptr <= 13))
		ptr++;
	if (*ptr == '-' || *ptr == '+')
	{
		if (*ptr == '-')
			sign = -1;
		ptr++;
	}
	while (*ptr >= '0' && *ptr <= '9')
	{
		res = res * 10 + (*ptr - '0');
		if (res > LONG_MAX || res * sign < LONG_MIN)
			*flag = 1;
		ptr++;
	}
	return ((int)(res * sign));
}

bool	ft_is_num_only(char *ptr)
{
	int	i;

	i = 0;
	while (ptr[i])
	{
		if (ptr[i] == '+' || ptr[i] == '-')
		{
			i++;
		}
		if (ft_isdigit(ptr[i]) == 0)
			return (false);
		i++;
	}
	return (true);
}
