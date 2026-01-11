
#include "../../includes/minishell.h"

char	*ft_expand_and_join(t_n_token *str, t_env *env, t_procees_id *process)
{
	char		*pure;
	t_n_token	*tmps;
	char		*st;

	pure = ft_strdup("");
	tmps = str;
	while (tmps)
	{
		if (ft_strcmp(tmps->content, "$?") == 0)
			ft_handl_question_mark(&tmps, process);
		else if (tmps->n_type == 1)
		{
			st = ft_expand_var_outside(tmps->content, env, 1);
			if (!st)
				return ("");
			ft_malloc_adress(0, FREE_ONE, tmps->content);
			tmps->content = st;
		}
		pure = ft_strjoin(pure, tmps->content);
		tmps = tmps->next;
	}
	return (pure);
}

int	count_nbr_of_string(char **s)
{
	int	counter;

	counter = 0;
	while (s[counter])
		counter++;
	return (counter);
}

void	free_tab(char **s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		ft_malloc_adress(0, FREE_ONE, s[i]);
		i++;
	}
	ft_malloc_adress(0, FREE_ONE, s);
}

void	ft_new_parsing_expanded_var(char *str, t_n_token **head, char ch,
		size_t *c)
{
	char	*ext_str;

	if (ch == '?')
	{
		ext_str = ft_substr(str, *c, 2);
		(*c) += 2;
	}
	else
		ext_str = extract_variable_name_with_dollar(str, c, 0);
	ft_add_new_token_back(head, create_new_token(ext_str, 1, 0));
	if (!ext_str)
		return ;
	return ;
}

void	ft_split_non_expand_var(char *str, t_n_token **head, size_t *j,
		size_t *c)
{
	char	*ext_str;

	ext_str = ft_add_word_as_string(str, j, c);
	if (ext_str)
		ft_add_new_token_back(head, create_new_token(ext_str, 0, 0));
	return ;
}
