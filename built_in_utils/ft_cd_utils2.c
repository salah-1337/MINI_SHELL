

#include "../includes/minishell.h"

void	ft_clean_cwd_and_new_cwd(char *cwd, char *new_cwd, int is_from_getcwd)
{
	if (cwd)
		ft_malloc_adress(0, FREE_ONE, cwd);
	if (new_cwd)
	{
		if (is_from_getcwd)
			free(new_cwd);
		else
			ft_malloc_adress(0, FREE_ONE, new_cwd);
	}
}

char	*ft_getenv(t_env *env, const char *key)
{
	t_env_var	*tmp;

	if (!env || !key)
		return (NULL);
	tmp = env->head;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

int	update_existing_env_var(t_env_var *tmp, const char *value)
{
	if (tmp->value)
	{
		ft_malloc_adress(0, FREE_ONE, tmp->value);
		tmp->value = NULL;
	}
	if (value)
	{
		tmp->value = ft_strdup(value);
		if (!tmp->value)
			return (0);
	}
	return (1);
}

void	print_cd_error(char *target)
{
	char	*temp;
	char	*str;

	temp = ft_strjoin("cd: ", target);
	if (!temp)
		return ;
	str = ft_strjoin(temp, ": No such file or directory\n");
	ft_malloc_adress(0, FREE_ONE, temp);
	if (!str)
		return ;
	write(STDERR_FILENO, str, ft_strlen(str));
	ft_malloc_adress(0, FREE_ONE, str);
}
