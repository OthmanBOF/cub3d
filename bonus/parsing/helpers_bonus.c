/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 01:24:11 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/17 21:53:03 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	char_helpers(char *map_content, t_cfg *cfg, int i)
{
	if (map_content[i] == 'N')
		cfg->found_no++;
	else if (map_content[i] == 'S')
		cfg->found_so++;
	else if (map_content[i] == 'E')
		cfg->found_ea++;
	else if (map_content[i] == 'W')
		cfg->found_we++;
	else if (map_content[i] == 'D')
		cfg->found_door++;
	if (map_content[i] == 'N' || map_content[i] == 'S'
		|| map_content[i] == 'E' || map_content[i] == 'W')
		cfg->player_dir = map_content[i];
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

static void	check_first_wall(t_cfg *cfg, char *str)
{
	int	i;

	i = 0;
	while (str[i] && ft_isspace(str[i]) && str[i] != '\n')
		i++;
	while (str && str[i])
	{
		if (str[i] == '\n')
			break ;
		if (str[i] != '1' && !ft_isspace(str[i]))
		{
			ft_putstr_fd("Issue with top walls\n", 2);
			p_error(cfg, "free");
		}
		i++;
	}
}

static void	check_middle_wall(t_cfg *cfg, char *str)
{
	int	i;

	i = 0;
	while (str[i] && ft_isspace(str[i]) && str[i] != '\n')
		i++;
	if (str[i] != '1')
		p_error(cfg, "Walls");
	while (str && str[i])
	{
		if (str[i] != '1' && str[i + 1] == '\n')
			p_error(cfg, "Walls");
		i++;
	}
}

void	check_walls(t_cfg *cfg, char *str, int index)
{
	if (!index)
		check_first_wall(cfg, str);
	else
		check_middle_wall(cfg, str);
}
