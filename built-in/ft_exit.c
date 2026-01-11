
#include "../includes/minishell.h"

static int	ft_count_args_exit(char **args)
{
	int	i;

	i = 1;
	while (args[i])
		i++;
	return (i);
}

static void	numeric_argument_required(t_data *data, char *str)
{
	str = ft_strjoin(ft_strjoin("exit\n", str),
			": numeric argument required\n");
	write(2, str, ft_strlen(str));
	ft_malloc_adress(0, FREE_ALL, 0);
	ft_close_saved_std(data);
	exit(2);
}

static void	ft_clean_exit(t_data *data, int exit_status)
{
	(void)data;
	set_status(exit_status);
	write(2, "exit\n", 5);
	ft_malloc_adress(0, FREE_ALL, 0);
	ft_close_saved_std(data);
	exit(get_status());
}

static void	ft_handle_overflow(t_data *data, char *str, int flag)
{
	if (flag != 0)
	{
		str = ft_strjoin(ft_strjoin("exit\n", str),
				": numeric argument required\n");
		write(2, str, ft_strlen(str));
		ft_malloc_adress(0, FREE_ALL, 0);
		ft_close_saved_std(data);
		exit(2);
	}
}

int	ft_exit(t_data *data, char **args)
{
	unsigned char	exit_param;
	int				flag;

	flag = 0;
	if (args && args[0] && args[1] == NULL)
	{
		write(2, "exit\n", 5);
		ft_malloc_adress(0, FREE_ALL, 0);
		ft_close_saved_std(data);
		exit(get_status());
	}
	if (ft_is_num_only(args[1]))
	{
		if ((ft_count_args_exit(args) - 1) > 1)
			return (write(2, "exit\nexit: too many arguments\n", 30),
				set_status(1), 1);
	}
	else if (ft_is_num_only(args[1]) == false)
		numeric_argument_required(data, args[1]);
	exit_param = ft_atoi(args[1], &flag);
	ft_handle_overflow(data, args[1], flag);
	return (ft_clean_exit(data, (int)exit_param), 0);
}
