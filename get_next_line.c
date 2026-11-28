#include "get_next_line.h"

static char	*append_buffer(char *buffer, char *temp)
{
	if (!buffer)
		return (ft_strdup(temp));
	return (ft_strjoin(buffer, temp));
}

static char	*get_joined_buffer(char *buffer, int fd)
{
	char	temp[BUFFER_SIZE + 1];
	long	bytes_read;

	bytes_read = 1;
	while ((!buffer || !ft_strchr(buffer, '\n')) && bytes_read > 0)
	{
		bytes_read = read(fd, temp, BUFFER_SIZE);
		if (bytes_read > 0)
		{
			temp[bytes_read] = '\0';
			buffer = append_buffer(buffer, temp);
			if (!buffer)
				return (NULL);
		}
	}
	if (bytes_read < 0 || !buffer || buffer[0] == '\0')
	{
		free(buffer);
		return (NULL);
	}
	return (buffer);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*ret_line;
	char		*temp;
	int			i;

	if (fd < 0 || BUFFER_SIZE < 1)
		return (NULL);
	buffer = get_joined_buffer(buffer, fd);
	if (!buffer)
		return (NULL);
	i = 0;
	while (buffer[i] != '\n' && buffer[i])
		++i;
	if (buffer[i] == '\n')
		++i;
	ret_line = ft_substr(buffer, 0, i);
	temp = NULL;
	if (ret_line && buffer[i])
		temp = ft_substr(buffer, i, ft_strlen(buffer) - i);
	free(buffer);
	buffer = temp;
	return (ret_line);
}
