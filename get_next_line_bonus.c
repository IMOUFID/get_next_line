/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imoufid <imoufid@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 16:34:21 by imoufid           #+#    #+#             */
/*   Updated: 2026/12/21 11:08:36 by imoufid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_get_line(char *str)
{
	char	*res;
	size_t	i;
	size_t	j;

	i = 0;
	if (!str || !str[0])
		return (ft_free(NULL, str));
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	res = malloc(i + 1);
	if (!res)
		return (ft_free(str, NULL));
	j = 0;
	while (j < i)
	{
		res[j] = str[j];
		j++;
	}
	res[j] = '\0';
	return (res);
}

static char	*ft_new_stash(char *str)
{
	char	*res;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (!str)
		return (NULL);
	while (str[j] && str[j] != '\n')
		j++;
	if (str[j] == '\n')
		j++;
	res = malloc(ft_strlen(str + j) + 1);
	if (!res)
		return (ft_free(str, NULL));
	while (str[j])
		res[i++] = str[j++];
	res[i] = '\0';
	free(str);
	return (res);
}

char	*get_next_line(int fd)
{
	static char	*stash[1048576];
	char		*res;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= 1048576)
		return (NULL);
	stash[fd] = ft_read(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	res = ft_get_line(stash[fd]);
	if (!res)
	{
		stash[fd] = NULL;
		return (NULL);
	}
	stash[fd] = ft_new_stash(stash[fd]);
	if (!stash[fd])
		return (ft_free(res, NULL));
	return (res);
}
