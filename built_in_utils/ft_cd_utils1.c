
#include "../includes/minishell.h"

static int	ft_update_env(t_env *env, const char *key, const char *value)
{
	t_env_var	*tmp;

	if (!env || !key)
		return (0);
	tmp = env->head;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0)
			return (update_existing_env_var(tmp, value));
		tmp = tmp->next;
	}
	return (0);
}

int	update_pwd_vars(t_env *env, char *cwd, char *new_cwd, int is_from_getcwd)
{
	int	result;

	result = 0;
	if (ft_update_env(env, "OLDPWD", cwd) == 0)
		result = 1;
	if (ft_update_env(env, "PWD", new_cwd) == 0)
		result = 1;
	ft_clean_cwd_and_new_cwd(cwd, new_cwd, is_from_getcwd);
	return (result);
}

void	ft_print_cwd(char *new_cwd)
{
	char	*str;

	str = ft_strjoin(new_cwd, "\n");
	write(2, str, ft_strlen(str));
	ft_malloc_adress(0, FREE_ONE, str);
}

char	*get_cd_target(char **args, t_env *env)
{
	char	*oldpwd;

	if (args[1] && ft_strcmp(args[1], "-") == 0)
	{
		oldpwd = ft_getenv(env, "OLDPWD");
		if (!oldpwd)
		{
			write(STDERR_FILENO, "cd: OLDPWD not set\n", 20);
			return (NULL);
		}
		return (oldpwd);
	}
	if (!args[1])
	{
		oldpwd = ft_getenv(env, "HOME");
		if (!oldpwd)
		{
			write(STDERR_FILENO, "cd: HOME not set\n", 17);
			return (NULL);
		}
		return (oldpwd);
	}
	return (args[1]);
}

int	handle_cd_target(char **args, t_env *env, char *cwd)
{
	char	*target;

	(void)cwd;
	target = get_cd_target(args, env);
	if (!target)
		return (1);
	if (chdir(target) != 0)
	{
		print_cd_error(target);
		return (1);
	}
	return (0);
}
