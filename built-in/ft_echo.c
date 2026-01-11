

#include "../includes/minishell.h"

static void	ft_print_args_echo(int *i, char **args)
{
	int	j;

	while (args[*i])
	{
		j = 0;
		while (args[*i][j])
		{
			write(STDOUT_FILENO, &args[*i][j], 1);
			j++;
		}
		if (args[(*i) + 1])
			write(1, " ", 1);
		(*i)++;
	}
}

static int	ft_check_new_line(char **args)
{
	int	i;
	int	j;

	i = 0;
	if (ft_strcmp(args[i], "echo") == 0)
		i++;
	while (args[i] && args[i][0] == '-' && args[i][1] == 'n')
	{
		j = 2;
		while (args[i][j] == 'n')
			j++;
		if (args[i][j] != '\0')
			break ;
		i++;
	}
	return (i);
}

int	ft_echo(char **args)
{
	int	i;
	int	newline;

	if (!args)
		return (0);
	i = ft_check_new_line(args);
	newline = 1;
	if (i > 1)
		newline = 0;
	ft_print_args_echo(&i, args);
	if (newline)
		printf("\n");
	return (0);
}
