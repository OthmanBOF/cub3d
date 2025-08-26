/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendring_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:48:39 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/26 21:13:37 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static void	player_circle(mlx_image_t *img, t_circle *c)
{
	int	dx;
	int	dy;
	int	px;
	int	py;

	dy = -c->r;
	while (dy <= c->r)
	{
		dx = -c->r;
		while (dx <= c->r)
		{
			if (dx * dx + dy * dy <= c->r * c->r)
			{
				px = c->x + dx;
				py = c->y + dy;
				if (px >= 0 && px < (int)img->width
					&& py >= 0 && py < (int)img->height)
					mlx_put_pixel(img, px, py, c->color);
			}
			dx++;
		}
		dy++;
	}
}

void	player(t_ren *game)
{
	t_circle	c;

	c.x = MINI_WIDTH / 2;
	c.y = MINI_HEGHT / 2;
	c.r = 2;
	c.color = 0x00FF00FF;
	player_circle(game->mini_map, &c);
}

void	set_f_c_color(t_ren *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			if (y <= HEIGHT / 2)
				mlx_put_pixel(game->img, x, y,
					(uint32_t)game->cfg->ceiling_rgb_int);
			else
				mlx_put_pixel(game->img, x, y,
					(uint32_t)game->cfg->floor_rgb_int);
			x++;
		}
		y++;
	}
}

void	render(t_cfg *data)
{
	t_ren	game;

	game.cfg = data;
	game.player.x = data->player_x * TILE_SIZE + TILE_SIZE / 2;
	game.player.y = data->player_y * TILE_SIZE + TILE_SIZE / 2;
	game.player.dir = get_dir(&game);
	game.mlx = mlx_init(WIDTH, HEIGHT, "cub3d", false);
	if (!game.mlx)
		exit(EXIT_FAILURE);
	game.img = mlx_new_image(game.mlx, WIDTH, HEIGHT);
	if (!game.img)
		exit(EXIT_FAILURE);
	game.door_time = false;
	game.acitve_sword = false;
	mlx_image_to_window(game.mlx, game.img, 0, 0);
	set_mlx_for_parsing(game.cfg, &game);
	mlx_set_cursor_mode(game.mlx, MLX_MOUSE_HIDDEN);
	if (game.cfg->spirit_flag)
		update_sword(&game);
	set_f_c_color(&game);
	minimap_handler(&game);
	ray_casting(&game);
	event_init(&game);
	mlx_loop(game.mlx);
	mlx_terminate(game.mlx);
}
