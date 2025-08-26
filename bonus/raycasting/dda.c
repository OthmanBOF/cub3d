/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 16:18:30 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/12 16:32:47 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static void	set_delta_dist(t_dda *d)
{
	if (d->ray_x == 0)
		d->delta_x = 1e30;
	else
		d->delta_x = fabsf(1.0f / d->ray_x);
	if (d->ray_y == 0)
		d->delta_y = 1e30;
	else
		d->delta_y = fabsf(1.0f / d->ray_y);
}

static void	set_step_and_side(t_ren *game, t_dda *d)
{
	if (d->ray_x < 0)
	{
		d->step_x = -1;
		d->side_x = (game->player.x / TILE_SIZE - d->map_x) * d->delta_x;
	}
	else
	{
		d->step_x = 1;
		d->side_x = (d->map_x + 1.0f - game->player.x / TILE_SIZE) * d->delta_x;
	}
	if (d->ray_y < 0)
	{
		d->step_y = -1;
		d->side_y = (game->player.y / TILE_SIZE - d->map_y) * d->delta_y;
	}
	else
	{
		d->step_y = 1;
		d->side_y = (d->map_y + 1.0f - game->player.y / TILE_SIZE) * d->delta_y;
	}
}

void	init_dda(t_ren *game, t_dda *d, float ray_angle)
{
	set_ray_dir(d, ray_angle);
	d->map_x = (int)(game->player.x / TILE_SIZE);
	d->map_y = (int)(game->player.y / TILE_SIZE);
	set_delta_dist(d);
	set_step_and_side(game, d);
}

static void	step_dda(t_dda *d, int *side)
{
	if (d->side_x < d->side_y)
	{
		d->side_x += d->delta_x;
		d->map_x += d->step_x;
		*side = 0;
	}
	else
	{
		d->side_y += d->delta_y;
		d->map_y += d->step_y;
		*side = 1;
	}
}

int	perform_dda(t_ren *game, t_dda *d, float *perp_dist, int *side)
{
	int		hit;
	t_door	*door;

	hit = 0;
	while (hit == 0)
	{
		step_dda(d, side);
		if (check_bounds(game, d))
			return (1);
		door = get_door_at(game, d->map_x, d->map_y);
		hit = check_hit(game, d, *side, perp_dist);
	}
	return (hit);
}
