/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reading_input.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bahmad <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:41:39 by bahmad            #+#    #+#             */
/*   Updated: 2025/10/14 14:41:41 by bahmad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	freemap(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		arr[i++] = NULL;
	}
	free(arr);
}

int	map_num_of_rows(char *path)
{
	int		fd;
	int		count;
	int		bytes;
	char	buffer[1];

	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (0);
	buffer[0] = 'a';
	bytes = 1;
	count = 1;
	while (bytes)
	{
		bytes = read(fd, buffer, 1);
		if (bytes == -1)
		{
			close(fd);
			return (0);
		}
		if (buffer[0] == '\n')
			count++;
	}
	close(fd);
	return (count);
}

int	map_num_of_columns(char *path)
{
	int		fd;
	int		count;
	int		bytes;
	char	buffer[1];

	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (0);
	bytes = 1;
	count = 0;
	buffer[0] = '1';
	while (bytes && buffer[0] != '\n')
	{
		bytes = read(fd, buffer, 1);
		if (bytes == -1)
		{
			close(fd);
			return (0);
		}
		count++;
	}
	close(fd);
	return (count - 1);
}

int	check_map_path(char *path)
{
	int	i;
	int	fd;

	if (!path)
		return (0);
	i = ft_strlen(path) - 1;
	if (ft_strlen(path) < 4 || path[i - 3] != '.' || path[i - 2] != 'b'
		|| path[i - 1] != 'e' || path[i] != 'r')
	{
		ft_printf("Error\nInvalid path for the map.");
		return (0);
	}
	fd = open(path, O_RDONLY);
	if (fd == -1)
	{
		ft_printf("Error\n%s", strerror(errno));
		return (0);
	}
	close(fd);
	return (1);
}
