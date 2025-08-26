/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_helpers4.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 16:22:15 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/13 19:20:02 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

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
	if ((game->cfg->map[d->map_y][d->map_x] == '1')
			|| (game->cfg->map[d->map_y][d->map_x] == 'D'))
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

void	_close(mlx_key_data_t keydata, void *param)
{
	t_ren	*game;

	game = param;
	if ((keydata.key == MLX_KEY_ESCAPE && (keydata.action == MLX_PRESS)))
	{
		cleanup_cfg(&game->cfg, game);
		mlx_close_window(game->mlx);
		exit(0);
	}
}

void	close_x(void *gam)
{
	t_ren	*game;

	game = (t_ren *)gam;
	if (game)
	{
		if (game->cfg)
			cleanup_cfg(&game->cfg, game);
		if (game->img)
			mlx_delete_image(game->mlx, game->img);
		if (game->mlx)
		{
			mlx_close_window(game->mlx);
			mlx_terminate(game->mlx);
		}
	}
	exit(EXIT_SUCCESS);
}
