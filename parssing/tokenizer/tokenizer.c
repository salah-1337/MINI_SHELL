
#include "../../includes/minishell.h"

static void	init_struct(t_varible *var)
{
	var->n = 0;
	var->len = 0;
	var->f_j = 0;
}

static void	ft_handle_word(char *check, t_token **token, t_varible *var)
{
	char	*toke_word;

	var->j = var->n;
	toke_word = ft_add_word_as_token(check, &var->j, &var->n, 1);
	if (!toke_word)
		return ;
	ft_add_token_back(token, create_token(toke_word, WORD, var->f_j));
	ft_malloc_adress(0, FREE_ONE, toke_word);
	var->j = var->n;
	var->f_j = 1;
}

static int	ft_processing_tokens(char *check, t_token **token, t_varible *var)
{
	if (is_space(check[var->n]))
		ft_handle_space(check, &var->n, &var->f_j);
	else if (check[var->n] == '$')
		ft_handle_expand(check, token, &var->n, &var->f_j);
	else if (is_operatore(check[var->n]) != 0)
	{
		ft_add_operatore(check, &var->n, token);
		var->f_j = 0;
	}
	else if (is_quote(check[var->n]))
	{
		if (ft_handle_quote(check, &var->n, token, &var->f_j) == 0)
			return (-1);
	}
	else
		ft_handle_word(check, token, var);
	return (0);
}

int	ft_tokenizing_the_input(char *check, t_token **token)
{
	t_varible	var;

	init_struct(&var);
	if (!check)
		return (1);
	var.len = ft_strlen(check);
	while (var.n < var.len && check[var.n])
	{
		if (ft_processing_tokens(check, token, &var) == -1)
			return (1);
	}
	return (0);
}
