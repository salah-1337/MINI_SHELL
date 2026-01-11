
#include "../includes/minishell.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	unsigned int	i;
	char			*sub_str;

	if (s == NULL)
		return (NULL);
	if (start >= ft_strlen(s))
		len = 0;
	else if (len > ft_strlen(s + start))
	{
		len = ft_strlen(s + start);
	}
	sub_str = ft_malloc_adress(((len + 1) * sizeof(char)), ALLOCATE, 0);
	i = 0;
	while (start + i < ft_strlen(s) && i < len)
	{
		sub_str[i] = s[start + i];
		i++;
	}
	sub_str[i] = '\0';
	return (sub_str);
}
