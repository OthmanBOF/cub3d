/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_helpers3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 03:58:39 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/13 23:23:06 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	render_scene(t_ren *game)
{
	set_f_c_color(game);
	ray_casting(game);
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

void	game_loop(void *param)
{
	t_ren	*game;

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
}
