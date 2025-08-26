/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_shit_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 15:31:36 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/13 01:52:07 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static	void	set_door_open(t_ren *render, t_door *d, bool open_all)
{
	float	px;
	float	py;
	float	dx;
	float	dy;
	float	dist;

	px = render->player.x / TILE_SIZE;
	py = render->player.y / TILE_SIZE;
	dx = d->x + 0.5f - px;
	dy = d->y + 0.5f - py;
	dist = sqrtf(dx * dx + dy * dy);
	if (dist < 1.5f)
	{
		d->is_open = 1;
		open_all = true;
	}
	else
		d->is_open = 0;
}

void	open_na_noor(t_ren *render)
{
	t_door	*d;
	int		i;
	bool	open_all;

	i = 0;
	open_all = false;
	while (i < render->cfg->found_door)
	{
		d = &render->cfg->door_ptr[i];
		set_door_open(render, d, open_all);
		if (open_all)
			break ;
		i++;
	}
}

int	is_door(t_ren *game, int x, int y)
{
	int		i;
	t_door	*d;

	i = 0;
	while (i < game->cfg->found_door)
	{
		d = &game->cfg->door_ptr[i];
		if (d->x == x && d->y == y)
			return (1);
	}
	return (0);
}

t_door	*get_door_at(t_ren *game, int x, int y)
{
	int	i;

	i = 0;
	while (i < game->cfg->found_door)
	{
		if (game->cfg->door_ptr
			&& game->cfg->door_ptr[i].x == x
			&& game->cfg->door_ptr[i].y == y)
			return (&game->cfg->door_ptr[i]);
		i++;
	}
	return (NULL);
}

mlx_texture_t	*door_or_basic_text(t_ren *game, int side, t_dda *dda)
{
	t_door			*door;
	mlx_texture_t	*tex;

	door = get_door_at(game, dda->map_x, dda->map_y);
	if (door)
	{
		if (!door->is_open)
			tex = game->door_tex;
		else
			tex = game->door_open_tex;
	}
	else
		tex = get_wall_texture(game, side, dda->ray_x, dda->ray_y);
	return (tex);
}
