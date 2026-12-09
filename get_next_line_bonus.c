/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: men-naim <men-naim@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 07:39:11 by men-naim          #+#    #+#             */
/*   Updated: 2026/12/09 12:53:56 by men-naim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*extractor(char **left_over)
{
	char	*buffer;
	char	*cache;
	size_t		i;

	i = 0;
	while (*(*left_over + i) && *(*left_over + i) != '\n')
		i++;
	if (*(*left_over + i) == '\n')
		i++;
	buffer = malloc(i + 1);
	if (!buffer)
		return (NULL);
	ft_strlcpy(buffer, *left_over, i + 1);
	if (*(*left_over + i) == '\0')
		return (free(*left_over), *left_over = NULL, buffer);
	cache = *left_over;
	*left_over = ft_strdup(cache + i);
	free(cache);
	if (!*left_over)
		return (free(buffer), NULL);
	return (buffer);
}

void	init(char **ptr)
{
	size_t	i;

	i = (size_t)BUFFER_SIZE + 1;
	while (i >= 1)
		(*ptr)[--i] = '\0';
}

static int	append(char **left_over, char *temporary)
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
	return (!!*left_over);
}

static int	reader(char **left_over, int fd)
{
	char	*temporary;
	ssize_t	bytes_read;

	temporary = malloc((size_t)BUFFER_SIZE + 1);
	if (!temporary)
		return (0);
	init(&temporary);
	while (!ft_strchr(*left_over, '\n'))
	{
		bytes_read = read(fd, temporary, BUFFER_SIZE);
		if (!bytes_read)
			break ;
		if (bytes_read < 0)
			return (free(temporary), free(*left_over), *left_over = NULL, 0);
		temporary[bytes_read] = '\0';
		if (!append(left_over, temporary))
			return (free(temporary), free(*left_over), 0);
	}
	return (free(temporary), 1);
}

char	*get_next_line(int fd)
{
	static char	*left_over[FD_MAX_OPEN];

	if (fd < 0 || BUFFER_SIZE < 0 || FD_MAX_OPEN == 0)
		return (NULL);
	reader(&left_over[fd], fd);
	if (!left_over[fd])
		return (NULL);
	return (extractor(&left_over[fd]));
}
