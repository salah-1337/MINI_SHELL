
#include "../includes/minishell.h"

void	print_error_and_exit(char *cmd, char *msg, int exit_code)
{
	char	*str;

	str = NULL;
	str = ft_strjoin(cmd, msg);
	write(STDERR_FILENO, str, ft_strlen(str));
	ft_malloc_adress(0, FREE_ALL, 0);
	exit(exit_code);
}

void	check_and_execute_file(char *path_cmd, t_cmd_args *cur, char **env_arr,
		t_data *data)
{
	struct stat	file_stat;

	if (stat(path_cmd, &file_stat) != 0)
		return ;
	if (S_ISDIR(file_stat.st_mode))
		data->to_process.flag_check_is_directory = 1;
	if (!S_ISREG(file_stat.st_mode))
		return ;
	if (access(path_cmd, X_OK) != 0)
	{
		if (access(path_cmd, F_OK) == 0)
			data->to_process.flag_check_permission = 1;
		return ;
	}
	execve(path_cmd, cur->args, env_arr);
	perror(cur->args[0]);
	ft_malloc_adress(0, FREE_ALL, 0);
	exit(126);
}

static void	ft_exec_in_curr_dir(char *path_cmd, t_cmd_args *cur, char **env_arr,
		t_data *data)
{
	if (path_cmd)
	{
		check_and_execute_file(path_cmd, cur, env_arr, data);
		ft_malloc_adress(0, FREE_ONE, path_cmd);
	}
}

static void	ft_check_param_valide(t_data *data, t_cmd_args *cur, char **env_arr)
{
	if (!data || !cur || !env_arr || !cur->args || !cur->args[0])
	{
		ft_malloc_adress(0, FREE_ALL, 0);
		exit(EXIT_FAILURE);
	}
}

void	ft_execve_simple(t_data *data, t_cmd_args *cur, char **splited_path,
		char **env_arr)
{
	int		i;
	char	*path_cmd;

	if (cur->args[0][0] == '\0')
		print_error_and_exit(cur->args[0], ": command not found\n", 127);
	ft_check_param_valide(data, cur, env_arr);
	if (!splited_path || !splited_path[0])
	{
		ft_exec_in_curr_dir(ft_join_paths(".", cur->args[0]), cur, env_arr,
			data);
		print_error_and_exit(cur->args[0], ": command not found\n", 127);
	}
	i = 0;
	while (splited_path[i])
	{
		path_cmd = ft_join_paths(splited_path[i], cur->args[0]);
		if (path_cmd)
			check_and_execute_file(path_cmd, cur, env_arr, data);
		i++;
	}
	if (data->to_process.flag_check_is_directory == 1)
		print_error_and_exit(cur->args[0], ": Is a directory\n", 126);
	if (data->to_process.flag_check_permission == 1)
		print_error_and_exit(cur->args[0], ": Permission denied\n", 126);
	print_error_and_exit(cur->args[0], ": command not found\n", 127);
}
