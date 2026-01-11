
#include "../includes/minishell.h"

static void	write_line_to_fd(int fd, char *content)
{
	write(fd, content, ft_strlen(content));
	write(fd, "\n", 1);
}

void	process_quoted_delimiter(int fd, char *buff)
{
	write_line_to_fd(fd, buff);
	free(buff);
}

void	process_unquoted_delimiter(t_data *data, int fd, char *buff)
{
	char	*new_buff;

	new_buff = ft_expand_dollar_heredoc(data, buff);
	if (new_buff)
	{
		write_line_to_fd(fd, new_buff);
		ft_malloc_adress(0, FREE_ONE, new_buff);
	}
	else
		write_line_to_fd(fd, buff);
	free(buff);
}
