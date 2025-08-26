/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_helpers2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 03:58:49 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/12 16:46:20 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	move_forward(t_ren *game)
{
	float	nx;
	float	ny;

	nx = game->player.x + cosf(game->player.dir) * MSPEED;
	ny = game->player.y + sinf(game->player.dir) * MSPEED;
	if (!is_wall(game, nx, ny))
	{
		game->player.x = nx;
		game->player.y = ny;
	}
}

void	move_backward(t_ren *game)
{
	float	nx;
	float	ny;

	nx = game->player.x - cosf(game->player.dir) * MSPEED;
	ny = game->player.y - sinf(game->player.dir) * MSPEED;
	if (!is_wall(game, nx, ny))
	{
		game->player.x = nx;
		game->player.y = ny;
	}
}

void	strafe_left(t_ren *game)
{
	float	nx;
	float	ny;

	nx = game->player.x + sinf(game->player.dir) * MSPEED;
	ny = game->player.y - cosf(game->player.dir) * MSPEED;
	if (!is_wall(game, nx, ny))
	{
		game->player.x = nx;
		game->player.y = ny;
	}
}

void	strafe_right(t_ren *game)
{
	float	nx;
	float	ny;

	nx = game->player.x - sinf(game->player.dir) * MSPEED;
	ny = game->player.y + cosf(game->player.dir) * MSPEED;
	if (!is_wall(game, nx, ny))
	{
		game->player.x = nx;
		game->player.y = ny;
	}
}

void	handle_rotation(t_ren *game)
{
	if (mlx_is_key_down(game->mlx, MLX_KEY_LEFT))
		game->player.dir -= RSPEED;
	if (mlx_is_key_down(game->mlx, MLX_KEY_RIGHT))
		game->player.dir += RSPEED;
	if (game->player.dir < 0)
		game->player.dir += 2 * M_PI;
	else if (game->player.dir > 2 * M_PI)
		game->player.dir -= 2 * M_PI;
}
