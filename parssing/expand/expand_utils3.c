
#include "../../includes/minishell.h"

int	ft_check_is_dollar_inside_quote(char *ptr)
{
	int	i;
	int	c;

	c = 0;
	i = 0;
	if (!ptr)
		return (0);
	while (ptr[i] != '\0')
	{
		if (ptr[i] == '$')
			c++;
		i++;
	}
	return (c);
}

int	check_quote(char *str, int x)
{
	while (*str)
	{
		if (x == 1)
		{
			if (*str == '\'')
				return (1);
			else if (*str == '"')
				return (2);
		}
		if (x == 42)
		{
			if (*str == '\'' || *str == '"')
				return (3);
		}
		str++;
	}
	return (0);
}

char	*ft_expand_var_outside(char *var, t_env *env, int sqk_dolar)
{
	t_env_var	*head_var;

	head_var = env->head;
	if (sqk_dolar == 0)
	{
		var = var + 1;
	}
	while (head_var)
	{	
		if (ft_strcmp(var, head_var->key) == 0)
		{
			if (!head_var->value)
				return (ft_strdup(""));
			else
				return (ft_strdup(head_var->value));
		}
		head_var = head_var->next;
	}
	return (ft_strdup(""));
}

char	*ft_add_word_as_string(char *toke, size_t *x, size_t *n)
{
	char	*tmp;

	while (toke[*n])
	{
		if (toke[*n] == '$' && ft_check_is_expand(toke[*n + 1]))
		{
			break ;
		}
		(*n)++;
	}
	tmp = ft_substr(toke, *x, *n - *x);
	if (!tmp)
		return (NULL);
	return (tmp);
}

void	ft_handl_question_mark(t_n_token **tmps, t_procees_id *process)
{
	char	*e_s;

	(void)process;
	e_s = ft_itoa(get_status());
	ft_malloc_adress(0, FREE_ONE, (*tmps)->content);
	(*tmps)->content = e_s;
}
