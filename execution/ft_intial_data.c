
#include "../includes/minishell.h"

static void	ft_init_process(t_procees_id *to_process)
{
	if (!to_process)
		return ;
	to_process->cmd_current = 0;
	to_process->total_cmd = 0;
	to_process->pid_last_child = -1;
	to_process->save_in = -1;
	to_process->save_out = -1;
	to_process->flag_check_permission = 0;
	to_process->flag_check_is_directory = 0;
}

static void	ft_init_pipe(t_pipe *pip)
{
	if (!pip)
		return ;
	pip->pipe_fd[0] = -1;
	pip->pipe_fd[1] = -1;
}

void	ft_intial_data(t_data *data)
{
	if (!data)
		return ;
	data->to_tokens = NULL;
	data->token = NULL;
	ft_memset(&data->to_tokens, 0, sizeof(t_n_token));
	ft_init_pipe(&data->to_pipe);
	ft_init_process(&data->to_process);
	ft_memset(&data->to_env, 0, sizeof(t_env));
	data->cmds = NULL;
}
