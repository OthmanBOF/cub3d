/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/07 11:29:27 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/15 16:28:58 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

uint32_t	get_texture_color(mlx_texture_t *tex, int x, int y)
{
	int		index;
	uint8_t	r;
	uint8_t	g;
	uint8_t	b;
	uint8_t	a;

	if (!tex || !tex->pixels)
		return (0xFF000000);
	if (x < 0)
		x = 0;
	else if ((uint32_t) x >= tex->width)
		x = tex->width - 1;
	if (y < 0)
		y = 0;
	else if ((uint32_t) y >= tex->height)
		y = tex->height - 1;
	index = 4 * (y * tex->width + x);
	r = tex->pixels[index];
	g = tex->pixels[index + 1];
	b = tex->pixels[index + 2];
	a = tex->pixels[index + 3];
	return ((r << 24) | (g << 16) | (b << 8) | a);
}

void	fast_put_pixel(mlx_image_t *img, int x, int y, uint32_t color)
{
	if (x >= 0 && x < (int)img->width && y >= 0 && y < (int)img->height)
		*(uint32_t *)&img->pixels[(y * img->width + x) * 4] = color;
}

void	mouse_rot(double xpos, void *param)
{
	t_ren	*game;
	double	center_x;
	double	dx;

	center_x = WIDTH / 2;
	game = (t_ren *)param;
	dx = xpos - center_x;
	if (dx > 2)
		game->player.dir += RSPEED * 1.25;
	else if (dx < -2)
		game->player.dir -= RSPEED * 1.25;
	mlx_set_mouse_pos(game->mlx, center_x, HEIGHT / 2);
}
