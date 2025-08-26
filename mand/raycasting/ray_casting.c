/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_casting.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 23:05:21 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/13 23:22:19 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	draw_helper(t_ren *game, int screen_x, int side)
{
	int				text_x;
	uint32_t		color;
	mlx_texture_t	*tex;
	int				tex_y;

	tex = get_wall_texture(game, side, game->struct_dda->ray_x,
			game->struct_dda->ray_y);
	game->wall_x -= floorf(game->wall_x);
	text_x = (int)(game->wall_x * (float)tex->width);
	if ((side == 0 && game->struct_dda->ray_x > 0)
		|| (side == 1 && game->struct_dda->ray_y < 0))
		text_x = (tex->width) - text_x - 1;
	game->step = (float)tex->height / (float)game->line_height;
	game->tex_pos = (game->y - game->img->height / 2
			+ game->line_height / 2) * game->step;
	while (game->y < game->end)
	{
		tex_y = (int)game->tex_pos;
		game->tex_pos += game->step;
		color = get_texture_color(tex, text_x, tex_y);
		mlx_put_pixel(game->img, screen_x, game->y, color);
		game->y++;
	}
}

void	draw_wall(t_ren *game, int screen_x, float dist, int side)
{
	float	corrected_dist;
	int		line_height;
	int		start;
	int		end;
	int		y;

	corrected_dist = dist * cosf(game->player.dir - game->ray_angle);
	line_height = (int)(game->img->height / corrected_dist);
	game->line_height = line_height;
	start = -line_height / 2 + game->img->height / 2;
	end = line_height / 2 + game->img->height / 2;
	if (side == 1)
		game->wall_x = game->player.x
			/ TILE_SIZE + corrected_dist * game->struct_dda->ray_x;
	else
		game->wall_x = game->player.y
			/ TILE_SIZE + corrected_dist * game->struct_dda->ray_y;
	if (start < 0)
		start = 0;
	if ((uint16_t)end >= game->img->height)
		end = game->img->height - 1;
	game->y = start;
	game->end = end;
	y = start;
	draw_helper(game, screen_x, side);
}

void	cast_single_ray(t_ren *game, int screen_x, float ray_angle)
{
	t_dda	dda;
	float	perp_dist;
	int		side;

	init_dda(game, &dda, ray_angle);
	game->struct_dda = &dda;
	if (perform_dda(game, &dda, &perp_dist, &side))
	{
		draw_wall(game, screen_x, perp_dist, side);
	}
}

void	ray_casting(t_ren *game)
{
	int		i;
	float	angle_step;
	float	start_angle;

	i = 0;
	angle_step = FOV / WIDTH;
	start_angle = game->player.dir - FOV / 2;
	while (i < WIDTH)
	{
		game->ray_angle = start_angle + i * angle_step;
		cast_single_ray(game, i, game->ray_angle);
		i++;
	}
}
