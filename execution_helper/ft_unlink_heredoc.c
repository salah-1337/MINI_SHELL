
#include "../includes/minishell.h"

void	ft_unlink_heredoc(t_cmd_args *cmds)
{
	t_cmd_args		*cur;
	t_redirection	*tmp_redir;

	cur = cmds;
	while (cur)
	{
		tmp_redir = cur->redirections;
		while (tmp_redir)
		{
			if (tmp_redir->tmp_file_name)
				unlink(tmp_redir->tmp_file_name);
			tmp_redir = tmp_redir->next;
		}
		cur = cur->next;
	}
}
