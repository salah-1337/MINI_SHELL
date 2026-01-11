
#include "../includes/minishell.h"

static int	count_env_vars(t_env *env)
{
	t_env_var	*tmp;
	int			count;

	count = 0;
	tmp = env->head;
	while (tmp)
	{
		count++;
		tmp = tmp->next;
	}
	return (count);
}

static t_env_var	**env_to_array(t_env *env, int count)
{
	t_env_var	**array;
	t_env_var	*tmp;
	int			i;

	array = ft_malloc_adress(sizeof(t_env_var *) * count, ALLOCATE, 0);
	i = 0;
	tmp = env->head;
	while (i < count && tmp)
	{
		array[i] = tmp;
		tmp = tmp->next;
		i++;
	}
	return (array);
}

static void	print_export_format(t_env_var **array, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		if (ft_strcmp(array[i]->key, "_") == 0)
		{
			i++;
			continue ;
		}
		if (array[i]->value)
			printf("declare -x %s=\"%s\"\n", array[i]->key, array[i]->value);
		else
			printf("declare -x %s\n", array[i]->key);
		i++;
	}
}

static void	sort_env_array(t_env_var **array, int count)
{
	int			i;
	int			j;
	t_env_var	*tmp;

	i = 0;
	while (i < count - 1)
	{
		j = 0;
		while (j < count - i - 1)
		{
			if (ft_strcmp(array[j]->key, array[j + 1]->key) > 0)
			{
				tmp = array[j];
				array[j] = array[j + 1];
				array[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}

void	export_display_all(t_env *env)
{
	t_env_var	**array;
	int			count;

	count = count_env_vars(env);
	if (count == 0)
		return ;
	array = env_to_array(env, count);
	if (!array)
	{
		write(2, "bash: export: memory allocation failed\n", 39);
		return ;
	}
	sort_env_array(array, count);
	print_export_format(array, count);
	ft_malloc_adress(0, FREE_ONE, array);
}
