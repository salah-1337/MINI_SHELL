
#include "../includes/minishell.h"

void	ft_execute_child_command(t_data *data, t_cmd_args *cur,
		char **splited_path, char **env_arr)
{
	int	exit_status_built_in;

	if (ft_check_is_built_in(cur->args) != -1)
	{
		exit_status_built_in = ft_get_built_in_cmd(cur->args, data);
		ft_malloc_adress(0, FREE_ALL, 0);
		exit(exit_status_built_in);
	}
	if (!cur->args[0])
	{
		ft_malloc_adress(0, FREE_ALL, 0);
		exit(0);
	}
	else if (ft_strchr(cur->args[0], '/'))
		ft_execve_width_slash(data, cur, env_arr);
	else
		ft_execve_simple(data, cur, splited_path, env_arr);
}
