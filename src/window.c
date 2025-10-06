/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/02 15:36:44 by vdarsuye          #+#    #+#             */
/*   Updated: 2025/02/02 21:48:53 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	print_and_exit(const char *message)
{
	ft_printf("%s\n", message);
	exit(EXIT_FAILURE);
}

void	init_window(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		print_and_exit("Error: Failed to initiate MinLibX");
	game->win = mlx_new_window(
			game->mlx,
			game->map.width * TILE_SIZE,
			game->map.height * TILE_SIZE,
			"So Long"
			);
	if (!game->win)
		print_and_exit("Error: Failed to create window");
}

int	close_game(t_game *game)
{
	free_textures(game);
	mlx_destroy_window(game->mlx, game->win);
	mlx_destroy_display(game->mlx);
	free(game->mlx);
	free_map(&game->map);
	exit(EXIT_SUCCESS);
}
