/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 17:39:47 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/18 02:06:04 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	free_char_array(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr && arr[i])
	{
		if (arr[i])
			free(arr[i]);
		i++;
	}
	free(arr);
}

static int	count_newlines(char *str)
{
	int	i;
	int	c;

	i = 0;
	c = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		if (str[i] == '\n')
			c++;
		i++;
	}
	return (c);
}

static	void	file_malloc(t_cfg *cfg, int len)
{
	cfg->file = malloc(sizeof(char *) * (len + 1));
	if (!cfg->file)
	{
		close(cfg->fd_of_map);
		free(cfg->full_map);
		free(cfg);
		exit(1);
	}
	ft_memset(cfg->file, 0, sizeof(char *) * (len + 1));
}

void	file_to_d_array(t_cfg *cfg)
{
	int		len;
	char	*map;
	int		i;
	int		j;
	int		save;

	len = count_newlines(cfg->full_map);
	map = cfg->full_map;
	file_malloc(cfg, len);
	i = 0;
	j = 0;
	save = 0;
	while (map[i])
	{
		if (map[i] == '\n')
		{
			cfg->file[j++] = ft_substr(map, save, (i - save) + 1);
			save = i + 1;
		}
		i++;
	}
	if (i > save)
		cfg->file[j] = ft_substr(map, save, (i - save));
	cfg->file[j++] = NULL;
}

void	*ft_memset(void *b, int c, size_t len)
{
	unsigned char	*ch;

	ch = (unsigned char *) b;
	while (len--)
	{
		*ch++ = (unsigned char) c;
	}
	return (b);
}
