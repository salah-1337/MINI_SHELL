
#include "../includes/minishell.h"

static void	ft_move_into_next_word_with_dollar_stop(char *toke, size_t *n)
{
	while (toke[*n] && !is_space(toke[*n]) && !is_operatore(toke[*n])
		&& !is_quote(toke[*n]) && toke[*n] != '$')
		(*n)++;
}

char	*ft_add_word_as_token(char *toke, size_t *x, size_t *n, int c)
{
	char	*tmp;

	if (c == 1)
		ft_move_into_next_word_with_dollar_stop(toke, n);
	tmp = ft_substr(toke, *x, *n - *x);
	if (!tmp)
		return (NULL);
	return (tmp);
}

char	*ft_extract_the_input_with_quote(const char *str, size_t *i)
{
	char	quote;
	char	*extract_string;
	int		begin_str;

	quote = str[*i];
	begin_str = *i;
	(*i)++;
	while (str[*i] && str[*i] != quote)
		(*i)++;
	if (str[*i] == quote)
		(*i)++;
	extract_string = ft_substr(str, begin_str, *i - begin_str);
	return (extract_string);
}

char	*ft_extract_the_input_with_quote_2(char *my_promt, int i)
{
	char	char_quote;
	int		start_str;
	int		lenght;
	char	*result;

	char_quote = my_promt[i];
	start_str = ++i;
	lenght = 0;
	if (!my_promt)
		return (NULL);
	while (my_promt[i] && my_promt[i] != char_quote)
	{
		i++;
		lenght++;
	}
	result = ft_malloc_adress(lenght + 1, ALLOCATE, 0);
	ft_strncpy(result, &my_promt[start_str], lenght);
	result[lenght] = '\0';
	return (result);
}
