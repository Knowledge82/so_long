/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/01 17:32:34 by vdarsuye          #+#    #+#             */
/*   Updated: 2025/02/02 21:46:56 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	print_map_error(const char *message)
{
	ft_printf("%s\n", message);
	return (0);
}

static int	is_rectangular_map(t_map *map)
{
	int	i;
	int	expected_width;
	int	len;

	len = 0;
	if (map->height == 0 || !map->data)
		return (print_map_error("Error: Map is empty"));
	expected_width = ft_strlen(map->data[0]);
	i = 1;
	while (i < map->height)
	{
		len = ft_strlen(map->data[i]);
		if (len > 0 && map->data[i][len - 1] == '\n')
			len--;
		if (len != expected_width)
			return (print_map_error("Error: Map is not rectangular"));
		i++;
	}
	map->width = expected_width;
	return (1);
}

static void	add_line_to_map(t_map *map, char *line)
{
	char	**new_data;
	int		len;

	if (!line)
		return ;
	len = ft_strlen(line);
	if (len > 0 && line[len - 1] == '\n')
		line[len - 1] = '\0';
	new_data = realloc(map->data, sizeof(char *) * (map->height + 1));
	if (!new_data)
		print_map_error("Error: Mem alloc failed");
	map->data = new_data;
	map->data[map->height] = line;
	map->height++;
}

static void	load_map_data(int fd, t_map *map)
{
	char	*line;

	map->data = NULL;
	map->height = 0;
	line = get_next_line(fd);
	while (line)
	{
		add_line_to_map(map, line);
		line = get_next_line(fd);
	}
	close(fd);
}

int	parse_map(char *filename, t_map *map)
{
	int		fd;

	if (!check_extension(filename))
		return (print_map_error("Error: Invalid file extension"));
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (print_map_error("Error: Cannot open file"));
	load_map_data(fd, map);
	if (map->height == 0 || !is_rectangular_map(map))
	{
		free_map(map);
		return (print_map_error("Error: Map is not rectangular"));
	}
	if (!check_borders(map->data, map->width, map->height))
	{
		free_map(map);
		return (print_map_error("Error: Map borders are not valid"));
	}
	if (!is_valid_map(map))
	{
		free_map(map);
		return (0);
	}
	return (1);
}
