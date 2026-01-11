
#include "../../includes/minishell.h"

void	ft_add_operatore(char *tok, size_t *index, t_token **token)
{
	if (tok[*index] == '>' && tok[*index + 1] == '>')
	{
		ft_add_token_back(token, create_token(">>", APP, 0));
		*index += 2;
	}
	else if (tok[*index] == '<' && tok[*index + 1] == '<')
	{
		ft_add_token_back(token, create_token("<<", HERDOC, 0));
		*index += 2;
	}
	else if (tok[*index] == '|')
	{
		ft_add_token_back(token, create_token("|", PIPE, 0));
		(*index)++;
	}
	else if (tok[*index] == '>')
	{
		ft_add_token_back(token, create_token(">", OUT, 0));
		(*index)++;
	}
	else if (tok[*index] == '<')
	{
		ft_add_token_back(token, create_token("<", IN, 0));
		(*index)++;
	}
}

char	*ft_bring_var_nam_with_dollar(char *string, size_t *n)
{
	char	*var_name;
	size_t	start_pos;
	size_t	end_pos;

	var_name = NULL;
	start_pos = *n;
	end_pos = start_pos + 1;
	if (string[end_pos] == '?')
		end_pos++;
	else
	{
		while (string[end_pos] && (is_alphabet(string[end_pos])
				|| string[end_pos] == '_' || (end_pos > start_pos + 1
					&& is_digit(string[end_pos]))))
		{
			end_pos++;
		}
	}
	var_name = ft_substr(string, start_pos, end_pos - start_pos);
	if (!var_name)
		return (NULL);
	*n = end_pos;
	return (var_name);
}

char	*ft_bring_var_name_without_dollar(char *string, size_t *n)
{
	char	*var_name;
	size_t	start_pos;
	size_t	end_pos;

	var_name = NULL;
	start_pos = *n + 1;
	end_pos = start_pos;
	while (string[end_pos] && (is_alphabet(string[end_pos])
			|| string[end_pos] == '_' || (end_pos > start_pos + 1
				&& is_digit(string[end_pos]))))
	{
		end_pos++;
	}
	var_name = ft_substr(string, start_pos, end_pos - start_pos);
	if (!var_name)
		return (NULL);
	*n = end_pos;
	return (var_name);
}

char	*extract_variable_name_with_dollar(char *check, size_t *n,
		int with_dollar)
{
	char	*var_name;

	if (check[*n] != '$')
		return (NULL);
	if (with_dollar != 0)
		var_name = ft_bring_var_nam_with_dollar(check, n);
	else
		var_name = ft_bring_var_name_without_dollar(check, n);
	return (var_name);
}

void	ft_hanld_just_expanded_token(char *check, t_token **token, size_t *pos,
		int *f_j)
{
	char	*var;
	size_t	len;

	var = NULL;
	len = ft_strlen(check);
	while ((*pos + 1) < len && ft_check_is_expand(check[*pos + 1]))
	{
		var = extract_variable_name_with_dollar(check, pos, 1);
		if (!var)
			return ;
		ft_add_token_back(token, create_token(var, EXPAND, *f_j));
		ft_malloc_adress(0, FREE_ONE, var);
		*f_j = 1;
	}
	return ;
}
