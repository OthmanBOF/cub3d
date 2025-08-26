/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_helpers5.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 18:52:02 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/13 23:07:42 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	draw_square(mlx_image_t *img, t_square *sq)
{
	int	i;
	int	j;

	i = 0;
	while (i < sq->size)
	{
		j = 0;
		while (j < sq->size)
		{
			if (sq->x + i >= 0 && sq->x + i < (int)img->width
				&& sq->y + j >= 0 && sq->y + j < (int)img->height)
				mlx_put_pixel(img, sq->x + i, sq->y + j, sq->color);
			j++;
		}
		i++;
	}
}

void	ft_put_square(mlx_image_t *img, int x, int y, uint32_t color)
{
	int	i;
	int	j;

	i = 0;
	while (i < TILE_SIZE)
	{
		j = 0;
		while (j < TILE_SIZE)
		{
			mlx_put_pixel(img, x + i, y + j, color);
			j++;
		}
		i++;
	}
}

double	get_dir(t_ren *game)
{
	double	dir;

	dir = 0;
	if (game->cfg->player_dir == 'N')
		dir = M_PI_2 ;
	else if (game->cfg->player_dir == 'E')
		dir = 0;
	else if (game->cfg->player_dir == 'W')
		dir = M_PI;
	else if (game->cfg->player_dir == 'S')
		dir = 3 * M_PI_2;
	return (dir);
}
