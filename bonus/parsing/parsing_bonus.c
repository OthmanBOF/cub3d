/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 01:42:43 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/18 06:19:24 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static	void	clean(char **split, t_cfg *cfg, char *str)
{
	free_char_array(split);
	ft_putstr_fd(str, 2);
	cleanup_cfg(&cfg, NULL);
	exit(1);
}

void	set_rgb(int val, int j, t_cfg *cfg)
{
	bool	done;

	done = false;
	if (j == 0)
		cfg->r = val;
	else if (j == 1)
		cfg->g = val;
	else if (j == 2)
	{
		cfg->b = val;
		done = true;
	}
	if (done)
	{
		if (cfg->flag)
			cfg->floor_rgb_int = create_rgb(cfg->r, cfg->g, cfg->b);
		else
			cfg->ceiling_rgb_int = create_rgb(cfg->r, cfg->g, cfg->b);
	}
}

static void	check_split(t_cfg *cfg, char **split, int *j)
{
	int	i;

	i = *j;
	while (split && split[i])
	{
		if (ft_strlen(split[i]) == 1 && !ft_strcmp(split[i], "\n"))
			clean(split, cfg, "Error\nRGB value must be a number\n");
		if (!is_digit(split[i]) || ft_strchr_set(split[i], " \t"))
			clean(split, cfg, "Error\nRGB value must be a number\n");
		if ((ft_atoi(split[i], cfg) > 255)
			|| (ft_atoi(split[i], cfg) < 0)
			|| cfg->overflow)
			clean(split, cfg, "Error\nRGB value must be between 0 and 255\n");
		set_rgb(ft_atoi(split[i], cfg), i, cfg);
		i++;
	}
	*j = i;
}

void	color_parsing(t_cfg *cfg, char *setting)
{
	int		i;
	char	**split;

	i = 0;
	while (setting[i] && ft_isspace(setting[i]))
		i++;
	if ((setting[i] == 'F' || setting[i] == 'C') && ft_isspace(setting[i + 1]))
	{
		if (setting[i] == 'F')
			cfg->flag = true;
		else if (setting[i] == 'C')
			cfg->flag = false;
		else
			clean(NULL, cfg, "Error\nInvalid color setting\n");
		i += 2;
	}
	check_color(cfg, setting);
	split = ft_split(skip_spaces(setting + i), ',');
	if (!split || !split[0] || !split[1] || !split[2])
		clean(split, cfg, "Error\nInvalid RGB format\n");
	i = 0;
	check_split(cfg, split, &i);
	if (i != 3)
		clean(split, cfg, "Error\nRGB must have 3 values\n");
	free_char_array(split);
}

void	parsing(char **argv, t_cfg *cfg)
{
	fill_map(argv[1], cfg);
	file_to_d_array(cfg);
	part_one(cfg);
	part_two(cfg);
	check_neighbors(cfg);
	padding(cfg, '1');
	init_door_and_sprite(cfg);
	set_player_pos(cfg);
	color_parsing(cfg, cfg->floor_rgb);
	color_parsing(cfg, cfg->ceiling_rgb);
	open_textures(cfg);
}
