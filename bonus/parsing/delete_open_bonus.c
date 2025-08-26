/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   delete_open_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 02:49:46 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/09 02:55:16 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static	void	clean(t_cfg *cfg, char *msg)
{
	ft_putstr_fd(msg, 2);
	cleanup_cfg(&cfg, NULL);
	exit(1);
}

void	open_tex(t_cfg *cfg, bool error)
{
	cfg->ea_fd = open(cfg->ea_tex, O_RDONLY);
	if (cfg->ea_fd < 0)
		error = true;
	cfg->we_fd = open(cfg->we_tex, O_RDONLY);
	if (cfg->we_fd < 0)
		error = true;
	cfg->no_fd = open(cfg->no_tex, O_RDONLY);
	if (cfg->no_fd < 0)
		error = true;
	cfg->so_fd = open(cfg->so_tex, O_RDONLY);
	if (cfg->so_fd < 0)
		error = true;
	if (error)
		clean(cfg, "Error: Failed to open texture files.\n");
}

void	delete_imagesss(t_ren *game)
{
	int	i;

	i = 0;
	if (game->no_img)
		mlx_delete_image(game->mlx, game->no_img);
	if (game->so_img)
		mlx_delete_image(game->mlx, game->so_img);
	if (game->we_img)
		mlx_delete_image(game->mlx, game->we_img);
	if (game->ea_img)
		mlx_delete_image(game->mlx, game->ea_img);
	while (i < 6)
	{
		if (game->cfg->spirit_flag && game->sword_img[i])
			mlx_delete_image(game->mlx, game->sword_img[i]);
		i++;
	}
	if (game->door_img)
		mlx_delete_image(game->mlx, game->door_img);
	if (game->door_open_img)
		mlx_delete_image(game->mlx, game->door_open_img);
}

void	delete_text(t_ren *game)
{
	int	i;

	i = 0;
	if (game->no_tex)
		mlx_delete_texture(game->no_tex);
	if (game->so_tex)
		mlx_delete_texture(game->so_tex);
	if (game->we_tex)
		mlx_delete_texture(game->we_tex);
	if (game->ea_tex)
		mlx_delete_texture(game->ea_tex);
	while (i < 6)
	{
		if (game->cfg->spirit_flag && game->sword_tex[i])
			mlx_delete_texture(game->sword_tex[i]);
		i++;
	}
	if (game->door_tex)
		mlx_delete_texture(game->door_tex);
	if (game->door_open_tex)
		mlx_delete_texture(game->door_open_tex);
}

void	sword_png(t_ren *game, t_cfg *cfg)
{
	int		i;
	char	*sword_path;
	char	*save;

	i = -1;
	while (++i < 6)
	{
		if (i > 0)
		{
			save = ft_itoa(i);
			sword_path = ft_strjointree("textures/bonus/Sword", save, ".png");
			free(save);
			game->sword_tex[i] = mlx_load_png(sword_path);
			free(sword_path);
		}
		else
			game->sword_tex[i] = mlx_load_png(cfg->spirit_path);
		if (!game->sword_tex[i])
			clean(cfg, "Error: Failed to load sword texture.\n");
		game->sword_img[i] = mlx_texture_to_image(game->mlx,
				game->sword_tex[i]);
		if (!game->sword_img[i])
			clean(cfg, "Error: Failed to create sword image.\n");
		mlx_image_to_window(game->mlx, game->sword_img[i], 500, 50);
	}
}
