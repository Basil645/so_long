/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validation2.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bahmad <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:41:18 by bahmad            #+#    #+#             */
/*   Updated: 2025/10/14 14:41:20 by bahmad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	checking_algorithm(char **map, int xplayer, int yplayer)
{
	map[yplayer][xplayer] = '1';
	if (map[yplayer + 1][xplayer] != '1')
		checking_algorithm(map, xplayer, yplayer + 1);
	if (map[yplayer][xplayer + 1] != '1')
		checking_algorithm(map, xplayer + 1, yplayer);
	if (map[yplayer - 1][xplayer] != '1')
		checking_algorithm(map, xplayer, yplayer - 1);
	if (map[yplayer][xplayer - 1] != '1')
		checking_algorithm(map, xplayer - 1, yplayer);
	return (check_char(map, 'E') == 0 && check_char(map, 'C') == 0);
}

int	check_valid_path_to_collectible(char *path)
{
	struct s_game_info	copy;

	if (!initialize_game_info(&copy, path))
	{
		destroy_game(&copy);
		return (0);
	}
	if (!checking_algorithm(copy.map, copy.player.x, copy.player.y))
	{
		destroy_game(&copy);
		return (0);
	}
	destroy_game(&copy);
	return (1);
}

int	map_validation(char **map, char *path)
{
	if (!check_invalid_chars(map))
	{
		ft_printf("Error\nAn invalid character was found.");
		return (0);
	}
	if (!check_valid_chars(map))
		return (0);
	if (!check_rectangle(map))
	{
		ft_printf("Error\nThe map is not rectangular.");
		return (0);
	}
	if (!check_wall_surroundation(map))
	{
		ft_printf("Error\nThe map is not surrounded by walls");
		return (0);
	}
	if (!check_valid_path_to_collectible(path))
	{
		ft_printf("Error\nThere is no valid path to solve the map.");
		return (0);
	}
	return (1);
}
