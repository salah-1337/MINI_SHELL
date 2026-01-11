
#include "../includes/minishell.h"

void	ft_close_saved_std(t_data *data)
{
	if (dup2(data->to_process.save_out, 1) == -1
		|| dup2(data->to_process.save_in, 0) == -1)
	{
		ft_malloc_adress(0, FREE_ALL, 0);
		exit(EXIT_FAILURE);
	}
	close(data->to_process.save_out);
	close(data->to_process.save_in);
}
