/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 19:26:50 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/13 22:28:12 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static void	draw_tile(t_tile_info *info)
{
	int			screen_x;
	int			screen_y;
	t_square	sq;

	screen_x = (info->map_x - info->v->start_x) * MINI_TILE;
	screen_y = (info->map_y - info->v->start_y) * MINI_TILE;
	if (info->tile_value == '1')
		sq = (t_square){screen_x, screen_y, MINI_TILE, 0x444444FF};
	else
		sq = (t_square){screen_x, screen_y, MINI_TILE, 0x999999FF};
	draw_square(info->game->mini_map, &sq);
}

static void	render_row(t_ren *game, t_view *v, int map_y)
{
	int			map_x;
	t_tile_info	info;

	map_x = v->start_x;
	while (map_x < v->end_x)
	{
		if (map_y >= 0 && map_y < map_lenght(game->cfg->map)
			&& map_x >= 0 && map_x < (int)ft_strlen(game->cfg->map[map_y]))
		{
			info = (t_tile_info){game, v, map_x, map_y,
				game->cfg->map[map_y][map_x]};
			draw_tile(&info);
		}
		map_x++;
	}
}

static void	render_minimap(t_ren *game, t_view *v)
{
	int	map_y;

	map_y = v->start_y;
	while (map_y < v->end_y)
	{
		render_row(game, v, map_y);
		map_y++;
	}
}

void	map(t_ren *game)
{
	t_view	v;

	v.start_x = (int)(game->player.x / TILE_SIZE)
		- (MINI_WIDTH / (2 * MINI_TILE));
	v.start_y = (int)(game->player.y / TILE_SIZE)
		- (MINI_HEGHT / (2 * MINI_TILE));
	v.end_x = v.start_x + (MINI_WIDTH / MINI_TILE);
	v.end_y = v.start_y + (MINI_HEGHT / MINI_TILE);
	render_minimap(game, &v);
}

int	is_out_of_bounds(t_ren *game, int map_x, int map_y)
{
	if (map_y < 0 || map_x < 0)
		return (1);
	if (map_y >= map_lenght(game->cfg->map))
		return (1);
	if (map_x >= (int)ft_strlen(game->cfg->map[map_y]))
		return (1);
	return (0);
}
