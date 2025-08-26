/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 15:24:28 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/18 06:19:03 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static void	init_helper(t_cfg *cfg)
{
	cfg->door_path = NULL;
	cfg->spirit_path = NULL;
	cfg->ceiling_rgb_int = 0;
	cfg->floor_rgb_int = 0;
	cfg->r = 0;
	cfg->g = 0;
	cfg->b = 0;
	cfg->flag = false;
	cfg->overflow = false;
	cfg->just_free = false;
	cfg->spirit_flag = false;
	cfg->door = false;
	cfg->door_ptr = NULL;
	cfg->file = NULL;
	cfg->duplicated = NULL;
}

static t_cfg	*init_cfg(void)
{
	t_cfg	*cfg;

	cfg = malloc(sizeof(t_cfg));
	if (!cfg)
		exit(1);
	reset_found(cfg);
	cfg->map = NULL;
	cfg->count_config = 0;
	cfg->ceiling_rgb = NULL;
	cfg->floor_rgb = NULL;
	cfg->map_start_at = 0;
	cfg->so_tex = NULL;
	cfg->ea_tex = NULL;
	cfg->we_tex = NULL;
	cfg->no_tex = NULL;
	init_helper(cfg);
	return (cfg);
}

int	main(int argc, char **argv)
{
	t_cfg	*cfg;

	if (argc != 2)
	{
		printf("Usage: ./cub3D <map_file.cub>\n");
		exit(1);
	}
	cfg = init_cfg();
	parsing(argv, cfg);
	render(cfg);
	return (0);
}
