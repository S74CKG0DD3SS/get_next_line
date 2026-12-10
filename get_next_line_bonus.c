#include "get_next_line_bonus.h"

int	read_to_remainder(int fd, char **remainder)
{
	char		*buffer;
	ssize_t		bytes_read;

	while (!*remainder || !ft_strchr(*remainder, '\n'))
	{
		buffer = malloc(BUFFER_SIZE + 1);
		if (!buffer)
			return (-1);
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (free(buffer),-1);
		if (bytes_read == 0)
			return (free(buffer),0);
		buffer[bytes_read] = '\0';
		if (append(remainder, buffer) == -1)
    		return (free(buffer), -1);
		free(buffer);
	}
	return (1);
}

int	append(char **remainder, char *buffer)
{
	char	*new;

	if (!*remainder)
		new = ft_strdup(buffer);
	else
		new = ft_strjoin(*remainder, buffer);
	if (!new)
		return (-1);
	free(*remainder);
	*remainder = new;
	return (0);
}

char *extract_line(char *remainder)
{
	char	*line;
	char	*newline;
	size_t		len;

	if (!remainder || !*remainder)
		return (NULL);
	newline = ft_strchr(remainder, '\n');
	if (newline)
		len = newline - remainder + 1;
	else
		len = ft_strlen(remainder);
	line = ft_substr(remainder, 0, len);
	return (line);
}

int	update_remainder(char **remainder)
{
	char	*newline;
	char	*new_remainder;

	newline = ft_strchr(*remainder, '\n');
	if (!newline)
		return (free(*remainder), *remainder = NULL, 0);
	new_remainder = ft_substr(*remainder,
			newline - *remainder + 1,
			ft_strlen(newline + 1));
	if (!new_remainder)
		return (-1);
	free(*remainder);
	*remainder = new_remainder;
	return (0);
}

char	*get_next_line(int fd)
{
	static char	*remainder[MAX_FD];
	char		*line;

	if (fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0)
		return (NULL);
	if (read_to_remainder(fd, &remainder[fd]) == -1)
		return (free(remainder[fd]), remainder[fd] = NULL, NULL);
	if (!remainder[fd] || !*remainder[fd])
		return (free(remainder[fd]), remainder[fd] = NULL, NULL);
	line = extract_line(remainder[fd]);
	if (!line)
		return (free(remainder[fd]), remainder[fd] = NULL, NULL);
	if (update_remainder(&remainder[fd]) == -1)
		return (free(line), free(remainder[fd]), remainder[fd] = NULL, NULL);
	return (line);
}
