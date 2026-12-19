/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imoufid <imoufid@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 06:42:22 by imoufid           #+#    #+#             */
/*   Updated: 2026/12/19 11:46:52 by imoufid          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t  ft_strlen(char *str)
{
    size_t  i;

    i = 0;
    if (!str)
        return (0);
    while (str[i])
        i++;
    return (i);
}

static char    *str_join(char *str1, char *str2)
{
    char    *new;
    size_t     i;
    size_t     len;

    i = 0;
    len = ft_strlen(str1) + ft_strlen(str2);
    new = malloc(len + 1);
    if (!new)
        return (NULL);
    while (str1 && *str1)
        new[i++] = *str1++;
    while (str2 && *str2)
        new[i++] = *str2++;
    new[i] = '\0';
    return (new);
}

static int  ft_strchr(char *str, char c)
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

char    *ft_read(int fd, char *str)
{
    ssize_t     bytes;
    char        *buffer;
    char        *tmp;
    int         i;

    i = 0;
    while (!i)
    {
        buffer = malloc((size_t)BUFFER_SIZE + 1);
        if (!buffer)
            return (NULL);
        bytes = read(fd, buffer, BUFFER_SIZE);
        if (bytes < 0)
        {
            free(buffer);
            return (NULL);
        }
        if (bytes == 0)
        {
            free(buffer);
            return (str);
        }
        buffer[bytes] = '\0';
        tmp = str_join(str, buffer);
        free(str);
        free(buffer);
        if (!tmp)
            return (NULL);
        str = tmp;
        i = ft_strchr(str, '\n');
    }
    return (str);
}
