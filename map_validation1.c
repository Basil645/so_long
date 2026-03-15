/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation1.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bahmad <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:41:07 by bahmad            #+#    #+#             */
/*   Updated: 2025/10/14 14:41:09 by bahmad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	check_char(char **map, char c)
{
	int	i;
	int	j;
	int	count;

	i = 0;
	count = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == c)
				count++;
			j++;
		}
		i++;
	}
	return (count);
}

int	check_valid_chars(char **map)
{
	if (check_char(map, 'P') != 1)
	{
		ft_printf("Error\nInvalid input for Player.");
		return (0);
	}
	if (check_char(map, 'E') != 1)
	{
		ft_printf("Error\nInvalid input for Exit.");
		return (0);
	}
	if (!check_char(map, 'C'))
	{
		ft_printf("Error\nThe map does not contain a Collectible.");
		return (0);
	}
	return (1);
}

int	check_invalid_chars(char **map)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] != '0' && map[i][j] != '1' && map[i][j] != 'C'
				&& map[i][j] != 'E' && map[i][j] != 'P')
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	check_rectangle(char **map)
{
	int	len;
	int	nextlen;
	int	i;

	i = 1;
	len = ft_strlen(map[0]);
	while (map[i])
	{
		nextlen = ft_strlen(map[i++]);
		if (nextlen != len)
			return (0);
	}
	return (1);
}

int	check_wall_surroundation(char **map)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		if (i == 0 || map[i + 1] == NULL)
		{
			while (map[i][j])
			{
				if (map[i][j] != '1')
					return (0);
				j++;
			}
		}
		else if (map[i][0] != '1' || map[i][ft_strlen(map[0]) - 1] != '1')
			return (0);
		i++;
	}
	return (1);
}
