/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/02 15:28:12 by vdarsuye          #+#    #+#             */
/*   Updated: 2025/02/02 21:48:33 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	is_valid_char(char c)
{
	if (c == '1')
		return (1);
	if (c == '0')
		return (1);
	if (c == 'P')
		return (1);
	if (c == 'C')
		return (1);
	if (c == 'E')
		return (1);
	if (c == 'X')
		return (1);
	return (0);
}

int	check_elements_count(t_map *map, int *p_count, int *c_count, int *e_count)
{
	int	i;
	int	j;

	*p_count = 0;
	*c_count = 0;
	*e_count = 0;
	i = 0;
	while (i < map->height)
	{
		j = 0;
		while (j < map->width)
		{
			if (map->data[i][j] == 'P')
				(*p_count)++;
			else if (map->data[i][j] == 'C')
				(*c_count)++;
			else if (map->data[i][j] == 'E')
				(*e_count)++;
			else if (!is_valid_char(map->data[i][j]))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

int	is_valid_map(t_map *map)
{
	int	p_count;
	int	c_count;
	int	e_count;

	if (!check_elements_count(map, &p_count, &c_count, &e_count))
	{
		ft_printf("Error: Map contains invalid characters\n");
		return (0);
	}
	if (p_count != 1)
	{
		ft_printf("Error: Map must have exactly one player (P)\n");
		return (0);
	}
	if (c_count < 1)
	{
		ft_printf("Error: Map must have at least one collectible (C)\n");
		return (0);
	}
	if (e_count != 1)
	{
		ft_printf("Error: Map must have one exit (E)\n");
		return (0);
	}
	return (1);
}

int	check_borders(char **map, int width, int height)
{
	int	i;

	i = 0;
	while (i < width)
	{
		if (map[0][i] != '1' || map[height - 1][i] != '1')
			return (0);
		i++;
	}
	i = 0;
	while (i < height)
	{
		if (map[i][0] != '1' || map[i][width -1] != '1')
			return (0);
		i++;
	}
	return (1);
}

int	check_extension(const char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len > 4 && ft_strncmp(filename + len - 4, ".ber", 4) == 0)
		return (1);
	else
		return (0);
}
