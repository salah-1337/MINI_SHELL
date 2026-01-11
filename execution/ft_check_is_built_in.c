

#include "../includes/minishell.h"

int	ft_check_is_built_in(char **args)
{
	if (!args[0])
		return (-1);
	if (ft_strcmp(args[0], "echo") == 0)
		return (ECHO_BUILTIN);
	else if (ft_strcmp(args[0], "pwd") == 0)
		return (PWD_BUILTIN);
	else if (ft_strcmp(args[0], "cd") == 0)
		return (CD_BUILTIN);
	else if (ft_strcmp(args[0], "export") == 0)
		return (EXPORT_BUILTIN);
	else if (ft_strcmp(args[0], "env") == 0)
		return (ENV_BUILTIN);
	else if (ft_strcmp(args[0], "exit") == 0)
		return (EXIT_BUILTIN);
	else if (ft_strcmp(args[0], "unset") == 0)
		return (UNSET_BUILTIN);
	else
		return (NO_BUILTIN);
}

int	ft_get_built_in_cmd(char **args, t_data *data)
{
	if (ft_check_is_built_in(args) == ECHO_BUILTIN)
		return (ft_echo(args));
	else if (ft_check_is_built_in(args) == CD_BUILTIN)
		return (ft_cd(args, &data->to_env, data->cmds->argc));
	else if (ft_check_is_built_in(args) == PWD_BUILTIN)
		return (ft_pwd());
	else if (ft_check_is_built_in(args) == EXPORT_BUILTIN)
		return (ft_export(data, args));
	else if (ft_check_is_built_in(args) == UNSET_BUILTIN)
		return (ft_unset_loop(data, args));
	else if (ft_check_is_built_in(args) == EXIT_BUILTIN)
		return (ft_exit(data, args));
	else if (ft_check_is_built_in(args) == ENV_BUILTIN)
		return (ft_env(&data->to_env));
	else
		return (NO_BUILTIN);
	return (1);
}
