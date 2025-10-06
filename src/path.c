/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/28 16:20:45 by vdarsuye          #+#    #+#             */
/*   Updated: 2025/02/02 15:21:54 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	free_visited_map(t_game *game)
{
	int	i;

	if (!game->visited)
		return ;
	i = 0;
	while (i < game->map.height)
	{
		free(game->visited[i]);
		game->visited[i] = NULL;
		i++;
	}
	free(game->visited);
	game->visited = NULL;
}

static int	**create_visited_map(t_game *game)
{
	int	i;

	game->visited = ft_calloc(game->map.height, sizeof(int *));
	if (!game->visited)
	{
		printf("Error! Mem alloc for visited map failed\n");
		return (NULL);
	}
	i = 0;
	while (i < game->map.height)
	{
		game->visited[i] = ft_calloc(game->map.width, sizeof(int));
		if (!game->visited[i])
		{
			printf("Error! Mem alloc for visited map failed\n");
			free_visited_map(game);
			return (NULL);
		}
		i++;
	}
	return (game->visited);
}

void	pathfinding(t_game *game, t_point start, int *collectibles)
{
	int		x;
	int		y;
	char	current_cell;

	x = start.x;
	y = start.y;
	current_cell = game->map.data[y][x];
	if (x < 0 || x >= game->map.width || y < 0 || y >= game->map.height)
		return ;
	if (game->visited[y][x] || current_cell == '1')
		return ;
	game->visited[y][x] = 1;
	if (current_cell == 'E')
		game->path_to_exit = 1;
	if (current_cell == 'C')
		(*collectibles)--;
	if (game->path_to_exit && *collectibles == 0)
		return ;
	pathfinding(game, (t_point){start.x + 1, start.y}, collectibles);
	pathfinding(game, (t_point){start.x - 1, start.y}, collectibles);
	pathfinding(game, (t_point){start.x, start.y + 1}, collectibles);
	pathfinding(game, (t_point){start.x, start.y - 1}, collectibles);
}

int	check_path(t_game *game)
{
	int	collectibles;

	collectibles = game->collectibles;
	if (!create_visited_map(game))
	{
		printf("Error! Failed to create visited map\n");
		return (0);
	}
	pathfinding(game, find_start_position(game), &collectibles);
	if (collectibles > 0 || !game->path_to_exit)
	{
		free_visited_map(game);
		return (0);
	}
	free_visited_map(game);
	return (1);
}
