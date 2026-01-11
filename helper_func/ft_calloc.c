
#include "../includes/minishell.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*ptr;
	size_t	total_n;

	total_n = size * nmemb;
	ptr = ft_malloc_adress(total_n, ALLOCATE, 0);
	ft_memset(ptr, 0, total_n);
	return (ptr);
}
