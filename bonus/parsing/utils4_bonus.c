/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils4_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 01:56:31 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/17 23:52:26 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static	void	clean(t_cfg *cfg, char *msg)
{
	ft_putstr_fd(msg, 2);
	cleanup_cfg(&cfg, NULL);
	exit(1);
}

int	is_player_char(char c)
{
	return (c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

bool	set_it(t_cfg *cfg, int i, int j)
{
	if (is_player_char(cfg->map[i][j]))
	{
		cfg->player_x = j;
		cfg->player_y = i;
		return (true);
	}
	return (false);
}

void	set_player_pos(t_cfg *cfg)
{
	int	i;
	int	j;
	int	c;

	i = 0;
	c = 0;
	cfg->map_height = TILE_SIZE * map_lenght(cfg->map);
	cfg->map_width = (ft_strlen(cfg->map[0]) - 1) * TILE_SIZE;
	while (cfg->map && cfg->map[i])
	{
		j = 0;
		while (cfg->map && cfg->map[i][j])
		{
			if (set_it(cfg, i, j))
				return ;
			j++;
		}
		c++;
		i++;
	}
	if (c >= i)
		clean(cfg, "Invalid Map!!!!\n");
}

void	duplicated(t_cfg *cfg, int value, int config_count)
{
	if (value)
	{
		if (value == 1 && config_count < 6)
			cfg->found_no++;
		else if (value == 2 && config_count < 6)
			cfg->found_so++;
		else if (value == 3 && config_count < 6)
			cfg->found_we++;
		else if (value == 4 && config_count < 6)
			cfg->found_ea++;
		else if (value == 5 && config_count < 6)
			cfg->found_f++;
		else if (value == 6 && config_count < 6)
			cfg->found_c++;
		else if (value == 7 && config_count < 7)
			cfg->d_one++;
		else if (value == 8 && config_count < 8)
			cfg->s_one++;
	}
}
