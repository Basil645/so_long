/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bahmad <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:42:07 by bahmad            #+#    #+#             */
/*   Updated: 2025/10/14 14:42:09 by bahmad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	determine_move(int keycode, struct s_game_info *game)
{
	if (keycode == KEY_W && check_valid_move(game, KEY_W))
		update_map(keycode, game);
	else if (keycode == KEY_A && check_valid_move(game, KEY_A))
		update_map(keycode, game);
	else if (keycode == KEY_S && check_valid_move(game, KEY_S))
		update_map(keycode, game);
	else if (keycode == KEY_D && check_valid_move(game, KEY_D))
		update_map(keycode, game);
}

int	keypress_event(int keycode, void *parameter)
{
	static int			count;
	struct s_game_info	*game;

	game = (struct s_game_info *)parameter;
	if (keycode == KEY_ESC)
	{
		destroy_game(game);
		exit(0);
	}
	if (check_valid_move(game, keycode))
	{
		determine_move(keycode, game);
		render_map(game);
		count++;
		ft_printf("Number of movements: %d\n", count);
	}
	if (game->player.y == game->exit.y
		&& game->player.x == game->exit.x && !game->collectibles_count)
	{
		destroy_game(game);
		exit(0);
	}
	return (1);
}

int	close_window(void *parameter)
{
	struct s_game_info	*game;

	game = (struct s_game_info *)parameter;
	destroy_game(game);
	exit(0);
	return (1);
}

int	main(int argc, char **argv)
{
	struct s_game_info	game;

	ft_memset(&game, 0, sizeof(struct s_game_info));
	if (argc != 2)
	{
		ft_printf("Error\nInvalid number of arguments");
		return (0);
	}
	if (!check_map_path(argv[1]))
		return (0);
	if (!initialize_game_info(&game, argv[1]))
	{
		ft_printf("Error\nFailed to load the game.");
		destroy_game(&game);
		return (0);
	}
	if (!map_validation(game.map, argv[1]))
	{
		destroy_game(&game);
		return (0);
	}
	render_map(&game);
	mlx_hook(game.window, 2, 1L << 0, keypress_event, &game);
	mlx_hook(game.window, 17, 0, close_window, &game);
	mlx_loop(game.connection);
}
