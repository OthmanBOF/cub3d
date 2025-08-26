/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/11 15:52:00 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/18 04:52:19 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	ft_putstr_fd(char *s, int fd)
{
	int	i;

	if (fd < 0 || !s)
		return ;
	i = 0;
	while (s[i])
	{
		ft_putchar_fd(s[i], fd);
		i++;
	}
}

int	ft_strcmp(const char *s1, const char *s2)
{
	while (*s1 && (*s1 == *s2))
	{
		s1++;
		s2++;
	}
	return ((unsigned char)*s1 - (unsigned char)*s2);
}

static void	counter(long *i, int *count)
{
	long	p;

	if (*i < 0)
	{
		(*count)++;
		*i *= -1;
	}
	p = *i;
	while (p > 9)
	{
		(*count)++;
		p /= 10;
	}
	if (p <= 9)
		(*count)++;
}

char	*ft_itoa(int n)
{
	char	*arr;
	long	i;
	int		j;
	int		count;

	count = 0;
	i = (long) n;
	counter(&i, &count);
	arr = (char *) malloc(sizeof(char) * (count + 1));
	if (arr == NULL)
		return (NULL);
	arr[count] = '\0';
	j = 1;
	while (j <= count)
	{
		arr[count - j] = (i % 10) + 48;
		j++;
		i /= 10;
	}
	if (n < 0)
		arr[0] = '-';
	return (arr);
}

int	ft_atoi(const char *str, t_cfg *cfg)
{
	int		sign;
	int		result;
	int		save;

	sign = 1;
	result = 0;
	while (*str == 32 || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		save = result;
		result = result * 10 + (*str - '0');
		if (save != (result / 10) && sign == 1)
			return (cfg->overflow = true, -1);
		if (save != (result / 10) && sign == -1)
			return (cfg->overflow = true, -1);
		str++;
	}
	return ((int)(result * sign));
}
