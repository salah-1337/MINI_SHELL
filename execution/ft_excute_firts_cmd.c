

#include "../includes/minishell.h"

void	ft_check_redir_and_args(t_cmd_args *cur, t_data *data)
{
	(void)data;
	if (cur->redirections && ft_setup_redirections(cur) == -1)
	{
		ft_malloc_adress(0, FREE_ALL, 0);
		exit(EXIT_FAILURE);
	}
	if (!cur->args || !cur->args[0])
	{
		ft_malloc_adress(0, FREE_ALL, 0);
		exit(EXIT_SUCCESS);
	}
}

int	ft_execute_first_command(t_data *data, t_cmd_args *cur, char **splited_path,
		char **env_arr)
{
	pid_t	pid_child;

	pid_child = 0;
	signal_state(2);
	pid_child = fork();
	if (pid_child < 0)
		return (perror("fork()"), -1);
	if (pid_child == 0)
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		if (dup2(data->to_pipe.pipe_fd[1], STDOUT_FILENO) == -1)
		{
			perror("dup2");
			ft_malloc_adress(0, FREE_ALL, 0);
			exit(EXIT_FAILURE);
		}
		close(data->to_pipe.pipe_fd[1]);
		close(data->to_pipe.pipe_fd[0]);
		ft_check_redir_and_args(cur, data);
		ft_execute_child_command(data, cur, splited_path, env_arr);
	}
	return (0);
}
