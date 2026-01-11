
#include "../includes/minishell.h"

static void	ft_process_value_with_quotes(char *val_start, char **value)
{
	char	*val_end;
	size_t	val_len;

	val_end = val_start + ft_strlen(val_start);
	if (val_start < val_end)
	{
		if ((*val_start == '\"' && *val_end == '\"'))
		{
			val_start++;
			val_end--;
		}
		else if ((*val_start == '\'' && *val_end == '\''))
		{
			val_start++;
			val_end--;
		}
	}
	val_len = val_end - val_start;
	if (val_len > 0)
		*value = ft_strndup(val_start, val_len);
	else
		*value = ft_strdup("");
}

void	ft_split_env_entry(const char *entry, char **key, char **value)
{
	char	*equals_pos;
	size_t	key_len;

	*key = NULL;
	*value = NULL;
	if (!entry)
		return ;
	equals_pos = ft_strchr(entry, '=');
	if (equals_pos)
	{
		key_len = equals_pos - entry;
		*key = ft_strndup(entry, key_len);
		ft_process_value_with_quotes(equals_pos + 1, value);
	}
	else
		*key = ft_strdup(entry);
}
