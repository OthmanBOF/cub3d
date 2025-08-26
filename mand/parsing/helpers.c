/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helpers.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 01:10:58 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/17 21:52:46 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d.h"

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

char	*extract_tex(char *line)
{
	char	*texture;
	int		i;
	int		len;

	i = 0;
	while (line[i] && ft_isspace(line[i]))
		i++;
	i += 2;
	while (line[i] && ft_isspace(line[i]))
		i++;
	len = i;
	while (line[len])
	{
		if (line[len] == '\n')
			break ;
		len++;
	}
	texture = ft_substr(line, i, len);
	return (texture);
}
