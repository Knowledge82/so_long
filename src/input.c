/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 15:54:50 by vdarsuye          #+#    #+#             */
/*   Updated: 2025/02/02 21:45:43 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"
// определяем клавиши ESC, W, A, S, D
int	key_hook(int keycode, t_game *game)
{
	if (keycode == 65307)
		close_game(game);
	if (keycode == 119)
		move_player(game, 0, -1);
	if (keycode == 97)
		move_player(game, -1, 0);
	if (keycode == 115)
		move_player(game, 0, 1);
	if (keycode == 100)
		move_player(game, 1, 0);
	return (0);
}

/*
	int mlx_hook(void *win_ptr, int event, int mask, int (*f)(), void *param);

Событие	   Код (event)	Маска (mask)	Описание
KeyPress	2	1L << 0		Нажатие клавиши
KeyRelease	3	1L << 1		Отпускание клавиши
ButtonPress	4	1L << 2		Нажатие кнопки мыши
ButtonRelease	5	1L << 3		Отпускание кнопки мыши
MotionNotify	6	1L << 6		Движение мыши
DestroyNotify	17	0		Закрытие окна (нажатие на "крестик")

*/
void	setup_hooks(t_game *game)
{
	mlx_hook(game->win, 17, 0, close_game, game);
	mlx_hook(game->win, 2, 1L << 0, key_hook, game);
}

static int	is_out_of_berega(t_game *game, int new_x, int new_y)
{
	int	max_h;
	int	max_w;

	max_h = game->map.height;
	max_w = game->map.width;
	return (new_x < 0 || new_y < 0 || new_x >= max_w || new_y >= max_h);
}

static void	handle_tiles(t_game *game, char next_tile, int new_x, int new_y)
{
	if (next_tile == 'E')
	{
		if (game->collectibles == 0)
		{
			close_game(game);
			return ;
		}
		else
			game->player_on_exit = 1;
	}
	if (next_tile == 'C')
	{
		ft_printf("Collectible found!\n");
		game->map.data[new_y][new_x] = '0';
		game->collectibles--;
	}
	if (next_tile == 'X')
	{
		close_game(game);
		return ;
	}
}

void	move_player(t_game *game, int dx, int dy)
{
	char	next_tile;
	int		new_x;
	int		new_y;

	new_x = game->player_position.x + dx;
	new_y = game->player_position.y + dy;
	if (is_out_of_berega(game, new_x, new_y))
		return ;
	next_tile = game->map.data[new_y][new_x];
	if (next_tile == '1')
		return ;
	if (game->player_on_exit == 1)
	{
		game->map.data[game->player_position.y][game->player_position.x] = 'E';
		game->player_on_exit = 0;
	}
	else
		game->map.data[game->player_position.y][game->player_position.x] = '0';
	handle_tiles(game, next_tile, new_x, new_y);
	game->map.data[new_y][new_x] = 'P';
	game->player_position.x = new_x;
	game->player_position.y = new_y;
	game->moves++;
	render_map(game);
}
