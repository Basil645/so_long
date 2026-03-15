/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialize_game.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bahmad <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:41:45 by bahmad            #+#    #+#             */
/*   Updated: 2025/10/14 14:41:46 by bahmad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	initialize_images(struct s_game_info *game)
{
	int	height;
	int	width;

	game->image.player = mlx_xpm_file_to_image(game->connection,
			"./textures/player.xpm", &width, &height);
	game->image.collectible = mlx_xpm_file_to_image(game->connection,
			"./textures/collectible.xpm", &width, &height);
	game->image.exit = mlx_xpm_file_to_image(game->connection,
			"./textures/exit.xpm", &width, &height);
	game->image.wall = mlx_xpm_file_to_image(game->connection,
			"./textures/wall.xpm", &width, &height);
	game->image.ground = mlx_xpm_file_to_image(game->connection,
			"./textures/ground.xpm", &width, &height);
	if (!game->image.player || !game->image.collectible
		|| !game->image.exit || !game->image.wall || !game->image.ground)
	{
		ft_printf("Error\n%s\n", strerror(errno));
		return (0);
	}
	return (1);
}

void	initialize_positions_and_count_collectibles(struct s_game_info *game)
{
	int	y;
	int	x;

	y = 0;
	while (game->map[y])
	{
		x = 0;
		while (game->map[y][x])
		{
			if (game->map[y][x] == 'P')
			{
				game->player.x = x;
				game->player.y = y;
			}
			else if (game->map[y][x] == 'C')
				game->collectibles_count++;
			else if (game->map[y][x] == 'E')
			{
				game->exit.x = x;
				game->exit.y = y;
			}
			x++;
		}
		y++;
	}
}

int	initialize_map(struct s_game_info *game, char *path)
{
	int	fd;
	int	i;

	i = 0;
	fd = open(path, O_RDONLY);
	if (fd == -1)
		return (0);
	game->map = malloc((game->rows + 1) * sizeof(char *));
	if (!game->map)
	{
		close(fd);
		return (0);
	}
	while (i < game->rows)
	{
		game->map[i] = get_next_line(fd);
		if (!game->map[i++])
		{
			close(fd);
			return (0);
		}
	}
	close(fd);
	return (1);
}

int	initialize_game_info(struct s_game_info *game, char *path)
{
	game->collectibles_count = 0;
	game->connection = mlx_init();
	game->rows = map_num_of_rows(path);
	game->columns = map_num_of_columns(path);
	if (!game->connection || !game->rows || !game->columns)
		return (0);
	game->window = mlx_new_window(game->connection, game->columns * 64,
			game->rows * 64, "Minecraft");
	if (!game->window)
		return (0);
	if (!initialize_images(game))
		return (0);
	if (!initialize_map(game, path))
		return (0);
	game->map[game->rows] = NULL;
	initialize_positions_and_count_collectibles(game);
	return (1);
}
