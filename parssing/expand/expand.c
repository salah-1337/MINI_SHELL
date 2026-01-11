
#include "../../includes/minishell.h"

static void	ft_handle_simple_variable(t_token **tmp, t_env *env,
		t_procees_id *process, t_token *token)
{
	if (ft_strcmp((*tmp)->value, "$?") == 0)
	{
		ft_handl_exit_status(tmp, process);
		return ;
	}
	ft_handl_envirnement_var(tmp, env, token);
	return ;
}

static void	ft_handle_quoted_variable(t_token **token, t_env *env,
		t_procees_id *process)
{
	char	*pur_str;
	char	*expand_string;

	if (check_quote((*token)->value, 1) == 2)
	{
		pur_str = ft_extract_the_input_with_quote_2((*token)->value, 0);
		if (!pur_str)
			return ;
		expand_string = ft_split_string(pur_str, env, process);
		if (!expand_string)
			return ;
		ft_malloc_adress(0, FREE_ONE, (*token)->value);
		(*token)->value = expand_string;
	}
	else if (check_quote((*token)->value, 1) == 1)
	{
		pur_str = ft_extract_the_input_with_quote_2((*token)->value, 0);
		if (!pur_str)
			return ;
		ft_malloc_adress(0, FREE_ONE, (*token)->value);
		(*token)->value = pur_str;
	}
}

void	ft_expand(t_token *token, t_env *env, t_procees_id *process)
{
	t_token	*tmp;

	tmp = token;
	while (tmp)
	{
		if (tmp->type == HERDOC)
		{
			tmp = tmp->next;
			while (tmp && tmp->delimiter == 8)
				tmp = tmp->next;
			continue ;
		}
		else if (tmp->type == 9 && tmp->delimiter == 0
			&& ft_check_is_dollar_inside_quote(tmp->value))
			ft_handle_quoted_variable(&tmp, env, process);
		else if (tmp->type == 6 && tmp->delimiter == 0)
			ft_handle_simple_variable(&tmp, env, process, token);
		else
			ft_handle_simple_token(&tmp);
		tmp = tmp->next;
	}
}
