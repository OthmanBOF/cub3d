/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map2_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 12:09:06 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/17 23:49:52 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static bool	more_than_one(t_cfg *cfg)
{
	bool	flag;

	flag = false;
	if (cfg->found_we > 1
		|| cfg->found_so > 1
		|| cfg->found_no > 1
		|| cfg->found_ea > 1
		|| cfg->found_c > 1
		|| cfg->found_f > 1
		|| cfg->d_one > 1
		|| cfg->s_one > 1)
		flag = true;
	return (flag);
}

static void	set_config(t_cfg *cfg, int value, int i, int *config_count)
{
	if (value)
	{
		duplicated(cfg, value, *config_count);
		if (value == 1 && *config_count < 8 && cfg->found_no < 2)
			cfg->no_tex = extract_tex(cfg->file[i]);
		else if (value == 2 && *config_count < 8 && cfg->found_so < 2)
			cfg->so_tex = extract_tex(cfg->file[i]);
		else if (value == 3 && *config_count < 8 && cfg->found_we < 2)
			cfg->we_tex = extract_tex(cfg->file[i]);
		else if (value == 4 && *config_count < 8 && cfg->found_ea < 2)
			cfg->ea_tex = extract_tex(cfg->file[i]);
		else if (value == 5 && *config_count < 8 && cfg->found_f < 2)
			cfg->floor_rgb = ft_strdup(skip_spaces(cfg->file[i]));
		else if (value == 6 && *config_count < 8 && cfg->found_c < 2)
			cfg->ceiling_rgb = ft_strdup(skip_spaces(cfg->file[i]));
		else if (value == 7 && *config_count < 8 && cfg->d_one < 2)
			cfg->door_path = extract_tex(cfg->file[i]);
		else if (value == 8 && *config_count < 8 && cfg->s_one < 2)
			cfg->spirit_path = extract_tex(cfg->file[i]);
		(*config_count)++;
	}
	// if (value == 7 || value == 8)
	// 	(*config_count)--;
	cfg->count_config = *config_count;
}

static void	clean(t_cfg *cfg, char *error)
{
	ft_putstr_fd(error, 2);
	cleanup_cfg(&cfg, NULL);
	exit(1);
}

void	part_one(t_cfg *cfg)
{
	int	config_count;
	int	i;
	int	value;
	int	flag;

	i = 0;
	flag = 0;
	config_count = 0;
	while (cfg->file && cfg->file[i])
	{
		value = is_config_line(cfg->file[i]);
		if (value == 8)
			cfg->spirit_flag = true;
		set_config(cfg, value, i, &config_count);
		if (more_than_one(cfg))
			clean(cfg, "Error\nMore than one configuration found\n");
		if (!flag && config_count == 8)
		{
			cfg->map_start_at = i + 1;
			flag = 1;
		}
		i++;
	}
	if (config_count != 8)
		clean(cfg, "Error\nInvalid configuration found\n");
}
