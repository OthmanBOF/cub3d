/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 21:59:09 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/18 06:18:12 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H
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
# define MINI_TILE 6

# define PLAYER_RADIUS 4
# define FOV 1.0471975512

typedef struct s_door
{
	int		x;
	int		y;
	int		is_open;
}	t_door;

typedef struct s_cfg
{
	char		*full_map;
	int			fd_of_map;
	char		*no_tex;
	char		*so_tex;
	char		*we_tex;
	char		*ea_tex;
	char		*door_path;
	char		*spirit_path;
	char		*floor_rgb;
	char		*ceiling_rgb;
	char		**map;
	char		**file;
	int			r;
	int			g;
	int			b;
	int			floor_rgb_int;
	int			ceiling_rgb_int;
	bool		flag;
	int			map_width;
	int			map_height;
	char		player_dir;
	int			player_x;
	int			player_y;
	int			found_no;
	int			found_so;
	int			found_we;
	int			found_ea;
	int			found_f;
	int			found_c;
	int			found_spirit;
	int			found_door;
	int			d_one;
	int			s_one;
	int			count_config;
	int			map_start_at;
	bool		just_free;
	int			no_fd;
	int			so_fd;
	int			we_fd;
	int			ea_fd;
	int			door_fd;
	int			spirit_fd;
	int			no_img;
	int			so_img;
	int			we_img;
	int			ea_img;
	int			overflow;
	bool		spirit_flag;
	bool		door;
	char		**duplicated;
	t_door		*door_ptr;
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
	mlx_image_t		*mini_map;
	t_player		player;
	t_cfg			*cfg;
	mlx_texture_t	*no_tex;
	mlx_texture_t	*so_tex;
	mlx_texture_t	*we_tex;
	mlx_texture_t	*ea_tex;
	mlx_texture_t	*spirit_tex;
	mlx_texture_t	*door_tex;
	mlx_texture_t	*door_open_tex;
	mlx_texture_t	*sword_tex[6];
	mlx_image_t		*no_img;
	mlx_image_t		*so_img;
	mlx_image_t		*we_img;
	mlx_image_t		*ea_img;
	mlx_image_t		*spirit_img;
	mlx_image_t		*door_img;
	mlx_image_t		*door_open_img;
	mlx_image_t		*sword_img[6];
	bool			acitve_sword;
	float			step;
	float			tex_pos;
	float			ray_angle;
	int				line_height;
	int				y;
	int				end;
	bool			door_time;
	float			wall_x;
	int				my_x;
	int				my_y;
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

typedef struct s_tile_info
{
	t_ren	*game;
	t_view	*v;
	int		map_x;
	int		map_y;
	int		tile_value;
}	t_tile_info;

char			*get_next_line(int fd);
char			*ft_substr(char const *s, unsigned int start, size_t len);
char			*ft_strdup(const char *s1);
char			*ft_strjoin(char *s1, char *s2);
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
t_door			*init_door(t_cfg *cfg);
void			init_door_and_sprite(t_cfg *cfg);
int				has_non_digit_char(char *str);
int				is_door(t_ren *game, int x, int y);
uint32_t		get_texture_color(mlx_texture_t *tex, int x, int y);
int				is_walkable(t_ren *game, int x, int y);
void			open_na_noor(t_ren *render);
t_door			*get_door_at(t_ren *game, int x, int y);
int				create_rgb(int r, int g, int b);
void			duplicated(t_cfg *cfg, int value, int config_count);
void			open_tex(t_cfg *cfg, bool error);
void			delete_imagesss(t_ren *game);
void			delete_text(t_ren *game);
void			update_sword(void *param);
void			key_press(mouse_key_t button,
					action_t action, modifier_key_t mods, void *param);
char			*ft_strcpy(char *dst, const char *src);
char			*extract_tex(char *line);
void			check_walls(t_cfg *cfg, char *str, int index);
void			char_helpers(char *map_content, t_cfg *cfg, int i);
void			check_neighbors(t_cfg *cfg);
void			check_color(t_cfg *cfg, char *str);
/*----------ray_casting-----------------------*/

void			render(t_cfg *data);
void			event_init(t_ren *game);
void			map(t_ren *data);
void			player(t_ren *game);
int				is_wall(t_ren *game, float x, float y);
void			ray_casting(t_ren *game);
void			draw_wall(t_ren *game, int screen_x, float dist, int side);
void			set_f_c_color(t_ren *game);
mlx_texture_t	*door_or_basic_text(t_ren *game, int side, t_dda *dda);
mlx_texture_t	*get_wall_texture(t_ren *game,
					int side, float ray_x, float ray_y);
void			sword_png(t_ren *game, t_cfg *cfg);
char			*ft_strjointree(const char *s1, const char *s2, const char *s3);
void			minimap_handler(t_ren *game);
void			minimap_draw(t_ren *game);
void			mouse_rot(double xpos, void *param);
void			move_forward(t_ren *game);
void			move_backward(t_ren *game);
void			strafe_left(t_ren *game);
void			strafe_right(t_ren *game);
void			handle_rotation(t_ren *game);
void			update_sword_anim(t_ren *game, int *i);
void			render_scene(t_ren *game);
int				check_hit(t_ren *game, t_dda *d, int side, float *perp_dist);
int				perform_dda(t_ren *game, t_dda *d, float *perp_dist, int *side);
int				check_bounds(t_ren *game, t_dda *d);
void			set_ray_dir(t_dda *d, float ray_angle);
void			init_dda(t_ren *game, t_dda *d, float ray_angle);
void			draw_square(mlx_image_t *img, t_square *sq);
void			ft_put_square(mlx_image_t *img, int x, int y, uint32_t color);
void			map(t_ren *game);
double			get_dir(t_ren *game);
void			_close(mlx_key_data_t keydata, void *param);
void			close_x(void *gam);
int				is_out_of_bounds(t_ren *game, int map_x, int map_y);

#endif
