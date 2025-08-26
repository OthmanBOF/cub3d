/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures_padding_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 21:57:16 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/13 01:18:36 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static	void	clean(t_cfg *cfg, t_ren *game, char *str)
{
	ft_putstr_fd(str, 2);
	cleanup_cfg(&cfg, game);
	exit(1);
}

static void	load_door(t_cfg *cfg, t_ren *game)
{
	char	*open_door;

	if (cfg->door)
	{
		game->door_tex = mlx_load_png(cfg->door_path);
		if (!game->door_tex)
			clean(cfg, game, "Error: Failed to load door texture.\n");
		game->door_img = mlx_texture_to_image(game->mlx, game->door_tex);
		if (!game->door_img)
			clean(cfg, game, "Error: Failed to create door image.\n");
		open_door = ft_strjoin("textures/bonus/light2", ".png");
		game->door_open_tex = mlx_load_png(open_door);
		if (!game->door_open_tex)
		{
			free(open_door);
			clean(cfg, game, "Error: Failed to load open door texture.\n");
		}
		game->door_open_img = mlx_texture_to_image(game->mlx,
				game->door_open_tex);
		if (!game->door_open_img)
		{
			free(open_door);
			clean(cfg, game, "Error: Failed to create open door image.\n");
		}
	}
}

void	load_tex(t_cfg *cfg, t_ren *game)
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
	load_door(cfg, game);
}

void	set_mlx_for_parsing(t_cfg *cfg, t_ren *game)
{
	load_tex(cfg, game);
	if (cfg->spirit_flag)
	{
		sword_png(game, cfg);
	}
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

	i = 0;
	j = 0;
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
