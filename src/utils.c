/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/02 15:23:17 by vdarsuye          #+#    #+#             */
/*   Updated: 2025/02/02 15:27:49 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	*ft_realloc(void *ptr, size_t size)
{
	void	*new_ptr;

	if (ptr == NULL)
	{
		new_ptr = malloc(size);
		if (new_ptr == NULL)
			return (NULL);
		return (new_ptr);
	}
	if (size == 0)
	{
		free(ptr);
		return (NULL);
	}
	new_ptr = malloc(size);
	if (new_ptr == NULL)
		return (NULL);
	ft_memcpy(new_ptr, ptr, size);
	free(ptr);
	return (new_ptr);
}

void	free_map(t_map *map)
{
	int	i;

	if (map && map->data)
	{
		i = 0;
		while (i < map->height)
		{
			free(map->data[i]);
			map->data[i] = NULL;
			i++;
		}
		free(map->data);
		map->data = NULL;
		map->height = 0;
		map->width = 0;
	}
}

int	count_collectibles(t_game *game)
{
	int	x;
	int	y;
	int	collectibles;

	collectibles = 0;
	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.data[y][x] == 'C')
				collectibles++;
			x++;
		}
		y++;
	}
	return (collectibles);
}

t_point	find_start_position(t_game *game)
{
	int		i;
	int		j;
	t_point	position;

	position.x = -1;
	position.y = -1;
	i = 0;
	while (i < game->map.height)
	{
		j = 0;
		while (j < game->map.width)
		{
			if (game->map.data[i][j] == 'P')
			{
				position.x = j;
				position.y = i;
				game->player_position = position;
				return (position);
			}
			j++;
		}
		i++;
	}
	return (position);
}
