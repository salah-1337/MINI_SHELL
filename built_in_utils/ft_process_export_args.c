

#include "../includes/minishell.h"

void	ft_print_error_export(char *args)
{
	char	*str;

	str = NULL;
	str = ft_strjoin(ft_strjoin("export: `", args),
			": not a valid identifier\n");
	write(2, str, ft_strlen(str));
}

static void	init_export_processing(char **args, int *i, int *success_count,
		int *total_count)
{
	*success_count = 0;
	*total_count = 0;
	if (ft_strcmp(args[0], "export") == 0)
		*i = 1;
	else
		*i = 0;
}

int	ft_process_export_args(t_data *data, char **args)
{
	int	i;
	int	success_count;
	int	total_count;
	int	result;

	init_export_processing(args, &i, &success_count, &total_count);
	while (args[i])
	{
		total_count++;
		result = process_single_export_arg(data, args[i]);
		if (result == 1)
			success_count++;
		else if (result == -1)
		{
			i++;
			continue ;
		}
		i++;
	}
	return (success_count == total_count);
}
