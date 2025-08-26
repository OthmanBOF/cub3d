/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils4.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/20 01:56:31 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/17 23:52:34 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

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

char	*ft_strchr_set(const char *s, const char *set)
{
	const char	*p;

	if (!s)
		return (NULL);
	while (*s)
	{
		p = set;
		while (*p)
		{
			if (*s == *p)
				return ((char *)s);
			p++;
		}
		s++;
	}
	return (NULL);
}
