
#include "../includes/minishell.h"

int	ft_open_pipes(t_data *data)
{
	if (pipe(data->to_pipe.pipe_fd) == -1)
	{
		perror("pipe");
		return (-1);
	}
	return (0);
}
