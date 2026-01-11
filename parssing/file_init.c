
#include "../includes/minishell.h"

int	*init_status(void)
{
	static int	exit_status = 0;

	return (&exit_status);
}

int	get_status(void)
{
	return (*init_status());
}

void	set_status(int val)
{
	int	*status;

	status = init_status();
	*status = val;
}

void	ft_init_data_and_env(t_data *data, int ac, char **av, char **envp)
{
	(void)ac;
	(void)av;
	init_status();
	ft_intial_data(data);
	init_env_list(&(data->to_env), envp);
}
