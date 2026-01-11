
#include "../includes/minishell.h"

static int	ft_load_all_rand_file_name(t_cmd_args *current)
{
	t_redirection	*tmp_redir;

	while (current)
	{
		tmp_redir = current->redirections;
		while (tmp_redir)
		{
			if (tmp_redir->type == HERDOC)
			{
				tmp_redir->tmp_file_name = ft_get_random_file_name();
				if (!tmp_redir->tmp_file_name)
				{
					return (write(STDERR_FILENO, "Heredoc random file\n", 20),
						-1);
				}
			}
			tmp_redir = tmp_redir->next;
		}
		current = current->next;
	}
	return (0);
}

static int	ft_handle_child_process(t_data *data)
{
	t_cmd_args	*current;

	signal(SIGINT, handler);
	current = data->cmds;
	if (ft_handle_heredoc(data, current) == -1)
	{
		ft_malloc_adress(0, FREE_ALL, 0);
		write(STDERR_FILENO, "Error from heredoc 2 \n", 22);
		exit(EXIT_FAILURE);
	}
	ft_malloc_adress(0, FREE_ALL, 0);
	exit(EXIT_SUCCESS);
}

static int	process_child_exit_status(t_data *data, int status)
{
	int	exit_status;

	(void)data;
	if (WIFEXITED(status))
	{
		exit_status = WEXITSTATUS(status);
		set_status(exit_status);
		return (get_status());
	}
	if (WIFSIGNALED(status))
	{
		exit_status = WTERMSIG(status) + 128;
		if (exit_status == 130)
			printf("\n");
		else if (exit_status == 131)
			printf("sig quit core dump\n");
		set_status(exit_status);
		return (get_status());
	}
	return (0);
}

static int	ft_handle_parent_process(t_data *data, pid_t pid_child)
{
	int	status;
	int	result;

	waitpid(pid_child, &status, 0);
	signal_state(0);
	handel_signals();
	result = process_child_exit_status(data, status);
	return (result);
}

int	ft_open_all_heredoc(t_data *data)
{
	t_cmd_args	*current;
	pid_t		pid_child;

	if (!data)
		return (-1);
	current = data->cmds;
	if (ft_load_all_rand_file_name(current) == -1)
		return (-1);
	signal_state(1);
	signal(SIGINT, SIG_IGN);
	pid_child = fork();
	if (pid_child < 0)
		return (perror("fork()"), -1);
	if (pid_child == 0)
	{
		ft_handle_child_process(data);
		exit(EXIT_FAILURE);
	}
	else
		return (ft_handle_parent_process(data, pid_child));
}
