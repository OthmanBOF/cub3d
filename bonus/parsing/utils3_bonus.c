/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils3_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 18:51:58 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/14 01:02:08 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

int	is_line_empty(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
			return (0);
		i++;
	}
	return (1);
}

void	ft_putchar_fd(char c, int fd)
{
	if (fd < 0)
		return ;
	write(fd, &c, 1);
}

int	ft_isspace(char c)
{
	return (c == ' ' || c == '\t' || c == '\n'
		|| c == '\v' || c == '\f' || c == '\r');
}

int	is_valid_char(char c)
{
	return (c == '0' || c == '1' || c == 'N' || c == 'S'
		|| c == 'E' || c == 'W' || ft_isspace(c) || c == '\n'
		|| c == 'D');
}

mlx_texture_t	*get_wall_texture(t_ren *game, int side, float ray_x,
	float ray_y)
{
	mlx_texture_t	*tex;

	tex = NULL;
	if (side == 0)
	{
		if (ray_x > 0)
			tex = game->ea_tex;
		else
			tex = game->we_tex;
	}
	else
	{
		if (ray_y > 0)
			tex = game->so_tex;
		else
			tex = game->no_tex;
	}
	return (tex);
}
