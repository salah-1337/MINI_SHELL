
#include "../includes/minishell.h"

static int	is_saperator(char c, char *sep)
{
	int	i;

	i = 0;
	while (sep[i])
	{
		if (c == sep[i])
			return (1);
		i++;
	}
	return (0);
}

static int	count_words(char *str, char *sep)
{
	int	i;
	int	w_count;
	int	state;

	if (str == NULL)
		return (0);
	i = 0;
	w_count = 0;
	state = 0;
	while (str[i])
	{
		if (!is_saperator(str[i], sep))
		{
			if (!state)
				w_count++;
			state = 1;
			i++;
		}
		else
		{
			state = 0;
			i++;
		}
	}
	return (w_count);
}

static char	*ft_malloc(int len)
{
	char	*word;

	word = ft_malloc_adress(len + 1, ALLOCATE, 0);
	return (word);
}

static char	*ft_strdup_w(char *str, int *index, char *sep)
{
	char	*word;
	int		len;
	int		i;

	i = *index;
	len = 0;
	while (str[i] && !is_saperator(str[i++], sep))
		len++;
	word = ft_malloc(len);
	if (!word)
		return (NULL);
	i = 0;
	while (str[*index])
	{
		if (!is_saperator(str[*index], sep))
		{
			word[i++] = str[*index];
			(*index)++;
		}
		else
			break ;
	}
	word[len] = '\0';
	return (word);
}

char	**split_cmd(char *str, char *sep)
{
	char	**arr_str;
	int		i;
	int		words;
	int		w_i;

	if (!str)
		return (NULL);
	i = 0;
	w_i = 0;
	words = count_words(str, sep);
	arr_str = ft_malloc_adress(((words + 1) * sizeof(char *)), ALLOCATE, 0);
	if (!arr_str)
		return (NULL);
	while (w_i < words)
	{
		while (is_saperator(str[i], sep) && str[i])
			if (!str[i++])
				break ;
		arr_str[w_i] = ft_strdup_w(str, &i, sep);
		w_i++;
	}
	arr_str[words] = 0;
	return (arr_str);
}
