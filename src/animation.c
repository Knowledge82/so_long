/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   animation.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/31 15:19:48 by vdarsuye          #+#    #+#             */
/*   Updated: 2025/02/01 16:44:03 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
 struct timeval {
    time_t      tv_sec;   // секунды
    suseconds_t tv_usec;  // микросекунды
};
*/
#include "so_long.h"

int	update_animation(t_game *game)
{
	struct timeval	current_time;
	unsigned long	current_time_ms;

	gettimeofday(&current_time, NULL);
	current_time_ms = current_time.tv_sec * 1000 + current_time.tv_usec / 1000;
	if (current_time_ms - game->last_frame_time > ANIMATION_DELAY)
	{
		game->textures.player_cur_frame++;
		game->textures.player_cur_frame %= game->textures.player_frame_count;
		game->textures.enemy_cur_frame++;
		game->textures.enemy_cur_frame %= game->textures.enemy_frame_count;
		game->textures.collect_cur_frame++;
		game->textures.collect_cur_frame %= game->textures.collect_frame_count;
		game->last_frame_time = current_time_ms;
		render_map(game);
	}
	return (0);
}
