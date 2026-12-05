/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: men-naim <men-naim@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 07:40:41 by men-naim          #+#    #+#             */
/*   Updated: 2026/12/05 02:08:22 by men-naim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# elif BUFFER_SIZE > 0x7fff000
#  undef BUFFER_SIZE
#  define BUFFER_SIZE 0x7ffff000
# endif

# ifndef FD_MAX_OPEN
#  define FD_MAX_OPEN 1024
# elif FD_MAX_OPEN < 0
#  undef FD_MAX_OPEN
#  define FD_MAX_OPEN 0 
# endif

char	*ft_strchr(const char *str, int c);
size_t	ft_strlen(const char *str);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strdup(const char *s);
size_t	ft_strlcpy(char *dest, const char *src, size_t size);
char	*get_next_line_bonus(int fd);

#endif
