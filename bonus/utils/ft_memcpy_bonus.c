/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouftou <obouftou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 18:29:02 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/13 22:59:23 by obouftou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*arr;
	unsigned char	*err;

	if (dst == src)
		return (dst);
	if (dst == (void *) 0 && src == (void *) 0)
		return (dst);
	arr = (unsigned char *) dst;
	err = (unsigned char *) src;
	i = 0;
	while (i < n)
	{
		arr[i] = err[i];
		i++;
	}
	return (dst);
}

int	is_digit(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i] && ft_isspace(str[i]))
		i++;
	while (str[i])
	{
		if (ft_isspace(str[i]))
			i++;
		if (!str[i])
			break ;
		if ((str[i] < '0' || str[i] > '9') && str[i] != '\0')
			return (0);
		i++;
	}
	return (1);
}
