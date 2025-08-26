/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils5.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 22:06:39 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/18 06:15:10 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

void	clean_fd(t_cfg *cfg)
{
	if (cfg->no_fd >= 0)
		close(cfg->no_fd);
	if (cfg->so_fd >= 0)
		close(cfg->so_fd);
	if (cfg->we_fd >= 0)
		close(cfg->we_fd);
	if (cfg->ea_fd >= 0)
		close(cfg->ea_fd);
	if (cfg->fd_of_map >= 0)
		close(cfg->fd_of_map);
}

void	reset_found(t_cfg *cfg)
{
	cfg->found_no = 0;
	cfg->found_so = 0;
	cfg->found_we = 0;
	cfg->found_ea = 0;
	cfg->found_f = 0;
	cfg->found_c = 0;
}

static void	help_cleanup(t_cfg **cfg)
{
	if ((*cfg)->fd_of_map >= 0)
		close((*cfg)->fd_of_map);
	if ((*cfg)->file)
		free_char_array((*cfg)->file);
	if ((*cfg)->full_map)
		free((*cfg)->full_map);
	if ((*cfg)->no_tex)
		free((*cfg)->no_tex);
	if ((*cfg)->so_tex)
		free((*cfg)->so_tex);
	if ((*cfg)->we_tex)
		free((*cfg)->we_tex);
	if ((*cfg)->ea_tex)
		free((*cfg)->ea_tex);
}

void	cleanup_cfg(t_cfg **cfg, t_ren *game)
{
	if (!cfg || !*cfg)
		return ;
	help_cleanup(cfg);
	if ((*cfg)->just_free)
	{
		if ((*cfg)->map)
			free_char_array((*cfg)->map);
		if (((*cfg)->duplicated))
			free_char_array(((*cfg)->duplicated));
	}
	if ((*cfg)->floor_rgb)
		free((*cfg)->floor_rgb);
	if ((*cfg)->ceiling_rgb)
		free((*cfg)->ceiling_rgb);
	if (game)
		delete_textures(game, "all");
	clean_fd(*cfg);
	free(*cfg);
	*cfg = NULL;
}

int	create_rgb(int r, int g, int b)
{
	return ((r * 65536) + (g * 256) + b);
}
