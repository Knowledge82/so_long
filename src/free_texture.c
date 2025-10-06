/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_texture.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/02 20:46:43 by vdarsuye          #+#    #+#             */
/*   Updated: 2025/02/02 20:49:24 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	destroy_array_textures(void *mlx, void **textures,
		unsigned int count)
{
	unsigned int	i;

	i = 0;
	while (i < count)
	{
		if (textures[i])
			mlx_destroy_image(mlx, textures[i]);
		i++;
	}
}

void	free_textures(t_game *game)
{
	if (game->textures.wall)
		mlx_destroy_image(game->mlx, game->textures.wall);
	if (game->textures.floor)
		mlx_destroy_image(game->mlx, game->textures.floor);
	if (game->textures.exit)
		mlx_destroy_image(game->mlx, game->textures.exit);
	destroy_array_textures(game->mlx, game->textures.player_frames,
		game->textures.player_frame_count);
	destroy_array_textures(game->mlx, game->textures.enemy_frames,
		game->textures.enemy_frame_count);
	destroy_array_textures(game->mlx, game->textures.collect_frames,
		game->textures.collect_frame_count);
}
