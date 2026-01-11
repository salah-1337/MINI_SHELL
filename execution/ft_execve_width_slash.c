
#include "../includes/minishell.h"

void	ft_execve_width_slash(t_data *data, t_cmd_args *cur, char **env_arr)
{
	int			len;
	struct stat	state_mode;

	if (!data || !cur || !env_arr || !cur->args || !cur->args[0])
	{
		ft_malloc_adress(0, FREE_ALL, 0);
		exit(EXIT_FAILURE);
	}
	if (stat(cur->args[0], &state_mode) != 0)
		print_error_and_exit(cur->args[0], ": Permission denied\n", 126);
	len = ft_strlen(cur->args[0]);
	if (cur->args[0][len - 1] == '/')
		print_error_and_exit(cur->args[0], ": Not a directory\n", 126);
	check_and_execute_file(cur->args[0], cur, env_arr, data);
	if (data->to_process.flag_check_is_directory == 1)
		print_error_and_exit(cur->args[0], ": Is a directory\n", 126);
	if (data->to_process.flag_check_permission == 1)
		print_error_and_exit(cur->args[0], ": Permission denied\n", 126);
	print_error_and_exit(cur->args[0], ": No such file or directory\n", 127);
}
