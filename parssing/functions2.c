
#include "../includes/minishell.h"

int	is_redirction(char *str)
{
	if (!ft_strcmp(str, ">>") || !ft_strcmp(str, "<<") || !ft_strcmp(str, ">")
		|| !ft_strcmp(str, "<"))
		return (1);
	return (0);
}

int	is_quote(char c)
{
	return (c == '\"' || c == '\'');
}

int	is_space(char ch)
{
	return (ch == ' ' || ch == '\t' || ch == '\n');
}

int	is_operatore(char c)
{
	return (c == '|' || c == '>' || c == '<');
}

int	ft_check_is_expand(char c)
{
	return (is_alphabet(c) || c == '_' || c == '?');
}
