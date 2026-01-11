
#include "../includes/minishell.h"

static void	ft_free_and_exit(int flag)
{
	if (flag == 0)
	{
		ft_malloc_adress(0, FREE_ALL, 0);
		exit(EXIT_FAILURE);
	}
	else
	{
		ft_malloc_adress(0, FREE_ALL, 0);
		exit(EXIT_SUCCESS);
	}
}

static int	ft_excute_commands(t_data *data, t_cmd_args *cur,
		char **splited_path, char **env_arr)
{
	signal_state(2);
	data->to_process.pid_last_child = fork();
	if (data->to_process.pid_last_child < 0)
		return (perror("fork()"), set_status(1), -1);
	if (data->to_process.pid_last_child == 0)
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		if (cur->redirections && ft_setup_redirections(cur) == -1)
			ft_free_and_exit(0);
		if (!cur->args[0])
			ft_free_and_exit(1);
		else if (ft_strchr(cur->args[0], '/'))
			ft_execve_width_slash(data, cur, env_arr);
		else
			ft_execve_simple(data, cur, splited_path, env_arr);
	}
	else
		ft_wait_children(data);
	return (0);
}

static int	ft_excute_built_in_cmd(t_data *data, t_cmd_args *cur)
{
	int	exit_status;

	data->to_process.save_out = dup(1);
	data->to_process.save_in = dup(0);
	if (cur->redirections && ft_setup_redirections(cur) == -1)
	{
		set_status(1);
		ft_close_saved_std(data);
		return (get_status());
	}
	exit_status = ft_get_built_in_cmd(cur->args, data);
	set_status(exit_status);
	ft_close_saved_std(data);
	return (get_status());
}

int	ft_run_one_cmd(t_data *data, t_cmd_args *cur, char **splited_path,
		char **env_arr)
{
	if (!data || !cur->args)
		return (-1);
	if (ft_check_is_built_in(cur->args) != -1)
		return (ft_excute_built_in_cmd(data, cur));
	else
		return (ft_excute_commands(data, cur, splited_path, env_arr));
}
