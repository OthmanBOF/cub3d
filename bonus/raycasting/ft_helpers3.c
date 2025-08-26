/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_helpers3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/12 03:58:39 by obouftou          #+#    #+#             */
/*   Updated: 2025/08/14 01:31:38 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	update_sword_anim(t_ren *game, int *i)
{
	if (game->acitve_sword)
	{
		if (game->cfg->spirit_flag)
			update_sword(game);
		if (*i >= 6)
		{
			*i = 0;
			game->acitve_sword = false;
		}
		(*i)++;
	}
}

void	render_scene(t_ren *game)
{
	set_f_c_color(game);
	open_na_noor(game);
	minimap_draw(game);
	ray_casting(game);
}
