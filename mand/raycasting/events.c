/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 22:08:54 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/13 23:13:34 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static int	is_out_of_bounds(t_ren *game, int map_x, int map_y)
{
	if (map_y < 0 || map_x < 0)
		return (1);
	if (map_y >= map_lenght(game->cfg->map))
		return (1);
	if (map_x >= (int)ft_strlen(game->cfg->map[map_y]))
		return (1);
	return (0);
}

static int	is_solid_tile(t_ren *game, int map_x, int map_y)
{
	if (game->cfg->map[map_y][map_x] == '1')
		return (1);
	return (0);
}

static int	check_collision_at_point(t_ren *game, float x, float y)
{
	int	map_x;
	int	map_y;

	map_x = (int)(x / TILE_SIZE);
	map_y = (int)(y / TILE_SIZE);
	if (is_out_of_bounds(game, map_x, map_y))
		return (1);
	if (is_solid_tile(game, map_x, map_y))
		return (1);
	return (0);
}

int	is_wall(t_ren *game, float x, float y)
{
	float	radius;
	int		i;
	int		j;

	radius = PLAYER_RADIUS;
	i = -radius;
	while (i <= radius)
	{
		j = -radius;
		while (j <= radius)
		{
			if (check_collision_at_point(game, x + i, y + j))
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

void	event_init(t_ren *game)
{
	mlx_loop_hook(game->mlx, game_loop, game);
	mlx_key_hook(game->mlx, _close, game);
	mlx_close_hook(game->mlx, close_x, game);
}
