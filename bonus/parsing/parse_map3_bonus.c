/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/12 13:54:11 by ildaboun          #+#    #+#             */
/*   Updated: 2025/07/12 18:37:57 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

char	*skip_spaces(char *line)
{
	if (*line == '\n')
		line++;
	while (*line == ' ' || *line == '\t')
		line++;
	return (line);
}

int	starts_with(char *str, char *prefix)
{
	while (*prefix)
	{
		if (*str != *prefix)
			return (0);
		str++;
		prefix++;
	}
	return (1);
}

int	is_config_line(char *line)
{
	char	*trimmed;

	trimmed = skip_spaces(line);
	if (!trimmed)
		return (0);
	if (starts_with(trimmed, "NO "))
		return (1);
	if (starts_with(trimmed, "SO "))
		return (2);
	if (starts_with(trimmed, "WE "))
		return (3);
	if (starts_with(trimmed, "EA "))
		return (4);
	if (starts_with(trimmed, "F "))
		return (5);
	if (starts_with(trimmed, "C "))
		return (6);
	if (starts_with(trimmed, "D "))
		return (7);
	if (starts_with(trimmed, "SW "))
		return (8);
	return (0);
}
