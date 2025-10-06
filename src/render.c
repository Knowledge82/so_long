/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/02 18:38:06 by vdarsuye          #+#    #+#             */
/*   Updated: 2025/02/02 19:20:46 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	render_moves(t_game *game)
{
	char	*moves_str;

	moves_str = ft_itoa(game->moves);
	mlx_string_put(game->mlx, game->win, 10, 10, 0xFFFFFF, "Moves: ");
	mlx_string_put(game->mlx, game->win, 80, 10, 0xFFFFFF, moves_str);
	free(moves_str);
}

static void	put_tile(t_game *game, char tile, int x, int y)
{
	if (x == game->player_position.x && y == game->player_position.y)
		mlx_put_image_to_window(game->mlx, game->win,
			game->textures.player_frames[game->textures.player_cur_frame],
			x * TILE_SIZE, y * TILE_SIZE);
	else if (tile == '1')
		mlx_put_image_to_window(game->mlx, game->win,
			game->textures.wall, x * TILE_SIZE, y * TILE_SIZE);
	else if (tile == '0')
		mlx_put_image_to_window(game->mlx, game->win,
			game->textures.floor, x * TILE_SIZE, y * TILE_SIZE);
	else if (tile == 'P')
		mlx_put_image_to_window(game->mlx, game->win,
			game->textures.player_frames[game->textures.player_cur_frame],
			x * TILE_SIZE, y * TILE_SIZE);
	else if (tile == 'X')
		mlx_put_image_to_window(game->mlx, game->win,
			game->textures.enemy_frames[game->textures.enemy_cur_frame],
			x * TILE_SIZE, y * TILE_SIZE);
	else if (tile == 'E')
		mlx_put_image_to_window(game->mlx, game->win,
			game->textures.exit, x * TILE_SIZE, y * TILE_SIZE);
	else if (tile == 'C')
		mlx_put_image_to_window(game->mlx, game->win,
			game->textures.collect_frames[game->textures.collect_cur_frame],
			x * TILE_SIZE, y * TILE_SIZE);
}

void	render_map(t_game *game)
{
	int		x;
	int		y;
	char	tile;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			tile = game->map.data[y][x];
			put_tile(game, tile, x, y);
			x++;
		}
		y++;
	}
	render_moves(game);
}
