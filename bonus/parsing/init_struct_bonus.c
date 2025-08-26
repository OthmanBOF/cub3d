/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_struct_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/02 11:59:07 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/14 01:25:24 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

t_door	*init_door(t_cfg *cfg)
{
	t_door	*door;

	door = malloc(sizeof(t_door) * cfg->found_door);
	if (!door)
		exit(1);
	door->x = 0;
	door->y = 0;
	door->is_open = 0;
	return (door);
}

static void	fill_door_and_sprite(t_cfg *cfg, char c)
{
	int		y;
	int		x;
	int		track;

	y = 0;
	track = 0;
	while (cfg->map && cfg->map[y])
	{
		x = 0;
		while (cfg->map[y][x])
		{
			if (track < cfg->found_door && cfg->map [y][x] == c)
			{
				cfg->door_ptr[track].y = y;
				cfg->door_ptr[track].x = x;
				cfg->door_ptr[track].is_open = 0;
				track++;
			}
			x++;
		}
		y++;
	}
}

void	init_door_and_sprite(t_cfg *cfg)
{
	if (cfg->found_door > 0)
	{
		cfg->door_ptr = init_door(cfg);
		cfg->door = true;
		fill_door_and_sprite(cfg, 'D');
	}
	else
		cfg->door_ptr = NULL;
}
