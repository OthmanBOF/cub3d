/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tex_padding_helper.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 00:53:17 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/19 01:32:27 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static	void	clean(t_cfg *cfg, char *str)
{
	ft_putstr_fd(str, 2);
	cleanup_cfg(&cfg, NULL);
	exit(1);
}

void	check_extension(char *tex, t_cfg *cfg)
{
	int	i;

	i = 0;
	remove_char(tex, '\n');
	i = ft_strlen(tex);
	if (tex[i - 1] == '\n')
		i--;
	if ((tex[i - 1] != 'g' || tex[i - 2] != 'n'
			|| tex[i - 3] != 'p' || tex[i - 4] != '.'))
	{
		ft_putstr_fd("Error: Texture file must be a .png .\n", 2);
		cleanup_cfg(&cfg, NULL);
		exit(1);
	}
}

void	open_textures(t_cfg *cfg)
{
	bool	error;

	if (!cfg->no_tex || !cfg->so_tex || !cfg->we_tex || !cfg->ea_tex)
		clean(cfg, "Error: Texture file paths are not set.\n");
	check_extension(cfg->no_tex, cfg);
	check_extension(cfg->so_tex, cfg);
	check_extension(cfg->we_tex, cfg);
	check_extension(cfg->ea_tex, cfg);
	error = false;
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

void	delete_textures(t_ren *game, char *flag)
{
	if (!ft_strcmp(flag, "img") || !ft_strcmp(flag, "all"))
	{
		if (game->no_img)
			mlx_delete_image(game->mlx, game->no_img);
		if (game->so_img)
			mlx_delete_image(game->mlx, game->so_img);
		if (game->we_img)
			mlx_delete_image(game->mlx, game->we_img);
		if (game->ea_img)
			mlx_delete_image(game->mlx, game->ea_img);
	}
	else if (!ft_strcmp(flag, "tex") || !ft_strcmp(flag, "all"))
	{
		if (game->no_tex)
			mlx_delete_texture(game->no_tex);
		if (game->so_tex)
			mlx_delete_texture(game->so_tex);
		if (game->we_tex)
			mlx_delete_texture(game->we_tex);
		if (game->ea_tex)
			mlx_delete_texture(game->ea_tex);
	}
}
