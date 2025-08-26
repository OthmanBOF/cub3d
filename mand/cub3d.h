/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 21:59:09 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/26 21:08:43 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H
# include <unistd.h>
# include <fcntl.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <math.h>
# include <errno.h>
# include "../machi/MLX42.h"
# include <stdbool.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define WIDTH 800
# define HEIGHT 600

# define MINI_WIDTH 100
# define MINI_HEGHT 60

# define MSPEED 2
# define RSPEED 0.05

# define TILE_SIZE 24

# define PLAYER_RADIUS 4
# define FOV 1.0471975512

typedef struct s_cfg
{
	char	*full_map;
	int		fd_of_map;
	char	*no_tex;
	char	*so_tex;
	char	*we_tex;
	char	*ea_tex;
	char	*floor_rgb;
	char	*ceiling_rgb;
	char	**map;
	char	**file;
	int		r;
	int		g;
	int		b;
	int		floor_rgb_int;// RGB values for floor
	int		ceiling_rgb_int;// RGB values forceiling
	bool	flag;
	int		map_width;
	int		map_height;
	char	player_dir;
	int		player_x;
	int		player_y;
	int		found_no;
	int		found_so;
	int		found_we;
	int		found_ea;
	int		found_f;
	int		found_c;
	int		count_config;
	int		map_start_at;
	bool	just_free;
	int		no_fd;
	int		so_fd;
	int		we_fd;
	int		ea_fd;
	int		no_img;
	int		so_img;
	int		we_img;
	int		ea_img;
	int		overflow;
	char	**duplicated;
}	t_cfg;

typedef struct s_player
{
	float	x;
	float	y;
	double	dir;
}	t_player;

typedef struct s_dda
{
	float	ray_x;
	float	ray_y;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	float	side_x;
	float	side_y;
	float	delta_x;
	float	delta_y;
}	t_dda;

typedef struct s_ren
{
	mlx_t			*mlx;
	mlx_image_t		*img;
	t_player		player;
	t_cfg			*cfg;
	mlx_texture_t	*no_tex;
	mlx_texture_t	*so_tex;
	mlx_texture_t	*we_tex;
	mlx_texture_t	*ea_tex;
	mlx_image_t		*no_img;
	mlx_image_t		*so_img;
	mlx_image_t		*we_img;
	mlx_image_t		*ea_img;
	float			step;
	float			tex_pos;
	float			ray_angle;
	int				line_height;
	int				y;
	int				end;
	float			wall_x;// The exact X or Y hit location on the wall
	t_dda			*struct_dda;
}	t_ren;

typedef struct s_view
{
	int	start_x;
	int	start_y;
	int	end_x;
	int	end_y;
}	t_view;

typedef struct s_square
{
	int			x;
	int			y;
	int			size;
	uint32_t	color;
}	t_square;

typedef struct s_circle
{
	int			x;
	int			y;
	int			r;
	uint32_t	color;
}	t_circle;

char			*get_next_line(int fd);
char			*ft_substr(char const *s, unsigned int start, size_t len);
char			*ft_strdup(const char *s1);
char			*ft_strjoin(char const *s1, char const *s2);
int				ft_strlen(const char *s);
char			*ft_strchr(const char *str, int c);
void			fill_map(char *filename, t_cfg *cfg);
char			*ft_itoa(int n);
void			ft_putstr_fd(char *s, int fd);
int				is_line_empty(char *line);
void			ft_putchar_fd(char c, int fd);
void			cleanup_cfg(t_cfg **cfg, t_ren *game);
int				ft_strcmp(const char *s1, const char *s2);
int				ft_atoi(const char *str, t_cfg *cfg);
char			*skip_spaces(char *line);
int				is_config_line(char *line);
int				starts_with(char *str, char *prefix);
void			part_one(t_cfg *cfg);
void			free_char_array(char **arr);
void			file_to_d_array(t_cfg *cfg);
void			part_two(t_cfg *cfg);
char			*ft_strchr_set(const char *s, const char *set);
int				is_valid_char(char c);
int				ft_isspace(char c);
void			reset_found(t_cfg *cfg);
void			p_error(t_cfg *cfg, char *flag);
int				find_max_lenght(t_cfg *cfg);
void			padding(t_cfg *cfg, char c);
void			*ft_memset(void *b, int c, size_t len);
int				map_lenght(char **map);
int				is_player_char(char c);
void			set_player_pos(t_cfg *cfg);
void			parsing(char **argv, t_cfg *cfg);
void			*ft_memcpy(void *dst, const void *src, size_t n);
char			**ft_split(const char *s, char c);
int				is_digit(char *str);
void			open_textures(t_cfg *cfg);
void			clean_fd(t_cfg *cfg);
void			check_extension(char *tex, t_cfg *cfg);
void			delete_textures(t_ren *game, char *flag);
void			remove_char(char *str, char to_remove);
void			set_mlx_for_parsing(t_cfg *cfg, t_ren *game);
void			open_textures(t_cfg *cfg);
void			check_walls(t_cfg *cfg, char *str, int index);
int				create_rgb(int r, int g, int b);
char			*extract_tex(char *line);
void			check_neighbors(t_cfg *cfg);
void			check_color(t_cfg *cfg, char *str);

/*----------ray_casting-----------------------*/

void			render(t_cfg *data);
void			event_init(t_ren *game);
void			map(t_ren *data);
void			player(t_ren *game);
int				is_wall(t_ren *game, float x, float y);
void			ray_casting(t_ren *game);
void			set_f_c_color(t_ren *game);
void			minimap_draw(t_ren *game);
double			get_dir(t_ren *game);
void			render_scene(t_ren *game);
void			handle_rotation(t_ren *game);
void			strafe_right(t_ren *game);
void			strafe_left(t_ren *game);
void			move_backward(t_ren *game);
void			move_forward(t_ren *game);
int				perform_dda(t_ren *game, t_dda *d, float *perp_dist, int *side);
void			init_dda(t_ren *game, t_dda *d, float ray_angle);
uint32_t		get_texture_color(mlx_texture_t *tex, int x, int y);
void			set_ray_dir(t_dda *d, float ray_angle);
int				check_bounds(t_ren *game, t_dda *d);
int				check_hit(t_ren *game, t_dda *d,
					int side, float *perp_dist);
mlx_texture_t	*get_wall_texture(t_ren *game, int side,
					float ray_x, float ray_y);
int				is_wall(t_ren *game, float x, float y);
void			close_x(void *gam);
void			_close(mlx_key_data_t keydata, void *param);
void			game_loop(void *param);

#endif
