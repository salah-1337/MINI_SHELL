
#include "../../includes/minishell.h"

static void	ft_skip_dollor_next_quote(char *check, size_t *pos, size_t len)
{
	if (*pos + 1 < len && is_quote(check[*pos + 1]))
	{
		(*pos)++;
		return ;
	}
}

void	ft_handle_expand(char *check, t_token **token, size_t *n, int *f_j)
{
	char	*toke_word;
	size_t	j;
	size_t	len;
	size_t	start_pos;

	start_pos = *n;
	len = ft_strlen(check);
	ft_skip_dollor_next_quote(check, n, len);
	ft_hanld_just_expanded_token(check, token, n, f_j);
	if (check[start_pos] == '$' && start_pos == *n)
	{
		j = (*n)++;
		toke_word = ft_add_word_as_token(check, &j, n, 1);
		if (!toke_word)
			return ;
		ft_add_token_back(token, create_token(toke_word, WORD, *f_j));
		ft_malloc_adress(0, FREE_ONE, toke_word);
		*f_j = 1;
	}
}

void	ft_handle_space(char *check, size_t *n, int *f_j)
{
	*f_j = 0;
	while (is_space(check[*n]))
		(*n)++;
}

int	ft_handle_quote(char *check, size_t *n, t_token **token, int *f_j)
{
	char	*val;

	if (check_closed_quote(check + *n) == 0)
		return (0);
	val = ft_extract_the_input_with_quote(check, n);
	if (!val)
		return (0);
	ft_add_token_back(token, create_token(val, QUOTED, *f_j));
	ft_malloc_adress(0, FREE_ONE, val);
	*f_j = 1;
	return (1);
}
