
#include "../includes/minishell.h"

char	*ft_strdup(const char *src)
{
	char	*reserve;
	size_t	len;
	size_t	i;

	if (!src)
		return (NULL);
	len = ft_strlen(src);
	reserve = ft_malloc_adress((size_t)((len + 1) * sizeof(char)), ALLOCATE, 0);
	i = 0;
	while (i < len)
	{
		reserve[i] = src[i];
		i++;
	}
	reserve[len] = '\0';
	return (reserve);
}
