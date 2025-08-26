/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 15:41:09 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/13 01:20:46 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

static void	check_map_extension(char *filename, t_cfg *cfg)
{
	while (*filename)
		filename++;
	if (*(filename - 4) == '.' && *(filename - 3) == 'c'
		&& *(filename - 2) == 'u' && *(filename - 1) == 'b')
		return ;
	else
	{
		write(2, "Error\nFile is not compatible", 28);
		free(cfg);
		exit(1);
	}
	return ;
}

static	int	open_map(char *file_name, t_cfg *cfg)
{
	int	fd;

	if (!file_name)
	{
		ft_putstr_fd("file don't exist\n", 2);
		free(cfg);
		exit(1);
	}
	if (access(file_name, R_OK) == -1)
	{
		perror("File is not readable\n");
		free(cfg);
		exit(1);
	}
	check_map_extension(file_name, cfg);
	fd = open(file_name, O_RDONLY);
	if (fd < 0)
	{
		free(cfg);
		perror("Can't open the file\n");
		exit(1);
	}
	cfg->fd_of_map = fd;
	return (fd);
}

void	fill_map(char *filename, t_cfg *cfg)
{
	int		fd;
	char	*line;
	char	*save;

	cfg->full_map = NULL;
	fd = open_map(filename, cfg);
	line = get_next_line(fd);
	if (!line)
	{
		cleanup_cfg(&cfg, NULL);
		exit(1);
	}
	while (line)
	{
		save = ft_strdup(cfg->full_map);
		free(cfg->full_map);
		cfg->full_map = ft_strjoin(save, line);
		free(line);
		free(save);
		line = get_next_line(fd);
	}
	close(fd);
	if (line)
		free(line);
}

int	map_lenght(char **map)
{
	int	i;

	i = 0;
	while (map && map[i])
	{
		i++;
	}
	return (i);
}
