/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map4.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 15:51:03 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/19 00:54:09 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static void	clean(t_cfg *cfg, char *str)
{
	ft_putstr_fd(str, 2);
	cleanup_cfg(&cfg, NULL);
	exit(1);
}

static void	check_invalid_chars(char *map_content, t_cfg *cfg)
{
	int	i;

	i = 0;
	while (map_content[i])
	{
		if (!is_valid_char(map_content[i]))
			clean(cfg, "Invalid character in map\n");
		else
		{
			if (map_content[i] == 'N')
				cfg->found_no++;
			else if (map_content[i] == 'S')
				cfg->found_so++;
			else if (map_content[i] == 'E')
				cfg->found_ea++;
			else if (map_content[i] == 'W')
				cfg->found_we++;
			if (map_content[i] == 'N' || map_content[i] == 'S'
				|| map_content[i] == 'E' || map_content[i] == 'W')
				cfg->player_dir = map_content[i];
		}
		i++;
	}
}

static void	duplicated_char(t_cfg *cfg)
{
	int	c;

	c = 0;
	if (cfg->found_ea > 1 || cfg->found_we > 1
		|| cfg->found_so > 1 || cfg->found_no > 1)
		clean(cfg, "Duplicated texture found\n");
	if (cfg->found_ea == 1)
		c++;
	if (cfg->found_we == 1)
		c++;
	if (cfg->found_so == 1)
		c++;
	if (cfg->found_no == 1)
		c++;
	if (c > 1)
		clean(cfg, "More than one player found\n");
}

static void	map_two(t_cfg *cfg)
{
	int	start;
	int	i;

	i = 0;
	start = cfg->map_start_at;
	while (cfg->file && cfg->file[start])
	{
		if (!ft_strcmp(cfg->file[start], "\n"))
			p_error(cfg, "gap");
		check_invalid_chars(cfg->file[start], cfg);
		check_walls(cfg, cfg->file[start], i);
		cfg->map[i++] = ft_strdup(cfg->file[start]);
		start++;
	}
	duplicated_char(cfg);
	cfg->map[i] = NULL;
}

void	part_two(t_cfg *cfg)
{
	int	start;
	int	i;

	start = cfg->map_start_at;
	i = 0;
	while (cfg->file && cfg->file[start] && (is_line_empty(cfg->file[start])))
		start++;
	cfg->map_start_at = start;
	while (cfg->file && cfg->file[start])
	{
		i++;
		start++;
	}
	cfg->map = malloc(sizeof(char *) * (i + 1));
	if (!cfg->map)
		p_error(cfg, "free");
	ft_memset(cfg->map, 0, sizeof(char *) * (i + 1));
	cfg->just_free = true;
	reset_found(cfg);
	map_two(cfg);
}
