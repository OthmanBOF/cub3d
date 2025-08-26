/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_padding.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 21:57:16 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/13 01:05:33 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static	void	clean(t_cfg *cfg, t_ren *game, char *str)
{
	ft_putstr_fd(str, 2);
	cleanup_cfg(&cfg, game);
	exit(1);
}

void	set_mlx_for_parsing(t_cfg *cfg, t_ren *game)
{
	game->no_tex = mlx_load_png(cfg->no_tex);
	if (!game->no_tex)
		clean(cfg, game, "Error: Failed to load north texture.\n");
	game->so_tex = mlx_load_png(cfg->so_tex);
	if (!game->so_tex)
		clean(cfg, game, "Error: Failed to load south texture.\n");
	game->we_tex = mlx_load_png(cfg->we_tex);
	if (!game->we_tex)
		clean(cfg, game, "Error: Failed to load west texture.\n");
	game->ea_tex = mlx_load_png(cfg->ea_tex);
	if (!game->ea_tex)
		clean(cfg, game, "Error: Failed to load east texture.\n");
	game->no_img = mlx_texture_to_image(game->mlx, game->no_tex);
	if (!game->no_img)
		clean(cfg, game, "Error: Failed to create north image.\n");
	game->so_img = mlx_texture_to_image(game->mlx, game->so_tex);
	if (!game->so_img)
		clean(cfg, game, "Error: Failed to create south image.\n");
	game->we_img = mlx_texture_to_image(game->mlx, game->we_tex);
	if (!game->we_img)
		clean(cfg, game, "Error: Failed to create west image.\n");
	game->ea_img = mlx_texture_to_image(game->mlx, game->ea_tex);
	if (!game->ea_img)
		clean(cfg, game, "Error: Failed to create east image.\n");
}

void	remove_char(char *str, char to_remove)
{
	int	i;
	int	j;

	j = 0;
	i = 0;
	if (!str)
		return ;
	while (str[i])
	{
		if (str[i] != to_remove)
		{
			str[j] = str[i];
			j++;
		}
		i++;
	}
	str[j] = '\0';
}
