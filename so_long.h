/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bahmad <marvin@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/14 14:40:46 by bahmad            #+#    #+#             */
/*   Updated: 2026/03/15 14:35:43 by bahmad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mlx/mlx.h"
#include "libft/libft.h"
#include "get_next_line/get_next_line.h"
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define KEY_W 0x77
#define KEY_A 0x61
#define KEY_S 0x73
#define KEY_D 0x64
#define KEY_ESC 0xff1b

struct s_images_info
{
	void	*player;
	void	*collectible;
	void	*exit;
	void	*wall;
	void	*ground;
};

struct s_player_info
{
	int	x;
	int	y;
};

struct s_exit_info
{
	int	x;
	int	y;
};

struct s_game_info
{
	struct s_images_info	image;
	struct s_player_info	player;
	struct s_exit_info		exit;
	void					*connection;
	void					*window;
	char					**map;
	int						rows;
	int						columns;
	int						collectibles_count;
};

void	freemap(char **arr);
int		map_num_of_rows(char *path);
int		map_num_of_columns(char *path);
int		check_map_path(char *path);
int		checking_algorithm(char **map, int xplayer, int yplayer);
int		check_valid_path_to_collectible(char *path);
int		map_validation(char **map, char *path);
int		check_char(char **map, char c);
int		check_valid_chars(char **map);
int		check_invalid_chars(char **map);
int		check_rectangle(char **map);
int		check_wall_surroundation(char **map);
int		initialize_images(struct s_game_info *game);
void	initialize_positions_and_count_collectibles(struct s_game_info *game);
int		initialize_map(struct s_game_info *game, char *path);
int		initialize_game_info(struct s_game_info *game, char *path);
void	destroy_game(struct s_game_info *game);
void	render_map(struct s_game_info *game);
int		check_valid_move(struct s_game_info *game, int keycode);
void	update_map(int keycode, struct s_game_info *game);
