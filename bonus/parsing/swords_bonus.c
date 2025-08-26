/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swords_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ildaboun <ildaboun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 03:47:51 by ildaboun          #+#    #+#             */
/*   Updated: 2025/08/18 00:18:39 by ildaboun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../cub3d_bonus.h"

void	update_sword(void *param)
{
	t_ren			*game;
	static int		frame;
	int				i;

	game = (t_ren *)param;
	frame = (frame + 1) % 6;
	i = 0;
	while (i < 6)
	{
		if (i == frame)
			game->sword_img[i]->instances[0].enabled = 1;
		else
			game->sword_img[i]->instances[0].enabled = 0;
		i++;
	}
}

void	key_press(mouse_key_t button, action_t action,
	modifier_key_t mods, void *param)
{
	t_ren	*game;

	game = (t_ren *)param;
	(void)mods;
	if (button == MLX_MOUSE_BUTTON_LEFT && action == MLX_PRESS)
		game->acitve_sword = true;
	return ;
}

char	*ft_strjointree(const char *s1, const char *s2, const char *s3)
{
	char	*result;
	int		len1;
	int		len2;
	int		len3;

	len1 = 0;
	len2 = 0;
	len3 = 0;
	if (s1)
		len1 = ft_strlen(s1);
	if (s2)
		len2 = ft_strlen(s2);
	if (s3)
		len3 = ft_strlen(s3);
	result = malloc((len1 + len2 + len3 + 1));
	if (!result)
		return (NULL);
	if (s1)
		ft_strcpy(result, s1);
	if (s2 && s3)
		ft_strcpy(result + len1, s2);
	if (s3)
		ft_strcpy(result + len1 + len2, s3);
	result[len1 + len2 + len3] = '\0';
	return (result);
}

char	*ft_strcpy(char *dst, const char *src)
{
	int	i;

	i = 0;
	while (src[i] != '\0')
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (dst);
}
