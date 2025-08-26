/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map5_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/14 19:34:09 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/18 06:21:45 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	p_error(t_cfg *cfg, char *flag)
{
	if (!ft_strcmp(flag, "Walls"))
	{
		ft_putstr_fd("Map not enclosed by walls\n", 2);
		cleanup_cfg(&cfg, NULL);
		exit(1);
	}
	else if (!ft_strcmp(flag, "gap"))
	{
		ft_putstr_fd("YO there is a gap between MAP!!!!\n", 2);
		cleanup_cfg(&cfg, NULL);
		exit(1);
	}
	else if (!ft_strcmp(flag, "free"))
	{
		cleanup_cfg(&cfg, NULL);
		exit(1);
	}
}

int	find_max_lenght(t_cfg *cfg)
{
	int	i;
	int	set;
	int	curr;

	i = 0;
	set = 0;
	while (cfg->map && cfg->map[i])
	{
		curr = ft_strlen(cfg->map[i]);
		if (!i || curr > set)
		{
			set = curr;
		}
		i++;
	}
	return (set);
}

static void	help_padding(t_cfg *cfg, int diff, int i, char c)
{
	int		j;
	char	*save;
	char	*spaces;

	j = 0;
	spaces = malloc(sizeof(char) * diff + 2);
	if (!spaces)
	{
		cleanup_cfg(&cfg, NULL);
		exit(1);
	}
	while (j < diff)
		spaces[j++] = c;
	spaces[j] = '\n';
	spaces[j + 1] = '\0';
	save = cfg->map[i];
	remove_char(save, '\n');
	cfg->map[i] = ft_strjoin(save, spaces);
	free (save);
	free(spaces);
}

void	insert_ones(t_cfg *cfg, char c)
{
	int	j;
	int	h;

	h = 0;
	j = 0;
	while (cfg->map && cfg->map[h])
	{
		j = 0;
		while (cfg->map[h][j])
		{
			if (cfg->map[h][j] == ' ')
				cfg->map[h][j] = c;
			j++;
		}
		h++;
	}
}

void	padding(t_cfg *cfg, char c)
{
	int		line;
	int		i;
	int		diff;

	line = find_max_lenght(cfg);
	diff = 0;
	i = 0;
	insert_ones(cfg, c);
	while (cfg->map && cfg->map[i])
	{
		diff = line - ft_strlen(cfg->map[i]);
		if (diff)
			help_padding(cfg, diff, i, c);
		i++;
	}
}
