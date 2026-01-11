
#include "../../includes/minishell.h"

int	ft_check_is_ambiguous(t_token *cur_toke, t_token *token)
{
	t_token	*tmp_toke;
	t_token	*prevous_token;

	tmp_toke = token;
	prevous_token = NULL;
	while (tmp_toke && tmp_toke != cur_toke)
	{
		prevous_token = tmp_toke;
		tmp_toke = tmp_toke->next;
	}
	if (prevous_token && (prevous_token->type == IN
			|| prevous_token->type == OUT || prevous_token->type == APP))
		return (1);
	return (0);
}

static void	ft_put_each_str_into_token(t_token **tmp, t_n_token **new_token,
		t_v v, int is_ambiguous)
{
	char	*str;
	char	*join_str;

	if ((*tmp)->next && !v.str[v.i + 1] && (*tmp)->next->join == 1
		&& (*tmp)->end_space == 0)
	{
		join_str = ft_strdup(v.str[v.i]);
		while ((*tmp)->next && (*tmp)->next->join == 1)
		{
			(*tmp) = (*tmp)->next;
			str = ft_join_and_replace_string(join_str, (*tmp)->value);
			join_str = str;
		}
		ft_add_new_token_back(new_token, create_new_token(join_str,
				(*tmp)->type, is_ambiguous));
		ft_malloc_adress(0, FREE_ONE, join_str);
	}
	else
	{
		ft_add_new_token_back(new_token, create_new_token(v.str[v.i],
				(*tmp)->type, is_ambiguous));
	}
}

static void	ft_init_v(t_v *v)
{
	v->i = 0;
	v->str = NULL;
}

void	ft_split_and_join_expanded_var(t_token **tmp, t_n_token **new_token,
		int is_ambiguous)
{
	t_v	v;

	ft_init_v(&v);
	v.str = ft_split((*tmp)->value, ' ');
	while (v.str[v.i])
	{
		ft_put_each_str_into_token(tmp, new_token, v, is_ambiguous);
		v.i++;
	}
	free_tab(v.str);
}
