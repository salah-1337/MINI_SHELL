
#include "../../includes/minishell.h"

int	ft_count_args(char *str)
{
	int	flag_word;
	int	i;
	int	counter;

	i = 0;
	flag_word = 0;
	counter = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		if (!is_space(str[i]) && flag_word != 1)
		{
			flag_word = 1;
			counter++;
		}
		else if (is_space(str[i]))
			flag_word = 0;
		i++;
	}
	return (counter);
}

char	*ft_split_string(char *str_s, t_env *env, t_procees_id *process)
{
	size_t		c;
	size_t		j;
	t_n_token	*str;

	str = NULL;
	c = 0;
	while (str_s[c])
	{
		if (str_s[c] == '$' && ft_check_is_expand(str_s[c + 1]))
			ft_new_parsing_expanded_var(str_s, &str, str_s[c + 1], &c);
		else
		{
			j = c;
			ft_split_non_expand_var(str_s, &str, &j, &c);
		}
	}
	return (ft_expand_and_join(str, env, process));
}

static char	*ft_join_space_with_string(char *str, char *s_s)
{
	char	*tmp;
	char	*s_space;
	char	*res;

	s_space = NULL;
	tmp = str;
	s_space = ft_strjoin(str, " ");
	ft_malloc_adress(0, FREE_ONE, tmp);
	if (!s_space)
		return (NULL);
	tmp = s_space;
	res = ft_strjoin(s_space, s_s);
	ft_malloc_adress(0, FREE_ONE, tmp);
	return (res);
}

static char	*ft_join_spliting_string(char **s_string, int c)
{
	char	*res;
	int		i;

	res = ft_strdup(s_string[0]);
	if (!res)
		return (NULL);
	i = 1;
	while (i < c)
	{
		res = ft_join_space_with_string(res, s_string[i]);
		if (!res)
			return (NULL);
		i++;
	}
	return (res);
}

char	*remove_extra_spaces(char *str)
{
	char	**string_split;
	char	*res_str;
	int		count;

	if (!str)
		return (NULL);
	string_split = ft_split(str, ' ');
	if (!string_split)
		return (NULL);
	count = count_nbr_of_string(string_split);
	if (count == 0)
		return (free_tab(string_split), ft_strdup(""));
	res_str = ft_join_spliting_string(string_split, count);
	return (free_tab(string_split), res_str);
}
