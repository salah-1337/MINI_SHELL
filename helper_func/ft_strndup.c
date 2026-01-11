
#include "../includes/minishell.h"

char	*ft_strndup(const char *str, size_t n)
{
	size_t	len;
	char	*dup_str;

	if (str == NULL)
		return (NULL);
	len = 0;
	while (len < n && str[len] != '\0')
		len++;
	dup_str = ft_malloc_adress(((len + 1) * sizeof(char)), ALLOCATE, 0);
	ft_memcpy(dup_str, str, len);
	dup_str[len] = '\0';
	return (dup_str);
}
