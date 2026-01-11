
#include "../includes/minishell.h"

bool	ft_is_token_word(int token_type)
{
	return (token_type == WORD || token_type == EXPAND || token_type == QUOTED);
}
