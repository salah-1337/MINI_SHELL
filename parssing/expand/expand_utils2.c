
#include "../../includes/minishell.h"

void	ft_handle_simple_token(t_token **tmp)
{
	char	*pur_str;

	pur_str = NULL;
	if (check_quote((*tmp)->value, 42) == 3)
	{
		pur_str = ft_extract_the_input_with_quote_2((*tmp)->value, 0);
		if (!pur_str)
			return ;
		ft_malloc_adress(0, FREE_ONE, (*tmp)->value);
		(*tmp)->value = pur_str;
	}
}

void	ft_handl_exit_status(t_token **tmp, t_procees_id *process)
{
	char	*pur_str;

	(void)process;
	pur_str = ft_itoa(get_status());
	ft_malloc_adress(0, FREE_ONE, ((*tmp)->value));
	(*tmp)->value = pur_str;
	return ;
}

static void	ft_look_split_variable(t_token **tmp, char *pur_str, size_t x)
{
	if (ft_count_args(pur_str) > 1 && (*tmp)->join == 1 && pur_str[x
			- 1] != ' ')
	{
		if (pur_str[0] == ' ')
		{
			(*tmp)->start_space = 1;
			(*tmp)->is_split = 1;
		}
		else
			(*tmp)->is_split = 0;
	}
	else
	{
		if (pur_str[0] == ' ' && pur_str[x - 1] != ' ')
			(*tmp)->start_space = 1;
		else if (pur_str[x - 1] == ' ' && pur_str[0] == ' ')
		{
			(*tmp)->start_space = 1;
			(*tmp)->end_space = 1;
		}
		else if (pur_str[x - 1] == ' ')
			(*tmp)->end_space = 1;
		(*tmp)->is_split = 1;
	}
}

static void	ft_handle_splited_token(t_token **tmp, char *pur_str)
{
	size_t	x;

	if (pur_str[0] == '\0')
		return ;
	x = ft_strlen(pur_str);
	if (ft_count_args(pur_str) > 1 || pur_str[x - 1] == ' ')
	{
		ft_look_split_variable(tmp, pur_str, x);
	}
	else
	{
		if (pur_str[0] == ' ')
			(*tmp)->start_space = 1;
		(*tmp)->is_split = 0;
	}
}

void	ft_handl_envirnement_var(t_token **tmp, t_env *env, t_token *token)
{
	char	*pur_str;
	char	nbr_args;
	char	*str;

	nbr_args = 0;
	pur_str = NULL;
	str = NULL;
	pur_str = ft_expand_var_outside((*tmp)->value, env, 0);
	if (!pur_str)
		return ;
	if (ft_check_is_ambiguous(*tmp, token))
	{
		nbr_args = ft_count_args(pur_str);
		if (nbr_args > 1 || nbr_args == 0)
			(*tmp)->ambiguous = 1;
	}
	ft_handle_splited_token(tmp, pur_str);
	str = remove_extra_spaces(pur_str);
	if (!str)
		return ;
	ft_malloc_adress(0, FREE_ONE, (*tmp)->value);
	(*tmp)->value = str;
}
