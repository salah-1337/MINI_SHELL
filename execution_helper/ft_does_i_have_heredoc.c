
#include "../includes/minishell.h"

int	ft_does_i_have_heredoc(t_cmd_args *cmds)
{
	t_cmd_args		*cur;
	t_redirection	*tmp_redir;

	cur = cmds;
	while (cur)
	{
		tmp_redir = cur->redirections;
		while (tmp_redir)
		{
			if (tmp_redir->type == HERDOC)
				return (1);
			tmp_redir = tmp_redir->next;
		}
		cur = cur->next;
	}
	return (0);
}
