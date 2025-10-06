/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/02 15:54:32 by vdarsuye          #+#    #+#             */
/*   Updated: 2025/02/02 21:47:45 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	load_player_textures(t_game *game)
{
	int		i;
	char	*paths[3];

	paths[0] = "textures/hui_right1_128.xpm";
	paths[1] = "textures/hui_right2_128.xpm";
	paths[2] = "textures/hui_right3_128.xpm";
	game->textures.player_frame_count = 3;
	i = 0;
	while (i < 3)
	{
		game->textures.player_frames[i] = mlx_xpm_file_to_image(game->mlx,
				paths[i], &game->tile_width, &game->tile_height);
		i++;
	}
}

static void	load_enemy_textures(t_game *game)
{
	int		i;
	char	*paths[8];

	paths[0] = "textures/man1_128.xpm";
	paths[1] = "textures/man2_128.xpm";
	paths[2] = "textures/man3_128.xpm";
	paths[3] = "textures/man4_128.xpm";
	paths[4] = "textures/man5_128.xpm";
	paths[5] = "textures/man6_128.xpm";
	paths[6] = "textures/man7_128.xpm";
	paths[7] = "textures/man8_128.xpm";
	game->textures.enemy_frame_count = 8;
	i = 0;
	while (i < 8)
	{
		game->textures.enemy_frames[i] = mlx_xpm_file_to_image(game->mlx,
				paths[i], &game->tile_width, &game->tile_height);
		i++;
	}
}

static void	load_collect_textures(t_game *game)
{
	int		i;
	char	*paths[5];

	paths[0] = "textures/girl1_128.xpm";
	paths[1] = "textures/girl2_128.xpm";
	paths[2] = "textures/girl3_128.xpm";
	paths[3] = "textures/girl4_128.xpm";
	paths[4] = "textures/girl5_128.xpm";
	game->textures.collect_frame_count = 5;
	i = 0;
	while (i < 5)
	{
		game->textures.collect_frames[i] = mlx_xpm_file_to_image(game->mlx,
				paths[i], &game->tile_width, &game->tile_height);
		i++;
	}
}

void	load_textures(t_game *game)
{
	load_player_textures(game);
	load_enemy_textures(game);
	load_collect_textures(game);
	game->textures.wall = mlx_xpm_file_to_image(game->mlx,
			"textures/wall128.xpm", &game->tile_width, &game->tile_height);
	game->textures.floor = mlx_xpm_file_to_image(game->mlx,
			"textures/floor128.xpm", &game->tile_width, &game->tile_height);
	game->textures.exit = mlx_xpm_file_to_image(game->mlx,
			"textures/exit128.xpm", &game->tile_width, &game->tile_height);
	if (!game->textures.wall || !game->textures.floor
		|| !game->textures.player_frames[0] || !game->textures.exit
		|| !game->textures.collect_frames[0]
		|| !game->textures.enemy_frames[0])
	{
		free_textures(game);
		ft_printf("Error: Failed to load textures\n");
		exit(EXIT_FAILURE);
	}
}
