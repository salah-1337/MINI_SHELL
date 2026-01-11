
#include "../includes/minishell.h"

int	signal_state(int state)
{
	static int	value;

	if (state != -1)
		value = state;
	return (value);
}

void	handler(int sig)
{
	(void)sig;
	if (signal_state(-1) == 0)
	{
		printf("\n");
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
		set_status(130);
	}
	if (signal_state(-1) == 1)
	{
		write(STDOUT_FILENO, "\n", 1);
		ft_malloc_adress(0, FREE_ALL, 0);
		exit(130);
	}
}

void	handel_signals(void)
{
	signal(SIGINT, handler);
	signal(SIGQUIT, SIG_IGN);
}
