
#include "../../includes/minishell.h"

int	ft_allocate_cmds_args(t_cmd_args *new_cmd, int arg_count)
{
	if (arg_count <= 0)
	{
		new_cmd->args = NULL;
		new_cmd->argc = 0;
		return (0);
	}
	new_cmd->args = ft_malloc_adress((arg_count + 1) * sizeof(char *), ALLOCATE,
			0);
	if (!new_cmd->args)
		return (-1);
	new_cmd->argc = arg_count;
	return (0);
}

static void	ft_find_last_node_redir(t_redirection *cmd_head,
		t_redirection *new_redir)
{
	t_redirection	*current;

	if (!cmd_head || !new_redir)
		return ;
	current = cmd_head;
	while (current->next)
		current = current->next;
	current->next = new_redir;
}

static int	ft_add_redirection(t_cmd_args *cmd, int type, char *filename,
		int ambig)
{
	t_redirection	*new_redir;

	if (!cmd || (!filename && ft_is_redirection_tokens(type)))
		return (-1);
	new_redir = ft_malloc_adress(sizeof(t_redirection), ALLOCATE, 0);
	if (!new_redir)
		return (-1);
	new_redir->type = type;
	new_redir->ambiguous = ambig;
	new_redir->next = NULL;
	if (filename)
	{
		new_redir->filename = ft_strdup(filename);
		if (!new_redir->filename)
			return (write(2, "strdup\n", 7), ft_malloc_adress(0, FREE_ALL, 0),
				-1);
	}
	else
		new_redir->filename = NULL;
	if (!cmd->redirections)
		cmd->redirections = new_redir;
	else
		ft_find_last_node_redir(cmd->redirections, new_redir);
	return (0);
}

static t_n_token	*ft_handle_redirection(t_n_token *current,
		t_cmd_args *new_cmd)
{
	int	redir_type;

	if (!current || !ft_is_redirection_tokens(current->n_type))
		return (current);
	redir_type = current->n_type;
	current = current->next;
	if (current && ft_is_token_word(current->n_type) != 0)
	{
		if (ft_add_redirection(new_cmd, redir_type, current->content,
				current->ambiguous) != 0)
			return (write(2, "Add redirection\n", 16), NULL);
	}
	else
		return (write(2, ": ambiguous redirect\n", 21), set_status(1), current);
	return (current);
}

int	ft_handle_my_new_token(t_n_token **current, t_cmd_args *new_cmd,
		int *arg_index)
{
	if (ft_is_token_word((*current)->n_type))
	{
		if (*arg_index < new_cmd->argc)
		{
			new_cmd->args[*arg_index] = ft_strdup((*current)->content);
			if (!new_cmd->args[*arg_index])
				return (write(2, "ft_strdup\n", 10), -1);
			(*arg_index)++;
		}
	}
	else if (ft_is_redirection_tokens((*current)->n_type))
	{
		*current = ft_handle_redirection(*current, new_cmd);
		if (!*current)
			return (-1);
	}
	if (*current)
		*current = (*current)->next;
	return (0);
}
