
#include "../../includes/minishell.h"

static void	ft_free_rediractions(t_redirection **tmp1)
{
	if ((*tmp1)->filename)
		ft_malloc_adress(0, FREE_ONE, (*tmp1)->filename);
	if ((*tmp1)->tmp_file_name)
		ft_malloc_adress(0, FREE_ONE, (*tmp1)->tmp_file_name);
	ft_malloc_adress(0, FREE_ONE, (*tmp1));
}

static void	ft_args_free(t_cmd_args **cur)
{
	int	i;

	i = 0;
	while (i < (*cur)->argc && (*cur)->args[i])
	{
		ft_malloc_adress(0, FREE_ONE, (*cur)->args[i]);
		i++;
	}
	ft_malloc_adress(0, FREE_ONE, (*cur)->args);
}

void	free_struct_of_cmds(t_cmd_args *lst)
{
	t_cmd_args		*cur;
	t_cmd_args		*next_cur;
	t_redirection	*tmp1;
	t_redirection	*next_tmp;

	if (!lst)
		return ;
	cur = lst;
	while (cur)
	{
		next_cur = cur->next;
		if (cur->args)
			ft_args_free(&cur);
		tmp1 = cur->redirections;
		while (tmp1)
		{
			next_tmp = tmp1->next;
			ft_free_rediractions(&tmp1);
			tmp1 = next_tmp;
		}
		ft_malloc_adress(0, FREE_ONE, cur);
		cur = next_cur;
	}
}

void	free_header_list_1(t_n_token **header)
{
	t_n_token	*cur;
	t_n_token	*next;

	if (!header || !*header)
		return ;
	cur = *header;
	while (cur)
	{
		next = cur->next;
		if (cur->content)
			ft_malloc_adress(0, FREE_ONE, cur->content);
		ft_malloc_adress(0, FREE_ONE, cur);
		cur = next;
	}
	*header = NULL;
}
