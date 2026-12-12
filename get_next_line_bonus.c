/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: men-naim <men-naim@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 07:39:11 by men-naim          #+#    #+#             */
/*   Updated: 2026/12/11 23:35:08 by men-naim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static void	*free_all(char **str1, char **str2)
{
	if (str1)
	{
		free(*str1);
		*str1 = NULL;
	}
	else if (str2)
		free(*str2);
	return (NULL);
}

static char	*extractor(char **left_over)
{
	char	*buffer;
	char	*cache;
	size_t	i;

	i = 0;
	while (*(*left_over + i) && *(*left_over + i) != '\n')
		i++;
	if (*(*left_over + i) == '\n')
		i++;
	buffer = malloc(i + 1);
	if (!buffer)
		return (free_all(left_over, NULL));
	ft_strlcpy(buffer, *left_over, i + 1);
	if (*(*left_over + i) == '\0')
	{
		free_all(left_over, NULL);
		return (buffer);
	}
	cache = *left_over;
	*left_over = ft_strdup(cache + i);
	free(cache);
	if (!*left_over)
		return (free_all(NULL, &buffer));
	return (buffer);
}

static void	*append(char **left_over, char *temporary)
{
	char	*cache;

	if (!(*left_over))
		*left_over = ft_strdup(temporary);
	else
	{
		cache = *left_over;
		*left_over = ft_strjoin(*left_over, temporary);
		free(cache);
	}
	return (*left_over);
}

static void	*reader(char **left_over, int fd)
{
	char	*temporary;
	ssize_t	bytes_read;

	temporary = malloc((size_t)BUFFER_SIZE + 1);
	if (!temporary)
		return (0);
	*temporary = '\0';
	while (!ft_strchr(*left_over, '\n'))
	{
		bytes_read = read(fd, temporary, BUFFER_SIZE);
		if (!bytes_read)
			break ;
		if (bytes_read < 0)
			return (free_all(left_over, &temporary));
		temporary[bytes_read] = '\0';
		if (!append(left_over, temporary))
			return (free_all(left_over, &temporary));
	}
	return (free_all(NULL, &temporary));
}

char	*get_next_line(int fd)
{
	static char	*left_over[FD_OPEN];

	if (fd < 0 || BUFFER_SIZE < 0)
		return (NULL);
	reader(&left_over[fd], fd);
	if (!left_over[fd])
		return (NULL);
	return (extractor(&left_over[fd]));
}
