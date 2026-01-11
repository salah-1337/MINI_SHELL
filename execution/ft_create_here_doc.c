

#include "../includes/minishell.h"

static int	open_heredoc_file(char *tmp_file_name)
{
	int	fd_here_doc;

	fd_here_doc = open(tmp_file_name, O_RDWR | O_CREAT | O_TRUNC, 0644);
	if (fd_here_doc < 0)
	{
		perror("fd heredoc not opened");
		return (-1);
	}
	return (fd_here_doc);
}

static char	*get_processed_delimiter(char *delimiter)
{
	char	*new_delimiter;

	if (ft_check_have_quote(delimiter))
	{
		new_delimiter = ft_get_new_delimiter(delimiter);
		return (new_delimiter);
	}
	return (delimiter);
}

static int	handle_heredoc_input(t_data *data, int fd, char *delimiter,
		char *new_delimiter)
{
	char	*buff;

	while (1)
	{
		buff = readline("heredoc>");
		if (!buff)
			break ;
		if (ft_strcmp(buff, new_delimiter) == 0)
		{
			free(buff);
			break ;
		}
		if (ft_check_have_quote(delimiter))
			process_quoted_delimiter(fd, buff);
		else
			process_unquoted_delimiter(data, fd, buff);
	}
	return (0);
}

int	ft_create_here_doc(t_data *data, char *tmp_file_name, char *delimiter)
{
	char	*new_delimiter;
	int		fd_here_doc;
	int		result;

	if (!data || !tmp_file_name || !delimiter)
		return (-1);
	new_delimiter = get_processed_delimiter(delimiter);
	fd_here_doc = open_heredoc_file(tmp_file_name);
	if (fd_here_doc < 0)
		return (-1);
	result = handle_heredoc_input(data, fd_here_doc, delimiter, new_delimiter);
	close(fd_here_doc);
	return (result);
}
