/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_helpers4.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 16:22:15 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/13 23:23:24 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	set_ray_dir(t_dda *d, float ray_angle)
{
	d->ray_x = cosf(ray_angle);
	d->ray_y = sinf(ray_angle);
}

int	check_bounds(t_ren *game, t_dda *d)
{
	if (d->map_x < 0 || d->map_y < 0
		|| d->map_y >= map_lenght(game->cfg->map)
		|| d->map_x >= (int)ft_strlen(game->cfg->map[d->map_y]))
		return (1);
	return (0);
}

int	check_hit(t_ren *game, t_dda *d, int side, float *perp_dist)
{
	if (game->cfg->map[d->map_y][d->map_x] == '1')
	{
		if (side == 0)
			*perp_dist = (d->map_x - game->player.x / TILE_SIZE
					+ (1 - d->step_x) / 2) / d->ray_x;
		else
			*perp_dist = (d->map_y - game->player.y / TILE_SIZE
					+ (1 - d->step_y) / 2) / d->ray_y;
		return (1);
	}
	return (0);
}

mlx_texture_t	*get_wall_texture(t_ren *game,
					int side, float ray_x, float ray_y)
{
	mlx_texture_t	*tex;

	tex = NULL;
	if (side == 0)
	{
		if (ray_x > 0)
			tex = game->ea_tex;
		else
			tex = game->we_tex;
	}
	else
	{
		if (ray_y > 0)
			tex = game->so_tex;
		else
			tex = game->no_tex;
	}
	return (tex);
}
