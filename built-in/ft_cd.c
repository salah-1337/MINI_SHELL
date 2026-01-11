

#include "../includes/minishell.h"

static int	validate_cd_args(char **args, int argc)
{
	if (!args)
		return (0);
	if (argc > 2)
	{
		write(STDERR_FILENO, "cd: too many arguments\n", 23);
		return (0);
	}
	return (1);
}

static char	*ft_get_cwd_from_env(t_env *env, char *key)
{
	char	*pwd_val;

	pwd_val = ft_getenv(env, key);
	if (pwd_val)
		return (ft_strdup(pwd_val));
	else
		return (NULL);
}

int	ft_cd(char **args, t_env *env, int argc)
{
	char	*cwd;
	char	*new_cwd;
	char	*target;
	int		result;
	int		is_from_getcwd;

	is_from_getcwd = 0;
	if (!env || !validate_cd_args(args, argc))
		return (1);
	cwd = ft_get_cwd_from_env(env, "PWD");
	if (handle_cd_target(args, env, cwd) != 0)
		return (1);
	target = get_cd_target(args, env);
	new_cwd = getcwd(NULL, 0);
	is_from_getcwd = 1;
	if (!new_cwd)
	{
		new_cwd = ft_strdup(target);
		is_from_getcwd = 0;
	}
	if (args[1] && ft_strcmp(args[1], "-") == 0 && new_cwd)
		ft_print_cwd(new_cwd);
	result = update_pwd_vars(env, cwd, new_cwd, is_from_getcwd);
	return (result);
}
