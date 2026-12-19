/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imoufid <imoufid@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 08:01:35 by imoufid           #+#    #+#             */
/*   Updated: 2026/12/19 15:03:52 by imoufid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char    *ft_get_line(char *str)
{
    char    *res;
    size_t     i;
    size_t     j;

    i = 0;
    if (!str || !str[0])
        return (NULL);
    while (str[i] && str[i] != '\n')
        i++;
    if (str[i] == '\n')
        i++;
    res = malloc(i + 1);
    if (!res)
        return (NULL);
    j = 0;
    while (j < i)
    {
        res[j] = str[j];
        j++;
    }
    res[j] = '\0';
    return (res);
}

static char     *ft_new_stash(char *str)
{
    char    *res;
    size_t     i;

    i = 0;
    if (!str)
        return (NULL);
    while (*str && *str != '\n')
        str++;
    if (*str == '\n')
        str++;
    res = malloc(ft_strlen(str) + 1);
    if (!res)
        return (NULL);
    while (*str)
        res[i++] = *str++;
    res[i] = '\0';
    return (res);
}

char	*get_next_line(int fd)
{
	static char *stash;
    char        *res;
    char        *tmp;

    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);
    stash = ft_read(fd, stash);
    if (!stash)
        return (NULL);
    res = ft_get_line(stash);
    if (!res)
    {
        free(stash);
        stash = NULL;
        return (NULL);
    }
    tmp = ft_new_stash(stash);
    free(stash);
    if (!tmp)
    {
        free(res);
        return (NULL);
    }
    stash = tmp;
    return (res);
}
