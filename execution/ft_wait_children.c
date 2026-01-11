
#include "../includes/minishell.h"

static int	wait_single_child(t_data *data)
{
	int	exit_last_status;
	int	status;

	exit_last_status = 0;
	waitpid(data->to_process.pid_last_child, &status, 0);
	if (WIFEXITED(status))
		exit_last_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		exit_last_status = WTERMSIG(status) + 128;
		if (exit_last_status == 130)
			printf("\n");
		else if (exit_last_status == 131)
			printf("sig quit core dump\n");
	}
	return (exit_last_status);
}

int	ft_wait_children(t_data *data)
{
	int	exit_last_status;

	if (!data)
		return (-1);
	exit_last_status = wait_single_child(data);
	set_status(exit_last_status);
	while (waitpid(-1, NULL, 0) != -1)
		;
	return (get_status());
}
