/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 22:08:54 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/14 01:20:19 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static int	is_solid_tile(t_ren *game, int map_x, int map_y)
{
	t_door	*door;

	if (game->cfg->map[map_y][map_x] == '1')
		return (1);
	if (game->cfg->map[map_y][map_x] == 'D')
	{
		door = get_door_at(game, map_x, map_y);
		if (door && !door->is_open)
			return (1);
	}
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

void	game_loop(void *param)
{
	t_ren		*game;
	static int	i;

	game = param;
	if (mlx_is_key_down(game->mlx, MLX_KEY_W))
		move_forward(game);
	if (mlx_is_key_down(game->mlx, MLX_KEY_S))
		move_backward(game);
	if (mlx_is_key_down(game->mlx, MLX_KEY_D))
		strafe_right(game);
	if (mlx_is_key_down(game->mlx, MLX_KEY_A))
		strafe_left(game);
	handle_rotation(game);
	render_scene(game);
	if (game->cfg->spirit_flag)
		update_sword_anim(game, &i);
}

void	event_init(t_ren *game)
{
	mlx_loop_hook(game->mlx, game_loop, game);
	mlx_mouse_hook(game->mlx, key_press, game);
	mlx_key_hook(game->mlx, _close, game);
	mlx_close_hook(game->mlx, close_x, game);
	mlx_cursor_hook(game->mlx, (mlx_cursorfunc)mouse_rot, game);
}
