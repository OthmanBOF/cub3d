/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 15:24:28 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/18 06:14:15 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	helper(t_cfg *cfg)
{
	cfg->flag = false;
	cfg->overflow = false;
	cfg->just_free = false;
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
	cfg->ceiling_rgb_int = 0;
	cfg->floor_rgb_int = 0;
	cfg->r = 0;
	cfg->g = 0;
	cfg->b = 0;
	helper(cfg);
	return (cfg);
}

// void f()
// {
// 	system()
// }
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
	for(int i = 0; cfg->map[i]; i++)
	{
		printf("%s\n", cfg->map[i]);
	}
	render(cfg);
	return (0);
}
