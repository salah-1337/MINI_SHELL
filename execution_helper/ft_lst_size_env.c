
#include "../includes/minishell.h"

int	ft_lst_size_env(t_env_var *lst)
{
	int			count;
	t_env_var	*cur;

	if (!lst)
		return (0);
	count = 0;
	cur = lst;
	while (cur)
	{
		count++;
		cur = cur->next;
	}
	return (count);
}
