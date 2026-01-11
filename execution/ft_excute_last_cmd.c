

#include "../includes/minishell.h"

int	ft_execute_last_command(t_data *data, t_cmd_args *cur,
		t_pipe_params *params)
{
	signal_state(2);
	data->to_process.pid_last_child = fork();
	if (data->to_process.pid_last_child < 0)
	{
		perror("fork()");
		return (set_status(1), -1);
	}
	if (data->to_process.pid_last_child == 0)
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		if (dup2(params->input_fd, STDIN_FILENO) == -1)
		{
			perror("dup2");
			ft_malloc_adress(0, FREE_ALL, 0);
			exit(EXIT_FAILURE);
		}
		close(params->input_fd);
		ft_check_redir_and_args(cur, data);
		ft_execute_child_command(data, cur, params->splited_path,
			params->env_arr);
	}
	return (0);
}
