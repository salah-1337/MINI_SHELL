
#include "../includes/minishell.h"

static int	is_export_only(char **args)
{
	if (!args || !args[0])
		return (-1);
	return (args[1] == NULL);
}

int	ft_export(t_data *data, char **args)
{
	t_env	*env;

	if (!data || !args)
		return (1);
	env = &(data->to_env);
	if (is_export_only(args) && data->cmds->argc == 1)
	{
		export_display_all(env);
		return (0);
	}
	else
	{
		if (ft_process_export_args(data, args) == 1)
			return (0);
		else
			return (1);
	}
}
