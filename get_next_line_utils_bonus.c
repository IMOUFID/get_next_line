/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imoufid <imoufid@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 06:42:22 by imoufid           #+#    #+#             */
/*   Updated: 2026/12/19 20:28:07 by imoufid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

void	*ft_free(char *str1, char *str2)
{
	free(str1);
	free(str2);
	return (NULL);
}

size_t	ft_strlen(char *str)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

static char	*str_join(char *str1, char *str2)
{
	char	*new;
	size_t	i;
	size_t	j;
	size_t	len;

	i = 0;
	len = ft_strlen(str1) + ft_strlen(str2);
	new = malloc(len + 1);
	if (!new)
		return (ft_free(str1, str2));
	j = 0;
	while (str1 && str1[j])
		new[i++] = str1[j++];
	j = 0;
	while (str2 && str2[j])
		new[i++] = str2[j++];
	new[i] = '\0';
	free(str1);
	free(str2);
	return (new);
}

static int	ft_strchr(char *str, char c)
{
	if (!str)
		return (0);
	while (*str)
	{
		if (*str == c)
			return (1);
		str++;
	}
	return (0);
}

char	*ft_read(int fd, char *str)
{
	ssize_t	bytes;
	char	*buffer;
	int		i;

	i = 0;
	while (!i)
	{
		buffer = malloc((size_t)BUFFER_SIZE + 1);
		if (!buffer)
			return (ft_free(str, NULL));
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (ft_free(buffer, str));
		if (bytes == 0)
		{
			free(buffer);
			return (str);
		}
		buffer[bytes] = '\0';
		str = str_join(str, buffer);
		if (!str)
			return (NULL);
		i = ft_strchr(str, '\n');
	}
	return (str);
}
