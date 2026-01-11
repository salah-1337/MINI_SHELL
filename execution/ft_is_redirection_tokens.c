
#include "../includes/minishell.h"

bool	ft_is_redirection_tokens(int token_type)
{
	return (token_type == HERDOC || token_type == IN || token_type == OUT
		|| token_type == APP);
}
