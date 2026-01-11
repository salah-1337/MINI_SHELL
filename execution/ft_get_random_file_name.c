
#include "../includes/minishell.h"

char	*ft_get_random_file_name(void)
{
	int		buffer;
	char	*tmp_name;
	ssize_t	bytes_read;
	int		fd;

	fd = open("/dev/random", O_RDONLY);
	if (fd < 0)
	{
		perror("Failed to open /dev/random");
		return (NULL);
	}
	bytes_read = read(fd, &buffer, 4);
	if (bytes_read < 0)
		return (close(fd), NULL);
	tmp_name = ft_strjoin("/tmp/test", ft_itoa(buffer));
	if (!tmp_name)
		return (NULL);
	close(fd);
	return (tmp_name);
}
