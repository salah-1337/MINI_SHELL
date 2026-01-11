

#include "../includes/minishell.h"

static int	ft_is_command_token(int token_type)
{
	if (token_type == WORD || token_type == EXPAND)
		return (1);
	if (token_type == DOLLAR)
		return (1);
	if (token_type == QUOTED)
		return (1);
	return (0);
}

static t_n_token	*ft_handle_pipe_token(t_n_token *cur, int *cmd_found)
{
	if (*cmd_found)
		*cmd_found = 0;
	return (cur->next);
}

static t_n_token	*ft_handle_redirection_token(t_n_token *cur, int *cmd_found,
		t_data *data)
{
	if (!*cmd_found)
	{
		data->to_process.total_cmd++;
		*cmd_found = 1;
	}
	cur = cur->next;
	if (cur)
		cur = cur->next;
	return (cur);
}

static t_n_token	*ft_handle_command_token(t_n_token *cur, int *cmd_found,
		t_data *data)
{
	if (!*cmd_found)
	{
		data->to_process.total_cmd++;
		*cmd_found = 1;
	}
	return (cur->next);
}

void	ft_calcule_num_of_cmd(t_n_token **lst, t_data *data)
{
	t_n_token	*cur;
	int			cmd_found;

	cmd_found = 0;
	data->to_process.total_cmd = 0;
	cur = *lst;
	while (cur)
	{
		if (cur->n_type == PIPE)
			cur = ft_handle_pipe_token(cur, &cmd_found);
		else if (ft_is_redirection_tokens(cur->n_type))
			cur = ft_handle_redirection_token(cur, &cmd_found, data);
		else if (ft_is_command_token(cur->n_type))
			cur = ft_handle_command_token(cur, &cmd_found, data);
		else
			cur = cur->next;
	}
}
