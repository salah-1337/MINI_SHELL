
#include "../includes/minishell.h"

static int	return_input_output(int save_in, int save_out)
{
	if (dup2(save_in, STDIN_FILENO) == -1)
		return (perror("dup2"), -1);
	if (dup2(save_out, STDOUT_FILENO) == -1)
		return (perror("dup2"), -1);
	close(save_in);
	close(save_out);
	return (0);
}

static int	ft_handle_redirection_only_cmd(t_data *data, t_cmd_args *cur)
{
	int	save_in;
	int	save_out;

	save_in = dup(0);
	save_out = dup(1);
	if (save_in == -1 || save_out == -1)
		return (-1);
	if (ft_handle_redirection_only(data, cur) == -1)
	{
		if (return_input_output(save_in, save_out) != 0)
			return (-1);
		return (-1);
	}
	if (return_input_output(save_in, save_out) != 0)
		return (-1);
	return (0);
}

static int	ft_execute_single_cmd(t_data *data, char **path)
{
	t_cmd_args	*cur;
	char		**env_arr;

	env_arr = ft_get_env_in_arr(data->to_env.head);
	cur = data->cmds;
	if (cur->args == NULL && cur->redirections)
		return (ft_handle_redirection_only_cmd(data, cur));
	else
		return (ft_run_one_cmd(data, cur, path, env_arr));
}

static int	ft_prepare_execution(t_data *data, char ***path)
{
	data->to_process.cmd_current = 1;
	*path = ft_get_path_for_execution(data);
	if (!*path)
		return (write(STDERR_FILENO, "Path\n", 5), -1);
	if (ft_does_i_have_heredoc(data->cmds) && ft_open_all_heredoc(data) != 0)
		return (-1);
	return (0);
}

int	ft_cmd_execution(t_data *data)
{
	char	**path;

	if (ft_prepare_execution(data, &path) != 0)
		return (-1);
	if (data->to_process.total_cmd == 1 || data->to_process.total_cmd == 0)
		return (ft_execute_single_cmd(data, path));
	else
	{
		ft_execute_multi_pipe(data, data->cmds, path,
			ft_get_env_in_arr(data->to_env.head));
		return (ft_wait_children(data));
	}
}
