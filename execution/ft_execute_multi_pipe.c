
#include "../includes/minishell.h"

static int	ft_handle_first_command(t_data *data, t_cmd_args *current_cmd,
		t_pipe_params *params)
{
	if (ft_open_pipes(data) == -1)
		return (-1);
	params->input_fd = data->to_pipe.pipe_fd[0];
	ft_execute_first_command(data, current_cmd, params->splited_path,
		params->env_arr);
	close(data->to_pipe.pipe_fd[1]);
	return (0);
}

static int	ft_handle_last_command(t_data *data, t_cmd_args *current_cmd,
		t_pipe_params *params)
{
	ft_execute_last_command(data, current_cmd, params);
	close(params->input_fd);
	return (0);
}

static int	ft_handle_middle_command(t_data *data, t_cmd_args *current_cmd,
		t_pipe_params *params)
{
	if (ft_open_pipes(data) == -1)
		return (-1);
	ft_execute_middle_command(data, current_cmd, params);
	close(params->input_fd);
	close(data->to_pipe.pipe_fd[1]);
	params->input_fd = data->to_pipe.pipe_fd[0];
	return (0);
}

static int	ft_process_multiple_command(t_data *data, t_cmd_args *current_cmd,
		t_pipe_params *params)
{
	data->to_process.cmd_current = params->cmd_index + 1;
	if (params->cmd_index == 0)
		return (ft_handle_first_command(data, current_cmd, params));
	else if (params->cmd_index == data->to_process.total_cmd - 1)
		return (ft_handle_last_command(data, current_cmd, params));
	else
		return (ft_handle_middle_command(data, current_cmd, params));
}

void	ft_execute_multi_pipe(t_data *data, t_cmd_args *commands,
		char **splited_path, char **env_arr)
{
	int				i;
	t_cmd_args		*current_cmd;
	t_pipe_params	params;

	if (!env_arr || !splited_path || !data || !commands)
		return ;
	i = 0;
	current_cmd = commands;
	params.splited_path = splited_path;
	params.env_arr = env_arr;
	params.input_fd = -1;
	while (i < data->to_process.total_cmd && current_cmd)
	{
		params.cmd_index = i;
		if (ft_process_multiple_command(data, current_cmd, &params) == -1)
			return ;
		current_cmd = current_cmd->next;
		i++;
	}
}
