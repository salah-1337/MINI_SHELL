
#include "../includes/minishell.h"

static void	ft_close_fd(t_pipe_params *param, t_data *data)
{
	close(data->to_pipe.pipe_fd[0]);
	close(data->to_pipe.pipe_fd[1]);
	close(param->input_fd);
}

int	ft_execute_middle_command(t_data *data, t_cmd_args *cur,
		t_pipe_params *params)
{
	pid_t	pid_child;

	signal_state(2);
	pid_child = fork();
	if (pid_child < 0)
		return (perror("Pipe"), -1);
	if (pid_child == 0)
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		if (dup2(params->input_fd, STDIN_FILENO) == -1
			|| dup2(data->to_pipe.pipe_fd[1], STDOUT_FILENO) == -1)
		{
			perror("dup2");
			ft_malloc_adress(0, FREE_ALL, 0);
			exit(EXIT_FAILURE);
		}
		ft_close_fd(params, data);
		ft_check_redir_and_args(cur, data);
		ft_execute_child_command(data, cur, params->splited_path,
			params->env_arr);
	}
	return (0);
}
