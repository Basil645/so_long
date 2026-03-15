/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bahmad <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/25 14:59:10 by bahmad            #+#    #+#             */
/*   Updated: 2025/08/30 16:46:41 by bahmad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

char	*ft_substr(char *s, unsigned int start, size_t len)
{
	char	*copy;
	int		i;

	if (!s)
		return (NULL);
	if (ft_strlen(s) <= len)
	{
		copy = malloc((int)ft_strlen(s) - start + 1);
		len = ft_strlen(s);
	}
	else
		copy = malloc(len + 1);
	if (!copy)
	{
		free(s);
		return (NULL);
	}
	i = 0;
	while (len-- && s[start])
		copy[i++] = s[start++];
	copy[i] = '\0';
	return (copy);
}

char	*fill_buffer(int fd, char *line)
{
	int		bytes;
	char	*buffer;

	bytes = 1;
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	while (bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes == -1)
		{
			free(buffer);
			free(line);
			return (NULL);
		}
		buffer[bytes] = '\0';
		line = ft_strjoin(line, buffer);
		if (ft_strchr(line, '\n'))
			break ;
	}
	free(buffer);
	return (line);
}

char	*get_line_from_buffer(char *buffer)
{
	int		i;
	char	*line;

	if (buffer[0] == '\0')
		return (NULL);
	i = 0;
	while (buffer[i] != '\n' && buffer[i])
		i++;
	line = ft_substr(buffer, 0, i);
	if (!line)
		return (NULL);
	return (line);
}

char	*update_buffer(char *buffer)
{
	int		i;
	char	*new_buffer;

	i = 0;
	if (!buffer)
		return (NULL);
	while (buffer[i] != '\n' && buffer[i])
		i++;
	if (!buffer[i])
	{
		free(buffer);
		return (NULL);
	}
	new_buffer = ft_strdup(buffer + i + 1);
	free(buffer);
	if (!new_buffer)
		return (NULL);
	return (new_buffer);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = fill_buffer(fd, buffer);
	if (!buffer)
		return (NULL);
	line = get_line_from_buffer(buffer);
	if (!line)
	{
		free(buffer);
		buffer = NULL;
		return (NULL);
	}
	buffer = update_buffer(buffer);
	return (line);
}

/*#include <stdio.h>
int main()
{
	int fd = open("test.txt", O_RDONLY);
	char *c;
	
	while ((c = get_next_line(fd)) != NULL)
	{
		printf("%s",c);
		free(c);
	}
	close(fd);
}*/
