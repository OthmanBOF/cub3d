/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rendring.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 23:04:56 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/16 01:11:57 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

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
	mlx_image_to_window(game.mlx, game.img, 0, 0);
	set_mlx_for_parsing(game.cfg, &game);
	set_f_c_color(&game);
	ray_casting(&game);
	event_init(&game);
	mlx_loop(game.mlx);
	mlx_terminate(game.mlx);
}
