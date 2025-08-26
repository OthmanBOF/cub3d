/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tex_padding_helper_bonus.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 00:53:17 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/19 01:32:29 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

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
		clean(cfg, "Error: Texture file must be a .png file.\n");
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
	check_extension(cfg->ea_tex, cfg);
	error = false;
	if (cfg->door_path)
	{
		check_extension(cfg->door_path, cfg);
		cfg->door_fd = open(cfg->door_path, O_RDONLY);
		if (cfg->door_fd < 0)
			error = true;
	}
	if (cfg->spirit_path)
	{
		check_extension(cfg->spirit_path, cfg);
		cfg->spirit_fd = open(cfg->spirit_path, O_RDONLY);
		if (cfg->spirit_fd < 0)
			error = true;
	}
	open_tex(cfg, error);
}

void	delete_textures(t_ren *game, char *flag)
{
	if (!ft_strcmp(flag, "img") || !ft_strcmp(flag, "all"))
	{
		delete_imagesss(game);
	}
	else if (!ft_strcmp(flag, "tex") || !ft_strcmp(flag, "all"))
	{
		delete_text(game);
	}
}

char	*extract_tex(char *line)
{
	char	*texture;
	int		i;
	int		len;

	i = 0;
	while (line[i] && ft_isspace(line[i]))
		i++;
	i += 2;
	while (line[i] && ft_isspace(line[i]))
		i++;
	len = i;
	while (line[len])
	{
		if (line[len] == '\n')
			break ;
		len++;
	}
	texture = ft_substr(line, i, len);
	return (texture);
}
