/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_neighbors.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 22:12:59 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/19 00:59:11 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

static void	clean(t_cfg *cfg, char *str)
{
	ft_putstr_fd(str, 2);
	cleanup_cfg(&cfg, NULL);
	exit(1);
}

static void	helper(t_cfg *cfg, int i, int j)
{
	//printf("map[%d] == %s\n at map[%d][%d] == %c", i, cfg->map[i],i, j, cfg->map[i][j]);
	if (cfg->map[i][j] == '0' || is_player_char(cfg->map[i][j]))
	{
		if (cfg->map[i - 1][j] == ' ' || cfg->map[i - 1][j] == '\t')
		{
			printf("map[%d] == %s\n at map[%d][%d] == %c", i, cfg->map[i],i, j, cfg->map[i][j]);
			clean(cfg, "Invalid map: space above player\n");
		}
		if (cfg->map[i + 1][j] == ' ' || cfg->map[i + 1][j] == '\t')
			clean(cfg, "Invalid map: space below player\n");
		if (cfg->map[i][j - 1] == ' ' || cfg->map[i][j - 1] == '\t')
			clean(cfg, "Invalid map: space to the left of player\n");
		if (cfg->map[i][j + 1] == ' ' || cfg->map[i][j + 1] == '\t')
			clean(cfg, "Invalid map: space to the right of player\n");
	}
}

char	**dup_str_array(char **arr, t_cfg * cfg)
{
	int		count;
	char	**dup;
	int		i;

	if (!arr || !arr[0])
		clean(cfg, "Wrong Map\n");
	count =  map_lenght(arr);
	i = 0;
	dup = malloc((count + 1) * sizeof(char *));
	if (!dup)
		clean(cfg, "Malloc issue\n");
	ft_memset(dup, 0, (count + 1) * sizeof(char *));
	while (i < count)
	{
		dup[i] = ft_strdup(arr[i]);
		i++;
	}
	dup[count] = NULL;
	return (dup);
}

void	check_neighbors(t_cfg *cfg)
{
	int		i;
	int		j;
	char	**map;

	i = 0;
	cfg->duplicated = dup_str_array(cfg->map, cfg);//free problem
	map = cfg->map;
	padding(cfg, ' ');
	while (map && map[i])
	{
		j = 0;
		while (map[i][j])
		{
			helper(cfg, i, j);
			j++;
		}
		i++;
	}
	free_char_array((cfg->map));
	cfg->map = dup_str_array(cfg->duplicated, cfg);
	free_char_array((cfg->duplicated));
	cfg->duplicated = NULL;
}

void	check_color(t_cfg *cfg, char *str)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (str[i] == ',')
			count++;
		i++;
	}
	if (count != 2)
		clean(cfg, "Error Invalid color format\n");
}
