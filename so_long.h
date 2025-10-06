/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vdarsuye <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/02 20:55:39 by vdarsuye          #+#    #+#             */
/*   Updated: 2025/02/02 21:13:52 by vdarsuye         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <sys/time.h>
# include <X11/keysym.h>
# include "libft/libft.h"
# include "ft_printf/ft_printf.h"
# include "get_next_line/get_next_line.h"
# include "minilibx/mlx.h"
# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>

# define TILE_SIZE 128
# define ANIMATION_DELAY 150

// Structs	
typedef struct s_map
{
	char	**data;
	int		width;
	int		height;
}	t_map;

typedef struct s_point
{
	int	x;
	int	y;
}	t_point;

typedef struct s_textures
{
	void			*wall;
	void			*floor;
	void			*player_frames[3];
	void			*enemy_frames[8];
	void			*collect_frames[5];
	void			*exit;
	unsigned int	player_frame_count;
	unsigned int	enemy_frame_count;
	unsigned int	collect_frame_count;
	unsigned int	player_cur_frame;
	unsigned int	collect_cur_frame;
	unsigned int	enemy_cur_frame;
}	t_textures;

typedef struct s_game
{
	void			*mlx;
	void			*win;
	unsigned int	frame;
	unsigned long	last_frame_time;
	int				tile_width;
	int				tile_height;
	int				moves;
	int				collectibles;
	int				player_on_exit;
	int				path_to_exit;
	int				**visited;
	t_map			map;
	t_textures		textures;
	t_point			player_position;
}	t_game;

// path.c
void	pathfinding(t_game *game, t_point start, int *collectibles);
int		check_path(t_game *game);

// validacion.c
int		is_valid_char(char c);
int		check_borders(char **map, int width, int height);
int		check_extension(const char *filename);
int		check_elements_count(t_map *map, int *p_count,
			int *c_count, int *e_count);
int		is_valid_map(t_map *map);

// map.c
int		parse_map(char *filename, t_map *map);

// utils.c
void	*ft_realloc(void *ptr, size_t size);
void	free_map(t_map *map);
int		count_collectibles(t_game *game);
t_point	find_start_position(t_game *game);

// window.c
void	init_window(t_game *game);
int		close_game(t_game *game);

// textures.c
void	free_textures(t_game *game);
void	load_textures(t_game *game);

// render.c
void	render_map(t_game *game);

// input.c
int		key_hook(int keycode, t_game *game);
void	setup_hooks(t_game *game);
void	move_player(t_game *game, int dx, int dy);

// animation.c
int		update_animation(t_game *game);
#endif
