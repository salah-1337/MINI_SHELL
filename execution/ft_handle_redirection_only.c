
#include "../includes/minishell.h"

int	ft_handle_redirection_only(t_data *data, t_cmd_args *cur)
{
	(void)data;
	if (ft_setup_redirections(cur) == -1)
	{
		set_status(1);
		return (-1);
	}
	return (1);
}
