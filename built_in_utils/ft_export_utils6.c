

#include "../includes/minishell.h"

static void	ft_print_error_message(char *var_name, char *message)
{
	char	*str;

	str = ft_strjoin(ft_strjoin("export: `", var_name), message);
	write(2, str, ft_strlen(str));
	ft_malloc_adress(0, FREE_ONE, str);
}

static int	ft_check_dash_option(char *var_name)
{
	char	*str;

	if (var_name[0] != '-')
		return (0);
	if (var_name[1] == '-' && var_name[2] == '\0')
		write(2, "export: --: invalid option\n", 27);
	else
	{
		str = ft_strjoin(ft_strjoin("export: -", &var_name[1]),
				": invalid option\n");
		write(2, str, ft_strlen(str));
		ft_malloc_adress(0, FREE_ONE, str);
	}
	return (-1);
}

static int	ft_check_first_char(char *var_name)
{
	if (ft_isdigit(var_name[0]))
	{
		ft_print_error_message(var_name, "': not a valid identifier\n");
		return (-1);
	}
	if (!is_alphabet(var_name[0]) && var_name[0] != '_')
	{
		ft_print_error_message(var_name, "': not a valid identifier\n");
		return (-1);
	}
	return (0);
}

static int	ft_check_remaining_chars(char *var_name)
{
	int	i;

	i = 1;
	while (var_name[i])
	{
		if (!ft_isalnum(var_name[i]) && var_name[i] != '_')
		{
			ft_print_error_message(var_name, "': not a valid identifier\n");
			return (-1);
		}
		i++;
	}
	return (0);
}

int	ft_check_variable_is_valid(char *var_name)
{
	if (!var_name || !*var_name)
		return (-1);
	if (ft_check_dash_option(var_name) == -1)
		return (-1);
	if (ft_check_first_char(var_name) == -1)
		return (-1);
	if (ft_check_remaining_chars(var_name) == -1)
		return (-1);
	return (0);
}
