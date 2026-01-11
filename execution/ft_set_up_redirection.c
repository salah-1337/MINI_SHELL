
#include "../includes/minishell.h"

static int	ft_handle_output_redirect(t_redirection *redir)
{
	int		fd;
	int		flags;
	char	*str;

	fd = -1;
	flags = 0;
	str = NULL;
	if (redir->ambiguous)
	{
		str = ft_strjoin(redir->filename, ": ambiguous redirect\n");
		return (write(2, str, ft_strlen(str)), -1);
	}
	if (!redir->filename)
		return (write(2, "Error: output file not found\n", 29), -1);
	if (redir->type == APP)
		flags = O_WRONLY | O_CREAT | O_APPEND;
	else if (redir->type == OUT)
		flags = O_WRONLY | O_CREAT | O_TRUNC;
	fd = open(redir->filename, flags, 0644);
	if (fd < 0)
		return (perror(redir->filename), -1);
	if (dup2(fd, STDOUT_FILENO) < 0)
		return (perror("dup2 output"), close(fd), -1);
	close(fd);
	return (0);
}

static int	ft_handle_ambiguous_redirect(t_redirection *redir)
{
	char	*str;

	if (redir->ambiguous)
	{
		str = ft_strjoin(redir->filename, ": ambiguous redirect\n");
		return (write(2, str, ft_strlen(str)), -1);
	}
	return (0);
}

static int	ft_open_input_file(t_redirection *redir)
{
	int	fd;

	fd = -1;
	if (ft_handle_ambiguous_redirect(redir) < 0)
		return (-1);
	if (redir->type == HERDOC)
	{
		if (!redir->tmp_file_name)
			return (write(2, "heredoc temp file not found\n", 28), -1);
		fd = open(redir->tmp_file_name, O_RDONLY);
		if (fd < 0)
			return (perror("heredoc temp file"), -1);
	}
	else if (redir->type == IN)
	{
		if (!redir->filename)
			return (write(2, "input file not found\n", 21), -1);
		fd = open(redir->filename, O_RDONLY);
		if (fd < 0)
			return (perror(redir->filename), -1);
	}
	return (fd);
}

static int	ft_handle_input_redirect(t_redirection *redir)
{
	int	fd;

	fd = ft_open_input_file(redir);
	if (fd < 0)
		return (-1);
	if (dup2(fd, STDIN_FILENO) < 0)
		return (perror("dup2 input"), close(fd), -1);
	return (close(fd), 0);
}

int	ft_setup_redirections(t_cmd_args *cmd)
{
	t_redirection	*current;

	if (cmd == NULL || cmd->redirections == NULL)
		return (-1);
	current = cmd->redirections;
	while (current)
	{
		if (current->type == IN || current->type == HERDOC)
		{
			if (ft_handle_input_redirect(current) < 0)
				return (-1);
		}
		else if (current->type == OUT || current->type == APP)
		{
			if (ft_handle_output_redirect(current) < 0)
				return (-1);
		}
		current = current->next;
	}
	return (0);
}
