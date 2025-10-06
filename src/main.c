/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/19 13:48:47 by vdarsuye          #+#    #+#             */
/*   Updated: 2025/02/02 21:46:19 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	init_game(char **argv, t_game *game)
{
	ft_memset(game, 0, sizeof(t_game));
	if (!parse_map(argv[1], &(game->map)))
	{
		ft_printf("Error: failed to parse map file\n");
		return (EXIT_FAILURE);
	}
	game->player_position = find_start_position(game);
	if (game->player_position.x == -1 || game->player_position.y == -1)
	{
		ft_printf("Error: No starting position found on the map\n");
		free_map(&game->map);
		return (EXIT_FAILURE);
	}
	game->collectibles = count_collectibles(game);
	init_window(game);
	load_textures(game);
	return (EXIT_SUCCESS);
}

int	main(int argc, char **argv)
{
	t_game	game;

	if (argc != 2)
	{
		ft_printf("Invalid number of arguments.\n");
		return (EXIT_FAILURE);
	}
	if (init_game(argv, &game) == EXIT_FAILURE)
	{
		return (EXIT_FAILURE);
		close_game(&game);
	}
	if (!check_path(&game))
	{
		ft_printf("Error: No valid path exists on the map.\n");
		close_game(&game);
		return (EXIT_FAILURE);
	}
	render_map(&game);
	setup_hooks(&game);
	mlx_loop_hook(game.mlx, update_animation, &game);
	mlx_loop(game.mlx);
	close_game(&game);
	return (EXIT_SUCCESS);
}
