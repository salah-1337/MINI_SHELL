
#include "../includes/minishell.h"

static int	is_specail_opperator(char *oppera)
{
	return (ft_strcmp(oppera, "}") == 0 || ft_strcmp(oppera, ";") == 0
		|| ft_strcmp(oppera, ")") == 0);
}

static int	print_syntax_error(t_data *data)
{
	(void)data;
	write(2, "syntax error\n", 13);
	set_status(2);
	return (1);
}

static int	ft_syntax_error_pipe_and_opperatore(t_token *token,
		t_token *first_token, t_data *data)
{
	if (token->type == PIPE || is_specail_opperator(token->value))
	{
		if (token == first_token || token->next == NULL)
			return (print_syntax_error(data));
		if ((token->next && token->next->type == PIPE))
			return (print_syntax_error(data));
	}
	return (0);
}

static int	ft_syntax_error_redirection(t_token *token, t_data *data)
{
	if (is_redirction(token->value))
	{
		if (token->next == NULL || token->join == 1)
			return (print_syntax_error(data));
		if (is_redirction(token->next->value) || token->next->type == PIPE)
			return (print_syntax_error(data));
	}
	return (0);
}

int	check_syntax_error(t_token *token, t_data *data)
{
	t_token	*first_token;

	first_token = token;
	if (!token)
		return (1);
	while (token)
	{
		if (ft_strcmp(token->value, "") == 0)
			return (1);
		if (ft_syntax_error_pipe_and_opperatore(token, first_token, data))
			return (1);
		if (ft_syntax_error_redirection(token, data))
			return (1);
		token = token->next;
	}
	return (0);
}
