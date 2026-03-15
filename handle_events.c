/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_events.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bahmad <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:41:50 by bahmad            #+#    #+#             */
/*   Updated: 2025/10/14 14:41:52 by bahmad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	destroy_game(struct s_game_info *game)
{
	if (game->image.player)
		mlx_destroy_image(game->connection, game->image.player);
	if (game->image.collectible)
		mlx_destroy_image(game->connection, game->image.collectible);
	if (game->image.exit)
		mlx_destroy_image(game->connection, game->image.exit);
	if (game->image.wall)
		mlx_destroy_image(game->connection, game->image.wall);
	if (game->image.ground)
		mlx_destroy_image(game->connection, game->image.ground);
	if (game->window)
		mlx_destroy_window(game->connection, game->window);
	if (game->connection)
	{
		mlx_destroy_display(game->connection);
		free(game->connection);
	}
	if (game->map)
		freemap(game->map);
}

void	render_map(struct s_game_info *game)
{
	int	y;
	int	x;

	y = -1;
	mlx_clear_window(game->connection, game->window);
	while (game->map[++y])
	{
		x = -1;
		while (game->map[y][++x])
		{
			mlx_put_image_to_window(game->connection, game->window,
				game->image.ground, x * 64, y * 64);
			if (game->map[y][x] == 'C')
				mlx_put_image_to_window(game->connection, game->window,
					game->image.collectible, x * 64, y * 64);
			if (game->map[y][x] == '1')
				mlx_put_image_to_window(game->connection, game->window,
					game->image.wall, x * 64, y * 64);
		}
	}
	if (!game->collectibles_count)
		mlx_put_image_to_window(game->connection, game->window,
			game->image.exit, game->exit.x * 64, game->exit.y * 64);
	mlx_put_image_to_window(game->connection, game->window,
		game->image.player, game->player.x * 64, game->player.y * 64);
}

int	check_valid_move(struct s_game_info *game, int keycode)
{
	if (keycode == KEY_W)
		return (game->map[game->player.y - 1][game->player.x] != '1');
	if (keycode == KEY_A)
		return (game->map[game->player.y][game->player.x - 1] != '1');
	if (keycode == KEY_S)
		return (game->map[game->player.y + 1][game->player.x] != '1');
	if (keycode == KEY_D)
		return (game->map[game->player.y][game->player.x + 1] != '1');
	return (0);
}

void	update_map(int keycode, struct s_game_info *game)
{
	int	new_x;
	int	new_y;

	new_x = game->player.x;
	new_y = game->player.y;
	if (keycode == KEY_W)
		new_y--;
	else if (keycode == KEY_A)
		new_x--;
	else if (keycode == KEY_S)
		new_y++;
	else if (keycode == KEY_D)
		new_x++;
	if (game->map[new_y][new_x] == 'C')
		game->collectibles_count--;
	game->map[game->player.y][game->player.x] = '0';
	game->player.x = new_x;
	game->player.y = new_y;
	game->map[new_y][new_x] = 'P';
}
