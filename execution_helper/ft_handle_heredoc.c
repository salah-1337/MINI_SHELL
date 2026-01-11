
#include "../includes/minishell.h"

int	ft_handle_heredoc(t_data *data, t_cmd_args *current)
{
	t_redirection	*tmp_redir;

	while (current)
	{
		tmp_redir = current->redirections;
		while (tmp_redir)
		{
			if (tmp_redir->type == HERDOC)
			{
				if (ft_create_here_doc(data, tmp_redir->tmp_file_name,
						tmp_redir->filename) != 0)
				{
					return (write(STDERR_FILENO, "Create heredoc error\n", 21),
						-1);
				}
			}
			tmp_redir = tmp_redir->next;
		}
		current = current->next;
	}
	return (0);
}
